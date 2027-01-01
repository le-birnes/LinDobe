/* targetlost: what Direct2D says and does after its Direct3D device is lost (patch 0380).
 * Draws into a window, a WIC bitmap and a memory DC of one factory; on D2DERR_RECREATE_TARGET it releases the target
 * and creates it anew, like the documentation asks. After a loss every kind of target must report it once and then
 * draw the right colour again. Before the patch EndDraw kept returning S_OK and new targets stayed blank.
 * The loss itself needs a test build of DXVK that loses the device once a file can be deleted:
 *   DXVK_DIAG_LOSE_FILE='C:\lose.txt' wine targetlost.exe 'C:\lose.txt'
 * Without an argument nothing is lost and no target may be created twice.
 * Build: x86_64-w64-mingw32-gcc -O2 -o targetlost.exe targetlost.c -ld2d1 -lole32 -luuid -lgdi32 -luser32 -lwindowscodecs */
#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <d2d1.h>
#include <wincodec.h>
#include <stdio.h>

#define RECREATE ((HRESULT)0x8899000C)
static ID2D1Factory *factory;
static IWICImagingFactory *wic;
static HWND window;

static HRESULT draw(ID2D1RenderTarget *rt, float r, float g, float b)
{
    D2D1_COLOR_F c = {r, g, b, 1.0f}, black = {0, 0, 0, 1}; ID2D1SolidColorBrush *brush = NULL; D2D1_RECT_F rc = {0, 0, 64, 64};
    HRESULT hr;
    ID2D1RenderTarget_BeginDraw(rt); ID2D1RenderTarget_Clear(rt, &black);
    if (SUCCEEDED(ID2D1RenderTarget_CreateSolidColorBrush(rt, &c, NULL, &brush)))
        ID2D1RenderTarget_FillRectangle(rt, &rc, (ID2D1Brush *)brush);
    hr = ID2D1RenderTarget_EndDraw(rt, NULL, NULL);
    if (brush) ID2D1SolidColorBrush_Release(brush);
    return hr;
}

static D2D1_RENDER_TARGET_PROPERTIES props(void)
{
    D2D1_RENDER_TARGET_PROPERTIES p = {0};
    p.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM; p.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED; p.dpiX = p.dpiY = 96;
    return p;
}

static ID2D1HwndRenderTarget *new_window_target(void)
{
    D2D1_RENDER_TARGET_PROPERTIES p = props(); D2D1_HWND_RENDER_TARGET_PROPERTIES h = {window, {64, 64}, D2D1_PRESENT_OPTIONS_IMMEDIATELY};
    ID2D1HwndRenderTarget *t = NULL; HRESULT hr;
    p.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;
    if (FAILED(hr = ID2D1Factory_CreateHwndRenderTarget(factory, &p, &h, &t))) printf("window target: create %08lx\n", hr);
    return t;
}

static int check_wic(const char *when)
{
    D2D1_RENDER_TARGET_PROPERTIES p = props(); IWICBitmap *bmp; ID2D1RenderTarget *t = NULL; HRESULT hr; DWORD px = 0; WICRect r = {20, 20, 1, 1};
    IWICImagingFactory_CreateBitmap(wic, 64, 64, &GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnDemand, &bmp);
    if (SUCCEEDED(hr = ID2D1Factory_CreateWicBitmapRenderTarget(factory, bmp, &p, &t))) hr = draw(t, 1, 0, 0);
    IWICBitmap_CopyPixels(bmp, &r, 4, 4, (BYTE *)&px); if (t) ID2D1RenderTarget_Release(t); IWICBitmap_Release(bmp);
    printf("%-12s WIC bitmap %08lx pixel %08lx %s\n", when, hr, px, px == 0xffff0000 ? "ok" : "WRONG");
    return px != 0xffff0000;
}

static int check_dc(const char *when)
{
    D2D1_RENDER_TARGET_PROPERTIES p = props(); ID2D1DCRenderTarget *t = NULL; HRESULT hr; RECT r = {0, 0, 64, 64}; DWORD *bits, px;
    BITMAPINFO bi = {{sizeof(BITMAPINFOHEADER), 64, -64, 1, 32}}; HDC dc = CreateCompatibleDC(0); HBITMAP bm = CreateDIBSection(dc, &bi, 0, (void **)&bits, NULL, 0);
    SelectObject(dc, bm);
    if (SUCCEEDED(hr = ID2D1Factory_CreateDCRenderTarget(factory, &p, &t)) && SUCCEEDED(hr = ID2D1DCRenderTarget_BindDC(t, dc, &r)))
        hr = draw((ID2D1RenderTarget *)t, 0, 1, 0);
    GdiFlush(); px = bits[20 * 64 + 20] & 0xffffff; if (t) ID2D1DCRenderTarget_Release(t); DeleteDC(dc); DeleteObject(bm);
    printf("%-12s memory DC  %08lx pixel %08lx %s\n", when, hr, px, px == 0x00ff00 ? "ok" : "WRONG");
    return px != 0x00ff00;
}

int main(int argc, char **argv)
{
    ID2D1HwndRenderTarget *t; HRESULT hr; int i, recreated = 0, bad = 0, other = 0; MSG m;
    CoInitialize(NULL); setbuf(stdout, NULL);
    CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&wic);
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &IID_ID2D1Factory, NULL, (void **)&factory);
    window = CreateWindowA("STATIC", "targetlost", WS_POPUP | WS_VISIBLE, 100, 100, 64, 64, 0, 0, 0, 0);
    if (!(t = new_window_target())) return 1;
    bad += check_wic("before"); bad += check_dc("before");
    for (i = 0; i < 1200; i++)
    {
        while (PeekMessageA(&m, 0, 0, 0, PM_REMOVE)) DispatchMessageA(&m);
        if (i == 600 && argc > 1) CloseHandle(CreateFileA(argv[1], GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL));
        hr = draw((ID2D1RenderTarget *)t, 0, 0, 1);
        if (hr == RECREATE)
        {
            printf("frame %d: the window's target asks to be created anew\n", i); recreated++;
            ID2D1HwndRenderTarget_Release(t); if (!(t = new_window_target())) return 1;
        }
        else if (FAILED(hr)) other++;
    }
    bad += check_wic("after"); bad += check_dc("after");
    ID2D1HwndRenderTarget_Release(t);
    bad += other != 0 || recreated != (argc > 1);
    printf("created anew %d times, other errors %d: %s\n", recreated, other, bad ? "FAILED" : "passed");
    return bad;
}
