#!/usr/bin/env python3
"""sixty.py -- the pictures between two of a battle's own (port/psyq/between.c)

    port/pk port/tests/sixty.py found [NAME...]

found: how many shapes of a picture are found again in the next one. It runs battles.py for the names (all of its battles without
any: a quarter of an hour) with --log=mid and adds up what each run says at its end:

    shapes  drawn, by what they belong to (port/game/scene.h); "none" have no corner from the geometry unit
    middle  have a place in the picture before, and so a middle
    first   belong to something that was not there yet
    jump    belong to something that was put elsewhere
    turned  of those with a middle: faces that had turned their back; away: the other way round. And what area they have
    bent    of those with a middle: taken on the screen it would be more than a dot from its place before the projection
    moves   how far the corner that moves most goes, in dots from picture to picture: up to 1, 2, 4 .. 128, more
"""
import re
import subprocess
import sys
from pathlib import Path

OUT = Path('build/port/battles')


def percent(part, whole):
    return '%.2f%%' % (100 * part / whole) if whole else '-'


def found(names):
    for old in OUT.glob('*.log'):
        old.unlink()
    run = subprocess.run([sys.executable, 'port/tests/battles.py', '--log', 'sys,mid', *names], stdout=subprocess.PIPE, text=True)
    print(run.stdout.splitlines()[-1])
    pictures, kinds, others = [0] * 4, {}, {}
    for path in sorted(OUT.glob('*.log')):
        log = path.read_text(errors='replace')
        total = re.search(r'mid +pictures (\d+) cuts (\d+) twice (\d+) full (\d+)', log)
        if not total:
            sys.exit('%s: no total' % path)
        pictures = [a + int(b) for a, b in zip(pictures, total.groups())]
        for kind, numbers in re.findall(r'mid +kind (\w+) (.*)', log):
            numbers = [int(n) for n in numbers.split()]
            kinds[kind] = [a + b for a, b in zip(kinds.get(kind, [0] * len(numbers)), numbers)]
        for name, count in re.findall(r'mid +other (.*): (\d+)', log):
            others[name] = others.get(name, 0) + int(count)
    print('%d pictures, %d cuts of the camera (%s)' % (pictures[0], pictures[1], percent(pictures[1], pictures[0])))
    print('corners with two places in one picture: %d; no room for a corner: %d' % (pictures[2], pictures[3]))
    for kind, (shapes, middle, first, jump, turned, away, area, area_turned, area_away, bent, *moves) in kinds.items():
        if kind == 'none' or not shapes:
            continue
        print('%-8s %11d shapes, middle %s, first %s, jump %s; turned %s (area %s), away %s (%s), bent %s; moves %s' % (
            kind, shapes, percent(middle, shapes), percent(first, shapes), percent(jump, shapes), percent(turned, middle),
            percent(area_turned, area), percent(away, middle), percent(area_away, area), percent(bent, middle),
            ' '.join('%.1f' % (100 * n / middle) for n in moves)))
    print('none: ' + ', '.join('%s %.1f a picture' % (name, count / pictures[0]) for name, count in others.items()))
    return run.returncode or pictures[2] > 0 or pictures[3] > 0


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] != 'found':
        sys.exit(__doc__)
    sys.exit(found(sys.argv[2:]))
