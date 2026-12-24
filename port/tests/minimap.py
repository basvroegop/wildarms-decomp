#!/usr/bin/env python3
"""minimap.py -- the small map in a corner and the large one on Select; about a minute

    port/pk port/tests/minimap.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one).

    marks       on several maps, in their rooms and houses: the arrow is where the leader stands and points where they look, the map shows
                what the game's picture shows, at the place where it lies; in the small map and the large
    doors       through the ways out: afterwards it is the map of the other room, with the same three checks
    unseen      a tile that has not been in the picture is not on the map
    shapes      4:3, 16:9 and 21:9 at 1 x and 4 x: at 4 x the same map, finer; in every corner; the picture around it is untouched
    sign        that of fast forward and the small map are never in the same corner
    looks       the three looks: only the ground is as light in the dark one as it is in the first, and that ground is the flat one's
    islands     ground that no door leads to on foot stays on the flat map once the party has stood there
    people      a dot for each person, where he stands in memory and where he goes; none for anything hidden, or not seen yet
    chests      a box for each closed chest; one that is opened loses it; without the options neither are there
    trail       the last steps: along the way that was walked and up to the player, after a battle, a menu and to and fro as well; none
                across a jump; in a new room from the door on
    kept        what has been seen is there again when the save is loaded, also from the other card, and not without the file beside the card
    kept_files  a file that is damaged, or cannot be written, harms nothing; the card is the same as without maps
    gone        none in a menu, on the way into a battle, in one, at the choice of a save, on the world map; Select opens nothing there
    same_...    with all of it on, in every look, the game is the same: memory, video memory, log and sound, in the field, menus, a battle, on the way
    select      the large map holds the game, which then goes on as if nothing had been; it sees no button of the map's
    dash        opened in the middle of a dash, or a slide on ice, it waits until the leader has come to a stand; the settings menu too
    bound       Select with a meaning from "Controller Config." is the game's, and so it is beside L1; the way back to the title works
    before      only with BEFORE=FILE, the program as it was before these options: with them off all is the same. So:
                port/pk env BEFORE=FILE port/tests/minimap.py before; JOBS goes in the same way

What it writes goes to build/port/minimap/test/ (never into git).
"""
import os
import random
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import forward                                      # noqa: E402
import resolution                                   # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402
from mapsheet import entrances                      # noqa: E402
from resolution import FIELD, read                  # noqa: E402

OUT = Path('build/port/minimap/test')
PLAYS = 'port/tests/minimap/'
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 1)))
MAPS = 9, 14, 18, 36, 37, 42, 52, 63                # towns, a castle, caves, towers
BOTH = '--small-map=upperright', '--large-map=select'
ARROW = b'\xf8\x30\x20'
MARGIN, SMALL, TILE = 7, (80, 60), 2                # minimap.c, in the console's dots
TOP = 8                                             # the field begins that far down in the picture


def run(title, play, *options, program=PROGRAM, card=CARD, **names):
    return forward.run(title, '--skip-intro', '--play=%s%s.play,name=%s,slot=%d%s' % (PLAYS, play, OUT / title, FIELD, ''.join(
        ',%s=%s' % pair for pair in names.items())), *options, program=program, card=card)


def take(path):
    rows = read(path)
    path.unlink()
    return rows


def states(log):
    """what state.play has said, a dict for each picture"""
    names = 'step map x z centreX centreZ dir room area running scrollX scrollZ x0 z0 x1 z1'.split()
    found = []
    for line in re.findall(r'play: step = .*\n.*play: gameState.*', log):
        state = dict(zip(names, (int(value) for value in re.findall(r' ?= (-?\d+) ', line))))
        assert len(state) == len(names), line
        for i in '01':
            if i == '1':
                for a in 'xz':                      # the last corner, or with a bit of 12 to 15 the size
                    if state[a + '1'] & 0xF000:
                        state[a + '1'] = (state[a + '1'] & 0xFFF) + state[a + '0']
        found.append(state)
    return found


def arrow(rows, x0, z0, x1, z1):
    """the middle and the size of the leader's arrow in a part of a picture"""
    found = [(x, z) for z in range(z0, z1) for x in range(x0, x1) if rows[z][x * 3:x * 3 + 3] == ARROW]
    assert found, 'no arrow'
    xs, zs = [p[0] for p in found], [p[1] for p in found]
    return (min(xs) + max(xs)) / 2, (min(zs) + max(zs)) / 2, found


def place(leader, shown, whole):
    """where a map begins that shows so many dots of the whole"""
    return min(max(leader - shown // 2, 0), whole - shown) if whole > shown else 0


def bright(rows, x0, z0, x1, z1):
    total = sum(sum(rows[z][x0 * 3:x1 * 3]) for z in range(z0, z1))
    return total / ((x1 - x0) * (z1 - z0) * 3)


def alike(pairs):
    """how well two lists of brightness go together, -1 to 1"""
    n = len(pairs)
    a, b = sum(p[0] for p in pairs) / n, sum(p[1] for p in pairs) / n
    top = sum((p[0] - a) * (p[1] - b) for p in pairs)
    low = (sum((p[0] - a) ** 2 for p in pairs) * sum((p[1] - b) ** 2 for p in pairs)) ** 0.5
    return top / low if low else 1


def check(rows, state, by=1, more=0):
    """the small map in the upper right corner of a picture; how well it goes with the picture"""
    title = 'map %d room %d' % (state['map'], state['room'])
    size = TILE * by
    whole = [(state[a + '1'] - state[a + '0']) * size for a in 'xz']
    box = [min(whole[i], SMALL[i] * by) for i in (0, 1)]
    leader = [(state[a] + state['centre' + a.upper()] - state[a + '0'] * 16) * size // 16 for a in 'xz']
    first = [place(leader[i], box[i], whole[i]) for i in (0, 1)]
    left, top = len(rows[0]) // 3 - (MARGIN * by) - box[0], MARGIN * by
    x, z, dots = arrow(rows, left, top, left + box[0], top + box[1])
    inside = all(4 * by < leader[i] - first[i] < box[i] - 4 * by for i in (0, 1))      # else a part of it is cut off
    off = max(abs(x - left - leader[0] + first[0]), abs(z - top - leader[1] + first[1]))
    assert off <= (1.5 * by if inside else 6 * by), '%s: the arrow is %.1f dots off' % (title, off)
    if inside and state['dir'] // 3 % 2 == 0:       # the tip is the one end that is a dot or so wide
        ends = {0: min(p[1] for p in dots), 4: max(p[1] for p in dots), 2: max(p[0] for p in dots), 6: min(p[0] for p in dots)}
        width = {way: sum(p[way % 4 == 0] == end for p in dots) for way, end in ends.items()}
        assert min(width, key=width.get) == state['dir'] // 3, '%s: it points another way: %s' % (title, width)
    # each tile that is wholly in the game's picture and not under the map, against its place on the map: it goes better with that
    # than with the places beside it
    fits = {}
    for by_x, by_z in [(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)]:
        pairs = []
        for tz in range(state['z0'], state['z1']):
            for tx in range(state['x0'], state['x1']):
                px, pz = (tx * 16 - state['scrollX']) * by + more * by, (tz * 16 - state['scrollZ'] + TOP) * by
                mx, mz = (tx - state['x0']) * size - first[0], (tz - state['z0']) * size - first[1]
                if not (more * by + 16 * by <= px <= (more + 288) * by and 32 * by <= pz <= len(rows) - 40 * by
                        and size <= mx <= box[0] - 2 * size and size <= mz <= box[1] - 2 * size):
                    continue
                if (px + 16 * by > left - 2 * by and pz < top + box[1] + 2 * by) or (
                        abs(mx - leader[0] + first[0]) < 10 * by and abs(mz - leader[1] + first[1]) < 10 * by):
                    continue
                at = left + mx + by_x * size, top + mz + by_z * size
                pairs.append((bright(rows, px, pz, px + 16 * by, pz + 16 * by), bright(rows, *at, at[0] + size, at[1] + size)))
        assert len(pairs) >= 20, title + ': only %d tiles to compare' % len(pairs)
        fits[by_x, by_z] = alike(pairs)
    fit = fits.pop((0, 0))
    assert fit > 0.7 and fit > max(fits.values()) + 0.01, '%s: the map is not of what the picture shows: %.2f, and a tile beside it %.2f' % (
        title, fit, max(fits.values()))
    return fit


def entrance(number, which=0):
    x, z, way = entrances()[number][which]
    return dict(toMap=number, toX=x, toZ=z, toDir=way)


def marks():
    def one(number):
        title = 'marks-%d' % number
        log = run(title, 'place', *BOTH, doors=0, large=1, **entrance(number))
        found = states(log)
        fit = check(take(OUT / (title + '-0.png')), found[0])
        # the large one shows the part that has been seen, in the middle of the picture
        rows, state = take(OUT / (title + '-1.png')), found[1]
        x, z, _ = arrow(rows, 0, 0, len(rows[0]) // 3, len(rows))
        seen = [max(state['x0'], state['scrollX'] >> 4), max(state['z0'], state['scrollZ'] >> 4),
                min(state['x1'], (state['scrollX'] + 320 + 15) >> 4), min(state['z1'], (state['scrollZ'] + len(rows) - TOP + 15) >> 4)]
        w, h = (seen[2] - seen[0]) * 8, (seen[3] - seen[1]) * 8
        assert w <= 288 and h <= 208, 'more than a picture has been seen at the start: %s' % seen
        wanted = ((320 - w) / 2 + (state['x'] + state['centreX'] - seen[0] * 16) / 2,
                  (len(rows) - h) / 2 + (state['z'] + state['centreZ'] - seen[1] * 16) / 2)
        assert abs(x - wanted[0]) < 8 and abs(z - wanted[1]) < 8, '%s: large, the arrow is at %s, not at %s' % (title, (x, z), wanted)
        clear(title)
        return fit

    fits = list(POOL.map(one, MAPS))
    return '%d maps, small and large; the picture and the map go together by %.2f to %.2f' % (len(MAPS), min(fits), max(fits))


def clear(title):
    """away with the pictures of the rooms"""
    for path in OUT.glob(title + '-r*.png'):
        path.unlink()


def ways_out(number, state):
    """from the file that a play's "map" writes: strips one steps over that lead to another room of this map, the nearest first"""
    text = (OUT / ('doors-%d.txt' % number)).read_text()
    found = []
    for line in re.findall(r'^door (.*)', text, re.M):
        x, z, w, h, to, tox, toz = map(int, re.match(r'(\S+) (\S+) (\S+) (\S+) height \S+ to (\S+) (\S+) (\S+)', line).groups())
        if to < 0 and (tox or toz) and state['x0'] * 16 <= x < state['x1'] * 16 and state['z0'] * 16 <= z < state['z1'] * 16:
            found.append((abs(x - state['x']) + abs(z - state['z']), x, z))
    return sorted(found)


def doors():
    def one(number):
        title = 'doors-%d' % number
        first = states(run(title, 'place', *BOTH, doors=0, large=0, **entrance(number)))[0]
        clear(title)
        for _, x, z in ways_out(number, first)[:3]:
            log = run(title, 'place', *BOTH, doors=1, large=0, x1=x, z1=z, **entrance(number))
            found = states(log)
            before, after = take(OUT / (title + '-0.png')), take(OUT / (title + '-1.png'))
            if (found[1]['map'], found[1]['room']) != (found[0]['map'], found[0]['room']) and not found[1]['running'] & 0x60000107:
                check(before, found[0])
                return check(after, found[1])
        return None                                 # locked, or behind something in the way

    fits = {number: fit for number, fit in zip(MAPS, POOL.map(one, MAPS))}
    done = [number for number, fit in fits.items() if fit]
    assert len(done) >= 4, 'only on %s a way out was found' % done
    return 'on %d maps (%s) through a way out; the map is the new room\'s, by %.2f at least' % (
        len(done), ', '.join(map(str, done)), min(fits[number] for number in done))


def unseen():
    """a large room seen for the first time: outside of what the picture shows the map is dark, the game's picture shines through"""
    number = 14
    title = 'unseen'
    state = states(run(title, 'place', *BOTH, doors=0, large=0, **entrance(number)))[0]
    rows = take(OUT / (title + '-0.png'))
    run(title + '-off', 'place', doors=0, large=0, **entrance(number))
    plain = take(OUT / (title + '-off-0.png'))
    clear('unseen*')
    whole = [(state[a + '1'] - state[a + '0']) * TILE for a in 'xz']
    box = [min(whole[i], SMALL[i]) for i in (0, 1)]
    leader = [(state[a] + state['centre' + a.upper()] - state[a + '0'] * 16) * TILE // 16 for a in 'xz']
    first = [place(leader[i], box[i], whole[i]) for i in (0, 1)]
    left, dark = 320 - MARGIN - box[0], 0
    for z in range(box[1]):
        for x in range(box[0]):
            tx, tz = (x + first[0]) // TILE + state['x0'], (z + first[1]) // TILE + state['z0']
            if (state['scrollX'] >> 4) - 3 <= tx <= (state['scrollX'] + 335 >> 4) + 3 and (
                    state['scrollZ'] >> 4) - 3 <= tz <= (state['scrollZ'] + 255 >> 4) + 3:
                continue
            at = (left + x) * 3
            wanted = bytes(c >> 2 & 0x3F for c in plain[MARGIN + z][at:at + 3])
            assert rows[MARGIN + z][at:at + 3] == wanted, 'a dot of tile %d %d is there' % (tx, tz)
            dark += 1
    assert dark > 500, 'only %d dots are of tiles that have not been seen' % dark
    return '%d of the map\'s %d dots are of tiles not seen yet, and dark' % (dark, box[0] * box[1])


def shapes():
    number = 37
    kinds = {'4:3': (), '16:9': ('--aspect=16:9',), '21:9': ('--aspect=screen', '--screen=3440x1440')}

    def one(job):
        kind, by, corner = job
        title = 'shapes-%s-%d-%s' % (kind.replace(':', 'x'), by, corner)
        found = states(run(title, 'place', '--small-map=' + corner, '--resolution=%d' % by, *kinds[kind], doors=0, large=0, **entrance(number)))
        clear(title)
        return take(OUT / (title + '-0.png')), found[0]

    corners = 'off', 'upperright', 'upperleft', 'lowerright', 'lowerleft'
    jobs = [(kind, by, corner) for kind in kinds for by in (1, 4) for corner in corners if corner in corners[:2] or by == 1]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    text = []
    for (kind, by, corner), (rows, state) in found.items():
        plain = found[kind, by, 'off'][0]
        w, h = len(rows[0]) // 3, len(rows)
        if corner == 'off':
            text.append('%s %d x %d' % (kind, w, h))
            continue
        assert (w, h) == (len(plain[0]) // 3, len(plain)), 'another size'
        if corner == 'upperright':
            check(rows, state, by, (w // by - 320) // 2)
        differs = [(x, z) for z in range(h) for x in range(w) if rows[z][x * 3:x * 3 + 3] != plain[z][x * 3:x * 3 + 3]]
        xs, zs = [p[0] for p in differs], [p[1] for p in differs]
        reach = (SMALL[0] + MARGIN + 1) * by, (SMALL[1] + MARGIN + 1) * by, (MARGIN - 1) * by
        near = (min(xs) if 'left' in corner else w - 1 - max(xs)), (min(zs) if 'upper' in corner else h - 1 - max(zs))
        far = (max(xs) + 1 if 'left' in corner else w - min(xs)), (max(zs) + 1 if 'upper' in corner else h - min(zs))
        assert min(near) >= reach[2] and far[0] <= reach[0] and far[1] <= reach[1], '%s %d x %s: it reaches from %s to %s' % (
            kind, by, corner, near, far)
    return ', '.join(text) + '; nothing else of the pictures differs'


def sign():
    """with the sign of fast forward: it differs from the picture without in the corner that the map does not have"""
    kinds = {'4:3': (1, ()), '16:9': (4, ('--aspect=16:9', '--resolution=4'))}

    def one(job):
        kind, corner, held = job
        title = 'sign-%s-%s-%d' % (kind.replace(':', 'x'), corner, held)
        more = ('--fast-forward=2', '--forward-button=rstick', '--press=1:rstick*1000000') if held else ()
        run(title, 'place', '--small-map=' + corner, *kinds[kind][1], *more, doors=0, large=0, **entrance(37))
        clear(title)
        return take(OUT / (title + '-0.png'))

    corners = 'off', 'upperright', 'upperleft', 'lowerright'
    jobs = [(kind, corner, held) for kind in kinds for corner in corners for held in (0, 1)]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    for kind, (by, _) in kinds.items():
        for corner in corners:
            plain, signed = found[kind, corner, 0], found[kind, corner, 1]
            w = len(plain[0]) // 3
            places = [(x, z) for z, (a, b) in enumerate(zip(plain, signed)) if a != b for x in range(w) if a[x * 3:x * 3 + 3] != b[x * 3:x * 3 + 3]]
            assert places, '%s, %s: no sign' % (kind, corner)
            xs, zs = [p[0] for p in places], [p[1] for p in places]
            if corner == 'upperright':
                xs = [w - 1 - x for x in xs]
            assert w - 21 * by <= min(xs) and max(xs) < w - 5 * by and 5 * by <= min(zs) and max(zs) < 18 * by, (
                '%s, %s: the sign is at %d..%d' % (kind, corner, min(xs), max(xs)))
    return 'in the upper right corner, and in the left one when the small map is there; the map is the same with it'


FLOOR, EDGE = b'\x50\x70\xa8', b'\xf0\xf0\xf8'     # mapdraw.c
PERSON, CHEST = b'\x48\xf0\x60', b'\xf8\x68\xe8'


def looks():
    """compared at 4 x, where there is a dot for every part of a tile"""
    text = []

    def one(job):
        number, look = job
        title = 'looks-%d-%s' % job
        run(title, 'place', '--small-map=upperright', '--map-look=' + look, '--resolution=4', doors=0, large=0, **entrance(number))
        clear(title)
        return take(OUT / (title + '-0.png'))

    jobs = [(number, look) for number in MAPS for look in ('tiles', 'flat', 'dark')]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    for number in MAPS:
        tiles, flat, dark = (found[number, look] for look in ('tiles', 'flat', 'dark'))
        w, counts = len(tiles[0]) // 3, [0, 0, 0]
        for z in range(MARGIN * 4, (MARGIN + SMALL[1]) * 4):
            for x in range(w - (MARGIN + SMALL[0]) * 4, w - MARGIN * 4):
                a, b, c = (rows[z][x * 3:x * 3 + 3] for rows in (tiles, flat, dark))
                if a != c and c == bytes(part * 96 >> 8 for part in a):
                    assert b != FLOOR, 'map %d: dark on the ground at %d, %d' % (number, x, z)
                    counts[1] += 1
                elif a == c and sum(a) > 30:
                    counts[0 if b in (FLOOR, EDGE) else 2] += 1
        # what is as light and no ground: the marks, what is beside a room, and the picture where the room is smaller than the map
        assert counts[0] > 2000 and counts[1] > 2000, 'map %d: %s dots of ground, of the rest, as light and no ground' % (number, counts)
        text.append('%d %d%%' % (number, 100 * counts[0] // (counts[0] + counts[1])))
    return 'the same ground in two of them, the rest darker; of the map it is, on map ' + ', '.join(text)


def islands():
    found = states(run('islands', 'islands', '--small-map=upperright', '--map-look=flat', '--resolution=4', toMap=55, toX=2648, toZ=1448,
                       toDir=0, x=2632, z=1232))
    for step in (0, 1):
        rows = take(OUT / ('islands-%d.png' % step))
        x, z = on_map(found[step], rows, 4)(2620, 1432)
        assert rows[int(z)][int(x) * 3:int(x) * 3 + 3] == FLOOR, 'it is not there ' + ('any more' if step else 'at all')
    return 'there with the party on it, and when it has gone on'


def blobs(rows, colour):
    """the middles of the spots of a colour"""
    dots = {(x, z) for z, row in enumerate(rows) for x in range(len(row) // 3) if row[x * 3:x * 3 + 3] == colour}
    found = []
    while dots:
        todo, spot = [dots.pop()], []
        while todo:
            x, z = todo.pop()
            spot.append((x, z))
            for near in (x + 1, z), (x - 1, z), (x, z + 1), (x, z - 1), (x, z + 2), (x, z - 2), (x, z + 3), (x, z - 3):     # over the lid
                if near in dots:
                    dots.remove(near)
                    todo.append(near)
        xs, zs = [p[0] for p in spot], [p[1] for p in spot]
        found.append(((min(xs) + max(xs) + 1) / 2, (min(zs) + max(zs) + 1) / 2))
    return found


def actors(ram):
    """from the console's memory: every actor there is, with its place, whether it is shown, a chest that is closed, somebody"""
    def word(form, at):
        return struct.unpack_from(form, ram, at & 0x1FFFFF)

    places = {name: at for at, name in forward.quickbattle.symbols()}
    found = []
    for i in range(word('<i', places['actorCount'])[0]):
        at = places['fldActors'] + i * 0xA0
        flags, body = word('<I', at + 0x90)[0], word('<Iii', at + 0x3C)
        dx, dz, w, _, turn, facing = word('<6h', at + 0x54)
        show, _, picture, other = word('<4h', word('<I', at + 4)[0])
        isShown = body[0] & 2 and not body[0] & 0x60000080 and picture >= 0
        isOpen = show >= 0 and word('<I', places['gameFlags'] + show // 32 * 4)[0] >> show % 32 & 1
        found.append(dict(x=body[1] + dx, z=body[2] + dz, shown=isShown, chest=flags & 0x4000 and other > 0 and not isOpen,
                          person=turn >= 0 and facing >= 0 and w > 0 and not flags & 0x80005827))
    return found


def on_map(state, rows, by):
    """a function from a place in the room to one in the picture with the small map, and what of the map is drawn there"""
    size = TILE * by
    whole = [(state[a + '1'] - state[a + '0']) * size for a in 'xz']
    box = [min(whole[i], SMALL[i] * by) for i in (0, 1)]
    leader = [(state[a] + state['centre' + a.upper()] - state[a + '0'] * 16) * size // 16 for a in 'xz']
    first = [place(leader[i], box[i], whole[i]) for i in (0, 1)]
    left, top = len(rows[0]) // 3 - MARGIN * by - box[0], MARGIN * by

    def to(x, z):
        x, z = (x - state['x0'] * 16) * size / 16 - first[0], (z - state['z0'] * 16) * size / 16 - first[1]
        inside = 3 * by < x < box[0] - 3 * by and 3 * by < z < box[1] - 3 * by
        return (left + x, top + z) if inside else None
    return to


def compare_marks(title, step, state, kind, colour):
    rows = take(OUT / ('%s-%d.png' % (title, step)))
    path = OUT / ('%s-%d.ram' % (title, step))
    ram = path.read_bytes()
    path.unlink()
    everybody, to = actors(ram), on_map(state, rows, 4)
    wanted = [to(a['x'], a['z']) for a in everybody if a[kind] and a['shown']]
    hidden = [to(a['x'], a['z']) for a in everybody if not a['shown']]
    spots, right = blobs(rows, colour), 0

    def near(spot, places, far):
        return any(p and abs(p[0] - spot[0]) <= far and abs(p[1] - spot[1]) <= far for p in places)

    for spot in spots:
        if near(spot, wanted, 3):
            right += 1
        elif near(spot, [p for p in wanted if p], 14) or spot[0] < len(rows[0]) // 3 - (MARGIN + SMALL[0] - 3) * 4 or not (
                (MARGIN + 3) * 4 < spot[1] < (MARGIN + SMALL[1] - 3) * 4) or spot[0] > len(rows[0]) // 3 - (MARGIN + 3) * 4:
            continue                                # half under another mark, or cut off by the map's edge
        else:
            raise AssertionError('%s: a mark at %s, and nobody is there' % (title, spot))
    arrows = blobs(rows, ARROW)
    seen_x = (state['scrollX'], state['scrollX'] + 319)
    for a, p in zip([a for a in everybody if a[kind] and a['shown']], wanted):
        if p and seen_x[0] <= a['x'] <= seen_x[1] and state['scrollZ'] <= a['z'] < state['scrollZ'] + 232 and not near(p, arrows, 40):
            assert near(p, spots, 14), '%s: no mark for the one at %d, %d' % (title, a['x'], a['z'])
    alone = [p for p in hidden if p and not near(p, wanted, 24)]
    assert not any(near(spot, alone, 3) for spot in spots), title + ': one that is hidden has a mark'
    return right, len(alone), sorted(spots)


def people():
    places = (3, 1), (4, 0), (6, 0), (9, 1), (14, 4), (17, 0), (20, 1), (12, 1)      # maps, and which of their entrances

    def one(job):
        title = 'people-%d' % job[0]
        found = states(run(title, 'actors', '--small-map=upperright', '--map-people', '--resolution=4', open=0, x=0, z=0, **entrance(*job)))
        return [compare_marks(title, step, found[step], 'person', PERSON) for step in (0, 1)]

    found = list(POOL.map(one, places))
    counts = [pair[0][0] for pair in found]
    moved = sum(pair[0][2] != pair[1][2] for pair in found)
    assert sum(counts) >= 8 and moved, 'only %s people, and on %d maps they have moved' % (counts, moved)
    return '%s people on maps %s, all where they stand; %d times one has gone elsewhere after two seconds; %d that are hidden have none' % (
        counts, tuple(p[0] for p in places), moved, sum(pair[0][1] for pair in found))


def chests():
    row = 28, 8                                     # a map and one of its entrances: eight chests beside each other
    names = dict(entrance(*row), open=1, x=792, z=2412)

    def one(options):
        title = 'chests-%d' % len(options)
        return title, states(run(title, 'actors', '--small-map=upperright', '--resolution=4', *options, **names))

    (off, no), (on, found) = POOL.map(one, [(), ('--map-chests', '--map-people')])
    marks = [compare_marks(on, step, found[step], 'chest', CHEST)[2] for step in range(3)]
    left = 320 - MARGIN - (found[0]['x1'] - found[0]['x0']) * TILE          # the whole room is on the map
    at = (left + (names['x'] / 16 - found[0]['x0']) * TILE) * 4
    there = [any(abs(x - at) < 5 for x, _ in some) for some in marks]       # in part under the box beside it
    assert len(marks[0]) >= 8 and len(marks[2]) == len(marks[0]) - 1 and there == [True, True, False], 'is the opened one there: %s, of %s' % (there, marks)
    for step in range(3):
        rows = take(OUT / ('%s-%d.png' % (off, step)))
        (OUT / ('%s-%d.ram' % (off, step))).unlink()
        assert not blobs(rows, CHEST) and not blobs(rows, PERSON), 'marks without the options'
    return '%d of them, %d when one has been opened; none without the option' % (len(marks[0]), len(marks[2]))


def trail_dots(rows, plain, state, least=40):
    """from two pictures of the small map that differ by the trail only: the middles of its dots, in the room"""
    size, left, top = TILE * 4, len(rows[0]) // 3 - (MARGIN + SMALL[0]) * 4, MARGIN * 4
    dots = {(x, z) for z in range(top, top + SMALL[1] * 4) for x in range(left, len(rows[0]) // 3 - MARGIN * 4)
            if rows[z][x * 3:x * 3 + 3] != plain[z][x * 3:x * 3 + 3]}
    to, found = on_map(state, rows, 4), []
    zero = to(state['x'] + state['centreX'], state['z'] + state['centreZ'])
    while dots:
        todo, spot = [dots.pop()], []
        while todo:
            x, z = todo.pop()
            spot.append((x, z))
            for near in (x + 1, z), (x - 1, z), (x, z + 1), (x, z - 1):
                if near in dots:
                    dots.remove(near)
                    todo.append(near)
        if len(spot) > least:                       # else what is left of one under a mark
            xs, zs = [p[0] for p in spot], [p[1] for p in spot]
            found.append(((((min(xs) + max(xs) + 1) / 2 - zero[0]) * 16 / size + state['x']),
                          ((min(zs) + max(zs) + 1) / 2 - zero[1]) * 16 / size + state['z']))
    return found


def trail():
    """map 37: a corridor upwards from a way out, and a door at its end"""
    names = dict(toMap=37, toX=256, toZ=496, toDir=0)
    looks = 'tiles', 'flat', 'dark'

    def one(job):
        look, option = job
        title = 'trail-%s%s' % (look, option)
        log = run(title, 'trail', '--small-map=upperright', '--resolution=4', '--map-look=' + look, option, **names)
        path = [tuple(map(int, pair)) for pair in re.findall(r'play: leaderX = (\d+) \(\S+\) leaderZ= (\d+)', log)]
        return [take(OUT / ('%s-%d.png' % (title, step))) for step in range(8)], states(log), path

    jobs = [(look, option) for look in looks for option in ('--map-trail', '--no-map-trail')]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    counts = []
    for look in looks:
        (rows, state, path), (plain, same_state, _) = found[look, '--map-trail'], found[look, '--no-map-trail']
        assert state == same_state, 'the party is elsewhere with a trail'
        dots = [trail_dots(rows[i], plain[i], state[i]) for i in range(8)]

        def away(places, spot):
            return min((max(abs(x - spot[0]), abs(z - spot[1])) for x, z in places), default=999)

        def here(step):
            return state[step]['x'], state[step]['z']

        assert len(dots[0]) >= 4 and all(away(path, dot) < 10 for dot in dots[0]), '%s: dots at %s, and the way was %s' % (look, dots[0], path)
        assert away(dots[0], path[0]) < 44, look + ': the beginning of the way is not there'
        assert away(dots[0], here(0)) < 34, look + ': it does not end at the player'
        for step, what in (1, 'a battle'), (2, 'a menu'):
            assert here(step) == here(0) and dots[step] == dots[0], '%s: after %s it is another one: %s, not %s' % (look, what, dots[step], dots[0])
        assert away(dots[3], path[0]) < 44 and len(dots[3]) <= len(dots[0]) + 1, '%s: %d dots after going to and fro, %d before' % (
            look, len(dots[3]), len(dots[0]))
        low, high = here(3)[1], here(4)[1]          # up by six tiles at once
        assert low - high == 96, 'no jump'
        for step in 4, 5:
            assert not [dot for dot in dots[step] if high + 20 < dot[1] < low - 20], look + ': a line across a jump'
            assert away(dots[step], path[0]) < 44, look + ': what was before the jump is gone'
        assert [dot for dot in dots[5] if abs(dot[1] - high) < 10], '%s: no steps after the jump: %s, the player at %s' % (look, dots[5], here(5))
        assert state[6]['room'] != state[5]['room'], 'not through the door'
        door = here(6)[0], 1012                     # GoTo of the door behind leads there
        dots[7] = trail_dots(rows[7], plain[7], state[7], 8)        # the first one is half under the door's bar
        assert dots[7] and max(z for _, z in dots[7]) > here(6)[1] and all(away([(door[0], z) for z in range(here(7)[1], 1030)], dot) < 14
                                                                          for dot in dots[7]), '%s: after a door: %s' % (look, dots[7])
        counts.append([len(some) for some in dots])
    return 'the same in every look; so many dots after a walk, a battle, a menu, going to and fro, a jump, some steps, a door, some steps: %s' % counts[0]


def kept_run(title, card, *options, card2='none', **names):
    """a play that leaves its card and what is beside it"""
    names = dict(dict(slot=3, walk=0, cancel=0, save=0), **names)
    done = subprocess.run(['timeout', '200', PROGRAM, '--headless', '--fast', '--skip-intro', '--log=sys', '--card1=%s' % card, '--card2=%s' % card2,
                           '--play=%skept.play,name=%s%s' % (PLAYS, OUT / title, ''.join(',%s=%s' % pair for pair in names.items())), *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d, %s' % (title, done.returncode, re.findall(r'STOP.*|play: .*', log)[-1:])
    return log


def grounds(title):
    """where the large flat map has ground, at both places of kept.play; the picture behind is too dark to have these colours"""
    found = []
    for number in '01':
        rows = take(OUT / ('%s-%s.png' % (title, number)))
        found.append({(x, z) for z, row in enumerate(rows) for x in range(len(row) // 3) if row[x * 3:x * 3 + 3] in (FLOOR, EDGE, ARROW)})
    for path in OUT.glob(title + '-choice.png'):
        path.unlink()
    return found


def beside(card):
    return card.with_name(card.name + '.maps')


def kept_card(title, maps=None):
    card = OUT / (title + '.mcd')
    beside(card).unlink(missing_ok=True)
    shutil.copy(OUT / 'kept.mcd', card)
    if maps is not None:
        beside(card).write_bytes(maps)
    return card


FLAT = '--large-map=select', '--map-look=flat'
SEAL = dict(slot=1, walk=1, save=1, to=3)           # a save in front of a seal, and the one it goes over


def kept():
    """a save is loaded, some of two maps is seen, it is saved: a new start of the program has the same maps"""
    card = OUT / 'kept.mcd'
    shutil.copy(CARD, card)
    beside(card).unlink(missing_ok=True)
    kept_run('kept-save', card, *FLAT, **SEAL)
    seen, maps = grounds('kept-save'), beside(card).read_bytes()

    def one(job):
        title, options, more, copy = job
        first = kept_card(title, None if copy == 'none' else maps)
        second = 'none'
        if copy == 'other':                         # the save comes from a card without the file, the other card's knows it
            second = first
            first = kept_card(title + '-1')
        log = kept_run(title, first, *options, card2=second, **more)
        return log, grounds(title) if options else None, first

    jobs = [('kept-load', FLAT, {}, ''), ('kept-cancel', FLAT, dict(cancel=1), ''), ('kept-other', FLAT, {}, 'other'),
            ('kept-new', FLAT, {}, 'none'), ('kept-older', FLAT, dict(slot=1), ''),
            ('kept-off', ('--large-map=off',), dict(SEAL, slot=3, to=7, walk=0), '')]
    found = {job[0]: result for job, result in zip(jobs, POOL.map(one, jobs))}
    for title in 'kept-load', 'kept-cancel', 'kept-other':
        assert found[title][1] == seen, '%s: another map than before the save: %s dots of ground, not %s' % (
            title, [len(part) for part in found[title][1]], [len(part) for part in seen])
    for title in 'kept-new', 'kept-older':
        assert all(a != b and len(a) for a, b in zip(found[title][1], seen)), title + ': it does not begin empty'
    # with the maps off the save that is made has what the loaded one had
    log = kept_run('kept-after', found['kept-off'][2], *FLAT, slot=7)
    assert grounds('kept-after') == seen, 'a save made with the maps off has lost them'
    assert re.search(r'maps: .* 2 saves, 1 of them new', found['kept-off'][0]), 'not two saves in the file'
    return 'the same two maps after a new start, after a way to the choice of a save and back, from another card and after a save ' \
           'with the maps off; empty without the file and for an older save; %d bytes for a save' % (len(maps) - 24)


def kept_files():
    """files of maps that are damaged, foreign, or cannot be read or written; and the card itself never changes by them"""
    card = OUT / 'kept.mcd'
    shutil.copy(CARD, card)
    beside(card).unlink(missing_ok=True)
    kept_run('kept-save', card, *FLAT, **SEAL)
    grounds('kept-save')
    good = beside(card).read_bytes()

    def summed(data):
        total = 2166136261
        for byte in data:
            total = (total ^ byte) * 16777619 & 0xFFFFFFFF
        return data + struct.pack('<I', total)

    assert summed(good[:-4]) == good, 'the sum at the end is another one'
    head, body = good[:20], good[20:-4]             # the length is part of the head
    chance = random.Random(1)
    wrong = {'empty': b'', 'cut': good[:-9], 'changed': good[:40] + bytes([good[40] ^ 1]) + good[41:], 'foreign': b'\x89PNG' * 400,
             'newer': b'WAMAPS2\n' + good[8:], 'nothing': summed(good[:8]), 'long': summed(good[:16] + b'\xff\xff\xff\x7f' + body)}
    odd = {'odd%d' % i: summed(head + bytes(chance.randrange(256) if chance.random() < 0.3 else byte for byte in body)) for i in range(16)}

    def load(item):
        name, data = item
        title = 'kept-' + name
        log = kept_run(title, kept_card(title, data), *FLAT)
        assert min(map(len, grounds(title))) > 100, title + ': no map'
        return 'maps begin empty' in log or 'they begin empty' in log

    told = dict(zip(wrong, POOL.map(load, wrong.items())))
    assert [name for name in wrong if not told[name]] == ['nothing', 'long'], 'the log says so for %s' % told
    list(POOL.map(load, odd.items()))

    # over a damaged one a good one is written; where none can be, the save is made all the same. The small map takes none of the
    # game's time, so the card has to be the same as without any
    def save(job):
        name, options = job
        title = 'kept-' + name
        at = OUT / title
        shutil.rmtree(at, ignore_errors=True)
        at.mkdir()
        copy = at / 'card.mcd'
        shutil.copy(CARD, copy)
        if name == 'over':
            beside(copy).write_bytes(good[:-9])
        elif name == 'folder':
            beside(copy).mkdir()
        log = kept_run(title, copy, *options, **SEAL)
        grounds(title)
        left, data = sorted(path.name for path in at.iterdir()), copy.read_bytes()
        whole = beside(copy).is_file() and beside(copy).read_bytes()
        shutil.rmtree(at)
        return data, left, log, whole

    small = '--small-map=upperright', '--map-look=flat'
    plain, over, folder = POOL.map(save, (('plain', ()), ('over', small), ('folder', small)))
    assert plain[0] == over[0] == folder[0], 'the card is another one'
    assert plain[0] != CARD.read_bytes(), 'nothing was saved'
    assert plain[1] == ['card.mcd'], 'beside a card without maps there is %s' % plain[1]
    assert over[1] == folder[1] == ['card.mcd', 'card.mcd.maps'], '%s, %s' % (over[1], folder[1])
    assert over[3] == summed(over[3][:-4]), 'the damaged one is still there'
    assert 'cannot be written' in folder[2], 'nobody has said that it cannot be written'
    return '%d damaged ones begin empty or with a part, the next save writes a good one; where that cannot be, the game saves all the ' \
           'same; the card is the same to the byte as without maps, and has no file beside it then' % (len(wrong) + len(odd))


def gone():
    def one(job):
        play, on = job
        title = 'gone-%s-%d' % (play, on)
        run(title, play, *(BOTH if on else ()))
        return {path.stem[len(title) + 1:]: take(path) for path in sorted(OUT.glob(title + '-*.png'))}

    off1, on1, off2, on2 = POOL.map(one, [(play, on) for play in ('gone', 'world') for on in (0, 1)])
    off, on = {**off1, **off2}, {**on1, **on2}
    assert set(on) == {'walk', 'menu', 'menuselect', 'walk2', 'wipe', 'battle', 'battleselect', 'saves', 'world', 'worldselect'}, set(on)
    for name in on:
        same = on[name] == off[name]
        assert same == (not name.startswith('walk')), '%s: %s' % (name, 'no map' if same else 'something is there')
    return 'nothing over ' + ', '.join(name for name in on if not name.startswith('walk'))


def same(scene):
    """as forward.py's: some runs of each kind, for some words of the memory are places of this program's"""
    def one(number):
        title = 'same_%s-%d' % (scene, number)
        wav = OUT / (title + '.wav')
        looks = ('tiles', 'flat', 'dark')[number // 2 % 3]
        found = forward.look(title, scene, '--wav=%s' % wav, *(
            (*BOTH, '--map-chests', '--map-people', '--map-trail', '--map-look=' + looks) if number % 2 else ()))
        sound = wav.read_bytes()
        wav.unlink()
        return found, sound

    found = list(POOL.map(one, range(8)))
    assert all(sound == found[0][1] for _, sound in found), 'another sound'
    text = forward.compare_scene(scene, [one[0] for one in found[::2]], [one[0] for one in found[1::2]])
    assert 'but' not in text, text
    return 'the same: ' + text + ', and its sound'


def same_field():
    return same('field')


def same_walk():
    return same('walk')


def same_menus():
    return same('menus')


def same_battle():
    return same('battle')


def select():
    def one(job):
        opens, title = job[1], 'select-%d-%d' % job
        log = run(title, 'select', *BOTH, opens=opens)
        assert log.count('map: room') == opens, 'opened %d times, not %d' % (log.count('map: room'), opens)
        paths = OUT / (title + '.ram'), OUT / (title + '.vram.png')
        found = [path.read_bytes() for path in paths]
        for path in paths:
            path.unlink()
        return [found[0]], [found[1]], re.findall(r'play: map = .*', log), 'end after (0)'

    found = list(POOL.map(one, enumerate((0, 0, 0, 1, 1, 2))))
    differ = [set(), set()]
    views = [memoryview(one[0][0]).cast('I') for one in found]
    for at in range(len(views[0])):
        kinds = {view[at] for view in views[:3]}, {view[at] for view in views[3:]}
        if len(kinds[0]) == len(kinds[1]) == 1 and kinds[0] != kinds[1]:
            differ[0].add(at * 4)
    places = forward.quickbattle.symbols()
    names = sorted({forward.quickbattle.owner(places, at)[0] for at in differ[0]})
    assert all(one[2] == found[0][2] for one in found), 'the party is elsewhere: %s' % [one[2] for one in found]
    assert all(one[1] == found[0][1] for one in found), 'another video memory'
    odd = [name for name in names if name not in forward.VOICES]
    assert not odd, 'other words differ: %s' % odd
    return 'opened once and twice, with scrolling: afterwards the same game%s' % (
        '; %d words of the sound driver, for the music plays on' % len(differ[0]) if differ[0] else '')


def dash():
    """a town, and the only ice there is"""
    def one(job):
        (toMap, x, z, d), charge, screen, letgo = job
        title = 'dash-%d-%d-%d-%d' % (toMap, charge, screen, letgo)
        log = run(title, 'dash', *BOTH, toMap=toMap, toX=x, toZ=z, toDir=d, charge=charge, screen=screen,
                   letgo=letgo)
        return {name: int(value) for name, value in re.findall(r'(way|slid|opened) ?= (-?\d+)', log)}

    town, ice = (4, 1152, 1230, 0), (64, 1808, 200, 0)
    jobs = [(where, charge, screen, letgo) for where in (town, ice) for charge in (8, 70) for screen, letgo in ((0, 0), (1, 0), (1, 1), (2, 0), (2, 1))]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    for (where, charge, screen, letgo), ends in found.items():
        if screen:
            plain, most = found[where, charge, 0, 0]['way'], 33 if where is town else 47
            assert ends['opened'] <= most, 'it opens after %d frames' % ends['opened']
            assert where is ice or ends['slid'] == 0, 'the leader goes on by %d dots afterwards' % ends['slid']
            assert abs(ends['way'] + ends['slid'] - plain) <= 12, '%d dots of braking, not %d' % (ends['way'] + ends['slid'], plain)
    return 'map and menu open when the leader has braked, as after letting go; nobody runs on afterwards (on ice the rest of a long slide)'


def bound():
    run('bound', 'bound', *BOTH)
    return 'with a use in the game, or beside L1, it is the game\'s; all six buttons lead to the title'


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    os.environ['BEFORE'] = old
    forward.quickbattle.POOL, forward.quickbattle.OUT = POOL, OUT
    return forward.quickbattle.before()


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    forward.OUT = forward.quickbattle.OUT = resolution.OUT = OUT
    failed = done = 0
    for one in marks, doors, unseen, shapes, sign, looks, islands, people, chests, trail, kept, kept_files, gone, same_field, same_walk, same_menus, same_battle, select, dash, bound, before:
        if names and not any(one.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-12sok: %s' % (one.__name__, one()), flush=True)
        except AssertionError as error:
            print('%-12sFAILS: %s' % (one.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
