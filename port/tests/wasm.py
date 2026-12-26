#!/usr/bin/env python3
"""wasm.py -- whether the 64-bit program (make -C port WASM=1) does the same as the 32-bit one, to the dot and to the byte

    IMAGE=wildarms-wasm port/pk port/tests/wasm.py [--jobs N] [--keep] [NAME...]

The same scripted player plays in both, with --fast, so that every run is the same. At a row of moments the picture memory, the screen and
the console's memory are written to files, and all of the sound; then they are compared. In the console's memory these may differ, and nothing else:

- the jumps at the start of the disc's functions: the number in each is the function's in that program (port/sys/modules.c);
- setjmp and longjmp of the game's programs, which the 64-bit one has no functions for, and what the game's own setjmp keeps;
- pointers to variables on the game's stack, which lies elsewhere in either program;
- the upper half of ANGLE, an angle that the game takes as 32 bits from a function that gives 16: the 32-bit program has there what was in the register,
  the 64-bit one the right number, as the console. Only the lower half counts;
- SCRIPT_RESULT, where a script has called a function of its map that gives nothing: then it is what was in the register. What a script does with it would
  show elsewhere.

LIGHT are the battles in which the light stands elsewhere, so some colours differ. Two of the Guardians call Btl_PlaceLight( ctx, &pos ), which wants the
place itself and not a pointer. The console and the 32-bit program take the pointer for the first number of the place, and whatever comes behind it for the
others; the 64-bit program finds the place that was meant. There only the sound and what the programs say are compared.

The game also reads variables before it has put something in them, and takes what the last function left on its stack: an effect then goes
another way in every other program. In the 64-bit program such a variable is 0. So maps, saves and battles are compared with a 32-bit program that has 0 there
too (make -C port zeroes); the first five with the ordinary one.

PROGRAM=... tries another one, such as that for arm64: "qemu-aarch64 build/port/wasm/arm64/wildarms".

NAME picks runs by the start of their names: start, title, field, fine, wide; bars_ (battles with the bars for the HP of the enemies and the party and with the marks of weaknesses); speed_ (one that
goes faster, with the sign); idle_ (one whose fighters breathe while the menus are open); zoom_ (from far, in the air, and from near); map_ (every entrance of every map, some minutes), save_ (a walk from every save), battle_ (all 1108, at most 3000
frames of each; a quarter of an hour). Without one, the first five. What it writes goes to build/port/wasm-test/, and is taken away when it is
the same.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, 'port/tests')
import battles

PROGRAM = os.environ.get('PROGRAM', 'build/port/wasm/x86-64/wildarms')
os.environ.setdefault('WILDARMS_DISC', 'disc/Wild Arms (USA).bin')     # the program for Android looks in its app's folder only
KEY = 'build/port/wildarms'                         # the answer key ...
ZEROES = 'build/port/zeroes/wildarms'               # ... and the one for maps, saves and battles: make -C port zeroes
OUT = Path('build/port/wasm-test')
CARDS = Path('build/port/cards')
BEST = ('SCEVMC0-SCUS94608', 0)
FLYING = ('wild-arms.14504', 6)                      # a save with the vehicle that flies
RAM = 0x80000000
MOMENTS = 21                                        # as many as the program takes, with three files each
SCRIPT_RESULT = 0x800D2D98
ANGLE = 0x8016B068                                  # of a camera going round: ctx->cam.moves[CAM_EYE].to.vy
LIGHT = ('battle_guardian_00', 'battle_high_00', 'battle_guardian_20', 'battle_high_20')
OWN = []                                            # (from, to) of what may differ: Own


def own_places():
    """the places of setjmp and longjmp, and of the jmp_buf"""
    found = []
    for module in ('boot', 'opening', 'main'):
        places = dict(re.findall(r'^(\w+)\s*=\s*0x([0-9A-Fa-f]+);', Path('config/symbols.%s.txt' % module).read_text(), re.M))
        for name, size in (('setjmp', 8), ('longjmp', 8), ('mainJmpBuf', 48)):
            if name in places:
                found.append((int(places[name], 16), int(places[name], 16) + size))
    return found


def stack_of(program):
    """the addresses of the game's stack in that program: the game keeps pointers to variables on it"""
    if program == PROGRAM:
        places = Path('build/port/wasm/game.map').read_text()
        first, last = (int(re.search(r'^ *([0-9a-f]+) .* %s$' % name, places, re.M).group(1), 16) for name in ('gameStack', 'gameStackEnd'))
    else:
        places = subprocess.run(['nm', program], stdout=subprocess.PIPE, check=True).stdout.decode()
        first, last = (int(re.search(r'^([0-9a-f]+) B %s$' % name, places, re.M).group(1), 16) for name in ('gameStack', 'gameStackEnd'))
    return range(first, last + 1)


def is_jump(data, at):
    return data[at] == 0xB8 and data[at + 5] == 0xFF and data[at + 6] == 0xE0


def compare_memory(a, b, stacks):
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
            if all(struct.unpack_from('<I', data, word)[0] in stack for data, stack in zip((a, b), stacks)):
                continue
            if RAM + word == SCRIPT_RESULT or RAM + word == ANGLE and a[word:word + 2] == b[word:word + 2]:
                continue
            result.append(RAM + word)
    return result


def entrances():
    """every place that a map's own script goes to, as tour.sh has them; it needs the listings of tools/dk make maps"""
    places = set()
    for path in Path('build/maps').glob('map*.txt'):
        for to in re.findall(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', path.read_text()):
            number, x, z, direction = map(int, to)
            if number < 128 and x < 65534 and z < 65534:
                places.add((number, x, z, max(direction, 0)))
    return sorted(places)


def saves():
    """every save there is on the cards of the tests"""
    for number, card in enumerate(sorted(CARDS.glob('*.mcd'))):
        listed = subprocess.run([sys.executable, 'port/tools/cards.py', 'list', str(card)], stdout=subprocess.PIPE).stdout.decode()
        for slot in re.findall(r'WILDARM([0-9A-F]) ', listed):
            yield number, card.stem, int(slot, 16)


def scenarios():
    """(name, save, options, frames)"""
    none = ('none', 0)
    result = [
        ('start', BEST, ['--skip-intro'], 300),     # to the choice of a save
        ('title', none, [], 6000),                  # the logos, the film and the title: the disc's other two programs
        ('field', BEST, ['--skip-intro', '--play=port/tests/explore.play,slot=0,seed=1,frames=2400,save=wasm'], 3000),
        ('fine', BEST, ['--skip-intro', '--resolution=3', '--play=port/tests/explore.play,slot=0,seed=2,frames=600,save=wasm'], 1200),
        ('wide', BEST, ['--skip-intro', '--aspect=16:9', '--play=port/tests/explore.play,slot=0,seed=3,frames=600,save=wasm'], 1200),
        ('zoom_far', FLYING, ['--skip-intro', '--aspect=16:10', '--world-zoom=1/2', '--play=port/tests/vehicle.play,slot=%d,kind=1,save=NAME.zoom_far,folder=%s'
                              % (FLYING[1], OUT)], 2100),
        ('zoom_near', BEST, ['--skip-intro', '--fill-strips', '--field-zoom=4/3', '--world-zoom=3/2',
                             '--play=port/tests/explore.play,slot=0,seed=4,frames=600,save=wasm'], 1200),
        ('bars_always', BEST, ['--skip-intro', '--enemy-hp=always', '--resolution=2', '--aspect=16:9', '--play=port/tests/hpbars/act.play,slot=0,encounter=390,'
                               'backdrop=8,who=0,kind=1,action=0,group=-2,target=-2,force=0,hp=2500,name=%s' % (OUT / 'NAME.bars_always')], 1200),
        ('bars_marks', BEST, ['--skip-intro', '--enemy-hp=always', '--enemy-weakness=always', '--resolution=3', '--play=port/tests/hpbars/act.play,slot=0,'
                              'encounter=33,backdrop=5,who=2,kind=3,action=20,group=-2,target=-2,force=0,hp=-1,name=%s' % (OUT / 'NAME.bars_marks')], 1200),
        ('bars_party', BEST, ['--skip-intro', '--enemy-hp=always', '--party-hp', '--resolution=2', '--aspect=16:9', '--play=port/tests/hpbars/act.play,slot=0,'
                              'encounter=216,backdrop=15,who=3,kind=3,action=33,group=-2,target=-2,force=0,hp=-1,name=%s' % (OUT / 'NAME.bars_party')], 1200),
        ('idle_menu', BEST, ['--skip-intro', '--idle-in-menus', '--play=port/tests/battle/menu.play,slot=0,picture=%s' % (OUT / 'NAME.idle_menu')], 1500),
        ('speed_2', BEST, ['--skip-intro', '--battle-speed=2', '--resolution=2', '--play=port/tests/battle/action.play,slot=0,encounter=1,'
                           'backdrop=1,who=0,kind=3,action=5,group=-2,target=-2,force=0,picture=%s.png' % (OUT / 'NAME.speed_2')], 1500),
    ]
    Path('build/port/shots/tour').mkdir(parents=True, exist_ok=True)
    for place in entrances():
        play = '--play=port/tests/tour.play,slot=%d,toMap=%d,toX=%d,toZ=%d,toDir=%d,frames=600' % (BEST[1], *place)
        result.append(('map_%03d_%d_%d_%d' % place, BEST, ['--skip-intro', play], 1500))
    for number, card, slot in saves():
        play = '--play=port/tests/explore.play,slot=%d,seed=%d,frames=1500,save=wasm' % (slot, slot)
        result.append(('save_%d_%02d' % (number, slot), (card, slot), ['--skip-intro', play], 2400))
    for action in battles.actions() + battles.scenes():
        title, _, script, given, save = action
        base = OUT / ('NAME.' + title)
        names = dict(given, slot=save[1], picture=str(base) + '.png' if script in battles.ONE_PICTURE else base)
        play = '--play=port/tests/battle/%s.play,' % script + ','.join('%s=%s' % item for item in names.items())
        result.append(('battle_' + title, save, ['--skip-intro', play], 3000))
    return result


def play(program, letter, name, save, options, frames, moments):
    base = OUT / ('%s.%s' % (name, letter))
    card = Path(str(base) + '.mcd')
    if save[0] == 'none':
        cards = ['--card1=none', '--card2=none']
    else:
        shutil.copy(CARDS / (save[0] + '.mcd'), card)
        cards = ['--card1=%s' % card, '--card2=none']
    moments = list(moments)[:MOMENTS]
    command = ['timeout', '900', *program.split(), '--headless', '--fast', '--wav=%s.wav' % base, '--frames=%d' % frames] + cards
    command += ['--shot-vram=' + ','.join('%d:%s.%d.png' % (at, base, at) for at in moments)]
    command += ['--shot=' + ','.join('%d:%s.%d.screen.png' % (at, base, at) for at in moments)]
    command += ['--dump=' + ','.join('%d:%s.%d.ram' % (at, base, at) for at in moments)]
    command += [option.replace('NAME', letter) for option in options]
    done = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    Path(str(base) + '.log').write_text(log)
    return done.returncode, log


def told(log):
    """what the program says of itself, without what differs by nature: the names of its files"""
    return [re.sub(r'\.[ab]\b', '', line) for line in log.splitlines() if ' play' in line or 'STOP' in line or 'port end' in line]


def run(scenario, first, every, keep):
    name, save, options, frames = scenario
    moments = range(first or every, frames + 1, every)
    programs = (ZEROES if '_' in name else KEY, PROGRAM)
    results = [play(program, letter, name, save, options, frames, moments) for program, letter in zip(programs, 'ab')]
    stacks = [stack_of(program) for program in programs]
    wrong, compared = [], 0
    for (code, log), program in zip(results, programs):
        if code:
            stop = re.findall(r'STOP.*(?:\n    .*)?|play: \w+\.play:\d+: .*', log)
            wrong.append('%s ends with %d: %s' % (program, code, stop[-1].replace('\n   ', '') if stop else ''))
    for a in sorted(OUT.glob(name + '.a.*'), key=lambda path: [int(part) if part.isdigit() else -1 for part in path.name.split('.')]):
        b = OUT / a.name.replace('.a.', '.b.', 1)
        if a.suffix in ('.mcd', '.log') or name in LIGHT and a.suffix != '.wav':
            continue
        if not b.exists():
            wrong.append('%s is missing' % b.name)
        elif a.suffix == '.ram':
            differ = compare_memory(a.read_bytes(), b.read_bytes(), stacks)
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
    parser.add_argument('--first', type=int, help='the first moment; with --every=1 it shows in which frame a difference comes up')
    parser.add_argument('--keep', action='store_true')
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    Path('build/port/shots/explore').mkdir(parents=True, exist_ok=True)
    OWN.extend(own_places())
    chosen = [s for s in scenarios() if any(s[0].startswith(name) for name in args.names) or not args.names and '_' not in s[0]]
    wrong = 0
    with ThreadPoolExecutor(args.jobs) as pool:
        for line in pool.map(lambda scenario: run(scenario, args.first, args.every, args.keep), chosen):
            print(line, flush=True)
            wrong += ' ok: ' not in line
    print('%d of %d are the same' % (len(chosen) - wrong, len(chosen)))
    return wrong > 0


if __name__ == '__main__':
    sys.exit(main())
