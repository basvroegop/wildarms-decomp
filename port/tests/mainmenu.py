#!/usr/bin/env python3
"""mainmenu.py -- the main menu on the second screen; about two minutes

    port/pk port/tests/mainmenu.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one).

    orders      something is done in every window: an item, a trade, Arrange, a spell, ARMs that change places, the equipment, "Auto Equip", a plan of Auto Battle, two
                options, a tool and who leads, once with a finger and once with the buttons. After each of them the party, the items, the skills and the settings are the same
    last        what the game would do at once asks for a second tap: "Curse", the ARM that gets the bullets, the Magic Map, and a place of "Teleport"
    mix         finger and buttons by turns: the cursor goes where a finger stays; a finger that slides away, on what is dark, or in a window that closes does nothing;
                "Trade" that is taken back, and one half by the buttons; a save state; a screen that goes, and comes back with another size; the pages of the port
    trade       two items change places in a battle, by "Trade" and two taps
    above       what stays above, with the pad below alone: the screen saver's page, the icon editor, "Load"
    choices     "Main menu" is changed while the items are open: above are the game's windows then, and else nothing of them
    pictures    every page at every size, all lists full: each has the size of the screen, what has the cursor has its edge. They stay in build/port/mainmenu/

What it writes goes to build/port/mainmenu/ (never into git).
"""
import re
import sys
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import lower                                        # noqa: E402
from lower import FOUR, ON, POOL                    # noqa: E402

OUT = Path('build/port/mainmenu')
CHOSEN = bytes((0xFF, 0xE0, 0x70))
SIZES = '1240x1080', '320x320', '640x480', '480x854', '1920x1080', '2160x1920'
STAGES = 'one used', 'two traded', 'arranged', 'skills', 'not yet', 'equipped', 'plans and options', 'tools'
WITH_CURSOR = 'icons', 'items', 'target', 'ways', 'whose', 'draws', 'spells', 'arms', 'equip', 'gear', 'auto', 'options', 'option', 'tools', 'end'
WITHOUT = 'map', 'status', 'pad', 'settings'
WORLD = dict(toMap=0, toX=2800, toZ=1500, known=32767)


def orders():
    def one(fingers):
        title = 'orders%d' % fingers
        lower.run(title, 'mainorders', *ON, fingers=fingers)
        stages, now = {}, None
        for line in re.findall(r'play: (.*)', (OUT / (title + '.log')).read_text(errors='replace')):
            if line.startswith('game'):
                now.append(line)
            else:
                now = stages.setdefault(line, [])
        return stages

    buttons, finger = POOL.map(one, (0, 1))
    assert tuple(buttons) == STAGES == tuple(finger), (list(buttons), list(finger))
    for before, stage in zip((None,) + STAGES, STAGES):
        different = [pair for pair in zip(buttons[stage], finger[stage]) if pair[0] != pair[1]]
        assert not different, '%s: %s with the buttons, %s with a finger' % ((stage,) + different[0])
        assert before is None or buttons[stage] != buttons[before], '%s: nothing has changed' % stage
    return '%d values are the same after each of %d stages' % (sum(line.count('=') for line in buttons['tools']), len(STAGES))


def last():
    jobs = ('last', 'mainlast', {}), ('places', 'mainplaces', WORLD)
    list(POOL.map(lambda job: lower.run(job[0], job[1], *ON, keep=True, **job[2]), jobs))
    return 'two taps for "Curse", an ARM for the bullets, the Magic Map and a place to go to'


def mix():
    lower.run('mix', 'mainmix', *ON, keep=True)
    return 'nothing done that was not meant, and finger and buttons go on where the other one was'


def trade():
    lower.run('trade', 'listtrade', *ON, keep=True, **FOUR)
    return 'the second one was out of sight at first, and after it a tap uses an item again'


def above():
    found = lower.run('above', 'mainabove', *ON, keep=True)
    assert found['load'] != found['end'], '"Load" is still there'
    return 'a page, an editor and "Load" are left by the pad alone'


def choices():
    found = lower.run('choices', 'mainchoices', *ON, keep=True, option='Main')
    alike = {name: like(found[name], found['closed']) for name in ('list', 'above', 'again')}
    assert alike['list'] > 0.9 and alike['again'] > 0.9 and alike['above'] < 0.7, 'so much above is as without the menu: %s' % alike
    assert has_cursor(found['again-lower'], 4) and not has_cursor(found['above-lower'], 4), 'the list is not where it should be'
    return 'nothing is lost, and only one of the two screens has the menu'


def like(one, other):
    """how much of two pictures is the same"""
    return sum(a[x:x + 3] == b[x:x + 3] for a, b in zip(one, other) for x in range(0, len(a), 3)) * 3 / len(one) / len(one[0])


def has_cursor(rows, by):
    return any(CHOSEN * (20 * by) in bytes(row) for row in rows)


def pictures():
    def one(size):
        found = lower.run('mains-' + size, 'mains', '--second=' + size, '--second-screen', keep=True)
        w, h = map(int, size.split('x'))
        by = max(1, min(w // 310, h // 270))
        seen = {}
        for name in WITH_CURSOR + WITHOUT:
            rows = found[name + '-lower']
            assert (len(rows[0]) // 3, len(rows)) == (w, h), '%s, %s: %d x %d' % (size, name, len(rows[0]) // 3, len(rows))
            assert has_cursor(rows, by) == (name in WITH_CURSOR), '%s, %s: %s' % (size, name, 'nothing has the cursor' if name in WITH_CURSOR else 'something has the cursor')
            seen.setdefault(bytes(b''.join(map(bytes, rows))), []).append(name)
        same = [names for names in seen.values() if len(names) > 1 and names != ['pad', 'settings']]
        assert not same, '%s: these are the same: %s' % (size, same)

    list(POOL.map(one, SIZES))
    return '%d pages at %s' % (len(WITH_CURSOR + WITHOUT), ', '.join(SIZES))


CHECKS = [orders, last, mix, trade, above, choices, pictures]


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
