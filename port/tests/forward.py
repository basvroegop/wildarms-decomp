#!/usr/bin/env python3
"""forward.py -- fast forward: the game faster, the music as it was; some minutes, for much of it goes by the real clock

    port/pk port/tests/forward.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    clock       port/tests/forward/clock_test.c, without the game: 200 days of blanks at 1 to 4 x, late frames and menus
    same_...    a scene at 4 x from beginning to end, and at 1 x: the console's memory at the same frames, its video memory, the calls of
                the libraries and the length are the same, but for the sound driver's lists of what sounds. Also by the real clock: there a
                busy machine is late for a blank now and then. Those are counted and named, one of a hundred at most, and what counts
                blanks may be that much further
    off         with the option off its buttons do nothing at all: memory, video memory, log and sound are the same
    music       a tune with fast forward on and off all the time: sample for sample the same as without (--fast), and by the real clock
                the same notes at the same distances, without a gap
    title       film, title with its music, demonstration, film, with the button pressed again and again: nothing goes faster
    ending      the same for the story's end
    trigger     R2 is the game's while fast forward is off or has another button, and with the other five on the way to the title
    rows        its row in "Controller Config.": buttons the game does not know, one of the game's taken from another action, both
                sticks, what goes into the settings file; and with that file it works. Left with circle nothing changes. A button that
                is the only one of an action in the save stays the game's
    before      only with BEFORE=FILE, the program as it was before this option: with it off all is the same (as quickbattle.py's)
    pictures    the sign in the field and in a menu, at every shape and resolution; none in a battle, in video memory, over the
                settings or afterwards

By the real clock, one after the other:

    rates       vertical blanks in a second at 2, 3 and 4 x in the field, and as ever in a battle; the pictures the window gets
    letgo       the first frames after it is switched off, and after 40 seconds of it: no jump, no freeze, no burst
    buttons     a controller: the buttons of its row; both sticks open the menu and nothing else
    menu        the settings menu in the middle of it: the game stands still, and goes on as it was
    sleep       stopped for some seconds in the middle of it
    slow        a machine that cannot draw that fast: as fast as it goes, and the music whole
    film        a film and the title by the real clock with the button pressed again and again

These need a desktop, which the image wildarms-test has (port/tests/deck.py):

    desk_keys   the keyboard: each of the three keys, alone and beside a controller; Alt+Tab
    desk_focus  another window takes the keyboard: it ends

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
ON = '--press=100:tab*2'                              # with a save loaded at once: on from there
OFTEN = '--press=' + ','.join('%d:tab*2' % frame for frame in range(20, 29000, 118))
BLANKS = 60000 / 1001
RATE = 44100
SLOW = int(os.environ.get('SLOW', 6))                # so many times as long as it takes here
# The sound driver's lists: which effect sounds on which of the chip's voices, and for how many blanks yet. They hang on the
# voices that the music leaves free, and that goes by the sound's own clock.
# And sndTracks, what of the disc's sound plays: a track lasts as long as it does, so more frames.
VOICES = {'voiceSlots', 'voiceSfx', 'voiceFrames', 'sndTracks'}
TRACKS = 0x12CBA8
# the entries of the battle's effects (btlEffects: 32 records of 0x40C bytes with 16 entries each): an effect copies one from the stack with
# only the members set that it uses, and the others get what the last function left there. That may be another one at another speed: the voice
# from the disc sounds as long as ever, so the game has to end it, or not. What an effect does use shows in the log and the video memory
UNSET = {0x8016B578 + record * 0x40C + 8 + at for record in range(32) for at in range(0, 0x400, 4)}

# The words of a dump that count blanks: frameTimer.vsyncs and the time played; and those that count the picture's lines, 263 a blank (vsyncLine,
# workLine and drawLine of frameTimer), which by the real clock are never the same
BLANK_COUNT, PLAYED = 0x1322B8 // 4, 0x133DD8 // 4
LINE_COUNTS, LINES = [at // 4 for at in (0x1322C8, 0x1322D0, 0x1322D8)], 263
# and what moves by them: the pattern of the cursor's bar, the glow of a battle's ring of icons
MOVING = {'cursorPatternStep', 'vramQueueRects', 'battleMenuSpritePrims', 'D_8012D0C4', 'D_800D2DF8', 'D_8012F41C'}
LATE = 0.01                                         # of the blanks: with one late in each second it would be 0.017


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


def compare_scene(title, usual, fast, others=()):
    """usual, fast: some looks each. Words that differ between two of the same kind are places of this program's, which the system
    puts somewhere else at each start (resolution.py). others: names of variables that may differ"""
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
                if len(kinds[0]) > 1 or len(kinds[1]) > 1 or 0x80000000 + at * 4 in UNSET:
                    continue
                name = quickbattle.owner(places, at * 4)[0]
                name = 'sndTracks' if 0 <= at * 4 - TRACKS < 0x28 else name
                differ[name] = differ.get(name, 0) + 1
                words += 1
    odd = {name: count for name, count in differ.items() if name not in VOICES and name not in others}
    assert not odd, '%s: other words differ: %s' % (title, odd)
    return '%s (%d frames%s)' % (title, int(re.search(r'end after (\d+)', usual[0][3])[1]),
                                 '; but %d words of the sound driver' % words if words else '')


def same(scenes):
    """four runs of a kind each: words that hold the same address of this program's by chance would look like a difference"""
    def one(job):
        scene, fast, number = job
        found = look('same_%s-%d-%d' % job, scene, *(['--fast-forward=4', ON] if fast else []))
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
    """by the real clock, 4 x, beside --fast at 1 x. A blank that passes while the game still works on a picture is late: the console had those
    too, and here a busy machine makes some. The game goes on the same, and what moves by the blanks is that much further"""
    def one(job):
        scene, kind, number = job
        return look('same_clock-%s-%d-%d' % job, scene, *(['--fast-forward=4', ON] if kind else []), *(['--slow=100'] if kind == 2 else []),
                    clock=() if kind else ('--fast',))

    def blanks(found):
        return int(re.search(r'end after \d+ frames, (\d+)', found[3])[1])

    def without_late(found, usual):
        """with the numbers of blanks and lines as they are in the usual run, if they are only as many further as blanks were late; the
        pictures of the moments after a late one count as the same"""
        late, memory, video = blanks(found) - blanks(usual), [], list(found[1])
        for i, (data, other) in enumerate(zip(found[0], usual[0])):
            data = bytearray(data)
            words, wanted = memoryview(data).cast('i'), memoryview(other).cast('i')
            here = words[BLANK_COUNT] - wanted[BLANK_COUNT]
            for at, most in (BLANK_COUNT, late), (PLAYED, here), *((at, (here + 1) * LINES) for at in LINE_COUNTS):
                least = 0 if at in (BLANK_COUNT, PLAYED) else -LINES
                more = words[at] - wanted[at]
                assert least <= more <= most, 'the word at 0x%X is %d further, with %d blanks late' % (at * 4, more, here)
                words[at] = wanted[at]
            words.release()
            memory.append(bytes(data))
            if here and i < len(video):
                video[i] = usual[1][i]
        lines = [re.sub(r'(end after \d+ frames, )\d+', lambda end: end[1] + str(blanks(usual)), line) for line in found[2]]
        return memory, video, lines, found[3]

    scenes = 'field', 'battle'
    jobs = [(scene, kind, number) for scene in scenes for kind in (0, 1) for number in range(4)] + [('battle', 2, 0)]
    *found, slowed = POOL.map(one, jobs)
    text = []
    for i, scene in enumerate(scenes):
        usual, real = found[i * 8:i * 8 + 4], found[i * 8 + 4:i * 8 + 8]
        length = blanks(usual[0])
        late = [blanks(other) - length for other in real]
        assert 0 <= min(late) and max(late) <= length * LATE, '%s: %s of %d blanks late' % (scene, late, length)
        same = compare_scene(scene, usual, [without_late(other, usual[0]) for other in real], MOVING if max(late) else ())
        text.append('%s; late: %s of %d blanks' % (same, ', '.join(map(str, late)), length))
    late = blanks(slowed) - length
    assert late > length * LATE, 'only %d blanks late when drawing takes 100 times as long: the limit finds nothing' % late
    return 'the same: %s; %d late when drawing takes 100 times as long' % (', '.join(text), late)


def off():
    def one(number):
        wav = OUT / ('off-%d.wav' % number)
        buttons = ('--press=1:rstick*10000000,2:tab*10000000,300:f*10,400:rctrl*20',) if number % 2 else ()
        found = look('off-%d' % number, 'field', '--wav=%s' % wav, *buttons)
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
        log = run('title-%d' % number, '--wav=%s' % wav, '--play=port/tests/start/cycle.play', *(['--fast-forward=4', OFTEN] if number else []),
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
    log = run('ending', '--play=port/tests/start/ending.play,slot=%d' % FIELD, '--fast-forward=4', OFTEN, log='sys,cd')
    speeds = re.findall(r'port program \d+: (\w+)|(speed: \d) x', log)
    text = re.sub('( speed: 4 speed: 1)+', ' fast', ' '.join(a or b for a, b in speeds))
    assert re.fullmatch('boot opening main fast opening main( fast)?( speed: 4)?', text), text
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
            if name in ('field-after', 'settings', 'vram-on', 'battle'):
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


def switch(game):
    """it counts when it is let go"""
    push(game, 1)
    time.sleep(0.05)
    return push(game, 0)


def rates():
    text = []
    for fight in 0, 1:
        for by in 2, 3, 4:
            name = 'rates-%s-%d' % ('battle' if fight else 'field', by)
            shown = OUT / (name + '.pictures')
            game = beat(name, '--fast-forward=%d' % by, fight=fight, pictures=shown)
            try:
                usual = rate(game, 1.5)
                begin = switch(game)
                time.sleep(0.2)
                fast = rate(game, 3)
                end = switch(game)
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
            assert abs(fast / BLANKS / (1 if fight else by) - 1) < 0.02, '%d x: %.1f' % (by, fast)
            assert fight or 54 < pictures < 62, '%d x: %.1f pictures a second' % (by, pictures)
            assert played in (0, 1), 'the time played goes by something else: %s' % played
            text.append('%.1f' % fast)
        text.append('and %.1f again (%s);' % (after, 'battle' if fight else 'field'))
    return 'blanks a second: %s 60 pictures of them in the field; the time played counts every blank' % ' '.join(text)


def settle(game, end, what):
    """the frames after it was switched off"""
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
        for on in 0.02, 0.05, 0.3, 1.1, 0.5, 2:
            switch(game)
            time.sleep(on)
            worst = list(map(max, zip(worst, settle(game, switch(game), '%.2f s' % on))))
        switch(game)
        time.sleep(40)
        far = beats(game)
        ahead = far[-1][1] - far[0][1] - (far[-1][0] - far[0][0]) * BLANKS
        worst = list(map(max, zip(worst, settle(game, switch(game), 'long'))))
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
    game = beat('buttons-trigger', '--fast-forward=3', '--speed-button=r2')
    try:
        for line, want in ((pull(7000), 1), (pull(30000), 3), (pull(7000), 3), (pull(30000), 3), (pull(5000), 3), (pull(30000, 4), 3),
                           (pull(0, 4), 3), ('axis 2 30000', 3), ('axis 2 0', 3), (pull(32767), 1), (pull(0), 1), (pull(32767), 3)):
            game.tell(line)
            expect(game, want, line)
        game.tell('unplug')                             # switched on, with the trigger pulled
        expect(game, 1, 'pulled out')
        game.end()
    finally:
        game.stop()
    game = beat('buttons-stick', '--fast-forward=3', '--speed-button=rstick')
    try:
        for line, want in ((pull(30000), 1), (pull(0), 1), ('axis 2 9000', 1), ('axis 2 30000', 3), ('axis 2 14000', 3),
                           ('axis 2 5000', 3), ('axis 3 -30000', 1), ('axis 3 0', 1), ('button 8 1', 1), ('button 8 0', 1),
                           ('button 7 1', 1), ('button 7 0', 1), ('axis 2 -32768', 3)):
            game.tell(line)
            expect(game, want, line)
        game.tell('unplug')                             # with the stick pushed
        expect(game, 1, 'pulled out')
        game.end()
    finally:
        game.stop()
    game = beat('buttons-more', '--fast-forward=3', '--speed-button=misc', '--speed-button2=back3')
    try:
        now = 1
        for button in range(20):                        # SDL's order: the sixteenth is MISC1, then the four on the back
            if button in (5, 6, 7, 8):                  # the start of the game's menu, and the sticks
                continue
            game.tell('button %d 1' % button)
            now = 4 - now if button in (15, 18) else now
            expect(game, now, 'button %d' % button)
            game.tell('button %d 0' % button)
            expect(game, now, 'button %d let go' % button)
        game.end()
    finally:
        game.stop()
    for name, button in ('r3', 8), ('l3', 7):
        game = beat('buttons-%s' % name, '--fast-forward=2', '--speed-button=' + name)
        both = [button, 15 - button]
        try:
            for want in 2, 1, 2:
                before = speed(game)
                game.tell('button %d 1' % button)
                expect(game, before, name)
                game.tell('button %d 0' % button)
                expect(game, want, name + ' let go')
            for order in both, both[::-1]:              # the menu: its own button first, or the other one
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
                expect(game, 2, '%s: after the menu' % name, 0.3)
            game.end()
        finally:
            game.stop()
    return 'the trigger, also not quite let go; one on the back and one more; the stick pushed to any side with some play, and pressed; the settings menu opens by both sticks and changes nothing'


def trigger():
    """who gets a controller's R2: (options, what the play is told)"""
    kinds = {'off': ((), 1, 0), 'usual': (('--fast-forward=2',), 1, 0), 'on': (('--fast-forward=2', '--speed-button=r2'), 0, 1),
             'stick': (('--fast-forward=2', '--speed-button=rstick'), 1, 0), 'l3': (('--fast-forward=4', '--speed-button=l3'), 1, 0)}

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
    file.write_text('forward = 2\nforwardhold = r2\nforwardswitch = none\n')      # as a player's from before has it
    log = run('rows', '--skip-intro', '--play=%srows.play,slot=0,name=%s' % (PLAYS, OUT / 'rows'), '--settings=%s' % file)
    assert 'settings: line' not in log, 'a complaint about the old lines'
    want = ['forward = 2', 'forwardhold = r2', 'forwardswitch = none', 'speedbutton = triangle', 'speedbutton2 = rctrl',
            'quicksavebutton = misc', 'quickloadbutton = misc',        # both had the stick, which the speed got for it
            'ownbuttons = on', 'menubutton = r1']
    assert lines(file) == want, 'the file: %s' % lines(file)
    speeds = re.findall(r'speed: (\d) x', log)
    assert speeds == ['2', '1', '2', '1'], 'the speeds: ' + ' '.join(speeds)
    log = run('rows-spare', '--skip-intro', '--play=%sspare.play,slot=0' % PLAYS, '--fast-forward=2', '--speed-button=cross')
    before, after = log.split('play: now with a second button')
    assert 'speed: ' not in before and after.count('speed: 2 x') == 1, 'a button for two things: %d' % log.count('speed: 2 x')
    return 'taken, swapped, kept in the file, and they work; what was there to hold is gone; the only button of an action stays its own'


def menu():
    game = beat('menu', '--fast-forward=4', each=1)
    try:
        switch(game)
        expect(game, 4, 'on', 0.5)
        begin = game.tell('button 7 1')
        game.tell('button 8 1')
        opened = game.wait('the menu opens', begin, 2)
        game.tell('button 7 0')
        game.tell('button 8 0')
        time.sleep(1.5)
        assert speed(game) == 1, 'fast in the menu'
        switch(game)                                    # a press in there does not count
        time.sleep(0.1)
        still = {blanks for _, blanks, _ in beats(game, opened + 0.02)}             # the script sees the menu's frames
        assert len(still) == 1, 'the game does not stand still'
        game.tell('button 1 1')
        closed = game.wait('the game goes on', begin, 2)
        game.tell('button 1 0')
        expect(game, 4, 'after the menu', 0.5)
        before, after = beats(game, 0, opened + 0.02)[-1], beats(game, closed)[0]
        assert after[1] - before[1] <= 2, 'the menu costs %d blanks' % (after[1] - before[1])
        switch(game)
        expect(game, 1, 'pushed again')
        _, log = game.end()
        assert 'behind' not in log, 'vertical blanks lost'
    finally:
        game.stop()
    return 'the game stands still, and goes on at 4 x afterwards'


def sleep():
    text = []
    for pause in 6, 0.7:
        wav = OUT / 'sleep.wav'
        game = beat('sleep-%.1f' % pause, '--fast-forward=4', '--wav=%s' % wav, each=1)
        try:
            switch(game)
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
            settle(game, switch(game), 'after the sleep')
            _, log = game.end()
            assert 'behind' not in log, 'vertical blanks lost'
            text.append('%d blanks in the first tenth of a second after %.1f s' % (first, pause))
        finally:
            game.stop()
            wav.unlink(missing_ok=True)
    return ', '.join(text) + ', then as before; switched off, it ends as usual'


def slow():
    """the field, whose drawing fits in the blank it has, and not in the quarter of one that 4 x leaves"""
    reference, _ = tune('slow-music', times=0, rest=900)
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy')
    sound, log = tune('slow', '--window', '--fast-forward=4', '--resolution=4', '--slow=%d' % SLOW, times=1, on=1200, off=60,
                      clock=(), env=env)
    lags, fits = follow(reference[::2], sound[::2])
    assert max(lags) - min(lags) <= 3 and min(fits) > 0.97, 'the music: %s, fits %.3f' % (lags, min(fits))
    held = log.index('speed: 4 x')
    assert 'resolution: ' not in log[held:log.index('speed: 1 x', held)], 'the resolution goes down'
    by = re.findall(r'resolution: (\d) x', log[:held])[-1]
    each = 1200 / (len(lags) + 1)
    assert each < 220, '%.0f frames a second: this proves nothing' % each
    return '%.0f frames a second at most instead of 240, at %s x the resolution all the time; %d s of music without a gap ' \
        '(no note moves by more than %d samples, fits %.4f)' % (each, by, len(lags), max(lags) - min(lags), min(fits))


def film():
    def one(number):
        log = run('film-%d' % number, '--window', '--play=port/tests/start/clock.play,pictures=600', *(['--fast-forward=4', OFTEN] if number else []),
                  log='sys,cd,win', clock=(),
                  env=dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy'))
        assert 'speed: ' not in log, 'faster'
        blanks = [int(one) for one in re.findall(r'film: picture \d+ of(?:(?!film: picture).)*?blank (\d+) shown', log, re.S)]
        assert len(blanks) > 550, '%d pictures' % len(blanks)
        return (blanks[-1] - blanks[0]) / (len(blanks) - 1)

    usual, held = POOL.map(one, (0, 1))                 # (SDL's dummy sound device is a little too fast, and the film follows it)
    assert abs(held / usual - 1) < 0.01, '%.3f blanks for a picture, not %.3f' % (held, usual)
    return 'a picture of the film stays %.2f blanks, and %.2f without the presses' % (held, usual)


# ===== On a desktop =====

def desk_game(title, desk, *options):
    return beat(title, '--fast-forward=2', *options, env=dict(desk.env, SDL_VIDEODRIVER='x11', SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='0'))


def desk_keys():
    desk = deck.Desktop(51)
    try:
        for name, key in ('tab', 'Tab'), ('f', 'f'), ('rctrl', 'Control_R'):
            game = desk_game('desk_keys-' + name, desk, '--speed-button2=' + name)
            try:
                now = 1
                for other in 'Tab', 'f', 'Control_R', key:
                    now = 3 - now if other == key else now
                    desk.do('xdotool', 'keydown', other)
                    expect(game, now, '%s pressed' % other, 0.3)
                    desk.do('xdotool', 'keyup', other)
                    expect(game, now, '%s let go' % other, 0.3)
                if name == 'tab':
                    desk.do('xdotool', 'keydown', 'Alt_L', 'keydown', 'Tab')
                    expect(game, 1, 'Alt+Tab', 0.3)
                    desk.do('xdotool', 'keyup', 'Tab', 'keyup', 'Alt_L')
                    game.wait('controller: ', game.tell('plug'))
                    desk.do('xdotool', 'key', '--delay', '60', 'Tab')
                    expect(game, 1, 'Tab beside a controller', 0.3)
                game.end()
            finally:
                game.stop()
    finally:
        desk.close()
    return 'each key alone switches it on and off; not with Alt, and not beside a controller'


def desk_focus():
    desk = deck.Desktop(52)
    try:
        for pad in 0, 1:
            game = desk_game('desk_focus-%d' % pad, desk)

            def press():
                switch(game) if pad else desk.do('xdotool', 'key', '--delay', '60', 'Tab')

            try:
                if pad:
                    game.wait('controller: ', game.tell('plug'))
                press()
                expect(game, 2, 'on', 0.3)
                window = subprocess.Popen(['xev', '-event', 'keyboard'], env=dict(os.environ, **desk.env), stdout=subprocess.DEVNULL)
                expect(game, 1, 'without the keyboard', 1)
                window.terminate()
                time.sleep(1)
                expect(game, 1, 'with it again')
                press()
                expect(game, 2, 'pressed again', 0.3)
                game.end()
            finally:
                game.stop()
    finally:
        desk.close()
    return 'by a key or a stick: it ends with the keyboard, and works again afterwards'


CHECKS = clock, same_field, same_battle, same_way, same_clock, off, trigger, rows, music, title, ending, before, pictures
ALONE = rates, letgo, buttons, menu, sleep, slow, film, desk_keys, desk_focus       # these measure time


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    quickbattle.OUT = OUT / 'before'                    # quickbattle.py may run beside this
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
