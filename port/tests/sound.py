#!/usr/bin/env python3
"""sound.py -- checks the sound without ears, eight runs at a time, in about a minute

    port/pk port/tests/sound.py [NAME...]

NAME picks runs by the start of their names; without one all run but `map` of most maps (`map` alone: all 118 that
a script goes to, some four minutes).

    common, map_NNN     every sound and tune with --sound-twins: after every call and every tick the chip's registers must be
                        what the original's library writes (port/sys/soundtwins.c)
What it writes goes to build/port/sound/ (never into git): NAME.log and NAME.wav.
"""
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

OUT = Path('build/port/sound')
PROGRAM = 'build/port/wildarms'
CARDS = Path('build/port/cards')
SAVE = ('wild-arms.14496', 0)
LATE = ('SCEVMC0-SCUS94608', 0)                     # the story is over: the maps' scripts leave a visitor alone
SOME_MAPS = (1, 40)


def entrances():
    """the first place in every map that a script goes to: map -> (x, z, direction)"""
    found = {}
    for path in sorted(Path('build/maps').glob('map*.txt')):
        for place in re.findall(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', path.read_text()):
            number, x, z, direction = map(int, place)
            if number < 128 and x < 65534 and z < 65534:
                found.setdefault(number, (x, z, max(direction, 0)))
    return found


def play(title, script, *options, save=SAVE, limit=100, **names):
    """runs the game with a script of port/tests/; gives its exit code and its log"""
    base = OUT / title
    card = base.with_suffix('.mcd')
    shutil.copy(CARDS / (save[0] + '.mcd'), card)
    names = ''.join(',%s=%s' % item for item in dict(names, slot=save[1]).items())
    done = subprocess.run(['timeout', str(limit), PROGRAM, '--headless', '--card1=%s' % card, '--card2=none', '--log=snd,cd',
                           *options, '--play=port/tests/%s.play%s' % (script, names)],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    card.unlink()
    log = done.stdout.decode('latin1')
    base.with_suffix('.log').write_text(log)
    if done.returncode:
        stop = re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)
        raise AssertionError('exit %d %s' % (done.returncode, stop[-1] if stop else ''))
    return log


def twins(title, script, **names):
    log = play(title, script, '--fast', '--sound-twins', limit=300, **names)
    calls, notes, wrong = map(int, re.findall(r'sound twins: (\d+) calls, (\d+) notes, (\d+) differences', log)[0])
    keys = len(re.findall(r'SsUtKeyOn', log))
    assert not wrong, '%d differences in %d calls' % (wrong, calls)
    return '%d calls, %d sounds and %d notes of %d tunes as the original\'s' % (
        calls, keys, notes, len(re.findall(r'play: tune ', log)))


def runs():
    """(name, function)"""
    result = [('common', lambda: twins('common', 'commonsound', seconds=30))]
    for number, (x, z, direction) in entrances().items():
        title = 'map_%03d' % number
        result.append((title, lambda title=title, number=number, x=x, z=z, direction=direction:
                       twins(title, 'mapsound', toMap=number, toX=x, toZ=z, toDir=direction, seconds=60, save=LATE)))
    return result


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    chosen = [run for run in runs() if any(run[0].startswith(name) for name in names) or (
        not names and (not run[0].startswith('map') or int(run[0][4:]) in SOME_MAPS))]

    def attempt(run):
        try:
            return run[0], True, run[1]()
        except AssertionError as error:
            return run[0], False, str(error)

    failed = 0
    with ThreadPoolExecutor(8) as pool:
        for title, good, text in pool.map(attempt, chosen):
            print('%-14s %s %s' % (title, 'ok:' if good else 'FAILS:', text), flush=True)
            failed += not good
    print('\n%d of %d ok' % (len(chosen) - failed, len(chosen)))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
