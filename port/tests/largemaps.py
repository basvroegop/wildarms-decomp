#!/usr/bin/env python3
"""largemaps.py -- the map of the world on Select; half a minute

    port/pk port/tests/largemaps.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else one). The large map
of a room is looked at in minimap.py.

    world_place     Filgaia and Elw: the leader's arrow is where the party stands, and the map shows there what the game's picture shows
    world_round     once round the world, and it is the same picture; Elw stops at its edges
    world_towns     yellow the places that the game's own map would show, grey the others, and those only with whole rooms
    world_trail     the last steps on it
    world_item      by Select and from the item in the menu: with the large map on it opens in place of the game's, else that one does;
                    neither without the item
    world_select    it holds the game, which then goes on as if nothing had been

What it writes goes to build/port/minimap/large/ (never into git).
"""
import os
import re
import sys
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import forward                                      # noqa: E402
import minimap                                      # noqa: E402
import resolution                                   # noqa: E402
from minimap import ARROW, TOP, alike, arrow, bright, take       # noqa: E402

OUT = Path('build/port/minimap/large')
PLAYS = '../largemaps/'
LINE = 14                                           # mappage.h: the line at the bottom
YELLOW, GREY = b'\xff\xc8\x30', b'\xb0\xa8\x90'
WORLDS = {0: dict(toMap=0, toX=1640, toZ=1180), 1: dict(toMap=1, toX=925, toZ=922)}
KNOWN = 0x4FF000                                    # eight of the towns


def run(title, play, *options, **names):
    return minimap.run(title, PLAYS + play, '--large-map=select', *options, **names)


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


def world_round():
    pictures, places, _, _ = world('round', 0)
    size, left, _ = places['small']
    assert size == 1 and places['round'][:2] == (1, left), 'not once round: %s, then %s' % (places['small'], places['round'])
    assert pictures['small'] == pictures['round'], 'another picture after once round the world'
    pictures, places, _, _ = world('edge', 1, by=3)
    size, left, _ = places['moved']
    assert left + len(pictures['moved'][0]) // 3 == 110 * size, 'Elw goes on beyond its edge: from %d at %d' % (left, size)
    return 'the same picture after 256 tiles; Elw ends after its 110'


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
    return '%(seen)d places, with whole rooms %(whole)d' % counts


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
        minimap.run('item-%d' % large, PLAYS + 'item', '--large-map=' + ('off', 'select')[large], large=large, known=KNOWN, **WORLDS[0])
    return 'by Select and from the menu; the game\'s own when the large map is off'


def world_select():
    return minimap.given_back('world', known=KNOWN, **WORLDS[0])


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    forward.OUT = forward.quickbattle.OUT = resolution.OUT = minimap.OUT = OUT
    failed = done = 0
    for one in world_place, world_round, world_towns, world_trail, world_item, world_select:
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
