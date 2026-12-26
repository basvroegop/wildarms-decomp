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
    letters     Nintendo's controllers and an AYN Thor go by the letters, all others by the places, whatever symbols are chosen: what each of
                the four buttons gives, and the symbols in "Controller Config.", the settings menu and the title that go with it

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
SETS = 'playstation', 'ps5', 'xbox', 'deck', 'nintendo', 'keyboard'
KINDS = {**{name: ('--buttons=' + name,) for name in (*SETS[1:], 'auto')},
         'xbox at 16:9, 4 x': ('--buttons=xbox', '--aspect=16:9', '--resolution=4')}
POOL = ThreadPoolExecutor(8)
# without the buttons of "Speed" and of quick save and load: those are drawn in dots, not with a picture from video memory, and R3 is
# RS on another controller
SCENES['controller'] = (PLAYS + 'controller.play,slot=0,name=$', BEST, (300, 360, 400, 440, 480), '--skip-intro', '--speed-button=none',
                        '--speed-button2=none', '--quick-save-button=none', '--quick-save-button2=none', '--quick-load-button=none',
                        '--quick-load-button2=none')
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
CONTROLLER = [(148 + 64 * column, 42 + 13 * row, 196 + 64 * column, 54 + 13 * row)
              for column in range(2) for row in range(10)]
CONTROLLER.append((36, 205, 284, 217))                      # the line that says what the buttons do
TITLE = [(144, 392, 370, 410), (32, 450, 100, 478), (206, 450, 244, 478)]    # the line and its shadow; triangle for the port's settings, square for the save states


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
        for picture, area in ('0', CONTROLLER), ('1', CONTROLLER), ('2', []), ('3', []), ('title', TITLE), ('dark', TITLE[1:]):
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
    row = settings.line_of('buttons')

    def one(times):
        title = 'change-%d' % times
        run(title, 'change.play,row=%d,times=%d' % (row, times))
        return title

    titles = list(POOL.map(one, range(1, len(SETS))))
    for times, title in enumerate(titles, 1):
        for picture, name in ('before', 'playstation'), ('after', SETS[times]), ('back', 'playstation'):
            wrong = others('%s-%s.png' % (title, picture), 'place-%s-0.png' % name)
            # the options' own windows behind it, with their moving parts, are at another moment
            wrong = [dot for dot in wrong if any(x0 <= dot[0] < x1 and y0 <= dot[1] < y1 for x0, y0, x1, y1 in CONTROLLER)]
            assert not wrong, '%s: %s is not as with %s from the start, at %s' % (title, picture, name, wrong[:3])
    return 'all %d sets, and back' % (len(SETS) - 1)


# ===== The controllers =====

PADS = [('plug 054c 0ce6 DualSense', 'PlayStation 5'), ('plug 057e 2009 Nintendo Switch Pro Controller', 'Nintendo'),
        ('plug 045e 028e Xbox 360 Controller', 'Xbox'), ('plug 28de 1205 Steam Deck Controller', 'Steam Deck'),
        ('plug 28de 11ff Steam Virtual Gamepad', 'Steam Deck'), ('plug 054c 09cc DualShock 4', 'PlayStation'),
        ('plug 1234 5678 Some controller', 'Xbox'),
        ('plug 2020 0111 Odin Controller', 'Nintendo'), ('plug 2020 0112 Odin as an X-one', 'Nintendo, by the places')]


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
    files = dict(zip(('PlayStation', 'PlayStation 5', 'Xbox', 'Steam Deck', 'Nintendo, by the places', 'keyboard'), SETS))
    for name, picture in seen:
        if name == 'Nintendo':                              # with the letters on other buttons: see letters
            continue
        wrong = [dot for dot in others(picture + '.png', 'place-%s-0.png' % files[name])
                 if any(x0 <= dot[0] < x1 and y0 <= dot[1] < y1 for x0, y0, x1, y1 in CONTROLLER)]
        assert not wrong, '%s, %s: other symbols on the screen, at %s' % (picture, name, wrong[:3])
    return ', '.join(name for name, _ in seen)


# how the rows of "Controller Config." look with Nintendo's own controller, by the rows with Nintendo's symbols on another one, where
# the letters go by the places: Menu X, Tools Y, Accept B, Cancel A, Role, Dash B
BY_LETTER = 1, 0, 3, 2, 4, 3
PRO = 'plug 057e 2009 Nintendo Switch Pro Controller'
# The controls of an AYN Thor: SDL has them with the letters that are printed, so nothing is to be turned, and only the symbols are Nintendo's own.
# By the device's other style they are an Xbox controller, the lower one A, with the same letters printed. (Its name there is "Xbox Wireless
# Controller", but SDL on Linux would give one of that name the buttons of a real one, by other numbers.)
THOR, THOR_XBOX = 'plug 2020 0111 Odin Controller', 'plug 2020 0112 Odin as an X-one'
# the name, the controller, the symbols chosen; whether the letters are shown as on Nintendo's own, whether the port turns SDL's four buttons
LETTERS = [('pro-auto', PRO, 'auto', True, True), ('pro-nintendo', PRO, 'nintendo', True, True), ('pro-xbox', PRO, 'xbox', True, True),
           ('other-nintendo', 'plug 1234 5678 Some controller', 'nintendo', False, False),      # as an Xbox one, with SDL's usual order
           ('deck-nintendo', 'plug 28de 1205 Steam Deck Controller', 'nintendo', False, False),
           ('sony-nintendo', 'plug 054c 0ce6 DualSense', 'nintendo', False, False),
           ('thor-auto', THOR, 'auto', True, False), ('thor-nintendo', THOR, 'nintendo', True, False), ('thor-xbox', THOR, 'xbox', True, False),
           ('thorxbox-auto', THOR_XBOX, 'auto', False, False), ('thorxbox-nintendo', THOR_XBOX, 'nintendo', False, False)]


def white(picture, x0, y0, x1, y1):
    """the letters' dots in a part of a picture"""
    rows = read(OUT / picture)[y0:y1]
    return [(x, y) for y, row in enumerate(rows) for x in range(x1 - x0) if min(row[(x0 + x) * 3:(x0 + x) * 3 + 3]) >= 200]


def letters():
    def one(case):
        title, plug, symbols, own, by_letter = case
        name = 'letters-' + title
        copy = OUT / (name + '.mcd')
        shutil.copy(BEST, copy)
        game = deck.Game(name, '--buttons=' + symbols, play=PLAYS + 'stay.play,slot=0,name=%s' % (OUT / name), card=copy)

        def picture():
            """the first whole one from now on"""
            time.sleep(0.4)
            start = time.monotonic()
            game.wait('picture build', start)
            return re.search(r'letters-[\w-]+', [line for _, line in game.lines if 'picture build' in line][-1])[0] + '.png'

        try:
            game.wait(name + '-0.png')
            game.tell(plug)
            game.wait('controller: ' + plug.split(' ', 3)[3], limit=5)
            config = picture()
            for number in 7, 8:                             # both sticks: the settings menu
                asked = game.tell('button %d 1' % number)
            game.wait('settings: the menu opens', asked, limit=5)       # not the page the script has opened
            for number in 7, 8:
                game.tell('button %d 0' % number)
            game.wait('controller: buttons 0000', time.monotonic() - 0.05, limit=2)
            time.sleep(0.15)                                # what is held as the menu opens does not count
            for _ in range(settings.line_of('buttons')):         # the line that shows the four of them
                game.wait('controller: buttons 0040', game.tell('button 12 1'), limit=2)
                time.sleep(0.05)
                game.wait('controller: buttons 0000', game.tell('button 12 0'), limit=2)
                time.sleep(0.05)
            menu = picture()
            #      below   right   left    above
            codes = ('2000', '4000', '1000', '8000') if by_letter else ('4000', '2000', '8000', '1000')
            for number in 2, 3, 1, 0:
                last = game.wait('controller: buttons ' + codes[number], game.tell('button %d 1' % number), limit=2)
                game.wait('controller: buttons 0000', game.tell('button %d 0' % number), limit=2)
                if codes[number] == '2000':                 # the circle, which goes back, and only that
                    game.wait('settings: the game goes on', last, limit=2)
                else:
                    time.sleep(0.2)
                    gone = any(when > asked and 'settings: the game goes on' in line for when, line in game.lines)
                    assert gone == (number == 0 and not by_letter), 'button %d closes the menu' % number
            game.end()
        finally:
            game.stop()
        if symbols == 'nintendo' or symbols == 'auto':
            for row in range(6):
                area, usual = CONTROLLER[row], CONTROLLER[BY_LETTER[row] if own else row]
                assert white(config, *area) == white('place-nintendo-0.png', *usual), '%s: row %d of %s' % (title, row, config)
        else:
            wrong = [dot for dot in others(config, 'place-%s-0.png' % symbols)
                     if any(x0 <= dot[0] < x1 and y0 <= dot[1] < y1 for x0, y0, x1, y1 in CONTROLLER)]
            assert not wrong, '%s: other symbols, at %s' % (config, wrong[:3])
        faces = [white(menu, 174 + 18 * i, 8, 174 + 18 * i + 14, 26) for i in range(4)]
        return title, faces

    def title_screen():
        copy = OUT / 'letters-title.mcd'
        shutil.copy(BEST, copy)
        game = deck.Game('letters-title', '--buttons=auto', '--intro', '--play=%stitle.play,name=%s' % (PLAYS, OUT / 'letters'),
                         card=copy)
        try:
            game.tell(PRO)
            game.wait('letters-title.png', limit=120)
            time.sleep(0.2)
            game.end()
        finally:
            game.stop()
        # those two go by the letters: triangle's place is an X, and here Y; square's a Y, and here X
        wrong = [dot for dot in others('letters-title.png', 'place-nintendo-title.png') if not any(x0 <= dot[0] < x1 and y0 <= dot[1] < y1 for x0, y0, x1, y1 in TITLE[1:])]
        assert not wrong, 'the title has another symbol'

    first = POOL.submit(title_screen)
    faces = dict(POOL.map(one, LETTERS))
    first.result()
    place = faces['other-nintendo']                          # triangle, circle, cross, square: X A B Y
    assert all(place) and len(set(map(tuple, place))) == 4, 'the four symbols of the settings menu are not found'
    for title, _, symbols, own, _ in LETTERS:
        if symbols != 'xbox':
            assert faces[title] == ([place[3], place[2], place[1], place[0]] if own else place), title + ': the settings menu'
    return ', '.join(title for title, *_ in LETTERS) + ' and the title'


def sheet():
    names = ['place-%s-%s.png' % (name, picture) for picture in ('0', '1') for name in SETS]
    names += ['change-%d-menu.png' % n for n in range(1, len(SETS))] + ['place-ps5wide-1.png']
    compare.sheet(OUT / 'sheet.png', len(SETS), *[OUT / name for name in names if (OUT / name).exists()])
    names = ['place-%s-title.png' % name for name in SETS]
    compare.sheet(OUT / 'titles.png', 3, *[OUT / name for name in names if (OUT / name).exists()])


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
    checks = (same_controller, same_prompt, same_menus, same_battle, same_save, places, change, pads, letters)
    failed = done = 0
    for check in checks:                                    # places first makes the pictures the last three compare with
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
