/* dimoverlay: Acrobat's "dimming" dialogs (issue #63). A main window, then an owned borderless popup over its client
 * area (the dimmer), then an owned captioned dialog created after it. On Windows the dialog is above the dimmer.
 * Under X the dimmer is an unmanaged (override-redirect) window and the dialog a managed one: if the dimmer stays
 * above, the dialog is drawn but hidden. Prints the Win32 order and, after 3 s, the colour at the dialog's centre
 * (GetPixel on the screen DC is Wine's view, so also look at the screen). Stays up for argv[2] seconds (default 15).
 * argv[1]: 0 = layered dimmer at alpha 128 (default), 1 = plain dimmer, 2 = no dimmer.
 * argv[3]: 1 = the main window also gets two narrow OpenGL child windows (a "divider" and a "scrollbar", drawn white),
 * which have X windows of their own, like the GPU-drawn parts of Acrobat's window (#63: black strips while dimmed).
 * Build: x86_64-w64-mingw32-gcc -O2 -o dimoverlay.exe dimoverlay.c -luser32 -lgdi32 -lopengl32 */
#include <windows.h>
#include <GL/gl.h>
#include <stdio.h>
#include <stdlib.h>

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT)
    {
        PAINTSTRUCT ps; RECT r; HDC dc = BeginPaint(w, &ps);
        HBRUSH b = CreateSolidBrush((COLORREF)GetWindowLongPtrA(w, GWLP_USERDATA));
        GetClientRect(w, &r); FillRect(dc, &r, b); DeleteObject(b); EndPaint(w, &ps);
        return 0;
    }
    if (m == WM_DESTROY && !GetWindow(w, GW_OWNER)) PostQuitMessage(0);
    return DefWindowProcA(w, m, wp, lp);
}

static LRESULT CALLBACK glproc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_CREATE)
    {
        PIXELFORMATDESCRIPTOR pfd = {sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
                                     PFD_TYPE_RGBA, 32};
        HDC dc = GetDC(w);
        SetPixelFormat(dc, ChoosePixelFormat(dc, &pfd), &pfd);
        SetWindowLongPtrA(w, GWLP_USERDATA, (LONG_PTR)wglCreateContext(dc));
        ReleaseDC(w, dc);
        SetTimer(w, 1, 50, NULL);
        return 0;
    }
    if (m == WM_PAINT || m == WM_TIMER)
    {
        PAINTSTRUCT ps; HDC dc = m == WM_PAINT ? BeginPaint(w, &ps) : GetDC(w);
        wglMakeCurrent(dc, (HGLRC)GetWindowLongPtrA(w, GWLP_USERDATA));
        glClearColor(1, 1, 1, 1); glClear(GL_COLOR_BUFFER_BIT); SwapBuffers(dc);
        if (m == WM_PAINT) EndPaint(w, &ps); else ReleaseDC(w, dc);
        return 0;
    }
    return DefWindowProcA(w, m, wp, lp);
}

static void pump(DWORD ms)
{
    DWORD end = GetTickCount() + ms; MSG msg;
    while (GetTickCount() < end)
    {
        while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        Sleep(10);
    }
}

static const char *name(HWND w, HWND main, HWND dim, HWND dlg)
{
    return w == main ? "main" : w == dim ? "dimmer" : w == dlg ? "dialog" : NULL;
}

int main(int argc, char **argv)
{
    int mode = argc > 1 ? atoi(argv[1]) : 0, secs = argc > 2 ? atoi(argv[2]) : 15, gl = argc > 3 && atoi(argv[3]);
    WNDCLASSA wc = {0}; HWND main, dim = 0, dlg, w; RECT cr; POINT tl = {0, 0}; HDC sdc; COLORREF c;
    wc.lpfnWndProc = proc; wc.lpszClassName = "dimoverlay"; wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    RegisterClassA(&wc);
    main = CreateWindowA("dimoverlay", "dimoverlay main", WS_OVERLAPPEDWINDOW, 100, 100, 900, 700, 0, 0, 0, 0);
    SetWindowLongPtrA(main, GWLP_USERDATA, RGB(40, 90, 200));
    if (gl)
    {
        WNDCLASSA gc = {0};
        gc.lpfnWndProc = glproc; gc.lpszClassName = "dimoverlay_gl"; gc.style = CS_OWNDC;
        RegisterClassA(&gc);
        CreateWindowA("dimoverlay_gl", "", WS_CHILD | WS_VISIBLE, 250, 0, 8, 660, main, 0, 0, 0);   /* divider */
        CreateWindowA("dimoverlay_gl", "", WS_CHILD | WS_VISIBLE, 860, 0, 16, 660, main, 0, 0, 0);  /* scrollbar */
    }
    ShowWindow(main, SW_SHOW); pump(800);
    GetClientRect(main, &cr); ClientToScreen(main, &tl);
    if (mode != 2)
    {
        dim = CreateWindowExA(mode == 0 ? WS_EX_LAYERED : 0, "dimoverlay", "", WS_POPUP, tl.x, tl.y,
                              cr.right, cr.bottom, main, 0, 0, 0);
        SetWindowLongPtrA(dim, GWLP_USERDATA, RGB(0, 0, 0));
        if (mode == 0) SetLayeredWindowAttributes(dim, 0, 128, LWA_ALPHA);
        ShowWindow(dim, SW_SHOWNA); pump(500);
    }
    dlg = CreateWindowA("dimoverlay", "dimoverlay dialog", WS_POPUP | WS_CAPTION | WS_SYSMENU,
                        tl.x + cr.right / 2 - 200, tl.y + cr.bottom / 2 - 150, 400, 300, main, 0, 0, 0);
    SetWindowLongPtrA(dlg, GWLP_USERDATA, RGB(250, 220, 0));
    EnableWindow(main, FALSE);
    ShowWindow(dlg, SW_SHOW); pump(3000);
    printf("win32 order, top first:");
    for (w = GetTopWindow(0); w; w = GetWindow(w, GW_HWNDNEXT))
        if (name(w, main, dim, dlg)) printf(" %s", name(w, main, dim, dlg));
    sdc = GetDC(0); c = GetPixel(sdc, tl.x + cr.right / 2, tl.y + cr.bottom / 2 + 30); ReleaseDC(0, sdc);
    printf("\ndialog %p dimmer %p main %p; centre pixel %02x%02x%02x (dialog is fad c00 = yellow)\n",
           dlg, dim, main, GetRValue(c), GetGValue(c), GetBValue(c));
    fflush(stdout);
    pump(secs * 1000);
    return 0;
}
