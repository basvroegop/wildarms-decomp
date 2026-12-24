#!/usr/bin/env python3
"""minimap.py -- the small map in a corner and the large one on Select; about a minute

    port/pk port/tests/minimap.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one).

    marks       on several maps, in their rooms and houses: the arrow is where the leader stands and points where they look, the map shows
                what the game's picture shows, at the place where it lies; in the small map and the large
    doors       through the ways out: afterwards it is the map of the other room, with the same three checks
    unseen      a tile that has not been in the picture is not on the map
    shapes      4:3, 16:9 and 21:9 at 1 x and 4 x: at 4 x the same map, finer; in every corner; the picture around it is untouched
    gone        none in a menu, on the way into a battle, in one, at the choice of a save, on the world map; Select opens nothing there
    same_...    with both on the game is the same: memory, video memory, log and sound, in the field, menus, a battle, on the way
    select      the large map holds the game, which then goes on as if nothing had been; it sees no button of the map's
    bound       Select with a meaning from "Controller Config." is the game's, and so it is beside L1; the way back to the title works
    before      only with BEFORE=FILE, the program as it was before these options: with them off all is the same. So:
                port/pk env BEFORE=FILE port/tests/minimap.py before; JOBS goes in the same way

What it writes goes to build/port/minimap/test/ (never into git).
"""
import os
import re
import shutil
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


def entrance(number):
    x, z, way = entrances()[number][0]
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
        found = forward.look(title, scene, '--wav=%s' % wav, *(BOTH if number % 2 else ()))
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
    def one(opens):
        title = 'select-%d' % opens
        log = run(title, 'select', *BOTH, opens=opens)
        assert log.count('map: room') == opens, 'opened %d times, not %d' % (log.count('map: room'), opens)
        paths = OUT / (title + '.ram'), OUT / (title + '.vram.png')
        found = [path.read_bytes() for path in paths]
        for path in paths:
            path.unlink()
        return [found[0]], [found[1]], re.findall(r'play: map = .*', log), 'end after (0)'

    found = list(POOL.map(one, (0, 0, 0, 1, 1, 2)))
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
    for one in marks, doors, unseen, shapes, gone, same_field, same_walk, same_menus, same_battle, select, bound, before:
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
