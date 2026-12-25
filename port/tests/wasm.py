#!/usr/bin/env python3
"""wasm.py -- whether the 64-bit program (make -C port WASM=1) does the same as the 32-bit one, to the dot and to the byte

    IMAGE=wildarms-wasm port/pk port/tests/wasm.py [--jobs N] [--keep] [NAME...]

The same scripted player plays in both, with --fast, so that every run is the same. At a row of moments the picture memory and the console's memory
are written to files, and all of the sound; then they are compared. In the console's memory these may differ, and nothing else:

- the jumps at the start of the disc's functions: the number in each is the function's in that program (port/sys/modules.c);
- setjmp and longjmp of the game's programs, which the 64-bit one has no functions for, and what the game's own setjmp keeps;
- LEFTOVERS below: words that the game has copied from its stack and never uses. In the 64-bit program they are 0.

NAME picks runs by the start of their names: start, title, field, map, battle ... What it writes goes to build/port/wasm-test/, and is taken away when it
is the same.
"""
import argparse
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, 'port/tests')
import battles

PROGRAMS = ('build/port/wildarms', 'build/port/wasm/x86-64/wildarms')
OUT = Path('build/port/wasm-test')
CARDS = Path('build/port/cards')
BEST = ('SCEVMC0-SCUS94608', 0)
RAM = 0x80000000
OWN = []                                            # (from, to) of what may differ: Own


def own_places():
    """the places of setjmp and longjmp and of the jmp_buf of each program"""
    found = []
    for module in ('boot', 'opening', 'main'):
        for path in (Path('config/symbols.%s.txt' % module),):
            for name, address in re.findall(r'^(\w+)\s*=\s*0x([0-9A-Fa-f]+);', path.read_text(), re.M):
                size = {'setjmp': 8, 'longjmp': 8, 'mainJmpBuf': 48}.get(name)
                if size:
                    found.append((int(address, 16), int(address, 16) + size))
    return found


def is_jump(data, at):
    return data[at] == 0xB8 and data[at + 5] == 0xFF and data[at + 6] == 0xE0


def compare_memory(a, b):
    """the addresses of the words that differ and may not"""
    result = []
    for at in range(0, len(a), 0x1000):             # most pages are the same
        if a[at:at + 0x1000] == b[at:at + 0x1000]:
            continue
        for word in range(at, at + 0x1000, 4):
            if a[word:word + 4] == b[word:word + 4]:
                continue
            if any(is_jump(a, start) and is_jump(b, start) for start in (word, word - 4) if 0 <= start < len(a) - 7):
                continue
            if any(start <= RAM + word < end for start, end in OWN):
                continue
            result.append(RAM + word)
    return result


def field(slot, to_map, x, z, direction, frames):
    return ['--skip-intro', '--play=port/tests/tour.play,slot=%d,toMap=%d,toX=%d,toZ=%d,toDir=%d,frames=%d' % (slot, to_map, x, z, direction, frames)]


def scenarios():
    """(name, save, options, frames)"""
    none = ('none', 0)
    result = [
        ('start', BEST, ['--skip-intro'], 300),     # to the choice of a save
        ('title', none, [], 6000),                  # the logos, the film and the title: the disc's other two programs
        ('field', BEST, ['--skip-intro', '--play=port/tests/explore.play,slot=0,seed=1,frames=2400,save=wasm'], 3000),
        ('fine', BEST, ['--skip-intro', '--resolution=3', '--play=port/tests/explore.play,slot=0,seed=2,frames=600,save=wasm'], 1200),
        ('wide', BEST, ['--skip-intro', '--aspect=16:9', '--play=port/tests/explore.play,slot=0,seed=3,frames=600,save=wasm'], 1200),
    ]
    for action in battles.actions() + battles.scenes():
        title, _, script, given, save = action
        base = OUT / ('NAME.' + title)
        names = dict(given, slot=save[1], picture=str(base) + '.png' if script in battles.ONE_PICTURE else base)
        play = '--play=port/tests/battle/%s.play,' % script + ','.join('%s=%s' % item for item in names.items())
        result.append(('battle_' + title, save, ['--skip-intro', play], 3000))
    return result


def play(program, letter, name, save, options, frames, every):
    base = OUT / ('%s.%s' % (name, letter))
    card = Path(str(base) + '.mcd')
    if save[0] == 'none':
        cards = ['--card1=none', '--card2=none']
    else:
        shutil.copy(CARDS / (save[0] + '.mcd'), card)
        cards = ['--card1=%s' % card, '--card2=none']
    moments = list(range(every, frames + 1, every))
    command = ['timeout', '600', program, '--headless', '--fast', '--wav=%s.wav' % base, '--frames=%d' % frames] + cards
    command += ['--shot-vram=' + ','.join('%d:%s.%d.png' % (at, base, at) for at in moments)]
    command += ['--dump=' + ','.join('%d:%s.%d.ram' % (at, base, at) for at in moments)]
    command += [option.replace('NAME', letter) for option in options]
    done = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    Path(str(base) + '.log').write_text(log)
    return done.returncode, log


def told(log):
    """what the program says of itself, without what differs by nature"""
    return [line for line in log.splitlines() if ' play' in line or 'STOP' in line or 'port end' in line]


def run(scenario, every, keep):
    name, save, options, frames = scenario
    results = [play(program, letter, name, save, options, frames, every) for program, letter in zip(PROGRAMS, 'ab')]
    wrong, compared, leftovers = [], 0, set()
    for (code, log), program in zip(results, PROGRAMS):
        if code:
            stop = re.findall(r'STOP.*(?:\n    .*)?|play: \w+\.play:\d+: .*', log)
            wrong.append('%s ends with %d: %s' % (program, code, stop[-1].replace('\n   ', '') if stop else ''))
    for a in sorted(OUT.glob(name + '.a.*'), key=lambda path: [int(part) if part.isdigit() else -1 for part in path.name.split('.')]):
        b = OUT / a.name.replace('.a.', '.b.', 1)
        if a.suffix == '.mcd' or a.suffix == '.log':
            continue
        if not b.exists():
            wrong.append('%s is missing' % b.name)
        elif a.suffix == '.ram':
            differ = compare_memory(a.read_bytes(), b.read_bytes())
            if differ:
                wrong.append('%s: %d words, from 0x%08X on' % (a.name, len(differ), differ[0]))
        elif a.read_bytes() != b.read_bytes():
            wrong.append('%s differs' % a.name)
        compared += 1
    lines = [told(log) for _, log in results]
    if lines[0] != lines[1]:
        wrong.append('they say different things')
    if not wrong and not keep:
        for path in OUT.glob(name + '.[ab].*'):
            path.unlink()
    return '%-22s %s' % (name, 'FAILS: ' + '; '.join(wrong[:4]) + (' ... (%d)' % len(wrong) if len(wrong) > 4 else '') if wrong else 'ok: %d files the same' % compared)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('names', nargs='*')
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--every', type=int, default=300, help='frames between two moments')
    parser.add_argument('--keep', action='store_true')
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    Path('build/port/shots/explore').mkdir(parents=True, exist_ok=True)
    OWN.extend(own_places())
    chosen = [s for s in scenarios() if any(s[0].startswith(name) for name in args.names) or not args.names and not s[0].startswith('battle_')]
    wrong = 0
    with ThreadPoolExecutor(args.jobs) as pool:
        for line in pool.map(lambda scenario: run(scenario, args.every, args.keep), chosen):
            print(line, flush=True)
            wrong += ' ok: ' not in line
    print('%d of %d are the same' % (len(chosen) - wrong, len(chosen)))
    return wrong > 0


if __name__ == '__main__':
    sys.exit(main())
