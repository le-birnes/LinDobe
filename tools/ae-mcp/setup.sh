#!/bin/bash
# lindobe-ae-mcp setup: one MCP server for After Effects under LinDobe, built from two community servers.
#   setup.sh [--prefix DIR] [--home DIR] [--wine PATH] [--lindobe PATH]   install or update (After Effects closed)
#   setup.sh --uninstall [--prefix DIR] [--home DIR]       remove the agent from After Effects and the built servers
# Fetches kumoproductions/mcp-aftereffects and a-y-ibrahim/after-effects-mcp (both MIT) at the commits below,
# builds them with npm (install scripts off), and installs LinDobe's resident agent into each After Effects version's
# Scripts/Startup folder in the prefix. Needs Node 18+ and npm; git, or curl and tar.
# --lindobe PATH (the Flatpak): After Effects' programs run through "lindobe run", which hands them to the sandbox
# that already runs Wine for the prefix, instead of starting Wine in the server's own sandbox (#63).
# MCP_SERVE_CMD: the command that MCP clients should start (default: node <home>/lindobe-ae-mcp.mjs).
set -euo pipefail
KUMO_URL=${KUMO_URL:-https://github.com/kumoproductions/mcp-aftereffects}
KUMO_REV=${KUMO_REV:-73fea51220c9b2a8a5afbb95e50c37e0ad08e978}
AYI_URL=${AYI_URL:-https://github.com/a-y-ibrahim/after-effects-mcp}
AYI_REV=${AYI_REV:-e9ffbed9f675a3ac31a4295c83abfd1fb4a7b3f5}
HERE=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)

PREFIX=${WINEPREFIX:-${LINDOBE_HOME:-$HOME/.local/share/lindobe}/prefix}
HOME_DIR=${XDG_DATA_HOME:-$HOME/.local/share}/lindobe/ae-mcp
WINE_BIN=""
LINDOBE_BIN=""
UNINSTALL=0
while [ $# -gt 0 ]; do
  case "$1" in
    --prefix) PREFIX=$2; shift 2 ;;
    --home) HOME_DIR=$2; shift 2 ;;
    --wine) WINE_BIN=$2; shift 2 ;;
    --lindobe) LINDOBE_BIN=$2; shift 2 ;;
    --uninstall) UNINSTALL=1; shift ;;
    -h|--help) sed -n 2,10p "$0"; exit 0 ;;
    *) echo "unknown option: $1" >&2; exit 2 ;;
  esac
done
PREFIX=$(readlink -f "$PREFIX")
[ -d "$PREFIX/drive_c" ] || { echo "no Wine prefix at $PREFIX (use --prefix)" >&2; exit 1; }
WUSER=""
for u in "$PREFIX/drive_c/users"/*/; do
  u=$(basename "$u"); case "${u,,}" in public|default) continue ;; esac; WUSER=$u; break
done
[ -n "$WUSER" ] || { echo "no user folder in $PREFIX/drive_c/users" >&2; exit 1; }
APPDATA="$PREFIX/drive_c/users/$WUSER/AppData"
PROFILE="$APPDATA/Roaming/Adobe/After Effects"
STUB_NAME=lindobe-ae-mcp.jsx
zpath() { printf 'Z:%s' "$1"; }

ae_running() {
  local p
  for p in $(pgrep -f 'Support Files.AfterFX.exe' || true); do
    grep -qa IPCBroker "/proc/$p/cmdline" 2>/dev/null || return 0
  done
  return 1
}
if ae_running; then echo "After Effects is running: close it first (it rewrites its preferences on exit)." >&2; exit 1; fi

if [ "$UNINSTALL" = 1 ]; then
  find "$PROFILE" -path '*/Scripts/Startup/'"$STUB_NAME" -print -delete 2>/dev/null || true
  [ -n "$HOME_DIR" ] && [ -d "$HOME_DIR" ] && rm -rf "${HOME_DIR:?}" && echo "removed $HOME_DIR"
  echo "Moved-away panels (if any) were in $HOME_DIR/disabled; nothing else was changed."
  exit 0
fi

command -v node >/dev/null || { echo "needs Node 18 or newer (node not found)" >&2; exit 1; }
[ "$(node -p 'process.versions.node.split(".")[0]')" -ge 18 ] || { echo "needs Node 18 or newer" >&2; exit 1; }
command -v npm >/dev/null || { echo "needs npm" >&2; exit 1; }
if [ -z "$WINE_BIN" ]; then
  for w in "${LINDOBE_SRC:-/opt/lindobe}/runtime/bin/wine" "$(command -v wine || true)"; do
    [ -n "$w" ] && [ -x "$w" ] && { WINE_BIN=$w; break; }
  done
fi
[ -x "$WINE_BIN" ] || { echo "LinDobe's wine not found (use --wine PATH)" >&2; exit 1; }
AEDIR=$(cd "$PREFIX/drive_c/Program Files/Adobe" 2>/dev/null && ls -d "Adobe After Effects 20"* 2>/dev/null | sort | tail -1 || true)
[ -n "$AEDIR" ] || { echo "After Effects is not installed in $PREFIX" >&2; exit 1; }

mkdir -p "$HOME_DIR/upstream" "$HOME_DIR/ae" "$HOME_DIR/bin"
fetch() {  # name url rev
  local d="$HOME_DIR/upstream/$1"
  if command -v git >/dev/null; then
    [ -d "$d/.git" ] || { rm -rf "${d:?}"; git clone -q "$2" "$d"; }
    git -C "$d" fetch -q origin "$3" 2>/dev/null || git -C "$d" fetch -q origin
    git -C "$d" -c advice.detachedHead=false checkout -q --force "$3"
    echo "$1: $(git -C "$d" log -1 --format='%h %cs')"
  else  # no git (the Flatpak runtime has none): GitHub's archive of the same commit
    [ "$(cat "$d/.lindobe-rev" 2>/dev/null)" = "$3" ] && { echo "$1: ${3:0:7} (archive, kept)"; return; }
    rm -rf "${d:?}"; mkdir -p "$d"
    curl -fsSL "${2%.git}/archive/$3.tar.gz" | tar -xz --strip-components=1 -C "$d" ||
      { echo "$1: download failed: ${2%.git}/archive/$3.tar.gz" >&2; exit 1; }
    echo "$3" > "$d/.lindobe-rev"
    echo "$1: ${3:0:7} (archive)"
  fi
}
fetch kumoproductions "$KUMO_URL" "$KUMO_REV"
fetch a-y-ibrahim "$AYI_URL" "$AYI_REV"
build() {  # name
  local d="$HOME_DIR/upstream/$1"
  (cd "$d" && npm ci --ignore-scripts --no-audit --no-fund --loglevel=error && npx --no-install tsc -p .) > "$HOME_DIR/build-$1.log" 2>&1 ||
    { echo "$1: build failed, see $HOME_DIR/build-$1.log" >&2; exit 1; }
  echo "$1: built"
}
build kumoproductions
build a-y-ibrahim
rm -rf "$HOME_DIR/upstream/a-y-ibrahim/build/scripts"
cp -r "$HOME_DIR/upstream/a-y-ibrahim/src/scripts" "$HOME_DIR/upstream/a-y-ibrahim/build/scripts"

cp "$HERE/lindobe-ae-mcp.mjs" "$HERE/wine-paths.mjs" "$HERE/gen-headless.mjs" "$HOME_DIR/"
node "$HOME_DIR/gen-headless.mjs" "$HOME_DIR/upstream/a-y-ibrahim/src/scripts/mcp-bridge-auto.jsx" "$HOME_DIR/ae/ayi-headless.jsx" >/dev/null

# Wine wrappers: kumoproductions' -r push (only into a running After Effects) and a-y-ibrahim's aerender
wrapper() {  # name exe require-running
  sed -e "s|@NAME@|$1|" -e "s|@EXE@|$2|g" -e "s|@PREFIX@|$PREFIX|" -e "s|@WINE@|$WINE_BIN|" -e "s|@AEDIR@|$AEDIR|" \
      -e "s|@LINDOBE@|$LINDOBE_BIN|" -e "s|@REQUIRE_RUNNING@|$3|" "$HERE/bin/wine-exe.in" > "$HOME_DIR/bin/$1"
  chmod +x "$HOME_DIR/bin/$1"
}
wrapper afterfx AfterFX.exe 1
wrapper aerender aerender.exe 0

TMP_WIN="C:/users/$WUSER/AppData/Local/Temp"
mkdir -p "$APPDATA/Local/Temp/mcp-aftereffects/runtime" "$APPDATA/Local/ae-mcp-bridge"
chmod 700 "$APPDATA/Local/Temp/mcp-aftereffects" "$APPDATA/Local/Temp/mcp-aftereffects/runtime"
cat > "$HOME_DIR/config.json" <<EOF
{
  "prefix": "$PREFIX",
  "aeDir": "$AEDIR",
  "kumo": { "script": "$HOME_DIR/upstream/kumoproductions/dist/index.js",
            "tmpdir": "$APPDATA/Local/Temp", "afterfx": "$HOME_DIR/bin/afterfx" },
  "ayi":  { "script": "$HOME_DIR/upstream/a-y-ibrahim/build/index.js",
            "bridgeDir": "$APPDATA/Local/ae-mcp-bridge", "aerender": "$HOME_DIR/bin/aerender" }
}
EOF

# The agent, in every After Effects version's Startup folder; preference "Allow Scripts to Write Files and Access Network" on
sed -e "s|@KUMO_ROOT@|$TMP_WIN/mcp-aftereffects|g" \
    -e "s|@KUMO_AGENT@|$(zpath "$HOME_DIR/upstream/kumoproductions/jsx/agent.jsx")|" \
    -e "s|@AYI_HEADLESS@|$(zpath "$HOME_DIR/ae/ayi-headless.jsx")|" "$HERE/ae/lindobe-ae-mcp.jsx.in" > "$HOME_DIR/ae/$STUB_NAME"
n=0
for v in "$PROFILE"/[0-9]*.[0-9]*; do
  [ -d "$v" ] || continue
  mkdir -p "$v/Scripts/Startup"; cp "$HOME_DIR/ae/$STUB_NAME" "$v/Scripts/Startup/"; n=$((n + 1))
  # kumoproductions' own stub would start a second agent
  [ -f "$v/Scripts/Startup/mcp-aftereffects-agent.jsx" ] && mkdir -p "$HOME_DIR/disabled" &&
    mv "$v/Scripts/Startup/mcp-aftereffects-agent.jsx" "$HOME_DIR/disabled/mcp-aftereffects-agent-$(basename "$v").jsx" &&
    echo "moved kumoproductions' own agent stub out of $(basename "$v")/Scripts/Startup (LinDobe's agent includes it)"
  prefs="$v/Adobe After Effects $(basename "$v") Prefs.txt"
  if [ -f "$prefs" ]; then
    if grep -q '"Pref_SCRIPTING_FILE_NETWORK_SECURITY"' "$prefs"; then
      sed -i 's/"Pref_SCRIPTING_FILE_NETWORK_SECURITY" = "[0-9]*"/"Pref_SCRIPTING_FILE_NETWORK_SECURITY" = "1"/' "$prefs"
    else
      sed -i '/^\["Main Pref Section v2"\]/a\	"Pref_SCRIPTING_FILE_NETWORK_SECURITY" = "1"' "$prefs"
    fi
  fi
done
[ "$n" -gt 0 ] || echo "note: After Effects has not been started in this prefix yet; start it once, close it, run setup again"
# a-y-ibrahim's panel would answer the same commands a second time
for p in "$PREFIX/drive_c/Program Files/Adobe/"*/"Support Files/Scripts/ScriptUI Panels/mcp-bridge-auto.jsx"; do
  [ -f "$p" ] || continue
  mkdir -p "$HOME_DIR/disabled"; mv "$p" "$HOME_DIR/disabled/"
  echo "moved a-y-ibrahim's panel out of ScriptUI Panels (LinDobe's agent runs it without a panel)"
done

echo
echo "Installed in $HOME_DIR (agent in $n After Effects version(s)). Start After Effects with LinDobe, then add the server:"
read -ra serve <<< "${MCP_SERVE_CMD:-node $HOME_DIR/lindobe-ae-mcp.mjs}"
json_args=$(printf ', "%s"' "${serve[@]:1}"); json_args=${json_args#, }
echo "  Claude Code:  claude mcp add after-effects -- ${serve[*]}"
echo "  JSON config:  { \"mcpServers\": { \"after-effects\": { \"command\": \"${serve[0]}\", \"args\": [$json_args] } } }"
