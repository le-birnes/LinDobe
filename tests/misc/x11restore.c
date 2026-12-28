/* Reproduce an app that changes its frame during activation (e.g. Lightroom).
 * Run in an isolated Wine prefix and use the desktop's X11 minimise/activate.
 * x86_64-w64-mingw32-gcc -O2 -Wall -o x11restore.exe x11restore.c -luser32
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>

static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    /* Refresh the frame while the restore command is being dispatched but
     * before DefWindowProc has cleared the minimized Win32 style. */
    if (msg == WM_SYSCOMMAND && IsIconic(w) &&
        ((wp & 0xfff0) == SC_RESTORE || (wp & 0xfff0) == SC_MAXIMIZE))
    {
        unsigned int i;
        for (i = 0; i < 4; ++i)
        {
            SetWindowPos(w, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            Sleep(5);
        }
        fprintf(stderr, "restore command, iconic=%d\n", IsIconic(w));
    }
    if (msg == WM_NCACTIVATE)
        SetWindowPos(w, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    if (msg == WM_CLOSE) { DestroyWindow(w); return 0; }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcA(w, msg, wp, lp);
}

int main(int argc, char **argv)
{
    WNDCLASSA wc = {0};
    HWND w;
    MSG msg;
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "DottiX11RestoreProbe";
    if (!RegisterClassA(&wc)) return 1;
    w = CreateWindowA(wc.lpszClassName, wc.lpszClassName, WS_OVERLAPPEDWINDOW,
                      50, 50, 800, 600, NULL, NULL, wc.hInstance, NULL);
    if (!w) return 2;
    ShowWindow(w, argc > 1 && !strcmp(argv[1], "normal") ? SW_SHOWNORMAL : SW_SHOWMAXIMIZED);
    while (GetMessageA(&msg, NULL, 0, 0) > 0) DispatchMessageA(&msg);
    return 0;
}
