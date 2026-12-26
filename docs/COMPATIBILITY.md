# Compatibility review

What LinDobe needs from the system, what has been tested, and what is expected to work
on other Linux distributions and Unix-like systems. "Tested" means checked on real
hardware; everything else is reasoned from the dependencies and **needs reports from
users**: please open a [compatibility report](../../../issues/new?template=compatibility.yml).

## Reference system (tested)

All results in [STATUS.md](STATUS.md) come from this laptop:

| Part | Version |
|---|---|
| Machine | Samsung laptop, Intel Core i9-13900H, 30 GB RAM |
| GPUs | Intel Iris Xe (Raptor Lake-P, drives the screen) + NVIDIA GeForce RTX 4070 Laptop (AD106M, renders) |
| Distribution | CachyOS (Arch-based), rolling, October 2026 |
| Kernel | 7.2.8-cachyos |
| NVIDIA driver | 615.71.09, open kernel module (`nvidia-open`), Vulkan 1.4.351 |
| Mesa (Intel) | 26.2.3, Vulkan 1.4.354 (ANV) |
| Vulkan loader | 1.4.357 |
| Desktop | KDE Plasma 6.7.5 on Wayland (KWin 6.7.5); Wine through XWayland 24.1.13 |
| GStreamer | 1.28.7 (Media Foundation playback) |
| winetricks | 20260125 |
| Wine base | 11.20 + 343 patches; DXVK 3.1.1, vkd3d-proton 3.0.1 (patched build from `scripts/build-gpu-deps.sh`), nvidia-libs 1.0.2 |

GPU work (canvas, video effects, export) runs on the RTX 4070 through PRIME render
offload. CUDA (Premiere's Mercury engine, Media Encoder) and NVENC/NVDEC (hardware
H.264/HEVC) work through nvidia-libs.

## What the system must provide

| Requirement | Why | Notes |
|---|---|---|
| x86-64 CPU | Adobe ships x86-64 Windows binaries only | ARM (Apple Silicon, Snapdragon, Raspberry Pi) is not possible without an x86 emulator |
| Linux kernel 5.16+ | Wine 11 (futex2, `/dev/ntsync` optional on 6.14+) | |
| glibc | Wine and the GPU drivers | musl distributions (Alpine, Void-musl) are not supported by Wine's build |
| Vulkan 1.3 driver | DXVK 3 and vkd3d-proton 3 need Vulkan 1.3 | see GPUs below |
| X11 or XWayland | the patches target Wine's X11 driver | Wine's own Wayland driver is opt-in and experimental since 0.6.9 (no pen tablets there) |
| GStreamer 1.x + plugins-good | video import/playback through Media Foundation | |
| ~25 GB disk | Wine build + prefix + Adobe apps | |
| 16 GB RAM (32 GB recommended) | Adobe's own recommendation | |

## GPUs

| GPU | Expected | Notes |
|---|---|---|
| NVIDIA RTX 20/30/40/50, proprietary or open driver 550+ | **works (tested on RTX 4070)** | CUDA and NVENC available to Premiere and Media Encoder |
| NVIDIA GTX 900/1000/1600 | should work | older Vulkan feature levels; CUDA works on Pascal+ |
| NVIDIA with nouveau/NVK | untested | NVK Vulkan is improving; no CUDA/NVENC |
| AMD RDNA 1-4 (RADV) | Photoshop works (RX 7900 XTX, #15); Premiere starts and uses the GPU through OpenCL (0085, confirmed in #15); AMD's `rocm-opencl-runtime` is the tested driver; After Effects' Advanced 3D should work since 0178-0179 (Neutron's AMD report), not tested here. The Flatpak brings AMD's OpenCL driver along, not tried on a Radeon yet. **[Testers wanted](https://github.com/le-birnes/LinDobe/issues/224)** | no CUDA: Premiere falls back to software rendering or OpenCL; no AMF hardware encoding through Wine |
| AMD GCN 3-5 (RADV) | untested | |
| Intel Iris Xe (ANV) | **works (tested)** | Photoshop most-used 30/30, same results as NVIDIA. Premiere renders on the GPU with OpenCL (needs Intel's OpenCL driver; patches 0128, 0178-0179 and the DXVK counter), real-click tests 7/7. After Effects 2027 offers Advanced 3D and draws it (0178-0179, from Neutron). No Quick Sync through Wine |
| Intel Arc (ANV) | untested | The same Premiere path should apply (Arc is in the counter's GPU list), not tried |
| Hybrid Intel/AMD + NVIDIA | **works (tested)** | LinDobe enables PRIME offload automatically |

## Community reports

Results from other people's machines. Thank you! Add yours with a
[compatibility report](../../../issues/new?template=compatibility.yml).

| Report | Distribution | Hardware | Desktop | Apps | Result |
|---|---|---|---|---|---|
| [#2](../../../issues/2) | Linux Mint 22.3 (kernel 7.0, built from source) | i7-12700H, 16 GB, Iris Xe + RTX 4060 Laptop, NVIDIA 595.91 | Cinnamon 6.6, X11 | Illustrator 2026 | works well. The Creative Cloud web installer showed a white window (the offline installer worked); high memory use with 16 GB RAM and no swap, one freeze (being investigated); Creative Cloud's close button does not quit it (File > Exit does) |
| [#2](../../../issues/2#issuecomment-6056733418) (NickPittas) | Arch-based (Omarchy), kernel 7.2.5 | RTX 4090, NVIDIA 610.57.04 | Wayland | Creative Cloud web installer 2.14.0.82 | white window; NickPittas traced it to three missing browser features in Wine (fix in progress: patches 0055-0057; until then the launcher works around it) |

## Tested in containers

The release tarball (last run with `lindobe-0.1.0-x86_64.tar.zst`) was installed in clean containers
of each distribution, with exactly the runtime dependencies listed in
[INSTALL.md](INSTALL.md) / [INSTALL-ARCH.md](INSTALL-ARCH.md), and run as a normal user.
Run it yourself with `tests/distro/check.sh <tarball> [image ...]` (Docker or Podman).
This checks installation and that Wine works; it cannot check graphics or the Adobe apps,
which need a real GPU and desktop.

| Distribution (glibc) | Documented deps install | Wine starts | Prefix created | 64-bit / 32-bit (WoW64) programs | Libraries missing |
|---|---|---|---|---|---|
| Arch Linux, Oct 2026 (2.44) | yes | yes | yes | yes / yes | none that matter (`libpcsclite`: smart cards only) |
| Debian 13 trixie (2.41) | yes, after enabling `contrib` | yes | yes | yes / yes | FFmpeg 63 (`winedmo`, see below), `libpcap` (packet capture only) |
| Ubuntu 24.04 LTS (2.39) | yes | yes | yes | yes / yes | FFmpeg 63, `libpcap` |
| Fedora 42 (2.41) | yes | yes | yes | yes / yes | FFmpeg 63 |
| openSUSE Tumbleweed (2.44) | yes | yes | yes | yes / yes | FFmpeg 63 |

FFmpeg: the prebuilt runtime is built on Arch and links Wine's FFmpeg media decoder
(`winedmo.so`) against libavcodec 63. Where that is missing, Wine uses its GStreamer path
for video import. Building from source on your distribution links against its own FFmpeg.
Ubuntu-based (Linux Mint, Pop!_OS, Zorin) and Fedora-based (Nobara, Ultramarine) systems
use the same packages, but were not tested separately.

## Linux distributions

| Distribution | Install route | Status |
|---|---|---|
| CachyOS | AUR (`lindobe-bin` / `lindobe`) | **tested** |
| Arch Linux, EndeavourOS, Garuda | AUR | Arch: runtime tested in a container; desktop use expected to work (same packages) |
| Manjaro | AUR | expected to work; Manjaro's repositories lag Arch by a few weeks, so build dependencies may be older |
| Fedora 41+ | build from source, or prebuilt | prebuilt runtime tested in a container (Fedora 42); desktop use expected to work; `dnf builddep wine` provides the build dependencies |
| Debian 13, Ubuntu 24.04+, Linux Mint 22+, Pop!_OS | build from source, or prebuilt | prebuilt runtime tested in containers (Debian 13, Ubuntu 24.04); desktop use expected to work; needs `deb-src` enabled for `apt build-dep wine`; Mesa from the distribution may be older (use the kisak/oibaf PPA on Ubuntu for newer RADV/ANV) |
| openSUSE Tumbleweed | build from source, or prebuilt | prebuilt runtime tested in a container; desktop use expected to work |
| openSUSE Leap, Debian 12, Ubuntu 22.04 | build from source | unlikely without newer MinGW/Vulkan headers; not recommended |
| Gentoo | `::snakebyte` overlay (`app-emulation/lindobe`), see [INSTALL-GENTOO.md](INSTALL-GENTOO.md) | Photoshop 2025 starts on one machine (Intel UHD 620, KDE Plasma Wayland); other apps untested |
| NixOS | build from source in a `nix-shell` with Wine's build inputs | untested; a Nix derivation would be welcome |
| Fedora Silverblue/Kinoite, Bazzite, SteamOS (Steam Deck) | build and run inside a Distrobox (Arch or Fedora image) | untested; the prefix in `~/.local/share` is shared with the host |
| Alpine, Void-musl, Chimera | not supported | musl |

## Other Unix-like systems

| System | Status | Why |
|---|---|---|
| FreeBSD | not supported yet | Wine runs on FreeBSD, but DXVK, vkd3d-proton and nvidia-libs target Linux, and several patches touch Linux-only paths (X11 client surfaces with Vulkan offload, ntdll). A port is possible; volunteers welcome |
| OpenBSD, NetBSD | not supported | no maintained Wine with WoW64 and Vulkan |
| macOS | not supported | Wine's macOS driver and MoltenVK are separate code paths; Adobe has native macOS versions anyway |
| Windows Subsystem for Linux | not useful | Adobe runs natively on Windows |
| ChromeOS (Crostini) | not supported | no Vulkan GPU access for Linux apps on most devices |

## Desktops and display servers

| Desktop | Status |
|---|---|
| KDE Plasma 6 Wayland (XWayland) | **tested** |
| KDE Plasma 6 X11 | expected to work |
| GNOME 46+ (Wayland/XWayland or X11) | untested |
| Xfce, Cinnamon, MATE (X11) | untested, expected to work |
| Hyprland, Sway, niri (XWayland) | untested; tiling layouts may fight Adobe's floating panels |
| Native Wayland driver (opt-in, 0.6.9) | experimental: tested on Hyprland by a contributor (#88) and on KDE Plasma 6; on in-between scales (125%, 140%, 175%) the apps draw at the next 50% step and the desktop scales them down (0.7.13) |

Wine windows are created without window-manager decorations (Adobe apps draw their own
title bars). HiDPI: the reference machine runs at 100 % scale; fractional scaling under
XWayland is untested.

**Native Wayland mode (experimental, opt-in since 0.6.9).** By default Wine runs through XWayland. To try
Wine's own Wayland driver, close all LinDobe apps, then run
`lindobe run reg add "HKCU\Software\Wine\Drivers" /v Graphics /d wayland /f`
(Flatpak: `flatpak run --command=lindobe io.github.le_birnes.LinDobe run reg add ...`). To go back, run the
same command with `/d x11`. `lindobe setup` keeps your choice. Known limits: pen tablets don't draw (no tablet input in the Wayland driver; WinTab
needs X11), Illustrator's AI Assistant panel stays empty, Acrobat's first-run tour bubble is invisible (Esc closes
it), and on KDE Plasma a floating Photoshop panel can't be dragged by its tab bar (since 0.6.10 it can on Hyprland).

## Adobe app versions

The patches were developed against the 2026 releases: Photoshop 27.10, Illustrator
30.8.2, Premiere Pro 26.5.2, Audition 26.5, Media Encoder 26.5.2, Creative Cloud
desktop 6.10. Newer versions install through Creative Cloud as usual; please report when
an update breaks something. After Effects, InDesign, Lightroom Classic, Lightroom,
Bridge, Acrobat and Animate are less tested (see STATUS.md). Animate is 2024 (24.0), the version Creative Cloud
offers.
