#!/usr/bin/env python3
"""widescreen.py -- the option "Picture shape": more at the sides, and the same game; about twenty minutes, half of them for measuring

    port/pk port/tests/widescreen.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    same_...    the scenes of resolution.py at 16:10, 16:9 and 21:9, and at 16:9 four times as fine: the console's video
                memory, its whole memory, the calls of the libraries and the length are those of 4:3
    saves       every save of the cards, and a short walk from there, at 21:9: the same, and the picture of 4:3 lies in the
                wide one, dot for dot
    maps        the same at every entrance of every map
    fights      a battle of each kind at 21:9: it goes as at 4:3, its picture lies in the middle of the wide one, and there
                is no hole beside it
    centred     films, the title, the choice of a save: as they were, with black sides
    slow        a machine on which drawing takes too long: the resolution goes down, the game keeps its pace
    speed       what drawing costs in the field, over the world and in battles
    desk_shape  a window takes the shape, and the full screen is filled; needs the image with a desktop, as deck.py's desk_

saves needs the cards in build/port/cards, maps the listings of `tools/dk make maps`. That the shape changes in mid-game
without a trace is in port/tests/settings.py, whose menu sets another one each time it opens.

What it writes goes to build/port/widescreen/ (never into git); sheet.png has scenes at 4:3 beside the same at 21:9.
"""
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import battles                                      # noqa: E402
import deck                                         # noqa: E402
import resolution                                   # noqa: E402
import settings                                     # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402
from resolution import SCENES, SHEET, WORLD, pictures, read, tidy, write        # noqa: E402

OUT = Path('build/port/widescreen')
WIDEST = '--aspect=screen', '--screen=3440x1440'
KINDS = {'16:10': ('--aspect=16:10',), '16:9': ('--aspect=16:9',), '21:9': WIDEST,
         '16:9 at 4 x': ('--aspect=16:9', '--resolution=4')}
SIDE = 126                                          # dots on each side at 21:9
POOL = ThreadPoolExecutor(8)
BLACK = b'\0\0\0'


def same(scene):
    return resolution.same(scene, KINDS)


def same_field():
    return same('field')


def same_walk():
    return same('walk')


def same_menus():
    return same('menus')


def same_battle():
    return same('battle')


def same_wipe():
    return same('wipe')


def same_guardian():
    return same('guardian')


def same_spell():
    return same('spell')


def same_flight():
    return same('flight')


def same_save():
    return same('save')


def same_title():
    return same('title')


# ===== Pictures =====

def differ(wide, usual, at):
    """how many dots of the usual picture are others in the wide one, where it lies "at" dots from its left edge"""
    size = len(usual[0])
    count = 0
    for row, other in zip(wide, usual):
        part = row[at * 3:at * 3 + size]
        if part != other:
            count += sum(part[x:x + 3] != other[x:x + 3] for x in range(0, size, 3))
    return count


def lies_in(wide, usual):
    """the place of the usual picture in the wide one with the fewest other dots: (those, how far from the middle)"""
    room = (len(wide[0]) - len(usual[0])) // 3
    assert len(wide) == len(usual), 'another height'
    middle = differ(wide, usual, room // 2)
    if middle < len(usual) * 3:
        return middle, 0
    few = range(5, len(usual), 23)                          # some rows are enough to find it
    at = min(range(room + 1), key=lambda n: differ([wide[y] for y in few], [usual[y] for y in few], n))
    return min((middle, 0), (differ(wide, usual, at), room // 2 - at))


# ===== Many places =====

def visit(title, card, slot, place, frames, *options):
    """place.play; gives the pictures, both memories and the log"""
    base = OUT / title
    copy = base.with_suffix('.mcd')
    shutil.copy(card, copy)
    names = dict(zip(('toMap', 'toX', 'toZ', 'toDir'), place), slot=slot, frames=frames, name=base)
    done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys,cd', '--card2=none',
                           '--card1=%s' % copy, '--play=port/tests/widescreen/place.play,' +
                           ','.join('%s=%s' % pair for pair in names.items()), *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    if done.returncode:
        base.with_suffix('.log').write_text(log)
        return None, 'exit %d %s' % (done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    files = [Path('%s%s' % (base, end)) for end in ('-a.png', '-b.png', '-vram.png', '.ram')]
    a, b, video, memory = [path.read_bytes() for path in files]
    shots = read(files[0]), read(files[1])
    for path in files:
        path.unlink()
    lines = [re.sub(r'0x[0-9a-f]{5,}|widescreen/\S+', '', line) for line in log.splitlines()
             if not re.search('drawing: |picture[: ]|memory |disc/', line)]
    return shots, (video, memory, lines)


def places(jobs, frames):
    """jobs: (name, card, slot, place). Each at 4:3 and at 21:9. As in resolution.py, words of the memory that differ between two
    runs at 4:3 do not count."""
    def one(job):
        name, *where = job
        usual, state = visit(name + '-0', *where, frames)
        wide, other = visit(name + '-1', *where, frames, *WIDEST)
        if usual is None:
            assert wide is None, name + ': ends only at 21:9'
            return name, state, 0, 0
        assert wide is not None, '%s: %s' % (name, other)
        assert state[0] == other[0], name + ': another video memory'
        assert state[2] == other[2], name + ': another log'
        places = {i // 4 for i in range(len(state[1])) if state[1][i] != other[1][i]} if state[1] != other[1] else set()
        for _ in range(3):
            if places:
                _, again = visit(name + '-2', *where, frames)
                places -= {i for i in places if again[1][i * 4:i * 4 + 4] != state[1][i * 4:i * 4 + 4]}
        assert not places, '%s: %d words of memory differ, the first at 0x%X' % (name, len(places), min(places) * 4)
        found = [lies_in(*pair) for pair in zip(wide, usual)]
        return name, None, max(count for count, _ in found), sum(at != 0 for _, at in found)

    done, wrong = [], []
    for future in [POOL.submit(one, job) for job in jobs]:
        try:
            done.append(future.result())
        except AssertionError as error:
            wrong.append(str(error))
    assert not wrong, '%d of %d: %s' % (len(wrong), len(jobs), '; '.join(wrong[:5]))
    ended = [name for name, end, _, _ in done if end]
    other = sorted(((count, name) for name, _, count, _ in done), reverse=True)
    # a window over a picture that lies further to the side stays in the middle, and so do other dots than the map's
    assert other[len(other) // 10][0] < 320 * 232 // 100, 'other dots: ' + ', '.join('%s %d' % pair[::-1] for pair in other[:20])
    return '%d places are the same in both memories and the log%s; the picture lies in the wide one, in %d pictures away from the ' \
           'middle, with another dot in %d places (most: %s)' % (
               len(done) - len(ended), ' (%d end alike: %s)' % (len(ended), ' '.join(ended)) if ended else '',
               sum(at for *_, at in done), sum(count > 0 for count, _ in other),
               ', '.join('%s %d' % pair[::-1] for pair in other[:4]))


def saves():
    jobs = []
    for number, card in enumerate(sorted(Path('build/port/cards').glob('*.mcd'))):
        listed = subprocess.run([sys.executable, 'port/tools/cards.py', 'list', card], stdout=subprocess.PIPE).stdout.decode()
        jobs += [('save_%d_%d' % (number, int(slot, 16)), card, int(slot, 16), (-1, 0, 0, 0))
                 for slot in re.findall(r'WILDARM([0-9A-F]) ', listed)]
    return places(jobs, 400)


def maps():
    found = set()
    for path in Path('build/maps').glob('map*.txt'):
        found |= set(re.findall(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', path.read_text(errors='replace')))
    # as in tour.sh
    jobs = {(int(m), int(x), int(z)): int(d) for m, x, z, d in found if int(m) < 128 and int(x) < 65534 and int(z) < 65534}
    assert jobs, 'no listings: tools/dk make maps'
    return places([('map_%d_%d_%d' % where, battles.CARDS / (battles.BEST[0] + '.mcd'), 0, (*where, max(direction, 0)))
                   for where, direction in sorted(jobs.items())], 150)


# ===== Battles =====

def fights():
    """Holes: the usual picture is not dark at its edge, and the wide one black at its own edge in the same row. (In the dark, and
    where an effect dims the picture, black says nothing.)"""
    chosen = [action for i, action in enumerate(battles.actions() + battles.scenes())
              if re.match('scene|guardian', action[0]) or i % 9 == 0]
    results = {}
    for name, aspect in ('usual', None), ('wide', '3440x1440'):
        battles.OUT = OUT / name
        battles.OUT.mkdir(exist_ok=True)
        lines = list(POOL.map(lambda action: battles.run(action, None, None, 1, aspect), chosen))
        bad = [line for line in lines if 'FAILS' in line]
        assert not bad, '%s: %s' % (name, bad[0])
        logs = {}
        for path in battles.OUT.glob('*.log'):
            logs[path.stem] = [re.sub(r'0x[0-9a-f]{5,}|widescreen/\w+/', '', line) for line in path.read_text().splitlines()
                               if not re.search('drawing: |picture[: ]|memory |disc/', line)]
            path.unlink()
        results[name] = lines, logs
    assert results['usual'] == results['wide'], 'other battles: ' + ' '.join(
        name for name, log in results['usual'][1].items() if log != results['wide'][1].get(name))[:300]

    def look(path):
        usual, wide = read(path), read(OUT / 'wide' / path.name)
        size = len(usual[0])
        if len(wide[0]) == size:
            return path.name, -1, 0
        other = differ(wide, usual, SIDE)
        holes = there = 0
        for row, line in zip(wide, usual):
            for here, far in (line[:3], row[:3]), (line[-3:], row[-3:]):
                there += max(here) >= 64
                holes += max(here) >= 64 and far == BLACK
        return path.name, other, holes / there if there > 60 else 0

    looks = list(POOL.map(look, sorted((OUT / 'usual').glob('*.png'))))
    # A few effects take values that the game has never set, so one run in ten has another picture, at 4:3 as well (high_13). Such
    # a battle has to give the same one in some of the next runs.
    chance = []
    for i, (name, other, _) in enumerate(looks):
        action = [action for action in chosen if action[0] == name.split('.')[0]]
        for _ in range(8 if other > 0 else 0):
            for folder, aspect in ('usual', None), ('wide', '3440x1440'):
                battles.OUT = OUT / folder
                battles.run(action[0], None, None, 1, aspect)
            looks[i] = look(OUT / 'usual' / name)
            if not looks[i][1]:
                chance.append(name)
                break
    for name in 'usual', 'wide':
        shutil.rmtree(OUT / name)
    wide = [found for found in looks if found[1] >= 0]
    moved = [name for name, other, _ in wide if other]
    holes = sorted(((part, name) for name, _, part in wide), reverse=True)
    assert len(wide) > len(looks) / 2 and not moved, '%d of %d pictures: other dots in the middle: %s' % (
        len(moved), len(wide), ' '.join(moved[:8]))
    many = [pair for pair in holes if pair[0] > 0.25]
    assert len(many) < len(wide) / 50, 'holes at the edges: ' + ', '.join('%s %.0f%%' % (name, 100 * part) for part, name in many[:12])
    return '%d battles go the same; %d pictures with the usual one in the middle, dot for dot%s; nothing at an edge where the usual ' \
           'picture has something: %s' % (len(chosen), len(wide), ' (%s in another run)' % ' '.join(chance) if chance else '', ', '.join('%s %.0f%%' % (n, 100 * p) for p, n in holes[:4]))


# ===== What stays as it was =====

def centred():
    text = []
    for scene in 'title', 'save':
        shots = []
        for title, options in ('usual', ()), ('wide', WIDEST):
            option, files = pictures('centred-%s-%s' % (scene, title), scene)
            resolution.run('centred-%s-%s' % (scene, title), scene, option, *options)
            tidy('centred-%s-%s' % (scene, title))
            shots.append([read(path) for path in files])
            for path in files:
                path.unlink()
        for frame, usual, wide in zip(SCENES[scene][2], *shots):
            beside = (len(wide[0]) - len(usual[0])) // 6
            assert not differ(wide, usual, beside), '%s at %d: another picture' % (scene, frame)
            assert not any(any(row[:beside * 3]) or any(row[-beside * 3:]) for row in wide if beside), \
                '%s at %d: something beside it' % (scene, frame)
        text.append('%s: %d pictures' % (scene, len(shots[0])))
    return ', '.join(text) + ', as at 4:3 with nothing beside them'


# ===== Time and the screen =====

def slow():
    return resolution.slow('--aspect=16:9')


def speed():
    text = []
    for aspect in '4:3', '16:10', '16:9', '3440x1440':
        done = subprocess.run(['port/tests/speed.sh'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              env=dict(resolution.os.environ, ASPECT=aspect, SCENES='field flight battle guardian'))
        text.append(done.stdout.decode().strip())
        assert done.returncode == 0, text[-1]
    return '\n'.join(text)


def desk_shape():
    """The place is a town that is wide enough for 21:9."""
    if not shutil.which('Xvfb'):
        return 'left out: no desktop here'
    text = []
    for number, screen, aspect, window in ((51, '1280x800', '16:10', (1152, 720)), (52, '1280x800', 'screen', None),
                                           (53, '1720x720', 'screen', None), (54, '1920x1080', '16:9', (1280, 720)),
                                           (55, '1024x768', '16:9', (1024, 576))):
        folder = Path('/tmp/desk_shape%d' % number)
        shutil.rmtree(folder, ignore_errors=True)
        folder.mkdir()
        desk = deck.Desktop(number, screen, '-fbdir', str(folder))
        game = None
        try:
            game = deck.Game('desk_shape%d' % number, play='port/tests/widescreen/stand.play,slot=6', card=copy_of_world(number), screen=None,
                             env=dict(desk.env, SDL_VIDEODRIVER='x11', XDG_DATA_HOME=str(folder)))
            game.wait('play: there', limit=60)

            def key(name):
                desk.do('xdotool', 'key', '--delay', '60', name)
                time.sleep(0.4)

            key('F1')
            for _ in range(settings.ROWS.index('aspect')):
                key('Down')
            for _ in range({'16:10': 1, '16:9': 2, 'screen': 3}[aspect]):
                key('Right')
            key('F1')
            time.sleep(1)
            size = desk.do('xdotool', 'search', '--name', '^Wild Arms$', 'getwindowgeometry')
            size = tuple(map(int, re.search(r'Geometry: (\d+)x(\d+)', size).groups()))
            assert not window or all(abs(a - b) <= 24 for a, b in zip(size, window)), '%s in %s: a window of %dx%d' % (aspect, screen, *size)
            assert not window or abs(size[0] / size[1] - window[0] / window[1]) < 0.06, 'a window of %dx%d' % size
            key('F11')
            time.sleep(2)
            rows, columns = settings.border(folder)
            game.end()
            # of the original's 240 rows the first 12 are black in the field
            wide, high = map(int, screen.split('x'))
            bars = (high - wide * (9 / 16)) / 2 if screen == '1024x768' else 0
            assert columns <= 2 and rows <= bars + (high - 2 * bars) / 20 + 2, '%s in %s: %d rows and %d columns are black' % (aspect, screen, rows, columns)
            text.append('%s at %s: window %dx%d, %d rows and %d columns black' % (aspect, screen, *size, rows, columns))
        finally:
            if game:
                game.stop()
            desk.close()
    return '; '.join(text)


def copy_of_world(number):
    copy = OUT / ('desk_shape%d.mcd' % number)
    shutil.copy(WORLD, copy)
    return copy


# ===== The sheet =====

def sheet():
    def one(job):
        scene, name = job
        title = 'sheet-%s-%s' % (scene, name)
        option, files = pictures(title, scene)
        resolution.run(title, scene, option, *(WIDEST if name == 'wide' else ()))
        tidy(title)
        return dict(zip(SCENES[scene][2], files))

    jobs = [(scene, name) for scene in dict(SHEET) for name in ('usual', 'wide')]
    files = dict(zip(jobs, POOL.map(one, jobs)))
    rows, gap = [], b'\xff\0\xff'
    for scene, frame in SHEET:
        pair = [read(files[scene, name][frame]) for name in ('usual', 'wide')]
        if len(pair[0][0]) > 320 * 3:                       # the title: every other dot and row
            pair = [[b''.join(row[x:x + 3] for x in range(0, len(row), 6)) for row in part[::2]] for part in pair]
        height = max(map(len, pair))
        for part, width in zip(pair, (320, 320 + 2 * SIDE)):
            part += [b''] * (height - len(part))
            part[:] = [row[:width * 3].center(width * 3, b'\0') for row in part]
        rows += [left + gap * 4 + right for left, right in zip(*pair)] + [gap * (644 + 2 * SIDE)] * 4
    write(OUT / 'sheet.png', rows)
    for job in files.values():
        for path in job.values():
            path.unlink()
    return '%d scenes, at 4:3 beside 21:9' % len(SHEET)


CHECKS = (same_field, same_walk, same_menus, same_battle, same_wipe, same_guardian, same_spell, same_flight, same_save, same_title,
          saves, maps, fights, centred, sheet)
ALONE = (slow, speed, desk_shape)                   # these measure time


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    subprocess.run(['gcc', '-m32', '-shared', '-fPIC', '-O2', '-Wall', '-o', deck.SHIM, 'port/tests/deck_shim.c', '-ldl'],
                   check=True)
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
