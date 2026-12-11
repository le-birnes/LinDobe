# shellcheck shell=bash
# One sandbox per prefix (Flatpak). Every "flatpak run" is a new sandbox with its own process numbers, but all of
# them share the prefix's one Wine server, and the server signals each Wine thread by the number its own sandbox
# gave it. From a second sandbox those numbers point at unrelated processes: a second app launch could stop the
# first sandbox's Wine server or leave it stuck (#63). So the first sandbox that runs Wine for a prefix hosts it:
# it keeps a small broker that runs later "lindobe ..." commands from other sandboxes in this one. They are
# handed over through a FIFO in /tmp/.wine-<uid> (shared by the app's sandboxes, private to the user), and their
# output and exit code come back to the sandbox that asked.
#
# Sourced by bin/lindobe after "cmd" is set and before it runs anything. Outside the Flatpak it does nothing.

aw_host_dir() {  # per prefix, named like Wine's own server directory
  local key
  key=$(stat -c '%d-%i' "$WINEPREFIX" 2>/dev/null | awk -F- '{printf "%x-%x", $1, $2}') || return 1
  [ -n "$key" ] && echo "/tmp/.wine-$(id -u)/lindobe-$key"
}

aw_server_state() {  # prints none | here | elsewhere for the prefix's Wine server
  local key lock
  key=$(stat -c 'server-%d-%i' "$WINEPREFIX" 2>/dev/null | awk -F- '{printf "server-%x-%x", $2, $3}')
  lock="/tmp/.wine-$(id -u)/$key/lock"
  [ -e "$lock" ] || { echo none; return; }
  python3 - "$lock" <<'PY' 2>/dev/null || echo none
import fcntl, os, struct, sys
fd = os.open(sys.argv[1], os.O_RDWR)
t, _, _, _, pid = struct.unpack('hhqqi4x', fcntl.fcntl(fd, fcntl.F_GETLK, struct.pack('hhqqi4x', fcntl.F_WRLCK, 0, 0, 1, 0)))
print('none' if t != fcntl.F_WRLCK else ('elsewhere' if pid == 0 else 'here'))
PY
}

aw_broker_alive() {  # a reader is on the FIFO
  local fifo="$1/requests"
  [ -p "$fifo" ] || return 1
  python3 - "$fifo" <<'PY' 2>/dev/null
import os, sys
try: os.close(os.open(sys.argv[1], os.O_WRONLY | os.O_NONBLOCK))
except OSError: sys.exit(1)
PY
}

# Environment worth carrying to the host: Wine and LinDobe settings the user may set per launch.
aw_requests_unread() {  # bytes still waiting in the request FIFO: a reader holds it, but nobody reads
  python3 - "$1/requests" <<'PY' 2>/dev/null
import fcntl, os, struct, sys, termios
fd = os.open(sys.argv[1], os.O_RDWR | os.O_NONBLOCK)
sys.exit(0 if struct.unpack('i', fcntl.ioctl(fd, termios.FIONREAD, b'\0' * 4))[0] > 0 else 1)
PY
}

aw_env_names() { compgen -e | grep -E '^(WINEDEBUG|WINEDLLOVERRIDES|WINE_[A-Z0-9_]+|LINDOBE_[A-Z0-9_]+|DXVK_[A-Z0-9_]+|VKD3D_[A-Z0-9_]+|REPORTS|LANG|LC_[A-Z]+)$' | grep -vE '^(LINDOBE_SRC|LINDOBE_RUNTIME)$'; }

aw_forward() {  # hand "lindobe $@" to the host sandbox; exits with its exit code
  local dir="$1"; shift
  local req rc=1 names
  req=$(mktemp -d "$dir/req.XXXXXX") || return 1
  printf '%s\0' "$@" > "$req/argv"
  pwd > "$req/cwd"
  names=$(aw_env_names)
  # shellcheck disable=SC2086
  [ -n "$names" ] && declare -px $names > "$req/env" 2>/dev/null
  mkfifo "$req/out"
  echo "$req" > "$dir/requests"
  cat "$req/out" &                        # the host writes the command's output here, then closes it
  local catpid=$! unread=0
  while kill -0 "$catpid" 2>/dev/null; do   # stop waiting if the host sandbox goes away
    sleep 2
    aw_broker_alive "$dir" || { sleep 1; kill "$catpid" 2>/dev/null; break; }
    if aw_requests_unread "$dir"; then unread=$((unread + 2)); else unread=0; fi
    if [ $unread -ge 30 ]; then             # the FIFO is held open, but no broker reads it
      kill "$catpid" 2>/dev/null
      echo "The LinDobe sandbox that runs Wine did not answer. Run: flatpak kill ${FLATPAK_ID:-io.github.le_birnes.LinDobe}" >&2
      break
    fi
  done
  wait "$catpid" 2>/dev/null
  for _ in $(seq 20); do [ -f "$req/rc" ] && break; sleep 0.1; done
  [ -f "$req/rc" ] && rc=$(cat "$req/rc")
  rm -rf "$req"
  exit "${rc:-1}"
}

aw_broker() {  # runs in the host sandbox until the prefix's Wine server has gone
  local dir="$1" req idle=0 seen=0
  exec 3<>"$dir/requests"                 # read and write: no end-of-file while nobody is asking
  while :; do
    if read -r -t 5 -u 3 req; then
      case "$req" in "$dir"/req.*) ;; *) continue ;; esac
      [ -f "$req/argv" ] || continue
      (
        exec 3>&-                             # Wine started from here must not keep the request FIFO open: a
                                              # reader left behind once the broker is gone makes requests hang (#63)
        cd "$(cat "$req/cwd" 2>/dev/null)" 2>/dev/null || cd ~ || exit
        # shellcheck disable=SC1091
        [ -f "$req/env" ] && source "$req/env"
        mapfile -d '' argv < "$req/argv"
        LINDOBE_HOSTED=1 "$LINDOBE_SRC/bin/lindobe" "${argv[@]}" > "$req/out" 2>&1 < /dev/null
        echo $? > "$req/rc.tmp" && mv "$req/rc.tmp" "$req/rc"
      ) &
      continue
    fi
    # No request for 5 s: leave once Wine has gone from this prefix and nothing handed over is still running.
    case "$(aw_server_state)" in
      here|elsewhere) seen=1; idle=0 ;;
      *) idle=$((idle + 1)) ;;
    esac
    if [ -z "$(jobs -rp)" ] && { [ $seen = 1 ] && [ $idle -ge 2 ] || [ $idle -ge 24 ]; }; then
      rm -f "$dir/requests"; exec 3>&-; exit 0
    fi
  done
}

if [ -e /.flatpak-info ] && [ -z "${LINDOBE_HOSTED:-}" ] && command -v python3 >/dev/null; then
  case "$cmd" in
    setup|launchers|report|shell|fix-signin|mcp|""|-h|--help|__broker) ;;   # mcp: its server needs stdin; it runs
                                                                            # Adobe programs through "lindobe run"
    *)
      aw_dir=$(aw_host_dir)
      if [ -n "$aw_dir" ] && (umask 077; mkdir -p "$aw_dir"); then   # 077: Wine refuses a /tmp/.wine-<uid> others can read
        exec 8>"$aw_dir/host.lock"; flock 8      # one launch at a time decides who hosts
        if aw_broker_alive "$aw_dir"; then
          exec 8>&-
          aw_forward "$aw_dir" "$cmd" "$@"
        fi
        if [ "$cmd" != off ]; then
          case "$(aw_server_state)" in
            elsewhere)
              echo "Wine for this prefix is running in another LinDobe sandbox that cannot take over this command." >&2
              echo "Close the other app first, or run: flatpak kill ${FLATPAK_ID:-io.github.le_birnes.LinDobe}" >&2 ;;
            *)  # become the host: the broker lives in this sandbox while Wine runs here
              [ -p "$aw_dir/requests" ] || mkfifo "$aw_dir/requests"
              setsid -f "$LINDOBE_SRC/bin/lindobe" __broker "$aw_dir" > /dev/null 2>&1 < /dev/null 8>&-
              for _ in $(seq 20); do aw_broker_alive "$aw_dir" && break; sleep 0.1; done ;;
          esac
        fi
        exec 8>&-
      fi ;;
  esac
fi
[ "$cmd" = __broker ] && { aw_broker "$1"; exit 0; }
