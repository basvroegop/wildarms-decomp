#!/usr/bin/env python3
"""setup_window.py DISC -- Setup's window on a desktop: a controller, the keyboard and the mouse, "Add to Steam" and "Play" (port/README.md, "Setup")

It takes the download for Linux as build/port/setup/linux has it, on a virtual screen with a window manager, in the image of port/docker/Dockerfile.test64. The
controller is that of port/tests/deck_shim.c; Steam's own tool is one of ours, which goes on after it has answered, as Steam does. What the pages show is a matter
of port/tests/setup.py, test "window"; here it is the way to them. SHOTS=FOLDER writes pictures of the screen there.
"""
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import time
from pathlib import Path

HOME = Path('/tmp/setup window/Spieler 荒野')
SETUP = Path('build/port/setup/linux/holmcross-setup')
SHIM = '/tmp/deck_shim.so'
FIFO = '/tmp/setup-control'
SCREEN = Path('/tmp/setup-screen')
SIZE = (1280, 800)
A, B, LEFT, RIGHT, UP, DOWN, LB = 0, 1, 13, 14, 11, 12, 9
ENV = {'DISPLAY': ':41', 'HOME': str(HOME), 'PATH': '/tmp/setup-programs:/usr/bin:/bin', 'SDL_VIDEODRIVER': 'x11', 'SDL_AUDIODRIVER': 'dummy', 'LANG': 'C.UTF-8'}
ENTRY = HOME / '.local/share/applications/holmcross.desktop'
GAME = HOME / 'Games/Holmcross'


def do(*command):
    return subprocess.run(command, env=ENV, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL).stdout.decode()


def titles():
    return [do('xdotool', 'getwindowname', window).strip() for window in do('xdotool', 'search', '--onlyvisible', '--name', 'Holmcross|That did').split()]


def end_all(program):
    """ends all processes of a program; how many there were"""
    count = 0
    for path in Path('/proc').glob('[0-9]*'):
        try:
            if os.readlink(path / 'exe') == program:
                os.kill(int(path.name), signal.SIGTERM)
                count += 1
        except OSError:
            pass
    return count


def wait(words, limit=20):
    """until there is a window with such a title"""
    end = time.monotonic() + limit
    while not any(re.search(words, title) for title in titles()):
        assert time.monotonic() < end, 'no window "%s", but %s' % (words, titles())
        time.sleep(0.1)


def shot(name):
    if not os.environ.get('SHOTS'):
        return
    time.sleep(0.4)
    data = (SCREEN / 'Xvfb_screen0').read_bytes()       # an "xwd" file
    at = struct.unpack('>I', data[:4])[0] + 12 * struct.unpack('>I', data[76:80])[0]
    dots = data[at:at + SIZE[0] * SIZE[1] * 4]
    rgb = bytearray(len(dots) // 4 * 3)
    rgb[0::3], rgb[1::3], rgb[2::3] = dots[2::4], dots[1::4], dots[0::4]
    (Path(os.environ['SHOTS']) / (name + '.ppm')).write_bytes(b'P6\n%d %d\n255\n' % SIZE + rgb)


class Setup:
    def __init__(self, *options):
        if os.path.exists(FIFO):
            os.unlink(FIFO)
        os.mkfifo(FIFO)
        self.program = subprocess.Popen([SETUP, *options], env=dict(ENV, LD_PRELOAD=SHIM, SHIM_CONTROL=FIFO), start_new_session=True)
        self.control = open(FIFO, 'w')
        wait('Holmcross Setup')
        time.sleep(1)

    def tell(self, line):
        self.control.write(line + '\n')
        self.control.flush()
        time.sleep(0.15)

    def press(self, *buttons):
        for button in buttons:
            self.tell('button %d 1' % button)
            self.tell('button %d 0' % button)

    def ends(self):
        assert self.program.wait(10) == 0
        self.control.close()


def key(*names):
    for name in names:
        do('xdotool', 'key', name)
        time.sleep(0.15)


def click(x, y, *more):
    """at a place of the window, which is 960 x 600 here, so that a dot is a unit of draw.h"""
    window = do('xdotool', 'search', '--onlyvisible', '--name', 'Holmcross Setup').split()[0]
    do('xdotool', 'mousemove', '--window', window, str(x), str(y), 'sleep', '0.1', *(more or ('click', '1')))
    time.sleep(0.2)


def with_controller():
    """a player who has the image in a folder of the downloads, and only a controller"""
    setup = Setup()
    setup.tell('plug')
    time.sleep(2)                                       # it has looked for the image
    shot('pad-1-home')
    setup.press(A)
    wait(r'^Checking|^\d+%')
    setup.press(B)
    shot('pad-2-question')
    setup.press(B)                                      # no
    wait(r'^\d+%', 60)
    shot('pad-3-building')
    wait('is ready', 300)
    setup.press(LEFT, A)
    end = time.monotonic() + 10
    while not ENTRY.exists() or not Path('/tmp/steam-was-told').exists():
        assert time.monotonic() < end, 'no entry for Steam'
        time.sleep(0.1)
    time.sleep(1)                                       # and it does not wait for a Steam that goes on
    shot('pad-4-steam')
    assert 'Exec="%s"' % (GAME / 'Holmcross') in ENTRY.read_text(), ENTRY.read_text()
    setup.press(RIGHT)
    setup.tell('button %d 1' % A)
    setup.ends()
    wait('^Holmcross$')                                 # the game's own window
    time.sleep(5)
    shot('pad-5-game')
    assert end_all(str(GAME / 'Holmcross')) == 1


def with_keys():
    """the folder is chosen with the keyboard; the window is closed while it builds"""
    setup = Setup()
    time.sleep(1)
    key('shift+Tab', 'shift+Tab', 'shift+Tab')      # Build, Copy, Leave, the folder's button
    key('Return')
    wait('Where the game goes')
    key('Home', 'Return')                               # up, to the player's own folder
    key('Down', 'Down')
    shot('keys-1-folder')
    key('Escape', 'F2')                                 # back, and put it there
    wait('^Holmcross Setup')
    key('Return')
    wait(r'^Checking|^\d+%')
    do('xdotool', 'key', 'alt+F4')
    time.sleep(0.5)
    shot('keys-2-question')
    assert setup.program.poll() is None
    key('Left', 'Return')                               # stop it
    wait('^Holmcross Setup', 20)
    key('Escape', 'Return')                             # Quit
    setup.ends()
    assert (GAME / 'Holmcross').exists() and not (GAME / 'setup-work').exists()


def with_mouse():
    """a folder deep down, the wheel, a double click; and a disc image that is none"""
    for i in range(40):
        (HOME / ('Games/Folder %02d' % i)).mkdir()
    setup = Setup()
    time.sleep(1)
    click(850, 284)
    wait('Where the game goes')
    click(500, 300, 'click', '--repeat', '5', '--delay', '50', '5')         # down
    shot('mouse-1-wheel')
    click(500, 300, 'mousedown', '1', 'sleep', '0.1', 'mousemove_relative', '--', '0', '-60', 'sleep', '0.1', 'mousemove_relative', '--', '0', '-60', 'sleep', '0.1', 'mouseup', '1')
    shot('mouse-2-drag')
    click(120, 120)                                     # Home
    shot('mouse-3-home')
    click(835, 535)                                     # Put it here
    wait('^Holmcross Setup')
    click(850, 160)
    wait('Choose the disc image')
    shot('mouse-4-disc')
    click(850, 535)                                     # Cancel
    wait('^Holmcross Setup')
    shot('mouse-5-home')
    click(675, 535)                                     # Quit
    setup.ends()
    assert not (HOME / 'Holmcross').exists()


def comes_and_goes():
    """a controller that goes while a button is held, and another that comes"""
    setup = Setup()
    setup.tell('plug')
    setup.tell('button %d 1' % UP)
    setup.tell('unplug')
    setup.tell('plug 054c 0ce6 DualSense Wireless Controller')
    setup.press(UP)
    shot('pad-6-sony')
    # as on a Steam Deck's desktop, where each button comes as a key too: one step up from the first of the two choices is the folder, two are the disc image
    setup.tell('button %d 1' % UP)
    do('xdotool', 'key', 'Up')
    setup.tell('button %d 0' % UP)
    time.sleep(0.3)
    setup.press(A)
    wait('Where the game goes')
    setup.press(B, B)
    setup.tell('button %d 1' % A)                       # Quit, at once
    setup.ends()


def main():
    shutil.rmtree(HOME.parent, ignore_errors=True)
    (HOME / 'Downloads/Discs/Wild Arms').mkdir(parents=True)
    shutil.copy(sys.argv[1], HOME / 'Downloads/Discs/Wild Arms/')
    programs = Path('/tmp/setup-programs')
    programs.mkdir(exist_ok=True)
    (programs / 'steamos-add-to-steam').write_text('#!/bin/sh\necho "$1" > /tmp/steam-was-told\necho "it says a lot"\nsleep 30 &\n')
    (programs / 'steamos-add-to-steam').chmod(0o755)
    subprocess.run(['gcc', '-shared', '-fPIC', '-O2', '-o', SHIM, 'port/tests/deck_shim.c', '-ldl', '-lpthread'], check=True)
    SCREEN.mkdir(exist_ok=True)
    quiet = dict(stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    parts = [subprocess.Popen(['Xvfb', ENV['DISPLAY'], '-screen', '0', '%dx%dx24' % SIZE, '-fbdir', SCREEN], **quiet)]
    time.sleep(1)
    parts.append(subprocess.Popen(['openbox'], env=dict(os.environ, **ENV), **quiet))
    time.sleep(2)
    try:
        for test in with_controller, with_keys, with_mouse, comes_and_goes:
            test()
            print('%-16s ok' % test.__name__, flush=True)
    except AssertionError:
        shot('failed')
        raise
    finally:
        end_all(str(SETUP.resolve()))
        for part in reversed(parts):
            part.send_signal(signal.SIGTERM)
        shutil.rmtree(HOME.parent)


if __name__ == '__main__':
    os.chdir(Path(__file__).resolve().parents[2])
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main()
