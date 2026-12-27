# shellcheck shell=bash
# LinDobe environment. Source this file; it never touches a system-wide Wine.
#   LINDOBE_HOME     where the runtime, dependencies and prefix live
#                    (default: ${XDG_DATA_HOME:-~/.local/share}/lindobe)
#   WINEPREFIX       the Windows prefix (default: $LINDOBE_HOME/prefix)
# The ADOBEWINE_* names of LinDobe 0.6 and earlier are still read.
# Path of this file: BASH_SOURCE in bash, %x in zsh (eval keeps bash from parsing zsh syntax).
if [ -n "${BASH_SOURCE[0]:-}" ]; then _aw_env="${BASH_SOURCE[0]}"
elif [ -n "${ZSH_VERSION:-}" ]; then eval '_aw_env="${(%):-%x}"'
else _aw_env="$0"; fi
LINDOBE_SRC="$(cd "$(dirname "$_aw_env")/.." && pwd)"; unset _aw_env
# LinDobe 0.6 and earlier: ADOBEWINE_* variables (in shell profiles, menu entries, scripts) still count.
for _aw_v in $(env | sed -n 's/^\(ADOBEWINE_[A-Z0-9_]*\)=.*/\1/p'); do
  [ -n "$(eval "echo \"\${LINDOBE_${_aw_v#ADOBEWINE_}+set}\"")" ] || eval "export LINDOBE_${_aw_v#ADOBEWINE_}=\"\$$_aw_v\""
done; unset _aw_v
if [ -z "${LINDOBE_HOME:-}" ]; then
  _aw_base="${XDG_DATA_HOME:-$HOME/.local/share}"
  LINDOBE_HOME="$_aw_base/lindobe"
  # Data of 0.6 and earlier (~/.local/share/adobewine): moved, which is instant on the same disk and keeps the
  # Adobe install and sign-in, and a link left behind for anything that still has the old path.
  if [ ! -e "$LINDOBE_HOME" ] && [ -d "$_aw_base/adobewine" ] && [ ! -L "$_aw_base/adobewine" ]; then
    if mv -T "$_aw_base/adobewine" "$LINDOBE_HOME" 2>/dev/null; then ln -s lindobe "$_aw_base/adobewine" 2>/dev/null
    else LINDOBE_HOME="$_aw_base/adobewine"; fi
  fi
  # Flatpak: the 0.6 app (io.github.le_birnes.AdobeWine) kept its data in its own folder, which this app may read.
  # Moving it here would copy the whole prefix (another mount), so it is used where it is.
  _aw_old="$HOME/.var/app/io.github.le_birnes.AdobeWine/data/adobewine"
  if [ -e /.flatpak-info ] && [ ! -e "$LINDOBE_HOME" ] && [ -d "$_aw_old/prefix" ]; then LINDOBE_HOME="$_aw_old"; fi
  unset _aw_base _aw_old
fi
export LINDOBE_SRC LINDOBE_HOME
export WINEPREFIX="${WINEPREFIX:-$LINDOBE_HOME/prefix}"
# Runtime: the packaged one (e.g. /opt/lindobe/runtime from the Arch package) or the one
# scripts/build-wine.sh built into $LINDOBE_HOME/runtime.
if [ -x "$LINDOBE_SRC/runtime/bin/wine" ]; then LINDOBE_RUNTIME="$LINDOBE_SRC/runtime"
else LINDOBE_RUNTIME="$LINDOBE_HOME/runtime"; fi
export LINDOBE_RUNTIME
export PATH="$LINDOBE_RUNTIME/bin:$PATH"
export WINEARCH=win64
# Quiet, but keep Wine's error messages: "err+all" is the err class of every channel ("+err" would only
# turn on a channel named "err", so the logs had no errors at all, not even a failed assertion).
export WINEDEBUG="${WINEDEBUG:--all,err+all}"
export WINEDLLOVERRIDES="${WINEDLLOVERRIDES:-winemenubuilder.exe=d}"
export FONTCONFIG_FILE="${FONTCONFIG_FILE:-$LINDOBE_SRC/config/fonts.conf}"
# Wine reads the names of files in the encoding of the locale. If that locale isn't installed (in the Flatpak its language can be
# missing, on Arch it may never have been generated), or if there is none, that is ASCII, and Wine doesn't find files with accents in
# their names. Names are UTF-8 on nearly every computer, so use that then. An older encoding that is really set stays.
if [ "$(locale charmap 2>/dev/null)" = ANSI_X3.4-1968 ]; then
  if [ -n "${LC_ALL:-}" ]; then export LANG="$LC_ALL"; unset LC_ALL; fi   # it would win over LC_CTYPE
  export LC_CTYPE=C.UTF-8
fi
mkdir -p "$LINDOBE_HOME/logs"
export DXVK_LOG_PATH="$LINDOBE_HOME/logs"
# Shader caches in one place: vkd3d-proton otherwise writes vkd3d-proton.cache into whatever folder an app was
# started from (the home folder, a project folder), where the next start may not find it again.
mkdir -p "$LINDOBE_HOME/cache/shaders"
# vkd3d-proton turns a Linux path into Z:\... and then never reads or writes its cache in a prefix without a Z: drive
# (some people remove it). Such a prefix keeps the cache on C:.
if [ -z "${VKD3D_SHADER_CACHE_PATH:-}" ] && [ -d "$WINEPREFIX/dosdevices" ] && [ ! -d "$WINEPREFIX/dosdevices/z:/" ]; then
  mkdir -p "$WINEPREFIX/drive_c/ProgramData/LinDobe/shaders" && export VKD3D_SHADER_CACHE_PATH='C:\ProgramData\LinDobe\shaders'
fi
export VKD3D_SHADER_CACHE_PATH="${VKD3D_SHADER_CACHE_PATH:-$LINDOBE_HOME/cache/shaders}"
export DXVK_STATE_CACHE_PATH="${DXVK_STATE_CACHE_PATH:-$LINDOBE_HOME/cache/shaders}"

# Hybrid laptops (Intel/AMD iGPU + NVIDIA dGPU): render on the NVIDIA GPU.
# Set LINDOBE_NVIDIA_OFFLOAD=0 to turn this off, =1 to force it.
if [ "${LINDOBE_NVIDIA_OFFLOAD:-auto}" = 1 ] || { [ "${LINDOBE_NVIDIA_OFFLOAD:-auto}" = auto ] &&
     [ -e /proc/driver/nvidia/version ] && [ "$(ls -d /sys/class/drm/card[0-9] 2>/dev/null | wc -l)" -gt 1 ]; }; then
  export __NV_PRIME_RENDER_OFFLOAD=1 __GLX_VENDOR_LIBRARY_NAME=nvidia __VK_LAYER_NV_optimus=NVIDIA_only
fi
[ -e /proc/driver/nvidia/version ] && export DXVK_ENABLE_NVAPI=1
# Flatpak: the Vulkan loader finds every driver twice, in /usr/share/vulkan/icd.d and in the GL extension folder
# (both are links to the same files), so Wine registered each GPU twice under new LUIDs. CUDA then matched a different
# copy than Direct3D, and After Effects refused Advanced 3D (#69). Read the drivers from the GL folder only.
if [ -e /.flatpak-info ] && [ -z "${VK_DRIVER_FILES:-}${VK_ICD_FILENAMES:-}" ] &&
   [ -d /usr/lib/x86_64-linux-gnu/GL/vulkan/icd.d ]; then
  export VK_DRIVER_FILES=/usr/lib/x86_64-linux-gnu/GL/vulkan/icd.d
fi
# Flatpak: the OpenCL drivers After Effects and Premiere accept (Intel's, AMD's ROCm, NVIDIA's from the GL extension)
# are listed in /app/etc/OpenCL/vendors; the loader would look in /etc/OpenCL/vendors, which the sandbox lacks, and
# find none: without NVIDIA's CUDA, both apps then had no GPU at all.
if [ -e /.flatpak-info ] && [ -z "${OCL_ICD_VENDORS:-}${OCL_ICD_FILENAMES:-}" ] && [ -d /app/etc/OpenCL/vendors ]; then
  export OCL_ICD_VENDORS=/app/etc/OpenCL/vendors
fi
# Intel graphics of the 5th to 10th generation: Intel's current OpenCL driver leaves them out. On such a computer `lindobe setup`
# has fetched the older one (scripts/fetch-intel-opencl.sh); it works beside the current one.
if [ -f "$LINDOBE_HOME/deps/intel-opencl/libigdrcl_legacy1.so" ] && [ -z "${OCL_ICD_FILENAMES:-}" ]; then
  export OCL_ICD_FILENAMES="$LINDOBE_HOME/deps/intel-opencl/libigdrcl_legacy1.so"
  export LD_LIBRARY_PATH="$LINDOBE_HOME/deps/intel-opencl${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi
# Wine's Wayland driver (opt-in): on an in-between desktop scale (125%, 140%, 175%), draw windows at the next 50%
# step and let the compositor scale them down, as macOS does (patch 0257; LogPixels follows, see bin/desktop-dpi.sh).
# Set WINE_WAYLAND_SCALE_UP=0 to draw at the desktop's own scale. No effect with the X11 driver (the default).
export WINE_WAYLAND_SCALE_UP="${WINE_WAYLAND_SCALE_UP-1}"
# AMD's OpenCL rejects some of Premiere's kernels without this, and those clips scrub black (#15). Only AMD's driver reads it.
export AMD_OCL_BUILD_OPTIONS_APPEND="${AMD_OCL_BUILD_OPTIONS_APPEND--Wf,-Wno-error=incompatible-pointer-types}"

# Creative Cloud and its helpers write to heap blocks after freeing them; patch 0032 keeps
# freed blocks out of reuse for a while in these processes only.
export WINE_HEAP_QUARANTINE="${WINE_HEAP_QUARANTINE-Creative Cloud.exe;Creative Cloud Helper.exe;Creative Cloud UI Helper.exe;Adobe Desktop Service.exe;node.exe;CCXProcess.exe;CoreSync.exe;CRLogTransport.exe;HDHelper.exe;AdobeIPCBroker.exe;AdobeUpdateService.exe}"
