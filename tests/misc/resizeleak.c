/* Build: x86_64-w64-mingw32-gcc -O2 -o resizeleak.exe resizeleak.c -ld3d11 -ld2d1 -luser32 -ldxgi -luuid -ldxguid
 * Modes: 0 ResizeBuffers+GetBuffer+RTV+Clear (leaked ~4.5 MB per resize before the DXVK clear patch), 1 window only,
 * 2 ResizeBuffers only, 3 +GetBuffer, 4 +RTV, 5 D2D DXGI-surface target. Run: wine resizeleak.exe 400 0, read VRAM. */
/* resizeleak: a window with a D3D11 flip swapchain, resized N times (MODE: 0 = ResizeBuffers each time,
 * 1 = only resize the window and keep presenting, DXVK recreates on SUBOPTIMAL). Sleeps at the end so VRAM can be read. */
#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1.h>
#include <stdio.h>
#include <stdlib.h>
static LRESULT CALLBACK wp(HWND h, UINT m, WPARAM w, LPARAM l) { return DefWindowProcW(h, m, w, l); }
int main(int argc, char **argv)
{
    int n = argc > 1 ? atoi(argv[1]) : 300, mode = argc > 2 ? atoi(argv[2]) : 0, i;
    WNDCLASSW wc = {0, wp, 0, 0, GetModuleHandleW(0), 0, 0, 0, 0, L"rl"};
    DXGI_SWAP_CHAIN_DESC sd = {0};
    ID3D11Device *dev; ID3D11DeviceContext *ctx; IDXGISwapChain *sc;
    HWND hwnd; HRESULT hr; ID2D1Factory *f = NULL;
    RegisterClassW(&wc);
    hwnd = CreateWindowW(L"rl", L"resizeleak", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 50, 50, 800, 600, 0, 0, 0, 0);
    sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.BufferCount = 3; sd.OutputWindow = hwnd; sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    hr = D3D11CreateDeviceAndSwapChain(0, D3D_DRIVER_TYPE_HARDWARE, 0, D3D11_CREATE_DEVICE_BGRA_SUPPORT, 0, 0, D3D11_SDK_VERSION, &sd, &sc, &dev, 0, &ctx);
    if (FAILED(hr)) { printf("create %08lx\n", hr); return 1; }
    for (i = 0; i < n; i++)
    {
        MSG msg; ID3D11Texture2D *bb; ID3D11RenderTargetView *rtv; float c[4] = {i % 2, 0.3f, 0.6f, 1};
        int w = 400 + (i * 37) % 1500, h = 300 + (i * 53) % 900;
        SetWindowPos(hwnd, 0, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER);
        while (PeekMessageW(&msg, 0, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        if (mode != 1) IDXGISwapChain_ResizeBuffers(sc, 0, 0, 0, DXGI_FORMAT_UNKNOWN, 0);
        if (mode == 5)      /* D2D target on the back buffer, made after each ResizeBuffers (CreateDxgiSurfaceRenderTarget) */
        {
            IDXGISurface *surf; ID2D1RenderTarget *rt; D2D1_RENDER_TARGET_PROPERTIES p = {0};
            D2D1_COLOR_F col = {i % 2, 0.3f, 0.6f, 1};
            if (!f) D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &IID_ID2D1Factory, NULL, (void **)&f);
            p.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM; p.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
            IDXGISwapChain_GetBuffer(sc, 0, &IID_IDXGISurface, (void **)&surf);
            hr = ID2D1Factory_CreateDxgiSurfaceRenderTarget(f, surf, &p, &rt);
            if (FAILED(hr)) { printf("rt %08lx\n", hr); return 1; }
            ID2D1RenderTarget_BeginDraw(rt); ID2D1RenderTarget_Clear(rt, &col); ID2D1RenderTarget_EndDraw(rt, NULL, NULL);
            ID2D1RenderTarget_Release(rt); IDXGISurface_Release(surf);
            IDXGISwapChain_Present(sc, 0, 0);
            if (i % 50 == 0) { printf("%d\n", i); fflush(stdout); }
            continue;
        }
        if (mode == 2) { IDXGISwapChain_Present(sc, 0, 0); if (i % 50 == 0) { printf("%d\n", i); fflush(stdout); } continue; }
        IDXGISwapChain_GetBuffer(sc, 0, &IID_ID3D11Texture2D, (void **)&bb);
        if (mode != 3) ID3D11Device_CreateRenderTargetView(dev, (ID3D11Resource *)bb, 0, &rtv);
        if (mode != 3 && mode != 4) ID3D11DeviceContext_ClearRenderTargetView(ctx, rtv, c);
        if (mode != 3) ID3D11RenderTargetView_Release(rtv);
        ID3D11Texture2D_Release(bb);
        IDXGISwapChain_Present(sc, 0, 0);
        if (i % 50 == 0) { printf("%d\n", i); fflush(stdout); }
    }
    printf("done, sleeping\n"); fflush(stdout);
    Sleep(15000);
    return 0;
}
