/* popmenu: open an ordinary Win32 popup menu (TrackPopupMenuEx, class #32768) N times at x,y and close it after
 * 300 ms, with 300 ms between, so a screen watcher can see whether the menu ever shows black before it is drawn
 * (public #64: "black behind the document-tab context menus"; Photoshop's tab menu is such a menu).
 * Usage: popmenu.exe [N] [x] [y]   Build: x86_64-w64-mingw32-gcc -O2 -o popmenu.exe popmenu.c -mwindows -luser32 */
#include <windows.h>
#include <stdlib.h>
static HWND hwnd;
static void CALLBACK end_menu( HWND h, UINT m, UINT_PTR id, DWORD t ) { KillTimer( h, id ); EndMenu(); }
int WINAPI WinMain( HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show )
{
    int n = __argc > 1 ? atoi( __argv[1] ) : 20, x = __argc > 2 ? atoi( __argv[2] ) : 400, y = __argc > 3 ? atoi( __argv[3] ) : 300, i;
    HMENU menu = CreatePopupMenu();
    static const char *items[] = { "Consolidate All to Here", "Close", "Close All", "Close Others", "Move to New Window",
                                   "New Document...", "Open Document...", "Reveal in Explorer", "Enable Content Credentials" };
    WNDCLASSA wc = { 0, DefWindowProcA, 0, 0, inst, 0, LoadCursor( 0, IDC_ARROW ), CreateSolidBrush( RGB(40, 40, 40) ), 0, "popmenu" };
    MSG msg;
    for (i = 0; i < 9; i++) AppendMenuA( menu, MF_STRING, 100 + i, items[i] );
    RegisterClassA( &wc );
    hwnd = CreateWindowA( "popmenu", "popmenu", WS_POPUP | WS_VISIBLE, x - 200, y - 150, 800, 600, 0, 0, inst, 0 );
    Sleep( 1500 );
    while (PeekMessageA( &msg, 0, 0, 0, PM_REMOVE )) DispatchMessageA( &msg );
    for (i = 0; i < n; i++)
    {
        SetForegroundWindow( hwnd );
        SetTimer( hwnd, 1, 300, end_menu );
        TrackPopupMenuEx( menu, TPM_LEFTALIGN | TPM_TOPALIGN, x, y, hwnd, NULL );
        Sleep( 300 );
        while (PeekMessageA( &msg, 0, 0, 0, PM_REMOVE )) DispatchMessageA( &msg );
    }
    return 0;
}
