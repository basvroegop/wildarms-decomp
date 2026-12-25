#!/usr/bin/env python3
"""states.py -- save states (port/sys/state.c); eight runs at a time

    port/pk port/tests/states.py CHECK [NAME...]

NAME picks scenes by the start of their names. CHECK is one of:

    again   a state is kept, the game plays on, the state is taken up, and the game plays the same again: with the same buttons every picture, every
            part of the state and the sound are the same as the first time (port/sys/statetest.c). In the field, on the way through doors, in
            the menus, in battles, in the air, in the middle of the wipe before a battle; also with a wider and finer picture

What it writes goes to build/port/states/ (never into git).
"""
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
from deck import PROGRAM                            # noqa: E402
import resolution                                   # noqa: E402

OUT = Path('build/port/states')
POOL = ThreadPoolExecutor(len(os.sched_getaffinity(0)))
WAV_HEADER = 44
LEFTOVERS = 80                                      # words of the memory that may differ: see statetest.c
SHAPE = ('--aspect=16:10', '--fill-strips', '--resolution=2', '--small-map=upperright', '--buttons=xbox')
# a scene of resolution.py, the picture at which the state is kept, how many are played twice
AGAIN = {
    'field': ('field', 1500, 600),
    'talk': ('field', 2300, 600),
    'walk': ('walk', 600, 600),
    'doors': ('walk', 1700, 600),
    'menu': ('menus', 700, 300),
    'shop': ('menus', 1700, 300),
    'battle': ('battle', 600, 600),
    'wipe': ('wipe', 320, 300),
    'guardian': ('guardian', 500, 250),
    'spell': ('spell', 380, 200),
    'flight': ('flight', 1500, 600),
}


def play(title, scene, *options, limit=600, program=PROGRAM):
    script, card, _, *more = resolution.SCENES[scene]
    base = OUT / title
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', str(limit), program, '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                           '--play=' + script.replace('$title', title).replace('$', str(base)).replace('build/port/resolution', str(OUT)),
                           *(more or ['--skip-intro']), *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    base.with_suffix('.log').write_text(log)
    return done.returncode, log


def sounds(log, wav):
    """how many samples differ between the first and the second time, for each state of the run; and the first and last place"""
    data = memoryview(wav.read_bytes())[WAV_HEADER:].cast('h')
    found = []
    for first, first_end, second, second_end in zip(*(map(int, re.findall(pattern, log)) for pattern in (
            r'state-test: begins .* sound at (\d+)', r'state-test: first sound to (\d+)', r'state-test: again .* sound at (\d+)',
            r'state-test: ends .* sound to (\d+)'))):
        a, b = data[first // 2:first_end // 2], data[second // 2:second_end // 2]
        if a == b:
            found.append((0, 0, 0))
            continue
        places = [i for i, (x, y) in enumerate(zip(a, b)) if x != y]
        found.append((len(places) + abs(len(a) - len(b)), places[0] if places else 0, places[-1] if places else 0))
    return found


def one_again(job):
    name, wide = job
    scene, at, count = AGAIN[name]
    title = name + '-wide' * wide
    wav = OUT / (title + '.wav')
    code, log = play(title, scene, '--state-test=%d:%d' % (at, count), '--wav=%s' % wav, *(SHAPE if wide else ()))
    wrong = [line for line in re.findall(r'state-test: differs: (.*)', log)]
    memory = [int(n) for n in re.findall(r'state-test: differs: memory: (\d+) words', log)]
    others = [line for line in wrong if not line.startswith('memory:')]
    size = re.search(r'state-test: begins at frame (\d+), (\d+) bytes', log)
    screen = re.search(r'state-test: screen: (.*)', log)
    noise = sounds(log, wav) if wav.exists() else []
    wav.unlink(missing_ok=True)
    good = code == 0 and size and screen and not others and noise and not noise[0][0] and sum(memory) <= LEFTOVERS
    return good, '%-14s %s: %s bytes; memory %s words; screen %s; sound %s%s%s' % (
        title, 'ok' if good else 'FAILS', size and size[2], memory or 0, screen and screen[1], noise,
        '; exit %d' % code if code else '', ''.join('\n    ' + line for line in others))


def again(names):
    jobs = [(name, wide) for name in AGAIN if not names or name.startswith(tuple(names)) for wide in (0, 1)]
    good = True
    for ok, text in POOL.map(one_again, jobs):
        print(text, flush=True)
        good &= bool(ok)
    return good


def main():
    checks = dict(again=again)
    if len(sys.argv) < 2 or sys.argv[1] not in checks:
        print(__doc__)
        return 2
    OUT.mkdir(parents=True, exist_ok=True)
    return not checks[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    sys.exit(main())
