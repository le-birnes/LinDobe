/* presentlost: clear and Present a window swapchain 40 times; prints each Present's result and time.
 * With DXVK_DIAG_LOSE_DEVICE_AFTER=N (test build of DXVK), submissions after the Nth are treated as lost:
 * Present must return an error, not block forever (it did before the wake-presenter-on-device-lost patch).
 * Build: x86_64-w64-mingw32-gcc -O2 -o presentlost.exe presentlost.c -ld3d11 -ldxgi -luser32 -luuid -ldxguid */
#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <stdio.h>
int main(int argc, char **argv)
{
    DXGI_SWAP_CHAIN_DESC sd = {0};
    ID3D11Device *dev; ID3D11DeviceContext *ctx; IDXGISwapChain *sc; ID3D11Texture2D *bb; ID3D11RenderTargetView *rtv;
    HWND w = CreateWindowA("STATIC", "presentlost", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 400, 300, 0, 0, 0, 0);
    HRESULT hr; int i;
    sd.BufferDesc.Width = 400; sd.BufferDesc.Height = 300; sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.BufferCount = 2;
    sd.OutputWindow = w; sd.Windowed = TRUE; sd.SwapEffect = argc > 1 ? DXGI_SWAP_EFFECT_FLIP_DISCARD : DXGI_SWAP_EFFECT_DISCARD;
    hr = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT, NULL, 0,
                                       D3D11_SDK_VERSION, &sd, &sc, &dev, NULL, &ctx);
    if (FAILED(hr)) { printf("create %08lx\n", hr); return 1; }
    IDXGISwapChain_GetBuffer(sc, 0, &IID_ID3D11Texture2D, (void **)&bb);
    ID3D11Device_CreateRenderTargetView(dev, (ID3D11Resource *)bb, NULL, &rtv);
    for (i = 0; i < 40; i++)
    {
        float c[4] = {i / 40.0f, 0.3f, 0.6f, 1.0f};
        DWORD t = GetTickCount();
        MSG m; while (PeekMessageA(&m, 0, 0, 0, PM_REMOVE)) DispatchMessageA(&m);
        ID3D11DeviceContext_OMSetRenderTargets(ctx, 1, &rtv, NULL);
        ID3D11DeviceContext_ClearRenderTargetView(ctx, rtv, c);
        hr = IDXGISwapChain_Present(sc, 1, 0);
        printf("%2d present %08lx %lu ms\n", i, hr, GetTickCount() - t);
        fflush(stdout);
    }
    printf("done\n");
    return 0;
}
