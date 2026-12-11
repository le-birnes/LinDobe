/* sbprint: #63 black strips. Acrobat's dimmed copy of its window is black exactly where ScrollBar controls are.
 * Sends WM_PRINT and WM_PRINTCLIENT straight to a visible and a hidden vertical ScrollBar control, drawing into a
 * magenta bitmap, and prints the colour in the middle of the track and of the up arrow. Magenta: the scrollbar drew
 * nothing (Windows' scrollbar answers WM_PRINTCLIENT like WM_PAINT with that DC).
 * Build: x86_64-w64-mingw32-gcc -O2 -o sbprint.exe sbprint.c -luser32 -lgdi32 */
#include <windows.h>
#include <stdio.h>

static void probe( HWND sb, const char *what, UINT msg, LPARAM flags )
{
    HDC sdc = GetDC( 0 ), mdc = CreateCompatibleDC( sdc );
    HBITMAP bmp = CreateCompatibleBitmap( sdc, 17, 300 );
    HBRUSH magenta = CreateSolidBrush( RGB(255, 0, 255) );
    RECT all = { 0, 0, 17, 300 };
    COLORREF track, arrow;

    SelectObject( mdc, bmp );
    FillRect( mdc, &all, magenta );
    SendMessageA( sb, msg, (WPARAM)mdc, flags );
    track = GetPixel( mdc, 8, 150 );
    arrow = GetPixel( mdc, 8, 8 );
    printf( "%-8s %-14s track %06lx  arrow %06lx  %s\n", what, msg == WM_PRINT ? "WM_PRINT" : "WM_PRINTCLIENT",
            (unsigned long)track, (unsigned long)arrow,
            track == RGB(255, 0, 255) && arrow == RGB(255, 0, 255) ? "NOT DRAWN" : "drawn" );
    DeleteDC( mdc ); DeleteObject( bmp ); DeleteObject( magenta ); ReleaseDC( 0, sdc );
}

int main(void)
{
    HWND main = CreateWindowA( "STATIC", "sbprint", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 300, 400, 0, 0, 0, 0 );
    HWND vis = CreateWindowA( "SCROLLBAR", "", WS_CHILD | WS_VISIBLE | SBS_VERT, 10, 10, 17, 300, main, 0, 0, 0 );
    HWND hid = CreateWindowA( "SCROLLBAR", "", WS_CHILD | SBS_VERT, 60, 10, 17, 300, main, 0, 0, 0 );
    MSG msg;

    SetScrollRange( vis, SB_CTL, 0, 100, FALSE );
    SetScrollRange( hid, SB_CTL, 0, 100, FALSE );
    while (PeekMessageA( &msg, 0, 0, 0, PM_REMOVE )) DispatchMessageA( &msg );
    probe( vis, "visible", WM_PRINT, PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND | PRF_CHILDREN );
    probe( vis, "visible", WM_PRINTCLIENT, PRF_CLIENT );
    probe( hid, "hidden", WM_PRINT, PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND | PRF_CHILDREN );
    probe( hid, "hidden", WM_PRINTCLIENT, PRF_CLIENT );
    DestroyWindow( main );
    return 0;
}
