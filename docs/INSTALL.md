# Installing LinDobe

## The easy way: one file (any distribution)

1. Download **CCINSTALLER.flatpak** from the [releases page](https://github.com/le-birnes/LinDobe/releases) (the newest is at the top).
2. Double-click it. Your app store opens (GNOME Software, KDE Discover, Mint's Software Manager): click **Install**.
3. Click **Open** (or find **LinDobe** in your app menu). Everything else happens by itself: it checks your
   computer, sets up, downloads Adobe's Creative Cloud installer from adobe.com and starts it. It ends at Adobe's
   sign-in. Sign in, then install your apps from Creative Cloud; they appear in the LinDobe window.

You need an Adobe Creative Cloud subscription and about 25 GB of free space. LinDobe contains no Adobe software
and is not affiliated with Adobe.

If double-clicking does nothing, your system has no Flatpak yet (Ubuntu ships without it). Install it once:

```sh
sudo apt install flatpak gnome-software-plugin-flatpak    # Ubuntu, Debian
```

or install LinDobe from a terminal on any distribution that has Flatpak:

```sh
flatpak install --user ~/Downloads/CCINSTALLER.flatpak
```

The rest of this page is for people who prefer a native package or want to build LinDobe themselves.


This guide is for any Linux distribution. On Arch Linux or an Arch-based distribution
(CachyOS, EndeavourOS, Manjaro, Garuda), there is a ready-made package:
[INSTALL-ARCH.md](INSTALL-ARCH.md). On Gentoo, use the Portage packages:
[INSTALL-GENTOO.md](INSTALL-GENTOO.md).

You need:

- a 64-bit x86 PC with a **Vulkan-capable GPU and driver** (NVIDIA proprietary driver,
  or Mesa RADV / ANV for AMD / Intel), see [COMPATIBILITY.md](COMPATIBILITY.md). For Premiere and Media Encoder on AMD
  and Intel also the maker's OpenCL driver; the Flatpak has both inside ([more](TROUBLESHOOTING.md#media));
- an **Adobe Creative Cloud subscription** (LinDobe contains no Adobe software);
- about **25 GB** of free disk space (Wine build ~8 GB, each Adobe app 3-10 GB);
- for the best results, **fonts from your own Windows installation** (a Windows
  partition, or a copy of `C:\Windows\Fonts`). Adobe's interface uses Segoe UI, and
  Photoshop freezes without it. That font is Microsoft's and cannot be redistributed, so
  without your own copy setup makes a stand-in from Selawik, Microsoft's open font with the
  same measurements, which LinDobe includes.

Nothing is installed system-wide. The Wine build, the downloads and the Windows prefix all
live in `~/.local/share/lindobe` (change it with the `LINDOBE_HOME` variable).

## 1. Install the build tools

The build needs the usual Wine build dependencies, a MinGW cross-compiler, git and
winetricks. The commands below are the standard ones for each family. **Only the Arch
route has been tested so far**; please report how these go.

**Debian 13 / Ubuntu 24.04 or newer** (enable "source code" repositories first):
```sh
sudo apt build-dep wine
sudo apt install git ccache mingw-w64 winetricks curl zstd xz-utils \
     gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-libav
```

**Fedora 41 or newer:**
```sh
sudo dnf builddep wine
sudo dnf install git ccache mingw64-gcc mingw32-gcc winetricks curl zstd \
     gstreamer1-plugins-good gstreamer1-plugins-bad-free
```

**openSUSE Tumbleweed:**
```sh
sudo zypper source-install --build-deps-only wine
sudo zypper install git ccache mingw64-cross-gcc mingw32-cross-gcc winetricks curl zstd \
     gstreamer-plugins-good gstreamer-plugins-bad
```

### Runtime dependencies only

If you use a prebuilt runtime (see "Prebuilt runtime" below) you only need what LinDobe
needs to *run*:

```sh
# Debian 13: winetricks is in the "contrib" section; enable it first:
sudo sed -i 's/^Components: main$/Components: main contrib/' /etc/apt/sources.list.d/debian.sources
sudo apt update
# Debian / Ubuntu (Ubuntu has winetricks in "universe", enabled by default)
sudo apt install winetricks curl zstd libvulkan1 libgnutls30 libpulse0 libasound2t64 \
     gstreamer1.0-plugins-base gstreamer1.0-plugins-good gstreamer1.0-plugins-bad \
     gstreamer1.0-libav libfreetype6 libfontconfig1 libunwind8 libxkbcommon0 p7zip-full python3-pil
# Fedora
sudo dnf install winetricks curl zstd vulkan-loader gnutls pulseaudio-libs alsa-lib \
     gstreamer1-plugins-base gstreamer1-plugins-good gstreamer1-plugins-bad-free \
     freetype fontconfig libunwind libxkbcommon p7zip python3-pillow
# openSUSE Tumbleweed
sudo zypper install winetricks curl zstd libvulkan1 libgnutls30 libpulse0 libasound2 \
     gstreamer-plugins-base gstreamer-plugins-good gstreamer-plugins-bad \
     libfreetype6 fontconfig libunwind8 libxkbcommon0 7zip python313-Pillow
# Arch: see INSTALL-ARCH.md, section 1.2
```

These lines are checked automatically in clean containers (`tests/distro/check.sh`), see
[COMPATIBILITY.md](COMPATIBILITY.md#tested-in-containers).

### Prebuilt runtime (experimental outside Arch)

Each release has `lindobe-<version>-x86_64.tar.zst`, built on Arch Linux. It contains
`/opt/lindobe` (the Wine runtime plus the scripts). On other distributions with a
recent glibc it may work:

```sh
sudo tar -C / -xf lindobe-0.9.7-x86_64.tar.zst   # from the latest release
sudo ln -sf /opt/lindobe/bin/lindobe /usr/local/bin/lindobe
```

This has been tested on Debian 13, Ubuntu 24.04, Fedora 42 and openSUSE Tumbleweed: Wine
starts, creates a prefix and runs 64-bit and 32-bit programs. One known limit: the build
links Wine's FFmpeg media decoder (`winedmo`) against Arch's current FFmpeg (libavcodec 63),
which those distributions do not ship yet, so video import uses Wine's GStreamer path instead. For video
work outside Arch, building from source (below) is the better choice.

If `lindobe setup` fails with missing-library or glibc errors, build from source instead.

## 2. Get LinDobe and build it

```sh
git clone https://github.com/le-birnes/LinDobe.git
cd LinDobe
scripts/build-wine.sh          # 20-60 minutes the first time
```

If GitHub is unreachable, the same repository is mirrored at `https://ferrarivoz.com/git/AdobeWine.git`.

The script downloads Wine 11.20, applies the patches in `patches/` and installs the
result into `~/.local/share/lindobe/runtime`. Later runs are much faster when
`ccache` is installed.

Put the `lindobe` command on your PATH:

```sh
mkdir -p ~/.local/bin && ln -sf "$PWD/bin/lindobe" ~/.local/bin/lindobe
```

## 3. Create the prefix

```sh
lindobe setup --windows-fonts /mnt/windows/Windows/Fonts
```

This downloads DXVK, vkd3d-proton, (on NVIDIA) nvidia-libs and (on Intel graphics of the 5th to
10th generation) Intel's older OpenCL driver, checks their checksums,
installs wine-gecko, wine-mono, Microsoft's shader compiler and the core fonts through
winetricks, and applies the settings the Adobe apps need. Leave out `--windows-fonts` if
you have no Windows fonts at hand; setup then makes Segoe UI from Selawik, which
LinDobe includes, and you can run the command again later with your Windows fonts.

## 4. Install Creative Cloud and sign in

Download the Creative Cloud installer from Adobe
(<https://www.adobe.com/download/creative-cloud>), then:

```sh
lindobe run ~/Downloads/Creative_Cloud_Set-Up.exe
```

The web installer works since 0.2.0. If its window still stays white for you, use Adobe's
Creative Cloud offline installer instead, and please tell us (see [TROUBLESHOOTING.md](TROUBLESHOOTING.md#installation-and-sign-in)).

Sign in with your Adobe account when the installer asks. If the sign-in window stays
blank or white, close it and run:

```sh
lindobe fix-signin
lindobe cc
```

`fix-signin` makes Adobe's sign-in library use its Internet Explorer-based window instead
of the Chromium-based one, which does not draw under Wine. It does not change anything
about your account or licence.

## 5. Install and start the apps

In the Creative Cloud window, open **Apps** and install the apps you want (Photoshop,
Illustrator, Premiere Pro, Audition, Media Encoder). Then:

```sh
lindobe launchers        # adds them to your desktop's application menu
lindobe photoshop        # or illustrator, premiere, audition, encoder, cc
```

`lindobe launchers` also registers native project and session
[file associations](FILE-ASSOCIATIONS.md), preserving your default-application preferences.
[Plug-in packages](PLUGINS.md) (`.ccx`, `.zxp`) open with a double-click, too, or with `lindobe plugin FILE`.

To close everything cleanly (the apps may ask to save): `lindobe off`.

## Updating LinDobe

Since 0.8, LinDobe looks for a new release once a day and offers it at the top of its window: **Update…**
shows what is new, then closes the Adobe apps, downloads the release, checks it and installs it the way LinDobe
was installed (the Flatpak, the Arch package or the tarball in /opt/lindobe; the last two ask for your password).
In a terminal the same is `lindobe update` (`flatpak run --command=lindobe io.github.le_birnes.LinDobe update` for the
Flatpak). `LINDOBE_UPDATE_CHECK=0` turns the daily check off.

A git checkout is updated by hand:

```sh
cd LinDobe && git pull && scripts/build-wine.sh
```

Your prefix and installed apps stay as they are. Run `lindobe setup` again if the release
notes say so.

## Coming from LinDobe 0.6 or earlier

LinDobe 0.7 renamed what still said AdobeWine. Your prefix, your installed Adobe apps and your sign-in stay;
nothing has to be set up again.

- The command is now `lindobe`. `adobewine` still works.
- Your data moves from `~/.local/share/adobewine` to `~/.local/share/lindobe` the first time LinDobe 0.7 runs.
  That is a rename on the same disk, so it takes no time, and a link is left at the old place.
- Settings: `LINDOBE_HOME`, `LINDOBE_NVIDIA_OFFLOAD` and the other `LINDOBE_*` variables replace the
  `ADOBEWINE_*` ones, which are still read. `~/.config/adobewine/config` is still read until you make
  `~/.config/lindobe/config`.
- Menu entries are written again under the new names when you next open an app.
- **Arch package:** `lindobe` replaces `adobewine` (and `lindobe-bin` replaces `adobewine-bin`):
  `sudo pacman -U lindobe-0.9.7-1-x86_64.pkg.tar.zst` asks "Remove adobewine?": answer `y`.
- **Prebuilt tarball:** it now unpacks to `/opt/lindobe`. Remove the old one with `sudo rm -rf /opt/adobewine`,
  and point your link at the new launcher:
  `sudo ln -sf /opt/lindobe/bin/lindobe /usr/local/bin/lindobe`.
- **Flatpak:** the app ID is now `io.github.le_birnes.LinDobe`. Install the new CCINSTALLER.flatpak as
  usual. It uses the old app's data where it is, so it starts signed in with your apps installed. Then remove
  the old app and **keep its data**, because the new app uses it:
  `flatpak uninstall --user io.github.le_birnes.AdobeWine` (do not add `--delete-data`; in an app store, do not
  tick "delete data"). Optional, if you want the data under the new name: with both apps closed,
  `mv ~/.var/app/io.github.le_birnes.AdobeWine ~/.var/app/io.github.le_birnes.LinDobe` before you first open
  the new app.
  Permissions you changed with `flatpak override` stay with the old ID. See them with
  `flatpak override --user --show io.github.le_birnes.AdobeWine` and repeat them for
  `io.github.le_birnes.LinDobe` (for example `flatpak override --user --nofilesystem=home io.github.le_birnes.LinDobe`).

## Uninstalling

```sh
lindobe off
lindobe launchers --remove
rm -rf ~/.local/share/lindobe     # removes the prefix, including the installed Adobe apps
rm -f ~/.local/share/adobewine    # the link left by the move from 0.6, if you had it
rm ~/.local/bin/lindobe
```
