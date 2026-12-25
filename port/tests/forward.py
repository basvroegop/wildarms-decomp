#!/usr/bin/env python3
"""forward.py -- fast forward: the game faster, the music as it was; some minutes, for much of it goes by the real clock

    port/pk port/tests/forward.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    clock       port/tests/forward/clock_test.c, without the game: 200 days of blanks at 1 to 4 x, late frames and menus
    same_...    a scene at 4 x from beginning to end, and at 1 x: the console's memory at the same frames, its video memory, the calls of
                the libraries and the length are the same, but for the sound driver's lists of what sounds. Also by the real clock
    off         with the option off its buttons do nothing at all: memory, video memory, log and sound are the same
    music       a tune with fast forward on and off all the time: sample for sample the same as without (--fast), and by the real clock
                the same notes at the same distances, without a gap
    title       film, title with its music, demonstration, film, with the button held from the start: nothing goes faster
    ending      the same for the story's end
    trigger     R2 is the game's while fast forward is off or has another button, and with the other five on the way to the title
    rows        its rows in "Controller Config.": buttons the game does not know, one of the game's taken from another action, both
                sticks, what goes into the settings file; and with that file it works. Left with circle nothing changes. A button that
                is the only one of an action in the save stays the game's
    before      only with BEFORE=FILE, the program as it was before this option: with it off all is the same (as quickbattle.py's)
    pictures    the sign in the field, in a menu, in a battle, at every shape and resolution; none in video memory, over the settings
                or afterwards

By the real clock, one after the other:

    rates       vertical blanks in a second at 2, 3 and 4 x, in the field and in a battle; the pictures the window gets
    letgo       the first frames after the button is let go, and after 40 seconds of it: no jump, no freeze, no burst
    buttons     a controller: held, switched, the buttons of its rows; both sticks open the menu and nothing else
    menu        the settings menu in the middle of it: the game stands still, and goes on as it was
    sleep       stopped for some seconds in the middle of it
    slow        a machine that cannot draw that fast: as fast as it goes, and the music whole
    film        a film and the title by the real clock with the button held

These need a desktop, which the image wildarms-test has (port/tests/deck.py):

    desk_keys   the keyboard: each of the three keys, alone and beside a controller; Alt+Tab
    desk_focus  another window takes the keyboard: held or switched on, it ends

What it writes goes to build/port/forward/ (never into git); signs.png and signs4x.png have the pictures.
"""
import math
import os
import re
import shutil
import signal
import subprocess
import sys
import time
from array import array
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import deck                                         # noqa: E402
import quickbattle                                  # noqa: E402
import resolution                                   # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402
from resolution import FIELD, SCENES, read          # noqa: E402

OUT = Path('build/port/forward')
PLAYS = 'port/tests/forward/'
POOL = ThreadPoolExecutor(8)
HELD = '--press=1:tab*10000000'
BLANKS = 60000 / 1001
RATE = 44100
SLOW = int(os.environ.get('SLOW', 4))                # so many times as long as it takes here
# The sound driver's lists: which effect sounds on which of the chip's voices, and for how many blanks yet. They hang on the
# voices that the music leaves free, and that goes by the sound's own clock.
# And sndTracks, what of the disc's sound plays: a track lasts as long as it does, so more frames.
VOICES = {'voiceSlots', 'voiceSfx', 'voiceFrames', 'sndTracks'}
TRACKS = 0x12CBA8


def run(title, *options, program=PROGRAM, card=CARD, limit=100, log='sys', env=None, clock=('--fast',)):
    """without a window; gives the log"""
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', str(limit), program, '--headless', *clock, '--log=' + log, '--card2=none', '--card1=%s' % copy,
                           *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=dict(os.environ, **(env or {})))
    copy.unlink()
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(
        re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


def samples(path):
    data = array('h')
    data.frombytes(path.read_bytes()[44:])
    return data


# ===== Without the real clock =====

def clock():
    program = '/tmp/clock_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O2', '-fwrapv', '-Wall', '-Iport/sys', '-o', program,
                    PLAYS + 'clock_test.c'], check=True)
    done = subprocess.run([program], stdout=subprocess.PIPE)
    text = done.stdout.decode().strip()
    assert done.returncode == 0, text
    return text


def look(title, scene, *options, clock=('--fast',)):
    """a scene of resolution.py: (its memory at some frames and at the end, its video memory, its log)"""
    play, card, moments, *more = SCENES[scene]
    base = OUT / title
    memory = [OUT / ('%s-%d.dump' % (title, frame)) for frame in moments]
    video = [OUT / ('%s-%d.vram.png' % (title, frame)) for frame in moments]
    log = run(title, *(more or ['--skip-intro']), '--play=' + play.replace('$title', title).replace('$', str(base)),
              '--dump=' + ','.join('%d:%s' % pair for pair in zip(moments, memory)),
              '--shot-vram=' + ','.join('%d:%s' % pair for pair in zip(moments, video)), *options, card=card, log='sys,cd', clock=clock)
    memory += [path for path in [OUT / (title + '.ram')] if path.exists()]
    found = [path.read_bytes() for path in memory], [path.read_bytes() for path in video]
    for path in *memory, *video, *OUT.glob(title + '-turn*'), *OUT.glob(title + '*.png'):
        path.unlink(missing_ok=True)
    lines = [re.sub(r'0x[0-9a-f]{5,}', '', line) for line in log.splitlines()
             if not re.search('speed: |drawing: |picture[: ]|memory |port battle: |disc/|settings: ', line)]
    return found[0], found[1], lines, log


def compare_scene(title, usual, fast, unset=()):
    """usual, fast: some looks each. Words that differ between two of the same kind are places of this program's, which the system
    puts somewhere else at each start (resolution.py). unset: addresses of words that nobody sets before they are kept"""
    places = quickbattle.symbols()
    for other in fast:
        assert other[2] == usual[0][2], '%s: another log: %s' % (title, [pair for pair in zip(usual[0][2], other[2])
                                                                          if pair[0] != pair[1]][:1])
        assert other[1] == usual[0][1], title + ': another video memory'
    differ, words = {}, 0
    for i in range(len(usual[0][0])):
        views = [memoryview(one[0][i]).cast('I') for one in usual + fast]
        for at, word in enumerate(views[0]):
            if any(view[at] != word for view in views):
                kinds = [{view[at] for view in part} for part in (views[:len(usual)], views[len(usual):])]
                if len(kinds[0]) > 1 or len(kinds[1]) > 1 or 0x80000000 + at * 4 in unset:
                    continue
                name = quickbattle.owner(places, at * 4)[0]
                name = 'sndTracks' if 0 <= at * 4 - TRACKS < 0x28 else name
                differ[name] = differ.get(name, 0) + 1
                words += 1
    odd = {name: count for name, count in differ.items() if name not in VOICES}
    assert not odd, '%s: other words differ: %s' % (title, odd)
    return '%s (%d frames%s)' % (title, int(re.search(r'end after (\d+)', usual[0][3])[1]),
                                 '; but %d words of the sound driver' % words if words else '')


def same(scenes):
    """four runs of a kind each: words that hold the same address of this program's by chance would look like a difference"""
    def one(job):
        scene, fast, number = job
        found = look('same_%s-%d-%d' % job, scene, *(['--fast-forward=4', HELD] if fast else []))
        assert ('speed: 4 x' in found[3]) == bool(fast), scene + ': not faster'
        return found

    jobs = [(scene, fast, number) for scene in scenes for fast in (0, 1) for number in range(4)]
    found = list(POOL.map(one, jobs))
    return 'the same: ' + ', '.join(compare_scene(scene, found[i * 8:i * 8 + 4], found[i * 8 + 4:i * 8 + 8])
                                    for i, scene in enumerate(scenes))


def same_field():
    return same(('field', 'menus'))


def same_battle():
    return same(('battle', 'guardian'))


def same_way():
    return same(('walk', 'save'))


def same_clock():
    """by the real clock, 4 x, beside --fast at 1 x"""
    def one(job):
        scene, fast, number = job
        found = look('same_clock-%s-%d-%d' % job, scene, *(['--fast-forward=4', HELD] if fast else []),
                     clock=() if fast else ('--fast',))
        return found

    scenes = 'field', 'battle'
    jobs = [(scene, fast, number) for scene in scenes for fast in (0, 1) for number in range(4)]
    found = list(POOL.map(one, jobs))
    return 'the same: ' + ', '.join(compare_scene(scene, found[i * 8:i * 8 + 4], found[i * 8 + 4:i * 8 + 8])
                                    for i, scene in enumerate(scenes))


def off():
    def one(number):
        wav = OUT / ('off-%d.wav' % number)
        buttons = ('--press=1:rstick*10000000,2:tab*10000000,300:f*10,400:rctrl*20',) if number % 2 else ()
        found = look('off-%d' % number, 'field', '--wav=%s' % wav, '--forward-switch', *buttons)
        sound = wav.read_bytes()
        wav.unlink()
        assert 'speed' not in found[3], 'faster all the same'
        return found, sound

    found = list(POOL.map(one, range(8)))
    assert all(sound == found[0][1] for _, sound in found), 'another sound'
    text = compare_scene('field', [one[0] for one in found[::2]], [one[0] for one in found[1::2]])
    assert 'but' not in text, text
    return text + ', and its sound'


def tune(title, *options, times, on=60, off=60, rest=0, fight=0, **more):
    wav = OUT / (title + '.wav')
    log = run(title, '--skip-intro', '--wav=%s' % wav, '--play=%stune.play,slot=%d,id=0,on=%d,off=%d,times=%d,rest=%d,fight=%d' % (
        PLAYS, FIELD, on, off, times, rest, fight), *options, **more)
    found = samples(wav)
    wav.unlink()
    return found, log


def music():
    usual, *fast = POOL.map(lambda job: tune(*job[0], **job[1]), (
        (('music-1',), dict(times=0, rest=2400)),
        (('music-2', '--fast-forward=2'), dict(times=15)), (('music-3', '--fast-forward=3'), dict(times=15, on=77)),
        (('music-4', '--fast-forward=4'), dict(times=15, on=140, off=13)), (('music-4s', '--fast-forward=4'), dict(times=150, on=7, off=5))))
    text = []
    for by, (sound, log) in zip((2, 3, 4, 4), fast):
        assert log.count('speed: %d x' % by) >= 15 and len(sound) > 2 * RATE * 15, 'not faster'
        size = min(len(sound), len(usual[0]))
        assert sound[:size] == usual[0][:size], '%d x: another sound' % by
        blanks = int(re.search(r'(\d+) vertical blanks', log)[1])
        text.append('%d blanks at up to %d x in %.1f s' % (blanks, by, len(sound) / 2 / RATE))
    # by the real clock, with a device
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy')
    sound, _ = tune('music-real', '--window', '--fast-forward=4', times=16, on=240, off=30, clock=(), env=env)
    lags, fits = follow(usual[0][::2], sound[::2])
    assert max(lags) - min(lags) <= 3 and min(fits) > 0.97, 'by the real clock: %s, fits %.3f' % (lags, min(fits))
    return 'sample for sample the same: %s; by the real clock %d s in which no note moves by more than %d samples (fits %.4f at least)' % (
        ', '.join(text), len(lags), max(lags) - min(lags), min(fits))


def start_of(sound):
    """the first sample of the tune, after the silence before it"""
    begin = last = 0
    for i, value in enumerate(sound):
        if abs(value) > 40:
            if i - last > RATE * 2:                         # the last silence that long
                begin = i
            last = i
    return begin


def follow(one, other):
    """second after second, where the second sound has what the first one has, and how well it fits"""
    begin, about = start_of(one), start_of(other)
    lags, fits, lag = [], [], None
    for second in range(0, min(len(one) - begin, len(other) - about) // RATE - 1):
        at = begin + second * RATE
        want = one[at:at + 3000:2]
        best = (-1, 0)
        for shift in range(-60, 61) if lag is None else range(lag - 6, lag + 7):
            place = about + second * RATE + shift
            have = other[place:place + 3000:2]
            energy = math.sqrt(sum(a * a for a in want) * sum(b * b for b in have))
            best = max(best, (sum(a * b for a, b in zip(want, have)) / energy if energy else 0, shift))
        lag = best[1]
        lags.append(lag)
        fits.append(best[0])
    return lags, fits


def title():
    def one(number):
        wav = OUT / ('title-%d.wav' % number)
        log = run('title-%d' % number, '--wav=%s' % wav, '--play=port/tests/start/cycle.play', *(['--fast-forward=4', HELD] if number else []),
                  log='sys,cd,snd')
        sound = wav.read_bytes()
        wav.unlink()
        return [re.sub(r'0x[0-9a-f]{5,}', '', line) for line in log.splitlines() if not re.search('drawing: |settings: ', line)], sound, log

    Path('build/port/start').mkdir(exist_ok=True)       # cycle.play's pictures
    (usual, music, _), (held, other, log) = POOL.map(one, (0, 1))
    assert 'speed: ' not in log, 'faster'
    assert usual == held and music == other, 'another run'
    return 'film, title, demonstration and film again: the same log and sound to the end (%s)' % re.search('end after .*', log)[0]


def ending():
    log = run('ending', '--play=port/tests/start/ending.play,slot=%d' % FIELD, '--fast-forward=4', HELD, log='sys,cd')
    speeds = re.findall(r'port program \d+: (\w+)|(speed: \d) x', log)
    text = ' '.join(a or b for a, b in speeds)
    assert text == 'boot opening main speed: 4 speed: 1 opening main speed: 4', text
    return 'only the game itself goes faster: ' + text


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    text = quickbattle.before()
    found = []
    for program in old, PROGRAM:
        wav = OUT / 'before.wav'
        run('before', '--skip-intro', '--wav=%s' % wav, '--play=port/tests/menusound.play,slot=%d' % FIELD, program=program)
        found.append(wav.read_bytes())
        wav.unlink()
    assert found[0] == found[1], 'another sound'
    return text + '; and the sound of the menus'


SHAPES = {'4x3': (), '16x9': ('--aspect=16:9',), '21x9-4x': ('--aspect=screen', '--screen=3440x1440', '--resolution=4'),
          '4x': ('--resolution=4',)}


def pictures():
    def one(shape):
        for number, more in enumerate((('--fast-forward=2',), ())):         # with it, and without
            run('signs-' + shape, '--skip-intro', '--play=%ssigns.play,slot=%d,name=%s/signs%d-%s' % (PLAYS, FIELD, OUT, number, shape),
                *more, *SHAPES[shape])
        for name in 'field', 'menu', 'battle', 'field-after', 'settings', 'vram-on':
            rows, plain = (read(OUT / ('signs%d-%s-%s.png' % (number, shape, name))) for number in (0, 1))
            places = [(x // 3, y) for y, (a, b) in enumerate(zip(rows, plain)) if a != b
                      for x, (c, d) in enumerate(zip(a, b)) if c != d]
            if name in ('field-after', 'settings', 'vram-on'):
                assert not places, '%s, %s: something is left of the sign' % (shape, name)
                continue
            assert places, '%s, %s: no sign' % (shape, name)
            by, width = (4 if shape.endswith('4x') else 1), len(rows[0]) // 3
            box = [f(place[i] for place in places) for i in (0, 1) for f in (min, max)]
            assert width - 21 * by <= box[0] and box[1] < width - 5 * by and 5 * by <= box[2] and box[3] < 18 * by, (
                '%s, %s: more than the sign differs: %s of %d' % (shape, name, box, width))
        return shape

    done = list(POOL.map(one, SHAPES))
    compare.sheet(OUT / 'signs.png', 5, *[OUT / ('signs0-%s-%s.png' % (shape, name)) for shape in ('4x3', '16x9')
                                          for name in ('field', 'field-after', 'menu', 'settings', 'battle')])
    compare.sheet(OUT / 'signs4x.png', 2, *[OUT / ('signs0-%s-battle.png' % shape) for shape in ('4x', '21x9-4x')])
    return 'in the upper right corner at %s; nothing else differs, and nothing is left afterwards' % ', '.join(done)


# ===== By the real clock =====

def beat(title, *options, each=6, fight=0, **more):
    game = deck.Game(title, *options, play=PLAYS + 'beat.play,slot=2,each=%d,fight=%d' % (each, fight), card=deck.copy_card(title),
                     **{'hz': 60, 'draw': 'none', **more})
    game.wait('controller: ', game.tell('plug')) if 'env' not in more else None
    game.wait('play: there', limit=60)
    return game


def beats(game, since=0.0, until=1e18):
    """[(time, vertical blanks the game has counted, its time played)]"""
    return [(when, *map(int, re.findall(r'= *(\d+) \(', line))) for when, line in list(game.lines)
            if since <= when <= until and 'play: blanks' in line]


def rate(game, seconds):
    begin = time.monotonic()
    time.sleep(seconds)
    found = beats(game, begin)
    return (found[-1][1] - found[0][1]) / (found[-1][0] - found[0][0])


def pull(far, axis=5):
    """a trigger, 0 to 32767: a joystick's axis goes from one side to the other"""
    return 'axis %d %d' % (axis, far * 2 - 32768)


def push(game, on):
    """the button it has by itself: the right stick pressed"""
    return game.tell('button 8 %d' % on)


def rates():
    text = []
    for fight in 0, 1:
        for by in 2, 3, 4:
            name = 'rates-%s-%d' % ('battle' if fight else 'field', by)
            shown = OUT / (name + '.pictures')
            game = beat(name, '--fast-forward=%d' % by, fight=fight, pictures=shown)
            try:
                usual = rate(game, 1.5)
                begin = push(game, 1)
                time.sleep(0.2)
                fast = rate(game, 3)
                end = push(game, 0)
                time.sleep(0.2)
                after = rate(game, 1.5)
                game.end()
            finally:
                game.stop()
            found = beats(game, begin + 0.3, end)
            played = (found[-1][2] - found[0][2]) / (found[-1][1] - found[0][1])
            seen = [float(line.split()[0]) for line in shown.read_text().splitlines()]
            seen = [when for when in seen if begin + 0.3 < when < end]
            pictures = len(seen) / (end - begin - 0.3)
            assert abs(usual / BLANKS - 1) < 0.02 and abs(after / BLANKS - 1) < 0.02, '%.1f before, %.1f after' % (usual, after)
            assert abs(fast / BLANKS / by - 1) < 0.02, '%d x: %.1f' % (by, fast)
            assert 54 < pictures < 62, '%d x: %.1f pictures a second' % (by, pictures)
            assert played in (0, 1), 'the time played goes by something else: %s' % played
            text.append('%.1f' % fast)
        text.append('and %.1f again (%s);' % (after, 'battle' if fight else 'field'))
    return 'blanks a second: %s 60 pictures of them; the time played counts every blank' % ' '.join(text)


def settle(game, end, what):
    """the frames after the button was let go"""
    stop = game.wait('speed: 1 x', end, 2)
    assert stop - end < 0.06, '%s: it takes %.0f ms to end' % (what, 1000 * (stop - end))
    time.sleep(2.2)
    found = beats(game, stop + 0.0005)
    steps = [b[0] - a[0] for a, b in zip(found, found[1:])][:120]
    counts = {b[1] - a[1] for a, b in zip(found, found[1:])}
    assert counts == {1}, '%s: frames of %s blanks' % (what, counts)
    assert found[0][0] - stop < 0.030 and max(steps) < 0.034, '%s: the picture stands still for %.0f ms' % (
        what, 1000 * max(found[0][0] - stop, *steps))
    hasty = sum(step < 0.009 for step in steps)
    assert hasty <= 1, '%s: %d hasty frames' % (what, hasty)        # (the lines come through a pipe)
    span = (found[60][0] - found[0][0]) * BLANKS / 60
    assert abs(span - 1) < 0.03, '%s: 60 blanks take %.2f of their time' % (what, span)
    return stop - end, max(steps)


def letgo():
    game = beat('letgo', '--fast-forward=4', each=1)
    try:
        worst = [0, 0]
        for held in 0.03, 0.05, 0.3, 1.1, 0.5, 2:
            push(game, 1)
            time.sleep(held)
            worst = list(map(max, zip(worst, settle(game, push(game, 0), '%.2f s' % held))))
        push(game, 1)
        time.sleep(40)
        far = beats(game)
        ahead = far[-1][1] - far[0][1] - (far[-1][0] - far[0][0]) * BLANKS
        worst = list(map(max, zip(worst, settle(game, push(game, 0), 'long'))))
        _, log = game.end()
    finally:
        game.stop()
    assert 'behind' not in log, 'vertical blanks lost'
    assert ahead > 2.9 * 40 * BLANKS, 'only %.0f blanks ahead' % ahead
    return 'back to normal after %.0f ms at most, no frame longer than %.0f ms; also with the game %.0f blanks ahead' % (
        1000 * worst[0], 1000 * worst[1], ahead)


def speed(game):
    """the speed in force"""
    found = [line for _, line in list(game.lines) if ' speed: ' in line]
    return int(re.search(r'speed: (\d)', found[-1])[1]) if found else 1


def expect(game, want, what, wait=0.12):
    time.sleep(wait)
    assert speed(game) == want, '%s: %d x, not %d' % (what, speed(game), want)


def buttons():
    game = beat('buttons-hold', '--fast-forward=3', '--forward-button=r2')
    try:
        for line, want in ((pull(7000), 1), (pull(30000), 3), (pull(7000), 3), (pull(5000), 1), (pull(30000, 4), 1), (pull(0, 4), 1),
                           ('axis 2 30000', 1), ('axis 2 0', 1), (pull(32767), 3)):
            game.tell(line)
            expect(game, want, line)
        game.tell('unplug')                             # with the trigger pulled
        expect(game, 1, 'pulled out')
        game.end()
    finally:
        game.stop()
    game = beat('buttons-stick', '--fast-forward=3', '--forward-button=rstick')
    try:
        for line, want in ((pull(30000), 1), (pull(0), 1), ('axis 2 9000', 1), ('axis 2 30000', 3), ('axis 2 14000', 3),
                           ('axis 2 5000', 1), ('axis 3 -30000', 3),
                           ('axis 3 0', 1), ('button 8 1', 1), ('button 8 0', 1), ('button 7 1', 1), ('button 7 0', 1),
                           ('axis 2 -32768', 3)):
            game.tell(line)
            expect(game, want, line)
        game.tell('unplug')                             # with the stick pushed
        expect(game, 1, 'pulled out')
        game.end()
    finally:
        game.stop()
    game = beat('buttons-more', '--fast-forward=3', '--forward-hold=back1', '--forward-hold2=back3', '--forward-switch=misc', '--forward-switch2=l2')
    try:
        for button in range(20):                        # SDL's order: the sixteenth is MISC1, then the four on the back
            if button in (5, 6, 7, 8):                  # the start of the game's menu, and the sticks
                continue
            game.tell('button %d 1' % button)
            expect(game, 3 if button in (15, 16, 18) else 1, 'button %d' % button)
            game.tell('button %d 0' % button)
            expect(game, 3 if button == 15 else 1, 'button %d let go' % button)
            if button == 15:                            # switched on: the trigger ends it
                game.tell(pull(30000, 4))
                expect(game, 1, 'L2')
                game.tell(pull(0, 4))
        game.end()
    finally:
        game.stop()
    for way in 'hold', 'switch':
        for name, button, first in ('r3', 8, 7), ('l3', 7, 8):
            game = beat('buttons-%s-%s' % (way, name), '--fast-forward=2', '--forward-' + way, '--forward-button=' + name)
            both = [button, 15 - button]
            try:
                game.tell('button %d 1' % button)
                expect(game, 2, name)
                game.tell('button %d 0' % button)
                expect(game, 2 if way == 'switch' else 1, name + ' let go')
                if way == 'switch':
                    game.tell('button %d 1' % button)
                    time.sleep(0.05)
                    game.tell('button %d 0' % button)
                    expect(game, 1, name + ' again')
                for order in both, both[::-1]:          # the menu: its own button first, or the other one
                    begin = game.tell('button %d 1' % order[0])
                    time.sleep(0.05)
                    game.tell('button %d 1' % order[1])
                    game.wait('the menu opens', begin, 2)
                    for one in order:
                        game.tell('button %d 0' % one)
                    time.sleep(0.2)
                    game.tell('button 1 1')
                    game.wait('the game goes on', begin, 2)
                    game.tell('button 1 0')
                    expect(game, 1, '%s: after the menu' % name, 0.3)
                game.end()
            finally:
                game.stop()
    return 'the trigger, also not quite let go; the buttons on the back and one more; the stick pushed to any side with some play; pressed, held and switched; the settings menu opens by both sticks and leaves no trace'


def trigger():
    """who gets a controller's R2: (options, what the play is told)"""
    kinds = {'off': ((), 1, 0), 'usual': (('--fast-forward=2',), 1, 0),
             'on': (('--fast-forward=2', '--forward-button=r2'), 0, 1), 'switched': (('--fast-forward=2', '--forward-button=r2', '--forward-switch'), 0, 1),
             'stick': (('--fast-forward=2', '--forward-button=rstick'), 1, 0), 'l3': (('--fast-forward=4', '--forward-button=l3'), 1, 0)}

    def one(kind):
        options, game, fast = kinds[kind]
        log = run('trigger-' + kind, '--skip-intro', '--play=%strigger.play,slot=%d,game=%d' % (PLAYS, FIELD, game), *options)
        assert ('speed: 2 x' in log) == bool(fast), kind + ': ' + ('not faster' if fast else 'faster')
        assert re.search(r'program \d+: opening', log), kind + ': the six buttons do not lead to the title'
        return kind

    return 'the game gets it, by the settings of fast forward: %s; and the six buttons lead to the title' % (
        ', '.join('%s: %s' % (kind, ('no', 'yes')[kinds[kind][1]]) for kind in POOL.map(one, kinds)))


def lines(path):
    """a settings file without its remarks"""
    return [re.sub(' *#.*', '', line) for line in path.read_text().splitlines() if not line.startswith('#')]


def rows():
    file = OUT / 'rows.txt'
    file.write_text('forward = 2\nforwardbutton = r2\nforwardway = switch\n')     # as a player's from before has it
    log = run('rows', '--skip-intro', '--play=%srows.play,slot=0,name=%s' % (PLAYS, OUT / 'rows'), '--settings=%s' % file)
    want = ['forward = 2', 'forwardbutton = r2', 'forwardway = switch', 'battlespeedbutton = touchpad', 'forwardhold = l3',
            'forwardhold2 = rctrl', 'forwardswitch = triangle', 'forwardswitch2 = rstick']
    assert lines(file) == want, 'the file: %s' % lines(file)
    speeds = re.findall(r'speed: (\d) x', log)
    assert speeds == ['2', '1', '2', '1'], 'the speeds: ' + ' '.join(speeds)
    old = OUT / 'rows-old.txt'
    for words, options, held in (                       # old lines and options, with new ones over them
            ('', '', 'r3 tab none none'), ('forwardbutton = r2', '', 'r2 tab none none'), ('forwardway = switch', '', 'none none r3 tab'),
            ('forwardkey = f\nforwardhold = back1', '', 'back1 f none none'), ('forwardhold = back1', '--forward-button=l3', 'l3 tab none none'),
            ('forwardbutton = r2', '--forward-hold=none --forward-switch2=touchpad', 'none tab none touchpad')):
        old.write_text('forward = 2\n' + words + '\n')
        usual = dict(forwardhold='r3', forwardhold2='tab', forwardswitch='none', forwardswitch2='none')
        log = run('rows-old', '--frames=5', '--settings=%s' % old, *options.split())
        numbers = dict(re.findall(r'settings: (forward\w+) is (\d+)', log))
        found = [NAMES[int(numbers[name])] if name in numbers else word for name, word in usual.items()]
        assert found == held.split(), '%s %s: %s' % (words, options, found)
    log = run('rows-spare', '--skip-intro', '--play=%sspare.play,slot=0' % PLAYS, '--fast-forward=2', '--forward-hold=cross')
    before, after = log.split('play: now with a second button')
    assert 'speed: ' not in before and after.count('speed: 2 x') == 1, 'a button for two things: %d' % log.count('speed: 2 x')
    return 'taken, swapped, kept in the file, and they work; the old lines and options still count; the only button of an action stays its own'


# by their numbers, as in port/sys/settings.c
NAMES = ('none l2 r2 l1 r1 triangle circle cross square select l3 r3 start rstick back1 back2 back3 back4 misc touchpad tab f rctrl').split()


def menu():
    text = []
    for way in 'hold', 'switch':
        game = beat('menu-' + way, '--fast-forward=4', '--forward-' + way, each=1)
        try:
            push(game, 1)
            if way == 'switch':
                time.sleep(0.05)
                push(game, 0)
            expect(game, 4, way, 0.5)
            begin = game.tell('button 7 1')
            game.tell('button 8 1')
            opened = game.wait('the menu opens', begin, 2)
            game.tell('button 7 0')
            game.tell('button 8 0')
            time.sleep(1.5)
            assert speed(game) == 1, 'fast in the menu'
            if way == 'switch':                         # a press in there does not count
                push(game, 1)
                time.sleep(0.05)
                push(game, 0)
                time.sleep(0.1)
            still = {blanks for _, blanks, _ in beats(game, opened + 0.02)}         # the script sees the menu's frames
            assert len(still) == 1, 'the game does not stand still'
            game.tell('button 1 1')
            closed = game.wait('the game goes on', begin, 2)
            game.tell('button 1 0')
            time.sleep(0.5)
            now = speed(game)
            assert now == (4 if way == 'switch' else 1), '%s: %d x after the menu' % (way, now)
            before, after = beats(game, 0, opened + 0.02)[-1], beats(game, closed)[0]
            assert after[1] - before[1] <= 2, 'the menu costs %d blanks' % (after[1] - before[1])
            push(game, 0)                               # what was held all the time counts again after it is let go
            time.sleep(0.1)
            push(game, 1)
            expect(game, 1 if way == 'switch' else 4, 'pushed again')
            _, log = game.end()
            assert 'behind' not in log, 'vertical blanks lost'
            text.append('%s: %d x' % ('switched on' if way == 'switch' else 'held', now))
        finally:
            game.stop()
    return 'the game stands still, and afterwards: ' + ', '.join(text) + ' (held: once more pressed 4 x)'


def sleep():
    text = []
    for pause in 6, 0.7:
        wav = OUT / 'sleep.wav'
        game = beat('sleep-%.1f' % pause, '--fast-forward=4', '--wav=%s' % wav, each=1)
        try:
            push(game, 1)
            time.sleep(1)
            game.program.send_signal(signal.SIGSTOP)
            time.sleep(pause)
            game.program.send_signal(signal.SIGCONT)
            woke = time.monotonic()
            time.sleep(1)
            found = beats(game, woke + 0.02)
            now = (found[-1][1] - found[0][1]) / (found[-1][0] - found[0][0])
            first = len(beats(game, woke, woke + 0.1))
            assert abs(now / BLANKS / 4 - 1) < 0.05 and first <= 30, '%.1f a second after it, %d in the first tenth' % (now, first)
            settle(game, push(game, 0), 'after the sleep')
            _, log = game.end()
            assert 'behind' not in log, 'vertical blanks lost'
            text.append('%d blanks in the first tenth of a second after %.1f s' % (first, pause))
        finally:
            game.stop()
            wav.unlink(missing_ok=True)
    return ', '.join(text) + ', then as before; let go, it ends as usual'


def slow():
    """a battle whose drawing fits in the two blanks it has, and not in the half of one that 4 x leaves"""
    reference, _ = tune('slow-music', times=0, rest=900, fight=1)
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy')
    sound, log = tune('slow', '--window', '--fast-forward=4', '--resolution=4', '--slow=%d' % SLOW, times=1, on=1200, off=60, fight=1,
                      clock=(), env=env)
    lags, fits = follow(reference[::2], sound[::2])
    assert max(lags) - min(lags) <= 3 and min(fits) > 0.97, 'the music: %s, fits %.3f' % (lags, min(fits))
    held = log.index('speed: 4 x')
    assert 'resolution: ' not in log[held:log.index('speed: 1 x', held)], 'the resolution goes down'
    by = re.findall(r'resolution: (\d) x', log[:held])[-1]
    each = 1200 / (len(lags) + 1)
    assert each < 110, '%.0f frames a second: this proves nothing' % each
    return '%.0f frames a second at most instead of 120, at %s x the resolution all the time; %d s of music without a gap ' \
        '(no note moves by more than %d samples, fits %.4f)' % (each, by, len(lags), max(lags) - min(lags), min(fits))


def film():
    def one(number):
        log = run('film-%d' % number, '--window', '--play=port/tests/start/clock.play,pictures=600', *(['--fast-forward=4', HELD] if number else []),
                  log='sys,cd,win', clock=(),
                  env=dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy'))
        assert 'speed: ' not in log, 'faster'
        blanks = [int(one) for one in re.findall(r'film: picture \d+ of(?:(?!film: picture).)*?blank (\d+) shown', log, re.S)]
        assert len(blanks) > 550, '%d pictures' % len(blanks)
        return (blanks[-1] - blanks[0]) / (len(blanks) - 1)

    usual, held = POOL.map(one, (0, 1))                 # (SDL's dummy sound device is a little too fast, and the film follows it)
    assert abs(held / usual - 1) < 0.01, '%.3f blanks for a picture, not %.3f' % (held, usual)
    return 'a picture of the film stays %.2f blanks, and %.2f without the button' % (held, usual)


# ===== On a desktop =====

def desk_game(title, desk, *options):
    return beat(title, '--fast-forward=2', *options, env=dict(desk.env, SDL_VIDEODRIVER='x11', SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='0'))


def desk_keys():
    desk = deck.Desktop(51)
    try:
        for name, key, options in (('tab', 'Tab', ()), ('f', 'f', ('--forward-key=f',)), ('rctrl', 'Control_R', ('--forward-key=rctrl',))):
            game = desk_game('desk_keys-' + name, desk, *options)
            try:
                for other in 'Tab', 'f', 'Control_R':
                    desk.do('xdotool', 'keydown', other)
                    expect(game, 2 if other == key else 1, '%s held' % other, 0.3)
                    desk.do('xdotool', 'keyup', other)
                    expect(game, 1, '%s let go' % other, 0.3)
                if name == 'tab':
                    desk.do('xdotool', 'keydown', 'Alt_L', 'keydown', 'Tab')
                    expect(game, 1, 'Alt+Tab', 0.3)
                    desk.do('xdotool', 'keyup', 'Tab', 'keyup', 'Alt_L')
                    game.wait('controller: ', game.tell('plug'))
                    desk.do('xdotool', 'keydown', 'Tab')
                    expect(game, 1, 'Tab beside a controller', 0.3)
                    desk.do('xdotool', 'keyup', 'Tab')
                game.end()
            finally:
                game.stop()
        game = desk_game('desk_keys-switch', desk, '--forward-switch')
        try:
            for want in 2, 1, 2:
                desk.do('xdotool', 'key', '--delay', '60', 'Tab')
                expect(game, want, 'switched', 0.3)
            game.end()
        finally:
            game.stop()
    finally:
        desk.close()
    return 'each key alone, held and switched; not with Alt, and not beside a controller'


def desk_focus():
    desk = deck.Desktop(52)
    try:
        for way in 'hold', 'switch':
            for pad in 0, 1:
                game = desk_game('desk_focus-%s-%d' % (way, pad), desk, '--forward-' + way)
                try:
                    if pad:
                        game.wait('controller: ', game.tell('plug'))
                        push(game, 1)
                    else:
                        desk.do('xdotool', 'keydown', 'Tab')
                    expect(game, 2, way, 0.3)
                    if way == 'switch':
                        push(game, 0) if pad else desk.do('xdotool', 'keyup', 'Tab')
                        expect(game, 2, way, 0.3)
                    window = subprocess.Popen(['xev', '-event', 'keyboard'], env=dict(os.environ, **desk.env), stdout=subprocess.DEVNULL)
                    expect(game, 1, '%s: without the keyboard' % way, 1)
                    push(game, 0) if pad else desk.do('xdotool', 'keyup', 'Tab')
                    window.terminate()
                    time.sleep(1)
                    expect(game, 1, '%s: with it again' % way)
                    push(game, 1) if pad else desk.do('xdotool', 'keydown', 'Tab')
                    expect(game, 2, '%s: pressed again' % way, 0.3)
                    push(game, 0) if pad else desk.do('xdotool', 'keyup', 'Tab')
                    game.end()
                finally:
                    game.stop()
    finally:
        desk.close()
    return 'held or switched on, by a key or a stick: it ends with the keyboard, and works again afterwards'


CHECKS = clock, same_field, same_battle, same_way, same_clock, off, trigger, rows, music, title, ending, before, pictures
ALONE = rates, letgo, buttons, menu, sleep, slow, film, desk_keys, desk_focus       # these measure time


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    quickbattle.OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
    desk = all(map(shutil.which, ('Xvfb', 'openbox', 'xdotool')))
    failed = done = 0
    for check in CHECKS + ALONE:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        if check.__name__.startswith('desk_') and not desk:
            print('%-12snot tried: needs the image of port/docker/Dockerfile.test' % check.__name__)
            continue
        done += 1
        try:
            print('%-12sok: %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            print('%-12sFAILS: %s' % (check.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok; the pictures: %s' % (done - failed, done, OUT / 'signs.png'))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
