#!/usr/bin/env python3
"""battlespeed.py -- the option "Battle Speed": battles at two, three or four times their speed, menus and messages as ever; five minutes with JOBS=6

    port/pk port/tests/battlespeed.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else four).

    course      battles of battles.py, each at 1, 2, 3 and 4 x: the console's memory at two moments and at the end, its video memory, every step of
                every unit and the length are the same, but for the sound driver's lists of what sounds. ALL=1: every tenth of them
    before      only with BEFORE=FILE, the program as it was before this option: at 1 x memory, video memory and log are the same as there
    button      a stick when it is let go alone, a key at the press; both sticks open the port's menu and change nothing; not on the field, not
                in the port's menu, not when it was held already. The setting changes with it, and the file: the next start has it
    given       a button of the game's is the game's on the field and not in a battle; the only one of an action stays that. L3 of fast
                forward or of the map in an older settings.txt is theirs, and in "Controller Config." then too
    rows        its row in "Controller Config.": a button is taken from another row and given back, and the file has it; and it works
    signs       the sign at 4:3, 16:10 and 21:9, at 1 and 4 x: there in a battle at 2, 3 and 4 x, in the menus too, under a window not, for a moment
                after the change to 1 x, and never on the field; fast forward's in its place; nothing else differs from the picture at 1 x
    forward     beside fast forward the faster one counts
    sixty       with "60 fps": pictures between only where the pace is the usual one
    states      a save state from the middle of a turn at 2 x, taken up at 3 x: the turn ends as without all that
    older       only with BEFORE=FILE: a save state of that program, made in "Controller Config.", is taken up

By the real clock, one after the other:

    pace        in a window: menus, messages that tell something and the field at 30 of the game's pictures a second, the rest at 60 and 90;
                at 2 x each vertical blank has a picture of its own
    pad         a controller's stick and a key of the keyboard

What it writes goes to build/port/battlespeed/ (never into git); sheet.png has the pictures.
"""
import itertools
import os
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import battles                                      # noqa: E402
import compare                                      # noqa: E402
import deck                                         # noqa: E402
import forward                                      # noqa: E402
import quickbattle                                  # noqa: E402
from deck import PROGRAM                            # noqa: E402
from resolution import BEST, read                   # noqa: E402

OUT = Path('build/port/battlespeed')
PLAYS = 'port/tests/battlespeed/'
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 4)))
SPEEDS = 1, 2, 3, 4
# one of each kind, and the ones that wait for something: windows, messages, a death, a level, an Auto Battle, an event of the map's script
COURSES = ('attack_0', 'arm_3', 'draw_05', 'spell_26', 'item_004', 'mystic_175', 'force_protector', 'force_accelerator', 'guardian_02',
           'high_05', 'skill_017', 'skill_120', 'state_08', 'auto_1_060_1', 'auto_3_240_2', 'encounter_000', 'encounter_150', 'encounter_216',
           'encounter_390', 'event_055', 'scene_menu', 'scene_flee', 'scene_answers', 'scene_level', 'scene_lost', 'scene_revive')

# the entries of the battle's effects (btlEffects: 32 records of 0x40C bytes with 16 entries each): an effect copies one from the stack with
# only the members set that it uses, and the others get what the last function left there. That may be another one at another speed: the voice
# from the disc sounds as long as ever, so the game has to end it, or not. What an effect does use shows in the log and the video memory
UNSET = {0x8016B578 + record * 0x40C + 8 + at for record in range(32) for at in range(0, 0x400, 4)}


def run(title, play, *options, card=BEST, slot=0, limit=100, program=PROGRAM, log='sys', **names):
    """without a window; gives the log"""
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    names = dict(names, slot=slot, name=OUT / title)
    done = subprocess.run(['timeout', str(limit), program, '--headless', '--fast', '--skip-intro', '--log=' + log, '--card2=none',
                           '--card1=%s' % copy, '--play=%s,%s' % (play, ','.join('%s=%s' % pair for pair in names.items())), *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


# ===== The same battle =====

def look(title, battle, moments, *options, program=PROGRAM):
    """a battle of battles.py: (its memory at these frames, its video memory, its log without what a speed says, its log), as forward.look. Without
    the disc's commands: a voice from the disc lasts as long as it does, and so the game may have to end it before it reads its next file"""
    _, _, script, given, (card, slot) = battle
    memory, video = ([OUT / ('%s-%d%s' % (title, frame, end)) for frame in moments] for end in ('.dump', '.vram.png'))
    more = ['--dump=' + ','.join('%d:%s' % pair for pair in zip(moments, memory)),
            '--shot-vram=' + ','.join('%d:%s' % pair for pair in zip(moments, video))] if moments else []
    log = run(title, 'port/tests/battle/%s.play' % script, *more, *options, card=battles.CARDS / (card + '.mcd'), program=program,
              picture=OUT / title, **{name: value for name, value in given.items() if name != 'slot'}, slot=slot)
    found = [[path.read_bytes() for path in paths] for paths in (memory, video)]
    for path in *memory, *video, *OUT.glob(title + '.*png'), OUT / title:
        path.unlink(missing_ok=True)
    lines = [re.sub(r'0x[0-9a-f]{5,}', '', line).replace(title, '') for line in log.splitlines()
             if not re.search('speed: |drawing: |picture[: ]|memory |disc/|settings: |rows: |resolution: ', line)]
    return found[0], found[1], lines, log


def length_of(title, battle):
    return int(re.search(r'end after (\d+)', look(title, battle, ())[3])[1])


def course_of(battle, usual, others):
    """usual, others: the options of the runs that have to be the same; how many of the frames in the others went at which speed"""
    title = 'course-' + battle[0]
    length = length_of(title, battle)
    moments = length // 2, length * 3 // 4, length - 2

    number = itertools.count()

    def more():
        # (the name of a run may be left on the stack: it must not tell the kind, nor by its length)
        return [[look('%s-%02d' % (title, next(number)), battle, moments, *options) for options in runs]
                for runs in (usual, others)]

    found = more()
    for _ in range(3):
        try:
            forward.compare_scene(battle[0], *found, UNSET)
            break
        except AssertionError as error:
            if 'other words differ' not in str(error):
                raise
            # places of this program's (forward.compare_scene) that were the same in all runs of a kind by chance
            found = [one + two for one, two in zip(found, more())]
    else:
        forward.compare_scene(battle[0], *found, UNSET)
    return [frames_of(one[3]) for one in found[1]]


def frames_of(log):
    """{speed: frames of a run that went at it}"""
    changes = [(1, 1)] + [(int(at), int(speed)) for at, speed in re.findall(r'\[ *(\d+)\] sys +speed: (\d) x', log)]
    changes.append((int(re.search(r'end after (\d+)', log)[1]), 1))
    found = {}
    for (at, speed), (end, _) in zip(changes, changes[1:]):
        found[speed] = found.get(speed, 0) + end - at
    return found


def courses():
    known = battles.actions() + battles.scenes()
    if os.environ.get('ALL'):
        return known[::10]
    chosen = [battle for battle in known if battle[0] in COURSES]
    assert len(chosen) == len(COURSES), 'not all of these battles are there'
    return chosen


def course():
    usual = [()] * 3
    others = [('--battle-speed=%d' % speed,) for speed in (2, 3, 4, 4)]
    found = list(POOL.map(lambda battle: course_of(battle, usual, others), courses()))
    faster = [sum(speeds.get(by, 0) for one in found for speeds in one[i:i + 1]) for i, by in ((0, 2), (1, 3), (2, 4))]
    frames = sum(sum(one[0].values()) for one in found)
    assert len(set(faster)) == 1 and faster[0] > frames / 3, 'faster: %s of %d frames' % (faster, frames)
    return '%d battles the same at 1, 2, 3 and 4 x, %d of %d frames faster' % (len(found), faster[0], frames)


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    text = quickbattle.before()
    chosen, places = courses()[::3], quickbattle.symbols()

    def one(battle):
        """in both programs"""
        title = 'before-' + battle[0]
        moments = [length_of(title, battle) - 2]
        found = [look('%s-%d' % (title, i), battle, moments, program=(old, PROGRAM)[i % 2]) for i in range(8)]
        assert all(other[1:3] == found[0][1:3] for other in found), battle[0] + ': another log or video memory'
        _, steady = quickbattle.others([memoryview(other[0][0]).cast('I') for other in found[::2] + found[1::2]], 4, places)
        assert not steady, '%s: %d words differ: %s' % (battle[0], len(steady), [hex(at * 4) for at in steady[:4]])

    list(POOL.map(one, chosen))
    return '%s; and %d battles' % (text, len(chosen))


# ===== The button =====

def changes(log):
    """[(what the script had said last, the speed it changed to)]"""
    found, part = [], None
    for said, speed in re.findall(r'port play: (.*)|battle speed: (\d) x', log):
        part = said or part
        if speed:
            found.append((part, int(speed)))
    return found


def lines(path):
    """a settings file without its remarks"""
    return [re.sub(' *#.*', '', line) for line in path.read_text().splitlines() if not line.startswith('#')]


def button():
    file = OUT / 'button.txt'
    file.unlink(missing_ok=True)
    log = run('button', PLAYS + 'button.play', '--settings=%s' % file, '--quick-battle', '--fast-forward=off')
    assert changes(log) == [('let go', 2), ('key', 3), ('around', 4), ('around', 1), ('around', 2)], 'the changes: %s' % changes(log)
    assert log.count('settings: the menu opens') in (0, 2) and log.count('the game goes on') == 2, 'the menu: %d' % log.count('the game goes on')
    assert lines(file) == ['battlespeed = 2'], 'the file: %s' % lines(file)
    faster = frames_of(log)
    assert faster.get(2, 0) > 100 and 3 not in faster, 'the frames: %s' % faster
    log = run('button-again', PLAYS + 'pace.play', '--settings=%s' % file, encounter=40, item=3)
    assert frames_of(log).get(2, 0) > 100 and 'battle speed: ' not in log, 'the next start does not have it'
    # fast forward has the same button
    log = run('button-forward', PLAYS + 'button.play', '--battle-speed=2', '--fast-forward=2')
    assert changes(log) == [('let go', 3), ('key', 4), ('around', 1), ('around', 2), ('around', 3)], 'beside fast forward: %s' % changes(log)
    return 'the stick when it is let go, the key at once, both sticks open the menu; and it stays for the next start'


def given():
    def one(job):
        name, options, bit, taken = job
        run('given-' + name, PLAYS + 'given.play', *options, bit=bit, taken=taken)

    r2, square = 0x2, 0x80                              # square is the only one of "Tools"
    list(POOL.map(one, (('r2', ('--battle-speed-button=r2',), r2, 1), ('square', ('--battle-speed-button=square',), square, 0), ('none', (), r2, 0))))
    file = OUT / 'given.txt'
    for number, (words, want) in enumerate((
            ('forward = 2\nforwardhold = r2', [('let go', 2), ('key', 3), ('around', 4), ('around', 1), ('around', 2)]),
            ('mapbutton = r3', [('key', 2)]))):
        file.write_text(words + '\n')
        log = run('given-%d' % number, PLAYS + 'button.play', '--settings=%s' % file)
        assert changes(log) == want, '%s: %s' % (words.replace('\n', ', '), changes(log))
    return 'the game gets its own on the field, not in a battle; what is the map\'s stays that'


def rows():
    file = OUT / 'rows.txt'
    file.write_text('forward = 2\n')
    log = run('rows', PLAYS + 'rows.play', '--settings=%s' % file)
    want = ['forward = 2', 'battlespeedbutton = back2', 'battlespeedbutton2 = f', 'fastforwardbutton2 = f', 'battlespeed = 3']
    assert sorted(lines(file)) == sorted(want), 'the file: %s' % lines(file)
    assert changes(log) == [('back2', 2), ('f', 3)], 'the changes: %s' % changes(log)
    return 'the same buttons as fast forward, and kept in the file'


# ===== The sign =====

SHAPES = {'4x3': (), '16x10': ('--aspect=16:10',), '16x10-3x': ('--aspect=16:10', '--resolution=3', '--fill-strips'),
          '21x9-4x': ('--aspect=screen', '--screen=3440x1440', '--resolution=4')}
BATTLE = 'menu', 'turn'


def box_of(one, other):
    """what differs between two pictures: (from x, to x, from y, to y), or None"""
    places = [(x // 3, y) for y, (a, b) in enumerate(zip(one, other)) if a != b for x, (c, d) in enumerate(zip(a, b)) if c != d]
    return tuple(f(place[i] for place in places) for i in (0, 1) for f in (min, max)) if places else None


def signs():
    def one(job):
        shape, speed = job
        run('signs%d-%s' % (speed, shape), PLAYS + 'signs.play', '--battle-speed=%d' % speed, '--fast-forward=2', *SHAPES[shape],
            usual=int(speed == 1), down=(5 - speed) % 4, up=speed - 1)

    jobs = [(shape, speed) for shape in SHAPES for speed in SPEEDS]
    list(POOL.map(one, jobs))
    for shape, speed in jobs:
        if speed == 1:
            continue
        for name in 'field', 'menu', 'covered', 'changed', 'later', 'turn', 'after':
            other = OUT / ('signs1-%s-%s.png' % (shape, 'menu' if name in ('changed', 'later') else name))
            rows, plain = read(OUT / ('signs%d-%s-%s.png' % (speed, shape, name))), read(other)
            if name in ('changed', 'later'):                        # (the ring's cursor moves meanwhile: only the corner counts)
                high, wide = len(rows) * 18 // 232, len(rows[0]) // 3
                rows, plain = ([row[-high * 4 * 3:] for row in one[:high]] for one in (rows, plain))
            box = box_of(rows, plain)
            where = '%s, %d x, %s' % (shape, speed, name)
            if name not in (*BATTLE, 'changed'):
                assert not box, '%s: there is a sign: %s' % (where, box)
                continue
            assert box, where + ': no sign'
            by, width = int(shape[-2]) if shape.endswith('x') else 1, len(rows[0]) // 3
            assert width - 20 * by <= box[0] and box[1] < width - 5 * by and 5 * by <= box[2] and box[3] < 18 * by, (
                '%s: more than the sign differs: %s of %d' % (where, box, width))
    compare.sheet(OUT / 'sheet.png', 5, *[OUT / ('signs%d-%s-%s.png' % (speed, shape, name)) for shape, speed, name in (
        *(('4x3', speed, name) for name in ('menu', 'turn') for speed in SPEEDS), ('4x3', 2, 'covered'), ('4x3', 2, 'changed'),
        *(('16x10', speed, name) for name in ('menu', 'turn') for speed in SPEEDS), ('16x10', 2, 'covered'), ('16x10', 2, 'after'))])
    return 'at %s: in a battle and its menus, not under a window, nothing else differs' % ', '.join(SHAPES)


# ===== Beside others =====

def fight(title, *options):
    return run(title, PLAYS + 'pace.play', *options, encounter=40, item=3)


def beside_forward():
    def one(job):
        shared, by = job
        log = run('forward-%d-%d' % job, PLAYS + 'forward.play', '--fast-forward=%d' % by, '--fast-forward-button=r3', '--battle-speed=2',
                  *([] if shared else ['--battle-speed-button=none']))
        speed, part, found = 1, None, {}
        for said, change in re.findall(r'port play: (.*)|sys +speed: (\d) x', log):
            part = said or part
            speed = int(change or speed)
            found.setdefault(part, []).append(speed)
        own = 3 if shared else 2
        assert found['on'][0] == by and found['fight'][0] == 1 and set(found['fight'][:-1]) <= {1, own}, '%s: %s' % (job, found)
        assert own in found['fight'] and found['again'][0] == by and found['off'] == [1], '%s: %s' % (job, found)

    list(POOL.map(one, itertools.product((0, 1), (3, 4))))
    return 'it rests in a battle and is on again afterwards; both may have the same button'


beside_forward.__name__ = 'forward'


def sixty():
    log = run('sixty', PLAYS + 'pace.play', '--battle-speed=2', '--sixty', log='sys,dots', encounter=40, item=3)
    speed, found = 1, {1: 0, 2: 0}
    for change, _ in re.findall(r'speed: (\d) x|(the one between)', log):
        speed = int(change or speed)
        found[speed] += not change
    # the picture between two is of the frame before: one may still come at the change
    assert found[1] > 50 and found[2] <= log.count('speed: 2 x'), 'pictures between: %s' % found
    return '%d pictures between at the usual pace, none at 2 x' % found[1]


def states():
    def one(job):
        speed, late, _ = job
        title = 'states-%d-%d-%d' % job
        run(title, PLAYS + 'state.play', '--battle-speed=%d' % speed, late=late)
        data = (OUT / (title + '.dump')).read_bytes()
        (OUT / (title + '.dump')).unlink()
        return [data], [], [], 'end after 0'

    found = list(POOL.map(one, [(1, 0, 0), (1, 0, 1), (1, 0, 2), (2, 1, 0), (2, 1, 1), (1, 1, 0), (3, 0, 0), (4, 1, 0)]))
    forward.compare_scene('the turn', found[:3], found[3:])
    return 'kept at 1, 2, 3 and 4 x and taken up at another one: the same turn'


def older():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    folder = OUT / 'older'
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    options = '--states=%s' % folder, '--settings=%s' % (folder / 'settings.txt')
    (folder / 'settings.txt').write_text('mapbutton = r2\n')
    run('older-keep', PLAYS + 'older.play', *options, take=0, program=old)
    run('older-take', PLAYS + 'older.play', *options, take=1)
    want = ['mapbutton = r2', 'mapbutton2 = back1']
    assert sorted(lines(folder / 'settings.txt')) == sorted(want), 'the file: %s' % lines(folder / 'settings.txt')
    return 'taken up: the map has its buttons in the row below the new one'


# ===== By the real clock =====

def pace():
    text = []
    for speed in SPEEDS:
        title = 'pace-%d' % speed
        card = OUT / (title + '.mcd')
        shutil.copy(BEST, card)
        game = deck.Game(title, '--log=win', '--battle-speed=%d' % speed, '--quick-battle', play=PLAYS + 'pace.play,slot=0,encounter=40,item=3',
                         card=card, hz=60, draw='none')
        try:
            game.program.wait(120)
            time.sleep(0.2)
        finally:
            game.stop()
        game.save()
        parts, now, part, last, steps = {}, 1, None, None, {}
        for when, line in list(game.lines):
            frame = re.match(r'\[ *(\d+)\]', line)
            said = re.search(r'port play: (\w+)$', line)
            change = re.search(r'sys +speed: (\d) x', line)
            seen = re.search(r'blank (\d+) shown at', line)
            part = said[1] if said else part
            if change or said:
                now, last = int(change[1]) if change else now, None
                begin = (int(frame[1]), when)
            elif seen and part and now < 9:
                if last is not None:
                    steps.setdefault(now, []).append(int(seen[1]) - last)
                last = int(seen[1])
            if frame and part and when - begin[1] > 0.4:
                parts[(part, begin)] = now, (int(frame[1]) - begin[0]) / (when - begin[1])
        rates = {}
        for (part, _), (by, rate) in parts.items():
            if part != 'field':
                rates.setdefault(by, []).append(rate)
                assert abs(rate / 30 / by - 1) < 0.12, '%d x, %s: %.1f pictures a second where it goes at %d x' % (speed, part, rate, by)
        assert set(rates) == {1, speed}, '%d x: it goes at %s' % (speed, sorted(rates))
        if speed == 2:
            uneven = sum(step != 1 for step in steps[2]) / len(steps[2])
            assert uneven < 0.03, '2 x: %.0f%% of the steps are not one vertical blank' % (100 * uneven)
        text.append('%d x: %s' % (speed, ', '.join('%.1f' % (sum(one) / len(one)) for _, one in sorted(rates.items()))))
    return 'the game\'s pictures a second, in menus and messages and in the rest: ' + '; '.join(text)


def pad():
    game = forward.beat('pad', '--battle-speed=1', fight=1)
    try:
        for line, want in (('button 7 1', 0), ('button 7 0', 2), ('button 7 1', 0), ('button 7 0', 3), ('button 7 1', 0), ('button 7 0', 4),
                           ('button 7 1', 0), ('button 7 0', 1)):
            begin = game.tell(line)
            time.sleep(0.15)
            found = [int(re.search(r'battle speed: (\d)', text)[1]) for when, text in list(game.lines) if when >= begin and 'battle speed: ' in text]
            assert found == ([want] if want else []), '%s: %s' % (line, found)
        game.end()
    finally:
        game.stop()
    return 'the left stick of a controller goes 2, 3, 4, 1'


CHECKS = course, before, button, given, rows, signs, beside_forward, sixty, states, older, pace, pad


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    quickbattle.OUT.mkdir(parents=True, exist_ok=True)
    forward.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
    failed = done = 0
    for check in CHECKS:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-12sok: %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            print('%-12sFAILS: %s' % (check.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
