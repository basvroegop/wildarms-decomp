#!/usr/bin/env python3
"""zoom.py -- the options "Location zoom" and "World map zoom": the field from nearer or farther, and the same game; about 15 minutes

    port/pk port/tests/zoom.py [NAME...] [--all]

NAME picks checks by the start of their names; without one, all of them.

    same_...    the scenes of resolution.py from far and near, in several shapes: the console's video memory, its whole memory, the
                calls of the libraries and the length are the original's
    before      only with BEFORE=FILE, the program as it was before these options: with them off the pictures are the same, dot for dot
    maps        an entrance of each map (--all: every one) from far and near: the same game. The dots of the original's picture lie in the
                other one where the program says that it stands, and when it says that nothing is zoomed the picture is the original's
    menu        the same with the menu open
    effects     the same game with the effects of the maps' own programs (--all: every one)
    steps       each of the six steps in one town: the dots are even, and the farther the more there is to see
    change      the settings menu over the field: each step shows when it closes
    speed       what drawing costs from the farthest, beside the original's, at 16:10 and 3 x with the strips filled

maps and effects need the listings of `tools/dk make maps`. That a save state goes on alike from far is in states.py; the fade into a battle from
far and near in quickbattle.py; the rows of the menu and the file in settings.py.

What it writes goes to build/port/zoom/ (never into git); sheet.png has places from the farthest, as in the original, and from the nearest.
"""
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import deck                                         # noqa: E402
import resolution                                   # noqa: E402
import settings                                     # noqa: E402
import widescreen                                   # noqa: E402
from deck import PROGRAM                            # noqa: E402
from resolution import CARD, FIELD, SCENES, pictures, read, tidy, write        # noqa: E402
from widescreen import CARD_OF_PLACES, effect_jobs, entrances, visit           # noqa: E402

OUT = Path('build/port/zoom')
POOL = ThreadPoolExecutor(8)
ALL = '--all' in sys.argv
STEPS = {'1/2': 1 / 2, '2/3': 2 / 3, 'original': 1, '4/3': 4 / 3, '3/2': 3 / 2, '2': 2}


def zoom(step):
    return '--field-zoom=' + step, '--world-zoom=' + step


FULL = '--aspect=16:10', '--fill-strips', '--resolution=3'
KINDS = {'1/2': zoom('1/2'), '1/2, 16:10, filled, 3 x': (*zoom('1/2'), *FULL), '2/3, 16:9': (*zoom('2/3'), '--aspect=16:9'),
         '3/2, filled': (*zoom('3/2'), '--fill-strips'), '2, 21:9': (*zoom('2'), *widescreen.WIDEST)}


# ===== The same game =====

def same_field():
    return resolution.same('field', KINDS)


def same_walk():
    return resolution.same('walk', KINDS)


def same_menus():
    return resolution.same('menus', KINDS)


def same_battle():
    return resolution.same('battle', KINDS)


def same_wipe():
    return resolution.same('wipe', KINDS)


def same_flight():
    return resolution.same('flight', KINDS)


def same_save():
    return resolution.same('save', KINDS)


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'

    def one(job):
        scene, shape, program = job
        title = 'before-%s-%d-%s' % (scene, len(shape), 'new' if program == PROGRAM else 'old')
        play, card, moments, *more = SCENES[scene]
        option, files = pictures(title, scene)
        copy = OUT / (title + '.mcd')
        shutil.copy(card, copy)
        done = subprocess.run(['timeout', '100', program, '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                               '--play=' + play.replace('$title', title).replace('$', str(OUT / title)), option, *(more or ['--skip-intro']), *shape],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        assert done.returncode == 0, '%s: exit %d' % (title, done.returncode)
        data = [path.read_bytes() for path in files]
        for path in files:
            path.unlink()
        tidy(title)
        return data

    jobs = [(scene, shape) for scene in SCENES for shape in ((), FULL, ('--aspect=16:9', '--resolution=2'))]
    found = list(POOL.map(one, [(*job, program) for job in jobs for program in (old, PROGRAM)]))
    for job, was, now in zip(jobs, found[::2], found[1::2]):
        other = [frame for frame, a, b in zip(SCENES[job[0]][2], was, now) if a != b]
        assert not other, '%s %s: another picture at %s' % (job[0], ' '.join(job[1]), other)
    return '%d pictures of %d scenes in three shapes are the same' % (sum(map(len, found)) // 2, len(SCENES))


# ===== Many places =====

def said_of(lines):
    """for each picture where it stands: (zoom, left, top), or None when it is the original's"""
    found = [re.search(r'zoom (\S+) from (\S+), (\S+)$', line) for line in lines]
    return [tuple(map(float, match.groups())) if match else None for match in found]


def other_dots(usual, rows, view):
    """the share of the original picture's dots that are others in the picture from there. Every dot that both show is looked at, but for
    the edge of the original's, where its figures end; None: the ground's dots are not even there (the world, where the game's own
    view comes nearer), or the two show next to nothing together"""
    by, left, top = view
    fine = len(rows[0]) // 3 // 320                 # the picture is 4:3
    dot = by * fine
    if abs(dot - round(dot)) > 0.01 or not round(dot):
        return None
    count = other = 0
    for y in range(12, len(usual) - 12):
        row = int((y + 0.5 - top) * dot)
        if not 0 <= row < len(rows) or not 12 * fine <= row < (len(rows) // fine - 12) * fine:
            continue
        line, there = usual[y], rows[row]
        for x in range(4, 316):
            column = int((x + 0.5 - left) * dot)
            if 0 <= column < 320 * fine:
                count += 1
                other += line[x * 3:x * 3 + 3] != there[column * 3:column * 3 + 3]
    return other / count if count > 2000 else None


def places(jobs, kinds, frames):
    """jobs: (name, place, what else visit takes)"""
    def one(job):
        name, place, extra = job
        usual, state = visit(name + '-0', CARD_OF_PLACES, 0, place, frames, '--resolution=1', **extra)
        found = []
        for number, options in enumerate(kinds, 1):
            said = []
            shots, other = visit('%s-%d' % (name, number), CARD_OF_PLACES, 0, place, frames, *options, said=said, **extra)
            if usual is None:
                assert shots is None, name + ': ends only without a zoom'
                continue
            assert shots is not None, '%s: %s' % (name, other)
            assert state[0] == other[0], name + ': another video memory'
            here, there = ([line for line in lines if 'resolution: ' not in line] for lines in (state[2], other[2]))
            assert here == there, name + ': another log'
            words = {i // 4 for i in range(len(state[1])) if state[1][i] != other[1][i]} if state[1] != other[1] else set()
            for _ in range(3):
                if words:                           # places of this program's, which are others at each start
                    _, again = visit(name + '-9', CARD_OF_PLACES, 0, place, frames, '--resolution=1', **extra)
                    words -= {i for i in words if again[1][i * 4:i * 4 + 4] != state[1][i * 4:i * 4 + 4]}
            assert not words, '%s: %d words of memory differ, the first at 0x%X' % (name, len(words), min(words) * 4)
            view, rows = said_of(said)[0], shots[0][0]
            share = other_dots(usual[0][0], rows, view or (1, 0, 0))        # the first picture: later the leader walks
            # in a scene the picture is as fine as it was before, and then what turns has finer edges
            assert view or share == 0 or (len(rows) > len(usual[0][0]) and share < 0.1), '%s: not zoomed, and %s of the dots are others' % (name, share)
            found.append((name, view, share))
        return found

    done, wrong = [], []
    for future in [POOL.submit(one, job) for job in jobs]:
        try:
            done += future.result()
        except AssertionError as error:
            wrong.append(str(error))
    assert not wrong, '%d of %d: %s' % (len(wrong), len(jobs), '; '.join(wrong[:20]))
    return done


NEAR_AND_FAR = (*zoom('1/2'), '--resolution=1'), (*zoom('2'), '--resolution=1')


def tell(jobs, frames, most=0.2):
    """most: this share of the pictures may have other dots: a sky, drifting fog, the light round the leader lie on the screen and keep their size"""
    found = places(jobs, NEAR_AND_FAR, frames)
    zoomed = [(name, share) for name, view, share in found if view]
    known = [(name, share) for name, share in zoomed if share is not None]
    other = sorted(((share, name) for name, share in known if share > 0.005), reverse=True)
    text = '%d places from far and near are the same game; %d pictures are as the original\'s, %d zoomed; of %d with even dots %d have others: %s' % (
        len(jobs), len(found) - len(zoomed), len(zoomed), len(known), len(other), ', '.join('%s %.1f %%' % (name, share * 100) for share, name in other[:12]))
    assert len(zoomed) > len(found) / 5, 'hardly any is zoomed: ' + text
    assert len(other) <= len(known) * most, text
    return text


def chosen():
    """one entrance of each map, not always the first"""
    ways = sorted(entrances().items())
    if ALL:
        return ways
    maps = {}
    for way in ways:
        maps.setdefault(way[0][0], []).append(way)
    return [some[number % len(some)] for number, some in maps.items()]


def maps():
    return tell([('map_%d_%d_%d' % where, (*where, direction), {}) for where, direction in chosen()], 150)


def menu():
    jobs = [('menu_%d_%d_%d' % where, (*where, direction), dict(menu=1)) for where, direction in chosen()[::1 if ALL else 3]]
    found = places(jobs, NEAR_AND_FAR, 30)
    return '%d places are the same game' % (len(found) // 2)


def effects():
    jobs = [(name, place, extra) for name, _, _, place, extra in effect_jobs()[::1 if ALL else 7]]
    found = places(jobs, NEAR_AND_FAR, 150)
    return '%d effects and scripts are the same game from far and near' % (len(found) // 2)


# ===== The steps =====

TOWN = 5                                            # a map of which both sides are longer than twice the picture


def steps():
    """in the widest room of a town"""
    where, direction = max((way for way in entrances().items() if way[0][0] == TOWN), key=lambda way: way[0])
    place = (*where, direction)
    usual, _ = visit('steps', CARD_OF_PLACES, 0, place, 0, '--resolution=1')

    def one(step):
        said = []
        shots, _ = visit('steps-' + step.replace('/', '-'), CARD_OF_PLACES, 0, place, 0, *zoom(step), '--resolution=1', said=said)
        return shots[0][0], said_of(said)[0]

    text = []
    for (step, by), (rows, view) in zip(STEPS.items(), POOL.map(one, STEPS)):
        if by == 1:
            assert view is None and rows == usual[0][0], 'the original: %s' % (view,)
            continue
        assert view and abs(view[0] - by) < 0.001, '%s: %s' % (step, view)
        share, fine = other_dots(usual[0][0], rows, view), len(rows[0]) // 960
        assert share is not None and share < 0.005, '%s: %s of the dots are others' % (step, share)
        text.append('%s at %d x' % (step, fine))
    return ', '.join(text) + ': each dot of the ground as large as the next, and those of the original where they belong'


def change():
    copy, title = OUT / 'change.mcd', str(OUT / 'change')
    shutil.copy(CARD, copy)
    done = subprocess.run(['timeout', '100', PROGRAM, '--headless', '--fast', '--skip-intro', '--log=sys', '--card2=none', '--card1=%s' % copy,
                           '--play=port/tests/zoom/change.play,row=%d,slot=%d,name=%s' % (settings.line_of('fieldzoom'), FIELD, title),
                           '--resolution=1'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    assert done.returncode == 0, 'exit %d %s' % (done.returncode, log[-300:])
    found = said_of(re.findall(r'picture \S+-\d\.png: .*', log))
    data = [(OUT / ('change-%d.png' % number)).read_bytes() for number in range(8)]
    for path in OUT.glob('change-*.png'):
        path.unlink()
    zooms = [view[0] if view else 1 for view in found]
    order = list(STEPS.values())
    wanted = [1, *order[3:], *order[:3], 1]
    assert all(abs(a - b) < 0.001 for a, b in zip(zooms, wanted)) and len(zooms) == 8, 'the zooms: %s' % zooms
    return 'the zooms after the menu: ' + ' '.join('%.2f' % by for by in zooms)


# ===== Time =====

def speed():
    text = []
    for step in 'original', '1/2', '2':
        done = subprocess.run(['port/tests/speed.sh'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              env=dict(os.environ, ASPECT='16:10', SCENES='field flight', FACTORS='3 4',
                                       OPTIONS=' '.join(('--fill-strips', *zoom(step)))))
        assert done.returncode == 0, done.stdout.decode()
        text += ['', step, *done.stdout.decode().strip().splitlines()[1:]]
    return '\n'.join(text)


# ===== The sheet =====

SHEET_OF = 5, 11, 1, 46, 23, 97


def sheet():
    ways = sorted(entrances().items())
    chosen = [[way for way in ways if way[0][0] == number] for number in SHEET_OF]
    chosen = [(*some[len(some) // 2][0], some[len(some) // 2][1]) for some in chosen if some]
    looks = '1/2', 'original', '2'

    def one(job):
        place, step = job
        rows = visit('sheet-%d-%s' % (place[0], step.replace('/', '-')), CARD_OF_PLACES, 0, place, 0, *zoom(step), '--aspect=16:10', '--fill-strips',
                     '--resolution=1')[0][0][0]
        by = len(rows) // 240
        return [b''.join(row[x:x + 3] for x in range(0, len(row), 3 * by)) for row in rows[::by]]

    found = list(POOL.map(one, [(place, step) for place in chosen for step in looks]))
    rows = []
    for at in range(0, len(found), len(looks)):
        rows += [(b'\xff\0\xff' * 4).join(line) for line in zip(*found[at:at + len(looks)])]
        rows += [b'\xff\0\xff' * (len(rows[0]) // 3)] * 4
    write(OUT / 'sheet.png', rows)
    return '%d places' % len(chosen)


CHECKS = (same_field, same_walk, same_menus, same_battle, same_wipe, same_flight, same_save, before, maps, menu, effects, steps, change, sheet)
ALONE = (speed,)                                    # this measures time


def main():
    names = [name for name in sys.argv[1:] if name != '--all']
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = widescreen.OUT = deck.OUT = OUT
    failed = tried = 0
    for check in CHECKS + ALONE:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        try:
            good, text = True, check()
        except AssertionError as error:
            good, text = False, str(error)
        print('%-14s%s %s' % (check.__name__, 'ok:' if good else 'FAILS:', text), flush=True)
        tried, failed = tried + 1, failed + (not good)
    print('\n%d of %d ok; the pictures: %s' % (tried - failed, tried, OUT / 'sheet.png'))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
