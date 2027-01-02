# Patches

LinDobe is upstream Wine 11.20 plus these patches, applied in order. Each one fixes a
difference between Wine and Windows found by running the same Adobe workflow on both. How each
problem was found, with measurements and the test programs (in `tests/`), is in
[DEVLOG.md](DEVLOG.md); the method is in [HOW-IT-WORKS.md](HOW-IT-WORKS.md). Patches marked LinDobe are meant to go upstream
to WineHQ; help with that is very welcome.

| # | Wine component | What it fixes or adds | Origin |
|---|---|---|---|
| 0001 | libs | Embedded xml decl | PhialsBasement |
| 0002 | msvcrt | Unlinkframe null | PhialsBasement |
| 0003 | d2d1 | Geometry realization bitmap rt | PhialsBasement |
| 0004 | user32 | Stub SetWindowFeedbackSetting | LinDobe |
| 0005 | mshtml | Honour FEATURE_BROWSER_EMULATION | LinDobe |
| 0006 | mshtml | Implement queryCommandSupported Enabled | LinDobe |
| 0007 | mshtml | Location.port empty for default port | LinDobe |
| 0008 | appxdeploymentclient | AddPackageAsync reports completion | LinDobe |
| 0009 | kernelbase | Child inherits SetDllDirectory | LinDobe |
| 0010 | dwrite | Resolve system font paths via data dir | LinDobe |
| 0011 | winex11.drv | Client surface present uses toplevel visual | LinDobe |
| 0012 | mshtml | Add window.atob and btoa | LinDobe |
| 0013 | jscript | String.split empty separator embedded nulls | LinDobe |
| 0014 | dxcore | Attributes and IsIntegrated IsDetachable | LinDobe |
| 0015 | ntdll | Do not hold FLS lock across thread exit callbacks | LinDobe |
| 0016 | ntdll | Heap fail instead of crashing on unmapped pointer | LinDobe |
| 0017 | dwrite | Implement IDWriteTextLayout HitTestPoint | LinDobe |
| 0018 | ntdll, winecfg | Windows 11 as build 26100 24H2 | LinDobe |
| 0019 | win32u | Re present offscreen client surfaces after window surface flush | LinDobe |
| 0020 | win32u | Re copy offscreen vulkan surfaces after sparse presents | LinDobe |
| 0021 | d2d1 | Fix centre of rotated arcs bone shaped buttons | LinDobe |
| 0022 | winmm | Init devices before answering preferred device queries | LinDobe |
| 0023 |  | Heap skip corrupted free blocks instead of faulting under lock | LinDobe |
| 0024 | d2d1 | Implement layers masks and opacity via offscreen bitmap | LinDobe |
| 0025 | include, winex11.drv | Keep offscreen client windows at swapchain size and stretch | LinDobe |
| 0026 | dwrite | Let trailing whitespace hang when wrapping lines | LinDobe |
| 0027 | ntdll | Heap survive app heap corruption rebuild free lists keep subheaps | LinDobe |
| 0028 | winhttp | Long header lines and no credentials on cross host redirect | LinDobe |
| 0029 | windows.storage | Stream references clones and content type | LinDobe |
| 0030 | winex11.drv | Manage popups owned by layered windows | LinDobe |
| 0031 | windows.ui | Toast notification manager | LinDobe |
| 0032 | ntdll | Heap quarantine for listed processes | LinDobe |
| 0033 | rtworkq | Shut queues down without holding queues_section | LinDobe |
| 0034 | d2d1 | Layer bitmaps are premultiplied | LinDobe |
| 0035 | mshtml | MutationObserver and local script load events | LinDobe |
| 0036 | ntdll, wow64 | Ntdll TokenLinkedToken size query | LinDobe |
| 0037 | kernelbase | Token process from service on user desktop | LinDobe |
| 0038 | include, ntdll, server | Ntdll token integrity levels | LinDobe |
| 0039 | winhttp | Return available data and drop raw content length when decompressing | LinDobe |
| 0040 | win32u | Font cache family name | LinDobe |
| 0041 | rtworkq | Serial queue lifetime | LinDobe |
| 0042 | d2d1 | No join for straight continuation | LinDobe |
| 0043 | win32u | Pick up fonts added by other processes | LinDobe |
| 0044 | ntdll | Wow64 remote breakin | LinDobe |
| 0045 | win32u | Dialogwin trace channel | LinDobe |
| 0046 | winhttp | Queue async receive response | LinDobe |
| 0047 | gdi32, include, win32u, wow64win | D3dkmt open adapter from hdc and vblank wait | LinDobe |
| 0048 | gdiplus | Honour padded source stride when blending PARGB to a DC | LinDobe |
| 0049 | gdi32 | CreateBitmapIndirect reads rows bmWidthBytes apart | LinDobe |
| 0050 | dxgi | Composition swapchains present to the DirectComposition target | LinDobe |
| 0051 | dcomp | Minimal device target and visual for swapchain content | LinDobe |
| 0052 | dwrite | Last resort font uses the system collection for ranges without one | LinDobe |
| 0053 | win32u, winex11.drv | Recreated swapchains get the window size not the old offscreen size | LinDobe |
| 0054 | ntdll | Private assemblies from the `<probing privatePath>` of a module's `.config` file (After Effects loads Mocha AE) | LinDobe |
| 0055 | mshtml | ChildNode remove, replaceWith, before, after (cause found by NickPittas, #2) | LinDobe |
| 0056 | mshtml | HTMLInputElement indeterminate is stored instead of E_NOTIMPL (NickPittas, #2) | LinDobe |
| 0057 | jscript | Object.entries, Object.values, Object.assign in ES5+ modes (NickPittas, #2) | LinDobe |
| 0058 | win32u | Implement DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL | switch87 |
| 0060a | comdlg32 | Experimental: XDG desktop portal file dialogs (your desktop's own file picker), off unless `WINE_FORCE_PORTAL=1` or `HKCU\Software\Wine\X11 Driver\FileDialogPortal` = `always`/`auto` | NickPittas (AE4Linux); Wine MR 10060 by Alexander Wilms |
| 0060b | comdlg32 | Portal dialogs: custom controls as choices (After Effects Import As / Sequence), document portal host paths | NickPittas (AE4Linux) |
| 0061 | d2d1 | Insert triangulation segments iteratively and give up when they do not converge (After Effects' Render Queue panel overflowed the stack) | LinDobe |
| 0062 | server | Read and write process memory through a live thread id (winedbg on processes whose main thread exited) | LinDobe |
| 0063 | dwrite | No FreeType auto-hinting, unhinted glyph run outlines as on Windows | nvb-uy |
| 0064 | dwrite | Quarter-pixel glyph positions in natural modes instead of truncated ones (uneven letter spacing) | nvb-uy |
| 0065 | win32u | No FreeType auto-hinting for GDI text | nvb-uy |
| 0066 | d2d1 | Draw to a multisampled copy of the target bitmap (`WINE_D2D_MSAA`, default 8, 0 off) | nvb-uy |
| 0067 | d2d1 | Analytic coverage for curve fills and strokes | nvb-uy |
| 0068a | include | SmoothingModeAntiAlias8x4 and SmoothingModeAntiAlias8x8 | Wine MR 12221 by Thomas Ritter |
| 0068b | gdiplus | Antialiased filled paths (Photoshop toolbar pills and icons) | Wine MR 12221 by Thomas Ritter |
| 0068c | gdiplus | Antialiased thin lines one pixel wide | Wine MR 12221 by Thomas Ritter |
| 0068d | gdiplus | Antialiased lines widened with the default flatness | Wine MR 12221 by Thomas Ritter |
| 0069 | win32u | Offscreen swapchains present immediately and vsync is paced to the display refresh rate, 59 to 237 fps at 240 Hz under XWayland (`WINE_OFFSCREEN_PACING`, `WINE_OFFSCREEN_REFRESH`) | nvb-uy |
| 0070 | win32u | Copy waited-for offscreen presents only after they completed | nvb-uy |
| 0071 | msvcp140 | Concurrency::details::platform::GetNextAsyncId (AdobeNotificationHelper aborted on the stub) | nvb-uy |
| 0072 | win32u | An explorer without a desktop window doesn't start another one (Creative Cloud's 6.11 self-update started 250 explorers and took the session down) | LinDobe |
| 0073 | win32u | get_desktop_window connects a thread that never loaded user32 to the default desktop (Creative Cloud's update helper) | LinDobe |
| 0074 | win32u | Processes with a restricted token read the display configuration (they saw a 1024x768 screen) | LinDobe |
| 0075 | winex11, win32u, server | Pen tablets under XWayland from XInput2: continuous wintab packets with pressure, and Windows Ink pen pointers with pressure and tilt | LinDobe |
| 0076 | d2d1 | Command lists play back in DrawImage() (After Effects' "Direct2D Drawbot error", blank panels) | LinDobe |
| 0077 | win32u | The user lock and the hardware profile key are set up on first use, for processes that reach win32u before user32 initializes it (CC 6.11 update helpers hung on their first window) | LinDobe |
| 0078 | win32u | Loading the font cache reuses a family the process already has; a duplicate (empty key left by Adobe Fonts sync, same name as a host font) corrupted the family tree and crashed every new process | LinDobe |
| 0079 | d2d1 | Unpremultiply effect; DrawImage() draws Premultiply/Unpremultiply effects as their input (After Effects viewer overlay) | LinDobe |
| 0080 | win32u | Imported Vulkan memory keeps its NT handle; no NULL Win32 handle for memory that was not exported | LinDobe |
| 0081 | win32u | D3DKMT escapes returning the host fd of shared resources and fences (CUDA interop through nvcuda) | LinDobe |
| 0082 | win32u | A window's offscreen present leaves out visible child windows that present their own surface (Premiere Pro's Import and Export modes stayed black under the main window's swapchain) | LinDobe |
| 0083 | win32u | Re-presenting offscreen surfaces (0019) no longer waits for surfaces_lock under the user lock; Premiere deadlocked while dragging timeline clips | Cikappa2904 |
| 0084 | d2d1 | Shape shaders compiled once per process instead of per render target; Premiere's UI thread spent 71% of its time in d3dcompiler_47 | Cikappa2904 |
| 0085 | opencl | clCreateCommandQueueWithProperties (OpenCL 2.0), mapped to the 1.2 call; Premiere quit after the splash on AMD (rusticl) without it (#15) | LinDobe |
| 0086 | rpcss | Classes registered by a COM server that was killed or crashed are dropped, so scripts reach the restarted app (0x800706ba before) | LinDobe |
| 0087 | win32u, winex11 | A window the window manager activates goes to the top of Wine's z-order; with two Adobe apps open, Illustrator's canvas ignored every click and drag | LinDobe |
| 0088 | oleaut32 | Type libraries with empty strings save: InDesign's scripting type library was never written, so other programs could not script InDesign over COM (DoScript unknown) | LinDobe |
| 0089 | d2d1 | A path geometry whose Close failed streams nothing (its figures were freed but still counted): After Effects' Render Queue panel no longer stays blank and stops AE's idle work | LinDobe |
| 0090 | winex11 | A plain popup an app activates stays unmanaged: in InDesign, after double-clicking a word, Ctrl shortcuts no longer type the letter (Ctrl+B typed "B") | LinDobe |
| 0091 | winex11 | A window owned by an invisible window is made transient for the first visible owner: Illustrator's floating panels (Transform, Color...) show again and no longer block clicks on the canvas | LinDobe |
| 0092-0100 | various | Thread start-up, installers, Acrobat's update patches (mspatcha, msi), its sandbox pipes, EndTask. Listed in CHANGELOG.md |
| 0101 | various | Functions Adobe's apps import that Wine lacked: implemented, forwarded, or answering "nothing here" (docs/DLL-MAP.md) |
| 0102 | various | Stubs from subsystems Wine lacks return an error instead of aborting the process. The subsystems still do not work |
| 0103 | crypt32, wintrust | Two signature-check bugs: Acrobat crashed at start, acrotray and AdobeCollabSync aborted |
| 0104 | winex11 | Photoshop's contextual task bar stays with Photoshop instead of above every other app |
| 0105 | mshtml | `document.createTreeWalker`, `NodeFilter`, URLs longer than 2084 characters. Adobe's too-many-devices page draws |
| 0106 | jscript | The URI functions handle emoji and other surrogate pairs |
| 0107 | ntdll | The machine ID also comes from `/etc/machine-id`, so Adobe doesn't count the Flatpak as a new device |
| 0108 | winex11 | Floating overlays (HUD readouts, tooltips, splash) lose their stale dark boxes on compositors that ignore X shapes, such as Hyprland. By chikasimp (#23). By ZachFB-Studios |
| 0109 | wineboot | No Wine window while the prefix updates. By nvb-uy |
| 0110 | user32 | Windows without an icon of their own show the app's icon instead of the Wine logo. By nvb-uy |
| 0111 | win32u | Opt-in X11 Driver `Decorated` = `owned`: the window manager frames dialogs, main windows keep their own frame. By nvb-uy |
| 0112 | explorer | Tray icons carry their tooltip as a name, so XEmbed tray hosts can label them. By nvb-uy |
| 0113-0118, 0121-0124 | gdiplus, win32u | Faster GDI+ drawing (clipping, anti-aliased fills, alpha blends, downscaling, gradients) with the same pixels. Photoshop's scripted top-30 tasks ran in 48 s instead of 77 s. By nvb-uy |
| 0119 | win32u | Text widths match what is drawn for fonts without anti-aliasing, so message boxes no longer cut off their last letters. By nvb-uy |
| 0120 | comdlg32 | Extra buttons in file dialogs are as wide as their label ("Open from Adobe cloud storage"). By nvb-uy |
| 0125 | win32u | Stopgap: a window that has just appeared is repainted once, so After Effects' dialogs no longer come up as black boxes. `WINE_SHOW_REDRAW=0` turns it off |
| 0133 | comctl32 | Hide tracking tooltips when Photoshop or Illustrator deletes the tracked tool before deactivating tracking |
| 0134 | dxgi | Route `WaitForVBlank` through the existing D3DKMT wait (0047), allowing JUCE's VBlankThread to deliver frame notifications and finish shutdown. Mister Horse investigation: [MISTER-HORSE.md](MISTER-HORSE.md). By martirale |
| 0135 | kernelbase, kernel32 | Add `ReadDirectoryChangesExW`: basic notifications work, extended notifications return an explicit unsupported error instead of aborting. Lets Animation Composer try its existing legacy notification fallback. By martirale |
| 0136 | win32u | Keep vkd3d's presentation visible when another client surface targets the same HWND; release ownership with the swapchain. Mixed probe and After Effects/Animation Composer playback, save/reopen and render pass; After Effects 5/5, Premiere 7/7 and Photoshop 10/10 in LinDobe's click suites. By martirale |
| 0137 | comctl32 | Group boxes paint without the paint buffer from 0131, so their interior is no longer black (Lightroom Classic's Preferences, and every themed group box). By eriksimonic in #36 |
| 0138 | winex11, win32u | Refresh cached alpha surfaces after mapping and invalidate their cached shape for a full exposure, so Photoshop's measurement overlays do not retain black padding. Reproducer and compositor notes: [PHOTOSHOP-OVERLAYS.md](PHOTOSHOP-OVERLAYS.md). By martirale |
| 0140 | winex11 | Limit the 0138 map-time refresh to unmanaged alpha windows, preserving Smart Guides while avoiding Photoshop's extra panel shadow outline and loss of interaction on Hyprland/XWayland. Validation: [PHOTOSHOP-OVERLAYS.md](PHOTOSHOP-OVERLAYS.md). By martirale in #41 |
| 0141 | winex11 | Synchronize externally moved unmanaged popups so Photoshop's font picker selects the row under the cursor; desktop and embedded windows keep their previous behavior. By martirale in #42 |
| 0142 | win32u, server, winex11 | Compose opaque layered GDI children over per-pixel parents, restoring font/size drawing in Photoshop's Type Context Bar. Scope and validation: [PHOTOSHOP-CONTEXT-BAR.md](PHOTOSHOP-CONTEXT-BAR.md). By martirale in #42 |
| 0143 | winex11 | Deliver an XDND drop to IDropTarget::Drop outside the X event context, so a modal dialog opened during the drop (Illustrator's "Missing Fonts") gets input instead of freezing the app. Test: tests/dragdrop/dropdlg.c. By ZachFB-Studios in #43 |
| 0144 | mfmediaengine | Media Engine autoplay and the HWND rendering mode (a render thread draws frames into the window), so Photoshop 2027's What's New videos play instead of staying blank. Tests: tests/mf/mfautoplay.c, mfhwnd.c |
| 0145 | msvproc, mf | Use the positive MF_MT_DEFAULT_STRIDE as the pitch of plain buffers, and copy a stride only between equal subtypes, so 854-wide videos are no longer sheared. Test: tests/mf/mfhwnd.c layout (clip from mkvideo.sh) |
| 0146 | msvcrt | strtod, the scanf family and a few _l functions keep the locale they fetched for their nested calls, so another thread's setlocale cannot free it mid-call (After Effects 2027 crashed at most starts). Test: tests/locale/localerace.c |
| 0147 | windows.media.playback.mediaplayer, mfmediaengine | WinRT MediaSource (CreateFromUri, IMediaSource2/3/4), AdaptiveMediaSource statics, MediaPlaybackItem, and a MediaPlayer on the Media Engine with playback session, events and frame server (CopyFrameToVideoSurface); the Media Engine's WIC transfer reads bottom-up frames upright. Lightroom Classic's What's New videos play instead of "Unable to play this video". With patches-deps/dxvk-3.1.1-winrt-surface-interop.patch (d3d11 CreateDirect3D11SurfaceFromDXGISurface). Test: tests/mf/mfwinrt.c |
| 0148 | dxgi | Retain D3D11 composition content outside Present1 dirty rectangles, preventing mixed After Effects/Premiere tabs in Mister Horse Product Manager; history resets on full presents and successful buffer resizing. Test: tests/dxgi/dirty-composition.c. By martirale |
| 0149 | wine.inf | Initialize CommonW6432Dir in native 64-bit registry sections without overwriting a customized value, allowing Adobe UPIA to construct its common UXP plugin path. Test: tests/misterhorse/native-common-files.c. By martirale |
| 0150-0177 | various | 27 fixes ported from [Neutron](https://github.com/Nico-LaFoucate/neutron-wine) release-187, each with Neutron's header, credit and kill switch: Acrobat's ITextPara getters and readable comment text (riched20), Photoshop combo lists that no longer pick on the opening press, Bridge font links and menu shortcut columns, Wine's own file descriptors above 1024 (a Lightroom crash), menu and dark-palette readability, MSI rollback and product enumeration, WinINet redirects and timeouts, the unsecapp WMI sink server, and more. List: [patches/README.md](../patches/README.md) |
| 0178-0179 | opencl | Neutron's `cl_khr_d3d11_sharing` with host-buffer copies (their 135 and 137), replacing 0127: After Effects on Intel and AMD offers Advanced 3D and draws it. Checked on an Iris Xe; Premiere 7/7 |
| 0180 | wintypes | ApiInformation's `Is*Present` queries answer with S_OK (FALSE, or TRUE for listed contracts and registered runtime classes) instead of E_NOTIMPL: Lightroom (desktop, not Classic) no longer shows "(unknown C++ exception)" and "can only init the Organize Module once" at start (#56). Test: tests/winrt/apiinfo.c |
| 0181 | win32u | Negative MAT2 values stay negative when converted to FT_Fixed (they widened to +65535.0): Audition's Loudness Radar Meter no longer grows to 12 GB on vertically flipped glyphs. Test: tests/ggoflip/ggoflip.c |
| 0182 | d2d1 | An HWND render target whose window is destroyed gives up its swapchain and answers D2DERR_RECREATE_TARGET: Audition's panels no longer go black after many workspace changes (278 -> 182 MB per change). Test: tests/d2dleak/d2dleak.cpp |
| 0183 | msvcp110/120/140 | Implement `std::_Throw_Cpp_error` (a `std::system_error`) instead of the aborting stub: Premiere 2027 no longer hangs when its GPU memory is full. Test: tests/misc/throwcpp.c |
| 0184 | shell32 | File system changes reach `SHChangeNotifyRegister` clients with SHCNRF_InterruptLevel: Premiere's Production panel follows its folder. Test: tests/misc/shnotify.c |
| 0185 | server | A subtree directory watch also covers the subdirectories that exist when it starts. Test: tests/misc/dirwatch.c |
| 0186 | winhttp | A request on an async session without a status callback completes synchronously: After Effects 2027's Help items open instead of "Unable to display online help" |
| 0187 | win32u | Full window handles are sign-extended, as the server's: After Effects 2027's docked panels no longer keep top-level X windows (black boxes over the menu bar) |
| 0188 | winex11 | Vulkan surfaces use their own X connection: no deadlock between NVIDIA's present and an Xlib call on the shared display (Photoshop 2027 black or frozen canvas after document opens) |
| 0189 | winex11 | Unmanaged popups are mapped transparent and shown with their first frame (at most `WINE_POPUP_VEIL` ms, default 150, 0 off): no black flash moving along Photoshop's menu bar (#64) |
| 0190 | gdiplus | A visibility test with a rect that rounds to zero width or height answers FALSE, as Windows does (Illustrator culls with ~0.98 px rects; they built the whole clip as an HRGN each): Illustrator 2026's UI thread no longer sits at 100% with a large document open. Test: tests/gdiplus/isvisible.c (checked on Windows 10). By ZachFB-Studios |
| 0191 | gdiplus | Edge lists are sorted by scanline buckets instead of qsort: path regions build 3-5x faster. By ZachFB-Studios |
| 0192 | gdiplus | GdipIsVisibleRect keeps the visible clip's HRGN until the clip or graphics bounds change. Test: tests/gdiplus/isvisible.c. By ZachFB-Studios |
| 0193 | gdiplus | GdipIsVisiblePathPoint builds only the tested pixel. Test: tests/gdiplus/isvisible.c. By ZachFB-Studios |
| 0194 | gdiplus | GdipIsVisiblePoint answers from the cached visible clip (14 -> 0.11 us on a path clip) and tests the point in device space once, not with the world transform applied twice. Test: tests/gdiplus/isvisible.c. By ZachFB-Studios |
| 0195 | server | `wineserver -k` reaches a server in another pid namespace (another Flatpak sandbox, where the lock owner's pid reads as 0) through a `kill` FIFO in the server directory: `lindobe off` stops Wine from any sandbox (#63). Test: unshare -Upf --map-current-user wineserver -k |
| 0196 | dwrite | Skip glyphs with unrepresentable origins and reject texture dimensions that overflow bitmap size or offset calculations. Test: `tests/dwrite/glyph-origin.c`. By martirale |
| 0197 | wintab32 | `WTInfo(0)` (the largest record size) is answered from a 500 ms cache, and `WTPacketsGet` on an empty queue leaves the caller's buffer alone; the "Return proper size" fixme prints once. Photoshop 2027 with WinTab polls both in a tight loop while a pen draws: one stroke made 85,654 calls into the X11 driver before, 15 after; pressure unchanged (#76). |
| 0198 | server | A pen's hover `WM_POINTERUPDATE` merges with the last queued one of the same pointer, and `WM_MOUSEMOVE` merges past hover updates, as Windows coalesces them. A hovering pen queued an update and a mouse move per report, so nothing merged; Photoshop fell behind and the next stroke drew nothing for seconds (#76). Updates while touching are kept. Emulated OpenTabletDriver pen hovering 4 s at 1000 Hz: backlog 10.2 s -> 0 |
| 0199 | win32u, server | Hook chains are cached per thread while the queue's hook serial is unchanged; NotifyWinEvent skips events outside the thread's WinEvent hook range. Hooked SendMessage 43.75 -> 0.93 us. One-shot hooks that unhook themselves behave as before. Contributed by ZachFB-Studios (#77) |
| 0200 | win32u, server | GetProp results are cached per thread while the window's prop serial is unchanged: 8.38 -> 0.10 us. Contributed by ZachFB-Studios (#77) |
| 0201 | win32u | Owned popups already in place are not restacked when their owner is raised: 763 -> 79 us for 13 popups. Contributed by ZachFB-Studios (#77) |
| 0202 | winex11 | The owned-popup scan runs only when a managed window has an owner. Contributed by ZachFB-Studios (#77) |
| 0203 | winex11 | The visible window above is found from one window list instead of one request per hidden window. Contributed by ZachFB-Studios (#77) |
| 0204 | win32u, server | Activating a window raises it only when a visible, unowned, non-topmost window is above it (one round trip). Contributed by ZachFB-Studios (#77) |
| 0205 | win32u | `WM_SETTEXT` with unchanged text skips the server and the driver. Contributed by ZachFB-Studios (#77) |
| 0206 | win32u | Child create/destroy/reparent/show updates the top-level window only when the child can change it (layered or GL/Vulkan). Contributed by ZachFB-Studios (#77) |
| 0207 | win32u | RedrawWindow of a window known to be hidden is not sent to the server. Contributed by ZachFB-Studios (#77) |
| 0208 | winex11 | Unmanaged windows are typed `_NET_WM_WINDOW_TYPE_UTILITY` instead of DIALOG, so Hyprland no longer focuses Photoshop's drag readout and tooltips. Contributed by ZachFB-Studios (#77) |
| 0209 | win32u | Click-through layered popups get an X window cut to the pixels they draw: no frosted boxes behind Photoshop's drag readout on blurring compositors. Contributed by ZachFB-Studios (#77) |
| 0210 | dwrite | Translate glyph bounds in 64-bit arithmetic and skip glyphs whose translated rectangle cannot be represented. Test: `tests/dwrite/glyph-origin.c`. By martirale |
| 0211 | win32u | Late copies of offscreen (child window) Vulkan surfaces are scheduled instead of waited for inside the present: After Effects' panels no longer appear one after another (present 11 -> 1 ms). Contributed by ZachFB-Studios (#84) |
| 0212 | win32u | Offscreen swapchains paced for FIFO share one refresh grid, so they no longer wait for each other's vsync sleep. Contributed by ZachFB-Studios (#84) |
| 0213 | win32u, server | Invalidations already covered by one the thread sent are skipped while the desktop's paint serial is unchanged. Contributed by ZachFB-Studios (#84) |
| 0214 | win32u | `SetCursor` with the cursor that is already set skips the server. Contributed by ZachFB-Studios (#84) |
| 0215 | winewayland, win32u, winevulkan | Native Wayland driver: child window surfaces in paint order, GDI children (Edit fields) shown above swap-chain panels, MAILBOX and a 50 ms present-wait cap for child swap chains so a hidden workspace no longer freezes After Effects. Contributed by ZachFB-Studios (#88) |
| 0216 | winewayland | Native Wayland driver: a maximized configure that isn't the monitor's work area is treated as a normal window (Photoshop / Illustrator content no longer cropped), and dialogs get their owner as xdg parent so compositors float them. Contributed by ZachFB-Studios (#88) |
| 0217 | winewayland | Native Wayland driver: the Win32 window rect is kept inside its monitor, so clicks aren't clamped onto one column. Contributed by ZachFB-Studios (#88) |
| 0218 | winewayland | Native Wayland driver: drag and drop from Wayland apps. Files dropped from a file manager arrive as CF_HDROP, text as CF_UNICODETEXT (own wl_data_device when the clipboard uses wlr-data-control). Contributed by ZachFB-Studios (#88) |
| 0219 | winewayland | Native Wayland driver: menus and flyouts drawn by the app stay attached to their window when activated, so they open where the app puts them (After Effects dropdowns were centred on the monitor). Contributed by ZachFB-Studios (#88) |
| 0220 | win32u | Child fonts reuse their face's font file info instead of a path lookup + stat + xattr reads each (30-60k per Adobe launch). Contributed by ZachFB-Studios (#92) |
| 0221 | ntdll, server | Loading a DLL with TLS gets all thread TEBs in one request instead of three per thread. Protocol 970 -> 971. Contributed by ZachFB-Studios (#92) |
| 0222 | win32u, server | SetWindowPos skips the window shape request when no shape is set. Protocol 971 -> 972. Contributed by ZachFB-Studios (#92) |
| 0223 | ntdll | Files without reparse / DOS-attribute xattrs are remembered, so their xattrs aren't read on every stat. Contributed by ZachFB-Studios (#92) |
| 0224 | ntdll | Directory listings are cached for case-insensitive lookups (validated by dev/ino/mtime, under 3 s old). Contributed by ZachFB-Studios (#92) |
| 0225 | win32u | Vulkan surface capabilities are cached while the window size is unchanged (under 1 s old). Contributed by ZachFB-Studios (#92) |
| 0226 | win32u | Out-of-date is returned before an old-size swapchain image is acquired: no stretched frame after a resize. Contributed by ZachFB-Studios (#92) |
| 0227 | kernelbase | Module enumeration on a handle to the calling process reads the loader list directly. Contributed by ZachFB-Studios (#92) |
| 0228 | winewayland | Native Wayland driver: floating panels (Photoshop, Illustrator) are windows of their own instead of stuck to the main window. Contributed by ZachFB-Studios (#92) |
| 0229 | winewayland | Native Wayland driver: a window the app drags itself (a floating panel by its tab bar) is moved by the compositor. Contributed by ZachFB-Studios (#92) |
| 0230 | winewayland | Native Wayland driver: no window-tree walk per child window move; Photoshop's 9 s stall on the first text layer selection is gone. Contributed by ZachFB-Studios (#92) |
| 0231 | winewayland | Native Wayland driver: a floating panel's parent is its nearest owner that is a window of its own, so KWin keeps it above the main window (Photoshop's panel is owned by its drop shadow). Follow-up to 0228 (#92) |
| 0232 | winewayland | Native Wayland driver: only the right Alt key (AltGr) types AltGr symbols, so Ctrl+Alt shortcuts no longer type a symbol into the dialog they open (Photoshop Image Size: empty Width field) and Alt+letter menu shortcuts work |
| 0233 | winewayland | Native Wayland driver: a hidden window's client surface is hidden even when the app released it first; Photoshop's document tabs (Edit Contents, Ctrl+Tab) show the right document. Contributed by ZachFB-Studios (#95) |
| 0234 | winewayland | Native Wayland driver: the restack lists the window tree in a few server requests instead of one per window, and takes no user lock. Contributed by ZachFB-Studios (#95) |
| 0235 | winewayland | Native Wayland driver: a floating panel is an xdg_popup at its Win32 place on the main window, so a layer drag over the canvas no longer stops at the panel's invisible Win32 position, and a dragged panel keeps up with the pointer. Replaces 0228's toplevel. Contributed by ZachFB-Studios (#100) |
| 0236 | wineserver | A window dragged partly past the left or top edge of the screen keeps its real position. Wine computed it as about 32 million pixels in apps whose DPI differs from the monitor's (After Effects), which froze and then crashed the app. Upstream Wine 11.20 bug |
| 0237 | comdlg32 | Save As dialog: the suggested file name starts selected, as on Windows, so a name typed at once replaces it instead of going in front of it (After Effects saved "nameUntitled Project.aep") |
| 0238 | winex11 | Vulkan surfaces: Wine waits until the X server has created a panel's window before the GPU driver uses it. The NVIDIA driver could fail its first query on a new panel (After Effects logged "Failed to query surface formats") |
| 0239 | winex11 | A borderless popup that covers its owner's window (Acrobat's dimmer behind "What's new" and other modal dialogs) is a normal window now, so the dialog opened after it shows above it instead of hidden underneath (#63). Test: tests/misc/dimoverlay.c |
| 0240 | d2d1 | Direct2D lets go of a drawing target and its brushes after each draw and drops cached layer images of an old size. After Effects' video memory grew about 70 MB each time its panel layout changed and never came back |
| 0241 | crypt32 | A certificate store closed with the "force" flag while the app still holds certificates from it is kept until the last one is released. Acrobat does this at every exit and ended with "Assertion failed: !context->ref" and exit code 3 (#63). Test: tests/misc/certforce.c |
| 0242 | msi | Acrobat updates install. A patch that supersedes earlier ones in its family (MsiPatchSequence) now replaces them instead of being applied on top of them, and when a delta does not match the file on disk (or the file is missing) it is applied to the original file from the installation source or Acrobat's setup-file cache. Before, Acrobat's update reported success and changed no file |
| 0243 | winex11 | On a desktop with no compositor, the mostly transparent pixels of a see-through window are left out instead of drawn solid. Acrobat's dimmed window showed two black strips there (#63). Test: tests/misc/ulwalpha.c |
| 0244 | msi | Acrobat's incremental updates (`_incr.msp`) install. They are made on top of the last full update, so that one is no longer left out as replaced, and their files are numbered after it instead of inside its range. Before, the update reported success and changed no file (#116) |
| 0245 | win32u | Scroll bars draw themselves when a window is printed into a picture (WM_PRINT), also while hidden, as on Windows. Acrobat's darkened copy of its window behind "What's new" had black strips where its scroll bars are (#63). Test: tests/misc/sbprint.c |
| 0246 | ntdll | Locks that no other thread is waiting on are taken and released about twice as fast (Windows' SRW locks; before, every release went through a shared wait-queue lock). After Effects' Face Tracking (Detailed Features) runs about 20% faster; other apps that lock very often gain too (#101). Tests: tests/misc/srwbench.c, srwstress.c |
| 0247 | qmgr | Finished background downloads (BITS jobs) disappear from the list, as on Windows. Adobe's updater found its finished job again and failed with "BITS Resume failed" (error 140300), so it downloaded nothing (#116, #63). Test: tests/misc/bitsget.c |
| 0248 | msi | Installer progress handlers get no record for the start and end messages, as on Windows. Adobe's updater looped for 22 minutes on the bogus record and gave up; it now installs Acrobat updates by itself in about 3 minutes (#116, #63). Test: tests/misc/uirec.c |
| 0249 | qmgr | Failed background downloads (BITS) explain themselves as on Windows: error and context descriptions ("HTTP status 404: The requested URL does not exist on the server.") and the protocol, from Windows' own message texts. And every HTTP error status now fails the download: before, a 403 or 500 counted as success and the server's error page was kept as the file. Adobe's updater logged an error code instead of the reason (#116) |
| 0250 | winex11 | Popups stay transparent one compositor frame after their first frame (`WINE_POPUP_VEIL_SETTLE` ms, default 25, 0 = with the frame as in 0189): Photoshop's document-tab right-click menu no longer flashes as a black box (#64) |
| 0251 | winex11, wintab32 | A pen tablet that appears after the app started gets pressure: an unknown tablet device makes wintab read the devices again and attach the open contexts; on XWayland with no tablet yet, wintab reports the device and cursors XWayland will create (Photoshop asks once at startup and turns WinTab off otherwise); a failed load is retried after 2 s |
| 0252 | ntdll | Work can still be submitted to a thread pool after CloseThreadpool, as on Windows (the pool lives until its objects are freed). Photoshop 2027 did this when quitting and Wine stopped it with an assertion, about one quit in 13 |
| 0253 | mshtml, urlmon | Web pages inside apps can send DELETE and other request types (before, only GET, PUT and POST; PUT went out as POST). Adobe's "Sign out of another device" page failed with "our server is not responding" (#149) |
| 0254 | mshtml | `window.location = url` navigates again in IE9+ pages (the write was silently ignored). Adobe's licensing pages end that way: their Continue and Quit buttons did nothing (#149) |
| 0255 | winex11 | A plain popup owned by an app's main window is handed to the window manager, so it stays with that window. Acrobat's quick-tools strip stayed above every other app on KDE Wayland (#145). Menus, drop-down lists and tooltips are left out: handed over, Illustrator's menus lost their clicks (#165) |
| 0256 | mshtml | Text boxes in Wine's built-in browser clip their text where Windows does (at the padding's outer edge). The link on Adobe's QR code sign-in page showed only its top half |
| 0257 | winewayland | Wayland mode on an in-between scale (125%, 140%, 175%): windows draw at the next 50% step and the desktop scales them down, as macOS does (WINE_WAYLAND_SCALE_UP, on by default in LinDobe) |
| 0259 | taskschd | Scheduled tasks can have time and boot triggers and keep their principal (user, logon type, run level), as Adobe's background tasks set them up. Contributed by Randy Northrup (#164) |
| 0260 | advapi32 | A file's integrity label can be read and written (LABEL_SECURITY_INFORMATION). Contributed by Randy Northrup (#164) |
| 0261 | winhttp | Compressed downloads: only the encodings the app enabled are decoded, a decoded reply drops its Content-Encoding header, and unread data is kept. Contributed by Randy Northrup (#164) |
| 0262 | gdiplus | The Blur effect works (GdipBitmapApplyEffect). Illustrator's Window > Info crashed now and then while it built the panel |
| 0263 | winex11 | With a compositor, a see-through (layered) window is cut out by its alpha channel and input shape instead of an X shape of thousands of rectangles. KWin redid that shape on every mouse move, so Illustrator lagged while Help > About was open (#165) |
| 0264 | server | While a pen draws, its mouse moves are merged like those of a mouse. They piled up during quick strokes, and Photoshop finished the ink up to 0.9 s after the pen was lifted (#76) |
| 0265 | win32u | When another application comes to the front over a resting pointer, Wine no longer takes the pointer to be over its own covered window. Acrobat left a tooltip on top of the other application (#145) |
| 0266 | wintab32, winex11, win32u | Pen packets keep coming while the application is busy, and each keeps its own position and comes before its mouse click. Photoshop drew the start of fast strokes as a straight line (#76) |
| 0267 | server | The registry is saved in the background. Every application froze for about half a second each time, at most every 30 seconds (#76) |
| 0268 | wscript, scrrun, wshom.ocx | Scripts have standard streams (WScript.StdIn, StdOut, StdErr) and can read pipes line by line. The InDesign MCP server feeds its commands to a VBScript this way |
| 0269 | msado15 | ADODB.Stream handles text in any charset, files, lines and copies: how scripts read and write UTF-8 |
| 0270 | vbscript | Err.Number is set for every kind of failed call. Some left it at 0, so a script went on as if the call had worked |
| 0271 | websocket | The Windows WebSocket library is implemented (it only answered "not implemented"). Lightroom's channel for external controllers runs on it |
| 0272 | d2d1 | Drawing from several threads at once no longer corrupts the shared graphics context. Lightroom could freeze for good while it filled its thumbnail grid |
| 0273 | winex11 | A menu that takes the keyboard focus itself stays open under GNOME. More than one in three right-clicks on Illustrator's tools opened a menu that closed again before it could be seen (#181) |
| 0274 | msvcrt, windowscodecs | Two threads never get the same temporary file, and JPEGs are decoded in memory. Photoshop's Adjustments panel showed preset previews in wrong colours, or none, because pictures decoded at the same time overwrote each other |
| 0275 | d2d1 | Rotated bitmap brushes are scaled along the right axes. In Lightroom Classic, portrait thumbnails in the Library grid and filmstrip were cut off or missing. By ZachFB-Studios |
| 0276 | comdlg32 | In a file dialog, selecting a folder and pressing Open opens the folder. Before, the button did nothing (#181) |
| 0277 | winex11 | A colour-keyed window inside another window no longer gets an X window of its own. Lightroom had an invisible one over the whole desktop, and clicks in other programs were lost while it ran (#198, since 0.8.1, from 0263) |
| 0278 | winewayland | Native Wayland mode: the newer clipboard protocol (`ext_data_control_v1`), the only one KDE offers. Text copied in an app reaches Linux programs also when no app window has the focus |
| 0279 | winewayland | Native Wayland mode: pictures copied as Windows bitmaps, as Photoshop does, reach Linux programs, and the other way round (image/bmp) |
| 0280 | winewayland | Native Wayland mode: apps are told when a Linux program takes the focus (they were not), so Photoshop pastes what was copied there instead of its own older copy, and open menus close |
| 0281 | winewayland | Native Wayland mode: switching to a Linux program no longer deletes the selected text of a field |
| 0282 | imm32, win32u | With an input method active (always so in native Wayland mode) each key reached the app twice, first as VK_PROCESSKEY; Photoshop ignored Ctrl+Enter |
| 0283 | win32u, winewayland | Native Wayland mode: accents typed with dead keys (á, ã, ô) work, as on Windows and in the default X11 mode |
| 0284 | comdlg32 | Open and Save dialogs accept paths typed with `/` (`C:/dir/file`, `dir/file`), as on Windows |
| 0285 | gdiplus | `get_bitmap_sample_size()` uses `floorf`/`ceilf` for `InterpolationModeNearestNeighbor` instead of `gdip_round()`, fixing a 1px magenta (`0xffcd0084`) out-of-range sentinel line across Lightroom Classic's 9-slice buttons at 150% DPI. By eriksimonic |
| 0286 | kernelbase | Reading a file's version info no longer maps and relocates the whole file as an image. Lightroom Classic asks for the version of `Photoshop.exe` 72 times per star rating and froze for about 7 s each time. By eriksimonic |
| 0287 | winewayland | Native Wayland mode: the size of a maximized window is kept when 0216 treats it as a normal one; without a tiled state it was thrown away and the window stayed at its old size (seen on COSMIC). By eriksimonic |
| 0288 | winewayland | Native Wayland mode: an app no longer hangs for good when the compositor holds all three window buffers, as COSMIC does while a window is resized by its edge. By eriksimonic |
| 0289 | winewayland | Native Wayland mode: popups of the same window are stacked as in Win32. Lightroom's Create New Mask menu opened behind the Masks panel. By eriksimonic |
| 0290 | winewayland | Native Wayland mode: a window update skipped for want of a buffer (0288) is repeated at the next frame, not at the app's next message. Parts of Lightroom's masking tools stayed missing until the mouse moved. By eriksimonic |
| 0291 | winewayland | Native Wayland mode: a window larger than the screen no longer loses what it has drawn when a child window presents. By eriksimonic |
| 0292 | winewayland | Native Wayland mode: the work area is taken from the size the compositor gives a maximized window. With a panel or dock, maximizing Lightroom needed two clicks. By eriksimonic |
| 0293 | winewayland | Native Wayland mode: after a resize the old picture stays until the app has painted the new layout, 0.7 s at most, and areas not painted yet are black instead of white. Made for Lightroom on COSMIC, also checked on GNOME. By eriksimonic |
| 0294 | comctl32 | A list view with nothing to scroll passes the mouse wheel to its parent. In Lightroom Classic the wheel did nothing over Presets, Folders and the other lists in the left panel. By eriksimonic |
| 0295 | winex11 | Do not manage tooltips/menus (`CS_SAVEBITS`/`CS_DROPSHADOW`, `#32768`) or popups owned by click-through (`WS_EX_TRANSPARENT`) layered windows in `0030`, fixing Lightroom Classic's Loupe Info overlay (`DSC_...`) being forced managed and centered in the middle of the window. By eriksimonic |
| 0296 | dxcore | Answers the memory budget query and accepts memory reservations. Windows ML (DxO PureRAW 6) took "not implemented" as a broken GPU and used the CPU (#212). By eriksimonic |
| 0297 | dxcore | Leaves Mesa's software renderer out of the GPU list when there is a real GPU; Windows ML picked it and fell back to the CPU (#212) |
| 0298 | ntdll | Environment variables for a single program: `HKCU\Software\Wine\AppDefaults\<exe>\Environment` (#212) |
| 0299 | mountmgr | Gives a drive the serial number of the disk that holds it. `C:` had the serial of the disk listed last, which changed when a disk was mounted, so DxO PureRAW 6 saw a new computer and lost its activation (#212). By eriksimonic |
| 0300 | win32u | Title bar buttons and the window frame are flat, in the title bar's and border's colours. By eriksimonic |
| 0301 | win32u | The line inside the window border and under the title bar has the border colour, not the button's (white lines in a dark palette). By eriksimonic |
| 0302 | win32u | Flat menus look as in Windows 11: round corners, a grey highlight, thin lines, more room. In a dark menu, Photoshop's white separators and black submenu arrows are drawn again to match. By eriksimonic |
| 0303 | winewayland | Native Wayland mode: menus, drop-down lists and tooltips are popups of their own, so desktops that clip windows (COSMIC) don't cut them off at the window's edge. By eriksimonic |
| 0304 | uxtheme, comctl32 | The theme's images and colours follow a dark palette; light palettes look as before. By eriksimonic |
| 0305 | comctl32 | A double-buffered list view always fills its background. Lightroom Classic's preset list in Export had a black area. By eriksimonic |
| 0306 | gdi32, gdiplus | Lightroom Classic only: colours that it computes for light dialogs follow a dark palette. By eriksimonic |
| 0307 | win32u | Scroll bar controls keep the direction they were created with, as on Windows. Lightroom Classic's dialogs had two tall bars that did nothing instead of a scroll bar. By eriksimonic |
| 0308 | comctl32 | A themed drop-down list looks like one button with an arrow, as on Windows; the focus is a border, not a filled selection. By eriksimonic |
| 0309 | uxtheme | In a dark palette, buttons, fields, drop-down lists, scroll bars and sliders are flat with round corners. By eriksimonic |
| 0310 | server | A hidden window that asks not to be activated can't take the foreground from another program. Adobe Desktop Service did that two minutes after Photoshop started, and Photoshop ignored the next click |
| 0311 | win32u, comctl32, uxtheme | The new look of 0300-0302, 0304, 0308 and 0309 is a setting (`lindobe theme`). Installations made before 0.8.9 look as before |
| 0312 | microsoft.windowsappruntime.bootstrap | A stand-in for the library that looks for the Windows App Runtime package, used by DxO PureRAW 6 (`config/pureraw.reg`). A program's own copy comes first. By eriksimonic |
| 0313 | winhttp | The names of known response headers are spelled as Windows spells them. Creative Cloud didn't recognise a lower case `content-encoding` and kept its list of apps from the day it was installed |
| 0314 | server, shell32 | Deleting or renaming a symbolic link acts on the link, as Windows does with a junction, not on the folder or file behind it |
| 0315 | dwrite | Lines break around inline objects as on Windows, and objects are measured again after every change. Two labels of Photoshop's Adjustments panel lay on top of each other |
| 0316 | win32u | Scroll bar controls are drawn when they are painted, not whenever the mouse moves over them. Photoshop's scroll bars turned white |
| 0317 | dwrite | Spaces at line ends, shortened text, underlines, text cursor positions and selections work as on Windows. A text of spaces only could crash a program |
| 0318 | services | The security service (SamSs) starts before other automatic services. Adobe's AGMService asks for it while it starts, and every start of Wine waited 3 seconds for a lock. By eriksimonic |
| 0319 | winewayland | Native Wayland mode: tray icons go to the desktop's panel (StatusNotifierItem over D-Bus) and balloons become notifications. Without a panel that takes them, explorer shows its small window as before. By eriksimonic |
| 0320 | winewayland | Native Wayland mode: the menu of a program without a visible window is shown. By eriksimonic |
| 0321 | ntdll, server | Idle thread pool workers with pending I/O don't exit, as on Windows. After 5 quiet seconds the exit canceled a pipe read, and DxO PureRAW 6 lost its helper process while it processed a photo (#212). By eriksimonic |
| 0322 | winewayland | Native Wayland mode: a minimized window comes back only when the desktop activates it. A maximized Lightroom or Creative Cloud came back at once on COSMIC. By eriksimonic |
| 0323 | shell32, explorer | "Show in Explorer" opens the desktop's file manager with the file selected (org.freedesktop.FileManager1), or the folder with `xdg-open`. A setting (`lindobe files`): on in new installations, installations made before keep Wine's explorer. By eriksimonic |
| 0324 | comdlg32 | The portal dialogs of 0060a and 0060b are ready for everyday use: the program keeps drawing while one is open, and paths and extensions are right. Only after `lindobe files desktop`. By eriksimonic |
| 0325 | winewayland | Native Wayland mode: a layered window that was drawn before it was shown appears, and moves. On COSMIC Lightroom Classic's filmstrip shadow was a dark box over the title. By eriksimonic |
| 0326 | user32 | Text shortened in the middle and then at the end no longer ends the program when nothing fits (Lightroom Classic in a narrow window). By eriksimonic |
| 0327 | winewayland | Native Wayland mode: a click-through overlay such as Lightroom Classic's Loupe Info is a part of its window, not a popup. By eriksimonic |
| 0328 | server, win32u | Parent, owner, children and neighbours of a window are in shared memory, so `GetWindow` needs no call to the server. Lightroom Classic walks its windows tens of thousands of times a second. By eriksimonic |
| 0329 | win32u, winewayland | A window's picture is sent again only when its shape changed, not after every move of a child window, and only the changed part of the shape is copied. By eriksimonic |
| 0330 | winewayland | Native Wayland mode: a minimized window comes back with one click in the panel, with its picture and the right mouse position. Lightroom Classic was minimized again at once. On desktops without minimized windows (Sway, Hyprland) the window stays usable |
| 0331 | comdlg32 | The desktop's file dialogs give the program the chosen file type and the right name, belong to its window where the desktop can do that, and Wine's dialog steps in when the portal ends |
| 0332 | winewayland | Native Wayland mode: windows that cover the whole screen, as without a panel, can be maximized and restored with their buttons, a double click and the desktop's shortcuts |
| 0333 | server | A search that starts at a window which is just being created or destroyed no longer freezes the Wine server, and with it every program. Such windows are never a place for others, and a new owner is set even when its own owner is gone |
| 0334 | winex11 | A window that is maximized right after it is shown opens maximized, such as Bridge's at every start and Audition's at times. The wish got lost while the desktop was still busy with showing the window |
| 0335 | win32u | The title bar follows a title, icon or color that changes while the program has switched redrawing off for a moment. Lightroom Classic's title was always one module behind |
| 0336 | dwrite | Signs that an app's font lacks come from another font instead of being an empty box: bullets, arrows, mathematical and technical signs, box drawing and more, and several scripts |
| 0337 | ntdll, kernelbase, server | Private namespaces. Microsoft's .NET Framework needs them at its start and ended with "CLR error: 8007047e". With it, C# and VB.NET programs can control InDesign, Photoshop and Illustrator from outside |
| 0338 | oleaut32 | Type libraries keep default values of every simple type and the right number of functions. InDesign writes such a file, and four of its types couldn't be read, spreads for example |
| 0339 | gdiplus | The functions for texture and line brushes accept brushes of every kind, as on Windows. Some programs made with Visual Basic 6 crashed at their start, such as PhotoDemon |
| 0340 | setupapi | Updates leave Microsoft's .NET Framework alone when it's installed. Its 32-bit part asked "This application could not be started" at the first start after each update |
| 0341 | comctl32 | A slider lets go of a mouse capture that it did not take. In Lightroom Classic's Panorama Merge Preview every click went to the slider after the dialog had lost the focus, so no button worked. By eriksimonic |
| 0342 | gdiplus | Lightroom Classic only: the projections and deghost amounts in its merge dialogs follow a dark palette. They were light, with light text. By eriksimonic |
| 0343 | gdi32 | Lightroom Classic only, follow-up to 0306: its text colours are adapted to a dark palette when text is drawn, not when they are set. Greyed-out texts such as "Add to Stack" were nearly invisible, and the titles of groups in the preferences were black |
| 0344 | user32 | Greyed-out text is drawn once in plain grey, not embossed, when the highlight and the shadow of the palette are both lighter or both darker than the dialog. It was smeared or looked like normal text |
| 0345 | winex11, server | Dialogs stay above the dark layer that a program puts over its window. A click beside Lightroom Classic's "What's New" hid it, and the program took no more clicks. On KDE, a dialog keeps the keyboard when you click the disabled window behind it |
| 0346 | winex11 | A program isn't minimized any more while GNOME or Cinnamon shows another workspace, nor for a moment when its window opens on GNOME |
| 0347 | winex11 | GNOME: windows open where the program wants them, not lower by the height of the title bar, and get their size back after full screen |
| 0348 | winex11 | Cinnamon: a window that starts maximized knows its real position, and one that the program restores right away doesn't stay maximized |
| 0349 | win32u | Check marks and submenu arrows that a program draws itself can be seen in a dark menu. Photoshop's were black there |
| 0350 | winex11 | The new look's menus keep their round corners. A window that gets its size late lost its shape, so the corners were black |
| 0351 | comctl32 | No white dots at the round corners of fields and lists in the dark look, in Lightroom Classic's export window for example |
| 0352 | win32u | Pictures with transparency are blended into menus, as on Windows. InDesign's blue dots beside new functions were on black boxes |
| 0353 | win32u | The buttons in the title bar have the colour of the title: black in the light look, where they were hardly visible, and dimmed in inactive windows |
| 0354 | comctl32 | No scraps of the previous page around the titles of frames in Lightroom Classic's Preferences; the frame's line leaves a small gap around the title |
| 0355 | comctl32, user32 | Separator lines in Lightroom Classic's Preferences no longer show scraps of the previous page |
| 0356 | win32u, winex11, user32, wow64win | A picture drawn by the graphics card is on the screen at once, also when another process draws it, when the program is busy, and at the end of a quick sequence. Panels of extensions and Creative Cloud's pages showed the state before until the next change |
| 0357 | winex11 | After Effects' panels are no longer squeezed, with a black strip beside them, after a change of the workspace |
| 0358 | comctl32 | Programs whose dialogs turn pages no longer crash, .NET programs with a TaskDialog of several pages for example |
| 0359 | server, win32u, user32, wow64win | An app that is already open comes to the front when you open a file with it from the file manager or click it in the menu again |
| 0360 | ntdll | An open Lightroom Classic takes a photo from the file manager, also when its path has no space |
| 0361 | shell32 | Lists of files with icons, in Bridge and Wine's Open dialog for example, no longer close another file, event or thread of the app. InDesign's documents have their icon |
| 0362 | server | An app no longer hangs when another thread or process touches one of its windows at the moment it closes |
| 0363 | win32u | An empty DDE command from another program no longer hangs the app that gets it |
| 0364 | win32u | Windows inside other windows can be larger than 32767 pixels. Lightroom Classic's filmstrip ended there, on a 4K screen at about photo 278 of a folder, and later photos could only be reached in the grid. By eriksimonic |
| 0365 | winewayland, comdlg32 | Native Wayland mode: the desktop's file dialogs belong to the app's window, as in X11 mode, so a click on the app no longer covers them. COSMIC's own file dialog ignores this so far. By eriksimonic |
| 0366 | win32u | Share cursor images across processes so an embedded Chromium panel can keep its pointer when the host owns its Wayland window. By martirale |
| 0367 | winewayland | Hyprland's tiled windows keep their compositor-assigned size without being treated as maximized, so Photoshop's menu stays visible. By martirale |
| 0368 | imm32, win32u, winex11, user32, comctl32 | Typing Japanese, Chinese and Korean with Fcitx 5 or IBus: the suggestions and the text being composed appear where the text is, in every app |
| 0369 | gdi32 | Chinese, Japanese and Korean text in edit fields uses the same font as labels and menus |
| 0370 | riched20 | Rich text fields such as Acrobat's comments show Chinese, Japanese and Korean letters instead of boxes |
| 0371 | user32 | Acrobat opens a second PDF whose name has Japanese or other non-Western letters. It failed with "Acrobat failed to send a DDE command" |
| 0372 | win32u | Menus, dialogs and lists show Chinese, Japanese and Korean with the system's fonts. New installations showed boxes, or nothing |
| 0373 | dwrite | Chinese and Korean text gets its own letter shapes instead of the Japanese ones, with any font that has them |
| 0374 | winex11 | The running input method is found when the desktop doesn't set `XMODIFIERS`, as KDE with Fcitx 5 on Wayland |
| 0375 | winex11 | A window restored from the taskbar no longer minimises itself again right away (Lightroom on KDE). By nsoft-dev |
| 0376 | wineserver | Menus work with a pen (and should with a finger): they highlight, switch and close. They used to hang, and the pointer with them |
| 0377 | winex11 | Reading the screen under XWayland gets the windows that are on it, not black: Premiere Pro's eyedroppers pick the right color |
| 0378 | winex11 | Pictures from the graphics card are opaque in color-keyed windows: Premiere Pro's drop-down lists are no longer see-through |
| 0379 | ntdll | Starting a program no longer stalls a large one: no more gaps in Premiere Pro's sound |
| 0380 | d2d1 | When the graphics driver loses the device, apps are told and get a new one: Premiere Pro's panels no longer stay frozen |
| 0381 | dsound, mmdevapi | Each sound device gets its right number and keeps its name: Audition records from inputs other than the default one |
| 0382 | mmdevapi, winmm, winepulse, sechost | Sound devices plugged in or removed while an app runs are noticed |
| 0383 | d2d1 | A shared bitmap shows what was just drawn to its source (Audition's Spot Healing Brush) |

DXVK (patches-deps): `dxvk-3.1.1-lock-allocator-for-imports.patch` backports upstream DXVK 0847af33b7, locking the allocator for imported and sparse allocations; Audition's effect dialogs no longer freeze (207 of 207 in one session).

DXVK (patches-deps): `dxvk-3.1.1-use-the-new-size-when-a-swap-chain-is-resized.patch` backports upstream DXVK 3dbf33cb22, part of DXVK 3.2. The first picture after a change of a swap chain's size was drawn at the old size, so the title of After Effects' Properties panel was a row of vertical bars. Test: tests/misc/swapsize.c.

DXVK (patches-deps): `dxvk-3.1.1-flush-deferred-clears-before-external-rendering.patch` runs pending clears before a swap chain's image is shown. Upstream DXVK 3.1.1 kept every resized swap-chain image alive (1.8 GB after 400 resizes) and lost a clear made right before Present. Test: tests/misc/resizeleak.c.

DXVK (patches-deps): `dxvk-3.1.1-device-lost-wake-waiters.patch` wakes threads waiting in Present or Map when the GPU device is lost. After Effects froze after a layout reset instead of reporting the GPU error and offering to save. Tests: tests/misc/presentlost.c, tests/misc/maplost.c.

DXVK (patches-deps): `dxvk-3.1.1-thread-handle-protect-and-join-without-throw.patch` protects DXVK's thread handles from stray closes and logs instead of aborting when joining a thread fails. After Effects ended once in about 60 runs with "Joining thread failed"; defensive, the cause is not proven. Wine's shell32 did close wrong handles, see 0361.

vkd3d-proton (patches-deps): `vkd3d-proton-3.0.1-keep-allocator-for-closed-lists.patch` lets a closed command list hold its command allocator until the list is reset or released. Illustrator's enhanced Image Trace, also run by Concept to Vector, released the allocator between Close() and ExecuteCommandLists(); the Vulkan command pool was destroyed and freed command buffers were submitted, so Illustrator crashed and hung on exit (#81).
