/* dimd3d: dimoverlay.c with Direct3D 11 child windows (#63: black strips in Acrobat's dimmed window, at the sidebar
 * divider and the scrollbar, un-maximized only). A main window with two narrow D3D11 swap-chain children cleared to
 * white every 50 ms, a layered dimmer (alpha 128) over its client area, then an owned dialog. Look at the screen:
 * the children should show grey (white dimmed) like the rest. argv[1]: 0 = dimmer (default), 2 = no dimmer,
 * 3 = the dimmer shows a darkened picture of the main window taken from the screen DC (BitBlt), 4 = the same taken
 * with PrintWindow(PW_RENDERFULLCONTENT), 5 = with PrintWindow(0) (WM_PRINT: children draw themselves): an app that dims with a snapshot shows what Wine returns for GPU children.
 * Build: x86_64-w64-mingw32-gcc -O2 -o dimd3d.exe dimd3d.c -luser32 -lgdi32 -ld3d11 -ldxgi */
#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <stdio.h>
#include <stdlib.h>

static ID3D11Device *dev;
static ID3D11DeviceContext *ctx;
struct child { HWND hwnd; IDXGISwapChain *sc; ID3D11RenderTargetView *rtv; };
static struct child kids[2];

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT)
    {
        PAINTSTRUCT ps; RECT r; HDC dc = BeginPaint(w, &ps);
        HBRUSH b = CreateSolidBrush((COLORREF)GetWindowLongPtrA(w, GWLP_USERDATA));
        GetClientRect(w, &r); FillRect(dc, &r, b); DeleteObject(b); EndPaint(w, &ps);
        return 0;
    }
    if (m == WM_DESTROY && !GetWindow(w, GW_OWNER) && !(GetWindowLongA(w, GWL_STYLE) & WS_CHILD)) PostQuitMessage(0);
    return DefWindowProcA(w, m, wp, lp);
}

static LRESULT CALLBACK snapproc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT)
    {
        PAINTSTRUCT ps; RECT r; HDC dc = BeginPaint(w, &ps), mdc = CreateCompatibleDC(dc);
        SelectObject(mdc, (HBITMAP)GetWindowLongPtrA(w, GWLP_USERDATA));
        GetClientRect(w, &r); BitBlt(dc, 0, 0, r.right, r.bottom, mdc, 0, 0, SRCCOPY);
        DeleteDC(mdc); EndPaint(w, &ps);
        return 0;
    }
    return DefWindowProcA(w, m, wp, lp);
}

static void make_child(struct child *k, HWND parent, int x, int width, int height)
{
    DXGI_SWAP_CHAIN_DESC d = {0}; IDXGIDevice *xd; IDXGIAdapter *ad; IDXGIFactory *f; ID3D11Texture2D *bb;
    k->hwnd = CreateWindowA("STATIC", "", WS_CHILD | WS_VISIBLE, x, 0, width, height, parent, 0, 0, 0);
    d.BufferDesc.Width = width; d.BufferDesc.Height = height; d.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    d.SampleDesc.Count = 1; d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; d.BufferCount = 2;
    d.OutputWindow = k->hwnd; d.Windowed = TRUE; d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    ID3D11Device_QueryInterface(dev, &IID_IDXGIDevice, (void **)&xd);
    IDXGIDevice_GetAdapter(xd, &ad); IDXGIAdapter_GetParent(ad, &IID_IDXGIFactory, (void **)&f);
    if (FAILED(IDXGIFactory_CreateSwapChain(f, (IUnknown *)dev, &d, &k->sc))) { printf("swapchain failed\n"); exit(1); }
    IDXGISwapChain_GetBuffer(k->sc, 0, &IID_ID3D11Texture2D, (void **)&bb);
    ID3D11Device_CreateRenderTargetView(dev, (ID3D11Resource *)bb, NULL, &k->rtv);
    ID3D11Texture2D_Release(bb);
}

static void draw(void)
{
    static const float white[4] = {1, 1, 1, 1};
    int i;
    for (i = 0; i < 2; i++)
    {
        ID3D11DeviceContext_ClearRenderTargetView(ctx, kids[i].rtv, white);
        IDXGISwapChain_Present(kids[i].sc, 0, 0);
    }
}

static void pump(DWORD ms)
{
    DWORD end = GetTickCount() + ms, next = 0; MSG msg;
    while (GetTickCount() < end)
    {
        while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        if (GetTickCount() >= next) { draw(); next = GetTickCount() + 50; }
        Sleep(10);
    }
}

int main(int argc, char **argv)
{
    int mode = argc > 1 ? atoi(argv[1]) : 0, secs = argc > 2 ? atoi(argv[2]) : 15;
    WNDCLASSA wc = {0}; HWND main, dim, dlg; RECT cr; POINT tl = {0, 0};
    wc.lpfnWndProc = proc; wc.lpszClassName = "dimd3d"; wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    RegisterClassA(&wc);
    wc.lpfnWndProc = snapproc; wc.lpszClassName = "dimd3d_snap"; RegisterClassA(&wc);
    if (FAILED(D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &dev, NULL, &ctx)))
    { printf("no d3d11 device\n"); return 1; }
    main = CreateWindowA("dimd3d", "dimd3d main", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, 100, 100, 900, 700, 0, 0, 0, 0);
    SetWindowLongPtrA(main, GWLP_USERDATA, RGB(40, 90, 200));
    make_child(&kids[0], main, 250, 8, 660);
    make_child(&kids[1], main, 860, 16, 660);
    ShowWindow(main, SW_SHOW); pump(1000);
    GetClientRect(main, &cr); ClientToScreen(main, &tl);
    if (mode >= 3)
    {
        HDC sdc = GetDC(0), mdc = CreateCompatibleDC(sdc), wdc;
        BITMAPINFO bi = {{sizeof(BITMAPINFOHEADER), cr.right, -cr.bottom, 1, 32}};
        DWORD *bits; HBITMAP bmp = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, (void **)&bits, 0, 0);
        int i, black = 0;
        SelectObject(mdc, bmp);
        if (mode == 3) BitBlt(mdc, 0, 0, cr.right, cr.bottom, sdc, tl.x, tl.y, SRCCOPY);
        else
        {
            HBITMAP wb; RECT wr; GetWindowRect(main, &wr);
            wdc = CreateCompatibleDC(sdc); wb = CreateCompatibleBitmap(sdc, wr.right - wr.left, wr.bottom - wr.top);
            SelectObject(wdc, wb); PrintWindow(main, wdc, mode == 4 ? 2 /* PW_RENDERFULLCONTENT */ : 0);
            BitBlt(mdc, 0, 0, cr.right, cr.bottom, wdc, tl.x - wr.left, tl.y - wr.top, SRCCOPY);
            DeleteDC(wdc); DeleteObject(wb);
        }
        /* columns of the children: report what the snapshot holds there */
        printf("snapshot at divider %06lx, at scrollbar %06lx, background %06lx\n", bits[300 * cr.right + 253] & 0xffffff,
               bits[300 * cr.right + 866] & 0xffffff, bits[300 * cr.right + 100] & 0xffffff);
        for (i = 0; i < cr.right * cr.bottom; i++)
        {
            DWORD c = bits[i];
            if (!(c & 0xffffff)) black++;
            bits[i] = ((c >> 1) & 0x7f7f7f);
        }
        printf("black pixels in snapshot: %d\n", black); fflush(stdout);
        DeleteDC(mdc); /* a bitmap can be selected into one DC only: free it for the overlay's WM_PAINT */
        dim = CreateWindowExA(0, "dimd3d_snap", "", WS_POPUP, tl.x, tl.y, cr.right, cr.bottom, main, 0, 0, 0);
        SetWindowLongPtrA(dim, GWLP_USERDATA, (LONG_PTR)bmp);
        ShowWindow(dim, SW_SHOWNA); pump(500);
        ReleaseDC(0, sdc);
    }
    else if (mode != 2)
    {
        dim = CreateWindowExA(WS_EX_LAYERED, "dimd3d", "", WS_POPUP, tl.x, tl.y, cr.right, cr.bottom, main, 0, 0, 0);
        SetWindowLongPtrA(dim, GWLP_USERDATA, RGB(0, 0, 0));
        SetLayeredWindowAttributes(dim, 0, 128, LWA_ALPHA);
        ShowWindow(dim, SW_SHOWNA); pump(500);
    }
    dlg = CreateWindowA("dimd3d", "dimd3d dialog", WS_POPUP | WS_CAPTION | WS_SYSMENU,
                        tl.x + cr.right / 2 - 200, tl.y + cr.bottom / 2 - 150, 400, 300, main, 0, 0, 0);
    SetWindowLongPtrA(dlg, GWLP_USERDATA, RGB(250, 220, 0));
    EnableWindow(main, FALSE);
    ShowWindow(dlg, SW_SHOW);
    printf("up\n"); fflush(stdout);
    pump(secs * 1000);
    return 0;
}
