/* asiantext.c: Japanese, Chinese and Korean text in fonts that lack these letters
 *
 *   asiantext.exe [OUT.bmp]
 *
 * Draws words in the four writing systems with the fonts that dialogs, menus and programs ask for, once with TextOut
 * and once as an edit field does it (ScriptStringAnalyse with SSA_LINK | SSA_FALLBACK | SSA_GLYPHS), and counts
 *
 *   boxes    two different letters look the same, so the font system had no letter for them (patch 0372)
 *   nothing  the word leaves no pixel at all (patch 0372)
 *   differs  an edit field shows the word in another font than TextOut does (patch 0369)
 *
 * Needs a font with these letters on the computer, for example Noto Sans CJK. Exit code 0 means no fault.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -municode -o asiantext.exe asiantext.c -lgdi32 -luser32 -lusp10
 */
#include <windows.h>
#include <usp10.h>
#include <stdio.h>

#define W 240
#define H 48

static const struct { const char *name; const WCHAR *text; } words[] =
{
    { "ja",    L"\x65e5\x672c\x8a9e\x30d5\x30a1\x30a4\x30eb\x3092\x958b\x304f" },
    { "zh-CN", L"\x7b80\x4f53\x4e2d\x6587\x6253\x5f00\x56fe\x7247" },
    { "zh-TW", L"\x7e41\x9ad4\x4e2d\x6587\x958b\x555f\x5716\x7247" },
    { "ko",    L"\xd55c\xad6d\xc5b4\xd30c\xc77c\xc5f4\xae30" },
};
static const WCHAR *fonts[] =
{
    L"MS Shell Dlg", L"MS Shell Dlg 2", L"Tahoma", L"Segoe UI", L"Microsoft Sans Serif", L"Arial", L"Times New Roman",
    L"Courier New", L"Verdana", L"MS UI Gothic", L"Yu Gothic UI", L"Microsoft YaHei UI", L"Microsoft JhengHei UI",
    L"Malgun Gothic",
};

static HDC dc;
static DWORD *bits;

static void clear( void )
{
    RECT all = { 0, 0, W, H };
    FillRect( dc, &all, GetStockObject( WHITE_BRUSH ));
}

static int ink( const DWORD *p )
{
    int i, n = 0;
    for (i = 0; i < W * H; i++) if ((p[i] & 0xffffff) != 0xffffff) n++;
    return n;
}

static void keep( DWORD *copy )
{
    GdiFlush();
    memcpy( copy, bits, W * H * 4 );
}

static BOOL like_an_edit_field( const WCHAR *text, int len, SIZE *size )
{
    SCRIPT_STRING_ANALYSIS ssa;

    if (FAILED( ScriptStringAnalyse( dc, text, len, len * 3 / 2 + 16, -1, SSA_LINK | SSA_FALLBACK | SSA_GLYPHS, -1,
                                     NULL, NULL, NULL, NULL, NULL, &ssa ))) return FALSE;
    *size = *ScriptString_pSize( ssa );
    ScriptStringOut( ssa, 4, 8, 0, NULL, 0, 0, FALSE );
    ScriptStringFree( &ssa );
    return TRUE;
}

int wmain( int argc, WCHAR **argv )
{
    BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB } };
    static DWORD plain[W * H], edit[W * H], one[W * H], two[W * H];
    int f, w, boxes = 0, nothing = 0, differs = 0, done = 0;
    int pw = W * ARRAYSIZE(words) * 2, ph = H * ARRAYSIZE(fonts);
    DWORD *picture = calloc( pw * ph, 4 );
    WCHAR locale[85] = L"";

    GetUserDefaultLocaleName( locale, ARRAYSIZE(locale) );
    dc = CreateCompatibleDC( 0 );
    SelectObject( dc, CreateDIBSection( dc, &bi, DIB_RGB_COLORS, (void **)&bits, 0, 0 ));
    SetBkMode( dc, TRANSPARENT );
    printf( "system language %ls, code page %u\n", locale, GetACP() );

    for (f = 0; f < ARRAYSIZE(fonts); f++)
    {
        HFONT font = CreateFontW( -20, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, fonts[f] );
        HGDIOBJ old = SelectObject( dc, font );

        for (w = 0; w < ARRAYSIZE(words); w++)
        {
            const WCHAR *text = words[w].text;
            int y, len = lstrlenW( text );
            SIZE size, size2 = { 0, 0 };
            const char *fault = "";

            clear(); TextOutW( dc, 4, 8, text, 1 ); keep( one );
            clear(); TextOutW( dc, 4, 8, text + 1, 1 ); keep( two );
            clear(); TextOutW( dc, 4, 8, text, len ); keep( plain );
            GetTextExtentPoint32W( dc, text, len, &size );
            clear(); like_an_edit_field( text, len, &size2 ); keep( edit );

            if (!ink( plain )) { nothing++; fault = "nothing"; }
            else if (!memcmp( one, two, sizeof(one) )) { boxes++; fault = "boxes"; }
            else if (memcmp( plain, edit, sizeof(plain) )) { differs++; fault = "differs"; }
            if (*fault) printf( "%-24ls %-6s %-8s TextOut %ldx%ld, edit field %ldx%ld\n", fonts[f], words[w].name, fault,
                                size.cx, size.cy, size2.cx, size2.cy );
            done++;
            for (y = 0; y < H; y++)
            {
                memcpy( picture + (f * H + y) * pw + w * 2 * W, plain + y * W, W * 4 );
                memcpy( picture + (f * H + y) * pw + (w * 2 + 1) * W, edit + y * W, W * 4 );
            }
        }
        SelectObject( dc, old );
        DeleteObject( font );
    }
    printf( "%d words: %d boxes, %d nothing, %d other font in edit fields\n", done, boxes, nothing, differs );

    if (argc > 1)
    {
        BITMAPFILEHEADER fh = { 0x4d42, sizeof(fh) + sizeof(BITMAPINFOHEADER) + pw * ph * 4, 0, 0,
                                sizeof(fh) + sizeof(BITMAPINFOHEADER) };
        HANDLE file = CreateFileW( argv[1], GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, 0 );
        DWORD n;

        bi.bmiHeader.biWidth = pw; bi.bmiHeader.biHeight = -ph;
        WriteFile( file, &fh, sizeof(fh), &n, NULL );
        WriteFile( file, &bi.bmiHeader, sizeof(BITMAPINFOHEADER), &n, NULL );
        WriteFile( file, picture, pw * ph * 4, &n, NULL );
        CloseHandle( file );
    }
    return boxes + nothing + differs != 0;
}
