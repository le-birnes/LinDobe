/* Sound devices as a program sees them, and what happens when one comes or goes.
 *   audiodev list            names from winmm (31 letters) and from MMDevice
 *   audiodev rec TEXT [SEC]  record SEC seconds from each input whose name has TEXT, winmm and WASAPI, mono and stereo
 *   audiodev dsound          the wave device number that DirectSound gives for each device (Audition opens them by it)
 *   audiodev watch SEC       list, then print every notification and every change of the lists for SEC seconds
 *   audiodev hold TEXT SEC   record through WASAPI and winmm for SEC seconds, print the peak of each second
 * x86_64-w64-mingw32-gcc -O2 -municode audiodev.c -o audiodev.exe -lwinmm -lole32 -luuid */
#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mmreg.h>
#include <stdio.h>
#include <math.h>
#define DRV_QUERYFUNCTIONINSTANCEID 0x0811
#define DRV_QUERYFUNCTIONINSTANCEIDSIZE 0x0812
static IMMDeviceEnumerator *en;
static DWORD t0;

static void name_of(IMMDevice *d, WCHAR *out)
{
    IPropertyStore *ps; PROPVARIANT pv; PropVariantInit(&pv); wcscpy(out, L"?");
    if (SUCCEEDED(IMMDevice_OpenPropertyStore(d, STGM_READ, &ps))) {
        if (SUCCEEDED(IPropertyStore_GetValue(ps, &PKEY_Device_FriendlyName, &pv)) && pv.vt == VT_LPWSTR) lstrcpynW(out, pv.pwszVal, 512);
        PropVariantClear(&pv); IPropertyStore_Release(ps);
    }
}
static void list(DWORD states)
{
    UINT i, n, f; WCHAR nm[512];
    for (i = 0; i < waveInGetNumDevs(); i++) { WAVEINCAPSW c; WCHAR id[200] = L""; if (!waveInGetDevCapsW(i, &c, sizeof c)) {
        waveInMessage((HWAVEIN)(UINT_PTR)i, DRV_QUERYFUNCTIONINSTANCEID, (DWORD_PTR)id, sizeof id);
        printf("  winmm in %u: %ls (%u ch) %.60ls\n", i, c.szPname, c.wChannels, id + 17); } }
    for (i = 0; i < waveOutGetNumDevs(); i++) { WAVEOUTCAPSW c; if (!waveOutGetDevCapsW(i, &c, sizeof c)) printf("  winmm out %u: %ls\n", i, c.szPname); }
    for (f = 0; f < 2; f++) { IMMDeviceCollection *c; if (FAILED(IMMDeviceEnumerator_EnumAudioEndpoints(en, f, states, &c))) continue;
        IMMDeviceCollection_GetCount(c, &n);
        for (i = 0; i < n; i++) { IMMDevice *d; DWORD s; IMMDeviceCollection_Item(c, i, &d); name_of(d, nm); IMMDevice_GetState(d, &s); printf("  mmdev %s state %lu: %ls\n", f ? "in" : "out", s, nm); IMMDevice_Release(d); }
        IMMDeviceCollection_Release(c); }
    fflush(stdout);
}
static float peak(const BYTE *p, UINT frames, WAVEFORMATEX *w)
{
    float m = 0; UINT i, n = frames * w->nChannels;
    for (i = 0; i < n; i++) { float v = w->wBitsPerSample == 32 ? fabsf(((float *)p)[i]) : fabsf(((short *)p)[i] / 32768.f); if (v > m) m = v; }
    return m;
}
static void wasapi(IMMDevice *d, int ch, int sec, int each)
{
    IAudioClient *c; IAudioCaptureClient *cc; WAVEFORMATEX w = { WAVE_FORMAT_IEEE_FLOAT, ch, 48000, 48000 * 4 * ch, 4 * ch, 32, 0 }, *mix; HRESULT hr; float m = 0; UINT64 fr = 0; int s;
    hr = IMMDevice_Activate(d, &IID_IAudioClient, CLSCTX_ALL, NULL, (void **)&c); if (FAILED(hr)) { printf("  wasapi %d ch: activate %08lx\n", ch, hr); return; }
    hr = IAudioClient_GetMixFormat(c, &mix); printf("  wasapi mix format %u ch %lu Hz; asking %d ch: ", hr ? 0 : mix->nChannels, hr ? 0 : mix->nSamplesPerSec, ch);
    hr = IAudioClient_Initialize(c, AUDCLNT_SHAREMODE_SHARED, 0, 2000000, 0, &w, NULL); if (FAILED(hr)) { printf("initialize %08lx\n", hr); return; }
    IAudioClient_GetService(c, &IID_IAudioCaptureClient, (void **)&cc); hr = IAudioClient_Start(c);
    for (s = 0; s < sec * 20; s++) { BYTE *p; UINT32 n; DWORD fl; Sleep(50);
        while ((hr = IAudioCaptureClient_GetBuffer(cc, &p, &n, &fl, NULL, NULL)) == S_OK) { float v = peak(p, n, &w); if (v > m) m = v; fr += n; IAudioCaptureClient_ReleaseBuffer(cc, n); }
        if (each && s % 20 == 19) { printf("\n   %d s: peak %.3f frames %llu hr %08lx", s / 20 + 1, m, fr, hr); m = 0; fr = 0; fflush(stdout); } }
    if (!each) printf("peak %.3f in %llu frames, hr %08lx\n", m, fr, hr); else printf("\n");
    IAudioClient_Stop(c); IAudioCaptureClient_Release(cc); IAudioClient_Release(c); fflush(stdout);
}
static void winmm_rec(UINT i, int ch, int sec, int each)
{
    WAVEFORMATEX w = { WAVE_FORMAT_PCM, ch, 48000, 48000 * 2 * ch, 2 * ch, 16, 0 }; HWAVEIN h; WAVEHDR b[8]; int k, s; MMRESULT r; float m = 0; UINT fr = 0;
    memset(b, 0, sizeof b); r = waveInOpen(&h, i, &w, 0, 0, CALLBACK_NULL); printf("  winmm %u %d ch: ", i, ch); if (r) { printf("open error %u\n", r); return; }
    for (k = 0; k < 8; k++) { b[k].dwBufferLength = 4800 * w.nBlockAlign; b[k].lpData = malloc(b[k].dwBufferLength); waveInPrepareHeader(h, b + k, sizeof *b); waveInAddBuffer(h, b + k, sizeof *b); }
    r = waveInStart(h);
    for (s = 0; s < sec * 20; s++) { Sleep(50); for (k = 0; k < 8; k++) if (b[k].dwFlags & WHDR_DONE) { float v = peak((BYTE *)b[k].lpData, b[k].dwBytesRecorded / w.nBlockAlign, &w); if (v > m) m = v; fr += b[k].dwBytesRecorded / w.nBlockAlign; b[k].dwFlags &= ~WHDR_DONE; waveInAddBuffer(h, b + k, sizeof *b); }
        if (each && s % 20 == 19) { printf("\n   %d s: peak %.3f frames %u", s / 20 + 1, m, fr); m = 0; fr = 0; fflush(stdout); } }
    if (!each) printf("start %u peak %.3f in %u frames\n", r, m, fr); else printf("\n"); waveInReset(h); waveInClose(h); fflush(stdout);
}
static HRESULT WINAPI QI(IMMNotificationClient *t, REFIID r, void **p) { *p = t; return S_OK; }
static ULONG WINAPI AR(IMMNotificationClient *t) { return 2; }
static HRESULT WINAPI st(IMMNotificationClient *t, LPCWSTR id, DWORD s) { printf("[%5lu] state %lu %ls\n", GetTickCount() - t0, s, id); fflush(stdout); return S_OK; }
static HRESULT WINAPI ad(IMMNotificationClient *t, LPCWSTR id) { printf("[%5lu] added %ls\n", GetTickCount() - t0, id); fflush(stdout); return S_OK; }
static HRESULT WINAPI rm(IMMNotificationClient *t, LPCWSTR id) { printf("[%5lu] removed %ls\n", GetTickCount() - t0, id); fflush(stdout); return S_OK; }
static HRESULT WINAPI df(IMMNotificationClient *t, EDataFlow f, ERole r, LPCWSTR id) { printf("[%5lu] default flow %d role %d %ls\n", GetTickCount() - t0, f, r, id ? id : L"(none)"); fflush(stdout); return S_OK; }
static HRESULT WINAPI pc(IMMNotificationClient *t, LPCWSTR id, const PROPERTYKEY k) { return S_OK; }
static IMMNotificationClientVtbl vt = { QI, AR, AR, st, ad, rm, df, pc };
static IMMNotificationClient nc = { &vt };

/* what Audition does: DirectSoundCaptureEnumerate, then the private property "description" for the wave device number */
typedef struct { ULONG Type, DataFlow; GUID DeviceId; WCHAR *Description, *Module, *Interface; ULONG WaveDeviceId; } DESC;
static const GUID clsid_priv = {0x11ab3ec0,0x25ec,0x11d1,{0xa4,0xd8,0x00,0xc0,0x4f,0xc2,0x8a,0xca}}, iid_ks = {0x31efac30,0x515c,0x11d0,{0xa9,0xaa,0x00,0xaa,0x00,0x61,0xbe,0x93}}, prop_dev = {0x84624f82,0x25ec,0x11d1,{0xa4,0xd8,0x00,0xc0,0x4f,0xc2,0x8a,0xca}};
typedef struct Ks Ks; struct Ks { struct { HRESULT (WINAPI *QI)(Ks *, REFIID, void **); ULONG (WINAPI *AddRef)(Ks *), (WINAPI *Release)(Ks *); HRESULT (WINAPI *Get)(Ks *, REFGUID, ULONG, void *, ULONG, void *, ULONG, ULONG *); } *v; };
static Ks *ks; static int cap, bad;
static BOOL CALLBACK dscb(GUID *g, const WCHAR *d, const WCHAR *m, void *u)
{
    DESC e; ULONG r; WAVEINCAPSW ic; WAVEOUTCAPSW oc; HRESULT hr; const WCHAR *w; if (!g) return TRUE;
    memset(&e, 0, sizeof e); e.DeviceId = *g; hr = ks->v->Get(ks, &prop_dev, 6, NULL, 0, &e, sizeof e, &r); if (hr) { printf("  %ls: %08lx\n", d, hr); bad++; return TRUE; }
    if (cap) { w = waveInGetDevCapsW(e.WaveDeviceId, &ic, sizeof ic) ? L"(none)" : ic.szPname; } else w = waveOutGetDevCapsW(e.WaveDeviceId, &oc, sizeof oc) ? L"(none)" : oc.szPname;
    printf("  dsound %s flow %lu wave %ld = %ls : %ls %s\n", cap ? "in" : "out", e.DataFlow, (long)e.WaveDeviceId, w, d, wcsncmp(w, d, 31) ? (bad++, "MISMATCH") : "ok"); return TRUE;
}
static int dsound(void)
{
    HMODULE h = LoadLibraryW(L"dsound"); HRESULT (WINAPI *gco)(REFCLSID, REFIID, void **) = (void *)GetProcAddress(h, "DllGetClassObject"); HRESULT (WINAPI *ce)(void *, void *) = (void *)GetProcAddress(h, "DirectSoundCaptureEnumerateW"), (WINAPI *re)(void *, void *) = (void *)GetProcAddress(h, "DirectSoundEnumerateW");
    IClassFactory *cf; if (gco(&clsid_priv, &IID_IClassFactory, (void **)&cf) || IClassFactory_CreateInstance(cf, NULL, &iid_ks, (void **)&ks)) return printf("no property set\n"), 1;
    re(dscb, NULL); cap = 1; ce(dscb, NULL); printf("%d wrong\n", bad); return !!bad;
}

int wmain(int argc, WCHAR **argv)
{
    WCHAR *what = argc > 1 ? argv[1] : L"list"; t0 = GetTickCount();
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void **)&en);
    if (!wcscmp(what, L"dsound")) return dsound();
    if (!wcscmp(what, L"list")) list(DEVICE_STATEMASK_ALL);
    else if (!wcscmp(what, L"watch")) { int s, a = 0, b = 0, c, d, n = _wtoi(argv[2]); IMMDeviceEnumerator_RegisterEndpointNotificationCallback(en, &nc); printf("start\n"); list(DEVICE_STATE_ACTIVE); a = waveInGetNumDevs(); b = waveOutGetNumDevs();
        for (s = 0; s < n * 10; s++) { Sleep(100); c = waveInGetNumDevs(); d = waveOutGetNumDevs(); if (a != c || b != d) { printf("[%5lu] winmm now %d in, %d out\n", GetTickCount() - t0, c, d); a = c; b = d; } }
        printf("end\n"); list(DEVICE_STATEMASK_ALL); }
    else { int sec = argc > 3 ? _wtoi(argv[3]) : 2, hold = !wcscmp(what, L"hold"); UINT i, n; WCHAR nm[512]; IMMDeviceCollection *c; IMMDeviceEnumerator_EnumAudioEndpoints(en, eCapture, DEVICE_STATE_ACTIVE, &c); IMMDeviceCollection_GetCount(c, &n);
        for (i = 0; i < n; i++) { IMMDevice *d; IMMDeviceCollection_Item(c, i, &d); name_of(d, nm); if (wcsstr(nm, argv[2])) { printf("%ls\n", nm); if (hold && argc > 4) winmm_rec(i, 1, sec, 1); else if (hold) wasapi(d, 1, sec, 1); else { wasapi(d, 1, sec, 0); wasapi(d, 2, sec, 0); winmm_rec(i, 1, sec, 0); winmm_rec(i, 2, sec, 0); } } } }
    return 0;
}
