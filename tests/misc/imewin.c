/* imewin.c: a window for typing with an input method (Japanese, Chinese, Korean ...), one kind of text field per run
 *
 *   imewin.exe KIND [SECONDS] [LOG [FONT]]
 *
 *   edit    the system's edit field
 *   rich    the system's rich edit field
 *   own     a field of its own that puts the composition and candidate windows at its text
 *   adobe   as in Photoshop: draws the composition itself, no system caret, and says where the text is only while it
 *           holds a composition, when it is told that the candidates open
 *   query   draws the composition itself, no system caret, and says where the text is only when it is asked for it
 *           (IMR_QUERYCHARPOSITION)
 *   caret   knows nothing about input methods, has a system caret
 *   rect    as caret, but gives the system's composition window a narrow rectangle: a long composition gets a second line
 *   plain   knows nothing about input methods and has no system caret, as Acrobat's page; the text starts where the
 *           window was clicked
 *   off     switches the input method off (no input context), as a drawing or a game: the keys arrive as they are
 *
 * Above it is an ordinary edit field, to go from one to the other. The log has every message about the input method;
 * the last line is the text. What to look at: the composition appears once, at the text; the candidates are next to it
 * from the first letter on; the text arrives once. Patches 0368, 0370 and 0374.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -o imewin.exe imewin.c -lgdi32 -luser32 -limm32
 */
#include <windows.h>
#include <imm.h>
#include <stdio.h>

enum kind { EDIT, RICH, OWN, ADOBE, QUERY, CARET, RECTANGLE, PLAIN, OFF };
static const char *names[] = { "edit", "rich", "own", "adobe", "query", "caret", "rect", "plain", "off" };

static enum kind kind;
static FILE *out;
static HWND field, other;
static HFONT font;
static WNDPROC old_proc;
static WCHAR text[1000], comp[200];
static DWORD start;
static POINT org = { 5, 5 };
static BOOL focus;

static const char *u8( const WCHAR *str, int len )
{
    static char buffer[4][900];
    static int i;
    int n;

    i = (i + 1) % 4;
    n = WideCharToMultiByte( CP_UTF8, 0, str, len, buffer[i], 899, NULL, NULL );
    buffer[i][n] = 0;
    return buffer[i];
}

static void say( const char *format, ... )
{
    va_list args;

    fprintf( out, "%7.3f ", (GetTickCount() - start) / 1000.0 );
    va_start( args, format );
    vfprintf( out, format, args );
    va_end( args );
    fputc( '\n', out );
    fflush( out );
}

/* where the text ends, without or with the composition */
static POINT text_end( BOOL with_comp )
{
    HDC dc = GetDC( field );
    SIZE size, size2 = { 0, 0 };
    POINT pt;

    SelectObject( dc, font );
    GetTextExtentPoint32W( dc, text, lstrlenW( text ), &size );
    if (with_comp) GetTextExtentPoint32W( dc, comp, lstrlenW( comp ), &size2 );
    ReleaseDC( field, dc );
    pt.x = org.x + size.cx + size2.cx;
    pt.y = org.y;
    return pt;
}

static BOOL has_caret( void )
{
    return kind == OWN || kind == CARET || kind == RECTANGLE;
}

static void changed( void )
{
    if (has_caret())
    {
        POINT pt = text_end( kind == OWN );
        SetCaretPos( pt.x, pt.y );
    }
    if (kind == RECTANGLE)
    {
        HIMC himc = ImmGetContext( field );
        COMPOSITIONFORM form = { CFS_RECT, text_end( FALSE ) };

        SetRect( &form.rcArea, form.ptCurrentPos.x, form.ptCurrentPos.y, form.ptCurrentPos.x + 45, 180 );
        ImmSetCompositionWindow( himc, &form );
        ImmReleaseContext( field, himc );
    }
    if (kind == OWN)
    {
        HIMC himc = ImmGetContext( field );
        COMPOSITIONFORM form = { CFS_POINT, text_end( FALSE ) };
        CANDIDATEFORM cand = { 0, CFS_CANDIDATEPOS, { form.ptCurrentPos.x, form.ptCurrentPos.y + 26 } };

        ImmSetCompositionWindow( himc, &form );
        ImmSetCandidateWindow( himc, &cand );
        ImmReleaseContext( field, himc );
    }
    InvalidateRect( field, NULL, TRUE );
}

static void paint( void )
{
    PAINTSTRUCT ps;
    HDC dc = BeginPaint( field, &ps );
    POINT end = text_end( TRUE );
    RECT line = { end.x, end.y, end.x + 2, end.y + 26 };
    SIZE size;

    SelectObject( dc, font );
    SetBkMode( dc, TRANSPARENT );
    SetTextColor( dc, GetSysColor( COLOR_WINDOWTEXT ));
    TextOutW( dc, org.x, org.y, text, lstrlenW( text ));
    GetTextExtentPoint32W( dc, text, lstrlenW( text ), &size );
    if (*comp)
    {
        RECT under = { org.x + size.cx, org.y + 25, end.x, org.y + 26 };
        TextOutW( dc, org.x + size.cx, org.y, comp, lstrlenW( comp ));
        FillRect( dc, &under, (HBRUSH)(COLOR_WINDOWTEXT + 1));
    }
    if (focus && !has_caret()) FillRect( dc, &line, (HBRUSH)(COLOR_WINDOWTEXT + 1));
    EndPaint( field, &ps );
}

static void composition( LPARAM flags )
{
    static const struct { LPARAM flag; const char *name; } strings[] =
    {
        { GCS_COMPSTR, "composition" }, { GCS_COMPREADSTR, "reading" }, { GCS_RESULTSTR, "result" }
    };
    HIMC himc = ImmGetContext( field );
    char line[2000];
    WCHAR str[300];
    BYTE attr[300];
    int i, j, n, len = 0;

    line[0] = 0;
    for (i = 0; i < ARRAYSIZE(strings); i++)
    {
        if (!(flags & strings[i].flag)) continue;
        n = max( 0, ImmGetCompositionStringW( himc, strings[i].flag, str, sizeof(str) - 2 ) / 2 );
        str[n] = 0;
        len += sprintf( line + len, " %s '%s'", strings[i].name, u8( str, n ));
        if (strings[i].flag == GCS_COMPSTR)
        {
            len += sprintf( line + len, " cursor %ld attributes", ImmGetCompositionStringW( himc, GCS_CURSORPOS, NULL, 0 ));
            n = ImmGetCompositionStringW( himc, GCS_COMPATTR, attr, sizeof(attr) );
            for (j = 0; j < n; j++) len += sprintf( line + len, " %d", attr[j] );
        }
        if (kind >= OWN && kind <= QUERY)
        {
            if (strings[i].flag == GCS_COMPSTR) lstrcpynW( comp, str, ARRAYSIZE(comp) );
            if (strings[i].flag == GCS_RESULTSTR && lstrlenW( text ) + n < ARRAYSIZE(text)) lstrcatW( text, str );
        }
    }
    ImmReleaseContext( field, himc );
    say( "WM_IME_COMPOSITION %#lx%s", (long)flags, line );
}

static LRESULT CALLBACK field_proc( HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam )
{
    BOOL draws = kind >= OWN && kind <= QUERY; /* the field shows the composition itself */

    switch (msg)
    {
    case WM_IME_SETCONTEXT:
        say( "WM_IME_SETCONTEXT %d %#lx", (int)wparam, (long)lparam );
        if (draws) lparam &= ~ISC_SHOWUICOMPOSITIONWINDOW;
        break;
    case WM_IME_STARTCOMPOSITION:
        say( "WM_IME_STARTCOMPOSITION" );
        if (draws || kind == RECTANGLE) changed();
        if (!draws) break;
        return 0;
    case WM_IME_COMPOSITION:
        composition( lparam );
        if (!draws) break;
        changed();
        return 0;
    case WM_IME_ENDCOMPOSITION:
        say( "WM_IME_ENDCOMPOSITION" );
        if (!draws) break;
        comp[0] = 0;
        changed();
        return 0;
    case WM_IME_NOTIFY:
        say( "WM_IME_NOTIFY %#x", (int)wparam );
        if (kind == ADOBE && wparam == IMN_OPENCANDIDATE)
        {
            HIMC himc = ImmGetContext( hwnd );
            CANDIDATEFORM form = { 0, CFS_EXCLUDE };

            if (*comp)
            {
                form.ptCurrentPos = text_end( FALSE );
                form.ptCurrentPos.y += 26;
            }
            ImmSetCandidateWindow( himc, &form );
            ImmReleaseContext( hwnd, himc );
            return 0;
        }
        break;
    case WM_IME_REQUEST:
        say( "WM_IME_REQUEST %#x", (int)wparam );
        if (kind == QUERY && wparam == IMR_QUERYCHARPOSITION)
        {
            IMECHARPOSITION *pos = (IMECHARPOSITION *)lparam;

            pos->pt = text_end( FALSE );
            ClientToScreen( hwnd, &pos->pt );
            pos->cLineHeight = 26;
            GetClientRect( hwnd, &pos->rcDocument );
            MapWindowPoints( hwnd, 0, (POINT *)&pos->rcDocument, 2 );
            return TRUE;
        }
        break;
    case WM_KEYDOWN:
        say( "WM_KEYDOWN %#x%s", (int)wparam, wparam == VK_PROCESSKEY ? " (VK_PROCESSKEY)" : "" );
        break;
    case WM_CHAR:
    case WM_IME_CHAR:
    {
        WCHAR str[2] = { wparam, 0 };

        say( "%s %#x '%s'", msg == WM_CHAR ? "WM_CHAR" : "WM_IME_CHAR", (int)wparam, wparam < 32 ? "" : u8( str, 1 ));
        if (kind < OWN || msg == WM_IME_CHAR) break;
        if (wparam == 8 && *text) text[lstrlenW( text ) - 1] = 0;
        if (wparam >= 32 && lstrlenW( text ) < ARRAYSIZE(text) - 1) lstrcatW( text, str );
        changed();
        return 0;
    }
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
        focus = msg == WM_SETFOCUS;
        say( "%s", focus ? "WM_SETFOCUS" : "WM_KILLFOCUS" );
        if (has_caret())
        {
            if (!focus) DestroyCaret();
            else
            {
                CreateCaret( hwnd, NULL, 2, 26 );
                changed();
                ShowCaret( hwnd );
            }
        }
        if (kind >= OWN) InvalidateRect( hwnd, NULL, TRUE );
        break;
    case WM_LBUTTONDOWN:
        if (kind < OWN) break;
        SetFocus( hwnd );
        if (!*text)
        {
            org.x = (short)LOWORD( lparam );
            org.y = (short)HIWORD( lparam ) - 13;
        }
        changed();
        return 0;
    case WM_PAINT:
        if (kind < OWN) break;
        paint();
        return 0;
    }
    return kind < OWN ? CallWindowProcW( old_proc, hwnd, msg, wparam, lparam ) : DefWindowProcW( hwnd, msg, wparam, lparam );
}

static LRESULT CALLBACK main_proc( HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam )
{
    switch (msg)
    {
    case WM_SETFOCUS: SetFocus( field ); return 0;
    case WM_TIMER: DestroyWindow( hwnd ); return 0;
    case WM_DESTROY:
        if (kind < OWN) GetWindowTextW( field, text, ARRAYSIZE(text) );
        PostQuitMessage( 0 );
        return 0;
    }
    return DefWindowProcW( hwnd, msg, wparam, lparam );
}

int main( int argc, char **argv )
{
    static const WCHAR *classes[] = { L"EDIT", L"RICHEDIT50W", L"imewin field" };
    WNDCLASSW cls = { .lpfnWndProc = main_proc, .lpszClassName = L"imewin", .hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1) };
    HWND hwnd;
    MSG msg;
    WCHAR font_name[32] = L"Segoe UI";
    int i;

    if (argc > 4) MultiByteToWideChar( CP_ACP, 0, argv[4], -1, font_name, ARRAYSIZE(font_name) );
    for (i = 0; argc > 1 && i < ARRAYSIZE(names); i++) if (!strcmp( argv[1], names[i] )) break;
    if (argc < 2 || i == ARRAYSIZE(names))
    {
        printf( "imewin.exe edit|rich|own|adobe|query|caret|rect|plain|off [SECONDS] [LOG [FONT]]\n" );
        return 1;
    }
    kind = i;
    out = argc > 3 ? fopen( argv[3], "w" ) : stdout;
    start = GetTickCount();
    font = CreateFontW( -22, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, 0, font_name );
    if (kind == RICH) LoadLibraryA( "msftedit.dll" );

    cls.hCursor = LoadCursorW( NULL, (WCHAR *)IDC_ARROW );
    RegisterClassW( &cls );
    cls.lpszClassName = classes[2];
    cls.lpfnWndProc = field_proc;
    cls.hCursor = LoadCursorW( NULL, (WCHAR *)IDC_IBEAM );
    cls.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW( &cls );

    hwnd = CreateWindowW( L"imewin", L"imewin", WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_CLIPCHILDREN, 200, 150, 700, 340,
                          NULL, NULL, NULL, NULL );
    other = CreateWindowW( L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER, 40, 20, 260, 34, hwnd, NULL, NULL, NULL );
    field = CreateWindowW( classes[min( kind, OWN )], L"", WS_CHILD | WS_VISIBLE | WS_BORDER | (kind < OWN ? ES_MULTILINE : 0),
                           40, 80, 600, 190, hwnd, NULL, NULL, NULL );
    if (kind < OWN) old_proc = (WNDPROC)SetWindowLongPtrW( field, GWLP_WNDPROC, (LONG_PTR)field_proc );
    if (kind == OFF) ImmAssociateContext( field, NULL );
    SendMessageW( field, WM_SETFONT, (WPARAM)font, TRUE );
    SendMessageW( other, WM_SETFONT, (WPARAM)font, TRUE );
    SetForegroundWindow( hwnd );
    SetFocus( field );
    if (argc > 2 && atoi( argv[2] )) SetTimer( hwnd, 1, atoi( argv[2] ) * 1000, NULL );

    while (GetMessageW( &msg, NULL, 0, 0 ))
    {
        TranslateMessage( &msg );
        DispatchMessageW( &msg );
    }
    say( "text '%s'", u8( text, lstrlenW( text )));
    return 0;
}
