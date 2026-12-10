#!/usr/bin/env bash
# Add the installed Adobe apps to your desktop's application menu (any freedesktop desktop:
# KDE, GNOME, Xfce, ...). Remove them again with --remove.
set -euo pipefail
source "$(cd "$(dirname "$0")/.." && pwd)/bin/env.sh"
APPS="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
ICONS="${XDG_DATA_HOME:-$HOME/.local/share}/icons/hicolor/256x256/apps"
MIME="${XDG_DATA_HOME:-$HOME/.local/share}/mime"
# Entries of LinDobe 0.6 and earlier (named adobewine-*) are replaced, so no app is listed twice.
rm -f "$APPS"/adobewine-*.desktop "$ICONS"/adobewine-*.png "$MIME/packages/adobewine.xml"
if [ "${1:-}" = --remove ]; then
  rm -f "$APPS"/lindobe-*.desktop "$ICONS"/lindobe-*.png
  if [ -f "$MIME/packages/lindobe.xml" ]; then
    rm -f "$MIME/packages/lindobe.xml"
    update-mime-database "$MIME"
  fi
  update-desktop-database "$APPS" 2>/dev/null || true
  echo "launchers removed"; exit 0
fi
mkdir -p "$APPS" "$ICONS"
mkdir -p "$MIME/packages"
install -m644 "$LINDOBE_SRC/config/lindobe.xml" "$MIME/packages/lindobe.xml"
update-mime-database "$MIME"
# What the menu entries run: this checkout's launcher, or the Flatpak's ("flatpak run --command=lindobe <id>").
EXEC="${LINDOBE_EXEC:-$LINDOBE_SRC/bin/lindobe}"
desktop_arg() {
  local arg="$1"
  arg="${arg//\\/\\\\}"
  arg="${arg//\"/\\\"}"
  arg="${arg//\`/\\\`}"
  arg="${arg//\$/\\$}"
  arg="${arg//\\/\\\\}"
  arg="${arg//%/%%}"
  arg="${arg//$'\n'/\\n}"
  arg="${arg//$'\r'/\\r}"
  arg="${arg//$'\t'/\\t}"
  printf '"%s"' "$arg"
}
source "$LINDOBE_SRC/bin/app-catalog.sh"
icon() {  # icon <name> <exe>: default icon group, retaining color depth and alpha
  python3 "$LINDOBE_SRC/scripts/extract-app-icon.py" "$2" "$ICONS/lindobe-$1.png" || true
}
entry() {  # entry <name> <title> <categories> <mime> <wmclass> <exe>
  [ -f "$6" ] || return 0
  icon "$1" "$6"
  cat > "$APPS/lindobe-$1.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=$2 (LinDobe)
Comment=$2 through the LinDobe Wine build
Exec=$EXEC $1 %F
Icon=lindobe-$1
Terminal=false
Categories=$3
MimeType=$4
StartupWMClass=$5
EOF
  echo "added $2"
}
while IFS='|' read -r command title folder exe categories mime; do
  wmclass="${exe##*/}"
  entry "$command" "$title" "$categories" "$mime" "${wmclass,,}" "$ADOBE_PROGRAM_FILES/$(app_folder "$folder")/$exe"
done < "$ADOBE_APP_CATALOG"
cat > "$APPS/lindobe-off.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=Stop all Adobe apps (LinDobe)
Exec=$EXEC off
Icon=process-stop
Terminal=false
Categories=Utility;
EOF
# Register before Product Manager is installed, so a later browser login needs no manual association.
PM_EXEC="${LINDOBE_EXEC:-$(desktop_arg "$LINDOBE_SRC/bin/lindobe")}"
PM_EXE="$WINEPREFIX/drive_c/Program Files/Mister Horse Product Manager/ProductManager.exe"
PM_NODISPLAY=true
if [ -f "$PM_EXE" ]; then PM_NODISPLAY=false; fi
cat > "$APPS/lindobe-misterhorse.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=Mister Horse Product Manager (LinDobe)
Exec=env $(desktop_arg "WINEPREFIX=$WINEPREFIX") $(desktop_arg "LINDOBE_HOME=$LINDOBE_HOME") $PM_EXEC run $(desktop_arg "$PM_EXE") %u
Icon=application-x-executable
Terminal=false
Categories=Utility;
NoDisplay=$PM_NODISPLAY
MimeType=x-scheme-handler/misterhorsepm;
StartupWMClass=productmanager.exe
EOF
update-desktop-database "$APPS" 2>/dev/null || true
echo "launchers installed in $APPS"
