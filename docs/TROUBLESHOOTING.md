# Troubleshooting

First steps for any problem:

1. Every run writes a log to `~/.local/share/lindobe/logs/<app>-<date>.log`; the path is
   printed when you start an app from a terminal, and `lindobe setup` prints the folder. The Flatpak keeps
   it in `~/.var/app/io.github.le_birnes.LinDobe/data/lindobe/logs/`, or, if you installed it before the
   rename to LinDobe, in `~/.var/app/io.github.le_birnes.AdobeWine/data/adobewine/logs/`.
2. `lindobe report` builds a report (system, versions, log tail) with personal data
   removed, shows it to you, and can send it to the project. See [REPORTING.md](REPORTING.md).
3. More detail in the log: start the app with `WINEDEBUG=err+all,+seh,+loaddll lindobe photoshop`
   (`err+all` keeps every error message; a plain `+err` would name a channel, not the errors).

## Installation and sign-in

| Symptom | What to do |
|---|---|
| `no LinDobe runtime` | Install LinDobe again (the Flatpak or the Arch package), or run `scripts/build-wine.sh` |
| The Creative Cloud installer stays on "Loading..." | `lindobe setup` installs wine-gecko; run it again and check its output |
| The sign-in window is blank or white | Close it, `lindobe fix-signin`, then `lindobe cc` |
| Adobe says you have too many devices | Since 0.5.3 the page draws. Choose a device to sign out of there, or do it at [account.adobe.com](https://account.adobe.com). The page's Quit button does nothing yet: close it with the X on the window. Before 0.5.4 the Flatpak counted as a separate device from a native install on the same computer |
| Adobe's sign-in says "Session timed out", or stays on "Loading..." | It waited too long, about 15 minutes. Retry may do nothing. Close the installer with the X, choose Quit, open LinDobe again and click "Download and install Creative Cloud" |
| The small Creative Cloud web installer (about 3 MB) shows only a white window | Fixed for build 2.14.0.82 (found by NickPittas, [#2](../../../issues/2)): patches 0055-0057 (LinDobe 0.2.0 and later). If it still stays white, use Adobe's Creative Cloud **offline installer** (search Adobe Help for "Creative Cloud offline installer") and run it with `lindobe run`. Only use installers from adobe.com |
| Creative Cloud's Apps tab stays on its placeholder the first time | Click Home, then Apps again |
| An app says it is not licensed | Sign out and in again in Creative Cloud (avatar menu); the apps take the licence from it |

## Display

| Symptom | What to do |
|---|---|
| Black or empty windows, nothing renders | Check `vulkaninfo --summary` lists your GPU; on hybrid laptops try `LINDOBE_NVIDIA_OFFLOAD=1` |
| Lightroom Classic or Camera Raw says the graphics card is not available, after it worked before | One failed test, or a start that was cut short, turns it off for good. LinDobe has it tested once more at the next start. If that fails too, it stays off until the next version of LinDobe. `LINDOBE_RETRY_GPU=1 lindobe lightroomclassic` tries again now, `LINDOBE_RETRY_GPU=0` leaves Adobe's decision alone |
| Photoshop's home screen stays blank and frozen, or its menu bar is missing or white | Segoe UI is missing from the prefix: close the Adobe apps and run `lindobe setup` once (LinDobe after 0.8.6 includes a stand-in font). With 0.8.6 or older, install the Selawik fonts first, or use `lindobe setup --windows-fonts <your Windows Fonts folder>` |
| Japanese, Chinese or Korean text shows boxes | Install a font that has these letters, for example Noto Sans CJK (`noto-fonts-cjk` on Arch, `fonts-noto-cjk` on Debian and Ubuntu, `google-noto-sans-cjk-fonts` on Fedora), then start the app again |
| Typing Japanese, Chinese or Korean: the input method doesn't answer | Fcitx 5 or IBus must be running before the app starts. If you set `XMODIFIERS` yourself, it must name the one you use, `@im=fcitx` or `@im=ibus`. To compose inside the app's text with Fcitx 5, turn on "Use On The Spot Style" in its add-on "X Input Method Frontend" |
| Text in some dialogs is blank | Same as above: add your Windows fonts |
| A plug-in or panel that you have just installed isn't in the app's menu | Close the app and open it again: an app that is open doesn't notice new ones. More in [Plug-ins and presets](PLUGINS.md) |
| A panel draws only after resizing | Please report it with `lindobe report`; resizing the window is the workaround |
| Wrong scaling on HiDPI screens | The apps follow your desktop's scale (Xft.dpi): after you change it in the system settings, close the apps (`lindobe off`) and start them again. To choose another scale and keep it: `lindobe setup --dpi 144` (96 = 100 %, 144 = 150 %, 192 = 200 %); to follow the desktop again: `lindobe setup --dpi auto` |
| Dialog text cut off: the last line of an alert is missing (After Effects: "Unable to execute script at line 2. ; does not have a va") | Adobe apps size some dialogs wrongly at scales between the 50% steps (125%, 140%); Windows users see it too. At 100%, 150% and 200% the text fits: `lindobe setup --dpi 144` (or 96, 192), then restart the apps. With Wine's Wayland driver (opt-in) this happens by itself: the apps draw at the next 50% step and your desktop scales them down to its own size, as macOS does (`WINE_WAYLAND_SCALE_UP=0` turns it off) |
| Photoshop: no graphics processor (Preferences > Performance shows none, GPU features greyed out), or Camera Raw: "requires GPU acceleration to edit photos" | Run `lindobe setup` again: it checks the Direct3D 12 feature level and sets `VKD3D_FEATURE_LEVEL` (12_0 or 12_1) in the prefix when the driver offers only 11_x |

## Media

- **Premiere or Media Encoder shows a "System Compatibility Report" with nothing but "Exit"** ("No graphics processor suitable
  for GPU-accelerated rendering was found"). The 2027 versions need a graphics card that they can compute with: with CUDA on
  NVIDIA, on other cards with the OpenCL driver of the card's maker. Adobe doesn't accept Mesa's. Start `lindobe premiere` in a
  terminal, it names what is missing (since 0.9.3, also in a notification).
  - AMD: `rocm-opencl-runtime` on Arch, `rocm-opencl` on Fedora and openSUSE, AMD's own repository on Debian and Ubuntu. For
    Radeon RX Vega (2017) and newer. AMD leaves older cards out, RX 400 and 500 for example, so these two apps can't start there.
  - Intel: `intel-compute-runtime` on Arch, `intel-opencl` on Fedora and openSUSE, `intel-opencl-icd` on Debian and Ubuntu. For
    the 11th generation (2020) and newer. The 5th to 10th need Intel's older driver, on every distribution and in the Flatpak: run
    `lindobe setup` once (since 0.9.3; Flatpak: `flatpak run --command=lindobe io.github.le_birnes.LinDobe setup`), it fetches
    the driver from Intel, 150 MB. The smallest chips (HD 510, UHD 610) are too small for Adobe.
  - The Flatpak has both inside. [Tell us how it goes on a Radeon](https://github.com/le-birnes/LinDobe/issues/224), nobody has
    tried it yet.

  After Effects starts without, but renders on the processor and has no Advanced 3D.
- **Premiere on AMD: black frames while scrubbing.** LinDobe sets the compile option that AMD's driver needs (#15), so this should
  be gone. If you still see them, please send us a report.

| Symptom | What to do |
|---|---|
| MP4/MKV files do not import or play | Install GStreamer plugins: `gst-plugins-good`, `gst-plugins-bad`, `gst-libav` (names vary by distribution) |
| Premiere/Media Encoder: no CUDA renderer, no hardware export | NVIDIA only: check `/proc/driver/nvidia/version` exists and run `lindobe setup` again (it installs nvidia-libs) |
| No sound | Wine uses PulseAudio/PipeWire; check the output device in `lindobe winecfg` > Audio |
| Dialogs are dark and you want them light, or the other way round | In the new look they follow your desktop's light or dark setting at the next start. `lindobe theme light` or `lindobe theme dark` fixes it, `lindobe theme keep` leaves your own colours alone |
| You want the new look of menus and dialogs, or the old one back | Installations made before 0.8.9 keep their look. `lindobe theme auto` turns the new one on, `lindobe theme classic` brings the old one and your colours back |
| You want your desktop's own Open and Save dialogs and file manager, or Wine's back | `lindobe files desktop` or `lindobe files wine`. New installations start with the desktop's file manager and Wine's dialogs, older ones with Wine's for both. Dialogs with an app's own buttons, like Photoshop's, stay Wine's |
| An app doesn't react after you opened a file dialog | With `lindobe files desktop` the dialog can lie behind the app's window, on KDE and COSMIC for example. You find it in the task bar. `lindobe files wine` avoids it |
| A disk is missing in the Open/Save dialogs | Disks mounted under /media, /run/media or /mnt get a letter at each app start; `lindobe drives` lists them. Elsewhere: Z:\\ is the whole Linux file system, or add a letter in `lindobe winecfg` > Drives |

## Closing and crashes

| Symptom | What to do |
|---|---|
| "recovered from a crash" after a normal close | Close apps with their own Quit or `lindobe off`, not by killing Wine |
| Audition asks about a recovered session at every start | Choose **Delete** once |
| Everything hangs | `lindobe off --force` stops all Wine processes (unsaved work is lost) |

## Starting over

```sh
lindobe off --force
mv ~/.local/share/lindobe/prefix ~/.local/share/lindobe/prefix.old
lindobe setup --windows-fonts <your Windows Fonts folder>
```
Then install Creative Cloud again. Delete `prefix.old` once the new prefix works.
