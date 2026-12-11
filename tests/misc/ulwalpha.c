/* ulwalpha: a per-pixel-alpha layered popup (UpdateLayeredWindow, ULW_ALPHA, premultiplied BGRA) over a blue window:
 * left third alpha 0 (clear), a 16 px band at alpha 24 (faint), middle alpha 128 (half), right third alpha 255.
 * #63: Acrobat's dimmer, where Wine showed two black strips and no dimming. On Windows: clear | faint dark band |
 * half-dark | black. argv[2] = 1 adds WS_EX_TOOLWINDOW (an unmanaged popup under patch 0239). Look at the screen. Build: x86_64-w64-mingw32-gcc -O2 -o ulwalpha.exe ulwalpha.c -luser32 -lgdi32 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT)
    {
        PAINTSTRUCT ps; RECT r; HDC dc = BeginPaint(w, &ps); HBRUSH b = CreateSolidBrush(RGB(40, 90, 200));
        GetClientRect(w, &r); FillRect(dc, &r, b); DeleteObject(b); EndPaint(w, &ps);
        return 0;
    }
    if (m == WM_DESTROY && !GetWindow(w, GW_OWNER)) PostQuitMessage(0);
    return DefWindowProcA(w, m, wp, lp);
}

int main(int argc, char **argv)
{
    int secs = argc > 1 ? atoi(argv[1]) : 12, x, y, W = 900, H = 600;
    WNDCLASSA wc = {0}; HWND main, dim; POINT tl = {0, 0}, src = {0, 0}; SIZE sz = {W, H};
    BITMAPINFO bi = {{sizeof(BITMAPINFOHEADER), W, -H, 1, 32}}; DWORD *bits; HBITMAP bmp; HDC sdc, mdc;
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA}; MSG msg; DWORD end;
    wc.lpfnWndProc = proc; wc.lpszClassName = "ulwalpha"; RegisterClassA(&wc);
    main = CreateWindowA("ulwalpha", "ulwalpha main", WS_OVERLAPPEDWINDOW, 100, 100, W + 16, H + 39, 0, 0, 0, 0);
    ShowWindow(main, SW_SHOW); UpdateWindow(main);
    ClientToScreen(main, &tl);
    sdc = GetDC(0); mdc = CreateCompatibleDC(sdc);
    bmp = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, (void **)&bits, 0, 0); SelectObject(mdc, bmp);
    for (y = 0; y < H; y++) for (x = 0; x < W; x++)
    {
        BYTE a = x < 300 ? 0 : x < 316 ? 24 : x < 600 ? 128 : 255;
        bits[y * W + x] = (DWORD)a << 24; /* black, premultiplied: colour 0 */
    }
    dim = CreateWindowExA(WS_EX_LAYERED | (argc > 2 && atoi(argv[2]) ? WS_EX_TOOLWINDOW : 0), "ulwalpha", "", WS_POPUP, tl.x, tl.y, W, H, main, 0, 0, 0);
    printf("ULW %d\n", UpdateLayeredWindow(dim, sdc, &tl, &sz, mdc, &src, 0, &bf, ULW_ALPHA)); fflush(stdout);
    ShowWindow(dim, SW_SHOWNA);
    end = GetTickCount() + secs * 1000;
    while (GetTickCount() < end)
    {
        while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) DispatchMessageA(&msg);
        Sleep(10);
    }
    return 0;
}
