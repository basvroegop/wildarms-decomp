#!/usr/bin/env python3
"""windows.py -- the program for Windows does what the one for Linux does: the same scripts in both, and everything compared

    port/pk port/tests/windows.py folder DIR [OPTION...]
                                                    runs the scripts here, and fills DIR with what a Windows PC needs; the
                                                    options, such as --resolution=4, are for both programs
    (copy DIR to the PC, put the disc image in DIR/disc, start DIR/run.bat there, and copy DIR/out back)
    port/pk port/tests/windows.py compare DIR       compares
or, without a PC, with the image wildarms-wine (port/docker/Dockerfile.wine):
    port/pk port/tests/windows.py wine DIR [OPTION...]
                                                    all three, with the program for Windows in Wine
With 64 before that word (windows.py 64 wine DIR) it is about the 64-bit program for Windows, and compares it with the 64-bit one for Linux. Those two are made
of the same C, so there every byte of memory has to be the same, and nothing is left out. Whether that one does what the 32-bit one does is wasm.py's.

Both programs have to be built (port/README.md, "For Windows", "64 bits"). Nothing opens a window: every run is --headless --fast, without
sound but with its sound written to a file. DIR holds the program, the names of the game's variables and memory cards: it
is not to be passed on, and belongs below build/port/.

    intro, title     the logos, the film, the title until its music ends, the demonstration, the film again; and three times
                     from the title into a save and back, then a battle
    field, walk, menus, save, talk, battle       a stretch of play each (settings/same.play); save compares the card as well
    quick, special   the quick way into a battle, where our own primitives are in the game's lists, as tiles and as a whirl, the
                     first in a wider picture with more dots
    controller       "Controller Config.", with our rows and buttons
    speed            a battle that goes faster, and its sign
    idle             fighters who breathe while the menu of a battle is open
    world            the large map: the map of the world, with the treasures of all places read off the disc, and its legend
    sixty            a battle with 60 pictures a second, and the pictures between
    fight_...        battles with one action each: an ARM, spells, a Guardian, monsters' skills, whole Auto Battles
Compared are, to the last bit: the console's video memory at some moments and at the end, its main memory at the end, the sound, the
card, and the log with every call of the libraries. In memory a word may differ when it is an address in the program itself, or
lies where the game keeps what it has never set (UNSET).
"""
import array
import hashlib
import os
import re
import shlex
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

IS_64 = len(sys.argv) > 1 and sys.argv[1] == '64'
HERE, THERE = (('build/port/wasm/x86-64/wildarms', 'build/port/wasm/windows/wildarms.exe') if IS_64
               else ('build/port/wildarms', 'build/port/windows/wildarms.exe'))
OUT = Path(THERE).parent / 'same'                   # what the program for Linux does
CARDS = Path('build/port/cards')
FIRST, BEST = 'wild-arms.14496.mcd', 'SCEVMC0-SCUS94608.mcd'
PROGRAM_FROM, PROGRAM_TO = 0x200000, 0x1400000      # where both programs lie; the one for Linux begins at 0x400000
# port/sys/modules.c; without a native function too, for only Windows has one for __main (windows/start.c)
JUMP = re.compile(rb'\xB8....\xFF\xE0|\x0F\x0B\x0F\x0B\x0F\x0B\x90', re.S)
UNSET = {0x8012CBE8 + at for at in (24, 28)}        # mainJmpBuf: context.S keeps the limits of the stack there on Windows
UNSET |= {0x8012DBA8 + i * 64 + at for i in range(12) for at in (48, 52, 56, 60)}   # btlObjViews: Btl_DrawObjs copies a matrix
                                                    # without a place, and only its rotation is used
FIELD, SEAL = 12, 1                                 # saves of FIRST: on a map with fights, on a seal
WORLD = 1640, 1180, 0x4FF000                        # largemaps.py: a place on Filgaia, and eight towns that are known

# in some runs only: the map's effects keep vectors and colours of which nobody sets the fourth part; and so does the battle at the
# end, in the block of Btl_StateLoadParty, from 40 frames after the last look on (with --quick-battle it is that far by then)
UNSET_IN = {'title': {*range(0x8016B580, 0x8016BDA0), 0x80176134}}
UNSET_IN['quick'] = UNSET_IN['special'] = UNSET_IN['idle'] = UNSET_IN['title']

# While the title loads WILDARMS.EXE over its own data, it goes on with the glow of its letters and takes the times of the colours
# from what now lies there. That is the game's own doing, but in the port jumps with addresses in the program lie there as well
# (modules.c), so a dot of the colour table may differ from then on: no picture between frame 1260 and the map.
#
# name: (card, script and its names, frames to look at, more options)
RUNS = {'intro': (FIRST, 'port/tests/start/cycle.play', (100, 700, 1500, 3500, 9000), ()),
        'title': (FIRST, 'port/tests/start/back.play,slot=%d' % FIELD, (700, 1200, 3000), ())}
for number, scene in enumerate(('field', 'battle', 'menus', 'walk', 'save'), 1):
    RUNS[scene] = (FIRST, 'port/tests/settings/same.play,scene=%d,slot=%d,seed=1,every=0,name=out/%s'
                   % (number, SEAL if scene == 'save' else FIELD, scene), (400, 700, 1500, 2600), ('--skip-intro',))
# with what is ours in the game's own lists (port/layout.ld), and with our large buffers
for wipe, name in enumerate(('quick', 'special')):
    RUNS[name] = (FIRST, 'port/tests/quick/into.play,slot=%d,wipe=%d,script=0,pictures=0,middle=0,name=out/%s' % (FIELD, wipe, name),
                  (310, 340, 500), ('--skip-intro', '--quick-battle', *(('--aspect=16:10', '--resolution=2') if name == 'quick' else ())))
RUNS['controller'] = (BEST, 'port/tests/buttons/controller.play,slot=0,name=out/controller', (360, 440, 480),
                      ('--skip-intro', '--buttons=xbox', '--fast-forward=3', '--large-map=on'))
RUNS['world'] = (FIRST, 'port/tests/largemaps/worldlegend.play,slot=%d,toMap=0,toX=%d,toZ=%d,known=%d,name=out/world' % (FIELD, *WORLD),
                 (400, 600, 735), ('--skip-intro', '--large-map=on', '--map-chests=hidden', '--map-rooms=whole'))
# Not the spells 17, 18, 19, 22 and 26: something in their effects goes by a variable the game never sets, and the two compilers
# leave other things there (port/README.md, "A higher resolution"). With all such variables set to nothing 17 to 19 and 26 are the same.
for scene, encounter, who, kind, action, force in (('arm', 1, 0, 3, 5, 0), ('spell', 1, 2, 3, 27, 0), ('guardian', 60, 0, 5, 2, 2),
                                                   ('high', 150, 2, 5, 28, 3), ('skill', 240, 3, 3, 40, 0)):
    RUNS['fight_' + scene] = (BEST, 'port/tests/battle/action.play,slot=0,encounter=%d,backdrop=%d,who=%d,kind=%d,action=%d,'
                              'group=-2,target=-2,force=%d,picture=out/fight_%s.png' % (encounter, encounter % 67, who, kind,
                                                                                    action, force, scene),
                              (500, 700, 800, 900, 1000, 1200), ('--skip-intro',))
for plan in (1, 4):
    RUNS['fight_auto_%d' % plan] = (BEST, 'port/tests/battle/auto.play,slot=0,plan=%d,encounter=330,backdrop=40,seed=3,hurt=1,'
                                    'lasting=0,picture=out/fight_auto_%d.png' % (plan, plan), (500, 800, 1100, 1500, 2000),
                                    ('--skip-intro',))
# the pictures between two of a battle's, which have the most of our own arithmetic, with more dots and the sides.
# Not with the strips filled: in the pieces of the ground (port/game/ground.c) the two compilers round some textures' dots differently
RUNS['sixty'] = (*RUNS['fight_arm'][:3], ('--skip-intro', '--sixty', '--aspect=16:10', '--resolution=2',
                                          '--shot-middle=380-560:out/sixty-between'))
RUNS['speed'] = (BEST, RUNS['fight_arm'][1].replace('fight_arm', 'speed'), RUNS['fight_arm'][2], ('--skip-intro', '--battle-speed=2'))

RUNS['idle'] = (BEST, 'port/tests/idle/look.play,slot=0,encounter=60,backdrop=5,name=out/idle', (330, 350, 380), ('--skip-intro', '--idle-in-menus'))


def options(name):
    card, play, frames, more = RUNS[name]
    return [*more, '--dump=%d:out/%s-%d.ram' % (frames[-1], name, frames[-1]), '--headless', '--fast', '--log=all', '--card1=out/%s.mcd' % name, '--card2=none', '--wav=out/%s.wav' % name,
            '--shot-vram=' + ','.join('%d:out/%s-%d.png' % (frame, name, frame) for frame in frames), '--play=' + play]


def run_here(name, more):
    shutil.copy(CARDS / RUNS[name][0], OUT / 'out' / (name + '.mcd'))
    with open(OUT / 'out' / (name + '.log'), 'wb') as log:
        done = subprocess.run(['timeout', '300', os.path.abspath(HERE), *options(name), *more], cwd=OUT, stdout=log, stderr=subprocess.STDOUT)
    return name, done.returncode


def fill(folder, more):
    shutil.rmtree(OUT, ignore_errors=True)
    for place in (OUT / 'out', folder / 'build/port/start', folder / 'out', folder / 'disc', folder / 'build', folder / 'port'):
        place.mkdir(parents=True, exist_ok=True)
    Path('build/port/start').mkdir(parents=True, exist_ok=True)     # the first two scripts write there
    for link in ('disc', 'build', 'port'):
        (OUT / link).symlink_to(Path(link).absolute())
    shutil.copy(THERE, folder)
    shutil.copytree('port/tests', folder / 'port/tests', dirs_exist_ok=True, ignore=shutil.ignore_patterns('*.py', '__pycache__'))
    shutil.copy('port/names.txt', folder / 'port')
    lines = ['@echo off', 'cd /d "%~dp0"', 'del /q out\\exits.txt 2>nul']
    for name in RUNS:
        shutil.copy(CARDS / RUNS[name][0], folder / 'out' / (name + '.mcd'))
        lines += ['wildarms.exe %s > out\\%s.log 2>&1' % (' '.join('"%s"' % option for option in options(name) + more), name),
                  '>> out\\exits.txt echo %s %%errorlevel%%' % name]
    (folder / 'run.bat').write_bytes('\r\n'.join(lines + ['']).encode())
    with ThreadPoolExecutor(8) as pool:
        exits = dict(pool.map(lambda name: run_here(name, more), RUNS))
    print('here: ' + ', '.join('%s %s' % (name, 'ok' if not code else 'EXIT %d' % code) for name, code in exits.items()))
    return any(exits.values())


def wine(folder):
    """what run.bat does on a PC"""
    env = dict(os.environ, WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine', WINEARCH='win64')
    subprocess.run(['wineboot', '-i'], env=env, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if not (folder / 'disc').is_symlink():
        (folder / 'disc').rmdir()
        (folder / 'disc').symlink_to(Path('disc').absolute())

    def one(line):
        name = re.search(r'> out\\(\w+)\.log', line)[1]
        with open(folder / 'out' / (name + '.log'), 'wb') as log:
            done = subprocess.run(['timeout', '500', 'wine', *shlex.split(line.split(' > ')[0])], cwd=folder, env=env, stdout=log, stderr=subprocess.STDOUT)
        return '%s %d\n' % (name, done.returncode)

    lines = [line for line in (folder / 'run.bat').read_text().splitlines() if line.startswith('wildarms.exe')]
    with ThreadPoolExecutor(4) as pool:
        (folder / 'out/exits.txt').write_text(''.join(pool.map(one, lines)))


def clean(log):
    """a log without what may differ: times, addresses in the program, and how the two C libraries write %p"""
    lines, maps = [], set()                         # what the maps say: in which frame a machine is done with reading hangs on the machine
    for line in log.decode('latin1').replace('\r', '').replace('(nil)', '00000000').split('\n'):
        if ' ms a frame' in line or ' ms each' in line or ' without a native version' in line or line.startswith('    0x'):
            continue
        line = re.sub(r'(vertical blanks in|in the window,) \d+ ms', r'\1 so many ms', line)       # rush.c
        line = re.sub(r'(, in|read in) \d+ us', r'\1 so many us', line)                                 # the maps
        line = re.sub(r'us, over \d+ frames', 'us, over some frames', line)
        line = re.sub(r'(mods: .* pieces,) \d+ ms', r'\1 so many ms', line)
        if '] sys  map: ' in line or '] sys  legend: ' in line:
            maps.add(line.split('] sys  ')[1])
            continue
        lines.append(re.sub(r'\b(0x)?0*([4-9a-fA-F][0-9a-fA-F]{5}|1[0-3][0-9a-fA-F]{5})\b', 'NATIVE', re.sub(r'\b0x(?=[89a-f]\w{7}\b)', '', line)))
    return lines + sorted(maps)


def different_words(here, there, unset):
    """the words of two memories that differ and are no addresses in the programs; and how many are"""
    if IS_64:
        return ['%08X' % (0x80000000 + i) for i in range(0, len(here), 4) if here[i:i + 4] != there[i:i + 4]] if here != there else [], 0
    here, there = (array.array('I', JUMP.sub(b'\xB8\0\0\0\0\xFF\xE0', data)) for data in (here, there))
    wrong, native = [], 0
    for i, (a, b) in enumerate(zip(here, there)):
        if a != b and 0x80000000 + i * 4 not in UNSET and 0x80000000 + i * 4 not in unset:
            # whole, or the 24 bits of a primitive's tag
            if all(PROGRAM_FROM <= x < PROGRAM_TO for x in (a, b)) or (a >> 24 == b >> 24 and all(
                    PROGRAM_FROM <= x & 0xFFFFFF for x in (a, b))):
                native += 1
            else:
                wrong.append('%08X (%08X, there %08X)' % (0x80000000 + i * 4, a, b))
    return wrong, native


def compare(folder):
    exits = dict(line.split() for line in (folder / 'out/exits.txt').read_text().splitlines())
    wrong = 0
    for name in RUNS:
        found, bad = [], []
        if exits.get(name) != '0':
            bad.append('exit %s' % exits.get(name))
        for here in sorted((OUT / 'out').glob(name + '[.-]*')):
            there = folder / 'out' / here.name
            if not there.exists():
                bad.append(here.name + ' is missing')
                continue
            a, b = here.read_bytes(), there.read_bytes()
            if here.suffix == '.log':
                a, b = clean(a), clean(b)
                found.append('%d lines' % len(a))
                if a != b:
                    at = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
                    bad.append('the log from line %d: %r, there %r' % (at + 1, a[at:at + 1], b[at:at + 1]))
            elif here.suffix in ('.ram', '.dump'):
                words, native = different_words(a, b, UNSET_IN.get(name, ()))
                found.append('memory (%d addresses)' % native)
                if words:
                    bad.append('%d words of memory: %s' % (len(words), ', '.join(words[:4])))
            elif hashlib.sha256(a).digest() != hashlib.sha256(b).digest():
                bad.append(here.name)
            else:
                found.append(here.name[len(name):].lstrip('-'))
        wrong += bool(bad)
        print('%-14s %s' % (name, 'DIFFERS: ' + '; '.join(bad) if bad else 'the same: ' + ', '.join(found)))
    return wrong


if __name__ == '__main__':
    if IS_64:
        del sys.argv[1]
    if len(sys.argv) > 2 and sys.argv[1] == 'wine':
        if fill(Path(sys.argv[2]), sys.argv[3:]):
            sys.exit(1)
        wine(Path(sys.argv[2]))
        sys.exit(bool(compare(Path(sys.argv[2]))))
    if len(sys.argv) < 3 or sys.argv[1] not in ('folder', 'compare') or (sys.argv[1] == 'compare' and len(sys.argv) > 3):
        sys.exit(__doc__)
    sys.exit(bool(fill(Path(sys.argv[2]), sys.argv[3:]) if sys.argv[1] == 'folder' else compare(Path(sys.argv[2]))))
