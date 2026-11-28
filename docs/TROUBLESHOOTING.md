# Troubleshooting

First steps for any problem:

1. Every run writes a log to `~/.local/share/adobewine/logs/<app>-<date>.log`; the path is
   printed when you start an app from a terminal.
2. `adobewine report` builds a report (system, versions, log tail) with personal data
   removed, shows it to you, and can send it to the project. See [REPORTING.md](REPORTING.md).
3. More detail in the log: start the app with `WINEDEBUG=+err,+seh,+loaddll adobewine photoshop`.

## Installation and sign-in

| Symptom | What to do |
|---|---|
| `no LinDobe runtime` | Install the `adobewine-bin`/`adobewine` package, or run `scripts/build-wine.sh` |
| The Creative Cloud installer stays on "Loading..." | `adobewine setup` installs wine-gecko; run it again and check its output |
| The sign-in window is blank or white | Close it, `adobewine fix-signin`, then `adobewine cc` |
| Adobe says you have too many devices | Since 0.5.3 the page draws. Choose a device to sign out of there, or do it at [account.adobe.com](https://account.adobe.com). The page's Quit button does nothing yet: close it with the X on the window. Before 0.5.4 the Flatpak counted as a separate device from a native install on the same computer |
| Adobe's sign-in says "Session timed out", or stays on "Loading..." | It waited too long, about 15 minutes. Retry may do nothing. Close the installer with the X, choose Quit, open LinDobe again and click "Download and install Creative Cloud" |
| The sign-in window shows a QR code, but approving it on the phone changes nothing: the window stays on "Loading..." and Refresh brings the same page back | Adobe's sign-in page stopped checking whether the sign-in finished, so waiting and trying again in that window cannot work. On 0.6.3 the installer made no network requests at all while the page was open. Close the installer and use Adobe's full Creative Cloud installer instead: download the Windows 64-bit Creative Cloud desktop app from [Adobe's direct-download page](https://helpx.adobe.com/download-install/apps/download-install-apps/creative-cloud-apps/download-creative-cloud-desktop-app-using-direct-links.html), unpack the ZIP, and run `adobewine run <folder>/Set-up.exe` (add `--silent` to skip its "Start installing" window). Creative Cloud then signs in in its own window; if that window stays blank, close it and run `adobewine fix-signin`, then `adobewine cc` |
| The small Creative Cloud web installer (about 3 MB) shows only a white window | Fixed for build 2.14.0.82 (found by NickPittas, [#2](../../../issues/2)): patches 0055-0057 (LinDobe 0.2.0 and later). If it still stays white, use Adobe's Creative Cloud **offline installer** (search Adobe Help for "Creative Cloud offline installer") and run it with `adobewine run`. Only use installers from adobe.com |
| Creative Cloud's Apps tab stays on its placeholder the first time | Click Home, then Apps again |
| An app says it is not licensed | Sign out and in again in Creative Cloud (avatar menu); the apps take the licence from it |

## Display

| Symptom | What to do |
|---|---|
| Black or empty windows, nothing renders | Check `vulkaninfo --summary` lists your GPU; on hybrid laptops try `ADOBEWINE_NVIDIA_OFFLOAD=1` |
| Photoshop menu bar missing or white, UI frozen after start (100 % CPU) | Segoe UI is missing: `adobewine setup --windows-fonts <your Windows Fonts folder>`, or install the Selawik fonts and run `adobewine setup` again |
| Text in some dialogs is blank | Same as above: add your Windows fonts |
| A panel draws only after resizing | Please report it with `adobewine report`; resizing the window is the workaround |
| Wrong scaling on HiDPI screens | `adobewine setup` now takes your desktop's scale (Xft.dpi) by default. To choose another: `adobewine setup --dpi 144` (96 = 100 %, 144 = 150 %, 192 = 200 %), then restart the apps |
| Photoshop: no graphics processor (Preferences > Performance shows none, GPU features greyed out), or Camera Raw: "requires GPU acceleration to edit photos" | Run `adobewine setup` again: it checks the Direct3D 12 feature level and sets `VKD3D_FEATURE_LEVEL` (12_0 or 12_1) in the prefix when the driver offers only 11_x |

## Media

- **Premiere on AMD: black frames while scrubbing, or the GPU isn't used.** Install AMD's OpenCL driver, for example
  `rocm-opencl-runtime` on Arch. LinDobe sets the compile option this driver needs (#15). With Mesa's rusticl the black
  frames were seen too, and we don't know yet whether that option helps there. To compare, `OCL_ICD_VENDORS=/nonexistent
  adobewine premiere` starts Premiere on the software renderer. In the Flatpak, AMD's host driver isn't available.

| Symptom | What to do |
|---|---|
| MP4/MKV files do not import or play | Install GStreamer plugins: `gst-plugins-good`, `gst-plugins-bad`, `gst-libav` (names vary by distribution) |
| Premiere/Media Encoder: no CUDA renderer, no hardware export | NVIDIA only: check `/proc/driver/nvidia/version` exists and run `adobewine setup` again (it installs nvidia-libs) |
| No sound | Wine uses PulseAudio/PipeWire; check the output device in `adobewine winecfg` > Audio |

## Closing and crashes

| Symptom | What to do |
|---|---|
| "recovered from a crash" after a normal close | Close apps with their own Quit or `adobewine off`, not by killing Wine |
| Audition asks about a recovered session at every start | Choose **Delete** once |
| Everything hangs | `adobewine off --force` stops all Wine processes (unsaved work is lost) |

## Starting over

```sh
adobewine off --force
mv ~/.local/share/adobewine/prefix ~/.local/share/adobewine/prefix.old
adobewine setup --windows-fonts <your Windows Fonts folder>
```
Then install Creative Cloud again. Delete `prefix.old` once the new prefix works.
