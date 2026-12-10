/* vksurfstate.c: which window states make vkGetPhysicalDeviceSurfaceFormatsKHR fail under Wine.
 * After Effects logs "Presenter: Failed to query surface formats: VK_ERROR_INITIALIZATION_FAILED" (DXVK) 1-3 times a
 * session, while the capabilities query on the same surface just before succeeded. Wine passes the call to the host
 * driver unchanged (win32u/vulkan.c), so this asks the driver in each state AE puts its windows in: a surface made
 * for a hidden popup, shown, hidden again, resized to 0, moved off screen, a child window, the window destroyed, and
 * a surface made on a window whose parent is hidden. Prints caps and formats results per state.
 * Build: x86_64-w64-mingw32-gcc -O2 -I<dir with vulkan/ and vk_video/ headers> -o vksurfstate.exe vksurfstate.c -luser32
 * Usage: wine vksurfstate.exe [device index, default 0] */
#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#include <windows.h>
#include <vulkan/vulkan.h>
#include <stdio.h>
#include <stdlib.h>

static PFN_vkGetInstanceProcAddr gipa;
static VkInstance inst;
static VkPhysicalDevice phys;
#define F(n) static PFN_##n p_##n
F(vkCreateWin32SurfaceKHR); F(vkDestroySurfaceKHR); F(vkGetPhysicalDeviceSurfaceFormatsKHR);
F(vkGetPhysicalDeviceSurfaceCapabilitiesKHR); F(vkEnumeratePhysicalDevices); F(vkGetPhysicalDeviceProperties);

static void pump(void)
{
    MSG m; DWORD t = GetTickCount();
    while (GetTickCount() - t < 100) { while (PeekMessageW(&m, 0, 0, 0, PM_REMOVE)) DispatchMessageW(&m); Sleep(5); }
}

static void probe(const char *state, VkSurfaceKHR s)
{
    VkSurfaceCapabilitiesKHR caps; uint32_t n = 0;
    VkResult rc = p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(phys, s, &caps);
    VkResult rf = p_vkGetPhysicalDeviceSurfaceFormatsKHR(phys, s, &n, NULL);
    printf("%-34s caps %4d (%ux%u)  formats %4d (%u)%s\n", state, rc, rc ? 0 : caps.currentExtent.width,
           rc ? 0 : caps.currentExtent.height, rf, n, rf && !rc ? "   <-- formats fail, caps ok" : "");
    fflush(stdout);
}

static VkSurfaceKHR surf(HWND h)
{
    VkWin32SurfaceCreateInfoKHR ci = {VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR, NULL, 0, GetModuleHandleW(NULL), h};
    VkSurfaceKHR s = 0; VkResult r = p_vkCreateWin32SurfaceKHR(inst, &ci, NULL, &s);
    if (r) printf("surface create: %d\n", r);
    return s;
}

static HWND popup(HWND owner, DWORD style, int w, int h)
{
    return CreateWindowExW(WS_EX_TOOLWINDOW, L"vks", L"", style, 300, 300, w, h, owner, NULL, NULL, NULL);
}

int main(int argc, char **argv)
{
    HMODULE vk = LoadLibraryA("vulkan-1.dll");
    const char *ext[] = {"VK_KHR_surface", "VK_KHR_win32_surface"};
    VkApplicationInfo ai = {VK_STRUCTURE_TYPE_APPLICATION_INFO, NULL, "vks", 1, NULL, 0, VK_API_VERSION_1_1};
    VkInstanceCreateInfo ici = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, NULL, 0, &ai, 0, NULL, 2, ext};
    PFN_vkCreateInstance ci; VkPhysicalDevice devs[8]; uint32_t nd = 8; VkPhysicalDeviceProperties pr;
    WNDCLASSW wc = {0, DefWindowProcW, 0, 0, NULL, NULL, NULL, NULL, NULL, L"vks"};
    HWND main_w, w, c; VkSurfaceKHR s;

    if (!vk) { printf("no vulkan-1.dll\n"); return 1; }
    gipa = (PFN_vkGetInstanceProcAddr)GetProcAddress(vk, "vkGetInstanceProcAddr");
    ci = (PFN_vkCreateInstance)gipa(NULL, "vkCreateInstance");
    if (ci(&ici, NULL, &inst)) { printf("instance failed\n"); return 1; }
#define L(n) p_##n = (PFN_##n)gipa(inst, #n)
    L(vkCreateWin32SurfaceKHR); L(vkDestroySurfaceKHR); L(vkGetPhysicalDeviceSurfaceFormatsKHR);
    L(vkGetPhysicalDeviceSurfaceCapabilitiesKHR); L(vkEnumeratePhysicalDevices); L(vkGetPhysicalDeviceProperties);
    p_vkEnumeratePhysicalDevices(inst, &nd, devs);
    phys = devs[argc > 1 ? atoi(argv[1]) : 0];
    p_vkGetPhysicalDeviceProperties(phys, &pr);
    printf("device: %s\n", pr.deviceName);
    RegisterClassW(&wc);

    main_w = CreateWindowExW(0, L"vks", L"vks main", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 800, 600, NULL, NULL, NULL, NULL);
    pump();

    /* AE's panel/dialog pattern: a hidden owned popup, swapchain made before it is ever shown */
    w = popup(main_w, WS_POPUP, 513, 241); s = surf(w);
    probe("popup never shown", s);
    SetWindowPos(w, 0, 1183, 761, 513, 241, SWP_NOZORDER | SWP_NOACTIVATE); probe("never shown, moved", s);
    ShowWindow(w, SW_SHOWNA); pump(); probe("shown (SW_SHOWNA)", s);
    ShowWindow(w, SW_HIDE); pump(); probe("hidden again", s);
    SetWindowPos(w, 0, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE); pump(); probe("hidden, 0x0", s);
    ShowWindow(w, SW_SHOWNA); pump(); probe("shown, 0x0", s);
    SetWindowPos(w, 0, -5000, -5000, 300, 200, SWP_NOZORDER | SWP_NOACTIVATE); pump(); probe("shown, off screen", s);
    DestroyWindow(w); probe("window destroyed (no pump)", s); pump(); probe("window destroyed (pumped)", s);
    p_vkDestroySurfaceKHR(inst, s, NULL);

    /* the same, but destroyed right after creation, before any message is processed */
    w = popup(main_w, WS_POPUP, 513, 241); s = surf(w); DestroyWindow(w);
    probe("created, destroyed at once", s); p_vkDestroySurfaceKHR(inst, s, NULL);

    /* surface on a child window: visible child, hidden child, child of a hidden popup */
    c = CreateWindowExW(0, L"vks", L"", WS_CHILD | WS_VISIBLE, 10, 10, 300, 200, main_w, NULL, NULL, NULL);
    s = surf(c); pump(); probe("child, visible", s);
    ShowWindow(c, SW_HIDE); pump(); probe("child, hidden", s);
    ShowWindow(c, SW_SHOWNA); pump(); probe("child, shown again", s);
    DestroyWindow(c); pump(); probe("child, destroyed", s); p_vkDestroySurfaceKHR(inst, s, NULL);

    w = popup(main_w, WS_POPUP, 400, 300);
    c = CreateWindowExW(0, L"vks", L"", WS_CHILD | WS_VISIBLE, 0, 0, 400, 300, w, NULL, NULL, NULL);
    s = surf(c); probe("child of never-shown popup", s);
    ShowWindow(w, SW_SHOWNA); pump(); probe("child, popup shown", s);
    ShowWindow(w, SW_HIDE); pump(); probe("child, popup hidden", s);
    DestroyWindow(w); pump(); probe("child, popup destroyed", s); p_vkDestroySurfaceKHR(inst, s, NULL);

    /* layered windows (Wine gives them an ARGB visual): AE's splash, Home and tooltips are layered */
    {
        static const struct { DWORD ex; const char *name; } kinds[] = {
            {WS_EX_LAYERED, "layered"}, {WS_EX_LAYERED | WS_EX_TRANSPARENT, "layered+transparent"},
            {WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_NOACTIVATE, "layered topmost noactivate"},
        };
        for (int k = 0; k < 3; k++)
        {
            char t[96];
            w = CreateWindowExW(kinds[k].ex, L"vks", L"", WS_POPUP, 300, 300, 400, 300, main_w, NULL, NULL, NULL);
            s = surf(w); snprintf(t, sizeof(t), "%s, never shown", kinds[k].name); probe(t, s);
            SetLayeredWindowAttributes(w, 0, 255, LWA_ALPHA);
            ShowWindow(w, SW_SHOWNA); pump(); snprintf(t, sizeof(t), "%s, alpha 255 shown", kinds[k].name); probe(t, s);
            SetLayeredWindowAttributes(w, 0, 128, LWA_ALPHA); pump(); snprintf(t, sizeof(t), "%s, alpha 128", kinds[k].name); probe(t, s);
            SetLayeredWindowAttributes(w, RGB(0, 0, 0), 0, LWA_COLORKEY); pump(); snprintf(t, sizeof(t), "%s, colorkey", kinds[k].name); probe(t, s);
            SetWindowLongW(w, GWL_EXSTYLE, GetWindowLongW(w, GWL_EXSTYLE) & ~WS_EX_LAYERED); pump();
            snprintf(t, sizeof(t), "%s, layered removed", kinds[k].name); probe(t, s);
            DestroyWindow(w); p_vkDestroySurfaceKHR(inst, s, NULL);
        }
        /* a window becoming layered after its surface exists (UpdateLayeredWindow-style) */
        w = popup(main_w, WS_POPUP | WS_VISIBLE, 400, 300); s = surf(w); pump(); probe("plain popup visible", s);
        SetWindowLongW(w, GWL_EXSTYLE, GetWindowLongW(w, GWL_EXSTYLE) | WS_EX_LAYERED);
        SetLayeredWindowAttributes(w, 0, 200, LWA_ALPHA); pump(); probe("made layered after surface", s);
        DestroyWindow(w); p_vkDestroySurfaceKHR(inst, s, NULL);
    }

    /* churn: many short-lived popups, the query racing the destroy (AE's dialog_trace bursts) */
    {
        int fails = 0, cfails = 0;
        for (int i = 0; i < 200; i++)
        {
            VkSurfaceCapabilitiesKHR caps; uint32_t n = 0;
            w = popup(main_w, WS_POPUP, 146, 182); s = surf(w);
            SetWindowPos(w, 0, 1367, 788, 513, 236, SWP_NOZORDER | SWP_NOACTIVATE);
            if (i & 1) ShowWindow(w, SW_SHOWNA);
            if (p_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(phys, s, &caps)) cfails++;
            if (i & 2) DestroyWindow(w);
            if (p_vkGetPhysicalDeviceSurfaceFormatsKHR(phys, s, &n, NULL)) fails++;
            if (!(i & 2)) DestroyWindow(w);
            p_vkDestroySurfaceKHR(inst, s, NULL);
            if (!(i % 20)) pump();
        }
        printf("churn 200: caps failed %d, formats failed %d\n", cfails, fails);
    }
    /* After Effects (2026-12-10, DIAG build): the first formats query on a new surface for a visible child panel
     * (WS_CHILD|WS_VISIBLE|WS_CLIPSIBLINGS) failed once with VK_ERROR_INITIALIZATION_FAILED, a retry at once
     * succeeded. Child surfaces created and queried at once, many times (run with the X server busy). */
    {
        int fails = 0, rounds = getenv("ROUNDS") ? atoi(getenv("ROUNDS")) : 500;
        for (int i = 0; i < rounds; i++)
        {
            uint32_t n = 0; VkResult r;
            c = CreateWindowExW(0, L"vks", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, (i % 7) * 60, 118, 452, 400,
                                main_w, NULL, NULL, NULL);
            s = surf(c);
            if ((r = p_vkGetPhysicalDeviceSurfaceFormatsKHR(phys, s, &n, NULL)))
            {
                uint32_t m = 0;
                fails++;
                printf("child churn %d: formats %d, retry %d\n", i, r, p_vkGetPhysicalDeviceSurfaceFormatsKHR(phys, s, &m, NULL));
            }
            p_vkDestroySurfaceKHR(inst, s, NULL);
            DestroyWindow(c);
            if (!(i % 10)) pump();
        }
        printf("child churn %d: formats failed %d\n", rounds, fails);
    }
    DestroyWindow(main_w);
    return 0;
}
