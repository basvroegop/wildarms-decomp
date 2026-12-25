#!/usr/bin/env python3
"""quickbattle.py -- the options "Battle transition" and "255 item fix"; eight runs at a time, about a minute

    port/pk port/tests/quickbattle.py [NAME...] [--all]

NAME picks checks by the start of their names; without one, all of them.

    fade        the quick way into a battle, instead of the tiles and of the whirl of special battles: the picture of the field stays
                as it is until the battle's comes. Before the battle of a script it is a step darker each time, and the eighth is
                black. At 4:3, 16:9 and 21:9, at 1 x and 4 x, without smooth movement, without dithering, without the black
                strips; at the sides as in the middle
    battle      the battle that follows is the same: the console's memory but for clocks, voices and lists for drawing; and whole
                fights on Auto Battle go the same way, with an end in the same frame
    scene       the start of the battle, which the quick way does not show: the picture of the field stays and becomes the
                battle's in eight steps, each the mixture it should be of the field and of the original's picture at the same frame;
                from then on every picture is the original's, also with "Preemptive Strike!!!",
                "Ambushed!!!", at 16:9 and 4 x and with the strips above and below filled. A battle that a script has begun shows
                its scene. What is held on the field chooses nothing in the menu. With the console's clock: how long the field stays
    light       in a window, by the real clock: seven steps between the field and the battle, each a picture of its own, also with fast
                forward on, which waits for the fade
    groups      the same end of the scene with every tenth group of monsters (with --all: all 420)
    change      the setting changes in the middle of a wipe: that one ends as it began
    trick       the "255 item trick", played with the buttons: 255 without the fix, and with it the right numbers
    last        the last one of an item: the menu does not give it away twice. When two use it all the same, both are healed, and
                with the fix there are 0 left; so when somebody on Auto Battle takes it before the one who was told to
    mystic      the trick with Cecilia's Force Mystic
    steal       the trick with a monster that steals what lies in the old place
    before      only with BEFORE=FILE, the program as it was before these options: with both off the console's memory, its video
                memory, the calls of the libraries and the length are the same

What it writes goes to build/port/quickbattle/ (never into git): fade.png has every picture of each kind of fade, items.png the
lists of the trick.
"""
import bisect
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import resolution                                   # noqa: E402
import settings                                     # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402
from resolution import BEST, FIELD, SCENES, read    # noqa: E402

OUT = Path('build/port/quickbattle')
PLAYS = 'port/tests/quick/'
POOL = ThreadPoolExecutor(8)
QUICK, FIX = '--quick-battle', '--item-fix'
FRAMES, ORIGINAL = 8, 48                            # of the fade before a script's battle and of the original's wipe, the last one black
AROUND = 2                                          # frames from the game's wish for a battle to the first of them, and after the last
PICTURES = 20                                       # of each way into a battle
BLACK_UNTIL = 10
STEPS = 8                                           # from the field to the battle
STRIKE, AMBUSH = 2, 4                                # random numbers with which a battle begins that way
SHAPES = {
    '4x3': (), '16x9': ('--aspect=16:9',), '21x9': ('--aspect=screen', '--screen=3440x1440'), '4x': ('--resolution=4',),
    '16x9-4x': ('--aspect=16:9', '--resolution=4'), 'plain': ('--no-smooth', '--no-dither'),
    'filled': ('--fill-strips',), '16x10-3x-filled': ('--aspect=16:10', '--resolution=3', '--fill-strips'),
    'far': ('--aspect=16:9', '--resolution=3', '--fill-strips', '--field-zoom=1/2', '--world-zoom=1/2'),
    'near': ('--field-zoom=3/2', '--world-zoom=2'),
    '16x9-4x-plain': ('--aspect=16:9', '--resolution=4', '--no-smooth', '--no-dither'),
}
# what may differ 220 frames into the battle, which has come 46 frames sooner: clocks, voices, and the field's lists for drawing
CODE_END = 0xC7000                                  # the functions lie below it (port/names.txt)
CLOCKS = {'layerTilePrims', 'voiceFrames', 'voiceSlots', 'voiceSfx', 'frameTimer'}


def run(title, play, *options, card=CARD, slot=FIELD, limit=60, fast=True, env=None, **names):
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    names = dict(names, slot=slot, name=OUT / title)
    done = subprocess.run(['timeout', str(limit), PROGRAM, *([] if env else ['--headless']), '--skip-intro', '--log=sys', '--card2=none',
                           '--card1=%s' % copy, '--play=%s,%s' % (play, ','.join('%s=%s' % pair for pair in names.items())),
                           *(['--fast'] if fast else []), *options], env=dict(os.environ, **(env or {})), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(
        re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


def said(log, text):
    """the frame in which a script said this"""
    return int(re.search(r'\[ *(\d+)\] port play: %s\n' % text, log)[1])


def length(log):
    return said(log, 'the wipe is over') - said(log, 'the wipe begins') - AROUND


# ===== The fade =====

def third(rows, part):
    """the left, middle or right part of a picture"""
    size = len(rows[0]) // 9 * 3
    return b''.join(row[part * size:(part + 1) * size] for row in rows)


def look(title):
    """the pictures of the fade before a script's battle: each has to be the first one, darker"""
    first = read(OUT / (title + '-0.png'))
    before = [third(first, part) for part in range(3)]
    worst = 0
    for n in range(1, BLACK_UNTIL + 1):
        rows = read(OUT / ('%s-%d.png' % (title, n)))
        assert len(rows) == len(first) and len(rows[0]) == len(first[0]), '%s-%d: another size' % (title, n)
        if n >= FRAMES:
            assert not any(map(any, rows)), '%s-%d is not black' % (title, n)
            continue
        light = 1 - n / FRAMES
        for part, was in enumerate(before):
            now = third(rows, part)
            assert sum(was) > 5 * len(was), '%s: the field is black already' % title
            wrong = sum(abs(a - b * light) for a, b in zip(now[::7], was[::7])) / len(now[::7])
            worst = max(worst, wrong)
            assert wrong < 7, '%s-%d, part %d: %.1f of 255 from the field at %d%%' % (title, n, part, wrong, 100 * light)
    return worst


def stays(title):
    """the pictures until the battle's: each has to be the field's"""
    first = read(OUT / (title + '-1.png'))
    for n in range(2, PICTURES + 1):
        assert read(OUT / ('%s-%d.png' % (title, n))) == first, '%s-%d is another picture of the field' % (title, n)
    was, now = (b''.join(rows)[::7] for rows in (read(OUT / (title + '-0.png')), first))
    wrong = sum(abs(a - b) for a, b in zip(now, was)) / len(now)
    assert sum(was) > 5 * len(was) and wrong < 7, '%s: %.1f of 255 from the field' % (title, wrong)
    return wrong


def fade():
    jobs = [(shape, wipe, script) for shape in SHAPES for wipe in (0, 1) for script in (0, 1)]

    def one(job):
        shape, wipe, script = job
        title = 'fade-%s-%d-%d' % job
        log = run(title, PLAYS + 'into.play', QUICK, *SHAPES[shape], wipe=wipe, pictures=PICTURES, middle=0, script=script)
        assert ('rush: ' in log) != script, title + ': the scene'
        frames = length(log)
        assert frames == FRAMES if script else frames <= 2, '%s: %d frames' % (title, frames)
        return look(title) if script else stays(title)

    usual = [POOL.submit(run, 'usual-%d' % wipe, PLAYS + 'into.play', wipe=wipe, pictures=0, middle=20, script=0) for wipe in (0, 1)]
    worst = max(POOL.map(one, jobs))
    lengths = [length(job.result()) for job in usual]
    assert lengths == [ORIGINAL] * 2, 'the original\'s takes %s frames' % lengths
    rows = [[OUT / ('fade-%s-1-%d.png' % (title, n)) for n in range(FRAMES + 1)] + [OUT / ('fade-%s-1-battle.png' % title)]
            for title in ('4x3-0', '4x3-1', '16x9-0', '21x9-1')]
    compare.sheet(OUT / 'fade.png', FRAMES + 2, *sum(rows, []))
    compare.sheet(OUT / 'fade4x.png', 3, *[OUT / ('fade-%s-1-%d.png' % (title, n)) for title in ('16x9-4x-0', '16x9-4x-plain-1')
                                           for n in (0, 4, 7)])
    return '%d ways: the field stays, or before a script\'s battle goes black in %d frames instead of %d; within %.1f of 255' % (
        len(jobs), FRAMES, ORIGINAL, worst)


# ===== The same battle =====

def symbols():
    """[(address, name)] of the game's functions and variables"""
    lines = Path('port/names.txt').read_text().partition('\nmodule main\n')[2].partition('\nmodule ')[0].splitlines()
    words = [line.split() for line in lines]
    return sorted((int(word[1], 16), word[-1]) for word in words if word[0] in 'fvaFVA')


def owner(places, at):
    """the name a word of the console's memory belongs to, and how far into it"""
    address = 0x80000000 + at
    found = max(bisect.bisect(places, (address, '~')) - 1, 0)
    return places[found][1], address - places[found][0]


def battle():
    titles = [(way, wipe, again) for wipe in (0, 1) for way in ('usual', 'quick') for again in range(3)]

    def one(job):
        way, wipe, again = job
        title = 'same-%s-%d-%d' % job
        run(title, PLAYS + 'into.play', *([QUICK] if way == 'quick' else []), wipe=wipe, pictures=0, middle=0, script=0)
        dump = OUT / (title + '.ram')
        data = dump.read_bytes()
        dump.unlink()
        return data, read(OUT / (title + '-battle.png'))

    found = dict(zip(titles, POOL.map(one, titles)))
    places = symbols()
    differ = set()
    for wipe in (0, 1):
        same = [found['usual', wipe, again] for again in range(3)]
        quick = [found['quick', wipe, again] for again in range(3)]
        assert same[0][1] == quick[0][1], 'another picture of the battle'
        views = [memoryview(data).cast('I') for data, _ in same + quick]
        for at, word in enumerate(views[0]):
            if any(view[at] != word for view in views):
                usual, others = ({view[at] for view in views[i:i + 3]} for i in (0, 3))
                if len(usual) == len(others) == 1:      # else the system's: another one at each start
                    differ.add(owner(places, at * 4))
    odd = [(name, at) for name, at in differ if name not in CLOCKS and (name, at) != ('gameState', 0)]      # the play time
    assert not odd, 'other words differ: %s' % sorted(odd)[:8]

    fights = [(plan, encounter, hurt) for plan, encounter, hurt in ((1, 1, 0), (2, 60, 1), (3, 150, 2), (4, 240, 0), (5, 330, 1))]

    def fight(job):
        (plan, encounter, hurt), way = job
        title = 'fight-%d-%s' % (plan, 'quick' if way else 'usual')
        log = run(title, 'port/tests/battle/auto.play', *way, card=BEST, slot=0, encounter=encounter, backdrop=encounter % 67,
                  plan=plan, seed=encounter, hurt=hurt, lasting=0, picture=OUT / (title + '.png'))
        return [line.split('] ', 1)[1] for line in log.splitlines() if ' battle: ' in line], read(OUT / (title + '.png'))

    jobs = [(job, way) for job in fights for way in ((), (QUICK,))]
    logs = list(POOL.map(fight, jobs))
    for i, job in enumerate(fights):
        assert logs[2 * i][0] and logs[2 * i] == logs[2 * i + 1], 'the fight %s goes another way' % (job,)
    return 'the memory differs in clocks and the like only (%d words); %d fights as long to the frame, and the same at the end: %s' % (
        len(differ), len(fights), ', '.join(re.sub(r'.*battle: ', '', lines[-1]) for lines, _ in logs[::2]))


def shown(log, name):
    """the values of a line of the script that begins with this one"""
    line = re.search(r'play: %s = .*' % name, log)
    return [int(value) for value in re.findall(r'= *(\d+) \(', line[0])] if line else None


def scene():
    first, last = 0, 215
    wide = SHAPES['16x9-4x']
    # seed, the flags of the battle: the party first, and a surprise (BTLF_*)
    kinds = [('plain', 7, 0, ()), ('strike', STRIKE, 3, ()), ('ambush', AMBUSH, 2, ()), ('wide', 7, 0, wide),
             ('filled', 7, 0, SHAPES['16x10-3x-filled'])]
    text = []

    def one(job):
        (kind, seed, _, options), quick = job
        title = 'scene-%s-%s' % (kind, 'quick' if quick else 'usual')
        log = run(title, PLAYS + 'scene.play', *options, *([QUICK] if quick else []), seed=seed, encounter=60, script=0, held=0,
                  **{'from': first if quick else 120, 'to': last})
        return title, log

    jobs = [(kind, quick) for kind in kinds for quick in (0, 1)]
    done = dict(zip([(kind[0], quick) for kind, quick in jobs], POOL.map(one, jobs)))
    for kind, seed, flags, _ in kinds:
        (usual, usual_log), (quick, quick_log) = done[kind, 0], done[kind, 1]
        there = shown(quick_log, 'stands')
        assert there[2] & 3 == flags, '%s: the flags are %d with seed %d' % (kind, there[2], seed)
        assert there == shown(usual_log, 'stands') and shown(quick_log, 'menu') == shown(usual_log, 'menu'), kind + ': another course'
        assert re.search(r'rush: \d+ vertical', quick_log) and 'rush: ' not in usual_log, kind + ': the scene has been shown'
        light = step = 0
        field = read(OUT / ('%s-%d.png' % (quick, first)))
        assert any(map(any, field)), kind + ': the picture of the field does not stay'
        for n in range(first, last + 1):
            now = read(OUT / ('%s-%d.png' % (quick, n)))
            if not light and now == field:
                continue
            light = light or n
            if n < 120:
                raise AssertionError('%s: another picture than the field\'s already at frame %d' % (kind, n))
            was = read(OUT / ('%s-%d.png' % (usual, n)))
            if now == was:
                step = STEPS
                continue
            assert step < STEPS and n < light + STEPS, '%s: frame %d is another picture than the original\'s' % (kind, n)
            assert len(field) == len(was) == len(now), '%s: frame %d has another size' % (kind, n)
            dots = list(zip(*(b''.join(rows)[::11] for rows in (field, was, now))))
            wrong = {more: max(abs((a * (STEPS - more) + b * more) / STEPS - c) for a, b, c in dots) for more in range(step + 1, STEPS)}
            step = min(wrong, key=wrong.get, default=STEPS)
            assert step < STEPS and wrong[step] <= 1, '%s: frame %d is no mixture of the two' % (kind, n)
        assert there[1] <= light <= there[1] + 4, '%s: everybody stands at frame %d, and they are seen from %d on' % (
            kind, there[1], light)
        text.append('%s seen from frame %d on' % (kind, light))
    compare.sheet(OUT / 'scene.png', 6, *[OUT / ('scene-%s-quick-%d.png' % (kind, n)) for kind in ('plain', 'strike', 'ambush')
                                          for n in (100, 142, 145, 150, 160, last)])

    log = run('scene-script', PLAYS + 'scene.play', QUICK, seed=7, encounter=60, script=1, held=0, **{'from': 60, 'to': 60})
    assert 'rush: ' not in log and any(map(any, read(OUT / 'scene-script-60.png'))), 'the scene of a script\'s battle is not shown'
    chosen = [read(OUT / ('%s-chosen.png' % (run(title, PLAYS + 'scene.play', QUICK, seed=7, encounter=60, script=0, held=held,
                                                 **{'from': last, 'to': last}) and title)))
              for held, title in enumerate(('scene-free', 'scene-held'))]
    assert chosen[0] == chosen[1], 'the buttons held on the field have chosen something'

    dark = []
    for title, options in ('clock', ()), ('clock-wide', SHAPES['16x9-4x']):
        log = run('scene-' + title, PLAYS + 'scene.play', QUICK, *options, seed=7, encounter=60, script=0, held=0, fast=False,
                  **{'from': last, 'to': last})
        blanks, took = map(int, re.search(r'rush: (\d+) vertical blanks in (\d+) ms', log).groups())
        assert took < 1000, '%s: the field stays for %d ms' % (title, took)
        dark.append('%d blanks in %d ms' % (blanks, took))
    return '%s; the field stays for %s (4 x at 16:9), menu %d blanks after the wipe in the game\'s time' % (
        ', '.join(text), ' and '.join(dark), shown(done['plain', 1][1], 'menu')[0])


def light():
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy')
    took = []
    for forward in (0, 1):                          # one by one: they go by the clock
        log = run('light-%d' % forward, PLAYS + 'light.play', '--window', QUICK, '--fast-forward=4', '--forward-switch', '--aspect=16:10',
                  '--resolution=3', fast=False, env=env, forward=forward)
        steps = int(re.search(r'light again, (\d+) steps before it in the window, (\d+) ms', log)[1])
        took.append(int(re.search(r'steps before it in the window, (\d+) ms', log)[1]))
        assert steps == 7, 'fast forward %d: %d steps' % (forward, steps)
        assert 100 < took[-1] < 200, 'fast forward %d: %d ms' % (forward, took[-1])
        speeds = re.findall(r' speed: (\d+) x', log)
        assert speeds == (['4', '100', '1', '4'] if forward else ['100', '1']), 'the speeds: %s' % speeds
    return '7 steps in %d ms, with fast forward in %d ms' % tuple(took)


def groups():
    def one(encounter):
        found = []
        for quick in (0, 1):
            title = 'group-%d-%d' % (encounter, quick)
            log = run(title, PLAYS + 'scene.play', *([QUICK] if quick else []), seed=encounter + 1, encounter=encounter, script=0,
                      held=0, **{'from': 215, 'to': 215})
            assert ('rush: ' in log) == bool(quick), title + ': the scene'
            found.append((shown(log, 'stands'), shown(log, 'menu'), read(OUT / (title + '-215.png'))))
            for path in OUT.glob(title + '*'):
                path.unlink()
        assert found[0][0] and found[0] == found[1], 'group %d: another battle, %s and %s' % (encounter, found[0][:2], found[1][:2])

    numbers = range(0, 420, 1 if '--all' in sys.argv else 10)
    list(POOL.map(one, numbers))
    return '%d of them stand there as in the original, at the same frame' % len(numbers)


def change():
    row = settings.line_of('battle')
    text = []
    for title, on, at, options, frames in ('change-on', 1, 10, (), ORIGINAL), ('change-off', 0, 2, (QUICK,), FRAMES):
        log = run(title, PLAYS + 'change.play', *options, at=at, row=row, on=on, script=int(not on))
        assert 'settings: battle is %d now' % on in log, title + ': the setting has not changed'
        stands = int(re.search(r'\[ *(\d+)\] sys  settings: the game goes on', log)[1]) - \
            int(re.search(r'\[ *(\d+)\] sys  settings: the menu opens', log)[1])
        now = length(log) - stands
        assert abs(now - frames) <= 1, '%s: %d frames without the menu' % (title, now)
        text.append('%d' % now)
    return 'changed on the way, the wipes take %s frames' % ' and '.join(text)


# ===== The items =====

def numbers(log):
    """the last list a script shows: item and count of the first two places, then the HP of the party"""
    return [int(value) for value in re.findall(r'= *(\d+) \(', re.findall(r'port play: .*= *\d+ \(.*', log)[-1])]


def both(title, play, slot=0, **names):
    """a play without the fix and with it"""
    logs = POOL.map(lambda pair: run(title + pair[0], PLAYS + play, *pair[1], card=BEST, slot=slot, **names),
                    (('-off', ()), ('-on', (FIX,))))
    return [numbers(log) for log in logs]


def expect(title, found, off, on):
    for name, one, other in ('off', found[0], off), ('on', found[1], on):
        assert one[:4] == other, '%s with the fix %s: the list is %s, not %s' % (title, name, one[:4], other)
    assert found[0][4:] == found[1][4:], '%s: other HP with the fix, %s and %s' % (title, found[0][4:], found[1][4:])


HEAL, POTION, MEGA = 0, 1, 2                        # itemNames


def trick():
    expect('trick', both('trick', 'trick.play', berries=5, swap=1), [MEGA, 255, HEAL, 5], [MEGA, 1, HEAL, 3])
    names = ['trick-%s-%d.png' % (way, n) for way in ('off', 'on') for n in (1, 2, 3)]
    compare.sheet(OUT / 'items.png', 3, *[OUT / name for name in names])
    return 'one Mega Berry becomes 255; with the fix it stays one, and two of five Heal Berries are gone'


def last():
    expect('refused', both('refused', 'trick.play', berries=1, swap=0), *[[HEAL, 0, MEGA, 1]] * 2)
    for way in 'off', 'on':
        assert (OUT / ('refused-%s-refused.png' % way)).exists(), 'the menu gave the last one away twice'
    expect('last', both('last', 'orders.play', kind=0, seed=5), [HEAL, 255, MEGA, 1], [HEAL, 0, MEGA, 1])
    expect('auto', both('auto', 'auto.play'), [HEAL, 255, MEGA, 1], [HEAL, 0, MEGA, 1])
    return 'refused by the menu; used twice all the same: 255 without the fix, 0 with it, and the same HP'


def mystic():
    expect('mystic', both('mystic', 'orders.play', kind=1, seed=5), [MEGA, 255, HEAL, 5], [MEGA, 1, HEAL, 3])
    return '255 without the fix, right with it'


def steal():
    expect('steal', both('steal', 'orders.play', kind=2, seed=5), [POTION, 255, MEGA, 3], [POTION, 0, MEGA, 2])
    return '255 without the fix, right with it'


# ===== As it was =====

def others(views, half, places):
    """the words that differ between memories of two programs, the first half of them of the one: (all, those that are the same in each program).
    Places of the program itself are others at each start and in each program: jumps where a function of the libraries begins, its own code,
    on the stack, that stack, and its memory (from 0x400000 on)"""
    differ = [at for at, word in enumerate(views[0]) if any(view[at] != word for view in views)]
    steady = [at for at in differ if len({view[at] for view in views[:half]}) == 1 and len({view[at] for view in views[half:]}) == 1]
    steady = [at for at in steady if at * 4 >= CODE_END or owner(places, at * 4)[1]]
    return differ, [at for at in steady if not all(0x400000 < view[at] & 0xFFFFFF < 0x600000 or 0x400000 < view[at] < 0x4000000
                                                   or (view[at] & 0xFF == 0xB8 and 0x400000 < view[at] >> 8 < 0x600000)
                                                   for view in views)]              # B8: the first byte of such a jump


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    text, places = [], symbols()
    for scene in 'wipe', 'battle', 'menus':
        moments = SCENES[scene][2]

        def one(job):
            program, number = job
            title = 'before-%s-%s-%d' % (scene, 'new' if program == PROGRAM else 'old', number)
            files = [OUT / ('%s-%d%s' % (title, frame, end)) for end in ('.dump', '.vram.png') for frame in moments]
            half = len(moments)
            play, card = SCENES[scene][0].replace('$', str(OUT / title)), OUT / (title + '.mcd')
            shutil.copy(SCENES[scene][1], card)
            done = subprocess.run(['timeout', '100', program, '--headless', '--fast', '--log=sys,cd', '--card2=none', '--skip-intro',
                                   '--card1=%s' % card, '--play=' + play,
                                   '--dump=' + ','.join('%d:%s' % pair for pair in zip(moments, files[:half])),
                                   '--shot-vram=' + ','.join('%d:%s' % pair for pair in zip(moments, files[half:]))],
                                  stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            log = done.stdout.decode('latin1')
            assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, log[-200:])
            data = [path.read_bytes() for path in files]
            for path in [*files, card]:
                path.unlink()
            (OUT / (title + '.ram')).unlink(missing_ok=True)
            return data, [re.sub(r'0x[0-9a-fA-F]{5,}', '', line) for line in log.splitlines()
                          if not re.search('resolution: |rows: |drawing: |picture[: ]|memory |port battle: |disc/', line)]

        runs = list(POOL.map(one, [(program, number) for number in range(4) for program in (old, PROGRAM)]))
        olds, news = runs[0::2], runs[1::2]
        assert all(log == olds[0][1] for _, log in runs), scene + ': another log'
        count = 0
        for i in range(2 * len(moments)):
            if i >= len(moments):
                assert all(data[i] == olds[0][0][i] for data, _ in runs), scene + ': another video memory'
                continue
            views = [memoryview(data[i]).cast('I') for data, _ in olds + news]
            differ, steady = others(views, 4, places)
            assert not steady, '%s: %d words differ: %s' % (scene, len(steady), ', '.join(
                '0x%X %s, 0x%X and 0x%X' % (at * 4, owner(places, at * 4)[0], views[0][at], views[-1][at]) for at in steady[:4]))
            count = max(count, len(differ))
        text.append('%s (%d words of the memory are others at each start)' % (scene, count))
    return 'the same: ' + ', '.join(text)


def main():
    names = [name for name in sys.argv[1:] if name != '--all']
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = OUT
    failed = done = 0
    for check in fade, battle, scene, light, groups, change, trick, last, mystic, steal, before:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-8sok: %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            print('%-8sFAILS: %s' % (check.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
