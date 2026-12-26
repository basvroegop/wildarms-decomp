#!/usr/bin/env python3
"""touchlists.py -- the windows of a battle's menu as large lists on the second screen; about a minute

    port/pk port/tests/touchlists.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one).

    orders      something is chosen in every window, once with a finger and once with the buttons: Equip and its list, Auto Battle, Unit, ARMs, Fast Draws, spells, Force and
                items, also far down a long list, for one, for all enemies and for the whole party. What the game has at the end is the same
    last        what would be a command at once asks for a second tap, on the same line or on "OK", and one on another line begins again
    mix         finger and buttons by turns: the list goes along with the cursor, a finger moves the list and not the cursor, stops it, stays on a line, slides to the
                side; an item that cannot be used; two items that change places, one by the buttons and one by a finger; a list that changes and a window that
                closes under a finger; a save state; a screen that goes, and comes back with another size
    pictures    every window at every size, all lists full: the list, the one with the cursor in it, and the foot are where they should be. They stay in
                build/port/touchlists/

What it writes goes to build/port/touchlists/ (never into git).
"""
import re
import sys
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import lower                                        # noqa: E402
from lower import FOUR, ON, POOL                    # noqa: E402

OUT = Path('build/port/touchlists')
CHOSEN = bytes((0xFF, 0xE0, 0x70))
SIZES = '1240x1080', '320x320', '640x480', '480x854', '1920x1080', '2160x1920'
LISTS = 'unit', 'unit1', 'unitok', 'equip', 'gear', 'auto', 'force', 'arms', 'draws', 'spells', 'items', 'items2'


def orders():
    def one(job):
        title = 'orders%d%d' % job
        lower.run(title, 'listorders', *ON, third=job[0], fingers=job[1], **FOUR)
        return re.findall(r'play: ((?:gameState|btlCtx).*)', (OUT / (title + '.log')).read_text())

    jobs = [(third, fingers) for third in (0, 1) for fingers in (0, 1)]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    for third in 0, 1:
        assert len(found[third, 0]) == 4, found[third, 0]
        assert found[third, 1] == found[third, 0], 'with a finger %s, with the buttons %s' % (found[third, 1], found[third, 0])
    assert found[0, 0][-1] != found[1, 0][-1], 'both have the same commands'
    return 'the equipment, a plan, the order of the party and the commands of two turns are the same'


def last():
    lower.run('last', 'listlast', *ON, keep=True, **FOUR)
    return 'two taps for "Auto Equip", a Guardian, an item without a target and the ARM that gets the bullets'


def mix():
    lower.run('mix', 'listmix', *ON, keep=True, **FOUR)
    return 'nothing chosen that was not meant, and the cursor and the list find each other again'


def pictures():
    def one(size):
        title = 'lists-' + size
        found = lower.run(title, 'lists', '--second=' + size, '--second-screen', '--enemy-hp=always', keep=True, **FOUR)
        w, h = map(int, size.split('x'))
        by = max(1, min(w // 310, h // 270))
        for name in LISTS:
            rows = found[name + '-lower']
            assert (len(rows[0]) // 3, len(rows)) == (w, h), '%s, %s: %d x %d' % (size, name, len(rows[0]) // 3, len(rows))
            marked = [y for y, row in enumerate(rows) if CHOSEN * (30 * by) in bytes(row)]
            assert marked, '%s, %s: no line has the cursor' % (size, name)
            tall = (marked[-1] - marked[0] + 1) / by
            assert 30 <= tall <= 46 and marked[0] >= (lower.BAR + 1) * by and marked[-1] < h - 33 * by, '%s, %s: a line of %.1f dots at %d' % (size, name, tall, marked[0])

        if size == '1240x1080':                     # "Nullify ~Poison^.": the bracket that opens is the high one, as in the game's own help
            high, low = (sum(found['gear-lower'][y][x * 3] > 140 for y in ys for x in range(474, 502)) for ys in (range(990, 1012), range(1012, 1040)))
            assert high > low, 'the brackets of the help are exchanged: %d dots above, %d below' % (high, low)

    list(POOL.map(one, SIZES))
    return '%d windows at %s; a line is 7.5 mm high on an AYN Thor, or more' % (len(LISTS), ', '.join(SIZES))


CHECKS = [orders, last, mix, pictures]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    lower.OUT = OUT
    failed = 0
    for check in CHECKS:
        if sys.argv[1:] and not any(check.__name__.startswith(wanted) for wanted in sys.argv[1:]):
            continue
        try:
            print('%-14s ok    %s' % (check.__name__, check()), flush=True)
        except (AssertionError, KeyError) as error:
            failed += 1
            print('%-14s FAILS %s' % (check.__name__, error), flush=True)
    sys.exit(failed > 0)


if __name__ == '__main__':
    main()
