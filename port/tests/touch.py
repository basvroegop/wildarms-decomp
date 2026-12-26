#!/usr/bin/env python3
"""touch.py -- the buttons on the screen, for a phone or a tablet without a controller (port/sys/touch.c); a minute and a half

    port/pk port/tests/touch.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    alone       port/tests/touch_test.c, without the game: on 13 screens in three sizes every button is on the free part, large enough and clear of the others; each
                press, sliding round the directions and over the faces, a thumb that trembles or slips off, several fingers, one beside the buttons, 200000 any ones
    fingers     told fingers in the program's window (deck_shim.c): each button gets to the game, and lifting it too; slow and quick ones
    comes       there without a controller, gone when one is connected, back when it is taken away; not gone for a remote control; "Always" and "Never"
    menu        the settings menu with a finger only: open it, go to a row, change a value, the next page, the save states, typing, close it
    same        off, or with a controller: the same picture in the window and the same console's memory as a program without them; and shown but not
                touched the same memory
    pictures    screens of 20:9, 16:9 and 4:3 in the field, a battle, the menus and the name entry, to look at: build/port/touch/*.png

PROGRAM=FILE tries another program. What it writes goes to build/port/touch/ (never into git).
"""
import os
import re
import struct
import subprocess
import sys
import time
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests']
import buttons as others                            # noqa: E402
import deck                                         # noqa: E402

OUT = deck.OUT = Path('build/port/touch')
deck.SHIM = OUT / 'deck_shim.so'
PHONE = dict(size='2400x1080', given='--touch-screen=400,90,0,0,0')
SHAPES = {
    '20x9': PHONE,
    '16x9': dict(size='1920x1080', given='--touch-screen=420'),
    '4x3': dict(size='2048x1536', given='--touch-screen=264'),
}
BUTTONS = dict(triangle=0x1000, circle=0x2000, cross=0x4000, square=0x8000, l1=0x400, l2=0x100, r1=0x800, r2=0x200, select=1, start=8)


class Phone(deck.Game):
    """the program on a screen that takes fingers"""

    def __init__(self, title, *options, shape=PHONE, **more):
        super().__init__(title, shape['given'], '--states=%s' % (OUT / (title + '-states')), '--settings=none' if not any(o.startswith('--settings') for o in options) else '--log=sys,pad', *options,
                         size=shape['size'], **more)

    def places(self):
        self.wait('touch: ', limit=30)
        line = [line for _, line in self.lines if 'touch: ' in line and ' pad ' in line][-1]
        return {name: (int(x), int(y)) for name, x, y in re.findall(r' (\w+) (\d+),(\d+)', line)}

    def finger(self, what, x, y, number=1):
        return self.tell('finger %s %d %d %d' % (what, number, x, y))

    def tap(self, x, y, seconds=0.06, number=1):
        start = self.finger('down', x, y, number)
        time.sleep(seconds)
        self.finger('up', x, y, number)
        return start

    def press(self, name, seconds=0.06):
        return self.tap(*self.places()[name], seconds)

    def tap_menu(self, x, y):
        """a place of the port's menus, in their 320 x 240"""
        w, h = map(int, re.search(r'touch: (\d+)x(\d+)', '\n'.join(line for _, line in self.lines)).groups())
        start = self.tap(( w - h * 4 / 3 ) / 2 + (x + 0.5) * h / 240, (y + 0.5) * h / 240)
        time.sleep(0.25)
        return start

    def shot(self, name):
        path = OUT / (name + '.ppm')
        path.unlink(missing_ok=True)
        self.tell('shot %s' % path)
        end = time.monotonic() + 20
        while not path.exists():
            assert time.monotonic() < end, 'no picture'
            time.sleep(0.02)
        return path


def held(game):
    """what the game has been told of the buttons, from the log: (when, bits)"""
    return [(when, int(line.split()[-1], 16)) for when, line in game.lines if re.search(r'buttons [0-9A-F]{4,}$', line)]


def standing(title, *options, scene=0, slot=2, swap=None, **more):
    play = 'port/tests/touch/scene.play'
    if swap:                                        # the player's own buttons
        others.OUT = OUT
        play, options = others.moved_play(title, play, swap), (*options, *others.given(swap))
    game = Phone(title, *options, play='%s,scene=%d,slot=%d' % (play, scene, slot), card=deck.copy_card(title), **more)
    game.wait('it stands', limit=60)
    return game


def picture_of(game, name):
    """a picture of the window, half as large, as a PNG"""
    path = game.shot(name)
    data = path.read_bytes()
    w, h = map(int, data[:20].split(b'\n')[1].split())
    dots = data[-w * h * 3:]
    rows = [b''.join(dots[(y * w + x) * 3:(y * w + x) * 3 + 3] for x in range(0, w, 2)) for y in range(0, h, 2)]
    write_png(OUT / (name + '.png'), w // 2, h // 2, rows)
    path.unlink()


def write_png(path, w, h, rows):
    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
                     + chunk(b'IDAT', zlib.compress(b''.join(b'\0' + row for row in rows), 6)) + chunk(b'IEND', b''))


# ===== The checks =====

def alone():
    program = '/tmp/touch_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O1', '-g', '-Wall', '-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-o', program,
                    'port/tests/touch_test.c', 'port/sys/buttonart.c', '-lm'], check=True)
    done = subprocess.run(['timeout', '100', program], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = done.stdout.decode().rstrip()
    assert done.returncode == 0, text
    return text.lstrip()


def fingers():
    game = standing('fingers')
    try:
        places = game.places()
        assert len(places) == 14, 'only ' + ' '.join(places)
        for seconds in 0.3, 0.005:                                      # a slow one, and one shorter than a frame
            for name, bits in BUTTONS.items():
                if name in ('start', 'select'):
                    continue
                start = game.tap(*places[name], seconds)
                down = game.wait('buttons %04X' % bits, start, 2)
                up = game.wait('buttons 0000', down, 2)
                assert up - down > 0.03 and up - start < seconds + 0.3, '%s: held for %.0f ms' % (name, 1000 * (up - down))
                time.sleep(0.05)
        x, y = places['pad']
        start = game.finger('down', x - 100, y)
        for bits, dx, dy in (0x80, -100, 0), (0x90, -80, -80), (0x10, 0, -100), (0x30, 80, -80), (0x20, 100, 0), (0x40, 0, 100):
            start = game.finger('move', x + dx, y + dy)
            game.wait('buttons %04X' % bits, start - 0.1, 2)
            time.sleep(0.12)
        start = game.finger('down', *places['cross'], 2)                # and another thumb beside it
        game.wait('buttons 4040', start, 2)
        game.finger('up', x, y)
        game.wait('buttons 4000', start, 2)
        start = game.finger('up', *places['cross'], 2)
        game.wait('buttons 0000', start, 2)
        time.sleep(0.2)
        before = len(held(game))
        game.tap(1200, 540)
        game.finger('down', 1200, 540)
        for name in places:
            game.finger('move', *places[name])
        game.finger('up', *places['cross'])
        time.sleep(0.3)
        assert len(held(game)) == before, 'a finger on the picture presses'
        start = game.press('speed')
        game.wait('fast forward: on', start, 3)
        time.sleep(0.2)
        start = game.press('speed')
        game.wait('fast forward: off', start, 3)
        start = game.press('save')
        game.wait('quick: kept', start, 5)
        time.sleep(1)
        start = game.press('save', 1.5)
        game.wait('quick: Quick loaded', start, 5)
        game.end()
    finally:
        game.stop()
    return 'ten buttons, each held for as long as the finger and at least for 50 ms; six ways, two thumbs, the speed and the quick save; one on the picture does nothing'


def comes():
    game = standing('comes')
    try:
        game.wait('touch buttons: shown')
        start = game.tell('remote')
        game.wait('controller: ', start)
        time.sleep(0.5)
        assert not any('not shown' in line for _, line in game.lines), 'a remote control takes them away'
        game.tell('unplug')
        time.sleep(0.3)
        x, y = game.places()['cross']
        for _ in range(2):
            start = game.finger('down', x, y)
            game.wait('buttons 4000', start, 2)
            start = game.tell('plug')
            game.wait('touch buttons: not shown', start, 2)
            game.wait('buttons 0000', start, 2)
            game.finger('up', x, y)
            time.sleep(0.2)
            before = len(held(game))
            game.tap(x, y)
            time.sleep(0.3)
            assert len(held(game)) == before, 'buttons that are not there press'
            start = game.tell('button 0 1')
            game.wait('buttons 4000', start, 2)
            game.tell('button 0 0')
            time.sleep(0.1)
            start = game.tell('unplug')
            game.wait('touch buttons: shown', start, 2)
        game.end()
    finally:
        game.stop()
    for mode, wanted in ('always', True), ('never', False):
        game = standing('comes-' + mode, '--touch=' + mode)
        try:
            game.tell('plug')
            time.sleep(1)
            said = [line for _, line in game.lines if 'touch buttons: ' in line]
            assert ('shown' in said[-1] and 'not' not in said[-1] if said else False) == wanted, '%s: %s' % (mode, said)
            game.end()
        finally:
            game.stop()
    return 'gone with a controller, back without; a finger that holds a button then lets go of it; a remote control is none; always; never'


def menu():
    return '; '.join(one_menu(kind) for kind in ('usual', 'letters', 'shoulders'))


def one_menu(kind):
    swap = others.SWAPS.get(kind, {})
    title = 'menu-' + kind
    path = OUT / (title + '.txt')
    path.write_text('volume = 10\n')
    game = standing(title, '--settings=%s' % path, swap=swap)
    try:
        start = game.press('settings')
        game.wait('the menu opens', start, 3)
        time.sleep(0.4)
        picture_of(game, title + '-1')
        cancel = swap.get('circle', 'circle')
        for _ in range(2):                                              # "Save states": the first tap goes there, the second one opens it
            game.tap_menu(100, 67)
        picture_of(game, title + '-2')
        game.press(cancel)
        time.sleep(0.3)
        game.tap_menu(100, 147)                                         # "Black strips"
        game.tap_menu(195, 147)                                         # its value: the next one
        game.tap_menu(160, 173)                                         # the arrow below: further down
        picture_of(game, title + '-3')
        for _ in range(2):
            game.tap_menu(274, 18)                                      # R1 in the title: the next page
        picture_of(game, title + '-4')
        assert game.program.poll() is None
        start = game.press(cancel)
        game.wait('the game goes on', start, 3)
        game.end()
    finally:
        game.stop()
    chosen = re.findall(r'^strips = (\w+)', path.read_text(), re.M)
    assert chosen and chosen[0] != 'original', '%s: the file has %s' % (kind, path.read_text())
    return '%s: strips = %s' % (kind, chosen[0])


def same():
    ways = dict(without=[], never=['--touch=never'], alone=['--touch=alone'], always=['--touch=always'])

    def one(way):
        title, given = 'same-' + way, ways[way]
        shape = PHONE if given else dict(size=PHONE['size'], given='--log=sys')
        name = OUT / title
        game = Phone(title, '--fast', '--no-sound', *given, shape=shape, play='port/tests/touch/same.play,slot=2,name=%s' % name, card=deck.copy_card(title))
        try:
            if way == 'alone':
                game.tell('plug')
            game.program.wait(110)
            log = game.save()
        finally:
            game.stop()
        assert game.program.returncode == 0, way + ': ' + log[-300:]
        return Path(str(name) + '.ram').read_bytes(), Path(str(name) + '.png').read_bytes(), 'touch buttons: shown' in log

    with ThreadPoolExecutor(2) as pool:
        found = dict(zip(ways, pool.map(one, ways)))
    for way in 'never', 'alone', 'always':
        differ = [i for i, (a, b) in enumerate(zip(found['without'][0], found[way][0])) if a != b]
        assert not differ, '%s: %d bytes of memory differ, the first at 0x%08X' % (way, len(differ), 0x80000000 + differ[0])
        assert found[way][1] == found['without'][1], way + ': another picture'
    assert found['always'][2] and not found['never'][2], 'not shown, or shown'
    # and the window itself: the field moves, so some of its pictures are looked for in the other
    seen = {}
    for way in 'without', 'never', 'alone':
        shape = PHONE if ways[way] else dict(size=PHONE['size'], given='--log=sys')
        game = standing('same-window-' + way, *ways[way], shape=shape)
        try:
            if way == 'alone':
                game.tell('plug')
                time.sleep(0.5)
            seen[way] = {game.shot('same-' + way).read_bytes() for _ in range(40)}
            game.end()
        finally:
            game.stop()
        assert seen['without'] & seen[way], way + ': no picture of the window is one without the buttons'
    return 'memory and picture after a walk, a battle and the menu; %d of %d pictures of the window without a controller\'s need are found again' % (
        len(seen['never'] & seen['without']), len(seen['never']))


def pictures():
    scenes = ('field', 0, 2), ('battle', 1, 9), ('menu', 2, 2), ('name', 3, 2), ('saves', 4, 2)

    def one(job):
        shape, (scene, number, slot) = job
        title = '%s-%s' % (shape, scene)
        game = standing(title, shape=SHAPES[shape], scene=number, slot=slot)
        try:
            game.wait('touch buttons: shown')
            time.sleep(0.5)
            if scene == 'field':
                x, y = game.places()['pad']
                game.finger('down', x + 60, y - 60)
                game.finger('down', *game.places()['circle'], 2)
                time.sleep(0.3)
            picture_of(game, title)
            game.end()
        finally:
            game.stop()

    jobs = [(shape, scene) for shape in SHAPES for scene in scenes]
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(one, jobs))
    return '%d in %s' % (len(jobs), OUT)


CHECKS = [alone, fingers, comes, menu, same, pictures]


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    deck.build_shim()
    failed = 0
    for check in [check for check in CHECKS if not names or any(check.__name__.startswith(name) for name in names)]:
        try:
            good, text = True, check()
        except AssertionError as error:
            good, text = False, str(error)
        print('%-10s %s %s' % (check.__name__, 'ok:' if good else 'FAILS:', text), flush=True)
        failed += not good
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
