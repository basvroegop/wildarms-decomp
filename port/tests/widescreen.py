#!/usr/bin/env python3
"""widescreen.py -- the options "Aspect ratio" and "Black strips": more of the game to be seen, and the same game; about 40 minutes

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
    flight      in the plane, along at both heights, up and down and in a turn, at several shapes and resolutions with the strips above and
                below: no line between the bands of the sky, no cloud cut off at the old edge, and no other light beside it
    doors       into the places of both worlds and out again: no black bar beside the old edge while the view comes nearer, the
                picture fades and the new map appears
    pan         a scene in which the view goes over the world without the leader and shakes: no figure is cut at the old edge
    fights      a battle of each kind at 21:9: it goes as at 4:3, its picture lies in the middle of the wide one, and there
                is no hole beside it
    filled_...  the option "Black strips", at 4:3, 16:10, 16:9 and 21:9 in turn:
      maps      every entrance of every map: the same game, its picture in the full one, dot for dot; and the rows above and below it are
                those that the original shows there from a few steps further up or down
      effects   the same game with every effect of the maps' own programs
      seams     on the way up and down with each of these effects: nothing ends where the original's picture ends
      doors     into the places of both worlds and out again: no black bar at the old edges
      fights    a battle before every backdrop and one of each kind: the same battle, its picture in the full one, no holes above and below
    windows     the game's windows in a battle and in the main menu at 16:9: each the same as on the console, at its side
    centred     films, the title, the choice of a save: as they were, with black sides
    figures     the crown of a tree on Mount Zenom, a figure that the game leaves out while it still reaches into the picture:
                whole at the upper edge
    slow        a machine on which drawing takes too long: the resolution goes down, the game keeps its pace
    speed       what drawing costs in the field, over the world and in battles: 4:3, 16:9 and 21:9 at 3 x; with --all every
                shape at every resolution, twelve minutes
    cover       the black cover of the scene of map 77 begins at the edge, and ends where it does at 4:3
    inn         a night at an inn: no black between the picture and its sides while the view moves away, and the window of the morning grows
                to the edges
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
FILL = '--fill-strips'
FILLED = {'4:3': (FILL,), '16:10': (FILL, '--aspect=16:10'), '16:9': (FILL, '--aspect=16:9'), '21:9': (FILL, *WIDEST)}
FILLED_KINDS = {'filled': (FILL,), 'filled, 16:10 at 3 x': (FILL, '--aspect=16:10', '--resolution=3')}
STRIP = 8                                           # rows
HIGH = 240
ALL = '--all' in sys.argv                           # speed measures everything
SIDE = 126                                          # dots on each side at 21:9
POOL = ThreadPoolExecutor(8)
BLACK = b'\0\0\0'


def same(scene):
    return resolution.same(scene, {**KINDS, **FILLED_KINDS})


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

def visit(title, card, slot, place, frames, *options, effect=0, script=0, zoom=0, menu=0, said=None):
    """place.play; gives the pictures with the columns of the wide one that the field fills, both memories and the log.
    said: a list that gets the program's lines about the pictures"""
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
    if said is not None:
        said += re.findall(r'picture \S+-[ab]\.png: .*', log)
    files = [Path('%s%s' % (base, end)) for end in ('-a.png', '-b.png', '-vram.png', '.ram')]
    a, b, video, memory = [path.read_bytes() for path in files]
    filled = re.findall(r"picture \S+-[ab]\.png: \d+ x \d+(?:, columns (\d+) to (\d+), the game's from (-?\d+), (-?\d+) rows up)?", log)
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
    left, right, start, _ = edges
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


def both(job, frames, options):
    """a place without the options and with them. The game has to be the same; words of the memory that differ between two runs
    without them do not count, as in resolution.py. Gives the pictures of both, and what visit says of the first"""
    name, card, slot, place, *extra = job
    extra = extra[0] if extra else {}
    usual, state = visit(name + '-0', card, slot, place, frames, **extra)
    wide, other = visit(name + '-1', card, slot, place, frames, *options, **extra)
    if usual is None:
        assert wide is None, name + ': ends only without ' + ' '.join(options)
        return None, None, state
    assert wide is not None, '%s: %s' % (name, other)
    assert state[0] == other[0], name + ': another video memory'
    assert state[2] == other[2], name + ': another log'
    places = {i // 4 for i in range(len(state[1])) if state[1][i] != other[1][i]} if state[1] != other[1] else set()
    for _ in range(3):
        if places:
            _, again = visit(name + '-2', card, slot, place, frames, **extra)
            places -= {i for i in places if again[1][i * 4:i * 4 + 4] != state[1][i * 4:i * 4 + 4]}
    assert not places, '%s: %d words of memory differ, the first at 0x%X' % (name, len(places), min(places) * 4)
    return usual, wide, state


def places(jobs, frames):
    """jobs: (name, card, slot, place[, what else visit takes]). Each at 4:3 and at 21:9."""
    def one(job):
        name, *_, extra = job if len(job) > 4 else (*job, {})
        usual, wide, state = both(job, frames, WIDEST)
        if usual is None:
            return name, state, 0, 0, 0, 0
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


def effect_jobs(narrowest=22):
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
        if not handlers or not rooms or max(rooms)[0] < narrowest:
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
BEAMS = 'high_effect_(3|20)_'                         # and there, whatever the effect, a beam of a house along the row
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


def upright(rows):
    """the picture turned: its columns as rows"""
    return [b''.join(row[x:x + 3] for row in rows) for x in range(0, len(rows[0]), 3)]


def seam(shots, edges=(0, 320), margin=8):
    """What lies over the ground must not end where the console's picture ends. Walls and trees have edges as well, but on the way the
    ground moves and that column does not. So: how much more often than in the columns near it the picture has a step there,
    on the average of all pictures; the larger one of both sides."""
    most = 0
    for side in edges:
        there, near = [], []
        for rows, (left, right, start) in shots:
            at = start + side
            if left + margin < at < right - margin:
                found = cuts(rows)
                there.append(found[at])
                near.append([found[x] for x in range(max(left + 2, at - NEAR), min(right - 2, at + NEAR)) if abs(x - at) > 1])
        if len(there) >= 4:
            usual = [sum(column) / len(column) for column in zip(*near)] if len(set(map(len, near))) == 1 else [sum(map(sum, near)) / sum(map(len, near))]
            most = max(most, sum(there) / len(there) - max(usual))
    return most


def pictures_of(log):
    """the pictures that the log names: (path, rows, (left, right, start, rise))"""
    return [(Path(path + '.png'), read(Path(path + '.png')), tuple(map(int, columns))) for path, *columns in
            re.findall(r"picture (\S+)\.png: \d+ x \d+, columns (\d+) to (\d+), the game's from (-?\d+), (-?\d+) rows up", log)]


def seams():
    """on foot over both worlds, in the vehicles, and on every map with an effect of its own in a room that is wide enough"""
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
            play = ['port/tests/widescreen/seams.play,slot=%d,name=%s,way=0,effect=%d,' % (slot, base, effect) +
                    ','.join('%s=%s' % pair for pair in zip(('toMap', 'toX', 'toZ', 'toDir'), place))]
        done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys', '--card2=none',
                               '--card1=%s' % copy, '--play=' + play[0], *play[1:], *KINDS[aspect]],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        shots = [(rows, columns[:3]) for _, rows, columns in pictures_of(done.stdout.decode('latin1'))]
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


# ===== In the plane =====

def dark_lines(rows, by):
    """The rows of the picture, "by" times as fine, that are darker than the ones above and below them for most of the old picture's width,
    in its upper quarter. The bands of the sky go over into each other without such a one."""
    start = (len(rows[0]) // 3 - 320 * by) // 2
    light = [[sum(row[x:x + 3]) for x in range(3 * start, 3 * (start + 320 * by), 3 * by)] for row in rows[:60 * by]]
    return [y for y in range(1, len(light) - 1) if sum(a - 60 > b < c - 60 for a, b, c in zip(*light[y - 1:y + 2])) > 250]


def cut(rows, side, by):
    """in how many more rows there is a step at the old edge than at any other column near it, where clouds are far away"""
    wide = len(rows[0]) // 3
    edge = (wide - 320 * by) // 2 + side * by

    def steps(x):
        return sum(abs(sum(row[3 * x:3 * x + 3]) - sum(row[3 * x - 3:3 * x])) >= 24 for row in rows[25 * by:110 * by])

    return steps(edge) - max(steps(edge + n * by) for n in range(-20, 21) if n and 0 < edge + n * by < wide)


def tints(shots, side, by):
    """How much lighter or darker the 20 rows below the horizon are on one side of the old edge than on the other, on the average of the pictures; and
    the most of that at other columns near it"""
    steps = {}
    for rows in shots:
        wide, white = len(rows[0]) // 3, [y for y in range(60 * by) if min(rows[y]) >= 248]
        for n in range(-12, 13) if white else ():                   # without white the view is too steep for a horizon
            x = (wide - 320 * by) // 2 + (side + 4 * n) * by
            if 4 * by <= x <= wide - 4 * by:
                parts = [row[3 * (x - 4 * by):3 * (x + 4 * by)] for row in rows[white[-1] + 1:white[-1] + 1 + 20 * by]]
                steps.setdefault(n, []).append(sum(sum(part[12 * by:]) - sum(part[:12 * by]) for part in parts) / len(parts) / (12 * by))
    means = {n: abs(sum(found) / len(found)) for n, found in steps.items()}
    return means.pop(0), max(means.values())


def flight():
    """At a finer resolution a corner of the sky lies between two of the console's dots, and all that touches it has to know that. And in the plane
    the clouds go farther to the sides than on foot."""
    def one(job):
        shape, by = job
        base = OUT / ('flight_%s-%d' % (shape.replace(':', ''), by))
        copy = base.with_suffix('.mcd')
        shutil.copy(WORLD, copy)
        done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                               '--play=port/tests/widescreen/flight.play,name=%s' % base, '--resolution=%d' % by, *FILLED[shape]],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        assert done.returncode == 0, '%s did not run' % base.name
        shots, wrong = [], []
        for path, rows, _ in pictures_of(done.stdout.decode('latin1')):
            shots.append(rows)
            faults = ['a line at %s' % ' '.join('%.2f' % (y / by) for y in found) for found in (dark_lines(rows, by),) if found]
            faults += ['cut at %d' % side for side in (0, 320) if shape != '4:3' and cut(rows, side, by) > 10]
            if faults:
                wrong.append('%s: %s' % (path.stem, ', '.join(faults)))         # it stays, to look at
            else:
                path.unlink()
        assert len(shots) > 40, '%s: only %d pictures' % (base.name, len(shots))
        light = [tints(shots, side, by) for side in (0, 320)] if shape != '4:3' else []
        wrong += ['%s: another light at the old edge, %.1f (elsewhere %.1f)' % (base.name, *pair) for pair in light if pair[0] > pair[1] + 1]
        return len(shots), wrong, max([there for there, _ in light], default=0)

    found = list(POOL.map(one, (('4:3', 3), ('4:3', 4), ('16:10', 2), ('16:9', 1), ('16:9', 4), ('21:9', 3))))
    wrong = [fault for _, faults, _ in found for fault in faults]
    assert not wrong, '%d faults: %s' % (len(wrong), '; '.join(wrong[:3] + wrong[-9:]))
    return '%d pictures, no line in the sky and no cloud cut off; the light at the old edge changes by %.1f of 255 at most' % (
        sum(count for count, *_ in found), max(light for *_, light in found))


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


def dark_rows(rows, start, rise):
    """the rows above and below the game's own picture that are black all the way where its first or last row is not"""
    found = []
    for beside, edge in (range(0, STRIP - rise), STRIP - rise + 1), (range(HIGH - STRIP - rise, HIGH), HIGH - STRIP - rise - 2):
        lit = [x for x in range(start * 3, start * 3 + 960, 3) if any(rows[edge][x:x + 3])]
        if len(lit) >= 200:
            found += [y for y in beside if sum(not any(rows[y][x:x + 3]) for x in lit) > 0.95 * len(lit)]
    return found


def doors(kinds=(('16:10', KINDS['16:10']), ('16:9', KINDS['16:9']), ('21:9', KINDS['21:9'])), prefix='door', isFilled=False):
    """Every place of both worlds: the view comes nearer, cross, the fade, the new map, and back. A picture every few frames."""
    def one(job):
        title, options, (at, x, z) = job
        base = OUT / title
        copy = base.with_suffix('.mcd')
        shutil.copy(CARD_OF_PLACES, copy)
        done = subprocess.run(['timeout', '200', PROGRAM, '--skip-intro', '--headless', '--fast', '--card2=none', '--card1=%s' % copy,
                               '--play=port/tests/widescreen/doors.play,slot=0,name=%s,toMap=%d,toX=%d,toZ=%d,toDir=0' % (base, at, x, z),
                               *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        log = done.stdout.decode('latin1')
        inside = [int(n) for n in re.findall(r'play: map *= *(\d+)', log)]
        wrong = []
        for path, rows, (*columns, rise) in pictures_of(log):
            if bars(rows, columns) or isFilled and dark_rows(rows, columns[2], rise):
                wrong.append(path.stem)                 # it stays, to look at
            else:
                path.unlink()
        return done.returncode, wrong, inside and inside[0] != at, len(inside) > 1 and inside[0] != at and inside[1] == at

    places = sorted(place for place in entrances() if place[0] < 2)
    found = list(POOL.map(one, [('%s_%d_%d_%d-%s' % (prefix, *place, aspect.replace(':', '')), options, place)
                                for i, place in enumerate(places) for aspect, options in (kinds[i % len(kinds)],)]))
    entered, left = sum(bool(inside) for _, _, inside, _ in found), sum(bool(out) for *_, out in found)
    wrong = [name for _, names, _, _ in found for name in names]
    assert not any(code for code, *_ in found), '%d did not run' % sum(code != 0 for code, *_ in found)
    assert entered > len(found) / 2 and left > 4, 'only %d of %d entered, %d left' % (entered, len(found), left)
    assert not wrong, '%d pictures have a black bar at the old edge: %s' % (len(wrong), ' '.join(wrong[:12]))
    return '%d places of both worlds, %d entered and %d left again: no black bar at the old edge' % (len(found), entered, left)


# ===== The strips above and below =====

SHAPES = list(FILLED)


def middle(full, usual, at, rise):
    """How many dots of the rows that the original shows are others in the full picture, where they lie "at" dots from its left edge. The field
    lies "rise" rows further up there; the windows and the letters do not: a dot may be the one of either."""
    count = 0
    for y in range(max(STRIP, STRIP - rise), min(HIGH, HIGH - rise) - STRIP):
        mine = full[y][at * 3:at * 3 + 960]
        moved, still = usual[y + rise], usual[y]
        if mine != moved and mine != still:
            count += sum(mine[i:i + 3] != moved[i:i + 3] and mine[i:i + 3] != still[i:i + 3] for i in range(0, 960, 3))
    return count


def truth(name, card, slot, place, full, lines):
    """The rows of the full picture that the original has not, beside what it shows there from a few steps further up or down. The rows next to
    them, which it does show, have to be the same from there: otherwise the view is a slanting one, or a layer goes at a pace of its own.
    Gives the squares that are something else, all that were compared, and those for which there was no such place."""
    def others(row, other):
        return sum(sum(max(abs(a - b) for a, b in zip(row[i:i + 3], other[i:i + 3])) > 24 for i in range(part, part + 24, 3)) > 4
                   for part in range(0, 960, 24))

    at, x, z, scroll_x, scroll_y, uneven = scroll(lines)
    rows, (_, _, start, rise) = full
    mine = [row[start * 3:start * 3 + 960] for row in rows]
    first, last = STRIP - rise, HIGH - STRIP - rise         # of the original's rows
    parts = [(range(0, first), range(first, first + STRIP)), (range(last, HIGH), range(last - STRIP, last))]
    parts = [part for part in parts if len(part[0])]
    wrong = compared = 0
    for step in (-48, 48, -100, 100, -160, 160) if not uneven else ():
        if not parts:
            break
        shots, state = visit('%s-from%d' % (name, step), card, slot, (at, x, z + step, place[3]), 0)
        moved = scroll(state[2]) if shots else None
        if not moved or moved[0] != at or moved[3] != scroll_x or moved[4] == scroll_y or abs(moved[4] - scroll_y) > abs(step):
            continue
        there, by = shots[0][0], scroll_y + rise - moved[4]
        for part in list(parts):
            strip, beside = part
            if min(*strip, *beside) + by < STRIP or max(*strip, *beside) + by >= min(HIGH - STRIP, len(there)):
                continue
            if sum(others(mine[y], there[y + by]) for y in beside) > len(beside) * 40 * 0.05:
                continue
            wrong += sum(others(mine[y], there[y + by]) for y in strip)
            compared += len(strip) * 40
            parts.remove(part)
    return wrong, compared, sum(len(strip) for strip, _ in parts) * 40


def filled(jobs, frames, looks_there):
    def one(number, job):
        name, card, slot, place, *extra = job
        shape = SHAPES[number % 4]
        usual, full, state = both((name, card, slot, place, *extra), frames, FILLED[shape])
        if usual is None:
            return name, state, 0, 0, 1, 0
        others = 0
        for (rows, _), (seen, (_, _, start, rise)) in zip(usual, full):
            assert len(rows) in (HIGH, HIGH - STRIP) and len(seen) == HIGH, '%s: %d and %d rows' % (name, len(rows), len(seen))
            others = max(others, middle(seen, rows, start, rise))
        return (name, None, others, *(truth(name, card, slot, place, full[0], state[2]) if looks_there else (0, 1, 0)))

    done, wrong = [], []
    for future in [POOL.submit(one, *pair) for pair in enumerate(jobs)]:
        try:
            done.append(future.result())
        except AssertionError as error:
            wrong.append(str(error))
    assert not wrong, '%d of %d: %s' % (len(wrong), len(jobs), '; '.join(wrong[:20]))
    ended = [name for name, end, *_ in done if end]
    other = sorted(((count, name) for name, _, count, *_ in done), reverse=True)
    # Others are right in two cases: a window over a field that lies further to the side, and what covers the whole screen and does not move
    # with the ground, as the dark of a cave does. In most places there is neither.
    assert other[len(other) // 4][0] < 320 * 224 // 100, 'other dots: ' + ', '.join('%s %d' % pair[::-1] for pair in other[:20])
    strange = sorted(((bad / max(count, 1), name) for name, _, _, bad, count, _ in done), reverse=True)
    if looks_there:
        known, unknown = (sum(squares) for squares in list(zip(*done))[4:])
        assert strange[0][0] < 0.35 and strange[len(strange) // 20][0] < 0.1, 'something else above or below: ' + ', '.join(
            '%s %.2f' % pair[::-1] for pair in strange[:30])
        # in a room no higher than the picture there is nothing to compare with: the original never shows its first and last rows
        assert known > unknown, 'only %d squares of %d could be compared' % (known, known + unknown)
    return '%d places are the same in both memories and the log%s; other dots in the picture in %d (most: %s)%s' % (
        len(done) - len(ended), ' (%d end alike: %s)' % (len(ended), ' '.join(ended)) if ended else '', sum(count > 0 for count, _ in other),
        ', '.join('%s %d' % pair[::-1] for pair in other[:4]),
        '; above and below it is what is seen from there (another square: %s; not comparable: %d of %d places)' % (
            ', '.join('%s %.0f%%' % (name, 100 * part) for part, name in strange[:4]), sum(unknown > 0 for *_, unknown in done), len(done)) if looks_there else '')


def filled_maps():
    return filled([('fill_%d_%d_%d' % where, CARD_OF_PLACES, 0, (*where, direction))
                   for where, direction in sorted(entrances().items())], 150, True)


def filled_seams():
    """The same as seams, turned: on the way up and down no effect of a map ends at the first or the last row of the original's picture."""
    def one(job):
        number, (name, card, slot, place, more) = job
        base = OUT / ('high_' + name)
        copy = base.with_suffix('.mcd')
        shutil.copy(card, copy)
        done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                               '--play=port/tests/widescreen/seams.play,slot=%d,name=%s,way=1,effect=%d,' % (slot, base, more['effect']) +
                               ','.join('%s=%s' % pair for pair in zip(('toMap', 'toX', 'toZ', 'toDir'), place)), *FILLED[SHAPES[number % 4]]],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        shots = [(path, upright([row[start * 3:start * 3 + 960] for row in rows]), rise)
                 for path, rows, (_, _, start, rise) in pictures_of(done.stdout.decode('latin1'))]
        value = seam([(turned, (0, HIGH - 1, -rise)) for _, turned, rise in shots], (STRIP, HIGH - STRIP), 2) if done.returncode == 0 else None
        for path, *_ in shots if value is None or value <= SEAM else ():
            path.unlink()                               # those of a seam stay, to look at
        return 'high_' + name, value

    jobs = [job for job in effect_jobs(0) if job[0].startswith('effect_')]
    found = list(POOL.map(one, enumerate(jobs)))
    ran = sorted(((value, title) for title, value in found if value is not None), reverse=True)
    wrong = [pair for pair in ran if pair[0] > SEAM and not re.match(BEAMS, pair[1])]
    assert len(ran) > 0.8 * len(jobs), 'only %d of %d ran' % (len(ran), len(jobs))
    assert not wrong, '%d of %d stop at the old edge: %s' % (len(wrong), len(ran), ', '.join('%s %.2f' % pair[::-1] for pair in wrong[:40]))
    return '%d ways, most: %s' % (len(ran), ', '.join('%s %.2f' % pair[::-1] for pair in ran[:6]))


def filled_effects():
    return filled([('fill_' + job[0], *job[1:]) for job in effect_jobs(0)], 100, False)


def filled_doors():
    return doors(tuple(FILLED.items()), 'high_door', True)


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

def fights(aspect='3440x1440', options=(), folder='wide', look=None, always='scene|guardian'):
    """Holes: the usual picture is not dark at its edge, and the wide one black at its own edge in the same row. (In the dark, and
    where an effect dims the picture, black says nothing.) The game's windows stay in the middle here, to compare the rest."""
    chosen = [action for i, action in enumerate(battles.actions() + battles.scenes())
              if re.match(always, action[0]) or i % 9 == 0]
    kinds = ('usual', None, []), (folder, aspect, ['--windows-in-middle', *options])
    results = {}

    def run(action, kind):
        return battles.run(action, None, None, 1, kind[1])

    for kind in kinds:
        name, _, battles.OPTIONS = kind
        battles.OUT = OUT / name
        battles.OUT.mkdir(exist_ok=True)
        lines = list(POOL.map(run, chosen, [kind] * len(chosen)))
        bad = [line for line in lines if 'FAILS' in line]
        assert not bad, '%s: %s' % (name, bad[0])
        logs = {}
        for path in battles.OUT.glob('*.log'):
            logs[path.stem] = [re.sub(r'0x[0-9a-f]{5,}|widescreen/\w+/', '', line) for line in path.read_text().splitlines()
                               if not re.search('drawing: |picture[: ]|memory |disc/', line)]
            path.unlink()
        results[name] = lines, logs
    assert results['usual'] == results[folder], 'other battles: ' + ' '.join(
        name for name, log in results['usual'][1].items() if log != results[folder][1].get(name))[:300]

    def beside(path):
        usual, wide = read(path), read(OUT / folder / path.name)
        if len(wide[0]) == len(usual[0]):
            return path.name, -1, 0
        other = differ(wide, usual, SIDE)
        holes = there = 0
        for row, line in zip(wide, usual):
            for here, far in (line[:3], row[:3]), (line[-3:], row[-3:]):
                there += max(here) >= 64
                holes += max(here) >= 64 and far == BLACK
        return path.name, other, holes / there if there > 60 else 0

    look = look or beside
    looks = list(POOL.map(look, sorted((OUT / 'usual').glob('*.png'))))
    # A few effects take values that the game has never set, so one run in ten has another picture, at 4:3 as well (high_13). Such
    # a battle has to give the same one in some of the next runs.
    chance = []
    for i, (name, other, _) in enumerate(looks):
        action = [action for action in chosen if action[0] == name.split('.')[0]]
        for _ in range(8 if other > 0 else 0):
            for kind in kinds:
                battles.OUT, battles.OPTIONS = OUT / kind[0], kind[2]
                run(action[0], kind)
            looks[i] = look(OUT / 'usual' / name)
            if not looks[i][1]:
                chance.append(name)
                break
    battles.OPTIONS = []
    wide = [found for found in looks if found[1] >= 0]
    moved = [name for name, other, _ in wide if other]
    holes = sorted(((part, name) for name, _, part in wide), reverse=True)
    many = [pair for pair in holes if pair[0] > 0.25]
    if not moved and len(many) < len(wide) / 50:
        for name, *_ in kinds:
            shutil.rmtree(OUT / name)                       # otherwise they stay, to look at
    assert len(wide) > len(looks) / 2 and not moved, '%d of %d pictures: other dots in the middle: %s' % (
        len(moved), len(wide), ' '.join(moved[:8]))
    assert len(many) < len(wide) / 50, 'holes at the edges: ' + ', '.join('%s %.0f%%' % (name, 100 * part) for part, name in many[:12])
    return '%d battles go the same; %d pictures with the usual one in the middle, dot for dot%s; nothing at an edge where the usual ' \
           'picture has something: %s' % (len(chosen), len(wide), ' (%s in another run)' % ' '.join(chance) if chance else '', ', '.join('%s %.0f%%' % (n, 100 * p) for p, n in holes[:4]))


LOW = 160


def filled_fights():
    """The same with the strips above and below, at 16:10: the rows that the original shows are in their place, but for the ground right before
    the camera (ground.c), which lies below row LOW."""
    def above(path):
        usual, full = read(path), read(OUT / 'filled' / path.name)
        if len(usual) > HIGH or len(full) != HIGH:
            return path.name, -1, 0
        start = (len(full[0]) - len(usual[0])) // 6
        other = differ(full[STRIP:HIGH - STRIP], usual[STRIP:HIGH - STRIP], start)
        if other:                                   # the ground right before the camera is where the console has nothing, or its background
            other = differ(full[STRIP:LOW], usual[STRIP:LOW], start)
        lit = black = 0
        for edge, far in (STRIP, 0), (HIGH - STRIP - 1, HIGH - 1):
            for x in range(0, len(usual[0]), 3):
                if max(usual[edge][x:x + 3]) >= 64:
                    lit += 1
                    black += full[far][start * 3 + x:start * 3 + x + 3] == BLACK
        return path.name, other, black / lit if lit > 60 else 0

    return fights('16:10', [FILL], 'filled', above, 'scene|guardian|encounter_')


# ===== The game's windows at the sides =====

# each: the side it goes to and its place on the console
WINDOWS = {'party': (1, 216, 20, 96, 80), 'status': (-1, 30, 20, 176, 64), 'monsters': (-1, 8, 156, 112, 64), 'gear': (-1, 16, 88, 144, 128),
           'members': (-1, 16, 24, 128, 192), 'equip': (-1, 144, 24, 144, 128), 'auto': (-1, 144, 24, 96, 112), 'icons': (1, 296, 24, 16, 156)}
IN_BATTLE, IN_MENU = ('party', 'status', 'monsters', 'gear'), ('members', 'equip', 'auto', 'icons')
# pictures in which these stand free
FREE = {'scene_menu.1': ('party', 'status', 'monsters'), 'scene_menu.2': ('party', 'monsters'), 'scene_menu.6': ('monsters',),
        'scene_menu.12': ('party', 'status', 'monsters'), 'scene_ring.1': ('party', 'monsters'), 'scene_ring.3': ('gear',),
        'menu-0-0': ('members', 'icons'), 'menu-1-1': ('members', 'icons'),
        'menu-2-2': ('members', 'equip', 'icons'), 'menu-3-2': ('members', 'auto', 'icons')}
SHADOW = 12


def windows():
    """Every window of the main menu and of a battle's, at 16:9. The same moment with the windows in the middle: a window is the same dot for dot
    some columns further to its side, and all that is not near one of these windows, there or here, is the same in the same place."""
    def one(job):
        way, scene = job
        folder = OUT / ('windows-' + way)
        options = ['--aspect=16:9', FILL] + (['--windows-in-middle'] if way == 'middle' else [])
        if scene != 'menu':
            action, = [action for action in battles.scenes() if action[0] == scene]
            line = battles.run((way + '-' + scene, *action[1:]), None, None, 1, None, options)
            assert 'FAILS' not in line, line
            return {path.name[len(way) + 1:-4]: path for path in battles.OUT.glob('%s-%s.*.png' % (way, scene))}
        shots = Path('build/port/shots/menus')
        shots.mkdir(parents=True, exist_ok=True)
        copy = OUT / (folder.name + '.mcd')
        shutil.copy(CARD_OF_PLACES, copy)
        done = subprocess.run(['timeout', '200', PROGRAM, '--skip-intro', '--headless', '--fast', '--card2=none', '--card1=%s' % copy, *options,
                               '--play=port/tests/menus.play,slot=0,save=%s' % way], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        copy.unlink()
        assert done.returncode == 0, 'the main menu did not run'
        return {'menu' + path.stem[len(way):]: path for path in shots.glob(way + '-*.png')}

    battles.OUT = OUT / 'windows'
    battles.OUT.mkdir(exist_ok=True)
    found = list(POOL.map(one, [(way, scene) for way in ('middle', 'sides') for scene in ('scene_menu', 'scene_ring', 'menu')]))
    middle_, sides = {**found[0], **found[1], **found[2]}, {**found[3], **found[4], **found[5]}
    assert set(middle_) == set(sides) and set(FREE) <= set(sides) and len(sides) > 60, '%d and %d pictures' % (len(middle_), len(sides))
    by, wrong, seen = 53, [], 0
    for name in sorted(sides):
        before, after = read(middle_[name]), read(sides[name])
        if len(before[0]) != (320 + 2 * by) * 3:
            continue
        seen += 1
        for title in FREE.get(name, ()):
            side, x, y, w, h = WINDOWS[title]
            was, now = (x + by) * 3, (x + by + side * by) * 3
            rows = [row for row in range(h) if title != 'icons' or row % 20 < 16]           # between the icons the field is seen
            others = sum(before[y + row][was + i:was + i + 3] != after[y + row][now + i:now + i + 3] for row in rows for i in range(0, w * 3, 3))
            if others:
                wrong.append('%s: %s has %d other dots' % (name, title, others))
        near = [set() for _ in before]
        for title in IN_MENU if name.startswith('menu') else IN_BATTLE:
            side, x, y, w, h = WINDOWS[title]
            for rows in near[y - SHADOW:y + h + SHADOW]:
                for left in x + by, x + by + side * by:
                    rows.update(range(left - SHADOW, left + w + SHADOW))
        others = sum(a[i * 3:i * 3 + 3] != b[i * 3:i * 3 + 3] for a, b, rows in zip(before, after, near) if a != b for i in range(320 + 2 * by) if i not in rows)
        if others:
            wrong.append('%s: %d other dots elsewhere' % (name, others))
    assert not wrong, '; '.join(wrong[:12])
    for path in *middle_.values(), *sides.values():
        path.unlink()
    shutil.rmtree(battles.OUT)
    return '%d pictures; %s' % (seen, ', '.join('%s to the %s' % (name, 'left' if side < 0 else 'right') for name, (side, *_) in WINDOWS.items()))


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


def cover():
    """A scene of map 77: a black cover comes in from the left while the picture moves, up to half of the original's."""
    def one(name, options):
        base = OUT / ('cover-' + name.replace(' ', '-').replace(':', '-').replace(',', ''))
        shutil.copy(CARD_OF_PLACES, base.with_suffix('.mcd'))
        done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys', '--card2=none',
                               '--card1=%s' % base.with_suffix('.mcd'), '--play=port/tests/widescreen/cover.play,slot=0,name=%s' % base, *options],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        base.with_suffix('.mcd').unlink()
        assert done.returncode == 0, '%s ends with %d' % (name, done.returncode)
        found = []
        shots = pictures_of(done.stdout.decode('latin1')) if options else [(path, read(path), (0, 0, 0, 0))
                                                                         for path in sorted(OUT.glob(base.name + '-*.png'))]
        for path, rows, (_, _, start, _) in shots:
            columns = [any(any(row[at:at + 3]) for row in rows[STRIP:-STRIP * 2]) for at in range(0, len(rows[0]), 3)]
            found.append((columns.index(True), columns[-1], start))
        return found

    kinds = {'usual': (), **{name: KINDS[name] for name in ('16:10', '16:9', '21:9')}, **{'filled ' + name: more for name, more in FILLED.items()}}
    runs = dict(zip(kinds, POOL.map(lambda pair: one(*pair), kinds.items())))
    usual = [black for black, *_ in runs.pop('usual')]
    assert len(usual) == 24 and usual[0] == 0 and usual[-1] == 160 and len(set(usual)) > 5, 'the cover does not come: %s' % usual
    for name, found in runs.items():
        assert len(found) == len(usual), '%s: %d pictures' % (name, len(found))
        for number, (was, (black, isRightSeen, start)) in enumerate(zip(usual, found)):
            most = was * (160 + start) // 160
            assert abs(black - most) <= 1, '%s, picture %d: black up to column %d, not %d' % (name, number, black, most)
            assert isRightSeen, '%s, picture %d: black at the right edge' % (name, number)
    return '%d pictures in %d shapes: black from the edge up to the same place, and none on the right' % (len(usual), len(runs))


def inn():
    """A night at the inn of Adlehyde. The view moves away while the picture goes black, and in the morning a window grows until all is seen."""
    def one(name, options):
        base = OUT / ('inn-' + name.replace(' ', '-').replace(':', '-').replace(',', ''))
        shutil.copy(CARD_OF_PLACES, base.with_suffix('.mcd'))
        done = subprocess.run(['timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--log=sys', '--card2=none',
                               '--card1=%s' % base.with_suffix('.mcd'), '--play=port/tests/widescreen/inn.play,slot=0,name=%s' % base, *options],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        base.with_suffix('.mcd').unlink()
        log = done.stdout.decode('latin1')
        assert done.returncode == 0, '%s ends with %d' % (name, done.returncode)
        windows = [(int(state), int(w)) for state, w in re.findall(r'viewClip:s2 *= *(\d+)[^=]*viewClip\+4:s2 *= *(\d+)', log)]
        shots = pictures_of(log) if options else [(path, read(path), (0, 320, 0, 0)) for path in sorted(OUT.glob(base.name + '-*.png'))]
        assert len(windows) == len(shots) == 60, '%s: %d pictures, %d windows' % (name, len(shots), len(windows))
        return list(zip(windows, shots))

    def lit(rows, start):
        """the columns with something in them, from the original's first one"""
        return [at // 3 - start for at in range(0, len(rows[0]), 3) if any(any(row[at:at + 3]) for row in rows)]

    kinds = {'usual': (), **{name: KINDS[name] for name in ('16:10', '16:9', '21:9')}, **{'filled ' + name: more for name, more in FILLED.items()}}
    runs = dict(zip(kinds, POOL.map(lambda pair: one(*pair), kinds.items())))
    usual, text = runs.pop('usual'), []
    for name, found in runs.items():
        widths = []
        for number, (((state, w), (path, rows, (left, right, start, rise))), (_, (_, original, _))) in enumerate(zip(found, usual)):
            columns = lit(rows, start)
            if not columns:
                continue
            own = lit(original, 0)
            between = columns[-1] - columns[0] + 1 - len(columns)
            if own and len(own) == own[-1] - own[0] + 1 and (state == 1 or len(own) > 270):    # not so dark that tiles are black
                assert between == 0, '%s: %d black columns within the picture' % (path.name, between)
            gone = sum(original[y + rise][x:x + 3] != BLACK and rows[y][start * 3 + x:start * 3 + x + 3] == BLACK
                       for y in range(max(STRIP, STRIP - rise), min(HIGH, HIGH - rise) - STRIP * 3) for x in range(0, 960, 3)
                       if 0 <= start * 3 + x < len(rows[0]))
            assert gone < 200, '%s: %d dots of the original are black' % (path.name, gone)
            if state == 1:
                widths.append(len(columns))
        width = found[-1][1][2][1] - found[-1][1][2][0]
        steps = [after - before for before, after in zip(widths, widths[1:] + [width])]
        assert len(widths) > 8 and min(steps) >= 0 and max(steps) <= 10 * width // 320 * 2 + 2, '%s: the window grows by %s' % (name, steps)
        text.append('%s: %d at most' % (name, max(steps)))
    for path in OUT.glob('inn-*.png'):
        path.unlink()
    return 'no black between the picture and its sides; the window grows to the edges, columns in 5 frames: ' + ', '.join(text)


def figures():
    """The leader goes down, away from a tree, four dots at a time: each picture has to be the one before, four rows further up, but for the
    flakes of snow, which stay where they are."""
    def one(job):
        shape, z = job
        name = 'figures-%s-%d' % (shape.replace(':', '-'), z)
        shots, state = visit(name, CARD_OF_PLACES, 0, (41, 1280, z, 0), 0, *FILLED[shape])
        assert shots, '%s: %s' % (name, state)
        return shots[0]

    places, most = range(1246, 1294, 4), 0
    found = iter(list(POOL.map(one, [(shape, z) for shape in FILLED for z in places])))
    for shape in FILLED:
        seen = [next(found) for _ in places]
        for (old, (_, _, start, up)), (new, (_, _, at, rise)), z in zip(seen, seen[1:], places[1:]):
            wrong = sum(new[y][(x + at) * 3:(x + at) * 3 + 3] != old[y + 4 + rise - up][(x + start) * 3:(x + start) * 3 + 3]
                        for y in range(48) for x in range(8, 112))
            assert wrong < 300, '%s: with the leader at %d there are %d other dots' % (shape, z, wrong)
            most = max(most, wrong)
    return 'the crown is there until it has gone by; other dots from step to step: %d' % most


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
            for _ in range(settings.line_of('aspect')):
                key('Down')
            for _ in range({'16:10': 1, '16:9': 2, 'screen': 3}[aspect]):
                key('Right')
            key('F1')
            time.sleep(1)
            size = desk.do('xdotool', 'search', '--name', '^%s$' % deck.TITLE, 'getwindowgeometry')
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
          saves, maps, menu, effects, seams, flight, doors, pan, fights, filled_maps, filled_effects, filled_seams, filled_doors,
          filled_fights, windows, centred, cover, inn, figures, sheet)
ALONE = (slow, speed, desk_shape)                   # these measure time


def main():
    names = [name for name in sys.argv[1:] if name != '--all']
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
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
