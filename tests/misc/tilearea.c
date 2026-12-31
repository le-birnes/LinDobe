/* Run in native Wayland as the only tiled window on a Hyprland workspace
 * with outer gaps and a reserved top bar. Let the window open normally.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -o tilearea.exe tilearea.c -luser32 */
#include <windows.h>
#include <stdio.h>

int main(void)
{
    WNDCLASSA cls = {0};
    MONITORINFO before = {.cbSize = sizeof(before)}, after = {.cbSize = sizeof(after)};
    HWND window;
    HMONITOR monitor;
    RECT rect;
    MSG message;
    DWORD start;
    BOOL maximized;

    cls.lpfnWndProc = DefWindowProcA;
    cls.hInstance = GetModuleHandleA(NULL);
    cls.lpszClassName = "tilearea";
    cls.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    SetProcessDPIAware();
    if (!RegisterClassA(&cls)) return 2;
    window = CreateWindowA(cls.lpszClassName, "Wayland tile work area", WS_OVERLAPPEDWINDOW,
                           CW_USEDEFAULT, CW_USEDEFAULT, 640, 480, NULL, NULL, cls.hInstance, NULL);
    if (!window) return 2;

    monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoA(monitor, &before)) return 2;
    ShowWindow(window, SW_SHOWNORMAL);
    start = GetTickCount();
    while (GetTickCount() - start < 4000)
    {
        while (PeekMessageA(&message, NULL, 0, 0, PM_REMOVE))
            DispatchMessageA(&message);
        MsgWaitForMultipleObjects(0, NULL, FALSE, 20, QS_ALLINPUT);
    }

    if (!GetWindowRect(window, &rect) || !GetMonitorInfoA(monitor, &after) ||
        MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST) != monitor ||
        (rect.right - rect.left == 640 && rect.bottom - rect.top == 480))
    {
        puts("Test setup needs a tiled resize on the original monitor.");
        return 2;
    }
    maximized = IsZoomed(window);
    printf("Tile size %ldx%ld, maximized %d, work area changed %d\n",
           rect.right - rect.left, rect.bottom - rect.top, maximized,
           !EqualRect(&before.rcWork, &after.rcWork));
    DestroyWindow(window);
    return maximized || !EqualRect(&before.rcWork, &after.rcWork);
}
