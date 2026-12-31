/* widechild.c : a child window wider than 32767 pixels, scrolled to its far end by moving it, as Lightroom's
 * filmstrip does. Prints ok/FAIL per check, exit code = number of failures.
 * Build: x86_64-w64-mingw32-gcc -o widechild.exe widechild.c -lgdi32 */
#include <windows.h>
#include <stdio.h>
#define W 60000
#define CELL 100
static int fails, painted_max, click_x = -1, click_raw = -1;
static void check(int ok, const char *what, long got, long want)
{
    printf("%s %-34s got %ld, want %ld\n", ok ? "ok  " : "FAIL", what, got, want);
    fails += !ok; fflush(stdout);
}
static COLORREF color(int cell) { return RGB(40 + cell % 5 * 40, 40 + cell % 7 * 30, 40 + cell % 3 * 80); }
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    if (m == WM_PAINT && GetParent(h))
    {
        PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
        for (int c = ps.rcPaint.left / CELL; c * CELL < ps.rcPaint.right; c++)
        {
            RECT r = {c * CELL, 0, (c + 1) * CELL, 100}; HBRUSH b = CreateSolidBrush(color(c));
            FillRect(dc, &r, b); DeleteObject(b);
        }
        if (ps.rcPaint.right > painted_max) painted_max = ps.rcPaint.right;
        EndPaint(h, &ps); return 0;
    }
    if (m == WM_LBUTTONDOWN && GetParent(h))
    {
        DWORD pos = GetMessagePos(); POINT p = {(short)LOWORD(pos), (short)HIWORD(pos)};
        ScreenToClient(h, &p); click_x = p.x; click_raw = LOWORD(l); return 0;
    }
    return DefWindowProcA(h, m, w, l);
}
static void pump(int ms)
{
    DWORD e = GetTickCount() + ms; MSG m;
    do { while (PeekMessageA(&m, 0, 0, 0, PM_REMOVE)) DispatchMessageA(&m); Sleep(10); } while (GetTickCount() < e);
}
int main(void)
{
    WNDCLASSA wc = {0}; RECT r, pr; POINT p; HWND top, clip, child; HDC dc; INPUT in = {0};
    SetProcessDPIAware();
    wc.lpfnWndProc = proc; wc.lpszClassName = "widechild"; wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    RegisterClassA(&wc);
    top = CreateWindowA("widechild", "widechild", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE, 50, 50, 800, 300, 0, 0, 0, 0);
    if (!top) { puts("no window, start again"); return 99; }
    clip = CreateWindowA("static", "", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 20, 20, 700, 100, top, 0, 0, 0);
    child = CreateWindowA("widechild", "strip", WS_CHILD | WS_VISIBLE, 0, 0, 500, 100, clip, 0, 0, 0);
    pump(500);
    SetWindowPos(child, 0, 0, 0, W, 100, SWP_NOZORDER | SWP_NOMOVE);
    GetClientRect(child, &r); check(r.right == W, "width after SetWindowPos", r.right, W);
    MoveWindow(child, 0, 0, W, 100, TRUE);
    GetClientRect(child, &r); check(r.right == W, "width after MoveWindow", r.right, W);
    /* in steps, so that the move copies what stays visible */
    for (int x = 0; x > 700 - W; x -= 997) SetWindowPos(child, 0, x, 0, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
    SetWindowPos(child, 0, 700 - W, 0, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
    pump(500);
    GetWindowRect(child, &r); GetWindowRect(clip, &pr);
    check(r.left - pr.left == 700 - W, "position at the far end", r.left - pr.left, 700 - W);
    check(r.right == pr.right, "right edge meets the parent's", r.right, pr.right);
    check(painted_max == W, "painted up to", painted_max, W);
    dc = GetDC(clip);
    for (int x = 50; x < 700; x += 100)
        check(GetPixel(dc, x, 50) == color((W - 700 + x) / CELL), "colour on screen", GetPixel(dc, x, 50), color((W - 700 + x) / CELL));
    ReleaseDC(clip, dc);
    p.x = pr.left + 650; p.y = pr.top + 50;
    check(WindowFromPoint(p) == child, "WindowFromPoint is the strip", WindowFromPoint(p) == child, 1);
    ScreenToClient(child, &p); check(p.x == W - 50, "ScreenToClient x", p.x, W - 50);
    SetForegroundWindow(top); SetCursorPos(pr.left + 650, pr.top + 50); pump(200);
    in.type = INPUT_MOUSE; in.mi.dwFlags = MOUSEEVENTF_LEFTDOWN; SendInput(1, &in, sizeof(in));
    in.mi.dwFlags = MOUSEEVENTF_LEFTUP; SendInput(1, &in, sizeof(in)); pump(400);
    check(click_x == W - 50, "click x from GetMessagePos", click_x, W - 50);
    check(click_raw == W - 50, "click x in the message (unsigned)", click_raw, W - 50);
    /* a toplevel window keeps the limit */
    SetWindowPos(top, 0, 0, 0, 40000, 300, SWP_NOZORDER | SWP_NOMOVE | SWP_NOREDRAW);
    GetWindowRect(top, &r); check(r.right - r.left <= 32767, "toplevel width stays limited", r.right - r.left, 32767);
    printf("%d failures\n", fails); return fails;
}
