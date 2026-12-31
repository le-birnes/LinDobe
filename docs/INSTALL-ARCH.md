# Installing LinDobe on Arch Linux

Detailed procedure for Arch Linux and Arch-based distributions (CachyOS, EndeavourOS,
Manjaro, Garuda, ArcoLinux). This is the tested route: the reference machine runs CachyOS
(see [COMPATIBILITY.md](COMPATIBILITY.md)).

There are two ways:

| Way | What it does | Time |
|---|---|---|
| ready-made package from the [releases page](https://github.com/le-birnes/LinDobe/releases/latest) | installs LinDobe as it was built and tested for the release | about 1 minute |
| `packaging/aur/lindobe` in this repository | builds Wine 11.20 and the patches on your machine | 20-60 minutes |

Both install the same files to `/opt/lindobe` and the `lindobe` command to `/usr/bin`. LinDobe isn't on the AUR yet, we
can't register there at the moment.
Your prefix and the Adobe apps live in your home folder (`~/.local/share/lindobe`), not
in the package.

## 1. Prepare the system

### 1.1 GPU driver and Vulkan

LinDobe renders through Vulkan (DXVK, vkd3d-proton), so a working Vulkan driver is
required:

| GPU | Packages | For Premiere, Media Encoder and After Effects |
|---|---|---|
| NVIDIA (GTX 900 series or newer) | `nvidia-open` (or `nvidia`, or `nvidia-open-dkms` for custom kernels) + `nvidia-utils` | nothing else, they use CUDA |
| AMD (GCN 3 or newer) | `vulkan-radeon` (Mesa RADV) | `rocm-opencl-runtime`: Radeon RX Vega (2017) or newer |
| Intel (Gen 9 / Skylake or newer) | `vulkan-intel` (Mesa ANV) | `intel-compute-runtime`: 11th generation (2020) or newer; for the 5th to 10th, `lindobe setup` fetches Intel's older driver |

Check it with `vulkaninfo --summary` (package `vulkan-tools`): your GPU must be listed.

The last column is an OpenCL driver from the card's maker. Without it, Premiere 2027 and Media Encoder 2027 don't start, and
After Effects renders on the processor. Adobe doesn't accept Mesa's OpenCL. LinDobe tells you if it's missing.

On **hybrid laptops** (Intel or AMD integrated GPU + NVIDIA), LinDobe detects the
NVIDIA driver and renders on the NVIDIA GPU (PRIME render offload). To force or disable
that, set `LINDOBE_NVIDIA_OFFLOAD=1` or `=0`.

### 1.2 Only the runtime dependencies

To install everything LinDobe needs to *run*, without installing LinDobe itself (for
example to prepare a machine, or to use a self-built runtime):

```sh
sudo pacman -S --needed desktop-file-utils fontconfig freetype2 gettext glib2 libpcap \
    libunwind libx11 libxcursor libxext libxkbcommon libxi libxrandr wayland \
    vulkan-icd-loader gnutls alsa-lib libpulse gst-plugins-base-libs winetricks curl \
    gst-plugins-good gst-plugins-bad gst-libav p7zip python-pillow
```

These are the packages LinDobe depends on, plus the recommended optional ones
(media formats and menu icons).

### 1.3 Only the build dependencies

To build the runtime yourself (`scripts/build-wine.sh` from a git checkout):

```sh
sudo pacman -S --needed base-devel git ccache mingw-w64-gcc ffmpeg libcups libgphoto2 \
    libxcomposite libxinerama libxxf86vm mesa opencl-headers opencl-icd-loader pcsclite \
    perl samba sane sdl2 unixodbc v4l-utils vulkan-headers
```

`makepkg -so` in `packaging/aur/lindobe` installs them by itself, without building anything.

## 2. Install LinDobe

Download the package, then install the file. pacman fetches the dependencies:

```sh
curl -LO https://github.com/le-birnes/LinDobe/releases/download/v0.9.5/lindobe-0.9.5-1-x86_64.pkg.tar.zst
sudo pacman -U lindobe-0.9.5-1-x86_64.pkg.tar.zst
```

(Giving pacman the web address directly fails: it then asks for a signature file, and the release doesn't have one.)

Or build it yourself:

```sh
git clone https://github.com/le-birnes/LinDobe.git
cd LinDobe/packaging/aur/lindobe && makepkg -si
```

## 3. Create your prefix

Mount your Windows partition (or copy its `Windows/Fonts` folder somewhere), then:

```sh
lindobe setup --windows-fonts /mnt/windows/Windows/Fonts
```

Without Windows fonts, run plain `lindobe setup`: it makes Segoe UI, which Adobe's interface
needs, from the open font Selawik that LinDobe includes. You can add the Windows fonts later
by running the command above.

The setup downloads DXVK 3.1.1, vkd3d-proton 3.0.1, on NVIDIA nvidia-libs 1.0.2 and on older Intel
graphics Intel's OpenCL driver (checksums verified), then installs wine-gecko, wine-mono, `d3dcompiler_47`,
`corefonts` and `tahoma` through winetricks. It takes 5-10 minutes.

## 4. Creative Cloud, sign-in, apps

```sh
# installer from https://www.adobe.com/download/creative-cloud
lindobe run ~/Downloads/Creative_Cloud_Set-Up.exe
```

1. Sign in with your Adobe account when asked.
2. If the sign-in window is blank: close it, run `lindobe fix-signin`, then `lindobe cc`.
3. In Creative Cloud, go to **Apps** and install Photoshop, Illustrator, Premiere Pro,
   Audition or Media Encoder.
4. Add them to your application menu: `lindobe launchers`.

Start apps from the menu or from a terminal:

```sh
lindobe photoshop ~/Pictures/photo.jpg
lindobe illustrator
lindobe premiere
```

Logs go to `~/.local/share/lindobe/logs/`. `lindobe off` closes everything cleanly.

## 5. Desktop notes

- **KDE Plasma (Wayland or X11)**: tested. On Wayland, Wine runs through XWayland
  (install `xorg-xwayland`, normally already present).
- **GNOME and Cinnamon**: windows, dialogs, menus and clicks are tested with their window managers.
- **Hyprland, COSMIC**: used by people who reported or contributed. **Xfce, Sway**: hardly tested, please report.
- LinDobe turns off window-manager decorations for Wine windows, because Adobe apps
  draw their own title bar. Use the app's own buttons or `Alt+F4` to close.

## 6. Updating and removing

The LinDobe window tells you about a new version and installs it when you agree. In a terminal:

```sh
lindobe update                 # downloads the new package, checks it, installs it with pacman
lindobe setup                  # only when the release notes say so
```

To remove:

```sh
lindobe off
lindobe launchers --remove
sudo pacman -Rns lindobe
rm -rf ~/.local/share/lindobe   # your prefix and the Adobe apps in it
```

## Arch-specific tips

- **CachyOS / custom kernels**: use the matching NVIDIA module package
  (`linux-cachyos-nvidia-open` or `nvidia-open-dkms`).
- **ntsync**: Wine 11 uses `/dev/ntsync` when the kernel module is loaded
  (`sudo modprobe ntsync`; Arch's `ntsync-autoload` package loads it at boot). It is
  optional.
- **Multilib is not needed**: LinDobe is built in Wine's new WoW64 mode, so 32-bit parts
  run without 32-bit Linux libraries.
