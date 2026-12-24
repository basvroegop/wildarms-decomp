#!/usr/bin/env python3
"""buttons.py -- the option "Button symbols": other pictures, and the same game; eight runs at a time, about three minutes

    port/pk port/tests/buttons.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    same_...    a play with each set, with Xbox's at 16:9 and four times as fine, and with "Automatic": the console's video memory, its
                whole memory, the calls of the libraries and the length are those of the PlayStation's set. In "Controller Config."
                with all ten buttons, the title, and scenes of resolution.py without a symbol
    places      both places with each set: nothing else in the picture has changed; at 4 x they are the same dots; in a wide
                picture they are there too
    change      another set from the settings menu while the symbols are on the screen, and back again
    pads        "Automatic" with a window: controllers of all makes, one after the other, while the symbols are on the screen

What it writes goes to build/port/buttons/ (never into git); sheet.png has both places with every set, and the settings menu.
"""
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import deck                                         # noqa: E402
import resolution                                   # noqa: E402
import settings                                     # noqa: E402
from deck import PROGRAM                            # noqa: E402
from resolution import BEST, SCENES, blocks, read   # noqa: E402

OUT = Path('build/port/buttons')
PLAYS = 'port/tests/buttons/'
SETS = 'playstation', 'xbox', 'deck', 'nintendo', 'keyboard'
KINDS = {**{name: ('--buttons=' + name,) for name in (*SETS[1:], 'auto')},
         'xbox at 16:9, 4 x': ('--buttons=xbox', '--aspect=16:9', '--resolution=4')}
POOL = ThreadPoolExecutor(8)
SCENES['controller'] = PLAYS + 'controller.play,slot=0,name=$', BEST, (300, 360, 400, 440, 480)
SCENES['prompt'] = PLAYS + 'title.play,name=$', BEST, (780, 800, 820, 835, 850, 867), '--intro'


# ===== The same game =====

def same_controller():
    return resolution.same('controller', KINDS)


def same_prompt():
    return resolution.same('prompt', KINDS)


def same_menus():
    return resolution.same('menus', KINDS)


def same_battle():
    return resolution.same('battle', KINDS)


def same_save():
    return resolution.same('save', KINDS)


# ===== The same picture but for the symbols =====

def run(title, play, *options, intro=False, limit=100):
    copy = OUT / (title + '.mcd')
    shutil.copy(BEST, copy)
    done = subprocess.run(['timeout', str(limit), PROGRAM, '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                           '--intro' if intro else '--skip-intro', '--play=%s%s,slot=0,name=%s' % (PLAYS, play, OUT / title), *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, log[-300:])


# where symbols may be, in the console's dots: x0, y0, x1, y1
CONTROLLER = [(136 + 64 * column, 72 + 13 * row, 184 + 64 * column, 84 + 13 * row)
              for column in range(2) for row in range(6)]
TITLE = [(144, 392, 370, 410)]                      # the line and its shadow


def others(one, other):
    """the dots in which two pictures differ"""
    a, b = read(OUT / one), read(OUT / other)
    assert len(a) == len(b) and len(a[0]) == len(b[0]), 'another size'
    return [(x // 3, y) for y, (row, line) in enumerate(zip(a, b)) if row != line
            for x in range(0, len(row), 3) if row[x:x + 3] != line[x:x + 3]]


def places():
    wide = '--aspect=16:9'

    def one(name, more):
        title = 'place-%s%s' % (name, more[0] if more else '')
        options = ['--buttons=' + name, *more[1:]] if more else ['--buttons=' + name]
        run(title, 'controller.play', *options)
        run(title, 'title.play', *options, intro=True)

    kinds = [()] + [('4x', '--resolution=4'), ('wide', wide)]
    list(POOL.map(lambda pair: one(*pair), [(name, more) for name in SETS for more in kinds]))
    count = 0
    for name in SETS[1:]:
        for picture, area in ('0', CONTROLLER), ('1', CONTROLLER), ('2', []), ('3', []), ('title', TITLE), ('dark', []):
            for more, left in ('', 0), ('wide', 0 if picture in ('title', 'dark') else 53):
                dots = others('place-%s%s-%s.png' % (name, more, picture), 'place-playstation%s-%s.png' % (more, picture))
                assert bool(dots) == bool(area), '%s%s %s: %d dots differ' % (name, more, picture, len(dots))
                wrong = [(x, y) for x, y in dots if not any(x0 <= x - left < x1 and y0 <= y < y1 for x0, y0, x1, y1 in area)]
                assert not wrong, '%s%s %s: also at %s' % (name, more, picture, wrong[:3])
                count += 1
        for picture in '0', '1':
            fine, plain = (OUT / ('place-%s%s-%s.png' % (name, more, picture)) for more in ('4x', ''))
            differ, _, dots, by = blocks(fine, plain)
            usual = blocks(*(OUT / ('place-playstation%s-%s.png' % (more, picture)) for more in ('4x', '')))[0]
            assert by == 4 and differ == usual, '%s at 4 x: %d dots differ, %d with the usual symbols' % (name, differ, usual)
    return '%d pairs of pictures: only the symbols differ' % count


def change():
    row = settings.ROWS.index('buttons')

    def one(times):
        title = 'change-%d' % times
        run(title, 'change.play,row=%d,times=%d' % (row, times))
        return title

    titles = list(POOL.map(one, range(1, 5)))
    for times, title in enumerate(titles, 1):
        for picture, name in ('before', 'playstation'), ('after', SETS[times]), ('back', 'playstation'):
            wrong = others('%s-%s.png' % (title, picture), 'place-%s-0.png' % name)
            # the options' own windows behind it, with their moving parts, are at another moment
            wrong = [dot for dot in wrong if any(x0 <= dot[0] < x1 and y0 <= dot[1] < y1 for x0, y0, x1, y1 in CONTROLLER)]
            assert not wrong, '%s: %s is not as with %s from the start, at %s' % (title, picture, name, wrong[:3])
    return 'all four sets, and back'


# ===== The controllers =====

PADS = [('plug 054c 0ce6 DualSense', 'PlayStation'), ('plug 057e 2009 Nintendo Switch Pro Controller', 'Nintendo'),
        ('plug 045e 028e Xbox 360 Controller', 'Xbox'), ('plug 28de 1205 Steam Deck Controller', 'Steam Deck'),
        ('plug 28de 11ff Steam Virtual Gamepad', 'Steam Deck'), ('plug 054c 09cc DualShock 4', 'PlayStation'),
        ('plug 1234 5678 Some controller', 'Xbox')]


def pads():
    copy = OUT / 'pads.mcd'
    shutil.copy(BEST, copy)
    game = deck.Game('pads', '--buttons=auto', play=PLAYS + 'stay.play,slot=0,name=%s' % (OUT / 'pads'), card=copy,
                     env=dict(SteamDeck='1'))
    seen = []
    try:
        game.wait('pads-0.png')
        for plug, name in [(None, 'keyboard'), *PADS, (None, 'keyboard')]:
            now = 'keyboard' if not seen else seen[-1][0]
            if plug:
                game.tell(plug)
                game.wait('controller: ' + plug.split(' ', 3)[3], limit=5)
                time.sleep(0.1)
                found = [line for _, line in game.lines if 'button symbols that suit' in line]
                now = found[-1].rsplit(': ', 1)[1] if found else now
            elif seen:
                time.sleep(0.1)
                now = [line for _, line in game.lines if 'button symbols that suit' in line][-1].rsplit(': ', 1)[1]
            time.sleep(0.6)                                 # two pictures
            pictures = [line for _, line in game.lines if 'picture build' in line]
            seen.append((now, re.search(r'pads-\d+', pictures[-1])[0]))
            assert now == name, '%s: the symbols are %s' % (plug or 'no controller', now)
            if plug:
                game.tell('unplug')
                game.wait('a controller is gone', limit=5)
        game.end()
    finally:
        game.stop()
    files = dict(zip(('PlayStation', 'Xbox', 'Steam Deck', 'Nintendo', 'keyboard'), SETS))
    for name, picture in seen:
        wrong = [dot for dot in others(picture + '.png', 'place-%s-0.png' % files[name])
                 if any(x0 <= dot[0] < x1 and y0 <= dot[1] < y1 for x0, y0, x1, y1 in CONTROLLER)]
        assert not wrong, '%s, %s: other symbols on the screen, at %s' % (picture, name, wrong[:3])
    return ', '.join(name for name, _ in seen)


def sheet():
    names = ['place-%s-%s.png' % (name, picture) for picture in ('0', '1') for name in SETS]
    names += ['change-%d-menu.png' % n for n in range(1, 5)] + ['place-xboxwide-1.png']
    compare.sheet(OUT / 'sheet.png', 5, *[OUT / name for name in names if (OUT / name).exists()])
    names = ['place-%s-title.png' % name for name in SETS]
    compare.sheet(OUT / 'titles.png', 2, *[OUT / name for name in names if (OUT / name).exists()])


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    subprocess.run(['gcc', '-m32', '-shared', '-fPIC', '-O2', '-Wall', '-o', deck.SHIM, 'port/tests/deck_shim.c', '-ldl'],
                   check=True)
    checks = (same_controller, same_prompt, same_menus, same_battle, same_save, places, change, pads)
    failed = done = 0
    for check in checks:                                    # places first makes the pictures the last two compare with
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-16sok: %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            print('%-16sFAILS: %s' % (check.__name__, error), flush=True)
            failed += 1
    sheet()
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
