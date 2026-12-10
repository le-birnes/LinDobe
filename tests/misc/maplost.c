/* maplost: clear a render target, copy it to a staging texture, Map it, 40 times; prints how long each Map took.
 * With DXVK_DIAG_LOSE_DEVICE_AFTER=N, DXVK treats submissions after the Nth as lost: Map must return, not hang. */
#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <stdio.h>
int main(void)
{
    ID3D11Device *dev; ID3D11DeviceContext *ctx; ID3D11Texture2D *rt, *st; ID3D11RenderTargetView *rtv;
    D3D11_TEXTURE2D_DESC d = {64, 64, 1, 1, DXGI_FORMAT_B8G8R8A8_UNORM, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET, 0, 0};
    HRESULT hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &dev, NULL, &ctx);
    int i;
    if (FAILED(hr)) { printf("create %08lx\n", hr); return 1; }
    ID3D11Device_CreateTexture2D(dev, &d, NULL, &rt);
    d.Usage = D3D11_USAGE_STAGING; d.BindFlags = 0; d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ID3D11Device_CreateTexture2D(dev, &d, NULL, &st);
    ID3D11Device_CreateRenderTargetView(dev, (ID3D11Resource *)rt, NULL, &rtv);
    for (i = 0; i < 40; i++)
    {
        float c[4] = {i / 40.0f, 0.5f, 0.25f, 1.0f};
        D3D11_MAPPED_SUBRESOURCE m;
        DWORD t = GetTickCount();
        ID3D11DeviceContext_ClearRenderTargetView(ctx, rtv, c);
        ID3D11DeviceContext_CopyResource(ctx, (ID3D11Resource *)st, (ID3D11Resource *)rt);
        ID3D11DeviceContext_Flush(ctx);
        hr = ID3D11DeviceContext_Map(ctx, (ID3D11Resource *)st, 0, D3D11_MAP_READ, 0, &m);
        if (SUCCEEDED(hr)) ID3D11DeviceContext_Unmap(ctx, (ID3D11Resource *)st, 0);
        printf("%2d map %08lx %lu ms removed %08lx\n", i, hr, GetTickCount() - t, ID3D11Device_GetDeviceRemovedReason(dev));
        fflush(stdout);
    }
    printf("done\n");
    return 0;
}
