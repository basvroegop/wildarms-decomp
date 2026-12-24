#!/usr/bin/env python3
"""largemaps.py -- all rooms of a map, and the map of the world, on Select; a minute

    port/pk port/tests/largemaps.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else one). The large map
of a room is looked at in minimap.py.

    rooms_plan      all rooms of many maps: every one with a door has a place, none covers another, and there is room for the ways
    rooms_seen      only the rooms the party has been in, and nothing of all rooms while there is one
    rooms_choose    from room to room: the frame is around the one that is chosen, close up it is the same room; larger, smaller and back
    houses          a town's houses are rooms of it: the same rooms, doors, items and town with the party outside, in a house, and outside
                    again; in a house the leader is in it, on the small map too, and it is the room that is shown first
    houses_seen     without whole rooms a house is there once the party has been in it
    cellar          down from a house into its cellar and up again: the game leaves the house over the town meanwhile
    rooms_select    it holds the game, which then goes on as if nothing had been
    world_place     Filgaia and Elw: the leader's arrow is where the party stands, and the map shows there what the game's picture shows
    world_edge      one sheet: it stops at its first and its last tile, with arrows where it goes on; after that triangle brings it back
                    to the party, the same picture as before
    world_towns     yellow the places that the game's own map would show, grey the others, and those only with whole rooms
    world_trail     the last steps on it
    world_item      by Select and from the item in the menu: with the large map on it opens in place of the game's, else that one does;
                    neither without the item
    world_early     "Have world map": without the Magic Map it opens too; the item, the flags and the card saved afterwards are as without
    world_select    it holds the game, which then goes on as if nothing had been

What it writes goes to build/port/minimap/large/ (never into git).
"""
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import forward                                      # noqa: E402
import minimap                                      # noqa: E402
import resolution                                   # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402
from minimap import ARROW, TOP, alike, arrow, bright, take       # noqa: E402

OUT = Path('build/port/minimap/large')
PLAYS = '../largemaps/'
LINE = 14                                           # mappage.h: the line at the bottom
YELLOW, GREY = b'\xff\xc8\x30', b'\xb0\xa8\x90'
WORLDS = {0: dict(toMap=0, toX=1640, toZ=1180), 1: dict(toMap=1, toX=925, toZ=922)}
HOUSES = 64                                         # mapview.h, VIEW_RECTS: the first number of a house
TOWNS = (4, 0), (14, 0), (2, 0), (7, 1), (9, 0), (21, 0)    # maps, and which of their houses, the largest first
KNOWN = 0x4FF000                                    # eight of the towns


def run(title, play, *options, **names):
    return minimap.run(title, PLAYS + play, '--large-map=on', *options, **names)


def world(title, number, *options, by=1, known=KNOWN):
    """world.play's pictures by their names; for each, the first dot of the world in it and the dots for a tile; and what it said"""
    log = run(title, 'world', '--resolution=%d' % by, *options, known=known, **WORLDS[number])
    pictures = {path.stem[len(title) + 1:]: take(path) for path in sorted(OUT.glob(title + '-*.png'))}
    places, last = {}, None
    for line in log.splitlines():
        found = re.search(r'the world at (\d+) dots, from (-?\d+) (-?\d+)', line)
        if found:
            last = tuple(map(int, found.groups()))
        found = re.search(r'picture .*-(\w+)\.png', line)
        if found:
            places[found[1]] = last
    values = [int(value) for value in re.findall(r' ?= (-?\d+) ', re.search(r'play: gameState.*', log)[0])]
    return pictures, places, values, log


def world_place():
    said = []
    for number, by in (0, 1), (1, 1), (0, 3):
        pictures, places, values, _ = world('place-%d-%d' % (number, by), number, by=by)
        field, rows = pictures['field'], pictures['large']
        size, left, top = places['large']
        scrollX, scrollZ, leaderX, leaderZ, centreX, centreZ, viewW, viewH = values
        leaderX, leaderZ = leaderX + centreX, leaderZ + centreZ
        w, h = len(rows[0]) // 3, len(rows) - LINE * by
        x, z, _ = arrow(rows, 0, 0, w, h)
        off = max(abs(leaderX * size // 16 - left - x), abs(leaderZ * size // 16 - top - z))
        assert off <= 1.5 * by, 'world %d: the arrow is %.1f dots off' % (number, off)

        def fit(by_x, by_z, scale):
            pairs = []
            for tz in range(scrollZ // 16 + 3, (scrollZ + viewH) // 16 - 3):
                for tx in range(scrollX // 16 + 3, (scrollX + viewW) // 16 - 3):
                    px = int(((tx * 16 - scrollX - viewW // 2) * scale + 160) * by)
                    pz = int(((tz * 16 - scrollZ - viewH // 2) * scale + 112 + TOP) * by)
                    mx, mz = (tx + by_x) * size - left, (tz + by_z) * size - top
                    if abs(tx * 16 - leaderX) < 40 and abs(tz * 16 - leaderZ) < 40 or not (0 <= mx < w - size and 0 <= mz < h - size):
                        continue
                    wide = int(16 * scale * by)
                    pairs.append((bright(field, px, pz, px + wide, pz + wide), bright(rows, mx, mz, mx + size, mz + size)))
            assert len(pairs) > 60, 'only %d tiles' % len(pairs)
            return alike(pairs)

        best, scale = max((fit(0, 0, 1 + step / 50), 1 + step / 50) for step in range(20))      # the game shows the world a little larger
        beside = max(fit(*way, scale) for way in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        assert best > 0.8 and best > beside + 0.02, 'world %d at %d x: %.2f, and a tile beside it %.2f' % (number, by, best, beside)
        said.append('%.2f (%.2f x)' % (best, scale))
    return 'the leader and the tiles are at their places in both worlds: %s alike' % ', '.join(said)


def sides(rows, w, h, by):
    """at which sides of the page there is an arrow: by the dots of its tip and of the middle of its base"""
    tip, base = 5 * by, 10 * by - 1
    places = dict(left=((tip, h // 2), (base, h // 2)), right=((w - 1 - tip, h // 2), (w - 1 - base, h // 2)),
                  up=((w // 2, tip), (w // 2, base)), down=((w // 2, h - 1 - tip), (w // 2, h - 1 - base)))
    return ' '.join(side for side, ends in places.items() if all(rows[z][x * 3:x * 3 + 3] == b'\xF8\xF8\xF8' for x, z in ends))


def world_edge():
    """one sheet: it stops at its own edges, with arrows where it goes on, and triangle brings it back to the party"""
    said = []
    for number, by, wide in (0, 1, 256), (0, 3, 256), (1, 3, 110):
        title = 'edge-%d-%d' % (number, by)
        pictures, places, _, _ = world(title, number, by=by)
        large = pictures['large']
        size, w, h = places['large'][0], len(large[0]) // 3, len(large) - LINE * by
        assert places['first'] == (size, 0, 0), '%s: it goes on before its first tile: %s' % (title, places['first'])
        assert places['last'] == (size, wide * size - w, wide * size - h), '%s: %s is not its last corner' % (title, places['last'])
        for name in 'again', 'party':
            assert places[name] == places['large'] and pictures[name] == large, '%s: %s is another picture' % (title, name)
        ends = {name: sides(pictures[name], w, h, by) for name in ('first', 'last')}
        assert ends == {'first': 'right down', 'last': 'left up'}, '%s: arrows %s' % (title, ends)
        said.append('%d tiles at %d x' % (wide, by))
    return 'the world ends after its %s; triangle shows the same picture as before' % ', '.join(said)


def rooms(title, number, *options, by=1, also=(-1, 0), more=1):
    """rooms.play's log, and of the first plan in it {room: (x, z, w, h)}"""
    log = run(title, 'rooms', '--resolution=%d' % by, *options, alsoX=also[0], alsoZ=also[1], more=more,
              **minimap.entrance(number))
    plan = log[:log.find('chosen')]
    return log, {int(m[0]): tuple(map(int, m[1:])) for m in re.findall(r'rooms: (\d+) at (\d+) (\d+), (\d+) x (\d+) tiles', plan)}


def rooms_plan():
    def one(number):
        title = 'plan-%d' % number
        log, plan = rooms(title, number, '--map-rooms=whole', more=0)
        text = (OUT / (title + '.txt')).read_text('latin1')
        every = {int(m[0]): tuple(map(int, m[1:])) for m in re.findall(r'^room (\d+) (\d+) (\d+) (\d+) (\d+)', text, re.M)}
        doors = [tuple(map(int, m)) for m in re.findall(r'^door (\d+) (\d+) .* to -1 (\d+) (\d+)', text, re.M)]
        within = lambda x, z: next((n for n, (x0, z0, x1, z1) in sorted(every.items()) if x0 * 16 <= x < x1 * 16 and z0 * 16 <= z < z1 * 16), None)
        wanted = {within(*door[i:i + 2]) for door in doors for i in (0, 2) if door[i] or door[i + 1]} - {None}
        assert wanted <= set(plan), 'map %d: no place for %s' % (number, wanted - set(plan))
        for room, (x, z, w, h) in plan.items():
            assert (w, h) == (every[room][2] - every[room][0], every[room][3] - every[room][1]), 'map %d: room %d is not whole' % (number, room)
            for other, (x1, z1, w1, h1) in plan.items():
                assert room == other or x >= x1 + w1 + 4 or x1 >= x + w + 4 or z >= z1 + h1 + 4 or z1 >= z + h + 4, 'map %d: %d and %d' % (
                    number, room, other)
        assert sum(int(n) for n in re.findall(r'chosen, .* (\d+) drawn', log)) == len(plan), 'map %d: not all are drawn' % number
        return len(plan)

    numbers = 2, 4, 6, 7, 8, 9, 11, 12, 13, 14, 16, 18, 28, 37, 41, 42, 46, 49, 56, 61, 63, 67
    return '%s rooms on maps %s' % (', '.join(map(str, minimap.POOL.map(one, numbers))), ', '.join(map(str, numbers)))


def rooms_seen():
    log, _ = rooms('seen-1', 37, more=0)
    assert 'map: room' in log and 'rooms:' not in log, 'all rooms, with only one that has been seen'
    first = int(re.search(r'map: room (\d+)', log)[1])
    log, plan = rooms('seen-2', 37, also=(672, 484), more=0)              # where a door of the map leads
    assert len(plan) == 2 and first in plan, 'rooms %s, seen %d and one more' % (sorted(plan), first)
    return 'none with one room, two after another one has been seen'


def corners(rows, x0, z0, x1, z1):
    """the colours of the corners of a frame, as far as they are in the picture, and of the dots beside them"""
    w, h, on, off = len(rows[0]) // 3, len(rows), [], []
    for x, out_x in (x0, x0 - 1), (x1 - 1, x1):
        for z in z0, z1 - 1:
            if 0 <= out_x < w and 0 <= x < w and 0 <= z < h:
                on.append(rows[z][x * 3:x * 3 + 3])
                off.append(rows[z][out_x * 3:out_x * 3 + 3])
    return on, off


def rooms_choose():
    said = []
    for number, by in (18, 1), (41, 3), (37, 4):
        title = 'choose-%d' % number
        log, plan = rooms(title, number, '--map-rooms=whole', by=by)
        pictures = {path.stem[len(title) + 1:]: take(path) for path in OUT.glob(title + '-*.png')}
        states, state, shown = {}, None, None
        for line in log.splitlines():
            found = re.search(r'rooms: (\d+) chosen, at (\d+) dots, from (-?\d+) (-?\d+)', line)
            state = tuple(map(int, found.groups())) if found else state
            found = re.search(r'map: shows room (\d+), (\d+) x (\d+) tiles at (\d+) dots', line)
            shown = tuple(map(int, found.groups())) if found else shown
            found = re.search(r'picture .*-(\w+)\.png', line)
            if found:
                states[found[1]] = state, shown
        own = states['room'][1][0]
        assert states['all'][0][0] == own, 'map %d: room %d is chosen first, the party is in %d' % (number, states['all'][0][0], own)
        for name in 'all', 'chosen', 'larger', 'smaller':
            room, size, left, top = states[name][0]
            x, z, w, h = plan[room]
            x0, z0 = x * size - left - 2 * by, z * size - top - 2 * by
            on, off = corners(pictures[name], x0, z0, x0 + w * size + 4 * by, z0 + h * size + 4 * by)
            white = b'\xf8' * 3                      # a way can lead over a corner
            assert on.count(white) >= max(len(on) - 1, 1) and white not in off, 'map %d, %s: no white frame around room %d: %s, beside it %s' % (number, name, room, on, off)
        room, size, left, top = states['chosen'][0]
        assert room != own and states['close'][1][0] == room, 'map %d: room %d chosen, %d shown close up' % (number, room, states['close'][1][0])
        assert states['smaller'][0][1] < states['larger'][0][1] and states['larger'][0][1] > size, 'map %d: no other sizes' % number
        assert states['back'][1][0] == own and pictures['back'] == pictures['room'], 'map %d: not back at the party\'s room' % number
        # each tile of the chosen room as it is close up
        _, cols, lines, tile = states['close'][1]
        rows, close = pictures['larger'], pictures['close']
        _, size, left, top = states['larger'][0]
        x, z, _, _ = plan[room]
        w, h = len(close[0]) // 3, len(close)
        if cols * tile <= w - 32 * by and lines * tile <= h - 32 * by:
            x1, z1 = (w - cols * tile) // 2, (h - lines * tile) // 2

            def fit(by_x, by_z):
                pairs = []
                for tz in range(2, lines - 2):
                    for tx in range(2, cols - 2):
                        a, b = (x + tx + by_x) * size - left, (z + tz + by_z) * size - top
                        if 0 <= a < w - size and 20 * by <= b < h - 32 * by - size:
                            pairs.append((bright(rows, a, b, a + size, b + size),
                                          bright(close, x1 + tx * tile, z1 + tz * tile, x1 + (tx + 1) * tile, z1 + (tz + 1) * tile)))
                return alike(pairs) if len(pairs) > 100 else 0

            best, beside = fit(0, 0), max(fit(*way) for way in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            assert best > 0.5 and best > beside + 0.1, 'map %d: room %d is another one close up: %.2f, beside it %.2f' % (number, room, best, beside)
            said.append('%d: %.2f' % (number, best))
    return 'the frame, the room close up (map and how alike: %s), larger, smaller and back' % ', '.join(said)


def dump(path):
    """what "map" has written: the lines of doors, hidden items and rooms, which stay the same"""
    text = path.read_text('latin1')
    return [line for line in text.splitlines() if re.match('door|hidden|room|fastdraw|chest|open|count', line)]


def house(title, number, size):
    """the size-th house of a town, the largest first, and the door to it in the town: room, x, z"""
    run(title, 'rooms', '--map-rooms=whole', alsoX=-1, alsoZ=0, more=0, **minimap.entrance(number))
    lines = dump(OUT / (title + '.txt'))
    every = {int(m[0]): m[1:] for m in (tuple(map(int, re.findall(r'\d+', line)[:5])) for line in lines if line.startswith('room'))}
    found = []
    for line in lines:
        m = re.match(r'door (\d+) (\d+) .* to -1 (\d+) (\d+)$', line)
        if m:
            x, z, to_x, to_z = map(int, m.groups())
            for room, (x0, z0, x1, z1) in every.items():
                if room >= HOUSES and x0 * 16 <= to_x < x1 * 16 and z0 * 16 <= to_z < z1 * 16 and x < every[0][2] * 16 and z < every[0][3] * 16:
                    found.append(((x1 - x0) * (z1 - z0), room, x, z))
    return sorted(found, reverse=True)[size][1:]


def houses():
    """a town's houses are rooms of it, wherever the party is: from outside, in a house, and outside again"""
    def one(job):
        number, size = job
        title = 'houses-%d' % number
        room, x, z = house(title + '-first', number, size)
        log = run(title, 'houses', '--small-map=upperright', '--map-rooms=whole', '--map-chests=hidden', '--resolution=3', toMap=number,
                  toX=x, toZ=z + 24, toDir=0)
        steps = minimap.states(log)
        assert [step['area'] >= 0 for step in steps] == [False, True, False], 'map %d: not in and out: %s' % (number, [s['area'] for s in steps])
        assert steps[1]['area'] == room - HOUSES, 'map %d: in house %d, not %d' % (number, steps[1]['area'], room - HOUSES)
        fits = [minimap.check(take(OUT / ('%s-%d.png' % (title, step))), steps[step], 3) for step in (0, 1, 2)]
        shown = [int(n) for n in re.findall(r'map: shows room (\d+)', log)]
        assert shown[0] == shown[-1] == steps[0]['room'] and room in shown, 'map %d: rooms %s shown, the house is %d' % (number, shown, room)
        first, second, third = (dump(OUT / ('%s-%s.txt' % (title, name))) for name in ('out', 'in', 'again'))
        assert first == second == third, 'map %d: other doors, items or rooms from inside: %s' % (number, sorted(set(first) ^ set(second))[:4])
        plans = [re.findall(r'rooms: (\d+ at .* tiles)', part.split('chosen')[0]) for part in log.split(' ways, ')[1:]]
        assert len(plans) == 3 and plans[0] == plans[1] == plans[2], 'map %d: another plan from inside: %s' % (number, plans)
        # the town as it is outside, also under the house: where the game shows the house now, but for the ways that cross it
        out, inside = minimap.read(OUT / (title + '-out.png')), minimap.read(OUT / (title + '-in.png'))
        views = {name: tuple(map(int, re.findall(r'chosen, at (\d+) dots, from (-?\d+) (-?\d+)', log[:log.index('%s-%s.png' % (title, name))])[-1]))
                 for name in ('out', 'in')}
        townX, townZ = map(int, re.search(r'rooms: 0 at (\d+) (\d+),', log).groups())
        size, wrong, count = views['in'][0], 0, 0
        for dz in range(steps[1]['z0'] * size, steps[1]['z1'] * size):
            for dx in range(steps[1]['x0'] * size, steps[1]['x1'] * size):
                (xa, za), (xb, zb) = ((townX * size - left + dx, townZ * size - top + dz) for _, left, top in (views['out'], views['in']))
                count += 1
                wrong += max(abs(a - b) for a, b in zip(out[za][xa * 3:xa * 3 + 3], inside[zb][xb * 3:xb * 3 + 3])) > 16    # its light changes
        assert count > 500 and wrong < count * 0.25, 'map %d: the town is another one under the house: %d of %d dots' % (number, wrong, count)
        return '%d: %.2f, %d%%' % (number, min(fits), wrong * 100 // count)

    return 'the same with the party in a house as from outside, on maps %s of the dots under the house another colour (a way)' % (
        ', '.join(minimap.POOL.map(one, TOWNS)))


def houses_seen():
    """a house is there once the party has been in it, and stays; it is not taken for a part of the town"""
    room, x, z = house('entered-first', 14, 0)
    log = run('entered', 'houses', toMap=14, toX=x, toZ=z + 24, toDir=0)
    opened = re.split(r'picture .*-(?:out|in|again)\.png', log)[:3]
    plans = [sorted(set(int(n) for n in re.findall(r'rooms: (\d+) at', part))) for part in opened]
    assert plans == [[], [0, room], [0, room]], 'the rooms outside, inside and outside again: %s, the house is %d' % (plans, room)
    return 'the town alone before the party goes in, both in it and afterwards'


def cellar():
    """from a house down into its cellar, a room of the map, while the house stays over the town, and up again"""
    title = 'cellar'
    room, x, z = house(title + '-first', 14, 0)
    log = run(title, 'cellar', '--small-map=upperright', '--map-rooms=whole', '--map-chests=hidden', '--map-trail', '--resolution=3', toMap=14,
              toX=x, toZ=z + 24, toDir=0, downX=304, downZ=156)
    steps = minimap.states(log)
    assert [(step['room'], step['area']) for step in steps] == [(0, room - HOUSES), (1, room - HOUSES), (0, room - HOUSES)], 'not down and up'
    shown = [int(n) for n in re.findall(r'map: shows room (\d+)', log)]
    assert shown == [1, 1, room], 'the rooms shown in the cellar and in the house %d: %s' % (room, shown)
    first, second = (dump(OUT / ('%s-%s.txt' % (title, name))) for name in ('cellar', 'again'))
    assert first == second == dump(OUT / (title + '-first.txt')), 'other doors, items or rooms from the cellar'
    doors = [tuple(map(int, m)) for m in re.findall(r'^door (\d+) (\d+) .* to -1 (\d+) (\d+)', '\n'.join(first), re.M)]
    up = [door for door in doors if 480 <= door[0] < 800 and door[1] >= 1616]
    assert len(up) == 1 and 320 <= up[0][2] < 640 and 1168 <= up[0][3] < 1584, 'the stairs do not lead to the house: %s' % up
    return 'the cellar is shown, then the house, and the stairs lead from one to the other'


def rooms_select():
    return minimap.given_back('rooms', rooms=1, **minimap.entrance(37))


def squares(rows, colour):
    """how many marks of a colour, by the dots of a mark"""
    return sum(row[x:x + 3] == colour for row in rows for x in range(0, len(row), 3)) / 15 ** 2


def world_towns():
    counts = {}
    for title, options in ('seen', ()), ('whole', ('--map-rooms=whole',)):
        pictures, _, _, log = world('towns-' + title, 0, *options, by=3)
        shown, every, known = map(int, re.search(r'the world, (\d+) of its (\d+) places, (\d+) known', log).groups())
        yellow, grey = squares(pictures['small'], YELLOW), squares(pictures['small'], GREY)
        assert known == 8, '%d known, and the game shows 8' % known
        assert yellow > known - 1, '%.1f yellow marks for %d places' % (yellow, known)      # one can be under the arrow or a name
        assert shown == known and grey == 0 if title == 'seen' else grey > ( shown - known ) * 0.75, '%s: %.1f grey ones, %d places' % (
            title, grey, shown)
        counts[title] = shown
        parts = re.split(r'the world at (\d+) dots', log)
        for part, size in zip(parts[::2], map(int, parts[1::2])):       # at each size: no name lies over a place, its own or another
            names = [(m[0], *map(int, m[1:])) for m in re.findall(r'map: (.*) at (-?\d+) (-?\d+), its mark at (-?\d+) (-?\d+), to (-?\d+) (-?\d+)', part)]
            for name, x0, z0, _, _, x1, z1 in names:
                for other, _, _, x, z, _, _ in names:
                    assert not (x0 - 3 < x < x1 + 3 and z0 - 3 < z < z1 + 3), 'at %d dots %s covers the place of %s' % (size, name, other)
            counts['sizes'] = counts.get('sizes', set()) | ({size} if names else set())
    return '%d places, with whole rooms %d; no name lies over a place, at %s dots for a tile' % (
        counts['seen'], counts['whole'], ', '.join(map(str, sorted(counts['sizes']))))


def world_trail():
    def one(option):
        run('trail' + option, 'worldtrail', '--resolution=3', option, known=0, **WORLDS[1])
        return take(OUT / ('trail%s-open.png' % option))

    on, off = minimap.POOL.map(one, ('--map-trail', '--no-map-trail'))
    dots = [(x, z) for z in range(len(on)) for x in range(len(on[0]) // 3) if on[z][x * 3:x * 3 + 3] != off[z][x * 3:x * 3 + 3]]
    x, z, _ = arrow(off, 0, 0, len(off[0]) // 3, len(off) - LINE * 3)
    assert dots, 'no steps'
    wide, high = (max(place[i] for place in dots) - min(place[i] for place in dots) for i in (0, 1))
    assert min(max(abs(p[0] - x), abs(p[1] - z)) for p in dots) < 40, 'the steps do not lead to the leader'
    assert max(wide, high) > 40, 'only %d x %d dots of steps' % (wide, high)
    return 'the steps lead to the leader, over %d x %d dots' % (wide, high)


def world_item():
    for large in 0, 1:
        minimap.run('item-%d' % large, PLAYS + 'item', '--large-map=' + ('off', 'on')[large], large=large, known=KNOWN, **WORLDS[0])
    return 'by Select and from the menu; the game\'s own when the large map is off'


def world_early():
    """the option opens the map without the item, and that is all it does: the same items and flags, and the same card afterwards"""
    places = {name: at for at, name in forward.quickbattle.symbols()}
    items, flags, script = places['gameState'] + 0x174, places['gameFlags'], places['scriptBlock']

    def one(job):
        item, option, presses = job
        title, opens = 'early-%d%d%d' % job, int(presses and (item or option))
        card = OUT / (title + '.mcd')
        shutil.copy(CARD, card)
        done = subprocess.run(['timeout', '200', PROGRAM, '--headless', '--fast', '--skip-intro', '--log=sys', '--card1=%s' % card,
                               '--card2=none', '--large-map=on', '--%searly-world-map' % ('' if option else 'no-'),
                               '--play=%s,%s' % ('port/tests/largemaps/early.play', ','.join('%s=%s' % pair for pair in dict(
                                   WORLDS[0], name=OUT / title, slot=1, to=3, item=item, opens=opens, presses=presses).items()))],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = done.stdout.decode('latin1')
        (OUT / (title + '.log')).write_text(log)
        assert done.returncode == 0, '%s: %s' % (title, re.findall(r'STOP.*|play: .*', log)[-1:])
        assert log.count('map: the world, ') == opens, '%s: %d maps' % (title, log.count('map: the world, '))
        path = OUT / (title + '.ram')
        memory = path.read_bytes()
        path.unlink()
        return [memory[at - 0x80000000:at - 0x80000000 + size] for at, size in ((items, 0x200), (flags, 0x80), (script, 0x200))], card.read_bytes()

    jobs = [(item, option, presses) for item in (0, 1) for option in (0, 1) for presses in (0, 1)]
    found = dict(zip(jobs, minimap.POOL.map(one, jobs)))
    before = Path(CARD).read_bytes()
    for item in 0, 1:
        kinds = [found[item, option, presses] for option in (0, 1) for presses in (0, 1)]
        assert all(kind[0] == kinds[0][0] for kind in kinds), 'other items or flags'
        assert all(kind[1] == kinds[0][1] for kind in kinds) and kinds[0][1] != before, 'another card'
    return 'without the item only with the option, with it always; items, flags and the card saved afterwards are the same'


def world_select():
    return minimap.given_back('world', known=KNOWN, **WORLDS[0])


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    forward.OUT = forward.quickbattle.OUT = resolution.OUT = minimap.OUT = OUT
    failed = done = 0
    for one in rooms_plan, rooms_seen, rooms_choose, houses, houses_seen, cellar, rooms_select, world_place, world_edge, world_towns, world_trail, world_item, world_early, world_select:
        if names and not any(one.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-15sok: %s' % (one.__name__, one()), flush=True)
        except AssertionError as error:
            print('%-15sFAILS: %s' % (one.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
