#!/usr/bin/env bash
# Create or refresh the LinDobe prefix. Safe to run again.
# Usage: scripts/setup-prefix.sh [--windows-fonts DIR] [--dpi N]
#   --windows-fonts DIR   copy fonts from your own Windows installation (its C:\Windows\Fonts
#                         folder, e.g. a mounted Windows partition). Strongly recommended:
#                         without them, setup makes Segoe UI, which Adobe's UI needs, from Selawik.
#   --dpi N               UI scaling for the Adobe apps in DPI (96 = 100%, 144 = 150%, 192 = 200%), kept
#                         as chosen. Default (or --dpi auto): your desktop's scale (Xft.dpi), followed at
#                         every app start when you change it; 96 when it cannot be read.
set -euo pipefail
source "$(cd "$(dirname "$0")/.." && pwd)/bin/env.sh"
source "$LINDOBE_SRC/bin/desktop-dpi.sh"
source "$LINDOBE_SRC/bin/drives.sh"
source "$LINDOBE_SRC/bin/theme.sh"
source "$LINDOBE_SRC/bin/files.sh"
source "$LINDOBE_SRC/bin/pureraw.sh"
source "$LINDOBE_SRC/bin/fonts.sh"
# One setup at a time: two at once (a double start in the hub) download into the same files and break each other.
# flock -o keeps the lock out of the programs setup starts, so a wineserver left running does not hold it.
if [ -z "${LINDOBE_SETUP_LOCKED:-}" ] && command -v flock >/dev/null; then
  mkdir -p "$LINDOBE_HOME"; export LINDOBE_SETUP_LOCKED=1
  flock -n "$LINDOBE_HOME/.setup.lock" true || echo "Another LinDobe setup is running; waiting for it to finish"
  exec flock -o "$LINDOBE_HOME/.setup.lock" "$0" "$@"
fi
WINFONTS=""
DPI=""
while [ $# -gt 0 ]; do
  case "$1" in
    --windows-fonts) WINFONTS="$2"; shift 2 ;;
    --dpi) DPI="$2"; shift 2 ;;
    *) echo "unknown option $1" >&2; exit 1 ;;
  esac
done
[ -x "$LINDOBE_RUNTIME/bin/wine" ] || { echo "no LinDobe runtime: install the lindobe package or run scripts/build-wine.sh" >&2; exit 1; }
for t in winetricks cabextract; do command -v $t >/dev/null || { echo "$t is required (install it from your distribution)" >&2; exit 1; }; done
DEPS="$LINDOBE_HOME/deps"
ls -d "$DEPS"/dxvk-*/ >/dev/null 2>&1 || "$LINDOBE_SRC/scripts/fetch-deps.sh"
SYS="$WINEPREFIX/drive_c/windows/system32"
SYS32="$WINEPREFIX/drive_c/windows/syswow64"

# Browser engine (wine-gecko) and .NET replacement (wine-mono): the Creative Cloud
# installer's pages stay on "Loading..." without gecko. They are downloaded before the first boot
# and put where Wine looks for them (~/.cache/wine), so wineboot installs and registers them
# silently instead of asking in a dialog.
SHARE="$LINDOBE_HOME/cache"
WINECACHE="${XDG_CACHE_HOME:-$HOME/.cache}/wine"
mkdir -p "$SHARE/gecko" "$SHARE/mono" "$WINECACHE"
get() {  # get <file> <url> <sha256>: a download cut short is fetched again instead of kept
  [ -f "$1" ] && echo "$3  $1" | sha256sum -c --quiet 2>/dev/null && return
  curl -fsSL --retry 3 -o "$1.part.$$" "$2" && echo "$3  $1.part.$$" | sha256sum -c --quiet && mv "$1.part.$$" "$1"
}
get "$SHARE/gecko/wine-gecko-2.47.4-x86.msi" https://dl.winehq.org/wine/wine-gecko/2.47.4/wine-gecko-2.47.4-x86.msi \
    26cecc47706b091908f7f814bddb074c61beb8063318e9efc5a7f789857793d6
get "$SHARE/gecko/wine-gecko-2.47.4-x86_64.msi" https://dl.winehq.org/wine/wine-gecko/2.47.4/wine-gecko-2.47.4-x86_64.msi \
    e590b7d988a32d6aa4cf1d8aa3aa3d33766fdd4cf4c89c2dcc2095ecb28d066f
get "$SHARE/mono/wine-mono-11.3.0-x86.msi" https://dl.winehq.org/wine/wine-mono/11.3.0/wine-mono-11.3.0-x86.msi \
    df2dfc1665c2511882e7cabd56eafd0c0a3d94e5a7e86f969277f6c189d418d3
# -sfn: a link left from an earlier LINDOBE_HOME points nowhere, so -e is false but the name is taken (#177)
for f in "$SHARE"/gecko/*.msi "$SHARE"/mono/*.msi; do [ -e "$WINECACHE/${f##*/}" ] || ln -sfn "$f" "$WINECACHE/${f##*/}"; done

# New installations get the new look of dialogs and menus and the desktop's file manager; existing ones keep theirs until
# `lindobe theme` (bin/theme.sh) and `lindobe files` (bin/files.sh).
# Written before the first boot, so a setup that was interrupted still counts as new.
[ -f "$WINEPREFIX/system.reg" ] || { mkdir -p "$WINEPREFIX"; echo auto > "$WINEPREFIX/.lindobe-theme"; touch "$WINEPREFIX/.lindobe-files-new"; wineboot -i; }
wineserver -w
# Older prefixes, or a first boot that could not install them: install them directly.
[ -d "$SYS/gecko/2.47.4" ] || { wine msiexec /i "$SHARE/gecko/wine-gecko-2.47.4-x86_64.msi" /qn; wine msiexec /i "$SHARE/gecko/wine-gecko-2.47.4-x86.msi" /qn; }
# Not where Microsoft's own .NET Framework is installed (docs/OWN-TOOLS.md): winetricks removes Mono for it.
[ -d "$WINEPREFIX/drive_c/windows/mono" ] || [ -f "$WINEPREFIX/drive_c/windows/Microsoft.NET/Framework/v4.0.30319/clr.dll" ] ||
  wine msiexec /i "$SHARE/mono/wine-mono-11.3.0-x86.msi" /qn
# Windows Installer keeps a copy of every package it installed (windows/Installer), byte for byte the downloads
# above: hardlinked instead of stored twice (184 MB). It only reads them, for repair and uninstall.
for c in "$WINEPREFIX"/drive_c/windows/Installer/*.msi; do
  for f in "$SHARE"/gecko/*.msi "$SHARE"/mono/*.msi; do
    [ "$c" -ef "$f" ] || { [ "$(stat -c %s "$c")" = "$(stat -c %s "$f")" ] && cmp -s "$c" "$f" && ln -f "$f" "$c"; } || true
  done
done

# Microsoft's shader compiler (Audition compiles HLSL at run time) and the core fonts
# (the Creative Cloud renderer crashes without real Windows fonts).
[ -f "$WINEPREFIX/.adobewine-d3dcompiler" ] || { winetricks -q d3dcompiler_47 && touch "$WINEPREFIX/.adobewine-d3dcompiler"; }
# Core fonts and Tahoma (CEF crashes without them): the files, URLs, checksums and cache of `winetricks corefonts
# tahoma`, unpacked here in 2 s instead of its 45 s (it starts Wine once per font); register-fonts.sh below
# registers them.
if [ ! -f "$WINEPREFIX/drive_c/windows/Fonts/arial.ttf" ]; then
  wtc="${XDG_CACHE_HOME:-$HOME/.cache}/winetricks"; t="$(mktemp -d)"
  while read -r dir url sum; do
    mkdir -p "$wtc/$dir"; get "$wtc/$dir/${url##*/}" "$url" "$sum"
    cabextract -q -L -d "$t" "$wtc/$dir/${url##*/}"
  done <<'EOF'
corefonts https://github.com/pushcx/corefonts/raw/master/andale32.exe 0524fe42951adc3a7eb870e32f0920313c71f170c859b5f770d82b4ee111e970
corefonts https://github.com/pushcx/corefonts/raw/master/arial32.exe 85297a4d146e9c87ac6f74822734bdee5f4b2a722d7eaa584b7f2cbf76f478f6
corefonts https://github.com/pushcx/corefonts/raw/master/arialb32.exe a425f0ffb6a1a5ede5b979ed6177f4f4f4fdef6ae7c302a7b7720ef332fec0a8
corefonts https://github.com/pushcx/corefonts/raw/master/comic32.exe 9c6df3feefde26d4e41d4a4fe5db2a89f9123a772594d7f59afd062625cd204e
corefonts https://github.com/pushcx/corefonts/raw/master/courie32.exe bb511d861655dde879ae552eb86b134d6fae67cb58502e6ff73ec5d9151f3384
corefonts https://github.com/pushcx/corefonts/raw/master/georgi32.exe 2c2c7dcda6606ea5cf08918fb7cd3f3359e9e84338dc690013f20cd42e930301
corefonts https://github.com/pushcx/corefonts/raw/master/impact32.exe 6061ef3b7401d9642f5dfdb5f2b376aa14663f6275e60a51207ad4facf2fccfb
corefonts https://github.com/pushcx/corefonts/raw/master/times32.exe db56595ec6ef5d3de5c24994f001f03b2a13e37cee27bc25c58f6f43e8f807ab
corefonts https://github.com/pushcx/corefonts/raw/master/trebuc32.exe 5a690d9bb8510be1b8b4fe49f1f2319651fe51bbe54775ddddd8ef0bd07fdac9
corefonts https://github.com/pushcx/corefonts/raw/master/verdan32.exe c1cb61255e363166794e47664e2f21af8e3a26cb6346eb8d2ae2fa85dd5aad96
corefonts https://github.com/pushcx/corefonts/raw/master/webdin32.exe 64595b5abc1080fba8610c5c34fab5863408e806aafe84653ca8575bed17d75a
tahoma https://downloads.sourceforge.net/corefonts/OldFiles/IELPKTH.CAB c1be3fb8f0042570be76ec6daa03a99142c88367c1bc810240b85827c715961a
EOF
  cp "$t"/*.ttf "$WINEPREFIX/drive_c/windows/Fonts/"; rm -rf "$t"
fi
# WinRT classes added by the patches (0031 ToastNotificationManager) need registering.
wine regsvr32 /s windows.ui.dll

override() { wine reg add 'HKCU\Software\Wine\DllOverrides' /v "$1" /d native,builtin /f >/dev/null; }
# DXVK: Direct3D 8-11 -> Vulkan
for d in d3d8 d3d9 d3d10core d3d11 dxgi; do
  cp "$DEPS"/dxvk-*/x64/$d.dll "$SYS/"; cp "$DEPS"/dxvk-*/x32/$d.dll "$SYS32/"; override $d
done
# vkd3d-proton: Direct3D 12 -> Vulkan, behind a small shim that retries
# D3D_FEATURE_LEVEL_1_0_CORE device creation at 11_0 (Adobe's AI features use core devices).
for d in d3d12 d3d12core; do
  cp "$DEPS"/vkd3d-proton-*/x64/$d.dll "$SYS/"; cp "$DEPS"/vkd3d-proton-*/x86/$d.dll "$SYS32/"; override $d
done
# After Effects' composition viewers: vkd3d-proton with shared buffers exportable and the CUDA bridge with
# D3D11 interop (patches-deps), when built with scripts/build-gpu-deps.sh.
GPU="$DEPS/adobewine-gpu/x64"
[ -f "$GPU/d3d12core.dll" ] || GPU="$LINDOBE_SRC/lib/adobewine-gpu/x64"      # built by the package
[ -f "$GPU/d3d12core.dll" ] && cp "$GPU/d3d12core.dll" "$SYS/"
[ -f "$GPU/d3d11.dll" ] && cp "$GPU/d3d11.dll" "$SYS/"          # DXVK with Intel's device information counter
if [ -f "$LINDOBE_SRC/lib/d3d12.dll" ]; then
  mv "$SYS/d3d12.dll" "$SYS/d3d12_vkd3d.dll"; cp "$LINDOBE_SRC/lib/d3d12.dll" "$SYS/d3d12.dll"
elif command -v x86_64-w64-mingw32-gcc >/dev/null; then
  mv "$SYS/d3d12.dll" "$SYS/d3d12_vkd3d.dll"
  x86_64-w64-mingw32-gcc -O2 -shared -o "$SYS/d3d12.dll" "$LINDOBE_SRC/shims/d3d12/d3d12shim.c" \
      "$LINDOBE_SRC/shims/d3d12/d3d12.def" -Wl,--enable-stdcall-fixup
else
  echo "note: no MinGW compiler, skipping the d3d12 shim (Adobe AI features may be unavailable)" >&2
fi
# Photoshop's GPU check (sniffer.exe) wants a Direct3D 12 device at feature level 12_0 and
# reports no GPU at all without one; Camera Raw wants 12_1 on Intel GPUs. vkd3d-proton
# offers 12_0 only with Vulkan sparse residency, which some drivers lack although the Windows
# driver for the same GPU offers 12_x (e.g. Mesa on Gen9 Intel graphics). Such GPUs get
# VKD3D_FEATURE_LEVEL in the prefix's environment: 12_1 when they have the rest of 12_1
# (ROVs, conservative rasterization), as on Windows, else 12_0. Other GPUs get nothing, as
# the override would cap them.
ENVKEY='HKCU\Environment'
wine reg delete "$ENVKEY" /v VKD3D_FEATURE_LEVEL /f >/dev/null 2>&1 || true
FL="$LINDOBE_SRC/lib/d3d12fl.exe"
[ -f "$FL" ] || FL="$LINDOBE_HOME/d3d12fl.exe"
if [ ! -f "$FL" ] && command -v x86_64-w64-mingw32-gcc >/dev/null; then
  x86_64-w64-mingw32-gcc -O2 -o "$FL" "$LINDOBE_SRC/tools/d3d12fl/d3d12fl.c"
fi
if [ -f "$FL" ]; then
  levels="$(env -u VKD3D_FEATURE_LEVEL wine "$FL" 2>/dev/null | tr -d '\r')" && rc=0 || rc=$?
  if [ "$rc" = 2 ]; then
    wine reg add "$ENVKEY" /v VKD3D_FEATURE_LEVEL /d "${levels##* }" /f >/dev/null
    echo "note: this GPU offers Direct3D 12 feature level ${levels%% *} only; reporting ${levels##* } so Photoshop and Camera Raw use it." >&2
  fi
fi
# NVIDIA only: CUDA / NVENC / NVAPI / NVML bridges to the Linux driver.
if [ -e /proc/driver/nvidia/version ]; then
  "$(ls -d "$DEPS"/nvidia-libs-*/ | head -1)/setup_nvlibs.sh" install
  [ -f "$GPU/nvcuda.dll" ] && cp --remove-destination "$GPU/nvcuda.dll" "$SYS/nvcuda.dll"
fi

# Windows version: 11 (build 26100, patch 0018) for everything; Photoshop 27 divides by
# zero at launch on that build, so Photoshop alone reports Windows 10.
wine winecfg /v win11 >/dev/null 2>&1
wine reg add 'HKCU\Software\Wine\AppDefaults\Photoshop.exe' /v Version /d win10 /f >/dev/null
# Acrobat's Protected Mode runs it in an AppContainer sandbox Wine does not have ("AppContainer Incompatibility"
# at start); Acrobat's own Preferences > Security (Enhanced) setting, off
for v in bProtectedMode bEnableProtectedModeAppContainer; do
    wine reg add 'HKCU\Software\Adobe\Adobe Acrobat\DC\Privileged' /v "$v" /t REG_DWORD /d 0 /f >/dev/null
done
# WebView2 (the Home screens) presents through a DirectComposition swapchain; only Wine's
# own dxgi has composition swapchains (patches 0050, 0051), DXVK does not.
wine reg add 'HKCU\Software\Wine\AppDefaults\msedgewebview2.exe\DllOverrides' /v dxgi /d builtin /f >/dev/null
wine reg add 'HKCU\Software\Wine\AppDefaults\msedgewebview2.exe\DllOverrides' /v d3d11 /d builtin /f >/dev/null
# Product Manager's JUCE interface also needs composition swapchains, with Wine's Vulkan renderer.
for dll in dxgi d3d11 d3d10core; do
  wine reg add 'HKCU\Software\Wine\AppDefaults\ProductManager.exe\DllOverrides' /v "$dll" /d builtin /f >/dev/null
done
wine reg add 'HKCU\Software\Wine\AppDefaults\ProductManager.exe\Direct3D' /v renderer /d vulkan /f >/dev/null
# InDesign's scripting type library: before patch 0088 Wine could not save it, but InDesign had registered it, and it
# rebuilds the file only when the registration is gone. A registration whose file is missing is removed here, so
# InDesign writes the library on its next start and can be scripted over COM (DoScript).
for tl in '{D95F7B72-4717-4D59-804E-31D7026366F9}' '{268860D4-B7CB-4DEF-A5D6-F7F9F9261D11}'; do
    f=$(wine reg query "HKCR\\TypeLib\\$tl\\1.0\\0\\win32" /ve 2>/dev/null | sed -n 's/.*REG_SZ[[:space:]]*//p' | tr -d '\r') || true  # not registered (fresh prefix): pipefail would end setup here
    [ -n "$f" ] && [ ! -f "$(winepath -u "$f" 2>/dev/null)" ] && wine reg delete "HKCR\\TypeLib\\$tl" /f >/dev/null 2>&1
done
# X11 driver (through XWayland on Wayland desktops), and no window-manager decorations:
# Adobe apps start maximised and a title bar would force a resize that leaves panels undrawn.
# A user who turned on Wine's own Wayland driver (opt-in since 0.6.9, see docs/COMPATIBILITY.md) keeps it.
gfx=$(wine reg query 'HKCU\Software\Wine\Drivers' /v Graphics 2>/dev/null | sed -n 's/.*REG_SZ[[:space:]]*//p' | tr -d '\r') || true  # not set yet (fresh prefix): pipefail would end setup here
if [ "$gfx" = wayland ]; then
    echo "Display: keeping Wine's Wayland driver (your choice; set it back with /d x11, see docs/COMPATIBILITY.md)"
else
    wine reg add 'HKCU\Software\Wine\Drivers' /v Graphics /d x11 /f >/dev/null
fi
wine reg add 'HKCU\Software\Wine\X11 Driver' /v Decorated /d N /f >/dev/null
# Light or dark colours for title bars, menus, dialogs and controls, as the desktop's setting (bin/theme.sh). The theme
# images follow them (patch 0304), and so does what Lightroom computes itself (patch 0306). The dark dialog colours have
# 2 more blue than red and green on purpose: 0306 tells Lightroom's dialogs from its main window by that.
aw_follow_theme setup
aw_files_new_installation
aw_pureraw_settings
wine reg add 'HKCU\Software\Wine\WineDbg' /v ShowCrashDialog /t REG_DWORD /d 0 /f >/dev/null
# HiDPI: Wine draws at 96 DPI unless told otherwise, so on a 2x or 1.5x desktop Adobe's UI is tiny.
# A scale chosen with --dpi N stays; otherwise each app start follows the desktop's (bin/lindobe, .lindobe-dpi).
[ "$DPI" = auto ] && DPI=""
DPI_MODE=fixed
[ -n "$DPI" ] || { DPI_MODE=auto; DPI=$(aw_desktop_dpi) || true; }
case "$DPI" in ''|*[!0-9]*) DPI=96 ;; esac
[ "$DPI" -lt 96 ] && DPI=96; [ "$DPI" -gt 288 ] && DPI=288
aw_set_prefix_dpi "$DPI"
echo "$DPI_MODE" > "$WINEPREFIX/.lindobe-dpi"
if [ $DPI_MODE = auto ]; then
  echo "UI scaling: $DPI DPI ($(( DPI * 100 / 96 ))%), following your desktop. Fix a scale with: lindobe setup --dpi N"
else
  echo "UI scaling: $DPI DPI ($(( DPI * 100 / 96 ))%), kept as chosen. Follow the desktop again with: lindobe setup --dpi auto"
fi
# Adobe apps lay out some dialogs wrongly at scales between the 50% steps (also on Windows): at 125% or 140%,
# After Effects cuts the last line off its alerts. 100%, 150% and 200% are fine.
if [ $(( DPI % 48 )) -ne 0 ]; then
    lo=$(( DPI / 48 * 48 )); [ "$lo" -lt 96 ] && lo=96
    echo "  Note: $DPI is between the 50% steps. Adobe dialogs can cut off their last line of text at such scales;"
    echo "  if you see that, use lindobe setup --dpi $lo or --dpi $(( lo + 48 ))."
fi

# Fonts from your own Windows installation (Segoe UI and friends).
if [ -n "$WINFONTS" ]; then
  [ -d "$WINFONTS" ] || { echo "not a folder: $WINFONTS" >&2; exit 1; }
  aw_copy_windows_fonts "$WINFONTS"
fi
if [ -z "$(aw_font_file "$WINEPREFIX/drive_c/windows/Fonts" segoeui.ttf)" ]; then
  if aw_make_segoe_ui; then
    echo "note: no Segoe UI from Windows; it was made from Selawik, which LinDobe brings along." >&2
  else
    echo "WARNING: the font Segoe UI is missing, and Photoshop freezes without it. Install python3 and run setup" >&2
    echo "         again, or run: lindobe setup --windows-fonts <your Windows Fonts folder>" >&2
  fi
fi
"$LINDOBE_SRC/scripts/register-fonts.sh"
# LINDOBE_LINK_DLLS=1 (the Flatpak sets it): Wine's own DLLs in system32/syswow64 become links to the runtime
# instead of copies, as Proton does (about 1.8 GB less per prefix). Only files identical to the runtime's are
# linked, so DXVK, vkd3d-proton, nvidia-libs and winetricks' native DLLs stay real files. Meant for a runtime
# nobody writes to (the Flatpak's /app); after a runtime update the links simply point at the new files.
# Only then: Wine's prefix update writes through the links, and into a writable runtime it overwrote or deleted about
# 1300 files.
if [ "${LINDOBE_LINK_DLLS:-0}" = 1 ] && [ ! -w "$LINDOBE_RUNTIME/lib/wine" ]; then
  wineserver -w
  n=0
  for pair in "system32:x86_64-windows" "syswow64:i386-windows"; do
    dst="$WINEPREFIX/drive_c/windows/${pair%%:*}" src="$LINDOBE_RUNTIME/lib/wine/${pair##*:}"
    for f in "$src"/*; do
      t="$dst/${f##*/}"
      # Microsoft's VC++ redistributable replaces these. A link into read-only /app makes it fail (error 1603),
      # which leaves no MFC and Lightroom cannot start. Keep real files, and repair prefixes linked before 0.5.2.
      case "${f##*/}" in
        concrt140.dll|msvcp140*.dll|ucrtbase.dll|vcamp140.dll|vccorlib140.dll|vcomp140.dll|vcruntime140*.dll)
          [ -L "$t" ] && rm "$t" && cp "$f" "$t"
          continue ;;
      esac
      [ -f "$t" ] && [ ! -L "$t" ] && cmp -s "$f" "$t" && ln -sf "$f" "$t" && n=$((n + 1))
    done
  done
  echo "linked $n Wine DLLs into the prefix instead of copies"
fi
# Disks mounted under /media, /run/media, /mnt as D:, E:, ... (#171; `lindobe drives off` to stop)
aw_map_drives
wineserver -w
echo "prefix ready: $WINEPREFIX ($(wine --version))"
echo "logs: $LINDOBE_HOME/logs"
