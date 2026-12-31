#!/usr/bin/env python3
"""penmenu.py [mouse] STEP...: a virtual pen (or mouse) on the desktop you are looking at, for menus and the like.
STEP: h,X,Y hover there | t,X,Y tap there | s,SEC wait there | w,CLASS print how many windows of CLASS are shown (a menu is one)
Needs python-evdev, python-xlib and write access to /dev/uinput. SCREEN=WxH in pixels, 2880x1800 without it.
With Wine's Notepad at 0,0 (its Edit menu at 72,59): penmenu.py t,900,600 w,notepad.exe t,72,59 s,.6 w,notepad.exe t,900,700 s,.6 w,notepad.exe
prints 1, 2, 1. Before patch 0376: 1, 2, 2, and Notepad was stuck."""
import os, sys, time
from evdev import UInput, AbsInfo, ecodes as e
W, H = map(int, os.environ.get('SCREEN', '2880x1800').split('x'))
args = sys.argv[1:]; mouse = args[:1] == ['mouse']; args = args[mouse:]; R = 1 if mouse else 10
axis = lambda n: AbsInfo(0, 0, n * R - 1, 0, 0, 100)
if mouse:
    ui = UInput({e.EV_KEY: [e.BTN_LEFT], e.EV_ABS: [(e.ABS_X, axis(W)), (e.ABS_Y, axis(H))]}, name='virtual mouse')
else:
    ui = UInput({e.EV_KEY: [e.BTN_TOOL_PEN, e.BTN_TOUCH, e.BTN_STYLUS], e.EV_ABS: [(e.ABS_X, axis(W)), (e.ABS_Y, axis(H)),
                 (e.ABS_PRESSURE, AbsInfo(0, 0, 8191, 0, 0, 0))]}, name='virtual pen', input_props=[e.INPUT_PROP_DIRECT])
time.sleep(1.2); x = y = 100.0
def put(nx, ny, down, jitter=0):
    ui.write(e.EV_ABS, e.ABS_X, int(nx * R) + jitter); ui.write(e.EV_ABS, e.ABS_Y, int(ny * R))
    if mouse: ui.write(e.EV_KEY, e.BTN_LEFT, down)
    else: ui.write(e.EV_KEY, e.BTN_TOOL_PEN, 1); ui.write(e.EV_ABS, e.ABS_PRESSURE, 3500 * down); ui.write(e.EV_KEY, e.BTN_TOUCH, down)
    ui.syn(); time.sleep(.005)
def shown(cls):
    from Xlib import X, display
    d = display.Display()
    return sum(1 for w in d.screen().root.query_tree().children if w.get_attributes().map_state == X.IsViewable
               and (w.get_wm_class() or ('',))[0] == cls and w.get_geometry().width > 1)
for step in args:
    kind, *a = step.split(',')
    if kind in 'ht':
        nx, ny = map(float, a)
        for i in range(1, 31): put(x + (nx - x) * i / 30, y + (ny - y) * i / 30, 0)
        x, y = nx, ny
    if kind == 't':
        for down, n in (0, 10), (1, 12), (0, 10):
            for i in range(n): put(x, y, down, i % 2 * 3)
    if kind == 's':
        end = time.time() + float(a[0])
        while time.time() < end: put(x, y, 0, int(time.time() * 50) % 2 * 3)   # a hand never holds a pen quite still
    if kind == 'w': print(shown(a[0]), flush=True)
if not mouse: ui.write(e.EV_KEY, e.BTN_TOOL_PEN, 0); ui.syn()
time.sleep(.3); ui.close()
