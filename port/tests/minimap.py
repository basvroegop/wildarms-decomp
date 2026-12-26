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
    looks       the two looks: the flat one has the ground alone, the tiles all of the room; the word of the third, which is no more, gives the tiles
    islands     ground that no door leads to on foot stays on the flat map once the party has stood there
    people      a dot for each person, where he stands in memory and where he goes; none for anything hidden, or not seen yet
    chests      a box for each closed chest; one that is opened gets the mark of an open one; without the options neither are there
    treasure    on every map: the marks and counts are those of the console's memory, with the game's flags as they are, all clear, all
                set and at random; and what is in each chest is what its script gives in the listing. Malduke's four maps count as one
    pyramids    the six Elw Pyramids are one map, and each counts the chests behind its own doors: found by following the doors
    rooms       whole rooms: what has been seen is as without, the rest half as bright and half the game's picture, with its chests
    counter     the figures in the picture are the counted ones, in every corner, at 1 x and 4 x; one more when a chest is opened; none on
                a map without chests
    contents    in the rooms with the most chests: each has its label, no two overlap, none lies over a chest or outside the picture
    trail       the last steps: along the way that was walked and up to the player, after a battle, a menu and to and fro as well; none
                across a jump; in a new room from the door on
    kept        what has been seen is there again when the save is loaded, also from the other card, and not without the file beside the card
    kept_files  a file that is damaged, or cannot be written, harms nothing; the card is the same as without maps
    gone        none in a menu, on the way into a battle, in one, at the choice of a save, on the world map; Select opens nothing there
                (what it opens on the world map: largemaps.py)
    same_...    with all of it on, in every look, the game is the same: memory, video memory, log and sound, in the field, menus, a battle, on the way
    select      the large map holds the game, which then goes on as if nothing had been; it sees no button of the map's
    dash        opened in the middle of a dash, or a slide on ice, it waits until the leader has come to a stand; the settings menu too
    bound       Select as the only button of one of the game's actions is the game's, and so it is beside L1; the way back to the title works
    buttons     the large map on other buttons, any kind: in the field both open it and close it; in a menu they are the game's; the line
                below shows the button that closes; the way to the title, also with Start for the map
    hide        with the small map only the same buttons hide it and bring it back; it is there again when the large one is switched on;
                without any map Select is the game's
    rows        their row in "Controller Config.": what is chosen there works and is in the settings file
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
BOTH = '--small-map=upperright', '--large-map=on'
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
            there, here = ([step[name] for name in ('map', 'room', 'area')] for step in found[:2])
            if here != there and here[0] == number and not found[1]['running'] & 0x60000107:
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
        more = ('--fast-forward=2', '--press=100:tab*2') if held else ()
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
PERSON, CHEST, OPEN, HIDDEN = b'\x48\xf0\x60', b'\xf8\x68\xe8', b'\xc0\xa8\xd0', b'\x40\xe0\xf8'
WHOLE = '--map-rooms=whole', '--map-chests=hidden', '--map-count', '--map-contents'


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
        assert dark == tiles, 'map %d: "dark" is not the tiles' % number
        w, counts = len(tiles[0]) // 3, [0, 0, 0]
        for z in range(MARGIN * 4, (MARGIN + SMALL[1]) * 4):
            for x in range(w - (MARGIN + SMALL[0]) * 4, w - MARGIN * 4):
                a, b = (rows[z][x * 3:x * 3 + 3] for rows in (tiles, flat))
                if b == FLOOR:
                    counts[0 if a != b else 2] += 1
                elif b != EDGE and a != b:
                    counts[1] += 1                      # a wall, a roof: the flat map lets the game through there
        assert counts[0] > 2000 and counts[1] > 2000 and counts[2] < 50, 'map %d: %s dots of ground, of the rest, of ground among the tiles' % (number, counts)
        text.append('%d %d%%' % (number, 100 * counts[0] // (counts[0] + counts[1])))
    return 'the silhouette has the ground alone, and "dark" gives the tiles; of the map the ground is, on map ' + ', '.join(text)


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
                          open=flags & 0x4000 and other > 0 and isOpen,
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


def compare_marks(title, step, state, kind, colour, keep=False):
    rows = (read if keep else take)(OUT / ('%s-%d.png' % (title, step)))
    path = OUT / ('%s-%d.ram' % (title, step))
    ram = path.read_bytes()
    if not keep:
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
    opened = [compare_marks(on, step, found[step], 'open', OPEN, True)[2] for step in range(3)]
    marks = [compare_marks(on, step, found[step], 'chest', CHEST)[2] for step in range(3)]
    left = 320 - MARGIN - (found[0]['x1'] - found[0]['x0']) * TILE          # the whole room is on the map
    at = (left + (names['x'] / 16 - found[0]['x0']) * TILE) * 4
    there = [any(abs(x - at) < 5 for x, _ in some) for some in marks]       # in part under the box beside it
    assert len(marks[0]) >= 8 and len(marks[2]) == len(marks[0]) - 1 and there == [True, True, False], 'is the opened one there: %s, of %s' % (there, marks)
    assert not any(abs(x - at) < 5 for x, _ in opened[0]) and any(abs(x - at) < 5 for x, _ in opened[2]), 'the opened one has no mark: %s' % opened
    for step in range(3):
        rows = take(OUT / ('%s-%d.png' % (off, step)))
        (OUT / ('%s-%d.ram' % (off, step))).unlink()
        assert not any(blobs(rows, colour) for colour in (CHEST, OPEN, HIDDEN, PERSON)), 'marks without the options'
    return '%d of them, %d when one has been opened, and that one has the open mark; none without the option' % (len(marks[0]), len(marks[2]))


def scripts(number):
    """from the listing of a map: what the script of each kind of actor adds, {kind: (its own item?, items, money, [name])}"""
    lines, places, kinds, section = [], {}, {}, ''
    for line in (Path('build/maps') / ('map%03d.txt' % number)).read_text('latin1').splitlines():
        if line.startswith('; '):
            section = line
        kind = re.match(r'  [0-9A-F]{5}  \.offset (?:L_([0-9A-F]{5}))?\S*\s*; (\d+)$', line)
        label = re.match(r'L_([0-9A-F]{5}):', line)
        command = re.match(r'  [0-9A-F]{5}  (.*)', line)
        if kind and 'kindScripts' in section:
            kinds[int(kind[2])] = kind[1]
        elif label:
            places[label[1]] = len(lines)
        elif command:
            lines.append(command[1])

    def follow(start):
        todo, reached = [places.get(start)], set()
        while todo:
            i = todo.pop()
            while i is not None and i < len(lines) and i not in reached:
                reached.add(i)
                todo += [places.get(to) for to in re.findall(r'(?:else|Jump|Call|Break) L_([0-9A-F]{5})', lines[i])]
                if re.match(r'(Return|End|Jump|Break|Restart|Ending)\b', lines[i]):
                    break
                i += 1
        return [lines[i] for i in sorted(reached)]

    found = {}
    for kind, start in kinds.items():
        text = follow(start) if start else []
        adds = [re.match(r'Let (item|arm|\w*[dD]raw|tool)\.add\(([^)]*)\)(?:  ; (.*))?', line) for line in text]
        adds = [m for m in adds if m and not m[2].startswith('-2')]
        names, last = [], None
        for line in text:
            number = re.match(r'Let var\[0\] = (\d+)(?:  ; (.*))?$', line)
            last = int(number[1]) if number else last
            m = re.match(r'Let (item|arm|\w*[dD]raw|tool)\.add\((var\[0\]|\d+)\)', re.sub(r'\((\d+) \+ 16\)', r'\1', line))
            if m and (m[2] != 'var[0]' or last is not None):
                names.append((m[1], last if m[2] == 'var[0]' else int(m[2])))
        found[kind] = 'Let var[0] = var[12]' in text, bool(adds), any('Let gella = (gella + var[0])' in line for line in text), names
    return found


# Who gives a Fast Draw and has no mark: three scenes that nobody can miss and two people. {(map, kind)}
NO_PLACES = {(38, 28), (54, 66), (57, 122), (9, 64), (30, 124), (31, 124), (32, 124), (33, 124)}
LAMPS = {(45, 48): 0x200, (45, 49): 0x201}          # one that is lit does nothing more
FASTDRAWS = 0x3A4                                   # in gameState: 16 times a number and a cost; 0xFF: none
FASTDRAW = 10000                                    # behind the numbers of the flags


def names_of(ram, table, count, before=0):
    """the names of one of the game's tables of texts, with so many bytes before each"""
    at = dict((name, at) for at, name in forward.quickbattle.symbols())[table] & 0x1FFFFF
    found = []
    for i in range(count):
        text = struct.unpack_from('<I', ram, at + i * 4)[0] + before & 0x1FFFFF
        found.append(ram[text:ram.index(0, text)])
    return found


def flag_of(ram, places, flag):
    return struct.unpack_from('<I', ram, (places['gameFlags'] & 0x1FFFFF) + flag // 32 * 4)[0] >> flag % 32 & 1


def treasures(ram, number, listing):
    """from the console's memory and the listing: {kind of mark: [(actor, x, z, contents)]}, and the flags to count {chest or hidden: set},
    a Fast Draw as FASTDRAW and its number"""
    places = {name: at for at, name in forward.quickbattle.symbols()}

    def word(form, at):
        return struct.unpack_from(form, ram, at & 0x1FFFFF)

    items = names_of(ram, 'itemNames', 256, 1)
    others = dict(arm=names_of(ram, 'armNames', 8, 1), tool=names_of(ram, 'toolNames', 12))
    draws = names_of(ram, 'fastDrawNames', 16, 1)
    scriptsAt = word('<I', places['fldMap'] + LISTED['kindScripts'])[0]
    known = {n % 16 for n in ram[(places['gameState'] & 0x1FFFFF) + FASTDRAWS:][:32:2] if n != 0xFF}
    marks, flags = {'chest': [], 'open': [], 'hidden': [], 'fastdraw': []}, {'chests': set(), 'hidden': set()}
    for i in range(word('<i', places['actorCount'])[0]):
        at = places['fldActors'] + i * 0xA0
        definition, body = word('<I', at + 4)[0], word('<Iii', at + 0x3C)
        dx, dz = word('<2h', at + 0x54)
        if not definition:
            continue
        show, hide, anim, alt, _, _, kind, _, item, low, high = word('<4h4BhHH', definition)
        if word('<H', scriptsAt + kind * 2)[0] < 2:
            continue
        if number in ADLEHYDE and body[1] // 16 in range(70, 98) and body[2] // 16 in range(80, 96):
            continue                                # in one of the three houses that nothing leads to
        own, adds, money, given = listing.get(kind, (False, False, False, []))
        isChest = low & 0x4000 and (alt > 0 or item >= 0)
        isEmpty = item == -1 and not given
        isHidden = not low & 0x5800 and item != -1 and (own or adds or money or given)      # the force field of the world gives nothing
        flag = show if isChest and show >= 0 else hide
        isLost = (number, kind) in THANKS and not flag_of(ram, places, THANKS[number, kind])     # that person was not saved
        if flag >= 0 and (isHidden or isChest and not isEmpty) and not isLost:
            flags['chests' if isChest else 'hidden'].add(flag)
        draw = next((n for what, n in given if what.lower().endswith('draw')), None)
        isPlace = draw is not None and not isChest and (number, kind) not in NO_PLACES
        if isPlace:
            flags['hidden'].add(FASTDRAW + draw)
        if not body[0] & 2 or body[0] & 0x60000080 or isChest and anim < 0:
            continue
        done = flag >= 0 and flag_of(ram, places, flag)
        if own and (item < -1 or money and not adds):
            text = b'%d Gella' % abs(item)
        elif own or isHidden and not given:
            text = items[item]
        elif given:
            what, n = given[0]
            text = items[n] if what == 'item' else others[what][n] if what in others else draws[n & 15]
        else:
            text = b''
        if isPlace:
            if draw not in known and not ((number, kind) in LAMPS and flag_of(ram, places, LAMPS[number, kind])):
                marks['fastdraw'].append((i, body[1] + dx, body[2] + dz, draws[draw]))
        elif isChest:
            isOpen = done or isEmpty or show < 0 and alt > 0 and word('<h', at + LISTED['baseEntry'])[0] == alt % 100
            marks['open' if isOpen else 'chest'].append((i, body[1] + dx, body[2] + dz, b'' if isOpen else text))
        elif isHidden and not done:
            marks['hidden'].append((i, body[1] + dx, body[2] + dz, text))
    done = {flag for some in flags.values() for flag in some if (flag - FASTDRAW in known if flag >= FASTDRAW else flag_of(ram, places, flag))}
    return marks, flags, done


# where they are in the game's records, as include/main/game_state.h and fld_actor.h have them
LISTED = dict(kindScripts=64, baseEntry=0x1E)
THANKS = {(28, 122 + i): flag for i, flag in enumerate((0x74, 0x75, 0x7A, 0x78, 0x76, 0x7B, 0x73, 0x79, 0x77, 0x7C))}
MALDUKE = 67, 69, 71, 72
PYRAMIDS = 18
ADLEHYDE = 4, 23, 27, 29, 30, 31, 32, 33, 117        # the town, and later in the story


def treasure():
    numbers = sorted(set(entrances()) & {int(path.stem[3:]) for path in Path('build/maps').glob('map*.txt')})
    chance, text = random.Random(7), {}

    def one(number):
        title, listing, found = 'treasure-%d' % number, scripts(number), []
        play = OUT / (title + '.play')
        lines = ['include port/tests/load.play\nwait 10\ninclude port/tests/goto.play\nwait 40\n']
        for kind in range(4):                       # as they are, clear, set, at random; all in one moment of the game
            if kind:
                lines += ['poke gameFlags+%d:4 = %d\n' % (i * 4, (0, 0xFFFFFFFF, chance.getrandbits(32))[kind - 1]) for i in range(40)]
                lines += ['poke gameState+%d:1 = %d\n' % (FASTDRAWS + n * 2, (255, n + 16 * (n % 2), chance.choice((255, n, n + 16)))[kind - 1])
                          for n in range(16)]
            lines += ['map 0 %s-%d\ndump %s-%d.ram\n' % (OUT / title, kind, OUT / title, kind)]
        play.write_text(''.join(lines) + 'stop\n')
        forward.run(title, '--skip-intro', '--play=%s,slot=%d%s' % (play, FIELD, ''.join(',%s=%s' % pair for pair in entrance(number).items())),
                    program=PROGRAM, card=CARD)
        play.unlink()
        for kind in range(4):
            path = OUT / ('%s-%d.ram' % (title, kind))
            found.append((treasures(path.read_bytes(), number, listing), path.with_suffix('.txt').read_text('latin1')))
            path.unlink()
            path.with_suffix('.txt').unlink()
        return number, found

    sums, all_flags, unnamed = dict(chest=0, open=0, hidden=0, fastdraw=0), {}, []
    for number, kinds in POOL.map(one, numbers):
        if ' world 0 ' not in kinds[0][1]:          # there is no map of it
            continue
        for kind, ((marks, flags, done), said) in enumerate(kinds):
            read_marks = {name: [] for name in marks}
            for m in re.finditer(r'^(chest|open|hidden|fastdraw) (-?\d+) (-?\d+) height \d+ actor (\d+): (.*)$', said, re.M):
                read_marks[m[1]].append((int(m[4]), int(m[2]), int(m[3]), m[5].encode('latin1')))
            for name in marks:
                assert read_marks[name] == marks[name], 'map %d, flags %d: %s are %s, not %s' % (
                    number, kind, name, read_marks[name][:30], marks[name][:30])
                if kind == 1:
                    sums[name] += len(marks[name])
                    unnamed += [(number, m[0]) for m in marks[name] if not m[3] and name != 'open']
            counted = re.search(r'^count chests (\d+) of (\d+) hidden (\d+) of (\d+)', said, re.M)
            all_flags[number] = flags
            wanted = [len(flags['chests'] & done), len(flags['chests']), len(flags['hidden'] & done), len(flags['hidden'])]
            if number == PYRAMIDS:
                continue                            # each has its own: "pyramids"
            if number in MALDUKE or number == 120:
                text[number] = [int(n) for n in counted.groups()]
                assert text[number][0] == (0, text[number][1])[kind - 1] if kind in (1, 2) else True
            else:
                assert [int(n) for n in counted.groups()] == wanted, 'map %d: it counts %s, not %s' % (number, counted.groups(), wanted)
    if set(MALDUKE) | {120} <= set(text):
        whole = {name: set().union(*(all_flags[number][name] for number in MALDUKE)) for name in ('chests', 'hidden')}
        for number in (*MALDUKE, 120):
            assert text[number][1::2] == [len(whole['chests']), len(whole['hidden'])], 'Malduke, on map %d: %s' % (number, text[number])
    assert {number for number, _ in unnamed} <= {59}, 'nothing says what is in %s' % unnamed      # opened with a key: a scene, no item
    every = {name: len(set().union(*(flags[name] for flags in all_flags.values()))) for name in ('chests', 'hidden')}
    return '%d maps, the same four times over; with every flag clear %d closed chests, %d empty ones, %d hidden items and %d places with ' \
           'a Fast Draw (some on several maps); %d and %d different flags are counted; Malduke has %d chests on four maps' % (
               len(all_flags), sums['chest'], sums['open'], sums['hidden'], sums['fastdraw'], every['chests'], every['hidden'], text.get(67, (0, 0))[1])


def pyramid(n):
    """where the door of the world leads to: 1 to 6"""
    return dict(entrance(PYRAMIDS), toX=n * 512 - 256, toZ=480)


def pyramids():
    def one(n):
        title = 'pyramid-%d' % n
        run(title, 'rooms', '--map-chests', large=0, closed=1, look=0, **pyramid(n))
        for picture in OUT.glob(title + '-*.png'):
            picture.unlink()
        text = (OUT / (title + '.txt')).read_text('latin1')
        rooms = [tuple(16 * int(v) for v in m) for m in re.findall(r'^room \d+ (\d+) (\d+) (\d+) (\d+)', text, re.M)]

        def room(x, z):
            return next(i for i, (x0, z0, x1, z1) in enumerate(rooms) if x0 <= int(x) < x1 and z0 <= int(z) < z1)

        ways = {}
        for x, z, w, x1, z1 in re.findall(r'^door (\d+) (\d+) (\d+) \d+ height \d+ to -1 (\d+) (\d+)', text, re.M):
            if w != '16':                           # those are the teleporters
                ways.setdefault(room(x, z), set()).add(room(x1, z1))
        inside, todo = set(), [room(n * 512 - 256, 480)]
        while todo:
            at = todo.pop()
            inside.add(at)
            todo += ways.get(at, set()) - inside
        chests = [room(x, z) for x, z in re.findall(r'^chest (\d+) (\d+)', text, re.M)]
        count = re.search(r'^count chests (\d+) of (\d+)', text, re.M).groups()
        wanted = sum(at in inside for at in chests)
        assert count == ('0', str(wanted)), 'pyramid %d counts %s, and has %d' % (n, count, wanted)
        return inside, wanted, len(chests)

    found = list(POOL.map(one, range(1, 7)))
    assert sum(len(inside) for inside, _, _ in found) == len(set().union(*(inside for inside, _, _ in found))), 'two share a room'
    assert sum(wanted for _, wanted, _ in found) == found[0][2] == 9, 'not all of the chests: %s' % found
    return 'chests %s, together the 9 of the map' % ', '.join(str(wanted) for _, wanted, _ in found)


def half(a, b):
    return bytes((x >> 1) + (y >> 1) for x, y in zip(a, b))


def rooms():
    jobs = [(number, look) for number, look in ((63, 'tiles'), (37, 'flat'), (52, 'flat'), (11, 'tiles'))]

    def one(job):
        number, look = job
        names = dict(entrance(number), large=0, closed=1, look=('tiles', 'flat').index(look))
        found = {}
        for way, options in ('whole', WHOLE), ('seen', WHOLE[1:]), ('off', None):
            title = 'rooms-%d-%s' % (number, way)
            small = ('--small-map=upperright', *options) if options else ()
            state = states(run(title, 'rooms', *small, '--map-look=' + look, '--resolution=4', **names))[0]
            found[way] = [take(OUT / ('%s-%d.png' % (title, step))) for step in (0, 1)]
        whole, seen, off = found['whole'][0], found['seen'][0], found['off'][0]
        every = found['seen'][1]                    # as if all had been seen
        counts = dict(seen=0, through=0, nothing=0, marks=0, other=0)
        colours = CHEST, OPEN, HIDDEN, ARROW, b'\x10\x10\x18', b'\xf0\xf0\xf8', b'\xff\xc8\x30'
        w = len(whole[0]) // 3
        size, left = [min((state[a + '1'] - state[a + '0']) * TILE, SMALL['xz'.index(a)]) * 4 for a in 'xz'], w - MARGIN * 4
        for z in range(MARGIN * 4, MARGIN * 4 + size[1]):
            for x in range(left - size[0], left):
                a, b, c, d = (rows[z][x * 3:x * 3 + 3] for rows in (whole, seen, every, off))
                dark = bytes(part >> 2 for part in d)
                if a == b and b != dark:
                    counts['seen'] += 1
                elif a == dark:
                    counts['nothing'] += 1          # a hole in the room, or a place that has the same colour
                elif a == half(c, dark):
                    counts['through'] += 1
                elif a == c and a in colours:
                    counts['marks'] += 1
                else:
                    counts['other'] += 1            # a tile that moves: the picture with all of the room is of a moment later
        assert counts['seen'] > 1500 and counts['through'] > 5000 and counts['other'] < 600, 'map %d: %s' % (number, counts)
        return number, counts

    return 'dots of each kind: ' + '; '.join('map %d %s' % (number, ', '.join('%s %d' % pair for pair in counts.items())) for number, counts in POOL.map(one, jobs))


FIGURES = {'0': '6999996', '1': '2622227', '2': '691248F', '3': '6916196', '4': '26AAF22', '5': 'F8E1196', '6': '688E996', '7': 'F112244',
           '8': '6996996', '9': '6997116', '/': '1122448'}        # minimap.c


def figures(rows, by, x, z):
    """the counters in a strip whose first dot is at x, z: [(colour of the mark, text)]"""
    white, found, at = b'\xf8\xf8\xf8', [], x
    known = {tuple(int(c, 16) for c in rows): name for name, rows in FIGURES.items()}

    def dot(x, z):
        return rows[z][x * 3:x * 3 + 3]

    while True:
        found.append([dot(at + 4 * by, z + 6 * by), ''])
        at += 9 * by
        while True:
            letter = tuple(sum((dot(at + i * by, z + (1 + j) * by) == white) << 3 - i for i in range(4)) for j in range(7))
            if letter not in known:
                break
            found[-1][1] += known[letter]
            at += 5 * by
        if dot(at + 8 * by, z + 6 * by) not in (CHEST, HIDDEN):
            return [tuple(one) for one in found]
        at += 4 * by


def counter():
    corners = 'upperright', 'upperleft', 'lowerright', 'lowerleft'
    jobs = [(11, corner, by, 'hidden') for corner in corners for by in (1, 4)] + [(28, 'upperright', 2, 'on'), (PYRAMIDS, 'upperright', 3, 'on')]

    def one(job):
        number, corner, by, chests = job
        title = 'counter-%d-%s-%d' % job[:3]
        state = states(run(title, 'rooms', '--small-map=' + corner, '--resolution=%d' % by, '--map-count',
                           '--map-chests' + ('=hidden' if chests == 'hidden' else ''), large=0, closed=0, look=0, **(pyramid(5) if number == PYRAMIDS else entrance(number))))[0]
        said = re.search(r'^count chests (\S+) of (\S+) hidden (\S+) of (\S+)', (OUT / (title + '.txt')).read_text('latin1'), re.M).groups()
        rows = take(OUT / (title + '-0.png'))
        (OUT / (title + '-1.png')).unlink()
        wanted = [(CHEST, '%s/%s' % said[:2])] + ([(HIDDEN, '%s/%s' % said[2:])] if chests == 'hidden' and said[3] != '0' else [])
        width = sum(9 + 5 * len(text) for _, text in wanted) + 4 * (len(wanted) - 1)
        high = min((state['z1'] - state['z0']) * TILE, SMALL[1])
        x = MARGIN - 1 if 'left' in corner else len(rows[0]) // 3 // by - MARGIN + 1 - width
        z = MARGIN + high + 1 if 'upper' in corner else len(rows) // by - MARGIN - high - 1 - 9
        found = figures(rows, by, x * by, z * by)
        assert found == wanted, '%s: it shows %s, not %s' % (title, found, wanted)
        return found[0][1]

    found = list(POOL.map(one, jobs))

    def opened(options):                            # as in "chests"
        title = 'counter-open-%d' % len(options)
        run(title, 'actors', '--small-map=upperright', '--resolution=1', *options, **dict(entrance(28, 8), open=1, x=792, z=2412))
        for step in range(3):
            (OUT / ('%s-%d.ram' % (title, step))).unlink()
        return [take(OUT / ('%s-%d.png' % (title, step))) for step in range(3)]

    steps = opened(('--map-count',))
    texts = []
    for rows in steps:                              # the strip is as wide as its text; the room is 41 dots high here or so
        places = [(x, z) for z in range(20, 90) for x in range(230, 312) if rows[z][x * 3:x * 3 + 3] == CHEST and rows[z - 1][x * 3:x * 3 + 3] != CHEST
                  and rows[z][x * 3 - 3:x * 3] != CHEST]
        texts.append(figures(rows, 1, places[0][0] - 2, places[0][1] - 2)[0][1])
    before, after = (tuple(map(int, text.split('/'))) for text in (texts[0], texts[2]))
    assert after == (before[0] + 1, before[1]) and texts[1] == texts[0], 'an opened chest: %s' % texts
    names = dict(entrance(21), large=0, closed=0, look=0)
    with_it, without = (run('counter-none-%d' % len(options), 'rooms', '--small-map=upperright', *options, **names) for options in (('--map-count',), ()))
    pictures = [take(OUT / ('counter-none-%d-0.png' % i)) for i in (1, 0)]
    for i in 0, 1:
        (OUT / ('counter-none-%d-1.png' % i)).unlink()
    assert pictures[0] == pictures[1], 'a counter on a map without chests'
    return 'read from the pictures: %s; an opened chest: %s, then %s; none where there is no chest' % (', '.join(found), texts[0], texts[2])


def contents():
    """places beside the most chests: Mount Zenom, Adlehyde Castle, Milama, Ship Graveyard, Saint Centour, Volcannon Trap, ..."""
    # the map, where the party stands, the resolution, and whether the chests that the save has open are closed (that starts a scene on two)
    beside = lambda x, z: dict(toX=x, toZ=z, toDir=0)
    jobs = [(41, {}, 1, 1), (28, entrance(28, 8), 4, 1), (7, {}, 2, 1), (12, {}, 4, 1), (11, {}, 4, 1), (8, {}, 1, 1), (2, {}, 2, 0),
            (48, beside(1792, 216), 1, 1), (39, beside(1016, 320), 2, 1), (52, beside(2264, 680), 4, 1), (53, beside(1784, 120), 3, 1)]

    def one(job):
        number, where, by, closed = job
        title = 'contents-%d' % number
        log = run(title, 'rooms', '--large-map=on', *WHOLE, '--resolution=%d' % by, large=1, closed=closed, look=0,
                  **dict(entrance(number), **where))
        for step in 0, 2:
            (OUT / ('%s-%d.png' % (title, step))).unlink(missing_ok=True)       # the large map stays, to be looked at
        state = states(log)[0]
        inside = [m for m in re.findall(r'^(?:chest|hidden|fastdraw) (\d+) (\d+) height \d+ actor \d+: (.+)$', (OUT / (title + '.txt')).read_text('latin1'), re.M)
                  if state['x0'] * 16 <= int(m[0]) < state['x1'] * 16 and state['z0'] * 16 <= int(m[1]) < state['z1'] * 16]
        found = [(m[0], *map(int, m[1:])) for m in re.findall(r'map: (.*) at (-?\d+) (-?\d+), its mark at (-?\d+) (-?\d+), to (-?\d+) (-?\d+)', log)]
        assert 'map: room' in log, title + ': the map did not open'
        assert 'no place for' not in log, '%s: %s' % (title, re.findall('no place for.*', log))
        assert sorted(m[2] for m in inside) == sorted(one[0] for one in found), '%s: labels %s for %s' % (title, found, inside)
        for i, (name, x0, z0, x, z, x1, z1) in enumerate(found):
            assert x1 - x0 >= len(name) * 7 * by and z1 - z0 >= 12 * by, '%s: %s is too small' % (title, name)
            for other in found[:i]:
                assert x1 <= other[1] or other[5] <= x0 or z1 <= other[2] or other[6] <= z0, '%s: %s and %s overlap' % (title, name, other[0])
            for other in found:
                assert not (x0 <= other[3] < x1 and z0 <= other[4] < z1), '%s: %s covers a chest' % (title, name)
        return number, len(found), max([max(max(one[1] - one[3], one[3] - one[5], 0), max(one[2] - one[4], one[4] - one[6], 0)) // by for one in found] or [0])

    found = list(POOL.map(one, jobs))
    assert sum(count for _, count, _ in found) > 40, found
    return 'map, labels, the farthest one from its mark in dots: ' + ', '.join('%d %d %d' % one for one in found)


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
    looks = 'tiles', 'flat'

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


def dark():
    """the light that the scripts of the dark rooms leave around the leader, 40 x 40 dots and 96 x 96, in a corridor of map 37"""
    names = dict(toMap=37, toX=256, toZ=430, toDir=0)

    def one(option):
        log = run('dark%s' % option, 'dark', *BOTH, option, **names)
        steps = states(log)
        return [take(OUT / ('dark%s-%d.png' % (option, step))) for step in range(4)], steps, log.count('map: room')

    (shown, steps, opened), (hidden, same_steps, never) = POOL.map(one, ('--map-dark', '--no-map-dark'))
    assert steps == same_steps, 'the party is elsewhere'
    whole = [(steps[0][a + '1'] - steps[0][a + '0']) * TILE for a in 'xz']
    w, h = min(whole[0], SMALL[0]), min(whole[1], SMALL[1])
    left = 320 - MARGIN - w

    def lit(rows, x0, z0, x1, z1):
        return sum(max(rows[z][x * 3:x * 3 + 3]) > 40 for z in range(z0, z1) for x in range(x0, x1))

    for step in 0, 1:
        assert not lit(hidden[step], 0, TOP, 60, 230) and not lit(hidden[step], left, MARGIN, left + w, 40), 'it is not dark there'
        arrow(shown[step], left, MARGIN, left + w, MARGIN + h)
        assert [row[:left * 3 - 9] for row in shown[step]] == [row[:left * 3 - 9] for row in hidden[step]], 'more than the map changed'
    counts = [lit(shown[step], left, MARGIN, left + w, MARGIN + h) for step in (0, 1, 3)]
    assert (opened, never) == (1, 0) and shown[2] != hidden[2], 'the large map: %d and %d times' % (opened, never)
    # 40 x 40 dots touch up to 4 x 4 tiles and 96 x 96 up to 7 x 7, of 2 x 2 dots on the map; and the arrow
    assert counts[0] <= 4 * 4 * 4 + 40 and counts[0] < counts[1] <= 7 * 7 * 4 + 40 and counts[2] > counts[1] * 2, 'of the room it shows %s' % counts
    arrow(hidden[3], left, MARGIN, left + w, MARGIN + h)
    return 'there with the setting, not without; so much of the room with a small light, a larger one and none needed: %s dots' % counts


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


FLAT = '--large-map=on', '--map-look=flat'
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
    assert set(on) == {'walk', 'menu', 'menuselect', 'walk2', 'wipe', 'battle', 'battleselect', 'saves', 'world'}, set(on)
    for name in on:
        same = on[name] == off[name]
        assert same == (not name.startswith('walk')), '%s: %s' % (name, 'no map' if same else 'something is there')
    return 'nothing over ' + ', '.join(name for name in on if not name.startswith('walk'))


def same(scene):
    """as forward.py's: some runs of each kind, for some words of the memory are places of this program's"""
    def one(number):
        title = 'same_%s-%d' % (scene, number)
        wav = OUT / (title + '.wav')
        looks = ('tiles', 'flat')[number // 2 % 2]
        found = forward.look(title, scene, '--wav=%s' % wav, *(
            (*BOTH, *WHOLE, '--map-people', '--map-trail', '--map-look=' + looks) if number % 2 else ()))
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


def given_back(name, toMap=-1, rooms=0, **names):
    """select.play with the large map opened never, once and twice; rooms: and all rooms from there"""
    def one(job):
        opens, title = job[1], name + '-%d-%d' % job
        log = run(title, 'select', *BOTH, *(['--map-rooms=whole'] if rooms else []), opens=opens, toMap=toMap, rooms=rooms, **names)
        assert log.count('map: room') == opens, 'opened %d times, not %d' % (log.count('map: room'), opens)
        assert not rooms or len(re.findall('rooms: .* ways', log)) == opens, 'all rooms: not %d times' % opens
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


def select():
    return given_back('select')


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
    return 'as the only button of an action, or beside L1, it is the game\'s; all six buttons lead to the title'


KINDS = ('l2', 'r2'), ('l3', 'back1'), ('start', 'touchpad')


def map_buttons(kind):
    return ['--map-button%s=%s' % pair for pair in zip(('', '2'), KINDS[kind])] if kind < len(KINDS) else []


def buttons():
    def one(kind):
        log = run('buttons-%d' % kind, 'buttons', *BOTH, *map_buttons(kind), kind=kind)
        assert log.count('map: room') == 3, 'opened %d times' % log.count('map: room')
        assert 'the small one is' not in log, 'the small one is hidden, though there is a large one'
        assert log.count('the menu opens') == 1, 'the settings did not open once'

    list(POOL.map(one, range(len(KINDS))))
    return ', '.join('%s and %s' % kind for kind in KINDS) + ': both open and close; the game\'s in its menu; the way to the title'


def hide():
    def one(kind):
        title = 'hide-%d' % kind
        log = run(title, 'hide', BOTH[0], *map_buttons(kind), kind=kind)
        assert re.findall(r'small one is (\w+)', log) == ['hidden', 'there', 'hidden'], 'the small one: not hidden and back'
        assert log.count('map: room') == 1, 'opened %d times' % log.count('map: room')
        there, hidden, again, back = (read(OUT / ('%s-%s.png' % (title, name))) for name in ('there', 'hidden', 'again', 'back'))
        for a, b in (there, hidden), (hidden, again), (hidden, back):
            assert differ(a, b) > 1000, 'the same picture with the small one and without'

    def differ(a, b):
        return sum(x != y for one, other in zip(a, b) for x, y in zip(one, other))

    list(POOL.map(one, range(len(KINDS) + 1)))
    # with both off the button is the game's
    log = run('hide-none', 'none')
    assert 'map: ' not in log, 'a map without a map'
    return 'without a large map the same buttons hide the small one and bring it back; there again when the large one is switched on'


def rows():
    file = OUT / 'rows.txt'
    file.write_text('smallmap = upperleft\nlargemap = select\nlargemapbutton = select\nsmallmapbutton = back1\nvolume = 4\n')
    log = run('rows', 'rows', '--settings=%s' % file)
    want = ['smallmap = upperleft', 'largemap = select', 'mapbutton = square', 'smallmapbutton = back1', 'volume = 4', 'mapbutton2 = r3',
            'speedbutton = back1', 'ownbuttons = on', 'toolsbutton = select']
    assert forward.lines(file) == want, 'the file: %s' % forward.lines(file)
    assert 'settings: line' not in log, 'a complaint about an old name'
    return 'chosen, taken from another row, kept in the file, the line of the old name too, and they work'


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
    checks = [marks, doors, unseen, shapes, sign, looks, islands, people, chests, treasure, pyramids, rooms, counter, contents, trail, dark, kept,
              kept_files, gone, same_field, same_walk, same_menus, same_battle, select, dash, bound, buttons, hide, rows,
              before]
    for one in checks:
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
