/* Reading the screen (GetDC(0)): what a color picker and a screen capture get. Patch 0377.
 * Shows four small windows for two seconds. x86_64-w64-mingw32-gcc -o screenread.exe screenread.c -lgdi32 -luser32 */
#include <windows.h>
#include <stdio.h>

static int bad;
static HWND win( int x, int y, int w, int h, DWORD ex, COLORREF c )
{
    WNDCLASSA wc = { 0, DefWindowProcA, 0, 0, GetModuleHandleA(0), 0, 0, CreateSolidBrush(c) };
    char name[20]; HWND hwnd;
    sprintf( name, "screenread%06lx", c ); wc.lpszClassName = name; RegisterClassA( &wc );
    hwnd = CreateWindowExA( ex | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, name, name, WS_POPUP, x, y, w, h, 0, 0, wc.hInstance, 0 );
    return hwnd;
}
static void show( HWND h ) { ShowWindow( h, SW_SHOWNOACTIVATE ); UpdateWindow( h ); }
static void wait( DWORD ms ) { DWORD end = GetTickCount() + ms; MSG m; while ((int)(end - GetTickCount()) > 0) { while (PeekMessageA( &m, 0, 0, 0, PM_REMOVE )) DispatchMessageA( &m ); Sleep( 5 ); } }
static void check( const char *what, int x, int y, COLORREF want )
{
    HDC s = GetDC( 0 ); COLORREF c = GetPixel( s, x, y ); int i, ok = 1;
    for (i = 0; i < 24; i += 8) if (abs( (int)((c >> i) & 255) - (int)((want >> i) & 255) ) > 2) ok = 0;
    printf( "%s %-46s %06lx, expected %06lx (BGR)\n", ok ? "ok  " : "FAIL", what, c, want ); bad += !ok; ReleaseDC( 0, s );
}
int main(void)
{
    int x = 300, y = 300, w, h; HWND a, b, c, d; HDC s, m; HBITMAP bmp; DWORD t; BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    BITMAPINFO bi = { { sizeof(bi.bmiHeader), 60, -60, 1, 32 } }; DWORD *bits; POINT p = { 0, 0 }; SIZE sz = { 60, 60 }; int i;

    SetProcessDpiAwarenessContext( DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 );
    a = win( x, y, 400, 300, 0, RGB(200,40,20) ); show( a );
    b = win( x + 20, y + 20, 100, 100, 0, RGB(20,160,60) ); show( b );                       /* over it */
    c = win( x + 140, y + 20, 100, 100, WS_EX_LAYERED, RGB(0,0,250) );
    SetLayeredWindowAttributes( c, 0, 128, LWA_ALPHA ); show( c );                           /* half transparent */
    d = win( x + 260, y + 20, 100, 100, 0, RGB(250,250,0) );
    SetWindowRgn( d, CreateRectRgn( 0, 0, 100, 50 ), FALSE ); show( d );                     /* its upper half only */
    { HWND e = win( x + 20, y + 180, 60, 60, WS_EX_LAYERED, 0 ); POINT at = { x + 20, y + 180 };
      s = GetDC( 0 ); m = CreateCompatibleDC( s ); bmp = CreateDIBSection( m, &bi, 0, (void **)&bits, 0, 0 ); SelectObject( m, bmp );
      for (i = 0; i < 3600; i++) bits[i] = i % 60 < 30 ? 0 : 0x80008000;                     /* left clear, right half green */
      UpdateLayeredWindow( e, s, &at, &sz, m, &p, 0, &bf, ULW_ALPHA ); show( e ); DeleteDC( m ); }
    wait( 1500 );
    check( "a window", x + 10, y + 150, RGB(200,40,20) );
    check( "a window over it", x + 70, y + 70, RGB(20,160,60) );
    check( "a half transparent one", x + 190, y + 70, RGB(100,20,135) );
    check( "a window with a region, inside", x + 310, y + 40, RGB(250,250,0) );
    check( "a window with a region, outside", x + 310, y + 100, RGB(200,40,20) );
    check( "per-pixel transparency, clear", x + 30, y + 210, RGB(200,40,20) );
    check( "per-pixel transparency, half", x + 65, y + 210, RGB(100,148,10) );
    SetWindowPos( a, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE ); wait( 500 );
    check( "raised over the others", x + 70, y + 70, RGB(200,40,20) );

    w = GetSystemMetrics( SM_CXSCREEN ); h = GetSystemMetrics( SM_CYSCREEN );
    m = CreateCompatibleDC( s ); bmp = CreateCompatibleBitmap( s, w, h ); SelectObject( m, bmp );
    t = GetTickCount(); for (i = 0; i < 5; i++) BitBlt( m, 0, 0, w, h, s, 0, 0, SRCCOPY | CAPTUREBLT );
    printf( "     whole screen %dx%d: %lu ms\n", w, h, (GetTickCount() - t) / 5 );
    check( "off the screen does not crash", -5, -5, CLR_INVALID );
    t = GetTickCount(); for (i = 0; i < 200; i++) GetPixel( s, x + 10, y + 150 );
    printf( "     one pixel: %.2f ms\n%s\n", (GetTickCount() - t) / 200.0, bad ? "FAILED" : "all ok" );
    return bad;
}
