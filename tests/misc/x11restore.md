# X11 host minimize/restore probe

Candidate for Lightroom Cloud 10.1 on KDE Plasma/XWayland, LinDobe 0.9.3.
Observed on the real application: a taskbar restore briefly produced a normal
maximized window, then returned to IconicState/HIDDEN about 130 ms later.
The native Wine Wayland patch 0330 does not cover winex11. VSTenv documents a
related symptom in its Wine 11.17 patch (dguedry/vstenv at 16192f7252a77f65f1063a2fcbc108ccb7bef8b1,
patches/wine/winex11-zz-wm-restore-follows-11.17.patch). This candidate uses
LinDobe's existing X11 state bookkeeping and explicit Win32 transition flags.

Build `x11restore.c` with `x86_64-w64-mingw32-gcc -O2 -Wall -o x11restore.exe x11restore.c -luser32`.
Run it with the Wine version under test in a disposable prefix on a dedicated
nested compositor's X display (not the user's actual desktop). Run
`DISPLAY=:2 python3 x11restore.py --display :2 --count 20` after checking the
actual test display and X authority. Use `normal` when launching the probe and
`--normal` for the harness to test the non-maximized case. The test changes the
frame in WM_NCACTIVATE and when a restore command arrives while IsIconic is true.

## Initial results

- Original bundled Wine: 20/20 basic maximized cycles and 20/20 enhanced cycles.
- Candidate (now 0375): the rebuilt winex11.so loaded from an isolated runtime copy;
  20/20 enhanced maximized cycles and 20/20 enhanced normal cycles.
- No candidate-specific guard trace was observed in the synthetic tests. They
  are smoke/regression checks, not a reproduction of the real Lightroom race.
- A real Lightroom taskbar test is required before claiming that the bug is fixed.
