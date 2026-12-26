#!/usr/bin/env python3
"""quicksave.py -- quick save and quick load: one save state more, on buttons; a minute with JOBS=6

    port/pk port/tests/quicksave.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else four).

    both        L3 pressed saves, held loads, let go in between it does neither; both sticks open the port's menu and do neither, whichever comes
                first; F5 and F9; what is held at the load does not reach the game before it is let go. The leader stands where the state was made, the card is
                as it was, and there is one file
    own         a button that only saves does so however long it is held, one that only loads does it at the press; the game does not get them, but
                it gets the only button of an action, and all six on the way to the title. What the maps or the speed have in an
                older settings.txt is theirs
    refused     on the title, in a film and on the screens of the memory card: it says so. From the title a quick save is loaded
    replaced    a second one takes the first one's place; when it cannot be written, the first is whole and is loaded. One that is still being written
                when the program ends is whole too
    damaged     files as in states.py, and one with other mods: the word sends the player to the page, and the game goes on
    battle      in the middle of a turn, at 1 x and 4 x, and beside fast forward: whenever it is loaded, the same turn comes after it
    page        on the page "Save states" it stands before a newer state, is loaded, overwritten and deleted there, and is not one of the 40
    rows        the rows in "Controller Config.": the two share a button, no other row does; the file has them, and they work
    signs       the bar and the words at 4:3, 16:10 and 21:9, on the field and in a battle: nothing else differs from the picture without, and
                they lie on no map; and no picture in a file has them

By the real clock, one after the other:

    smooth      in a window, a battle at 60 fps: no picture comes later for a quick save, and what the copy costs

What it writes goes to build/port/quicksave/ (never into git); sheet.png has the pictures.
"""
import os
import re
import shutil
import statistics
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import battlespeed                                  # noqa: E402
import compare                                      # noqa: E402
import deck                                         # noqa: E402
import forward                                      # noqa: E402
import patches                                      # noqa: E402
import quickbattle                                  # noqa: E402
import states                                       # noqa: E402
from deck import PROGRAM                            # noqa: E402
from resolution import BEST, CARD, FIELD, read      # noqa: E402

OUT = Path('build/port/quicksave')
PLAYS = 'port/tests/quicksave/'
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 4)))
SAVED, LOADED, NONE, LATER, PAGE = 'Quick saved', 'Quick loaded', 'No quick save', 'Not now', 'Look at the page Save states'


def folder_of(title):
    folder = OUT / title
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    return folder


def run(title, play, *options, folder=None, card=CARD, slot=FIELD, start='--skip-intro', limit=100, program=PROGRAM, **names):
    """without a window; gives (the log, the folder of its states)"""
    copy, folder = OUT / (title + '.mcd'), folder or folder_of(title)
    shutil.copy(card, copy)
    names = dict(names, slot=slot, name=OUT / title)
    done = subprocess.run(['timeout', str(limit), program, '--headless', '--fast', start, '--log=sys', '--card2=none', '--card1=%s' % copy,
                           '--states=%s' % folder, '--play=%s%s,%s' % (PLAYS, play, ','.join('%s=%s' % pair for pair in names.items())), *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    same = copy.read_bytes() == Path(card).read_bytes()
    copy.unlink()
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    assert same, title + ': the memory card has changed'
    return log, folder


def words(log):
    """[(what the script had said last, what the player reads)]; of a quick save, when it was kept: the word comes when the file is there"""
    found, part, kept = [], None, None
    for said, isKept, word in re.findall(r'port play: (.*)|quick: (kept)|sys +quick: ([A-Z].*)', log):
        part = said or part
        kept = part if isKept else kept
        if word:
            found.append((kept if word == SAVED else part, word))
    return found


def expect(title, log, *want):
    assert words(log) == list(want), '%s: %s' % (title, words(log))


# ===== The buttons =====

def both():
    log, folder = run('both', 'both.play')
    expect('both', log, ('nothing there', NONE), ('save', SAVED), ('load', LOADED), ('keys', SAVED), ('keys', LOADED))
    assert log.count('settings: the menu opens') == 2, 'the menu opened %d times' % log.count('settings: the menu opens')
    assert [path.name for path in folder.iterdir()] == ['quick.wastate'], 'the files: %s' % list(folder.iterdir())
    return 'pressed, held, let go in between, with the other stick, F5 and F9'


def own():
    def one(job):
        title, options, quick, want = job
        log, _ = run('own-' + title, 'own.play', *options, quick=quick)
        expect(title, log, *want)

    def file(name, text):
        path = OUT / (name + '.txt')
        path.write_text(text + '\n')
        return '--settings=%s' % path

    free = '--speed-button=none'
    list(POOL.map(one, (
        ('usual', (free,), 0, (('l3', SAVED), ('l3 long', LOADED))),
        ('save', (free, '--quick-load-button=none'), 0, (('l3', SAVED), ('l3 long', SAVED))),
        ('load', (free, '--quick-load-button=r3'), 0, (('l3', SAVED), ('l3 long', SAVED), ('r3', LOADED))),
        ('r2', (free, '--quick-save-button=r2', '--quick-load-button=r3'), 1,
         (('r2', SAVED), ('r3', LOADED), ('all six', SAVED))),      # (R2 comes before the last four there)
        ('square', (free, '--quick-save-button2=square'), 0, (('l3', SAVED), ('l3 long', LOADED))),
        ('map', (file('own-map', 'mapbutton = l3'),), 0, ()),
        ('speed', (file('own-speed', 'speedbutton = l3'),), 0, ()),
        ('older', (file('own-older', 'speedbutton = back1\nforward = 2'),), 0, (('l3', SAVED), ('l3 long', LOADED))))))
    return 'at the press, however long; the game\'s own, the maps\' and the speed\'s stay that'


# ===== Where it does not work =====

def refused():
    log, folder = run('refused', 'refused.play', start='--intro', there=0)
    expect('no file', log, ('film', LATER), ('film again', LATER), ('title', LATER), ('title again', NONE), ('cards', LATER))
    assert not list(folder.iterdir()), 'there is a file'
    _, folder = run('refused-made', 'both.play')
    log, _ = run('refused-there', 'refused.play', start='--intro', there=1, folder=folder)
    expect('from the title', log, ('film', LATER), ('film again', LATER), ('title', LATER), ('title again', LOADED))
    assert 'the game\'s program is started for it' in log, 'the title goes on'
    return 'films, the title, the memory card; from the title it is loaded'


def replaced():
    log, folder = run('replaced', 'replaced.play', want=2)
    assert [word for _, word in words(log)][:3] == [SAVED, SAVED, LOADED], words(log)

    # by the real clock, and with a folder where the second file is to be made; it is away again for the third, right before the end
    folder = folder_of('replaced-not')
    copy = OUT / 'replaced-not.mcd'
    shutil.copy(CARD, copy)
    game = subprocess.Popen([PROGRAM, '--headless', '--skip-intro', '--log=sys', '--card2=none', '--card1=%s' % copy, '--states=%s' % folder,
                             '--play=%sreplaced.play,slot=%d,want=1' % (PLAYS, FIELD)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log, first = '', None
    for line in game.stdout:
        log += line.decode('latin1')
        if 'quick: Quick saved' in log and not first:
            (folder / 'quick.wastate.tmp').mkdir()
            first = (folder / 'quick.wastate').read_bytes()
        if 'quick: Quick loaded' in log and (folder / 'quick.wastate.tmp').is_dir():
            (folder / 'quick.wastate.tmp').rmdir()
    (OUT / 'replaced-not.log').write_text(log)
    copy.unlink()
    assert game.wait() == 0, 'exit %d: %s' % (game.returncode, log[-300:])
    said = [word for _, word in words(log)]
    assert 3 <= len(said) <= 4 and said[0] == SAVED and said[1].startswith('Not saved: ') and said[2] == LOADED, said
    last = (folder / 'quick.wastate').read_bytes()
    wrong = 'the same as the first' if last == first else whole(('last', last, None), 'replaced-last')
    assert not wrong, 'the one at the end: ' + wrong
    return 'the second one; "%s" leaves the first' % said[1]


def whole(case, title):
    """what is wrong with how the game takes such a file, or ''"""
    name, data, says = case
    folder = folder_of(title)
    (folder / 'quick.wastate').write_bytes(data)
    log, _ = run(title, 'bad.play', folder=folder) if says else run(title, 'refused.play', folder=folder, start='--intro', there=1)
    said = [word for _, word in words(log)]
    want = [PAGE, SAVED, LOADED] if says else [LATER] * 3 + [LOADED]
    shutil.rmtree(folder)
    return '' if said == want and (not says or says in log) else '%s: %s' % (name, said)


def damaged():
    _, folder = run('damaged', 'both.play')
    good = (folder / 'quick.wastate').read_bytes()
    chosen = [case for case in states.cases(good) if case[2]]
    wrong = list(filter(None, POOL.map(lambda case: whole(case, 'damaged-' + case[0]), chosen)))
    assert not wrong, '; '.join(wrong)
    whole_ones = [case for case in states.cases(good) if not case[2]][:2]
    wrong = list(filter(None, POOL.map(lambda case: whole(case, 'damaged-' + case[0]), whole_ones)))
    assert not wrong, '; '.join(wrong)
    # made without mods, and now there is one
    disc = patches.Disc()
    at = disc.read('EXE/WILDARMS.EXE').index(b'Heal Berry')
    mods = folder_of('damaged-mods')
    (mods / 'berry.ppf').write_bytes(patches.ppf1(disc.raw_changes('EXE/WILDARMS.EXE', [(at, b'M')])))
    log, _ = run('damaged-other', 'bad.play', '--mods=%s' % mods, '--mod=berry.ppf', folder=folder)
    assert [word for _, word in words(log)] == [PAGE, SAVED, LOADED] and 'not loaded: other mods' in log, words(log)
    return '%d kinds of files, and one made with other mods: "%s"' % (len(chosen), PAGE)


# ===== In a battle =====

def battle():
    def one(job):
        speed, late, _ = job
        title = 'battle-%d-%02d-%d' % job
        log, _ = run(title, 'turn.play', '--battle-speed=%d' % speed, card=BEST, slot=0, late=late)
        assert [word for _, word in words(log)] == [SAVED, LOADED, SAVED, LOADED], '%s: %s' % (title, words(log))
        path = OUT / (title + '.dump')
        data = path.read_bytes()
        path.unlink()
        return [data], [], [], 'end after 0'

    found = list(POOL.map(one, [(1, 20, 0), (1, 20, 1), (1, 20, 2), (1, 75, 0), (4, 20, 0), (4, 75, 1), (4, 20, 1), (2, 40, 0)]))
    forward.compare_scene('the turn', found[:3], found[3:])
    log, _ = run('battle-forward', 'both.play', '--fast-forward=4', '--press=100:tab')
    assert 'speed: 4 x' in log, 'not faster'
    assert [word for _, word in words(log)] == [NONE, SAVED, LOADED, SAVED, LOADED], 'fast forward: %s' % words(log)
    return 'the same turn at 1, 2 and 4 x, soon after and later; and with fast forward on the field'


# ===== What the player sees of it =====

def page():
    log, folder = run('page', 'page.play')
    expect('page', log, (None, SAVED), ('gone', NONE))
    assert 'states: state 41 is taken up' in log, 'another one is loaded'
    assert log.count('quick.wastate written') == 2, 'not overwritten'
    assert [path.name for path in folder.iterdir()] == ['state-01.wastate'], 'the files: %s' % list(folder.iterdir())
    compare.sheet(OUT / 'sheet-page.png', 4, *(OUT / ('page-%s.png' % name) for name in ('new', 'quick', 'choice', 'deleted')))
    return 'first, though it is older; loaded, overwritten and deleted there'


def rows():
    file = OUT / 'rows.txt'
    file.unlink(missing_ok=True)
    log, _ = run('rows', 'rows.play', '--settings=%s' % file)
    want = ['speedbutton = rctrl', 'quicksavebutton2 = back1', 'quickloadbutton = r3']
    assert sorted(battlespeed.lines(file)) == sorted(want), 'the file: %s' % battlespeed.lines(file)
    expect('rows', log, ('l3', SAVED), ('r3', LOADED), ('back1', SAVED), ('f9', LOADED))
    compare.sheet(OUT / 'sheet-rows.png', 3, *(OUT / ('rows-%d.png' % number) for number in (1, 2, 3)))
    return 'L3 for both, or each its own; what the other row still has is given to no third'


NO_BUTTONS = ['--quick-%s=none' % name for name in ('save-button', 'save-button2', 'load-button', 'load-button2')]
SHAPES = {'4x3': (), '4x3-map': ('--small-map=lowerright', '--map-count', '--map-chests'), '16x10': ('--aspect=16:10', '--small-map=lowerleft'),
          '16x10-3x': ('--aspect=16:10', '--resolution=3', '--fill-strips', '--battle-speed=3'),
          '21x9-4x': ('--aspect=screen', '--screen=3440x1440', '--resolution=4', '--small-map=lowerright')}
PICTURES = {'none': 13, 'saved': 11, 'bar': 10, 'menu': 10, 'turn': 11}         # the letters of the longer line


def picture_of(path):
    """the one in the file, its rows"""
    data = path.read_bytes()
    w, h = struct.unpack_from('<2I', data, states.PICTURE_W * 4)
    return [data[states.HEAD_BYTES + y * w * 3:states.HEAD_BYTES + (y + 1) * w * 3] for y in range(h)]


def signs():
    jobs = [(shape, on) for shape in SHAPES for on in (0, 1)]

    def one(job):
        shape, on = job
        return run('signs%d-%s' % (on, shape), 'signs.play', *SHAPES[shape], *([] if on else NO_BUTTONS))[1]

    folders = dict(zip(jobs, POOL.map(one, jobs)))
    for shape in SHAPES:
        by, isMap = int(shape[-2]) if shape.endswith('x') else 1, 'lowerright' in ' '.join(SHAPES[shape])
        for name in (*PICTURES, 'field'):
            with_it, without = (read(OUT / ('signs%d-%s-%s.png' % (on, shape, name))) for on in (1, 0))
            box, where = battlespeed.box_of(with_it, without), '%s, %s' % (shape, name)
            if name == 'field':
                assert not box, '%s: something is left: %s' % (where, box)
                continue
            assert box, where + ': there is nothing'
            wide, width, high = PICTURES[name] * 7 + 8, len(with_it[0]) // 3 // by, len(with_it) // by
            left = 12 if isMap and name in ('none', 'saved', 'bar') else width - 12 - wide
            tall = 26 if name in ('bar', 'menu') else 20
            bottom = 206 - (240 - high) // 2
            want = left, left + wide - 1, bottom - tall, bottom - 1
            assert [at // by for at in box] == list(want), '%s: at %s, not %s' % (where, [at / by for at in box], want)
    # the word of the first one was on the screen when the second one was made, in the menu, which stands still
    kept = [run('signs-kept%d' % late, 'kept.play', late=late)[1] / 'quick.wastate' for late in (0, 1)]
    first, second = (picture_of(path) for path in kept)
    corner = [[row[330:] for row in picture[90:]] for picture in (first, second)]
    assert corner[0] == corner[1], 'the word is in the picture of the file'
    compare.sheet(OUT / 'sheet.png', 5, *(OUT / ('signs1-%s-%s.png' % (shape, name)) for shape in ('4x3', '4x3-map', '16x10') for name in PICTURES))
    return 'at %s: in the lower right corner, or left when the map is there; not in the file' % ', '.join(SHAPES)


# ===== By the real clock =====

def smooth_pair():
    """(pictures, which of them came late, what each copy cost) without a quick save and with five"""
    found = []
    for title, press in ('smooth-without', 0), ('smooth-with', 1):
        card, folder = OUT / (title + '.mcd'), folder_of(title)
        shutil.copy(BEST, card)
        game = deck.Game(title, '--log=win,sys', '--sixty', '--states=%s' % folder, '--resolution=3',
                         play=PLAYS + 'smooth.play,slot=0,press=%d' % press, card=card, hz=60, draw='none')
        try:
            game.program.wait(120)
            time.sleep(0.2)
        finally:
            game.stop()
        log = game.save()
        part = log[log.index('play: begin'):log.index('play: over')]
        shown = [int(blank) for blank in re.findall(r'blank (\d+) shown at', part)]
        late = [b - a for a, b in zip(shown, shown[1:]) if b - a > 1]
        cost = [int(us) for us in re.findall(r'quick: kept, (\d+) us', log)]
        assert len(cost) == 5 * press, 'kept %d times' % len(cost)
        found.append((len(shown), late, cost))
    return found


def smooth():
    for _ in range(3):                              # (other work on the machine makes pictures late now and then, in either run)
        (_, usual, _), (count, late, cost) = smooth_pair()
        if len(late) <= len(usual):
            break
    else:
        assert False, '%d steps of more than a vertical blank, %d without a quick save' % (len(late), len(usual))
    return '%d pictures, %d of them late, %d without; the copy takes %.1f ms, the first %.1f' % (
        count, len(late), len(usual), statistics.median(cost) / 1000, cost[0] / 1000)


CHECKS = both, own, refused, replaced, damaged, battle, page, rows, signs, smooth


def main():
    names = sys.argv[1:]
    for folder in OUT, quickbattle.OUT, states.OUT:
        folder.mkdir(parents=True, exist_ok=True)
    forward.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
    failed = done = 0
    for check in CHECKS:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-12sok: %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            print('%-12sFAILS: %s' % (check.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
