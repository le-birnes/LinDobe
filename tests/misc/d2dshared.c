/* d2dshared: a stroke drawn to a compatible render target, drawn on a WIC target through CreateSharedBitmap() before
 * the compatible target's EndDraw(). Audition makes the mask of its Spot Healing Brush this way.
 * Prints how many pixels arrive; 0 is the bug (patch 0383).
 * x86_64-w64-mingw32-gcc -O2 d2dshared.c -o d2dshared.exe -ld2d1 -lole32 -lwindowscodecs -luuid */
#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <wincodec.h>
#include <d2d1.h>
#include <stdio.h>
#define W 300
#define H 100
#define CHECK(x) if (FAILED(hr = (x))) { printf("%s: %#lx\n", #x, hr); return 2; }
int main(void)
{
    D2D1_RENDER_TARGET_PROPERTIES desc = {D2D1_RENDER_TARGET_TYPE_DEFAULT, {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96, 96};
    D2D1_COLOR_F clear = {0}, white = {1, 1, 1, 1};
    D2D1_POINT_2F a = {20, 20}, b = {60, 20};
    D2D1_RECT_F all = {0, 0, W, H};
    D2D1_SIZE_F size = {80, 40};
    ID2D1BitmapRenderTarget *small; ID2D1RenderTarget *rt; ID2D1SolidColorBrush *brush; ID2D1Bitmap *bitmap, *shared;
    ID2D1Factory *factory; IWICImagingFactory *wic; IWICBitmap *target; static BYTE p[W * H * 4];
    int i, pass, bad = 0; HRESULT hr;
    CoInitialize(NULL);
    CHECK(CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&wic));
    CHECK(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &IID_ID2D1Factory, NULL, (void **)&factory));
    for (pass = 0; pass < 3; ++pass)   /* 0: shared, before EndDraw; 1: shared, drawn again after a first use; 2: shared, after EndDraw */
    {
        int n = 0;
        CHECK(IWICImagingFactory_CreateBitmap(wic, W, H, &GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnDemand, &target));
        CHECK(ID2D1Factory_CreateWicBitmapRenderTarget(factory, target, &desc, &rt));
        CHECK(ID2D1RenderTarget_CreateCompatibleRenderTarget(rt, &size, NULL, NULL, 0, &small));
        CHECK(ID2D1BitmapRenderTarget_GetBitmap(small, &bitmap));
        ID2D1BitmapRenderTarget_BeginDraw(small);
        ID2D1BitmapRenderTarget_Clear(small, &clear);
        CHECK(ID2D1BitmapRenderTarget_CreateSolidColorBrush(small, &white, NULL, &brush));
        CHECK(ID2D1RenderTarget_CreateSharedBitmap(rt, &IID_ID2D1Bitmap, bitmap, NULL, &shared));
        ID2D1RenderTarget_BeginDraw(rt);
        ID2D1RenderTarget_Clear(rt, &clear);
        if (pass == 1)
            ID2D1RenderTarget_DrawBitmap(rt, shared, &all, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, NULL);
        ID2D1BitmapRenderTarget_DrawLine(small, a, b, (ID2D1Brush *)brush, 20.0f, NULL);
        if (pass == 2) CHECK(ID2D1BitmapRenderTarget_EndDraw(small, NULL, NULL));
        ID2D1RenderTarget_DrawBitmap(rt, shared, &all, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, NULL);
        if (pass != 2) CHECK(ID2D1BitmapRenderTarget_EndDraw(small, NULL, NULL));
        CHECK(ID2D1RenderTarget_EndDraw(rt, NULL, NULL));
        CHECK(IWICBitmap_CopyPixels(target, NULL, W * 4, sizeof(p), p));
        for (i = 0; i < W * H; ++i) n += p[i * 4] > 127;
        printf("pass %d: %d pixels white, expected about 7500\n", pass, n);
        if (n < 7000 || n > 8000) bad = 1;
        ID2D1Bitmap_Release(shared); ID2D1Bitmap_Release(bitmap); ID2D1SolidColorBrush_Release(brush);
        ID2D1BitmapRenderTarget_Release(small); ID2D1RenderTarget_Release(rt); IWICBitmap_Release(target);
    }
    puts(bad ? "FAIL" : "PASS");
    return bad;
}
