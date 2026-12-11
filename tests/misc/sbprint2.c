/* sbprint2: every way to print a hidden vertical ScrollBar child (style WS_CHILD|SBS_VERT, as in Acrobat's left rail,
 * #63) into a bitmap prefilled with magenta: WM_PRINT/WM_PRINTCLIENT to the scroll bar with several flag sets, WM_PRINT
 * to its visible parent with PRF_CHILDREN, PrintWindow on the top-level window. Reports whether the scroll bar's
 * area was drawn. Compare Windows and Wine.   Build: i686-w64-mingw32-gcc -O2 -o sbprint2.exe sbprint2.c -lgdi32 */
#include <windows.h>
#include <stdio.h>
#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 2
#endif

static LRESULT CALLBACK parent_proc( HWND h, UINT m, WPARAM w, LPARAM l )
{
    if (m == WM_PRINTCLIENT || m == WM_PAINT)
    {
        PAINTSTRUCT ps; HDC dc = m == WM_PAINT ? BeginPaint( h, &ps ) : (HDC)w; RECT r;
        GetClientRect( h, &r ); FillRect( dc, &r, GetStockObject( WHITE_BRUSH ) );
        if (m == WM_PAINT) EndPaint( h, &ps );
        return 0;
    }
    return DefWindowProcA( h, m, w, l );
}

static const char *state( HDC dc, int x, int y )
{
    COLORREF c = GetPixel( dc, x, y );
    if (c == RGB(255,0,255)) return "untouched";
    if (c == RGB(255,255,255)) return "background";
    return "SCROLLBAR";
}

int main( void )
{
    WNDCLASSA wc = { 0, parent_proc, 0, 0, GetModuleHandleA(0), 0, LoadCursor( 0, IDC_ARROW ), 0, 0, "sbp2parent" };
    HWND top, par, sb; HDC sdc, dc; HBITMAP bmp; RECT r; int i;
    static const struct { UINT msg; LPARAM flags; const char *name; } direct[] = {
        { WM_PRINTCLIENT, PRF_CLIENT, "PRINTCLIENT CLIENT" },
        { WM_PRINTCLIENT, PRF_CLIENT | PRF_CHECKVISIBLE, "PRINTCLIENT CLIENT|CHECKVISIBLE" },
        { WM_PRINT, PRF_CLIENT, "PRINT CLIENT" },
        { WM_PRINT, PRF_CLIENT | PRF_CHECKVISIBLE, "PRINT CLIENT|CHECKVISIBLE" },
        { WM_PRINT, PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND | PRF_CHILDREN, "PRINT CLIENT|NC|ERASE|CHILDREN" },
        { WM_PRINT, PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND | PRF_CHILDREN | PRF_CHECKVISIBLE, "PRINT ...|CHECKVISIBLE" },
    };
    RegisterClassA( &wc );
    top = CreateWindowA( "sbp2parent", "sbprint2", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 300, 300, 0, 0, 0, 0 );
    par = CreateWindowA( "sbp2parent", "", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 0, 0, 200, 200, top, 0, 0, 0 );
    sb = CreateWindowA( "SCROLLBAR", "", WS_CHILD | SBS_VERT, 150, 0, 17, 200, par, 0, 0, 0 ); /* hidden */
    UpdateWindow( top ); Sleep( 300 );
    printf( "scroll bar style %08lx visible %d; parent visible %d; top visible %d\n", GetWindowLongA( sb, GWL_STYLE ), IsWindowVisible( sb ), IsWindowVisible( par ), IsWindowVisible( top ) );
    sdc = GetDC( 0 ); dc = CreateCompatibleDC( sdc ); bmp = CreateCompatibleBitmap( sdc, 400, 400 ); SelectObject( dc, bmp );
    r.left = r.top = 0; r.right = r.bottom = 400;
    for (i = 0; i < ARRAYSIZE(direct); i++)
    {
        HBRUSH mag = CreateSolidBrush( RGB(255,0,255) ); FillRect( dc, &r, mag ); DeleteObject( mag );
        SendMessageA( sb, direct[i].msg, (WPARAM)dc, direct[i].flags );
        printf( "to scroll bar   %-36s %s\n", direct[i].name, state( dc, 8, 100 ) );
    }
    for (i = 2; i < ARRAYSIZE(direct); i++)
    {
        HBRUSH mag = CreateSolidBrush( RGB(255,0,255) ); FillRect( dc, &r, mag ); DeleteObject( mag );
        SendMessageA( par, direct[i].msg, (WPARAM)dc, direct[i].flags );
        printf( "to parent       %-36s %s\n", direct[i].name, state( dc, 158, 100 ) );
    }
    {
        static const struct { UINT f; const char *n; } pw[] = { { 0, "0" }, { PW_CLIENTONLY, "CLIENTONLY" },
            { PW_RENDERFULLCONTENT, "RENDERFULLCONTENT" }, { PW_CLIENTONLY | PW_RENDERFULLCONTENT, "CLIENTONLY|RENDERFULLCONTENT" } };
        POINT p = { 158, 100 }; RECT wr;
        for (i = 0; i < ARRAYSIZE(pw); i++)
        {
            HBRUSH mag = CreateSolidBrush( RGB(255,0,255) ); int x, y; FillRect( dc, &r, mag ); DeleteObject( mag );
            if (pw[i].f & PW_CLIENTONLY) { MapWindowPoints( par, top, &p, 1 ); x = p.x; y = p.y; p.x = 158; p.y = 100; }
            else { MapWindowPoints( par, 0, &p, 1 ); GetWindowRect( top, &wr ); x = p.x - wr.left; y = p.y - wr.top; p.x = 158; p.y = 100; }
            printf( "PrintWindow(top, %-28s) ret %d %s\n", pw[i].n, PrintWindow( top, dc, pw[i].f ), state( dc, x, y ) );
        }
    }
    DestroyWindow( top );
    return 0;
}
