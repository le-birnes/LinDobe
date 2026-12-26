/* Greyed-out text and Lightroom Classic's own colours in different palettes (patches 0343 and 0344).
 * Sets the system colours of the session for a moment, draws into a window and reads the pixels back.
 * greytext.exe:  a greyed-out text is embossed only with a highlight lighter and a shadow darker than the face, else it is
 *                drawn once in the grey text colour.
 * The same program under the name lightroom.exe, in a dark palette: black text is drawn in the button text colour, also
 * if the program never set a colour, but GetTextColor still says black and a copied mask keeps its colours.
 * Prints FAIL lines and a count.
 * x86_64-w64-mingw32-gcc -O2 -Wall -o greytext.exe greytext.c -lgdi32 -luser32 ; cp greytext.exe lightroom.exe */
#include <windows.h>
#include <stdio.h>
#include <string.h>

static const int index[] = { COLOR_BTNFACE, COLOR_BTNHIGHLIGHT, COLOR_BTNSHADOW, COLOR_GRAYTEXT, COLOR_BTNTEXT, COLOR_WINDOW, COLOR_WINDOWTEXT };
static const struct { const char *name; COLORREF color[7]; BOOL embossed, dark; } palettes[] =
{
    { "Wine's classic", { RGB(212,208,200), RGB(255,255,255), RGB(128,128,128), RGB(128,128,128), RGB(0,0,0), RGB(255,255,255), RGB(0,0,0) }, TRUE },
    { "light", { RGB(243,243,243), RGB(255,255,255), RGB(166,166,166), RGB(106,106,106), RGB(0,0,0), RGB(255,255,255), RGB(0,0,0) }, TRUE },
    { "light with dark lines", { RGB(245,245,245), RGB(35,35,35), RGB(35,35,35), RGB(106,106,106), RGB(0,0,0), RGB(255,255,255), RGB(0,0,0) }, FALSE },
    { "dark", { RGB(45,45,47), RGB(80,80,82), RGB(95,95,97), RGB(130,130,130), RGB(225,225,225), RGB(36,36,38), RGB(225,225,225) }, FALSE, TRUE },
};
static int failures;

static int count( HDC hdc, COLORREF color )
{
    int x, y, n = 0;
    for (y = 0; y < 60; y++) for (x = 0; x < 200; x++) if (GetPixel( hdc, x, y ) == color) n++;
    return n;
}

static void check( const char *palette, const char *what, BOOL ok )
{
    printf( "%-22s %s%s\n", palette, what, ok ? "" : "  FAIL" );
    if (!ok) failures++;
}

static void clear( HWND hwnd, HDC hdc )
{
    RECT rect;
    GetClientRect( hwnd, &rect );
    FillRect( hdc, &rect, GetSysColorBrush( COLOR_BTNFACE ));
}

int main( int argc, char **argv )
{
    HFONT font = CreateFontA( -28, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, NONANTIALIASED_QUALITY, 0, "Tahoma" );
    BOOL lightroom = strstr( argv[0], "lightroom" ) != NULL;
    COLORREF saved[7];
    unsigned int i, j;
    HWND hwnd;

    for (i = 0; i < 7; i++) saved[i] = GetSysColor( index[i] );
    hwnd = CreateWindowA( "Static", "greytext", WS_POPUP | WS_VISIBLE, 40, 40, 200, 60, 0, 0, 0, 0 );
    for (i = 0; i < ARRAYSIZE(palettes); i++)
    {
        const COLORREF *color = palettes[i].color;
        const char *name = palettes[i].name;
        HDC hdc;
        MSG msg;

        SetSysColors( 7, index, color );
        for (j = 0; j < 20; j++) { while (PeekMessageA( &msg, 0, 0, 0, PM_REMOVE )) DispatchMessageA( &msg ); Sleep( 10 ); }
        hdc = GetDC( hwnd );
        SelectObject( hdc, font );
        SetBkMode( hdc, TRANSPARENT );

        if (lightroom)
        {
            clear( hwnd, hdc );
            TextOutA( hdc, 10, 10, "HHHHH", 5 );
            check( name, "text without a colour of its own can be read", count( hdc, palettes[i].dark ? color[4] : RGB(0,0,0) ) > 100 );
        }

        clear( hwnd, hdc );
        DrawStateA( hdc, 0, NULL, (LPARAM)"HHHHH", 5, 10, 10, 180, 40, DST_TEXT | DSS_DISABLED );
        if (palettes[i].embossed)
            check( name, "greyed-out text is embossed", count( hdc, color[1] ) > 100 && count( hdc, color[2] ) > 100 );
        else
            check( name, "greyed-out text is flat and grey", count( hdc, color[3] ) > 100 &&
                   count( hdc, color[0] ) + count( hdc, color[3] ) == 200 * 60 );

        if (lightroom)
        {
            COLORREF text = palettes[i].dark ? color[4] : RGB(0,0,0);

            clear( hwnd, hdc );
            SetTextColor( hdc, RGB(200,0,0) );
            SetTextColor( hdc, RGB(0,0,0) );
            check( name, "black stays black for the program", GetTextColor( hdc ) == RGB(0,0,0) );
            TextOutA( hdc, 10, 10, "HHHHH", 5 );
            check( name, "black text can be read", count( hdc, text ) > 100 );
            clear( hwnd, hdc );
            SetTextColor( hdc, RGB(200,0,0) );
            TextOutA( hdc, 10, 10, "HHHHH", 5 );
            check( name, "red text stays red", count( hdc, RGB(200,0,0) ) > 100 );
        }
        ReleaseDC( hwnd, hdc );
    }
    SetSysColors( 7, index, saved );
    printf( "%d failures\n", failures );
    return failures;
}
