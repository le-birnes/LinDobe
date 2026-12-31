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
| Wine base | 11.20 + 369 patches; DXVK 3.1.1, vkd3d-proton 3.0.1 (patched build from `scripts/build-gpu-deps.sh`), nvidia-libs 1.0.2 |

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
| AMD RDNA 1-4 (RADV) | Photoshop and Premiere work (RX 7900 XTX, #15). Premiere and Media Encoder need AMD's OpenCL driver: `rocm-opencl-runtime` on Arch, inside the Flatpak already (not tried on a Radeon yet). After Effects should work, Advanced 3D too since 0178-0179 (Neutron's AMD report). **[Testers wanted](https://github.com/le-birnes/LinDobe/issues/224)** | no CUDA; no AMF hardware encoding through Wine, exports use the processor |
| AMD Vega (RADV) | untested, should work like RDNA | |
| AMD before Vega: RX 400/500 and older (RADV) | Photoshop should work, After Effects on the processor and without Advanced 3D. **Premiere 2027 and Media Encoder 2027 can't start** | AMD's OpenCL driver for Linux leaves these cards out |
| Intel Iris Xe (ANV) | **works (tested)** | Photoshop most-used 30/30, same results as NVIDIA. Premiere renders on the GPU with OpenCL (needs Intel's OpenCL driver; patches 0128, 0178-0179 and the DXVK counter), real-click tests 7/7. After Effects 2027 offers Advanced 3D and draws it (0178-0179, from Neutron). No Quick Sync through Wine |
| Intel Arc (ANV) | untested | The same Premiere path should apply, Adobe's check accepts Arc A and B |
| Intel HD, UHD and Iris, 5th to 10th generation (ANV) | untested | Intel's current OpenCL driver leaves these chips out, so `lindobe setup` fetches the older one (24.35). Adobe wants at least 20 execution units here: HD and UHD 520, 530, 620 and 630 have 23 or 24, the smaller 510 and 610 have 12. Slow for video, but it should start. **If you have one, please tell us how it goes** |
| Hybrid Intel/AMD + NVIDIA | **works (tested)** | LinDobe enables PRIME offload automatically |

What we could check without these cards: Adobe's own graphics check accepts an RX 7900 XTX, an RX 9070 XT, a Radeon 780M and the
Steam Deck's chip by their numbers, and eleven of Intel's from Coffee Lake to Panther Lake and Arc. 599 OpenCL programs that
Premiere's check, After Effects and Photoshop 2027 gave us compile with AMD's drivers 7.2.4 and 10.2 for 19 chips, from Vega to
RDNA 4. How they run there, only a real card can tell. For Intel, 280 programs of After Effects compile for 13 generations, from
Broadwell to Panther Lake, and Premiere 2027 opens a project with Intel's older driver while that pretends to have a UHD 620.

## Community reports

Results from other people's machines. Thank you! Add yours with a
[compatibility report](../../../issues/new?template=compatibility.yml).

| Report | Distribution, how it was installed | Hardware | Desktop | Apps | Result |
|---|---|---|---|---|---|
| [#15](../../../issues/15) | CachyOS, Arch package | Ryzen 7 9800X3D, **RX 7900 XTX** | KDE Plasma, Wayland | Photoshop, Premiere | works since 0.5.5 |
| [#28](../../../issues/28) | Fedora 44, built from source | RTX 4070 | KDE Plasma, Wayland | Premiere | works well; two drawing faults were fixed afterwards (0129, 0130) |
| [#63](../../../issues/63), [#116](../../../issues/116), [#145](../../../issues/145) | Ubuntu 26.04, Flatpak | RTX 3060 Ti | KDE Plasma, Wayland, two screens | Acrobat, Creative Cloud | works since 0.7.3; one small fault is open (#145) |
| [#171](../../../issues/171) | Linux Mint 22.3 | Xeon E3-1505M v6, 16 GB, Quadro M1200 (4 GB) | Cinnamon, X11 | Creative Cloud, Photoshop, Illustrator | works with small problems; the suggestions in it are in since 0.8.0 |
| [#101](../../../issues/101) | NixOS 26.11, Flatpak | RTX 4050 Laptop | Hyprland, Wayland | Photoshop 2026, After Effects 2025 | Photoshop works, with export (0.6.8); After Effects was slow |
| [#2](../../../issues/2) | Linux Mint 22.3, built from source | i7-12700H, 16 GB, RTX 4060 Laptop | Cinnamon, X11 | Illustrator 2026 | works well (0.1.0); needs a lot of memory, set up swap if you have 16 GB |

## Tested in containers

GitHub installs the archive of every release in clean containers
of each distribution, with exactly the runtime dependencies listed in
[INSTALL.md](INSTALL.md) / [INSTALL-ARCH.md](INSTALL-ARCH.md), and runs it as a normal user.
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

The [Flatpak](INSTALL.md#the-easy-way-one-file-any-distribution) is the same file for every distribution in this table, and
it brings what it needs along. The packages and the source are for people who prefer them.

| Distribution | Ways to install | Status |
|---|---|---|
| CachyOS | Arch package, Flatpak | **tested every day**; also with a Radeon card (#15) |
| Arch Linux, EndeavourOS, Garuda | Arch package, Flatpak | used by contributors; the package is the same as on CachyOS |
| Manjaro | Flatpak, Arch package | not reported yet; Manjaro gets new libraries a few weeks after Arch, the Flatpak doesn't depend on them |
| Ubuntu 24.04+, Linux Mint 22+, Pop!_OS, Zorin OS, Debian 13 | Flatpak; prebuilt archive or source | Ubuntu 26.04 and Linux Mint 22.3 reported to work (#63, #171, #2); the archive was tested in containers (Debian 13, Ubuntu 24.04) |
| Fedora 41+, Nobara | Flatpak; prebuilt archive or source | Fedora 44 reported to work, built from source (#28); the archive was tested in a container (Fedora 42) |
| openSUSE Tumbleweed | Flatpak; prebuilt archive or source | the archive was tested in a container |
| openSUSE Leap, Debian 12, Ubuntu 22.04 | Flatpak | not reported yet; building from source there is unlikely to work without newer MinGW and Vulkan headers |
| NixOS | Flatpak | reported to work (#101); a Nix derivation would be welcome |
| Fedora Silverblue and Kinoite, Bazzite, Bluefin, SteamOS (Steam Deck, in Desktop Mode) | Flatpak | not reported yet, we'd love to hear from you: [#224](../../../issues/224) |
| Gentoo | `::snakebyte` overlay (`app-emulation/lindobe`), see [INSTALL-GENTOO.md](INSTALL-GENTOO.md); Flatpak | Photoshop 2025 starts on one machine (Intel UHD 620, KDE Plasma Wayland); other apps untested |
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
