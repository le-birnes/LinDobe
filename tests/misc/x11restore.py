#!/usr/bin/env python3
"""Exercise the actual X11 window-manager restore path, never a production window.
Run with DISPLAY set to a dedicated KWin/Xwayland test session.
"""
import argparse
import re
import subprocess
import time

def command(*args):
    return subprocess.check_output(args, text=True, timeout=4)

def state(window):
    r = command("xprop", "-id", window, "WM_STATE", "_NET_WM_STATE")
    active = command("xprop", "-root", "_NET_ACTIVE_WINDOW")
    s = re.search(r"window state: (\w+)", r)
    a = re.search(r"window id # (0x[0-9a-f]+)", active)
    return (s[1] if s else "unknown", "_NET_WM_STATE_HIDDEN" in r,
            "_NET_WM_STATE_MAXIMIZED_VERT" in r and "_NET_WM_STATE_MAXIMIZED_HORZ" in r,
            bool(a and int(a[1], 16) == int(window, 16)))

def await_state(window, condition, duration=2):
    timeout = time.monotonic() + duration
    while time.monotonic() < timeout:
        s = state(window)
        if condition(s):
            return True
        time.sleep(.025)
    return False

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--count", type=int, default=20)
    parser.add_argument("--normal", action="store_true")
    parser.add_argument("--display", required=True, help="must be a dedicated nested X display")
    args = parser.parse_args()
    import os
    if os.environ.get("DISPLAY") != args.display or args.display in (":0", ":1"):
        raise SystemExit("refusing to exercise a non-test display")
    windows = command("xdotool", "search", "--name", "^DottiX11RestoreProbe$").splitlines()
    if len(windows) != 1:
        raise SystemExit("expected exactly one dedicated probe window")
    window = hex(int(windows[0]))
    failed = 0
    for i in range(args.count):
        command("xdotool", "windowminimize", window)
        if not await_state(window, lambda s: s[0] == "Iconic" and s[1]):
            print(i, "FAIL minimize", state(window)); failed += 1; continue
        time.sleep(.15)
        command("xdotool", "windowactivate", window)
        time.sleep(.65)
        got = state(window)
        if got != ("Normal", False, not args.normal, True):
            failed += 1
            print(i, "FAIL restore", got)
    print(f"{args.count-failed}/{args.count} successful host minimise/restore cycles")
    return 1 if failed else 0

if __name__ == "__main__":
    raise SystemExit(main())
