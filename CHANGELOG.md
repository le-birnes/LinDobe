# Changelog

## Unreleased

- **The Flatpak now uses Intel and AMD graphics for rendering in After Effects and Premiere.** Without an NVIDIA card, both apps rendered on the CPU in the Flatpak: the sandbox's OpenCL loader found no driver, and Mesa's OpenCL driver, the only one for Intel and AMD there, is refused by Adobe. The Flatpak now includes the GPU makers' own OpenCL drivers, which Adobe accepts: Intel's compute-runtime 26.44 and AMD's ROCm 7.2.4 OpenCL (the same driver the Arch package uses with `rocm-opencl-runtime`). NVIDIA's comes with the Flatpak graphics extension as before. Tested on an Iris Xe: After Effects renders with Mercury GPU (OpenCL), and the frames match the CPU render exactly. The bundle grows to about 270 MB. AMD is waiting for a test on a Radeon card.

## 0.7.9 - 2026-12-11

- **The Flatpak now includes Node, so `lindobe mcp aftereffects` works there too.** Run `flatpak run --command=lindobe io.github.le_birnes.LinDobe mcp aftereffects setup`; it prints the command to give your AI assistant. The server runs in its own sandbox and hands aerender and After Effects' scripting calls to the sandbox that runs Wine. Setup no longer needs git: without it, it downloads the same pinned versions as archives. New: `lindobe mcp aftereffects serve`, the command AI clients start (any install). Also everywhere: a call with After Effects closed now fails at once instead of after a timeout, and aerender's log, which the assistant reads, no longer drowns in GPU-layer messages.

## 0.7.8 - 2026-12-11

- **After Effects can now be used by AI assistants (MCP).** `lindobe mcp aftereffects setup` connects After Effects to Claude, Cursor and other MCP clients. It runs two community projects, kumoproductions/mcp-aftereffects and a-y-ibrahim/after-effects-mcp, together as one server with one agent inside After Effects, so no panel has to stay open, and it handles the Linux and Windows paths between them. Tested in After Effects 2027: building comps, effects, audio-driven animation, frame renders and aerender. See [After Effects and AI assistants](docs/AFTER-EFFECTS-MCP.md).

## 0.7.7 - 2026-12-11

- **No more black box when right-clicking a document tab in Photoshop.** The fix for black menus in 0.6.4 kept a new menu hidden until it was drawn, but on Wayland desktops the screen could still show it one frame too early, as a black box, before its picture arrived. This happened mostly with the tab menu (Close, Close All…) on a busy or slower machine. Menus now stay hidden one screen refresh longer (about 25 ms, not noticeable), and the black box is gone: 0 black in 50 openings, against 17 in 30 before (#64, patch 0250).

## 0.7.6 - 2026-12-11

- **Clearer errors from Adobe's updater, and no error pages saved as downloads.** When a download fails, Windows' download service (BITS) explains why, for example "HTTP status 404: The requested URL does not exist on the server." Wine didn't, so Adobe's updater logged only an error code (#116). Wine now gives the same texts as Windows. Wine also counted some failed downloads as successful (for example "403 Forbidden" or "500 Internal Server Error") and kept the server's error page as the downloaded file; every HTTP error now fails the download, as on Windows (patch 0249).
- **Setup no longer stops with "mv: cannot stat '...tar.gz.part'".** On first start setup begins by itself after 4 seconds; clicking Set up in that time started a second setup beside it, and the two downloads of the graphics layers broke each other. The hub now starts setup once, and setup and its downloads run one at a time: a second one waits for the first (#130).
- **A data folder that doesn't exist yet no longer stops LinDobe from opening.** With `LINDOBE_HOME` set to a new folder more than one level deep, the free-space check failed and the window didn't open; it now measures the nearest existing folder above it (#129).

## 0.7.5 - 2026-12-11

- **Acrobat updates itself again.** Adobe's updater couldn't download updates ("BITS" error 140300, patch 0247), and once it had an update it ran for over 20 minutes and gave up without installing it (patch 0248). Now it downloads and installs Acrobat updates on its own, like on Windows: 26.002 to 26.003 in about 3 minutes here (#116, #63).

## 0.7.4 - 2026-12-11

- **Faster locking: After Effects' Face Tracking about 20% faster.** Face Tracking (Detailed Features) spent about half of its time in Wine's locks. Taking and releasing a lock that nobody else is waiting for now costs about a third of what it did, close to Windows (patch 0246, #101). Any app that locks very often gains too. Measured: a 10-second 1280x720 clip took 158 s and now 131 s (first run after starting After Effects).

## 0.7.3 - 2026-12-11

- **Acrobat's smaller updates install too.** Besides full updates, Adobe's updater downloads small "incremental" updates made on top of the last full one (`AcrobatDCx64Upd…_incr.msp`). Those reported success and changed no file: Wine dropped the full update they build on, and then counted their files inside the full update's range, so every file change was skipped. Both are fixed (patch 0244, #116). Tested with 26.003.22110 updated to 26.003.22210 on an install without Acrobat's setup files, as Creative Cloud leaves it.
- **Acrobat: no black strips in the dimmed window.** Behind "What's new" and similar dialogs, Acrobat shows a darkened copy of its window. Wine's scroll bars drew nothing into such a copy, so it had black strips where Acrobat's scroll bars are. They now draw themselves, as on Windows (patch 0245, #63). Patch 0243 from 0.7.2 stays: it fixes the same kind of strips on desktops without a compositor.
- **Flatpak: `lindobe` commands no longer wait forever** when the sandbox that runs Wine has gone but a Wine process still holds its request pipe. Wine processes no longer keep that pipe open, and a request nobody reads gives up after 30 seconds and says to run `flatpak kill` (#63).
- Docs: after moving to the new Flatpak ID, permissions changed with `flatpak override` have to be set again for `io.github.le_birnes.LinDobe` ([INSTALL.md](docs/INSTALL.md#coming-from-lindobe-06-or-earlier)).

## 0.7.2 - 2026-12-10

- **Desktops without a compositor: no black strips over see-through windows.** Windows that are partly transparent (Acrobat's dimmed window behind "What's new", menu shadows) were drawn with their faint parts solid black when the desktop runs no compositor, because X can't blend them there. Those faint parts are now left out (patch 0243, #63). Desktops with a compositor (KDE, GNOME, most Wayland sessions) are unchanged.

## 0.7.1 - 2026-12-10

- **Acrobat updates install.** Adobe's Acrobat updates reported success but changed no file, so Acrobat stayed at the version it was installed with. Each Acrobat update replaces the earlier ones and is made against the original installation; Wine applied the earlier update first, and the new one no longer matched. Wine now leaves replaced updates out, and when a file on disk is not the one an update expects, it updates the original copy from Acrobat's setup files instead (patch 0242). Tested with the 26.003.22210 update on 26.002.22031.
- **Acrobat: no more error at every close.** Each normal exit of Acrobat ended with "Assertion failed: !context->ref" in the log and exit code 3. Acrobat closes a certificate store at exit while it still holds certificates from it; Wine freed them anyway and then stopped at its own check. The store is now kept until the last certificate is released (patch 0241, #63).

## 0.7.0 - 2026-12-10

- **The last AdobeWine names are now LinDobe.** The command is `lindobe` (`adobewine` still works), the Arch packages are `lindobe` and `lindobe-bin` (they replace `adobewine` and `adobewine-bin`), the Flatpak is `io.github.le_birnes.LinDobe`, the data folder is `~/.local/share/lindobe`, the install folder `/opt/lindobe`, and the variables are `LINDOBE_*`. Nothing has to be set up again: the prefix, the installed Adobe apps and the sign-in stay. The data folder is moved in place on first start (a link stays at the old path), the Flatpak uses the old app's data where it is, the `ADOBEWINE_*` variables and `~/.config/adobewine/config` are still read, and menu entries are rewritten under the new names. Upgrade steps for each kind of install: [INSTALL.md](docs/INSTALL.md#coming-from-lindobe-06-or-earlier).
- **DXVK: a failed thread join no longer ends the app.** After Effects ended once in about 60 test runs with "Joining thread failed". DXVK's thread handles are now protected from stray closes, and a failed join is logged instead of aborting. The cause is not proven; this is defensive.

## 0.6.13 - 2026-12-10

- **Acrobat: dialogs no longer hide under the dimmed window.** For some modal dialogs ("What's new" among them) Acrobat first dims its main window with a borderless overlay. The overlay was always kept on top, so the dialog was drawn underneath it and Acrobat seemed stuck. It now stacks like a normal window and the dialog shows above it (patch 0239, #63).
- **After Effects: video memory no longer grows with every panel layout change.** Wine's Direct2D kept old drawing surfaces alive (with their 8x antialiasing copies), about 70 MB per layout change, never given back; in long sessions a floating panel could turn black. After the first change it now stays flat (patch 0240). DXVK also kept every resized swap-chain image alive (an upstream DXVK 3.1.1 bug); that is fixed too.
- **After Effects: no more freeze after a GPU error.** When the GPU device is lost (seen after a workspace reset), After Effects froze instead of reporting the error. It now shows its own GPU error and offers to save the project, as on Windows (DXVK patch).
- **After Effects: windows dragged past the left or top screen edge** no longer freeze and crash the app (patch 0236, an upstream Wine bug); **Save As** starts with the suggested name selected, so typing replaces it (0237); a new panel no longer sometimes fails its first GPU surface query on NVIDIA (0238).
- **Apps close completely.** Adobe's background helpers (AdobeIPCBroker and others) kept Wine running after the last app closed, and in Flatpak the whole sandbox. The launcher now ends them once only they are left; a Creative Cloud window or update keeps everything running as before.
- **Wayland mode: floating panels sit where Windows puts them,** as popups of the main window, so a layer drag over the canvas no longer stops at a panel's invisible position and a dragged panel keeps up with the pointer (patch 0235, contributed in #100, thank you).
- `adobewine setup` notes fractional UI scales, where some Adobe dialogs cut off their last line (an Adobe bug, #103).

## 0.6.12 - 2026-12-07

- **Wayland mode: Photoshop shows the document you switched to.** After Edit Contents on a smart object, or Ctrl+Tab between documents, the canvas could keep showing the other document (or go black), because Photoshop releases a document view's GPU surface before hiding it and that surface stayed on screen. Hidden views are now hidden on screen too (patch 0233, contributed in #95).
- **Wayland mode: less work each time windows are restacked.** The window tree is listed in a few Wine server requests instead of one per window (about two thousand for Photoshop's main window), so selecting layers and switching documents is lighter on the Wine server (patch 0234, contributed in #95).
- The default X11 mode is unchanged.

## 0.6.11 - 2026-12-07

- **Wayland mode: Ctrl+Alt shortcuts no longer type a symbol.** Most Linux keyboard layouts (Brazilian, German, French and others) put a symbol on almost every letter with AltGr, and Wayland mode treated Ctrl+Alt like AltGr. So Photoshop's Ctrl+Alt+I opened Image Size and also typed "→" over the Width value, leaving the field empty; Esc then gave "Invalid numeric entry". Alt+letter shortcuts for menus (Alt+F for File) did nothing for the same reason. Only the AltGr key types those symbols now, as in the default X11 mode (patch 0232).

## 0.6.10 - 2026-12-07

- **Faster app starts and fewer Wine server round trips, on X11 and Wayland.** Font files, file attributes and directory listings are looked up once instead of over and over, all threads' TLS blocks come from one server request, unchanged window shapes and Vulkan surface queries are skipped, and the module list of the app itself is read directly. On the contributor's machine (apps on mergerfs) After Effects started in 20.5 s instead of 45.7 s, Illustrator in 15.5 s instead of 27.7 s and Photoshop in 18.5 s instead of 29.2 s; on our laptop's local SSD the gain is 2-5%. After Effects no longer shows a stretched frame when a panel resizes between frames. Patches 0220-0227, contributed in #92, thank you.
- **Wayland mode: floating Photoshop and Illustrator panels are windows of their own** and stay above the main window, and Photoshop builds its panels much faster (the first text layer selection: 8.8 s to 0.4 s). On Hyprland a floating panel can now be dragged by its tab bar; on KDE Plasma it still can't. Patches 0228-0230 contributed in #92; 0231 keeps the panel above the main window on KDE Plasma.
- This release changes Wine's server protocol: close every LinDobe app before you update.

## 0.6.9 - 2026-12-07

- **Experimental: Adobe apps on Wine's own Wayland driver.** By default LinDobe runs Wine through XWayland, and that does not change. Wine's native Wayland driver can now be turned on, and Photoshop, Illustrator, After Effects and Acrobat work there: panels, menus, dialogs and their text fields, the Open dialog, and drag and drop from a file manager. Before, After Effects' panels were black, Photoshop's main window could stay blank and its New Document dialog never appeared, and clicks could land in the wrong place. Tested on Hyprland by the contributor and on KDE Plasma 6 by us. Known limits: pen tablets don't draw (the Wayland driver has no tablet input, and WinTab needs X11), Illustrator's AI Assistant panel stays empty, Acrobat's first-run tour bubble is invisible (Esc closes it), and a floating Photoshop panel can't be dragged by its title bar. How to turn it on: [COMPATIBILITY.md](docs/COMPATIBILITY.md); `adobewine setup` keeps the choice. Patches 0215-0219, contributed in #88, thank you.

## 0.6.8 - 2026-12-05

- **After Effects panels appear together when the layout changes.** After Effects draws each panel through its own Direct3D swap chain, and all of them are presented from one thread. Under Wine's X11 driver every panel's present waited for its window copy and its vsync sleep, so each panel waited for the one before: opening a panel, collapsing a stack or switching workspaces showed the panels one after another, top to bottom. Those copies are now scheduled instead of waited for, and the panels share one refresh clock. On the contributor's machine (Hyprland) a layout change's panels finished drawing about 3 times sooner (1.5 s to 0.5 s); on our KDE test laptop workspace switches settled about 8% sooner. Repeated redraw requests and unchanged cursor changes no longer go to the Wine server (in After Effects about 4 times and over 100 times fewer). Patches 0211-0214, contributed in #84, thank you.

- **After Effects: one bad glyph position no longer blanks a whole line of text.** The 0.6.6 crash fix skipped glyphs with impossible positions, but a position just inside the valid range could still overflow once the glyph's size was added, and then the whole text run was refused. Such glyphs are now skipped on their own. Patch 0210, contributed in #85, thank you.

## 0.6.7 - 2026-12-05

- **Photoshop no longer freezes for seconds between pen strokes.** While a pen hovers over the canvas, it reports every movement, hundreds of times a second. Under Wine each report became two messages for Photoshop, and they were never merged the way plain mouse moves are. Photoshop fell behind, and the next stroke drew nothing until it had caught up: the faster the tablet and the longer the hover, the longer the freeze (#76, XP-Pen with OpenTabletDriver). Hover movements are now merged as on Windows; every point of a stroke still arrives. Tested with an emulated OpenTabletDriver tablet: after 4 seconds of hovering at 1000 reports a second Photoshop needed 10 more seconds to catch up, now none, with both WinTab and Windows Ink. Patch 0198.

- **Photoshop dialogs open much faster.** Opening Layer Style took 1.3 to 2.2 s, now about 0.4 s. Photoshop's message hooks, window properties, window stacking and redraws each asked the Wine server far more often than needed; those answers are now cached or skipped when nothing changed (about 7 times fewer server requests in a dialog). Patches 0199-0207, contributed in #77, thank you.

- **No more frosted grey boxes behind Photoshop's drag readout** on compositors that blur behind transparent windows (Hyprland), and Hyprland no longer gives keyboard focus to that readout or to tooltips. Patches 0208-0209, contributed in #77.

## 0.6.6 - 2026-12-04

- **After Effects no longer crashes when you scrub a nested composition built from a layered PSD.** A text layer could report a glyph position hundreds of millions of pixels off the canvas, and After Effects crashed on its display thread while drawing it. Glyphs with impossible positions are now skipped, and texture sizes that would overflow are refused. Tested in two After Effects 2027 sessions on the composition that crashed before. Patch 0196, contributed in #78, thank you.

- **Photoshop's WinTab pen input does far less wasted work.** With WinTab, Photoshop asks "any new pen packets?" and "how big is the largest record?" in a tight loop while you draw. Under Wine each of those questions went through the graphics driver: about 85,000 driver calls in one stroke, now 15. The log no longer fills with hundreds of thousands of `Return proper size` lines. Pressure works as before. This does not fix the stroke lag reported in #76 yet; that is still being investigated. Patch 0197.

## 0.6.5 - 2026-12-03

- **Flatpak: all apps of a prefix now run in one sandbox.** Every menu entry and every `adobewine` command started a new Flatpak sandbox, but they all shared one Wine server, and Wine addresses its threads by process numbers that differ from sandbox to sandbox. Opening an app while another sandbox ran Wine could stop that Wine server or leave it stuck: After Effects started a second time hung, and other apps froze (#63). The first sandbox that starts Wine now hosts the prefix; later commands (apps, `run`, `winecfg`, `regedit`, `off`) are handed to it and their output and exit code come back. Tested: After Effects closed and started again from a new sandbox opens in 12 s (before: Wine stopped and it hung); Notepad started from a second sandbox runs beside Acrobat; `off` from a third sandbox stops everything in 2 s.

- **After Effects Advanced 3D works in the Flatpak on NVIDIA.** Inside the Flatpak the Vulkan loader found every graphics driver twice, so Wine registered each GPU twice under new IDs (LUIDs). CUDA then picked a different copy of the NVIDIA GPU than Direct3D, and After Effects said Advanced 3D is not supported by the current hardware (#69). The launcher now reads the Vulkan drivers from one folder only (unless you set `VK_DRIVER_FILES` yourself). Tested on an RTX 4070 with a prefix that already had the duplicates: CUDA and Direct3D agree again, and Advanced 3D can be selected.

- **`adobewine off` really stops Wine in the Flatpak, and no longer hangs.** Each `adobewine` command runs in its own sandbox, and from a second sandbox `wineserver -k` could not reach the running Wine server, so `off` did nothing while saying everything had stopped; the next launch then started a second Wine on the same prefix (#63). Patch 0195 lets `wineserver -k` reach the server from any sandbox, and `off` now uses it. When Wine is stuck (for example after an app's exit took Wine's services down), `off` used to wait for minutes; every Wine command it runs now has a time limit, and if Wine does not answer it is stopped at once. `off` checks that Wine has really gone and says so if it has not.

- **Illustrator no longer keeps a CPU core busy in documents with many clipping groups.** With the Layers panel open, Illustrator tested thousands of hair-thin rectangles against its visible area, and each test rebuilt the whole clip region. On a document with 3,000 clip groups the idle UI thread sat at 69% CPU; now 2%. The answers match Windows 10 exactly (checked there by the contributor). Patches 0190-0194, contributed in #68, thank you.

## 0.6.4 - 2026-12-01

- **Photoshop menus no longer flash black when you move along the menu bar.** Each menu was shown before Photoshop had drawn it, and a new window starts out black. Menus now stay invisible until their first frame is drawn (or for at most 150 ms; set `WINE_POPUP_VEIL=0` to turn this off). Measured on an Intel Iris Xe: 79 of 118 menus flashed black before, none after. Patch 0189, for #64 (please tell us if it helps on your machine).

- **Photoshop no longer freezes with a black canvas after opening documents (NVIDIA).** Vulkan presentation and another thread could wait on each other through the X connection; Photoshop then hung with a black or frozen canvas and a greyed Layers panel. Vulkan windows now use their own X connection. An hour-long loop of document opens ran without a hang (before: a hang after about 250 opens). Patch 0188.

- **After Effects: docked panels no longer leave black boxes over the menu bar, and Help works.** Window handles from a later generation stopped matching, so docked panels kept separate windows that covered the menus (patch 0187). Every Help item said "Unable to display online help"; Help > After Effects Help now opens the page in the browser (patch 0186).

- **Premiere's Production panel follows its folder, and Premiere no longer hangs when its GPU memory is full.** Projects added to a Production folder now appear and Refresh All Projects works (patches 0184 and 0185: folder change notifications, including folders that already existed). A missing C++ runtime function killed a thread when video memory ran out, and Premiere hung (patch 0183).

- **Audition: effect dialogs no longer freeze, Loudness Radar opens, and panels stay drawn after workspace changes.** A DXVK race froze effect dialogs (backport of upstream DXVK 0847af33b7: 207 of 207 dialogs in one session). The Loudness Radar Meter grew to 12 GB of memory and was killed: flipped glyphs came back 65535 times as tall (patch 0181). Panels went black after many workspace changes because closed panels kept their video memory (patch 0182: 278 MB per change before, 182 MB after).

## 0.6.3 - 2026-11-16

- **Lightroom (desktop, not Classic) starts normally.** Every start showed "(unknown C++ exception)", then "can only init the Organize Module once", and the window stayed blank with raw command names in the menus. Lightroom asks Windows whether an optional feature (haptics) exists; Wine answered "not implemented" instead of yes or no, and Lightroom treated that as fatal. Patch 0180 makes these questions answer. Found and traced in #56, thank you. Test: tests/winrt/apiinfo.c.

## 0.6.2 - 2026-11-14

- **After Effects offers Advanced 3D on Intel and AMD graphics.** It said "Advanced 3D is not supported by the current hardware" and kept Classic 3D, because Wine's OpenCL could not share Direct3D 11 resources, which After Effects needs when it has no CUDA. Patches 0178 and 0179, from the Neutron project (thank you), replace our 0127. Checked on an Intel Iris Xe: Advanced 3D is accepted and draws in the viewer and in rendered frames; Premiere is unchanged. NVIDIA is unaffected.

- **Fixes ported from Neutron** (patches 0150-0177, credited in each patch, thank you): Acrobat's paragraph properties and readable comment text, Photoshop combo lists that no longer pick an item on the press that opens them (Color Settings), Bridge font links and menu shortcut columns, a Lightroom crash from file descriptors past 1024, menu and dark-palette readability, MSI rollback and product enumeration, WinINet redirects and timeouts, the WMI asynchronous sink server (unsecapp), and more. Acrobat, Photoshop, Illustrator and Bridge test suites pass.

- **Mister Horse Product Manager draws its tabs correctly, and Adobe UPIA can install Premiere UXP plugins.** Patches 0148 and 0149. Contributed in #52.

## 0.6.1 - 2026-11-13

- **Lightroom Classic's What's New videos play.** They showed "Unable to play this video. It requires a component that isn't available for this computer". Lightroom looks for Windows' media classes (MediaSource, AdaptiveMediaSource) before it plays them with its own player; Wine now has them, along with a working MediaPlayer for other apps. Patch 0147, plus a DXVK patch that adds `CreateDirect3D11SurfaceFromDXGISurface`, which Lightroom imports. Test: tests/mf/mfwinrt.c. Checked in the other 2027 apps (Home screens, What's New, Learn, After Effects' Cineware): none of them use these classes, and all still work.

## 0.6.0 - 2026-11-13

- **After Effects 2027 starts reliably.** It crashed at most starts: while After Effects changes the language settings from several threads during startup, Wine's number reading (strtod, sscanf) could use settings another thread had just freed. Patch 0146.

- **Photoshop 2027's What's New videos play.** They stayed blank, and once playing, the 854-pixel-wide video was sheared with a colour ghost. Patches 0144 and 0145.

- **Native Adobe projects are recognized by the file manager.** `adobewine launchers` now registers MIME extension rules and handlers for After Effects, Premiere Pro, Audition sessions, InDesign, InCopy, Animate and Lightroom Classic, plus missing Photoshop and Illustrator native extensions. Existing default-application preferences are preserved. Rerun `adobewine launchers` after updating; no Wine rebuild is needed. See [file associations](docs/FILE-ASSOCIATIONS.md).

- **Illustrator no longer freezes when a dropped file opens a dialog.** Dragging an .ai file with missing fonts from the file manager into Illustrator showed the "Missing Fonts" dialog, but it took no clicks or keys and Illustrator used a full CPU core until killed. Wine handled no X events while the drop was being delivered, so a dialog opened during the drop never got any input. Patch 0143. Contributed in #43.

- **Photoshop's Type Context Bar shows the font and size again, and its font picker selects the row under the cursor.** Patches 0141 and 0142. Contributed in #42.

- **Photoshop's panels no longer get an extra shadow outline or stop responding after a focus switch** (Hyprland/XWayland), while the Smart Guides fix from 0138 stays. Patch 0140. Contributed in #41.

- **Files dragged in from the file manager import into After Effects.** Dropping images on the Project panel or the Composition viewer did nothing unless the drag happened to enter over the Project panel: during a drag, Wine reported a stale mouse position, and After Effects uses the mouse position to decide where a drop lands. Wine now reports the drag's position while a drag is in progress. Patch 0139. Contributed in #39.

- **A file opened from the file manager reaches an Adobe app that is already running at once.** The launcher used to wait 10 seconds first; now only a leftover process without a window gets that wait. Contributed in #37.

- **Group boxes are no longer black inside.** Since patch 0131, every themed group box, such as the ones in Lightroom Classic's Preferences, showed a solid black interior. Patch 0137. Contributed in #36.

- **Mister Horse's Animation Composer works in After Effects, and the Composition viewer no longer flashes.** Mister Horse Product Manager no longer hangs while opening a window (patch 0134), Animation Composer loads instead of stopping After Effects at startup (0135), and the viewer no longer turns into a flat grey rectangle while you move the mouse or scrub (0136; it also happened without the plugin, #34). `adobewine setup` and `adobewine launchers` now configure Product Manager and its browser sign-in link (#37). Contributed in #33 and #37.

- **The 0.5.5 Arch package and tarball run on every x86-64 CPU again.** They were built with the build machine's own CPU options, and two of Wine's modules used instructions (GFNI) that CPUs such as AMD's Ryzen 5000 series don't have, so Wine could crash there. Both files on the 0.5.5 release are rebuilt for any x86-64 CPU (the Flatpak was not affected), `adobewine-bin` is now 0.5.5-2, and the release script now refuses a build with such instructions.

- **Audition no longer freezes after a long session on NVIDIA.** After an hour or so of work, Audition could stop responding at a dialog, often a Save As. Audition keeps a drawing surface for every panel it has shown, about 250 in a long session, and NVIDIA's Linux driver refuses the 253rd (Windows has no such limit). Audition also keeps the surfaces of panels it has closed, and on NVIDIA such a surface can crash the GPU device later on. Our DXVK now gives up the surfaces of closed panels at once, and of panels that are not on screen past 192, and makes them again when a panel comes back. The full Audition test suite now passes four times in a row in one session, 80 of 80; before, the third round failed. Comes with `scripts/build-gpu-deps.sh` (the AUR package runs it); rerun `adobewine setup` after updating.

- **Bridge opens files in Photoshop.** Select a PSD in Bridge and press Enter: it opens in Photoshop, and after you save there Bridge shows the updated thumbnail. Tested 3 of 3.

- **Tooltips no longer get stuck on screen in Photoshop and Illustrator.** Some tooltips stayed visible after the pointer moved away, most noticeably on Hyprland (#29). Patch 0133, checked against Windows 11. Contributed in #31.

- **One app list for the command line, the desktop menu and the Hub.** InCopy now has an `adobewine incopy` command and a menu entry, and the Hub lists InCopy and Animate when they are installed. Contributed in #32.

- **Pen pressure in Photoshop without editing a settings file.** `adobewine photoshop` now adds `UseSystemStylus 0` to Photoshop's PSUserConfig.txt (unless you have your own line), so Photoshop reads the pen through WinTab, which carries pressure under Wine, instead of Windows Ink. From Neutron's launcher, where it was measured on a Cintiq 22HD; thanks to the Neutron project.

- **Lightroom Classic and Bridge send photos to Photoshop as layers and Smart Objects.** In Lightroom, Photo > Edit In > Open as Smart Object in Photoshop and Open as Layers in Photoshop work, and in Bridge, Tools > Photoshop > Load Files into Photoshop Layers builds one document with a layer per file. Tested 3 of 3 times each.

- **Lightroom Classic no longer crashes on Open as Layers in Photoshop.** Photo > Edit In > Open as Layers in Photoshop ended in an "Assertion failed" message and Adobe's error report. Lightroom fills a shape made of several outlines, one left open, and Wine's filling code only closed the last one. Patch 0132.

- **Lightroom Classic's Edit in Photoshop works, and its dialog shows its choices.** Photo > Edit In > Edit in Adobe Photoshop (Ctrl+E) opens the photo in Photoshop, and after you save there Lightroom adds the edited copy and shows the change. The "Edit Photo with Adobe Photoshop" dialog used to show only grey descriptions, with no buttons to pick "Edit a Copy with Lightroom Adjustments", "Edit a Copy" or "Edit Original". Lightroom gives back the drawing surface the buttons hand it while they draw. On Windows the buttons draw into a private buffer, so nothing is lost; Wine handed over the buttons' own surface. Wine now draws themed buttons through a buffer too, checked against Windows 11. Patch 0131. Tested 3 of 3.

- **Photoshop and Illustrator files placed in InDesign round-trip with Edit Original.** Select the placed image, choose Edit > Edit Original, change it in Photoshop or Illustrator and save, and InDesign updates the link and shows the change when you switch back. Tested 3 of 3 times each.

- **Edit in Adobe Audition works from Premiere.** Edit > Edit in Adobe Audition > Clip extracts the audio, opens it in Audition, and after you change and save it there, Premiere's clip plays the new version. Tested 3 of 3. Like on Windows, Premiere lets go of its media files when you switch to another app, so Audition can save over them.

- **Premiere's time rulers show every marker and time number again.** With GPU-accelerated UI, the Timeline, Source and Program monitor rulers only showed the rightmost marker and time number, and the ticks disappeared when Time Ruler Numbers was on (#28). Premiere draws each ruler item separately onto one image, and Wine started each drawing from a blank image, erasing the ones before. Patch 0130 keeps what is already there.

- **Premiere's Save project dialog no longer has lines through it.** Wine drew a full-height line at the right edge of each round button (Save, Don't Save, Cancel). The buttons' outlines have a side line a few millionths of a unit long that runs backwards, and Wine turned that into a long spike. Patch 0129 skips lines that short.

- **Illustrator art round-trips with Premiere and After Effects.** An .ai file placed in a Premiere timeline opens in Illustrator with Edit > Edit Original (Ctrl+E), and Premiere shows the change after you save it in Illustrator. The same works from an After Effects comp, and a Photoshop file in an After Effects comp opens in Photoshop with Ctrl+E the same way. After Effects comps also render in Media Encoder through Composition > Add to Adobe Media Encoder Queue. Tested 3 of 3 times each.
- **Animate works.** Animate 2024 installs from Creative Cloud and passes its first tests: drawing, a shape tween, File > Export > Export Video/Media (rendered by Media Encoder), and publishing to SWF and HTML5 Canvas. `adobewine animate` starts it and `adobewine launchers` adds it to the menu. On the first start the Home screen can stay empty until you press Ctrl+N and answer "New to Animate?".
- **Premiere can use Intel graphics.** On Intel GPUs Premiere said "Hardware out of date" and rendered everything on the CPU. Three things were missing under Wine: Intel's driver counter that tells Premiere the GPU generation (added to DXVK, `scripts/build-gpu-deps.sh`), the OpenCL call that finds the GPU behind a Direct3D 11 device (patch 0127), and correct GPU details in DXCore, which named every GPU an "Intel HD Graphics 4000" (patch 0128). On an Iris Xe laptop, Premiere now picks "Mercury Playback Engine GPU Acceleration (OpenCL)" and its tests pass 7/7. You need Intel's OpenCL driver (`intel-compute-runtime` on Arch, `intel-opencl` on Fedora, `intel-opencl-icd` on Ubuntu). Rerun `adobewine setup` after updating.
- **A warning when the graphics card is nearly full.** On Linux, NVIDIA's driver refuses video memory it doesn't have, where Windows would move other things out of the way. Premiere alone grows to about 5 GB, and Media Encoder keeps over 1 GB after an export, so on an 8 GB card Premiere's panels can come up blank or out of date and exports can fail with a GPU render error. `adobewine premiere`, `aftereffects` and `encoder` now say when less than 3 GB is free and which programs hold it, and after Premiere closes they tell you if panels failed for that reason.
- **Right app icons in the application menu.** `adobewine launchers` picked tool or document icons for several apps (Photoshop got "ADJUST", After Effects "GENERAL", InDesign the InCopy logo) and lost transparency for others. It now uses each app's default icon at full size with transparent corners; tested here on twelve apps. Contributed in #27.
- **Arch install instructions download the package first.** `pacman -U` with a web address fails because it asks for a signature file the release doesn't have; download, then install the file.
- **Hyprland: no more dark boxes around Photoshop's floating labels.** HUD readouts, smart-guide labels, tooltips and the splash showed large black boxes there. Patch 0108 by chikasimp (#23).
- **Panels and dialogs no longer keep showing an old picture.** After Effects dialogs such as the overwrite prompt often came up as a black box, and Premiere's Essential Sound panel often stayed on its old view after a click (choosing Music didn't show the Ducking section), until you moved the mouse over them. Wine copied a panel's new frame to the screen a moment too early and got the previous one; it now copies sparse frames a second time (patch 0126). Patch 0125 also repaints a new window once just after it appears (`WINE_SHOW_REDRAW=0` turns that off).
- **Faster interface drawing, from nvb-uy's fork.** Sixteen Wine fixes by nvb-uy (PhotoshopWine), patches 0109-0124: GDI+ drawing is faster with identical pixels (Photoshop's top-30 scripted tasks took 48 s instead of 77 s here), text widths match what is drawn so message boxes stop cutting off letters, file dialog buttons fit their label, windows without an icon show the app's icon, tray icons have names, and no Wine window pops up while the prefix updates. Thanks, nvb-uy!
- `adobewine report` shows the NVIDIA driver inside the Flatpak too (it used to say "none" there), and lists the Flatpak's GL extensions, whose NVIDIA one has to match the system driver (#26).

## 0.5.5 - 2026-11-01

- **AdobeWine is now LinDobe**, an Adobe adapter for Wine on Linux. It's an independent project, not made by or
  affiliated with Adobe. The repository moved to `le-birnes/LinDobe`, and old links redirect. The `adobewine` command,
  package names, Flatpak ID and data folders stay as they are for now, so existing installs and the 0.5.4 steps keep
  working.
- **Premiere on AMD no longer needs a manual setting for black frames.** LinDobe now sets the compile option AMD's
  OpenCL needs, found by the reporter in #15. Without AMD's driver, the launcher points you to it, and
  `adobewine report` now lists the OpenCL drivers.
- **Tested on Intel graphics.** On an Iris Xe laptop GPU, with NVIDIA switched off: Photoshop's 30 most-used functions
  gave the same results as on NVIDIA, and Premiere's 24 scripted functions exported correctly. Premiere rejects this GPU
  ("Hardware out of date") and renders on the CPU there, so it's slower.
- Patch 0097's notes no longer call it clean-room. They now describe how it was made, including that its specification
  came from a study that decompiled Windows' mspatcha.dll.

## 0.5.4 - 2026-11-01

- **The Flatpak no longer looks like a different computer to Adobe.** Wine read the machine ID from a file Flatpak
  sandboxes don't have, so it reported a placeholder, and Adobe counted the Flatpak as a new device. That could use up
  one of your two device slots and open the "too many devices" page. Wine now uses `/etc/machine-id`, so the Flatpak and
  a native install on the same computer report the same machine (0107). If you already activated Adobe in the Flatpak,
  it will count as a new device once after this update.

## 0.5.3 - 2026-11-01

- **Adobe's "too many devices" page now draws.** It was blank, which left you stuck when Adobe asked you to sign out of
  a device. Wine's browser engine lacked `createTreeWalker` and `NodeFilter` (0105), and cut long sign-in URLs at 2084
  characters and read stray memory after them (0105). The X on the window closes the app. The page's "Quit" button
  does nothing yet.
- Emoji and other characters outside the basic Unicode range no longer make `encodeURIComponent` fail in Wine's
  script engine (0106).

## 0.5.2 - 2026-10-31

- **Flatpak: apps that need Microsoft's Visual C++ runtime now start.** The Flatpak's space-saving links made
  Microsoft's redistributable fail, so Lightroom stopped at once with "mfc140u.dll not found". Updating repairs
  existing setups; after updating, open Creative Cloud and install or update an app so it can run the
  redistributable again.
- **Blank licensing window fixed for good:** Adobe's Chromium licensing window draws nothing under Wine, and `fix-signin` looked in the wrong folder. The launcher now switches to the working one at every start, because Creative Cloud restores the file when it updates.
- Known: Adobe's "too many devices" page still can't draw. Sign out of a device at account.adobe.com instead.
- Photoshop's contextual task bar no longer floats above other apps and takes their clicks (0104).

## 0.5.0 - 2026-10-31

- **Five more apps in the menu and the AdobeWine window:** InDesign, Bridge, Lightroom Classic, Lightroom and Acrobat.
  `adobewine off` closes them too.
- **Acrobat no longer crashes at start** in the setups where it did: two bugs in Wine's signature checking, one a
  race between threads (0103). The background helpers acrotray and AdobeCollabSync stopped aborting too.
- **The Windows side is mapped:** every Windows function imported by 5664 Adobe program files was checked against
  Wine ([docs/DLL-MAP.md](docs/DLL-MAP.md)). Of 107 gaps, 104 are closed (0101, 0102). Most of those report "not
  available here" where Windows without that feature would; they don't add the feature. The other 3 belong to DXVK
  and vkd3d. A function that exists isn't proof it behaves like Windows: that is what the app tests are for.
- Arch: a ready-made package on the release page, installed with `pacman -U`.
- **Now based on Wine 11.20**, with 101 patches. New: patches 0092-0103 (installers, Acrobat, thread start-up).
- Bridge, Lightroom Classic and Lightroom install from Creative Cloud and open (first tests, 2026-10-30).
- Lightroom Classic: 21 everyday functions tested and working, including AI Subject masking. Bridge: 26 tested and working, including Batch Rename, Camera Raw, Image Processor and Output to PDF.
- A failed install no longer breaks the other apps: when Acrobat's installer failed, Wine's rollback deleted the
  Microsoft Visual C++ runtime that every Adobe app needs (patches 0093, 0094).
- **Acrobat Pro installs and works.** Wine can now apply the update patches Acrobat's installer uses (0097, written
  from a behaviour description and checked against Windows: all 3534 of Acrobat's patches come out
  identical), and installs the update's files from the right place (0096, 0098). 22 everyday functions tested and
  working: open and read, comments and highlights, adding text, rotating, form fields, combining, extracting and
  deleting pages, export to Word, Excel, PowerPoint, RTF, text, JPEG and PNG, signing with a digital ID, zoom and
  page layout, and creating a PDF from a JPEG, PNG, BMP, TIFF or GIF (0099: Acrobat converts images in a small
  sandbox and checks who owns its connection to it; Wine now answers as Windows does), printing (through Wine's
  PostScript driver), OCR of a scanned page, and Fill & Sign (text and check marks). Acrobat's Protected Mode is
  switched off (Wine has no sandbox for it).
- Bridge: 26 everyday functions tested and working (browse, previews, ratings, keywords, metadata, collections,
  stacks, batch rename, Camera Raw, Image Processor, the Export panel, contact sheets to PDF, Filter panel, search,
  workspaces).
- Lightroom Classic: 18 everyday functions tested and working (import, ratings, keywords, collections, Develop
  edits and presets, virtual copies, export to JPEG, TIFF, PSD and DNG). Exporting to a folder on a separate
  disk or partition (for example a separate /home) failed with "The file could not be written"; fixed (0095).

## 0.4.1 - 2026-10-25

- New README for people who want to try Linux and keep working with Adobe: install in five steps, what works, what
  to know; the technical parts moved down or into docs/.
- The Flatpak's first start is faster and smaller: from Open to Adobe's installer in about 50 s instead of 90 s,
  and about 210 MB less on disk per user. Setup unpacks the core fonts itself instead of through winetricks
  (2 s instead of 45 s, same files and checksums), hardlinks Windows Installer's copies of Gecko and Mono to the
  downloads instead of storing them twice, and drops the DXVK/vkd3d-proton/nvidia-libs archives once unpacked.
- The first-run window downloads Creative Cloud with curl: Adobe's server ended about half of the previous
  downloads at 1 MB, and three failures in a row stopped the setup with an error.
- Gecko and Mono downloads are checked against their checksums, so a download cut short is fetched again
  instead of kept.

## 0.4.0 - 2026-10-24

- **One file for every distribution: `CCINSTALLER.flatpak`.** Double-click it, click Install in your app store, then
  Open. A small window checks the computer (Vulkan GPU, disk space), sets everything up with a progress bar,
  downloads Adobe's current Creative Cloud installer from adobe.com and starts it, and stops at Adobe's sign-in.
  Afterwards it lists the installed apps with Open buttons, adds them to the app menu, closes them all, and makes
  problem reports (shown in full before anything is sent). After an AdobeWine update it refreshes the setup once.
  The Flatpak carries Wine with all patches, the patched GPU layers, the Windows-side helpers, Selawik as a Segoe UI
  stand-in, winetricks and the rest, on the GNOME runtime from Flathub. Recipe: `packaging/flatpak`, build with
  `packaging/flatpak/make-bundle.sh`; distribution check: `tests/distro/flatpak-check.sh`.
- Setup no longer stops on a brand-new prefix: the InDesign scripting check added for 0088 ended setup when
  InDesign had never been installed (new in 0.3.1), nor where `xrdb` is missing (the desktop's scale
  then cannot be read and 96 DPI is used).
- Setup downloads Gecko and Mono before Wine's first boot and puts them where Wine looks for them, so Wine installs
  and registers them silently instead of asking in a dialog. Adobe's current web installer (5.3.5.13) needs the
  browser engine registered from that first boot; without it the installer window stayed hidden.
- With `ADOBEWINE_LINK_DLLS=1` (set by the Flatpak), setup links Wine's own DLLs into the prefix instead of copying
  them, as Proton does: a new prefix is 773 MB instead of 2.4 GB.
- Shader caches (vkd3d-proton, DXVK) go to `~/.local/share/adobewine/cache/shaders` instead of the folder an app
  was started from.
- `adobewine launchers` writes menu entries that run `ADOBEWINE_EXEC` when it is set (the Flatpak's own command).

- Illustrator: floating panels (Transform, Color, Align...) show again; they were invisible and blocked clicks on
  the part of the canvas they covered (patch 0091).
- InDesign: after double-clicking or dragging over text, Ctrl shortcuts work again (Ctrl+Shift+B typed a "B" over
  the word, Ctrl+A typed "a"). InDesign activates a small invisible window over the selection, and Wine handed it to
  the window manager, which moved the keyboard focus around mid-shortcut (patch 0090).
- After Effects' Render Queue panel works by hand: opening it (Ctrl+Alt+0, or Composition > Add to Render Queue)
  left it blank and stopped After Effects' background work, so scripts timed out. A shape the panel draws failed
  to build in Wine's Direct2D; a group made from it then read freed memory, and the fault left After Effects half
  way through building the panel (patch 0089). Add to Render Queue, Output To and Render now work from the panel.
- InDesign can be scripted from other programs over COM again (VBScript, Python, automation tools): it builds its
  scripting type library with Wine's CreateTypeLib2 and gives hundreds of functions an empty doc string, which made
  Wine's save fail and write nothing, so InDesign answered "unknown name" for DoScript (patch 0088,
  `tests/typelib/emptydoc.c`). Rerun `adobewine setup` after updating: it removes the stale registration, and
  InDesign writes the library on its next start.

## 0.3.1 - 2026-10-23

- Showreel: a short film made entirely in the Adobe apps under AdobeWine, every file created,
  rendered and exported on Linux: https://youtu.be/3Vbzt4cGSQQ. Photoshop painting with pen
  pressure, Illustrator Blob Brush lettering and Pathfinder, an InDesign report (styles, table,
  placed PSD and AI files, PDF export), Audition music (Generate Tones, Studio Reverb, Normalize),
  After Effects 3D titles (Cinema 4D renderer), shape layers, particles and audio spectrum rendered
  with aerender, and the cut, Lumetri grades and transitions in Premiere Pro, exported through
  Media Encoder. The pen strokes come from the simulated tablet (`tools/pen.py`) and most steps were
  scripted.
- `tools/pen.py`: `curve` (a quadratic stroke) and `path` (one stroke through many points, pressure
  swelling from `PEN_LO` to `PEN_HI` and back) for drawing lettering and brush strokes.
- Illustrator's canvas works with mouse and pen while another Adobe app is open: switching apps left the
  other app's window on top in Wine's own window order, so Illustrator ignored every click and drag on
  the canvas (patch 0087, `tests/zorder/zorder.c`).
- Scripting an Adobe app over COM (as automation tools and other apps do) works again after the
  app was killed or crashed and restarted; Wine's rpcss kept the dead instance's registration
  (patch 0086).

## 0.3.0 - 2026-10-21

- Packages: the AUR packages build the patched vkd3d-proton and CUDA bridge the After Effects viewers
  need (`scripts/build-gpu-deps.sh`) and `adobewine setup` installs them; rerun `adobewine setup`
  after updating.
- Premiere Pro on AMD GPUs with Mesa's OpenCL (rusticl): it quit right after the splash
  because Wine's OpenCL lacked `clCreateCommandQueueWithProperties`, which Premiere's OpenVINO GPU
  plugin imports (patch 0085, `tests/opencl/cqprops.c`; confirmation on AMD pending). Found with
  the logs in #15; on older releases, `OCL_ICD_VENDORS=/nonexistent adobewine premiere`
  works around it.
- Premiere Pro no longer freezes for good while dragging clips in the timeline (a lock-order
  deadlock in the offscreen-surface re-copy, patch 0083), and its UI no longer spends most of its
  time recompiling Direct2D shaders for every render target (patch 0084, render targets ~25x faster
  to create). Both by @Cikappa2904 (#14), with `tests/layered/flushrace.c` and `tests/d2d/rtcreate.c`.
- Real production job as an end-to-end test: a 320-layer After Effects comp with animated captions
  renders like on Windows, and its Premiere cut, with the comp through Dynamic Link (a headless After
  Effects renders it), exports 10 s in 14.5-20 s (Windows 19.6 s); the output matches Windows' export of the same cut
  (SSIM 0.993, PSNR 49 dB, audio identical).
- Premiere Pro: the Import and Export modes draw; they stayed black. The main window has its own
  always-black Direct3D swapchain that was copied over the modes' child windows (patch 0082).
- After Effects: the Composition and Layer viewers show the composition again with GPU (CUDA) rendering on
  NVIDIA; they stayed black. AE passes CUDA frames to its Direct3D 12 viewer through CUDA interop: patches
  0079-0081, a vkd3d-proton patch (shared buffers exportable) and a CUDA bridge patch (D3D11 interop,
  D3D handles through Wine's D3DKMT), built by `scripts/build-gpu-deps.sh` and installed by setup.
- Pen tablets work under XWayland without extra software (patch 0075): Photoshop (set
  `UseSystemStylus 0` in `PSUserConfig.txt`), Illustrator and After Effects follow pen pressure, and
  InDesign and Premiere get the pen as a pen. Wine now reads the tablet through XInput2 and also
  delivers it as Windows Ink pen input. `tools/pen.py` simulates a pen for testing; `tests/pen` has
  the test scripts and a probe (#13).
- After Effects: no more "Direct2D Drawbot error" on every redraw; its panels draw again (patch 0076).
- Creative Cloud's self-update to 6.11 no longer takes the whole desktop session down: a helper
  started without a desktop made Wine start explorer after explorer (250 in a second) until X ran
  out of clients and memory and swap filled (patch 0072). New `tools/sandbox.sh` runs a command
  in a memory-capped systemd scope and kills it if it runs away, or when X connections near
  XWayland's limit.
- Creative Cloud's update helpers get a desktop (patch 0073) and, running with a restricted token,
  can read the display configuration again (patch 0074; before, they saw a 1024x768 screen).
  Helpers that reach Wine's window code before user32 sets it up no longer hang on their first
  window or lose the display configuration (patch 0077); the step that swaps the updated files in
  now finishes, and the 6.11 self-update completes on its own, including the Visual C++ runtime
  it installs (patch 0078).
- Creative Cloud's Adobe Fonts sync no longer makes every program started afterwards crash (patch
  0078): a font it added and removed again that has the same name as one of your system fonts (Open
  Sans) corrupted Wine's font list in each new process. This was behind the VC++ installer failing
  during the update and the storms of crashing console windows.
- Photoshop rendering and speed on Wayland/NVIDIA, by nvb-uy (#12): text without FreeType
  auto-hinting and with quarter-pixel glyph positions like on Windows, no colour fringes next to
  Direct2D text (`config/fonts.conf`), multisampled and analytic antialiasing in Direct2D,
  antialiased GDI+ paths and lines (Wine MR 12221 by Thomas Ritter), offscreen swapchains paced
  to the display refresh rate, and AdobeNotificationHelper no longer aborts (patches 0063-0071).
- Heap patch 0027 revised: emptied heap segments are still kept mapped for apps that touch freed
  memory, but are no longer reused, so allocations are placed as in stock Wine (Wine's kernel32 heap
  test had 4 failures on 32-bit). New test tests/heap/keep.c.
- After Effects loads the Mocha AE plug-in (patch 0054, private assemblies through a `.config`
  file's privatePath). It was written right after 0.1.0 but had been left out of the public
  patch set by mistake.

## 0.2.2 - 2026-10-11

- After Effects renders: adding a comp to the Render Queue no longer kills its main thread (stack
  overflow in Wine's Direct2D triangulation, patch 0061). Tested with a real 300-layer comp.
- winedbg can attach to processes whose main thread has exited (patch 0062).
- Desktop file picker (experimental, `WINE_FORCE_PORTAL=1`): After Effects' "Format:" list shows its real
  label instead of "Option 1" (patch 0060b). Portal tests added in tests/portal.
- HiDPI: `adobewine setup` sets Wine's DPI from your desktop's scale (Xft.dpi), so the Adobe apps are
  no longer tiny on 1.5x/2x screens; `--dpi N` chooses another value.
- Illustrator's PSD and SVG exports use Myriad Pro like on Windows (they fell back to Times New
  Roman): the launcher puts Adobe's core fonts (Myriad Pro, Minion Pro) from an installed app into
  Common Files\\Adobe\\Fonts, the shared folder Adobe's installers create on Windows.

## 0.2.1 - 2026-10-10

- `adobewine aftereffects` starts After Effects (newest installed release).
- The launcher notices an app that closed but did not exit (no window, process still there) and
  ends only that app, instead of handing the new launch to it so that nothing opens.
- `bin/env.sh` works when sourced from zsh.
- Patch 0039 revised: chunked keep-alive replies no longer drop their connection (Wine's
  winhttp:notification tests pass again), and WinHttpReadData no longer waits to fill the
  buffer when some data is already there. New test: tests/winhttp/readavail.c.
- Patch 0035 revised: local scripts' load event fires after their 'complete' state change, as in
  IE, so Wine's mshtml script tests no longer hang. New test page: tests/mshtml/loadevents.html.

## 0.2.0 - 2026-10-10

- Wine 11.18 with 59 patches.
- Patch 0058: `DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL`, which Photoshop's GPU check asks for
  (switch87, #6).
- Setup makes Segoe UI from Selawik when no Windows fonts are given, so Photoshop's menu bar
  no longer hangs without them (switch87, #3).
- Setup reports Direct3D 12 feature level 12_0/12_1 on GPUs whose Vulkan driver offers only 11_x
  (e.g. Mesa on Gen9 Intel), so Photoshop finds the GPU and Camera Raw can edit (switch87, #4).
- `adobewine <app>` and the menu entries start the newest installed release (e.g. Photoshop
  2025), and menu entries get the app icons again (switch87, #5).
- Gentoo install guide for the `::snakebyte` overlay (switch87, #7).
- Patch 0043 fixed: a program that added a font itself and then listed fonts could lose a font
  family or hang (found by Wine's own gdi32 tests).
- Patch 0046 narrowed: Wine's winhttp notification tests pass again; Photoshop still closes
  cleanly.
- Creative Cloud web installer 2.14.0.82 no longer shows a blank white window: patches 0055-0057
  (mshtml ChildNode methods and `indeterminate`, jscript `Object.entries/values/assign`). Cause
  found by NickPittas (#2). The temporary launcher workaround for 0.1.0 runtimes is gone again,
  as the runtime now has the fix.
- Experimental, off by default: Windows file dialogs can use your desktop's own file picker
  (XDG portal) with `WINE_FORCE_PORTAL=1`; After Effects' import options show in it. Patches
  0060a/0060b, ported from NickPittas' AE4Linux (LGPL-2.1+) and Wine merge request 10060 by
  Alexander Wilms.

## 0.1.0 - first public testing release

- Wine 11.18 with 53 patches (3 from PhialsBasement's Adobe installer work, 50 new).
- Tested on CachyOS with an NVIDIA RTX 4070 Laptop GPU: Creative Cloud desktop 6.10,
  Photoshop 27.10, Illustrator 30.8, Premiere Pro 26.5, Audition 26.5 and Media Encoder 26.5
  (see docs/STATUS.md).
- `adobewine` command: setup, app launching with Linux file paths, clean shutdown,
  sign-in fix, desktop menu entries, opt-in scrubbed crash reports.
- AUR packages `adobewine` (build) and `adobewine-bin` (prebuilt).
