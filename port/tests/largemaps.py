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
    world_counts    how many treasures each place has, and how many of them the party has: the same as in the memory of the game on all of its
                    maps, one after the other, put together by place; with the flags of the save, all clear, all set and at random. Every
                    treasure of the game is in one place. Two minutes, and needs "make maps" (build/maps/)
    world_chest     a chest is opened: one more on that map and in its place
    world_untold    the line at the bottom names no place that the party has not been to, but with whole rooms
    world_arrows    those at the edges cover no name and no number
    legend_rooms    Cross opens the legend: closed at first, then every sign that the map has, once, and no other; nothing is covered or cut
                    off, in all shapes and with all button symbols; it stays as it was left, also from the room to all rooms
    legend_plain    with nothing marked: the party and the doors
    legend_world    the same on the world, with the numbers of the treasures; the names stay where they are, and the setting as it is
    legend_both     one memory for both kinds of map
    world_trail     the last steps on it
    world_item      by Select and from the item in the menu: with the large map on it opens in place of the game's, else that one does;
                    neither without the item
    world_early     "Early World Map": without the Magic Map it opens too; the item, the flags and the card saved afterwards are as without
    world_opens     the names are where they stay from the picture on in which they come: at once after a walk of a few seconds
    world_select    it holds the game, which then goes on as if nothing had been

What it writes goes to build/port/minimap/large/ (never into git).
"""
import os
import random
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


# The maps that make up a place, by its name; some are the same place at another time, with the same treasures. Only the later castle of
# Adlehyde has more than the first, and the flags say which of them is there.
PLACES = {
    'Surf Village': [2], 'Curan Abbey': [3, 19, 20, 60], 'Adlehyde': [4, 5, 27, 29, 30, 31, 32, 33, 39, 117], 'Milama Village': [7],
    'Baskar Village': [8], 'Port Timney': [9, 10, 43, 121], 'Saint Centour': [11], 'Ship Graveyard': [12, 26], 'Rosetta Town': [13],
    'Court Seim': [14], 'Tarjon Village': [15], "Vassim's Lab": [16], 'Ancient Arena': [17], 'Isolated Guild': [21, 22],
    'Forest Mound': [24], 'Sacred Shrine': [34, 52], 'Berry Cave': [35, 118], 'Memory Temple': [36], "Lolithia's Tomb": [37, 119],
    'Mountain Pass': [38], 'Guardian Shrine': [40], 'Mount Zenom': [41], 'Maze of Death': [42], 'Cage Tower': [44, 122], 'Sand River': [45],
    'Pleasing Garden': [46], 'Ghost Ship': [47], 'Volcannon Trap': [48, 124], 'Tripillar': [49], "Giant's Cradle": [50], 'Epitaph Sea': [51],
    'Photosphere': [53, 115], 'Dragon Shrine': [54], 'Wandering Isle': [55], 'Dead Sanctuary': [56], "Demon's Lab": [57], 'Forest Prison': [59],
    "Gemini's Corpse": [61, 126], 'Heaven Corridor': [62], 'Pandemonium': [63], 'Arctica Castle': [64, 123], 'Ka Dingel': [66],
    'Forgotten Ruins': [110], 'Illusion Temple': [111], 'Deserted Island': [112], 'Ancient Altar': [113], 'Snow Ravine': [114],
}
WITHOUT_MARK = {'Gate Generator': [58, 65, 68], 'Malduke': [67, 69, 71, 72, 73, 120, 125], 'The Abyss': [70]}
PYRAMIDS = 18                                       # one map; the flags of the chests in each, by the listing (minimap.py's "pyramids")
PYRAMID_CHESTS = {1: set(), 2: set(), 3: {0x345}, 4: {0x346, 0x347}, 5: {0x348, 0x349, 0x45A, 0x45B, 0x45C, 0x45D}, 6: set()}
CASTLES = [6, 116], [28]                            # of Adlehyde, before and after one of these flags
LATER = 0x3D, 0xFD, 0x198, 0x293


def said_counts(log):
    """[{place: [chests found, chests, hidden found, hidden]}] for each time that the world was opened, with those without a mark"""
    found = []
    for part in log.split('the maps of all places read')[1:]:
        lines = re.findall(r'map: (.*?)(?:, without a mark,)? has (\d+) of (\d+) chests, (\d+) of (\d+) hidden', part)
        found.append({})
        for name, *numbers in lines:
            numbers = [int(n) for n in numbers]
            assert found[-1].setdefault(name, numbers) == numbers, '%s has two numbers' % name       # several marks, one place
    return found


def world_counts():
    numbers = sorted({int(path.stem[3:]) for path in Path('build/maps').glob('map*.txt')} & set(minimap.entrances()))
    symbols = {name: at for at, name in forward.quickbattle.symbols()}

    def flags_of(number):                           # as the game has the map in its memory
        title = 'counts-%d' % number
        run(title, 'visit', '--large-map=off', **minimap.entrance(number))
        path = OUT / (title + '.ram')
        flags = minimap.treasures(path.read_bytes(), number, minimap.scripts(number))[1]
        path.unlink()
        return number, flags['chests'], flags['hidden']

    maps = {number: sets for number, *sets in minimap.POOL.map(flags_of, numbers)}
    thanks = {0xCB + kind - 122: flag for (_, kind), flag in minimap.THANKS.items()}      # ten chests that not everybody gets
    maps[28][0].update(thanks)
    every = {flag for sets in maps.values() for flag in sets[0] | sets[1]}
    chance = random.Random(3)

    def look(job):
        world_number, kind = job
        title = 'counts-world-%d-%d' % job
        play = OUT / (title + '.play')
        lines = ['include port/tests/load.play\n']
        if kind:                                    # six of the places are there only later in the story
            lines += ['let word = gameFlags+{0}:4\nif word {1} {2}\n poke gameFlags+{0}:4 = word {3} {2}\nend\n'.format(
                flag // 32 * 4, '&' if flag in (231, 248) else '!&', 1 << flag % 32, '-' if flag in (231, 248) else '+')
                for flag in (250, 251, 369, 386, 806, 1061, 231, 248)]
        lines += ['include port/tests/largemaps/toworld.play\n']
        if kind:                                    # clear, set, and at random, twice: with Adlehyde before and after
            words = [(0, 0xFFFFFFFF, chance.getrandbits(32), chance.getrandbits(32))[kind - 1] for _ in range(40)]
            for flag in LATER if kind == 3 else ():
                words[flag // 32] &= ~(1 << flag % 32)
            lines += ['poke gameFlags+%d:4 = %d\n' % (i * 4, word) for i, word in enumerate(words)]
            lines += ['poke gameState+%d:1 = %d\n' % (minimap.FASTDRAWS + n * 2, 255 if kind == 1 or n % kind == 2 else n + 16) for n in range(16)]
        lines += ['press select\nwait 60\ndump $name.ram\npress circle\nwait 10\nstop\n']
        play.write_text(''.join(lines))
        names = dict(name=OUT / title, slot=minimap.FIELD, known=KNOWN, **WORLDS[world_number])
        log = forward.run(title, '--skip-intro', '--large-map=on', '--map-rooms=whole', '--map-chests=hidden',
                          '--play=%s,%s' % (play, ','.join('%s=%s' % pair for pair in names.items())), program=minimap.PROGRAM, card=minimap.CARD)
        play.unlink()
        path = OUT / (title + '.ram')
        ram = path.read_bytes()
        path.unlink()
        drawn = {n % 16 for n in ram[(symbols['gameState'] & 0x1FFFFF) + minimap.FASTDRAWS:][:32:2] if n != 0xFF}
        done = {flag for flag in every if (flag - minimap.FASTDRAW in drawn if flag >= minimap.FASTDRAW else minimap.flag_of(ram, symbols, flag))}
        lost = {chest for chest, flag in thanks.items() if not minimap.flag_of(ram, symbols, flag)}
        isLater = any(minimap.flag_of(ram, symbols, flag) for flag in LATER)
        said, = said_counts(log)
        for name, numbers in said.items():
            if name.startswith('Elw Pyramid'):
                chests = PYRAMID_CHESTS[int(name[-1])]
                assert numbers == [len(chests & done), len(chests), 0, 0], '%s has %s' % (name, numbers)
                continue
            own = (WITHOUT_MARK.get(name) or PLACES[name]) + (CASTLES[isLater] if name == 'Adlehyde' else [])
            chests, hidden = (set().union(*(maps[n][i] for n in own if n in maps)) for i in (0, 1))
            chests -= lost
            wanted = [len(chests & done), len(chests), len(hidden & done), len(hidden)]
            assert numbers == wanted, 'world %d, flags %d: %s has %s, and its maps %s' % (world_number, kind, name, numbers, wanted)
        return set(said)

    seen = set().union(*minimap.POOL.map(look, [(n, kind) for n in (0, 1) for kind in range(5)]))
    assert set().union(*PYRAMID_CHESTS.values()) == maps[PYRAMIDS][0]
    placed = {flag: 'Elw Pyramid' for flag in maps[PYRAMIDS][0]}
    for name, own in {**PLACES, **WITHOUT_MARK}.items():
        for number in own + (CASTLES[0] + CASTLES[1] if name == 'Adlehyde' else []):
            for flag in maps[number][0] | maps[number][1] if number in maps else ():
                assert placed.setdefault(flag, name) == name, 'flag %#x is of %s and of %s' % (flag, placed[flag], name)
    loose = every - set(placed)
    assert loose == maps[0][1], 'in no place: %s' % sorted(loose)
    every = set(PLACES) | set(WITHOUT_MARK) | {'Elw Pyramid %d' % n for n in PYRAMID_CHESTS}
    assert every == seen, 'not told: %s' % sorted(every ^ seen)
    return '%d places of two worlds have what their %d maps have, five times over; %d treasures, each in one place, and %d in the world itself' % (
        len(seen), len(maps), len(placed), len(loose))


def world_chest():
    """Adlehyde Castle: as minimap.py's "counter" opens it"""
    into = {'in' + name[2:]: value for name, value in minimap.entrance(28, 8).items()}
    log = run('chest', 'chest', '--map-chests=hidden', '--map-rooms=whole', known=KNOWN, x=792, z=2412, **into, **WORLDS[0])
    before, after = said_counts(log)
    changed = {name: (before[name], after[name]) for name in before if before[name] != after[name]}
    found = [[int(n) for n in re.search(r'^count chests (\d+) of (\d+)', (OUT / ('chest-%s.txt' % step)).read_text('latin1'), re.M).groups()]
             for step in ('before', 'after')]
    assert found[1] == [found[0][0] + 1, found[0][1]], 'the map counts %s' % found
    old = before['Adlehyde']
    assert changed == {'Adlehyde': (old, [old[0] + 1, *old[1:]])}, 'the world counts %s' % changed
    return 'on its map %d and then %d of %d, in its place %d and then %d of %d' % (*found[0][:1], *found[1], old[0], old[0] + 1, old[1])


def world_untold():
    """The line at the bottom, for the places without a mark: with "Minimap locations" on seen only one that the party has been to"""
    def one(job):
        title, rooms, visited, *place = job
        place = dict(WORLDS[0], **(place[0] if place else {}))
        play = OUT / ('untold-%s.play' % title)
        lines = ['include port/tests/load.play\n']
        if visited is not None:
            to = minimap.entrance(visited)
            lines += ['let world%s = to%s\n' % (a, a) for a in 'XZ']
            lines += ['let %s = %s\n' % pair for pair in to.items() if pair[0].startswith('to')]
            lines += ['let toDir = 0\n'] * ('toDir' not in to) + ['include port/tests/goto.play\nwait 90\n', 'let toMap = 0\n']
            lines += ['let to%s = world%s\n' % (a, a) for a in 'XZ']
        lines += ['include port/tests/largemaps/toworld.play\npress select\nwait 60\npress circle\nwait 10\nstop\n']
        play.write_text(''.join(lines))
        names = dict(name=OUT / 'untold', slot=minimap.FIELD, known=KNOWN, **place)
        log = forward.run('untold-' + title, '--skip-intro', '--large-map=on', '--map-chests=hidden', '--map-rooms=' + rooms,
                          '--play=%s,%s' % (play, ','.join('%s=%s' % pair for pair in names.items())), program=minimap.PROGRAM, card=minimap.CARD)
        play.unlink()
        assert 'without a mark' in log, title + ': nothing was read'
        return (set(re.findall('map: (.*) is told at the bottom', log)), set(re.findall(r'map: (.*?)(?: \d+/\d+)? at -?\d+ -?\d+, its mark', log)),
                int(re.search(r'places, (\d+) known', log)[1]))

    jobs = ('seen', 'seen', None), ('malduke', 'seen', 67), ('gate', 'seen', 58), ('pyramid', 'seen', PYRAMIDS), \
        ('far', 'seen', 21), ('guild', 'seen', 21, dict(toX=448, toZ=2540)), ('whole', 'whole', None)
    (seen, names, known), (malduke, _, _), (gate, _, _), (pyramid, more, one_more), (_, _, far), (_, near, guild), (whole, every, _) = minimap.POOL.map(one, jobs)
    assert not seen, 'told without having been there: %s' % seen
    assert malduke == {'Malduke'} and gate == {'Gate Generator'}, 'after a visit: %s, %s' % (malduke, gate)
    assert not pyramid and 'Elw Pyramid' in more - names and one_more == known + 1, 'after one of six pyramids: %s, %d and then %d places' % (
        more, known, one_more)
    assert far == known and guild == known + 1 and 'Isolated Guild' in near - names, 'after one of four guilds: %d, far from it %d, beside it %d' % (
        known, far, guild)
    assert whole == set(WITHOUT_MARK), 'with whole rooms: %s' % whole
    return 'none by itself, each after a visit, all three with whole rooms; names on the map %d and %d; one pyramid and one guild for a visit to one' % (len(names), len(every))


def world_arrows():
    """At each edge with more behind it is an arrow, and none lies on a name or a number"""
    by, count, beside = 3, 0, 0
    for options in ('--aspect=4:3',), ('--aspect=16:10',):
        pictures, places, _, log = world('arrows', 0, '--map-rooms=whole', '--map-chests', *options, by=by)
        parts = re.split(r'the world at (\d+) dots', log)
        labels = {int(size): [tuple(map(int, m)) for m in re.findall(r'at (-?\d+) (-?\d+), its mark at (-?\d+) (-?\d+), to (-?\d+) (-?\d+)', part)]
                  for part, size in zip(parts[::2], parts[1::2]) if 'its mark at' in part}
        for name, rows in pictures.items():
            if name == 'field':
                continue
            size, left, top = places[name]
            w, h = len(rows[0]) // 3, len(rows) - LINE * by
            boxes = [(x0 - left, z0 - top, x1 - left, z1 - top) for x0, z0, x, z, x1, z1 in labels.get(size, ()) if 0 <= x - left < w and 0 <= z - top < h]
            edge, deep = 5 * by, 5 * by
            for there, toX, toY in (left > 0, -1, 0), (left + w < 256 * size, 1, 0), (top > 0, 0, -1), (top + h < 256 * size, 0, 1):
                tip = edge if toX + toY < 0 else (w if toX else h) - 1 - edge
                found = []
                for at in range(deep, (h if toX else w) - deep):
                    dots = [(tip - toX * j, at + k) if toX else (at + k, tip - toY * j) for j in range(deep) for k in (-j, 0, j)]
                    if all(rows[y][x * 3:x * 3 + 3] == b'\xf8\xf8\xf8' for x, y in dots):
                        found.append((at, min(x for x, _ in dots), min(y for _, y in dots), max(x for x, _ in dots), max(y for _, y in dots)))
                assert len(found) == there, '%s %s: %d arrows to %d %d' % (options[0], name, len(found), toX, toY)
                for at, x0, y0, x1, y1 in found:
                    assert not any(x0 < b[2] and b[0] <= x1 and y0 < b[3] and b[1] <= y1 for b in boxes), '%s: an arrow on a name' % name
                    count += 1
                    beside += at != (h if toX else w) // 2
    assert beside, 'no name was at the middle of an edge: this shows nothing'
    return '%d arrows, %d of them beside the middle, where a name was' % (count, beside)


SHOPS = {'inn': 'Inn', 'items': 'Items', 'gear': 'Weapons', 'guild': 'Magic Guild', 'smith': 'ARM smith', 'reload': 'Reload', 'healer': 'Healer',
         'save': 'Save'}
MARKS = {'chest': 'Chest', 'open': 'Opened', 'hidden': 'Hidden item', 'fastdraw': 'Fast Draw', 'person': 'Person'}
EVERY = ('--map-shops=all', '--map-rooms=whole', '--map-chests=hidden', '--map-people', '--map-trail', '--map-count')
SHAPES = [('--resolution=%d' % by, '--aspect=' + aspect, '--buttons=' + buttons)
          for by, aspect, buttons in ((1, '4:3', 'playstation'), (1, '4:3', 'nintendo'), (1, '4:3', 'keyboard'), (1, '4:3', 'xbox'), (3, '16:10', 'deck'), (4, '16:9', 'ps5'))]


def legends(log, title):
    """for each picture the legend in it: [(sign, x, y)], as it was drawn last"""
    found, now, since = {}, [], []
    for line in log.splitlines():
        entry = re.search(r'legend: (.*) at (\d+) (\d+)', line)
        picture = re.search(r'picture .*%s-([\w-]+)\.png' % re.escape(title), line)
        if entry:
            since.append((entry[1], int(entry[2]), int(entry[3])))
        elif re.search(r'map: shows room|rooms: \d+ chosen|the world at', line):       # said when all of it has been drawn
            now, since = since, []
        elif picture:
            found[picture[1]] = now
    return found


def check_legend(title, page, legend, rows, by, below=1):
    """each sign once, whole and inside the page, on lines without a gap; the buttons fit; below: the lines under it. Its first row"""
    w, h, bottom = len(rows[0]) // 3, len(rows), len(rows) - below * LINE * by
    names = [name for name, _, _ in legend]
    assert names and len(names) == len(set(names)), '%s, %s: twice in the legend: %s' % (title, page, names)
    lines = sorted({y for _, _, y in legend})
    top = lines[0] - by
    assert [y - top for y in lines] == [by + i * LINE * by for i in range(len(lines))] and lines[-1] == bottom - (LINE - 1) * by, '%s, %s: lines at %s of %d' % (
        title, page, lines, h)
    assert (h - top) * 5 <= h * 2, '%s, %s: %d of %d rows' % (title, page, h - top, h)
    for name, x, y in legend:
        there = [row[x * 3:(x + 11 * by) * 3] for row in rows[y:y + 11 * by]]
        assert any(max(row) > 0x60 for row in there), '%s, %s: no sign for %s' % (title, page, name)
    for y in range(top, h):                         # nothing reaches the right edge: no word is cut off
        if bottom <= y < h - LINE * by:
            continue                                # but the names of places that have no mark, on a narrow picture
        assert max(rows[y][(w - 2 * by) * 3:]) < 0x60, '%s, %s: cut off at row %d' % (title, page, y)
    return top


def legend_rooms():
    """the legend of a room's map and of all rooms, over towns and dungeons"""
    def one(job):
        number, shape = job
        by, title = int(shape[0][-1]), 'legend-%d-%s' % (number, shape[2][10:])
        log = run(title, 'legend', *EVERY, *shape, rooms=1, **minimap.entrance(number))
        pictures = {path.stem[len(title) + 1:]: take(path) for path in OUT.glob(title + '-*.png')}
        found = legends(log, title)
        text = (OUT / (title + '.txt')).read_text('latin1')
        rooms = {int(m[0]): [int(v) * 16 for v in m[1:]] for m in re.findall(r'^room (\d+) (\d+) (\d+) (\d+) (\d+)', text, re.M)}
        shown = {int(n) for n in re.findall(r'rooms: (\d+) at', log)}
        party = int(re.search(r'map: shows room (\d+)', log)[1])

        def there(within):
            """what has a sign in these rooms"""
            inside = lambda x, z: any(rooms[n][0] <= x < rooms[n][2] and rooms[n][1] <= z < rooms[n][3] for n in within)
            marks = {MARKS[kind] for kind, x, z in re.findall(r'^(%s) (\d+) (\d+)' % '|'.join(MARKS), text, re.M) if inside(int(x), int(z))}
            shops = {SHOPS[kind] for kind, x, z, _, dx, dz in re.findall(r'^service (\w+) (\d+) (\d+)( door (\d+) (\d+))?', text, re.M)
                     if inside(int(dx or x), int(dz or z))}
            return marks | shops

        # the counters at the top count for the whole place, which may be several maps
        chests, hidden = (int(all_) for all_ in re.search(r'^count chests \S+ of (\d+) hidden \S+ of (\d+)', text, re.M).groups())
        counted = {name for name, some in (('Chest', chests), ('Hidden item', hidden)) if some}
        others = {'Party', 'Door', 'Trail', 'Not seen yet', 'More map', 'Chosen', "Party's room", 'Ways'}
        assert not found['closed'] and not found['rooms-closed'] and not found['shut'] and not found['end'], title + ': it is there when it is closed'
        for page, within in ('open', {party}), ('rooms-open', shown):
            names = {name for name, _, _ in found[page]}
            assert names - others == there(within) | counted, '%s, %s: the legend has %s, the map %s' % (
                title, page, sorted(names - others), sorted(there(within) | counted))
            assert {'Party', 'Not seen yet'} <= names and ('Chosen' in names) == ('Ways' in names) == (page != 'open'), '%s: %s' % (title, names)
            top = check_legend(title, page, found[page], pictures[page], by)
            if page == 'open':                      # the map ends above it, and all of it is there or an arrow says that it goes on
                cols, high, tile = [tuple(map(int, m)) for m in re.findall(r'shows room \d+, (\d+) x (\d+) tiles at (\d+) dots', log)][1]
                room = high * tile <= top - 18 * by + by and cols * tile <= len(pictures[page][0]) // 3 - 32 * by
                assert room != ('More map' in names), '%s: %d x %d dots above row %d' % (title, cols * tile, high * tile, top)
        assert pictures['rooms-again'] == pictures['rooms-open'] and found['kept'] == found['back'], title + ': not as it was left'
        assert pictures['shut'] == pictures['closed'], title + ': closed again it is another picture'
        return len(found['open']), len(found['rooms-open'])

    jobs = [(number, SHAPES[i % len(SHAPES)]) for i, number in enumerate((4, 7, 13, 14, 37, 41, 8, 9, 11, 12, 18, 28))] + [(7, shape) for shape in SHAPES[2:]]
    counts = minimap.POOL.map(one, jobs)
    return 'as many signs in the room and in all rooms as they have: %s' % ', '.join('%d and %d' % pair for pair in counts)


def legend_plain():
    """with nothing marked it has the party and the doors, and where the room is larger than the picture that; without another room the line too"""
    title = 'legend-plain'
    log = run(title, 'legend', '--resolution=1', '--aspect=4:3', rooms=0, **minimap.entrance(37))
    names = [name for name, _, _ in legends(log, title)['open']]
    rows = take(OUT / (title + '-open.png'))
    check_legend(title, 'open', legends(log, title)['open'], rows, 1)
    assert names == ['Party', 'Door'], names
    return 'only ' + ' and '.join(names)


def legend_world():
    """with it come the numbers beside the names, and nothing else on the map moves; only its lower end is no longer there"""
    said = []

    def one(job):
        title, shape, options = job
        title = 'legend-world-' + title
        settings = OUT / (title + '.txt')
        settings.unlink(missing_ok=True)
        log = run(title, 'worldlegend', *shape, *EVERY, *options, '--settings=%s' % settings, known=KNOWN, **WORLDS[0])
        assert not settings.exists() or 'mapplaces' not in settings.read_text(), title + ': the settings have changed'
        pictures = {path.stem[len(title) + 1:]: take(path) for path in OUT.glob(title + '-*.png')}
        return title, int(shape[0][-1]), pictures, legends(log, title), log

    jobs = [(shape[2][10:], shape, ()) for shape in SHAPES] + [('none', SHAPES[0], ('--no-map-places',)), ('few', SHAPES[0], ('--no-map-chests', '--no-map-shops', '--map-rooms=seen'))]
    for title, by, pictures, found, log in minimap.POOL.map(one, jobs):
        numbers = title.split('-')[-1] not in ('none', 'few')
        assert not found['closed'] and not found['shut'], title + ': it is there when it is closed'
        for page in 'open', 'near', 'all', 'end', 'kept':
            names = {name for name, _, _ in found[page]}
            top = check_legend(title, page, found[page], pictures[page], by, 1 + numbers)
            assert {'Party', 'Known', 'More map'} <= names and ('All found' in names) == ('In the open' in names) == numbers, '%s, %s: %s' % (title, page, names)
            assert ('Unknown' in names) == ('Reload' in names) == ('few' not in title) and 'Save' not in names, '%s, %s: %s' % (title, page, names)
        top = min(y for _, _, y in found['open']) - by
        a, b = pictures['closed'][:top], pictures['open'][:top]
        other = sum(p[x:x + 3] != q[x:x + 3] for p, q in zip(a, b) if p != q for x in range(0, len(p), 3))
        arrows = 8 * 30 * by * by                   # those at the edges stand elsewhere, for the picture is less high
        assert (other > 5 * arrows) if numbers else (other <= arrows), '%s: %d other dots above the legend' % (title, other)
        assert pictures['shut'] == pictures['closed'] and found['kept'] == found['open'], title + ': not as it was left'
        assert pictures['kept'][:top] == pictures['open'][:top], title + ': opened again it is another map'      # below it the game shines through, further on
        said.append('%s %d' % (title.split('-')[-1], len(found['open'])))
    return 'signs: ' + ', '.join(said) + '; closed again the same picture, and the settings stay'


def legend_both():
    """opened on the world it is open in a town, and it is not in a save state's part of the program"""
    x, z, way = minimap.entrances()[7][0]
    log = run('legend-both', 'legendboth', '--map-chests', known=KNOWN, townMap=7, townX=x, townZ=z, townDir=way, **WORLDS[0])
    found = legends(log, 'legend-both')
    assert found['world'] and found['town'] and not found['after'], 'on the world %s, in the town %s, closed there %s' % tuple(map(found.get, ('world', 'town', 'after')))
    return 'opened on the world, it is open in a town; closed there, it is closed on the world'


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


def world_opens():
    """no name moves after it has come: the first picture has them all, or none while the maps are still being read off the disc"""
    def one(job):
        before, slow = job
        title = 'opens-%d-%d' % job
        run(title, 'worldopens', '--resolution=4', *EVERY, '--map-places', before=before, slow=slow, known=KNOWN, **WORLDS[0])
        field = take(OUT / (title + '-field.png'))
        pictures = [take(path) for path in sorted(OUT.glob(title + '-[0-9]*.png'))]
        pages = [rows for rows in pictures if rows != field]
        assert len(pages) > 20, '%s: %d pictures of the map' % (title, len(pages))
        waiting = next(i for i, rows in enumerate(pages) if rows == pages[-1])
        assert all(rows == pages[-1] for rows in pages[waiting:]), title + ': it changes once more'
        letters = [sum(row[x] > 0xC0 and row[x] == row[x + 1] == row[x + 2] for row in rows[:-LINE * 4] for x in range(0, len(row), 3)) for rows in (pages[0], pages[-1])]
        assert not waiting or letters[0] < letters[1] / 4, '%s: names were there before the last ones: %s' % (title, letters)
        return waiting

    cold, warm = minimap.POOL.map(one, ((0, 1), (240, 0)))
    assert cold, 'the slow machine is no slow one'
    assert not warm, 'after a walk of four seconds they come %d pictures late' % warm
    return 'after a walk they are there at once; opened on arrival, on a slow machine, after %d pictures, and stay' % cold


def world_explored():
    """only the land around the party and around the known places, each tile as on the whole map; the marks are the same"""
    said = []
    for number in 0, 1:
        def one(job):
            kind, known = job
            pictures, places, _, _ = world('explored-%d-%s-%d' % (number, kind, known), number, '--world-on-map=' + kind, known=known)
            return pictures['small'], pictures['party'], places['small']

        jobs = [('whole', 0), ('explored', 0), ('explored', KNOWN), ('whole', KNOWN)]
        whole, few, more, all_known = minimap.POOL.map(one, jobs)
        beyond = bytes((0x10, 0x10, 0x18))

        def land(rows):
            return {(x, z) for z in range(len(rows) - LINE) for x in range(len(rows[0]) // 3) if rows[z][x * 3:x * 3 + 3] != beyond}

        size = few[2][0]
        lit, wider, full = land(few[0]), land(more[0]), land(whole[0])
        assert all(few[0][z][x * 3:x * 3 + 3] == whole[0][z][x * 3:x * 3 + 3] for x, z in lit), 'world %d: what is there is something else' % number
        assert all(more[0][z][x * 3:x * 3 + 3] == all_known[0][z][x * 3:x * 3 + 3] for x, z in wider), 'world %d: with known places' % number
        # a load begins with nothing: only the picture around the party, and what it came by on the way there
        assert 21 * 17 * size ** 2 / 4 < len(lit) < 4 * 23 * 19 * size ** 2, 'world %d: %d dots around the party' % (number, len(lit))
        assert len(lit) < len(wider) < len(full), 'world %d: %d, %d and %d dots' % (number, len(lit), len(wider), len(full))
        x, z, _ = arrow(few[0], 0, 0, len(few[0][0]) // 3, len(few[0]) - LINE)
        assert (int(x), int(z)) in lit and arrow(whole[0], 0, 0, len(few[0][0]) // 3, len(few[0]) - LINE)[:2] == (x, z), 'the arrow'
        said.append('%d, %d, %d' % (len(lit), len(wider), len(full)))
    return 'dots of land with no place known, with those of the spell, and with all of it: ' + '; '.join(said)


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
    for one in rooms_plan, rooms_seen, rooms_choose, houses, houses_seen, cellar, rooms_select, world_place, world_edge, world_towns, world_counts, world_chest, world_untold, world_arrows, legend_rooms, legend_plain, legend_world, legend_both, world_trail, world_explored, world_item, world_early, world_opens, world_select:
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
