#!/usr/bin/env python3
"""sixty.py -- battles at 60 pictures a second (option "Battles at 60"): the pictures between two of the game's own (port/psyq/middle.c)

    port/pk port/tests/sixty.py CHECK [NAME...]

NAME picks battles of battles.py by the start of their names. CHECK is one of:

    same    with and without the option: the console's memory every 120 frames, its video memory, the sound, the memory card and
            the length are the same. Without a name: some of every kind, four of them
            at 16:10 with the strips filled, and both ways into a battle from the field
    middle  every dot of a picture between lies near a like one in the picture before or after it. Without a name all battles: half an
            hour. Lists the pictures with a spot where that is not so, the worst first
    sheets  build/port/sixty/sheet_*.png, to look at: each row a picture, the one between, and the next one
    time    what the pictures between take, at 3 x and 16:10
    pace    in a window at 60, 90 and 40 Hz and on machines that are 3 and 8 times as slow, 35 seconds each, with and without: how many
            pictures come, and when after their vertical blank. Alone on the machine, and with the image that has a desktop
            (port/docker/Dockerfile.test)
    found   how many shapes of a picture are found again in the next one. Without a name all battles: a quarter of an hour. It adds up what
            each run with --log=mid says at its end:

    shapes  drawn, by what they belong to (port/game/scene.h); "none" have no corner from the geometry unit
    middle  have a place in the picture before, and so a middle
    first   belong to something that was not there yet
    jump    belong to something that was put elsewhere
    turned  of those with a middle: faces that had turned their back; away: the other way round. And what area they have
    bent    of those with a middle: taken on the screen it would be more than a dot from its place before the projection
    moves   how far the corner that moves most goes, in dots from picture to picture: up to 1, 2, 4 .. 128, more
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import battles                                      # noqa: E402
import deck                                         # noqa: E402

OUT = Path('build/port/battles')
HERE = Path('build/port/sixty')
SOME = ('attack_', 'defend_0', 'arm_', 'draw_00', 'draw_07', 'spell_00', 'spell_26', 'spell_4', 'item_00', 'mystic_00', 'force_', 'guardian_0',
        'high_00', 'high_12', 'skill_00', 'skill_12', 'scene_', 'state_0', 'event_', 'auto_1', 'encounter_00', 'encounter_30')
WIDE = '-wide'              # after a battle's name: at 16:10 and with the strips filled
FRAMES = range(250, 3250, 120)
# what to look at: the battle ("field": from the field into one), the first and the last frame, every how many, and options
SHEETS = {
    'in-original': ('field', 300, 420, 12),
    'in-quick': ('field', 382, 420, 4, '--quick-battle'),
    'camera': ('attack_0', 396, 410, 1),
    'camera-low': ('attack_2', 526, 536, 1, '--fill-strips', '--aspect=16:10'),
    'run-up': ('attack_0', 340, 364, 2),
    'hit': ('attack_0', 366, 394, 2),
    'spell-shield': ('spell_00', 404, 456, 5),
    'spell-reflect': ('spell_03', 404, 482, 7),
    'spell-high': ('spell_17', 404, 500, 9),
    'spell-flame': ('spell_26', 404, 546, 13),
    'spell-field': ('spell_40', 404, 468, 6),
    'guardian-earth': ('guardian_00', 380, 660, 24, '--aspect=16:10'),
    'guardian-moon': ('guardian_12', 380, 760, 32),
    'fine': ('attack_0', 352, 400, 16, '--resolution=3', '--aspect=16:10', '--fill-strips'),
    'end': ('encounter_010', 2840, 2948, 9),
}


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


def chosen(names):
    return [a for a in battles.actions() + battles.scenes() if not names or any(a[0].startswith(n) for n in names)]


def digest(path):
    return hashlib.sha1(path.read_bytes()).hexdigest() if path.exists() else None


# ===== The same course =====

def in_battle(title, base, *options):
    """a run of a battle of battles.py; what it writes begins with base"""
    battles.OUT = base.parent
    name = title.removesuffix(WIDE)
    action, = [a for a in chosen([name]) if a[0] == name]
    shape = ('16:10', (*options, '--fill-strips')) if title.endswith(WIDE) else (None, options)
    return battles.run(action, False, None, 1, *shape, keep=True), (base.parent / (name + '.log')).read_text()


def from_field(way, base, *options):
    """the way into a battle from the field, and the battle"""
    card = base.with_suffix('.mcd')
    shutil.copy(deck.CARD, card)
    done = subprocess.run([deck.PROGRAM, '--headless', '--fast', '--skip-intro', '--card2=none', '--card1=%s' % card, '--log=sys',
                           '--frames=1350', way, *options, '--play=port/tests/deck/battle.play,slot=9'],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=600)
    return 'ok' if done.returncode == 0 else 'FAILS', done.stdout.decode('latin1')


def course(title, number, option):
    """what a battle leaves: memories, sound and card, as files by their names, how it ended, and how many pictures between it had"""
    # both kinds write to the same place: a letter of its name gets into the unset part of some colours
    out = HERE / 'same' / title
    out.mkdir(parents=True)
    base = out / title
    run = from_field if title.startswith('--') else in_battle
    verdict, log = run(title, base, '--wav=%s.wav' % base, '--dump=' + ','.join('%d:%s.%d.ram' % (n, base, n) for n in FRAMES),
                       '--shot-vram=' + ','.join('%d:%s.%d.vram' % (n, base, n) for n in FRAMES[::5]), *[option] * bool(option))
    between = re.search(r'between: (\d+) pictures', log)
    end = re.search(r'end after .*', log)
    kept = out.with_name('%s.%s%d' % (title, option, number))
    shutil.rmtree(kept, ignore_errors=True)
    out.rename(kept)
    files = {path.name[path.name.index('.'):]: path for path in kept.iterdir() if path.suffix != '.log'}
    return files, (verdict, end and end.group()), int(between.group(1)) if between else 0


def words(path):
    data = path.read_bytes()
    return struct.unpack('<%dI' % (len(data) // 4), data)


def one_same(title):
    """Words of the memory that are something else in each run come from the system: the game copies what an unset local holds, and that
    can be an address of this program. So a difference counts only if five more runs of both kinds have it too."""
    runs = {option: [course(title, 0, option)] for option in ('', '--sixty')}
    (before, end, _), = runs['']
    (after, other_end, count), = runs['--sixty']
    wrong = [] if end == other_end and 'FAILS' not in end[0] else ['%s, %s' % (end, other_end)]
    wrong += ['not both have ' + name for name in before.keys() ^ after.keys()]
    names = [name for name in before.keys() & after.keys() if before[name].read_bytes() != after[name].read_bytes()]
    wrong += [name for name in names if not name.endswith('.ram')]
    names = [name for name in names if name.endswith('.ram')]
    if names:
        for option in runs:
            runs[option] += [course(title, number, option) for number in range(1, 6)]
        for name in names:
            usual, sixty = ([words(files[name]) for files, _, _ in runs[option]] for option in runs)
            steady = [i for i, word in enumerate(usual[0]) if word != sixty[0][i] and all(view[i] == word for view in usual)
                      and all(view[i] == sixty[0][i] for view in sixty)]
            if steady:
                wrong.append('%s: %d words, the first at 0x%08X' % (name, len(steady), 0x80000000 + steady[0] * 4))
    for path in (HERE / 'same').glob(title + '.*'):
        shutil.rmtree(path)
    return title, count, len(before), wrong, len(names)


def same(names):
    pictures = files = failed = unset = 0
    titles = [action[0] for action in chosen(names or SOME)]
    if not names:
        titles += ['--quick-battle', '--no-quick-battle'] + [name + WIDE for name in ('attack_2', 'spell_26', 'guardian_01', 'encounter_010')]
    with ProcessPoolExecutor(len(os.sched_getaffinity(0))) as pool:
        for title, count, looks, wrong, other in pool.map(one_same, titles):
            pictures += count
            files += looks
            unset += other > 0
            failed += wrong != []
            if wrong:
                print('%s: %s' % (title, '; '.join(wrong[:8])))
    print('%d battles with %d pictures between, %d files: %d are not the same (in %d a word of the memory is never the same)' % (
        len(titles), pictures, files, failed, unset))
    return failed > 0 or pictures == 0


# ===== Between its neighbours =====

def middle(names):
    subprocess.run([sys.executable, 'port/tests/battles.py', '--log', 'sys,mid', '--option=--sixty', *names], stdout=subprocess.DEVNULL)
    return report(OUT, chosen(names))


def report(out, actions):
    pictures = strange = 0
    full, spots, missing = [0] * 4, [], 0
    for action in actions:
        log = (out / (action[0] + '.log')).read_text(errors='replace')
        total = re.search(r'middle: (\d+) pictures, (\d+) strange dots; .* in a tile: (\d+) (\d+) (\d+) (\d+);', log)
        if not total:
            missing += 1
            continue
        pictures += int(total.group(1))
        strange += int(total.group(2))
        full = [a + int(b) for a, b in zip(full, total.groups()[2:])]
        spots += [(int(most), int(dots), action[0], int(frame))
                  for frame, dots, most in re.findall(r'strange (\d+): (\d+) dots, (\d+) in a tile', log)]
    spots.sort(reverse=True)
    for most, dots, title, frame in spots[:60]:
        print('%-18s frame %5d: %5d strange dots, %3d in a tile' % (title, frame, dots, most))
    print('%d battles, %d without a word; %d pictures, %.2f strange dots a picture; with 32, 64, 128, 192 of 256 dots in one tile: %s' % (
        len(actions), missing, pictures, strange / max(pictures, 1), ' '.join(map(str, full))))
    return missing > 0


# ===== To look at =====

def sheet(item):
    label, (title, first, last, step, *options) = item
    out = HERE / label
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    card = out / 'card.mcd'
    if title == 'field':
        shutil.copy(deck.CARD, card)
        play = 'port/tests/deck/battle.play,slot=9'
    else:
        action, = [a for a in chosen([title]) if a[0] == title]
        shutil.copy(battles.CARDS / (action[4][0] + '.mcd'), card)
        names = dict(action[3], slot=action[4][1], picture=out / 'end')
        play = 'port/tests/battle/%s.play,' % action[2] + ','.join('%s=%s' % pair for pair in names.items())
    subprocess.run([battles.PROGRAM, '--headless', '--fast', '--skip-intro', '--card1=%s' % card, '--card2=none', '--log=sys', '--sixty',
                    '--frames=%d' % (last + 2), '--shot-middle=%d-%d:%s' % (first, last, out / 'p'), *options, '--play=' + play],
                   stdout=(out / 'log').open('w'), stderr=subprocess.STDOUT, timeout=600)
    pictures = [str(path) for path in sorted(out.glob('p_*.png')) if (int(path.stem[2:]) - first) % step == 0]
    if pictures:
        subprocess.run([sys.executable, 'port/tools/compare.py', 'sheet', str(HERE / ('sheet_%s.png' % label)), '1', *pictures], check=True)
    shutil.rmtree(out)
    return '%s: %d of %s, frames %d to %d' % (label, len(pictures), title, first, last)


def sheets(names):
    with ThreadPoolExecutor(4) as pool:
        for line in pool.map(sheet, [item for item in SHEETS.items() if not names or item[0] in names]):
            print(line)


# ===== Time =====

def timing(names):
    battles.OUT = HERE
    for action in chosen(names or ('attack_0', 'arm_0', 'spell_26', 'guardian_00', 'high_12', 'encounter_300')):
        for options in (), ('--sixty',):
            battles.run(action, False, None, 3, '16:10', options)
            log = (HERE / (action[0] + '.log')).read_text()
            print(action[0], *options, *re.findall(r'(?:drawing|between): .*', log), sep='; ')


def pace(names):
    deck.OUT.mkdir(parents=True, exist_ok=True)
    deck.build_shim()
    for hz, *more in (60,), (90,), (40,), (60, '--slow=3'), (60, '--slow=8'):
        for options in more, [*more, '--sixty']:
            title = 'sixty-%d%s' % (hz, ''.join(options))
            game = deck.Game(title, '--log=win', *options, play='port/tests/deck/battle.play,slot=9', card=deck.copy_card(title), hz=hz,
                             draw='none')
            time.sleep(35)
            log = game.end()[1]
            between = {int(n) for n in re.findall(r'blank (\d+): a picture between', log)}
            shown = [tuple(map(int, line)) for line in re.findall(r'blank (\d+) shown at (\d+): -?\d+ late, (-?\d+) after', log)]
            shown = [line for line in shown if line[0] > 900]                       # the battle goes on
            own = sorted(after for blank, _, after in shown if blank not in between)
            others = sorted(after for blank, _, after in shown if blank in between)
            text = '%d Hz%s: %.1f pictures a second' % (hz, ''.join(' ' + option for option in options),
                                                        (len(shown) - 1) * 1e6 / (shown[-1][1] - shown[0][1]))
            for name, times in ('the game\'s', own), ('between', others):
                if times:
                    text += '; %s %d, %.1f ms after their blank (%.1f to %.1f)' % (
                        name, len(times), *(times[len(times) * part // 100] / 1000 for part in (50, 5, 95)))
            print(text, *re.findall(r'(?:pictures|between): .*', log)[-2:], sep='; ')


CHECKS = {'same': same, 'middle': middle, 'sheets': sheets, 'time': timing, 'pace': pace, 'found': found}

if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in CHECKS:
        sys.exit(__doc__)
    HERE.mkdir(parents=True, exist_ok=True)
    sys.exit(CHECKS[sys.argv[1]](sys.argv[2:]))
