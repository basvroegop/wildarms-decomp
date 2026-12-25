#!/usr/bin/env python3
"""sixty.py -- battles at 60 pictures a second (option "60 fps"): the pictures between two of the game's own (port/psyq/middle.c)

    port/pk port/tests/sixty.py CHECK [NAME...]

NAME picks battles of battles.py by the start of their names. CHECK is one of:

    same    with and without the option: the console's memory every 120 frames, its video memory, the sound, the memory card and
            the length are the same. Without a name: some of every kind, four of them
            at 16:10 with the strips filled, and both ways into a battle from the field
    late    the same for pictures that come late, which they do by the real clock only: memory, video memory and messages of a battle in a window
            on a slow machine. In the image that has a desktop (port/docker/Dockerfile.test)
    middle  every dot of a picture between lies near a like one in the picture before or after it. Without a name all battles: half an
            hour. Lists the pictures with a spot where that is not so, the worst first
    sheets  build/port/sixty/sheet_*.png, to look at: each row a picture, the one between, and the next one
    time    what the pictures between take, at 3 x and 16:10
    pace    in a window at 60, 90 and 40 Hz and on slow machines, 35 seconds each, with and without: how many pictures come, when after
            their vertical blank, in which order, and that the game's own come one vertical blank later when there is not time enough for
            the others, never more. The "deck" ones draw as slowly as a Steam Deck does. NAME picks some: 60, 90, 40, slow, deck. Alone on
            the machine, and with the image that has a desktop (port/docker/Dockerfile.test)
    ways    into and out of pictures that come late, in a window: the settings menu, a save state, fast forward, the end of the battle,
            the next one. In the same image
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


# ===== In a window =====

OWN, OWN_LATE, BETWEEN, BETWEEN_LATE = "the game's", "the game's, late", 'a picture between', 'a picture between, late'
DECK = ['--aspect=16:10', '--fill-strips', '--small-map=upperright', '--buttons=deck']
# the screen, the least and the most pictures a second with the option, whether they come late, --slow, and options
PACES = {
    '60': (60, 58, 60.2, False, 1, []), '90': (90, 58, 60.2, False, 1, []), '40': (40, 29, 32, None, 1, []),
    'slow-3': (60, 57, 60.2, None, 3, []), 'slow-8': (60, 28, 60.2, True, 8, []),
    'deck-1x': (60, 57, 60.2, True, 4, DECK), 'deck-1x-90': (90, 57, 60.2, True, 4, DECK),
    'deck-2x': (60, 57, 60.2, True, 3, ['--resolution=2', *DECK]), 'deck-3x': (60, 57, 60.2, True, 2, ['--resolution=3', *DECK]),
}
DECKS = [case for case in PACES if case.startswith('deck')]     # the game's own picture takes 9 to 13 ms there


def course_of(log):
    """what a log with --log=win says, in its order: ('put', kind, blank it is for) when the game's thread hands a picture over, ('shown',
    microseconds, blank, microseconds after that)"""
    for line in log.splitlines():
        # (two threads write: a message may stand on a line without its beginning, or have the next one behind it)
        put = re.search(r"(?:win +|^[\d. ]*)blank (\d+): (the game's, late|the game's|a picture between, late|a picture between|again)(?=$|\[|\d)", line)
        seen = re.search(r'blank (\d+) shown at (\d+): -?\d+ late, (-?\d+) after', line)
        if put:
            yield 'put', put.group(2), int(put.group(1)) + (put.group(2) == OWN_LATE)
        elif seen:
            yield 'shown', int(seen.group(2)), int(seen.group(1)), int(seen.group(3))


def disorder(log):
    """what is wrong with the order of the pictures, and how often they changed to late ones"""
    wrong, changes, last, put, late = [], 0, 0, [], False
    for kind, what, blank, *_ in course_of(log):
        if kind == 'shown':
            if blank < last:
                wrong.append('blank %d is shown after %d' % (blank, last))
            last = blank
            continue
        if what == OWN_LATE:
            # the one between, if there is one, is for the vertical blank at which the game showed this one
            if put and put[-1][0] == BETWEEN_LATE and put[-1][1] != blank - 1:
                wrong.append('blank %d: the one between came at %d' % (blank, put[-1][1]))
        elif put and put[-1][0] == BETWEEN_LATE and what != OWN_LATE and what != 'again':
            wrong.append('blank %d: %s after a late one between' % (blank, what))
        if what in (OWN, OWN_LATE):
            changes += what == OWN_LATE and not late
            late = what == OWN_LATE
        if what != 'again':
            put.append((what, blank))
    return wrong, changes


def pace_of(case, options):
    """35 seconds of it in a window: what there is to say of it, what is wrong, and the milliseconds that the game's own pictures took"""
    hz, least, most, is_late, *_ = PACES[case]
    title = 'sixty-%s%s' % (case, '-with' if '--sixty' in options else '')
    game = deck.Game(title, '--log=win', *options, play='port/tests/deck/battle.play,slot=9', card=deck.copy_card(title), hz=hz, draw='none')
    time.sleep(35)
    log = game.end()[1]
    between = {int(n) for n in re.findall(r'blank (\d+): a picture between', log)}
    shown = [tuple(map(int, line)) for line in re.findall(r'blank (\d+) shown at (\d+): -?\d+ late, (-?\d+) after', log)]
    shown = [line for line in shown if line[0] > 900]                               # the battle goes on
    own = sorted(after for blank, _, after in shown if blank not in between)
    others = sorted(after for blank, _, after in shown if blank in between)
    rate = (len(shown) - 1) * 1e6 / (shown[-1][1] - shown[0][1])
    text = '%s, %d Hz%s: %.1f pictures a second' % (case, hz, ''.join(' ' + option for option in options), rate)
    wrong, changes = disorder(log)
    steps = [b[0] - a[0] for a, b in zip(shown, shown[1:])]
    text += '; steps of 1, 2 and more vertical blanks: %d %d %d' % (steps.count(1), steps.count(2), sum(step > 2 for step in steps))
    if '--sixty' in options:
        if not least <= rate <= most:
            wrong.append('not %d to %d pictures a second' % (least, most))
        if is_late is not None and (changes > 0) != is_late or changes > (1 if hz >= 60 else 9):
            wrong.append('%d changes to late pictures' % changes)
        if hz >= 60 and rate > 57 and sum(step != 1 for step in steps) > len(steps) // 25:
            wrong.append('uneven')
    elif changes:
        wrong.append('late pictures without the option')
    for name, times in ('the game\'s', own), ('between', others):
        if times:
            text += '; %s %d, %.1f ms after their blank (%.1f to %.1f)' % (
                name, len(times), *(times[len(times) * part // 100] / 1000 for part in (50, 5, 95)))
    took = [int(n) / 1000 for n in re.findall(r"the game's took (\d+)", log)]
    return '; '.join([text, *re.findall(r'(?:pictures|between): \d.*', log)[-2:]]), wrong, took


def pace(names):
    deck.OUT.mkdir(parents=True, exist_ok=True)
    deck.build_shim()
    failed = []
    for case, (*_, slow, options) in PACES.items():
        if names and not any(case.startswith(n) for n in names):
            continue
        for option in [], ['--sixty']:
            for _ in range(4):
                text, wrong, took = pace_of(case, ['--slow=%d' % slow] * (slow > 1) + options + option)
                print(text, flush=True)
                if case not in DECKS or not took:
                    break
                # how fast this machine is hangs on what else it does: a Deck is as many times slower as it takes, and has no more to do
                usual, busy = sorted(took)[len(took) // 2], sum(ms > 18 for ms in took) > len(took) // 20
                if 9 <= usual <= 13 and not busy:
                    break
                print('  not like a Deck: %.1f ms%s, once more' % (usual, ', and sometimes much more' * busy))
                slow = max(slow + (usual < 9) - (usual > 13), 1)
            failed += ['%s%s: %s' % (case, ' with' * len(option), one) for one in wrong[:5]]
    print('\n'.join('WRONG ' + one for one in failed) or 'all as it should be')
    return failed != []


def ways(names):
    """Each change holds a picture for one vertical blank more or takes one back, and nothing else is out of the row."""
    deck.OUT.mkdir(parents=True, exist_ok=True)
    deck.build_shim()
    failed = []
    for name, more in {'menu': [], 'state': [], 'forward': [], 'plain': [], 'original': ['--no-quick-battle']}.items():
        if names and name not in names:
            continue
        title = 'ways-' + name
        play = ','.join('%s=%d' % (way, way == name) for way in ('menu', 'state', 'forward'))
        game = deck.Game(title, '--log=win', '--sixty', '--slow=4', '--fast-forward=2', '--quick-battle', *more, *DECK,
                         play='port/tests/deck/ways.play,slot=9,' + play, card=deck.copy_card(title), hz=60, draw='none')
        game.program.wait(150)
        time.sleep(0.2)
        log = game.save()
        wrong, changes = disorder(log)
        if game.program.returncode or 'play: done' not in log:
            wrong.append('it does not come to its end')
        # the parts between the words of the script
        steps, last, part, field = {}, None, 'battle', []
        for line in log.splitlines():
            said = re.search(r'port play: (the end|the field|again|done|the menu|after the menu|a state|after the state|forward|after forward)$', line)
            seen = re.search(r'blank (\d+) shown at', line)
            field += re.findall(r"blank \d+: (the game's.*)", line) if part == 'the field' else []
            if said:
                part = said.group(1)
            elif seen:
                if last is not None:
                    steps.setdefault(part, []).append(int(seen.group(1)) - last)
                last = int(seen.group(1))
        for part, found in steps.items():
            if part not in ('battle', 'the field') and sum(n > 2 for n in found) > 2:       # (what else the machine does holds one now and then)
                wrong.append('%s: a picture stays %d vertical blanks' % (part, max(found)))
        if OWN_LATE in field[:100]:
            wrong.append('late pictures in the field')
        print('%s: %d times late from then on; steps of 0, 1, 2 and more: %s' % (name, changes, '; '.join(
            '%s %d %d %d %d' % (part, found.count(0), found.count(1), found.count(2), sum(n > 2 for n in found)) for part, found in steps.items())),
            *re.findall(r'(?:pictures|between): \d.*', log)[-2:], sep='; ', flush=True)
        failed += ['%s: %s' % (title, one) for one in wrong[:5]]
    print('\n'.join('WRONG ' + one for one in failed) or 'all as it should be')
    return failed != []


def late(names):
    """by the real clock, as only then they come late: runs of a scene without the option beside runs with it"""
    import forward
    deck.OUT.mkdir(parents=True, exist_ok=True)
    forward.OUT.mkdir(parents=True, exist_ok=True)
    deck.build_shim()

    def run(title, *options, card, **_):
        copy = deck.OUT / (title + '.mcd')
        shutil.copy(card, copy)
        game = deck.Game(title, '--log=sys,cd', '--slow=4', '--cores=1', *DECK, *options, card=copy, hz=60, draw='none')
        game.program.wait(150)
        time.sleep(0.2)
        game.save()
        lines = [line for _, line in game.lines]
        assert game.program.returncode == 0, '%s: exit %d: %s' % (title, game.program.returncode, lines[-1])
        came = re.findall(r'(\d+) came late', '\n'.join(lines))
        assert ('--sixty' in options) == (sum(map(int, came)) > 30), '%s: %s pictures late' % (title, came)
        return '\n'.join(line for line in lines if not re.search('between|pictures: ', line))

    def look(job):
        option, number = job
        memory, video, lines, log = forward.look('late-%s-%d-%d' % (scene, len(option), number), scene, *option, clock=())
        blanks = int(re.search(r'(\d+) vertical blanks', log)[1])
        return blanks, option != [], (memory, video, [line for line in lines if 'vertical blanks' not in line], log)

    forward.run = run
    for scene in names or ('battle', 'guardian'):
        looks, same = [], None
        # The game counts vertical blanks, and a frame that the machine misses is one more. So runs with as many are compared
        for number in range(0, 18, 3):
            with ThreadPoolExecutor(3) as pool:
                looks += pool.map(look, [(option, number + i) for i in range(3) for option in ([], ['--sixty'])])
            for blanks in {one[0] for one in looks}:
                kinds = [[one[2] for one in looks if one[0] == blanks and one[1] == kind] for kind in (False, True)]
                if min(map(len, kinds)) > 1:
                    same = '%d runs with %d vertical blanks: %s' % (sum(map(len, kinds)), blanks, forward.compare_scene(scene, *kinds))
            if same:
                break
        assert same, '%s: no runs with as many vertical blanks: this machine is too busy' % scene
        print('the same: ' + same, flush=True)


CHECKS = {'same': same, 'late': late, 'middle': middle, 'sheets': sheets, 'time': timing, 'pace': pace, 'ways': ways, 'found': found}

if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in CHECKS:
        sys.exit(__doc__)
    HERE.mkdir(parents=True, exist_ok=True)
    sys.exit(CHECKS[sys.argv[1]](sys.argv[2:]))
