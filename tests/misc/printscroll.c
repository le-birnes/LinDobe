/* printscroll: #63 black strips. Acrobat's dimmer shows a picture of its main window; under Wine the picture is black
 * where the main window has ScrollBar child controls (17 px wide), even a hidden one. A main window (white) with two
 * child views, each with a vertical ScrollBar control: the right one visible, the left one hidden. The window is
 * captured with PrintWindow(0), PrintWindow(PW_RENDERFULLCONTENT), WM_PRINT (PRF_CHILDREN|PRF_CLIENT|PRF_NONCLIENT|
 * PRF_ERASEBKGND) and BitBlt from GetWindowDC into a magenta bitmap; prints the colour in the middle of each
 * scrollbar's rectangle (magenta: nothing drew there; Acrobat's bitmap starts black, hence black strips).
 * Build: x86_64-w64-mingw32-gcc -O2 -o printscroll.exe printscroll.c -luser32 -lgdi32 */
#include <windows.h>
#include <stdio.h>

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_ERASEBKGND) { RECT r; GetClientRect(w, &r); FillRect((HDC)wp, &r, GetStockObject(WHITE_BRUSH)); return 1; }
    return DefWindowProcA(w, m, wp, lp);
}

static HWND main_wnd, vis_sb, hid_sb;

static void report(const char *how, HDC dc, HWND sb)
{
    RECT r; POINT p; COLORREF c;
    GetWindowRect(sb, &r);
    p.x = (r.left + r.right) / 2; p.y = (r.top + r.bottom) / 2;
    { RECT wr; GetWindowRect(main_wnd, &wr); p.x -= wr.left; p.y -= wr.top; }
    c = GetPixel(dc, p.x, p.y);
    printf("  %-22s %s scrollbar: %02x%02x%02x\n", how, sb == vis_sb ? "visible" : "hidden ",
           GetRValue(c), GetGValue(c), GetBValue(c));
}

static void capture(const char *how, int kind)
{
    RECT wr; HDC sdc = GetDC(0), mdc = CreateCompatibleDC(sdc); HBITMAP bmp;
    GetWindowRect(main_wnd, &wr);
    bmp = CreateCompatibleBitmap(sdc, wr.right - wr.left, wr.bottom - wr.top);
    SelectObject(mdc, bmp);
    { HBRUSH b = CreateSolidBrush(RGB(255, 0, 255)); RECT f = {0, 0, wr.right - wr.left, wr.bottom - wr.top};
      FillRect(mdc, &f, b); DeleteObject(b); } /* magenta: a pixel nobody drew stays magenta */
    if (kind == 0) PrintWindow(main_wnd, mdc, 0);
    else if (kind == 1) PrintWindow(main_wnd, mdc, 2);
    else if (kind == 2) SendMessageA(main_wnd, WM_PRINT, (WPARAM)mdc, PRF_CHILDREN | PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND);
    else { HDC wdc = GetWindowDC(main_wnd); BitBlt(mdc, 0, 0, wr.right - wr.left, wr.bottom - wr.top, wdc, 0, 0, SRCCOPY); ReleaseDC(main_wnd, wdc); }
    report(how, mdc, vis_sb); report(how, mdc, hid_sb);
    DeleteDC(mdc); DeleteObject(bmp); ReleaseDC(0, sdc);
}

int main(void)
{
    WNDCLASSA wc = {0}; HWND left, right; MSG msg; DWORD end;
    wc.lpfnWndProc = proc; wc.lpszClassName = "printscroll"; wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    RegisterClassA(&wc);
    main_wnd = CreateWindowA("printscroll", "printscroll", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, 100, 100, 900, 600, 0, 0, 0, 0);
    left = CreateWindowA("printscroll", "", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 0, 0, 240, 540, main_wnd, 0, 0, 0);
    right = CreateWindowA("printscroll", "", WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 260, 0, 600, 540, main_wnd, 0, 0, 0);
    hid_sb = CreateWindowA("SCROLLBAR", "", WS_CHILD | SBS_VERT, 223, 0, 17, 540, left, 0, 0, 0);
    vis_sb = CreateWindowA("SCROLLBAR", "", WS_CHILD | WS_VISIBLE | SBS_VERT, 583, 0, 17, 540, right, 0, 0, 0);
    SetScrollRange(vis_sb, SB_CTL, 0, 100, FALSE); SetScrollPos(vis_sb, SB_CTL, 0, FALSE);
    ShowWindow(main_wnd, SW_SHOW); UpdateWindow(main_wnd);
    end = GetTickCount() + 1500;
    while (GetTickCount() < end) { while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) DispatchMessageA(&msg); Sleep(10); }
    { HDC sdc = GetDC(0); RECT r; COLORREF c; GetWindowRect(vis_sb, &r);
      c = GetPixel(sdc, (r.left + r.right) / 2, (r.top + r.bottom) / 2); ReleaseDC(0, sdc);
      printf("on screen (Wine's view) visible scrollbar: %02x%02x%02x\n", GetRValue(c), GetGValue(c), GetBValue(c)); }
    printf("magenta ff00ff = not drawn into the picture. Windows: the visible scrollbar is drawn (its track colour),\n"
           "the hidden one shows the view's white background.\n");
    capture("PrintWindow(0)", 0);
    capture("PrintWindow(FULL)", 1);
    capture("WM_PRINT", 2);
    capture("BitBlt(GetWindowDC)", 3);
    {
        HWND sbs[2] = {vis_sb, hid_sb}; int i;
        for (i = 0; i < 2; i++)
        {
            HDC sdc = GetDC(0), mdc = CreateCompatibleDC(sdc), cdc; HBITMAP bmp = CreateCompatibleBitmap(sdc, 17, 540);
            HBRUSH b = CreateSolidBrush(RGB(255, 0, 255)); RECT f = {0, 0, 17, 540}; COLORREF c;
            SelectObject(mdc, bmp); FillRect(mdc, &f, b); DeleteObject(b);
            cdc = GetDC(sbs[i]); BitBlt(mdc, 0, 0, 17, 540, cdc, 0, 0, SRCCOPY); ReleaseDC(sbs[i], cdc);
            c = GetPixel(mdc, 8, 270);
            printf("  %-22s %s scrollbar: %02x%02x%02x\n", "BitBlt(GetDC(sb))", i ? "hidden " : "visible",
                   GetRValue(c), GetGValue(c), GetBValue(c));
            cdc = GetDCEx(GetParent(sbs[i]), 0, DCX_CACHE | DCX_WINDOW); {
            RECT r, pr; GetWindowRect(sbs[i], &r); GetWindowRect(GetParent(sbs[i]), &pr);
            FillRect(mdc, &f, GetStockObject(BLACK_BRUSH));
            BitBlt(mdc, 0, 0, 17, 540, cdc, r.left - pr.left, r.top - pr.top, SRCCOPY); }
            ReleaseDC(GetParent(sbs[i]), cdc);
            c = GetPixel(mdc, 8, 270);
            printf("  %-22s %s scrollbar: %02x%02x%02x\n", "BitBlt(parent DC)", i ? "hidden " : "visible",
                   GetRValue(c), GetGValue(c), GetBValue(c));
            DeleteDC(mdc); DeleteObject(bmp); ReleaseDC(0, sdc);
        }
    }
    return 0;
}
