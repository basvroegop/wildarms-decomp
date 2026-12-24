#!/usr/bin/env python3
"""widescreen.py -- the option "Picture shape": more at the sides, and the same game; about a quarter of an hour

    port/pk port/tests/widescreen.py [NAME...] [--all]

NAME picks checks by the start of their names; without one, all of them.

    same_...    the scenes of resolution.py at 16:10, 16:9 and 21:9, and at 16:9 four times as fine: the console's video
                memory, its whole memory, the calls of the libraries and the length are those of 4:3
    saves       every save of the cards, and a short walk from there, at 21:9: the same, and the picture of 4:3 lies in the
                wide one, dot for dot
    maps        the same at every entrance of every map; and there are no holes at the sides
    menu        the same with the menu open at every entrance
    effects     the same with every effect of the maps' own programs, and every script that starts some
    seams       on the way over both worlds, on foot and in the vehicles, and with the maps' effects: no cloud, snow or light ends where
                the console's picture ends
    doors       into the places of both worlds and out again: no black bar beside the old edge while the view comes nearer, the
                picture fades and the new map appears
    pan         a scene in which the view goes over the world without the leader and shakes: no figure is cut at the old edge
    fights      a battle of each kind at 21:9: it goes as at 4:3, its picture lies in the middle of the wide one, and there
                is no hole beside it
    centred     films, the title, the choice of a save: as they were, with black sides
    slow        a machine on which drawing takes too long: the resolution goes down, the game keeps its pace
    speed       what drawing costs in the field, over the world and in battles: 4:3, 16:9 and 21:9 at 3 x; with --all every
                shape at every resolution, twelve minutes
    desk_shape  a window takes the shape, and the full screen is filled; needs the image with a desktop, as deck.py's desk_

saves needs the cards in build/port/cards, maps and effects the listings of `tools/dk make maps`. That the shape changes in mid-game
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
ALL = '--all' in sys.argv                           # speed measures everything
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


# ===== A place =====

def visit(title, card, slot, place, frames, *options, effect=0, script=0, zoom=0, menu=0):
    """place.play; gives the pictures with the columns of the wide one that the field fills, both memories and the log"""
    base = OUT / title
    copy = base.with_suffix('.mcd')
    shutil.copy(card, copy)
    names = dict(zip(('toMap', 'toX', 'toZ', 'toDir'), place), slot=slot, frames=frames, effect=effect, script=script,
                 zoom=zoom, menu=menu, name=base)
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
    filled = re.findall(r"picture \S+-[ab]\.png: \d+ x \d+(?:, columns (\d+) to (\d+), the game's from (-?\d+))?", log)
    shots = [(read(path), tuple(int(n or 0) for n in columns)) for path, columns in zip(files, filled)]
    for path in files:
        path.unlink()
    lines = [re.sub(r'0x[0-9a-f]{5,}|widescreen/\S+', '', line) for line in log.splitlines()
             if not re.search('drawing: |picture[: ]|memory |disc/', line)]
    return shots, (video, memory, lines)


# ===== Holes =====

BLOCK = 8


def blocks(rows, x, y):
    """is this square of the picture black, and how bright is it"""
    part = b''.join(row[x * 3:(x + BLOCK) * 3] for row in rows[y:y + BLOCK])
    return not any(part), max(part)


def suspects(usual, wide, edges):
    """squares beside the usual picture that are black, though that is lit at its edge in the same row: (x, y) from its left
    edge; and the number of all squares there"""
    left, right, start = edges
    there, black = 0, []
    for beside, edge in ((range(-BLOCK, left - start - 1, -BLOCK), 0), (range(320, right - start - BLOCK + 2, BLOCK), 320 - BLOCK)):
        for y in range(16, len(wide) - BLOCK, BLOCK):
            there += len(beside)
            if blocks(usual, edge, y)[1] >= 64:
                black += [(x, y) for x in beside if blocks(wide, x + start, y)[0]]
    return black, there


def scroll(lines):
    """what place.play shows before its first picture: the map, the leader's x and z, the scroll, and whether one layer of
    the map scrolls at another pace than the other"""
    return [int(n) for n in re.findall(r'= (-?\d+) ', next(line for line in lines if re.search('play: .*leaderX *=', line)))]


def holes(name, usual, wide, lines, extra):
    """A room can be black there as well. So the same place is seen once more at 4:3 from further to the side, where the usual
    picture shows what the strip should: a hole is what is black only in the strip. Returns the holes, all squares in the
    strips, and how many of the black ones could not be compared (another room, a scene that begins elsewhere, or layers that lie
    otherwise from there)."""
    black, there = suspects(usual, *wide)
    if len(black) <= there * 0.01:
        return 0, there, 0
    found = unknown = 0
    at, x, z, *seen, uneven = scroll(lines)
    if uneven:
        return 0, there, len(black)
    for side in -1, 1:
        part = [(bx, by) for bx, by in black if (bx > 0) == (side > 0)]
        for step in (160, 280) if part else ():
            shots, state = visit('%s-side%d%d' % (name, side, step), CARD_OF_PLACES, 0, (at, x + side * step, z, 0), 0, **extra)
            moved = scroll(state[2]) if shots else None
            if not moved or moved[0] != at or moved[4] != seen[1]:
                continue
            by = moved[3] - seen[0]
            compared = [(bx, y) for bx, y in part if 0 <= bx - by <= 320 - BLOCK]
            found += sum(blocks(shots[0][0], bx - by, y)[1] >= 32 for bx, y in compared)
            part = [square for square in part if square not in compared]
        unknown += len(part)
    return found, there, unknown


# ===== Many places =====

CARD_OF_PLACES = battles.CARDS / (battles.BEST[0] + '.mcd')


def places(jobs, frames):
    """jobs: (name, card, slot, place[, what else visit takes]). Each at 4:3 and at 21:9. As in resolution.py, words of the
    memory that differ between two runs at 4:3 do not count."""
    def one(job):
        name, card, slot, place, *extra = job
        extra = extra[0] if extra else {}
        usual, state = visit(name + '-0', card, slot, place, frames, **extra)
        wide, other = visit(name + '-1', card, slot, place, frames, *WIDEST, **extra)
        if usual is None:
            assert wide is None, name + ': ends only at 21:9'
            return name, state, 0, 0, 0, 0
        assert wide is not None, '%s: %s' % (name, other)
        assert state[0] == other[0], name + ': another video memory'
        assert state[2] == other[2], name + ': another log'
        places = {i // 4 for i in range(len(state[1])) if state[1][i] != other[1][i]} if state[1] != other[1] else set()
        for _ in range(3):
            if places:
                _, again = visit(name + '-2', card, slot, place, frames, **extra)
                places -= {i for i in places if again[1][i * 4:i * 4 + 4] != state[1][i * 4:i * 4 + 4]}
        assert not places, '%s: %d words of memory differ, the first at 0x%X' % (name, len(places), min(places) * 4)
        found = [lies_in(*pair) for pair in zip([rows for rows, _ in wide], [rows for rows, _ in usual])]
        black, there, unknown = holes(name, usual[0][0], wide[0], state[2], extra) \
            if wide[0][1][1] and not {'zoom', 'menu'} & set(extra) else (0, 1, 0)
        assert black <= there * 0.03, '%s: holes, %d %% of the sides' % (name, 100 * black / there)
        return name, None, max(count for count, _ in found), sum(at != 0 for _, at in found), black, unknown

    done, wrong = [], []
    for future in [POOL.submit(one, job) for job in jobs]:
        try:
            done.append(future.result())
        except AssertionError as error:
            wrong.append(str(error))
    assert not wrong, '%d of %d: %s' % (len(wrong), len(jobs), '; '.join(wrong[:20]))
    ended = [name for name, end, *_ in done if end]
    other = sorted(((count, name) for name, _, count, *_ in done), reverse=True)
    # a window over a picture that lies further to the side stays in the middle, and so do other dots than the map's; the menu is a
    # large one
    assert 'menu' in jobs[0][-1] or other[len(other) // 10][0] < 320 * 232 // 100, 'other dots: ' + ', '.join('%s %d' % pair[::-1] for pair in other[:20])
    return '%d places are the same in both memories and the log%s; the picture lies in the wide one, in %d pictures away from the ' \
           'middle, with another dot in %d places (most: %s); no holes beside it (black: %s; not comparable: %s)' % (
               len(done) - len(ended), ' (%d end alike: %s)' % (len(ended), ' '.join(ended)) if ended else '',
               sum(at for _, _, _, at, *_ in done), sum(count > 0 for count, _ in other),
               ', '.join('%s %d' % pair[::-1] for pair in other[:4]),
               ' '.join('%s %d' % (name, black) for name, *_, black, _ in done if black) or 'none',
               ' '.join('%s %d' % (name, unknown) for name, *_, unknown in done if unknown) or 'none')


def saves():
    jobs = []
    for number, card in enumerate(sorted(Path('build/port/cards').glob('*.mcd'))):
        listed = subprocess.run([sys.executable, 'port/tools/cards.py', 'list', card], stdout=subprocess.PIPE).stdout.decode()
        jobs += [('save_%d_%d' % (number, int(slot, 16)), card, int(slot, 16), (-1, 0, 0, 0))
                 for slot in re.findall(r'WILDARM([0-9A-F]) ', listed)]
    return places(jobs, 400)


def listings():
    """the maps' listings: number -> text"""
    texts = {int(path.stem[3:]): path.read_text(errors='replace') for path in Path('build/maps').glob('map*.txt')}
    assert texts, 'no listings: tools/dk make maps'
    return texts


def entrances():
    """where the scripts of all maps lead to, as in tour.sh: (map, x, z) -> direction"""
    found = set()
    for text in listings().values():
        found |= set(re.findall(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', text))
    return {(int(m), int(x), int(z)): max(int(d), 0) for m, x, z, d in found if int(m) < 128 and int(x) < 65534 and int(z) < 65534}


def maps():
    return places([('map_%d_%d_%d' % where, CARD_OF_PLACES, 0, (*where, direction))
                   for where, direction in sorted(entrances().items())], 150)


def menu():
    """a figure beside the picture has never been drawn when the menu opens (Sides_FirstPicture in port/game/sides.c)"""
    return places([('menu_%d_%d_%d' % where, CARD_OF_PLACES, 0, (*where, direction), dict(menu=1))
                   for where, direction in sorted(entrances().items())], 30)


def effect_jobs():
    """The effects of the maps' own programs (port/game/backdrops.c), in the widest room of their map: each one started by itself,
    each script that starts some, and one of each map with a nearer view. Of a map that has only rooms as wide as the original
    picture there is nothing to see at the sides. Some do not run without the scene they belong to: they end alike at 4:3."""
    jobs = []
    ways = entrances()
    for number, text in sorted(listings().items()):
        rooms = []
        for x, z, more_x, right, more_z, down in re.findall(r'^ *\d+  (\d+),(\d+) \.\. (\+?)(\d+),(\+?)(\d+) +setup 0x', text, re.M):
            x, z = int(x), int(z)
            rooms.append((int(right) if more_x else int(right) - x, x, z, int(down) if more_z else int(down) - z))
        source = [path for path in Path('src/cdstg%03d' % number).glob('map_[0-9]*.c')]
        handlers = re.search(r'mapHandlers\[.*?\] = \{(.*?)\n\};', source[0].read_text(), re.S) if source else None
        if not handlers or not rooms or max(rooms)[0] < 22:
            continue
        wide, x, z, high = max(rooms)
        place = [(at, *to, d) for (at, *to), d in sorted(ways.items())
                 if at == number and x * 16 <= to[0] < (x + wide) * 16 and z * 16 <= to[1] < (z + high) * 16]
        place = place[0] if place else (number, (x * 2 + wide) * 8, (z * 2 + high) * 8 + 8, 0)
        starters = re.findall(r'\{\s*(?:\(.*?\))?\s*(\w+),', handlers[1])
        numbers = [n for n, starter in enumerate(starters, 1) if starter not in ('NULL', '0')]
        jobs += [('effect_%d_%d' % (number, n), CARD_OF_PLACES, 0, place, dict(effect=n)) for n in numbers]
        jobs += [('nearer_%d_%d' % (number, n), CARD_OF_PLACES, 0, place, dict(effect=n, zoom=60)) for n in numbers[:1]]
        scripts, start = set(), None
        for line in text.splitlines():
            command = re.match(r'\s+([0-9A-F]{5})  (\S+) ?(\d*)', line)
            start = (start or command[1]) if command else start if line.strip() else None
            if command and command[2] == 'MapProgram' and int(command[3] or 0):
                scripts.add(start)
        # an address as the port's scripts have numbers: with a sign
        jobs += [('script_%d_%s' % (number, at), CARD_OF_PLACES, 0, place, dict(script=0x80100000 + int(at, 16) - 2**32)) for at in sorted(scripts)]
    return jobs


def effects():
    return places(effect_jobs(), 150)


# ===== Seams =====

NEAR = 40                                           # columns to compare with, on each side
SEAM = 0.05
WALLS = {'seam_effect_66_1'}                        # there the corner of a wall stands at that column all the way


def cuts(rows):
    """for each column the share of the rows in which the picture has a step there, and none right beside it"""
    size, counts = len(rows[0]) // 3, [0] * (len(rows[0]) // 3)
    for row in rows[16:]:
        light = [sum(row[x:x + 3]) for x in range(0, len(row), 3)]
        steps = [abs(a - b) for a, b in zip(light, light[1:])]
        for x in range(1, size - 2):
            if steps[x] >= 24 and steps[x] > 3 * (steps[x - 1] + steps[x + 1]):
                counts[x + 1] += 1
    return [count / (len(rows) - 16) for count in counts]


def seam(shots):
    """What lies over the ground must not end where the console's picture ends. Walls and trees have edges as well, but on the way the
    ground moves and that column does not. So: how much more often than in the columns near it the picture has a step there,
    on the average of all pictures; the larger one of both sides."""
    most = 0
    for side in 0, 320:
        there, near = [], []
        for rows, (left, right, start) in shots:
            at = start + side
            if left + 8 < at < right - 8:
                found = cuts(rows)
                there.append(found[at])
                near.append([found[x] for x in range(max(left + 2, at - NEAR), min(right - 2, at + NEAR)) if abs(x - at) > 1])
        if len(there) >= 4:
            usual = [sum(column) / len(column) for column in zip(*near)] if len(set(map(len, near))) == 1 else [sum(map(sum, near)) / sum(map(len, near))]
            most = max(most, sum(there) / len(there) - max(usual))
    return most


def seams():
    """on foot over both worlds, in the vehicles, and on every map with an effect of its own in a room that is wide enough"""
    def pictures_of(title, log):
        shots = []
        for path, *columns in re.findall(r"picture (\S+)\.png: \d+ x \d+, columns (\d+) to (\d+), the game's from (-?\d+)", log):
            shots.append((read(Path(path + '.png')), tuple(map(int, columns))))
        return shots

    def one(job):
        title, aspect, place, effect = job
        base = OUT / title
        card, slot = (WORLD, 6) if effect < 0 else (CARD_OF_PLACES, 0)
        copy = base.with_suffix('.mcd')
        shutil.copy(card, copy)
        if effect < 0:
            play = ['port/tests/vehicle.play,slot=6,kind=%d,folder=%s,save=%s' % (-1 - effect, OUT, title),
                    '--shot=' + ','.join('%d:%s-%d.png' % (n, base, n) for n in range(900, 2100, 50))]
        else:
            play = ['port/tests/widescreen/seams.play,slot=%d,name=%s,effect=%d,' % (slot, base, effect) +
                    ','.join('%s=%s' % pair for pair in zip(('toMap', 'toX', 'toZ', 'toDir'), place))]
        done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys', '--card2=none',
                               '--card1=%s' % copy, '--play=' + play[0], *play[1:], *KINDS[aspect]],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        shots = pictures_of(title, done.stdout.decode('latin1'))
        value = seam(shots) if done.returncode == 0 else None
        for path in OUT.glob(title + '-*.png') if value is None or value <= SEAM else ():
            path.unlink()                               # those of a seam stay, to look at
        return title, value

    worlds = [(at, x, z, d) for (at, x, z), d in sorted(entrances().items()) if at < 2]
    jobs = [('seam_%d_%d_%d-%s' % (*place[:3], aspect.replace(':', '')), aspect, place, 0)
            for i, place in enumerate(worlds) for aspect in (('16:10', '16:9', '21:9')[i % 3],)]
    jobs += [('seam_ride_%d-%s' % (kind, aspect.replace(':', '')), aspect, None, -1 - kind) for kind in range(3) for aspect in ('16:10', '21:9')]
    jobs += [('seam_%s' % name, '21:9', place, more['effect']) for name, _, _, place, more in effect_jobs() if name.startswith('effect_')]
    found = list(POOL.map(one, jobs))
    ran = [(value, title) for title, value in found if value is not None]
    wrong = sorted((pair for pair in ran if pair[0] > SEAM and pair[1] not in WALLS), reverse=True)
    assert len(ran) > 0.8 * len(jobs), 'only %d of %d ran' % (len(ran), len(jobs))
    assert not wrong, '%d of %d stop at the old edge: %s' % (len(wrong), len(ran), ', '.join('%s %.2f' % pair[::-1] for pair in wrong[:40]))
    return '%d ways, most: %s; did not run: %s' % (len(ran), ', '.join('%s %.2f' % pair[::-1] for pair in sorted(ran, reverse=True)[:6]),
                                                   ' '.join(title for title, value in found if value is None) or 'none')


# ===== In at a door and out again =====

def bars(rows, columns):
    """The columns beside the game's own picture that are black from top to bottom where that picture's edge is not. Beyond the last
    tile of a room it is black as well, so one of them has to touch the edge."""
    left, right, start = columns
    found = []
    for beside, edge in (range(left, start), start + 1), (range(start + 320, right), start + 318):
        lit = [row for row in rows[20:220] if any(row[3 * edge:3 * edge + 3])]
        if len(lit) >= 150:
            black = [x for x in beside if sum(not any(row[3 * x:3 * x + 3]) for row in lit) > 0.95 * len(lit)]
            found += black if start - 1 in black or start + 320 in black else []
    return found


def doors():
    """Every place of both worlds: the view comes nearer, cross, the fade, the new map, and back. A picture every few frames."""
    def one(job):
        title, aspect, (at, x, z) = job
        base = OUT / title
        copy = base.with_suffix('.mcd')
        shutil.copy(CARD_OF_PLACES, copy)
        done = subprocess.run(['timeout', '200', PROGRAM, '--skip-intro', '--headless', '--fast', '--card2=none', '--card1=%s' % copy,
                               '--play=port/tests/widescreen/doors.play,slot=0,name=%s,toMap=%d,toX=%d,toZ=%d,toDir=0' % (base, at, x, z),
                               *KINDS[aspect]], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        log = done.stdout.decode('latin1')
        inside = [int(n) for n in re.findall(r'play: map *= *(\d+)', log)]
        wrong = []
        for path, *columns in re.findall(r"picture (\S+)\.png: \d+ x \d+, columns (\d+) to (\d+), the game's from (-?\d+)", log):
            path = Path(path + '.png')
            if bars(read(path), tuple(map(int, columns))):
                wrong.append(path.stem)                 # it stays, to look at
            else:
                path.unlink()
        return done.returncode, wrong, inside and inside[0] != at, len(inside) > 1 and inside[0] != at and inside[1] == at

    places = sorted(place for place in entrances() if place[0] < 2)
    found = list(POOL.map(one, [('door_%d_%d_%d-%s' % (*place, aspect.replace(':', '')), aspect, place)
                                for i, place in enumerate(places) for aspect in (('16:10', '16:9', '21:9')[i % 3],)]))
    entered, left = sum(bool(inside) for _, _, inside, _ in found), sum(bool(out) for *_, out in found)
    wrong = [name for _, names, _, _ in found for name in names]
    assert not any(code for code, *_ in found), '%d did not run' % sum(code != 0 for code, *_ in found)
    assert entered > len(found) / 2 and left > 4, 'only %d of %d entered, %d left' % (entered, len(found), left)
    assert not wrong, '%d pictures have a black bar beside the old edge: %s' % (len(wrong), ' '.join(wrong[:12]))
    return '%d places of both worlds, %d entered and %d left again: no black bar beside the old edge' % (len(found), entered, left)


# ===== The view goes over the world by itself =====

def torn(rows, at):
    """how many rows in one go have a step between the columns at - 1 and at, and none beside them: a figure that is only drawn on one side"""
    most = run = 0
    for row in rows[20:220]:
        a, b, c, d = [sum(row[3 * x:3 * x + 3]) for x in range(at - 2, at + 2)]
        run = run + 1 if abs(b - c) > 40 and abs(b - c) > 2 * (abs(a - b) + abs(c - d)) else 0
        most = max(most, run)
    return most


def pan():
    """The leader is away then, and the game draws no figures of the world where the view is; the view shakes as well. No figure ends at the
    old edge, and no black column stands there."""
    def one(aspect):
        base = OUT / ('pan-%s' % aspect.replace(':', ''))
        copy = base.with_suffix('.mcd')
        shutil.copy(CARD_OF_PLACES, copy)
        done = subprocess.run(['timeout', '200', PROGRAM, '--skip-intro', '--headless', '--fast', '--card2=none', '--card1=%s' % copy,
                               '--play=port/tests/widescreen/pan.play,slot=0,name=%s' % base, *KINDS[aspect]],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        assert done.returncode == 0, 'the pan at %s did not run' % aspect
        count, wrong = 0, []
        for path, start in re.findall(r"picture (\S+)\.png: \d+ x \d+, columns \d+ to \d+, the game's from (-?\d+)", done.stdout.decode('latin1')):
            path, start = Path(path + '.png'), int(start)
            rows = read(path)
            count += 1
            lines = [sum(not any(row[3 * x:3 * x + 3]) for row in rows[20:220]) for x in (start - 1, start, start + 319, start + 320)]
            usual = max(torn(rows, start + side + by) for side in (0, 320) for by in range(-12, 13) if abs(by) > 1)
            if sum(map(any, rows[100:120])) and max(lines) > min(lines) + 150 or max(torn(rows, start), torn(rows, start + 320)) > max(9, usual):
                wrong.append(path.stem)                 # it stays, to look at
            else:
                path.unlink()
        return count, wrong

    found = list(POOL.map(one, ('16:10', '16:9', '21:9')))
    wrong = [name for _, names in found for name in names]
    assert min(count for count, _ in found) > 100, 'only %s pictures' % ', '.join(str(count) for count, _ in found)
    assert not wrong, '%d pictures have something that ends at the old edge: %s' % (len(wrong), ' '.join(wrong[:12]))
    return '%d pictures of the way, nothing ends at the old edge' % sum(count for count, _ in found)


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
    """4:3, 16:9 and 21:9 at 3 x, or with --all every shape at every resolution"""
    text = []
    for aspect in ('4:3', '16:10', '16:9', '3440x1440') if ALL else ('4:3', '16:9', '3440x1440'):
        done = subprocess.run(['port/tests/speed.sh'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              env=dict(resolution.os.environ, ASPECT=aspect, SCENES='field flight battle guardian',
                                       FACTORS='1 2 3 4' if ALL else '3'))
        text.append(done.stdout.decode().strip())
        assert done.returncode == 0, text[-1]
    return '\n'.join(text)


def desk_shape():
    """The place is a town that is wide enough for 21:9."""
    if not shutil.which('openbox'):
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
          saves, maps, menu, effects, seams, doors, pan, fights, centred, sheet)
ALONE = (slow, speed, desk_shape)                   # these measure time


def main():
    names = [name for name in sys.argv[1:] if name != '--all']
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
