#!/usr/bin/env python3
"""music.py -- a mod's own music (port/sys/music.c), with sound files that are made here; some minutes with JOBS=6

    port/pk port/tests/music.py [NAME...]           (the image wildarms-test has oggenc, which some need)

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else four).

    list        --list-music: 69 tunes and 17 tracks, each once; a tune and a track it writes down are what the game plays; the table of how
                loud they are (musiclevels.c) holds
    exact       a WAV of 44100 samples a second comes out sample for sample, over the places where it repeats: by itself, by music.txt and by what
                the file says
    kinds       other rates, one side, 24 bits, Ogg Vorbis with tags: a tone and its phase through the seam, against the pure one
    mono        "Mono" in the game's options
    fades       faded out, stopped, faded in, another tune: as long as the original takes, and no clicks
    sounds      with a file of silence, what is left is the sounds, just as with the game's music switched off
    disc        a track of the disc: it begins and ends when the original's does, as loud as the game wants; the one that repeats; a voice
    battle      a battle and its end, and back to the map: each tune's file at its moment, and the course of the game is the same
    same        the console's memory, the game's log and the random numbers with it and without: the same
    before      only with BEFORE=FILE, the program as it was before this: without such a mod sound, log, memory and a state are the same
    text        what music.txt may say, and what is told of lines that are wrong
    broken      files that are cut off, empty, of another kind: told by --check-mods, and the game's own music plays
    hostile     thousands of damaged files, in a program with the compiler's guards (soundfile_test.c)
    order       two mods for one tune: the later one wins, also with a mod of another kind between them
    states      a state from a run with the file in one without it, and the other way round; the piece goes on where it was. A state is played
                twice (states.py again) with it
    speed       fast forward and a battle at 4 x: the file at its usual pace
    page        the page "Mods" says how many pieces, and what is wrong; look at sheet-page.png
    cost        what decoding costs, and how much memory it takes

By the real clock, one after the other:

    device      a sound device that writes to a file gets every sample, and none twice; beside six busy processes as well
    lost        without a device a track with a file ends in time

After kinds, broken and wasm in the image wildarms-test, for the files that oggenc makes:

    windows     (image wildarms-wine) exact, kinds, broken and a state with the program for Windows: the sound is that of Linux
    wasm        (image wildarms-wasm) the same with the 64-bit program

What it writes goes to build/port/music/ (never into git).
"""
import hashlib
import math
import os
import random
import re
import shutil
import struct
import subprocess
import sys
from array import array
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import mods                                         # noqa: E402
import musiclevels                                  # noqa: E402
import patches                                      # noqa: E402
import quickbattle                                  # noqa: E402
import states as statetests                         # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = Path('build/port/music')
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')      # or build/port/wasm/windows/wildarms.exe
WASM = 'build/port/wasm/x86-64/wildarms'
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 4)))
CARDS = Path('build/port/cards')
TOWN = ('wild-arms.14496', 0)                       # in a town with music
LATE = ('SCEVMC0-SCUS94608', 0)
TOWN_TUNE, BATTLE_TUNE, WON_TUNE, RUN_TUNE = 'tune-0E31051A', 'tune-DCE85F3C', 'tune-A44EDC6B', 'tune-A3ABD6E4'
RATE, BLANK = 44100, 735.735                        # samples in a second and in a vertical blank
BEGIN = 'include port/tests/load.play\n'


# ===== Making files and mods =====

def fresh(name):
    folder = OUT / name
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    return folder


def wav(path, samples, rate=RATE, sides=2, bits=16, loop=None):
    """samples: 16-bit numbers, of all sides in turn; loop: first and last frame that repeat"""
    path.parent.mkdir(parents=True, exist_ok=True)
    if bits == 16:
        data = array('h', samples).tobytes()
    else:
        data = b''.join(struct.pack('<i', n << 8)[:3] for n in samples)
    more = b''
    if loop:
        more = b'smpl' + struct.pack('<I9I6I', 60, 0, 0, 0, 60, 0, 0, 0, 1, 0, 0, 0, loop[0], loop[1], 0, 0)
    body = b'WAVEfmt ' + struct.pack('<IHHIIHH', 16, 1, sides, rate, rate * sides * bits // 8, sides * bits // 8, bits)
    body += b'data' + struct.pack('<I', len(data)) + data + bytes(len(data) % 2) + more
    path.write_bytes(b'RIFF' + struct.pack('<I', len(body)) + body)
    return path


def ogg(path, samples, rate=RATE, sides=2, quality=6, tags=()):
    """kept in made/, for the images that have no oggenc"""
    made = OUT / 'made' / (hashlib.md5(samples.tobytes() + repr((rate, sides, quality, tags)).encode()).hexdigest() + '.ogg')
    if not made.exists():
        assert shutil.which('oggenc'), 'no oggenc here: run this check in the image wildarms-test first'
        made.parent.mkdir(exist_ok=True)
        source = wav(path.with_suffix('.source'), samples, rate, sides)
        subprocess.run(['oggenc', '-Q', '-q', str(quality), *[part for tag in tags for part in ('-c', tag)], '-o', made, source], check=True)
        source.unlink()
    shutil.copy(made, path)
    return path


def noise(seconds, seed=1):
    """something of which every place is another one"""
    dice, level, data = random.Random(seed), [0, 0], array('h')
    for _ in range(round(seconds * RATE)):
        for side in 0, 1:
            level[side] = level[side] * 0.9 + dice.uniform(-2500, 2500)
            data.append(int(level[side]))
    return data


def tone(hertz, seconds, rate=RATE, sides=2, loud=8000):
    return array('h', [round(loud * math.sin(2 * math.pi * hertz * (i // sides) / rate)) for i in range(round(seconds * rate) * sides)])


# ===== Runs =====

def run(title, script, *options, save=TOWN, limit=200, program=(PROGRAM,), code=0, env=None, begin=BEGIN, fast=('--headless', '--fast'), keep=False):
    """gives (log, the sound: both sides in turn)"""
    base = OUT / title
    card, play, sound = base.with_suffix('.mcd'), base.with_suffix('.play'), base.with_suffix('.wav')
    shutil.copy(CARDS / (save[0] + '.mcd'), card)
    play.write_text(begin + script + 'stop\n')
    done = subprocess.run(['timeout', str(limit), *program, *fast, '--skip-intro', '--card1=%s' % card, '--card2=none', '--log=snd,cd,sys',
                           '--wav=%s' % sound, '--play=%s,slot=%d,name=%s' % (play, save[1], base), *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=dict(os.environ, **(env or {})))
    card.unlink()
    log = done.stdout.decode('latin1').replace('\r', '')
    base.with_suffix('.log').write_text(log)
    assert done.returncode == code, '%s: exit %d %s' % (title, done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    data = array('h', sound.read_bytes()[44:]) if sound.exists() else array('h')
    if not keep:
        sound.unlink(missing_ok=True)
    return log, data


def with_mod(folder, *names):
    return ['--mods=%s' % folder, *('--mod=' + name for name in names or ['mod'])]


def begins(log):
    """[(frame, piece, second)] of every file that begins"""
    return [(int(a), b, float(c)) for a, b, c in re.findall(r'\[ *(\d+)\] snd +music: (\S+) plays from .*, from (\S+) s on', log)]


def place_of(sound, row, near, reach=1600):
    """where in the sound (in frames) that row begins, to the sample"""
    probe = [(k, row[k * 2]) for k in range(600, 4000, 37)]
    worth = sum(b * b for _, b in probe)
    best = None
    for at in range(max(near - reach, 0), near + reach):
        far = sum((sound[(at + k) * 2] - value) ** 2 for k, value in probe)
        if best is None or far < best[0]:
            best = far, at
    assert best[0] < worth * 0.02, 'the file is not in the sound at frame %d: %.3f' % (near, best[0] / worth)
    return best[1]


def loudness(sound, row, at, count):
    """by what the row was multiplied"""
    pairs = [(sound[(at + k) * 2], row[k * 2]) for k in range(2000, count, 97)]
    return sum(a * b for a, b in pairs) / sum(b * b for _, b in pairs)


def farthest(sound, row, at, first, last, gain):
    """how far a sample is from the row's, at most"""
    return max(abs(sound[at * 2 + k] - row[k] * gain) for k in range(first * 2, last * 2))


def endless(data, begin, end, frames):
    """the file with the part from frame begin up to end again and again"""
    row = data[:end * 2]
    while len(row) < frames * 2:
        row += data[begin * 2:end * 2]
    return row


def check_row(title, log, sound, row, seconds, limit=2.5, which=0):
    frame = begins(log)[which][0]
    at = place_of(sound, row, round(frame * BLANK))
    count = round(seconds * RATE)
    gain = loudness(sound, row, at, count)
    # the game brings its own volume from 126 to 127 in the first frame
    far = farthest(sound, row, at, 1500, count, gain)
    assert 0.97 < gain < 1.001 and far <= limit, '%s: gain %.4f, up to %.1f beside it' % (title, gain, far)
    return gain, far


# ===== The list =====

def list_():
    folder = OUT / 'all'
    shutil.rmtree(folder, ignore_errors=True)
    done = subprocess.run(['timeout', '300', PROGRAM, '--list-music=%s' % folder], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    text = done.stdout.decode('latin1')
    assert done.returncode == 0, done.stderr.decode('latin1')[-500:]
    short = subprocess.run(['timeout', '60', PROGRAM, '--list-music'], stdout=subprocess.PIPE).stdout.decode('latin1')
    (OUT / 'list.txt').write_text(text)
    names = re.findall(r'(?m)^((?:tune|disc)-\S+)$', text)
    assert names == re.findall(r'(?m)^((?:tune|disc)-\S+)$', short), 'the two lists differ'
    tunes = [name for name in names if name.startswith('tune')]
    tracks = [name for name in names if re.match('disc-(WAOP|M0)', name)]
    assert (len(tunes), len(tracks), len(set(names))) == (69, 17, len(names)), '%d tunes, %d tracks, %d names' % (len(tunes), len(tracks), len(names))
    assert all((folder / (name + '.wav')).stat().st_size > 40000 for name in names), 'a piece without sound'
    silent = re.findall(r'(?m)^(\S+)\n.*level -(?:[4-9]\d|1\d\d)', text)
    assert all(name.startswith('disc-E90') for name in silent), 'silent: %s' % silent          # four of those are empty on the disc
    levels = musiclevels.check(text, folder)
    # the town's tune in the game, beside the one that was written
    log, sound = run('list', 'wait 500\n')
    at = round(int(re.search(r'\[ *(\d+)\] snd +SsSeqPlay', log)[1]) * BLANK)
    mine = array('h', (folder / (TOWN_TUNE + '.wav')).read_bytes()[44:])
    a = mine[RATE * 4:RATE * 4 + 8000]                                  # two seconds in
    best = max((sum(x * y for x, y in zip(a[::5], sound[(at + shift) * 2 + RATE * 4::5])), shift) for shift in range(-900, 900))
    b = sound[(at + best[1]) * 2 + RATE * 4:][:8000]
    alike = sum(x * y for x, y in zip(a, b)) / math.sqrt(sum(x * x for x in a) * sum(y * y for y in b))
    assert alike > 0.98, 'the town sounds otherwise in the game: %.3f' % alike
    return '%d tunes, %d tracks, %d voices; the town\'s is the game\'s (%.4f); %d are at most %.2f LUFS from the table' % (
        len(tunes), len(tracks), len(names) - len(tunes) - len(tracks), alike, *levels)


# ===== The sound =====

def exact(program=(PROGRAM,), more=''):
    folder = fresh('exact' + more)
    data = noise(3)
    third = RATE                                    # a second
    wav(folder / 'whole/music' / (TOWN_TUNE + ' the town.wav'), data)
    wav(folder / 'says/music/a.wav', data)
    (folder / 'says/music/music.txt').write_text('# from the first second to the end of the second\r\n%s = a.wav ; from 1 ; to 2\r\n' % TOWN_TUNE.lower())
    wav(folder / 'itself/music' / (TOWN_TUNE.upper() + '.WAV'), data, loop=(third // 2, 2 * third - 1))
    rows = {'whole': (0, 3 * third), 'says': (third, 2 * third), 'itself': (third // 2, 2 * third)}

    def one(name):
        log, sound = run('exact%s-%s' % (more, name), 'wait 700\n', *with_mod(folder, name), program=program)
        return check_row(name, log, sound, endless(data, *rows[name], 11 * RATE), 10)

    found = dict(zip(rows, POOL.map(one, rows)))
    return 'ten seconds, %s: at most %.1f of 32768 beside the file' % (', '.join(rows), max(far for _, far in found.values()))


def kinds(program=(PROGRAM,), more=''):
    folder = fresh('kinds' + more)
    # whole waves in the part that repeats, so that the tone goes on for ever
    hertz = 500
    name = TOWN_TUNE
    wav(folder / '22050/music' / (name + '.wav'), tone(hertz, 2, 22050), 22050)
    wav(folder / '48000/music' / (name + '.wav'), tone(hertz, 2, 48000), 48000)
    wav(folder / '32000-one/music' / (name + '.wav'), tone(hertz, 2, 32000, 1), 32000, 1)
    wav(folder / '24bits/music' / (name + '.wav'), tone(hertz, 2), bits=24)
    wav(folder / '96000/music' / (name + '.wav'), tone(hertz, 2, 96000), 96000)
    ogg_folder = folder / 'ogg/music'
    ogg_folder.mkdir(parents=True)
    ogg(ogg_folder / (name + '.ogg'), tone(hertz, 3))
    (folder / 'tags/music').mkdir(parents=True)
    ogg(folder / 'tags/music' / (name + '.ogg'), tone(hertz, 3, 48000), 48000, tags=('LOOPSTART=48000', 'LOOPLENGTH=48000', 'TITLE=x'))
    names = sorted(path.name for path in folder.iterdir())

    def one(kind):
        log, sound = run('kinds%s-%s' % (more, kind), 'wait 560\n', *with_mod(folder, kind), program=program)
        row = tone(hertz, 8.2)
        frame = begins(log)[0][0]
        at = place_of(sound, row, round(frame * BLANK), 1200) if kind != 'ogg' else place_of(sound, row, round(frame * BLANK), 1200)
        gain = loudness(sound, row, at, 5 * RATE)
        rest = [sound[(at + k) * 2] - row[k * 2] * gain for k in range(RATE // 2, 8 * RATE)]
        wrong = math.sqrt(sum(x * x for x in rest) / len(rest)) / (8000 * gain / math.sqrt(2))
        worst = max(map(abs, rest))
        assert 0.97 < gain < 1.02 and wrong < 0.02 and worst < 600, '%s: gain %.3f, %.4f beside the tone, at most %d' % (kind, gain, wrong, worst)
        return 20 * math.log10(max(wrong, 1e-6))

    found = list(POOL.map(one, names))
    return ', '.join('%s %.0f dB' % pair for pair in zip(names, found)) + ' beside the pure tone, seams and all'


def mono():
    folder = fresh('mono')
    data = noise(3)
    wav(folder / 'mod/music' / (TOWN_TUNE + '.wav'), data)
    log, sound = run('mono', 'wait 100\nmono 1\nwait 300\n', *with_mod(folder))
    row = endless(data, 0, 3 * RATE, 12 * RATE)
    at = place_of(sound, row, round(begins(log)[0][0] * BLANK))
    first, last = 4 * RATE, 6 * RATE
    assert all(sound[(at + k) * 2] == sound[(at + k) * 2 + 1] for k in range(first, last)), 'the sides differ'
    far = max(abs(sound[(at + k) * 2] - (row[k * 2] + row[k * 2 + 1]) / 2 * 0.99) for k in range(first, last, 7))
    assert far < 120, 'not the middle of the two: %d' % far
    return 'both sides have the middle of the two'


def envelope(sound, at, count):
    """the loudest sample of each vertical blank"""
    return [max(map(abs, sound[int(at + i * BLANK) * 2:int(at + (i + 1) * BLANK) * 2])) for i in range(count)]


def fades():
    folder = fresh('fades')
    names = TOWN_TUNE, BATTLE_TUNE
    for name, hertz in zip(names, (441, 882)):
        wav(folder / 'mod/music' / (name + '.wav'), tone(hertz, 4))
    script = '''wait 60
say fades
music 0x10000
wait 200
say back
music 0x200000
wait 200
say stops
music 0x20000
wait 60
say other
music 0
wait 120
say again
music 0x40000
wait 60
'''
    log, sound = run('fades', script, *with_mod(folder))
    _, plain = run('fades-plain', script)
    marks = {name: int(frame) for frame, name in re.findall(r'\[ *(\d+)\] port play: (\w+)', log)}
    out = envelope(sound, marks['fades'] * BLANK, 200)
    theirs = envelope(plain, marks['fades'] * BLANK, 200)
    silent = next(i for i, level in enumerate(out) if level < 30)
    silent_plain = next(i for i in range(200) if max(theirs[i:i + 5]) < 30)
    assert all(a >= b - 60 for a, b in zip(out[2:silent], out[3:silent])), 'it does not fall evenly: %s' % out[:silent]
    assert abs(silent - silent_plain) < 25, 'silent after %d blanks, the original after %d' % (silent, silent_plain)
    back = envelope(sound, marks['back'] * BLANK, 200)
    assert max(back[-20:]) > 7500 and all(b >= a - 60 for a, b in zip(back[2:], back[3:])), 'it does not come back: %s' % back
    stops = envelope(sound, marks['stops'] * BLANK, 60)
    assert max(stops[4:]) == 0, 'it goes on after the stop: %s' % stops
    other = sound[int((marks['other'] + 20) * BLANK) * 2::2][:RATE]
    crossings = sum((a < 0) != (b < 0) for a, b in zip(other, other[1:]))
    assert abs(crossings - 2 * 882) < 6, 'another tone: %d' % crossings
    step = 2 * math.pi * 882 / RATE * 8000 * 1.9            # the steepest that both tones together are
    first = int(marks['fades'] * BLANK)
    jumps = [k for k in range(first, len(sound) // 2 - 1) if abs(sound[k * 2 + 2] - sound[k * 2]) > step]
    assert not jumps, '%d clicks, the first at %.3f s' % (len(jumps), jumps[0] / RATE)
    assert [name for _, name, _ in begins(log)] == [TOWN_TUNE, BATTLE_TUNE, TOWN_TUNE], begins(log)
    return 'out in %d blanks (the original %d), and back; stopped and changed, without a click' % (silent, silent_plain)


def sounds():
    """the effects have their voices and their echo as ever"""
    folder = fresh('sounds')
    names = re.findall(r'(?m)^(tune-\S+)$', subprocess.run([PROGRAM, '--list-music'], stdout=subprocess.PIPE).stdout.decode('latin1'))
    wav(folder / 'mod/music/silence.wav', bytes(4 * RATE))
    (folder / 'mod/music/music.txt').write_text('%s = silence.wav\n' % ', '.join(names))
    script = 'wait 30\n' + ''.join('sound %d\nwait 25\n' % number for number in (1, 2, 3, 0x16, 5, 9, 12, 20, 4)) + 'press triangle\nwait 60\npress down\nwait 20\npress circle\nwait 90\n'
    _, sound = run('sounds', script, *with_mod(folder))
    # the game's own switch "BGM OFF": bit 1 of sndFlags, before the first tune
    _, plain = run('sounds-off', script, '--poke=5:%s:1=1' % address_of('sndFlags'))
    assert len(sound) == len(plain), 'not as long'
    different = sum(a != b for a, b in zip(sound, plain))
    loudest = max(map(abs, plain[len(plain) // 3:]))
    far = max(abs(a - b) for a, b in zip(sound, plain))
    assert loudest > 1000 and far <= 1, '%d samples differ, by %d at most; the effects are as loud as %d' % (different, far, loudest)
    return 'nine sounds and a menu: the same as with the music switched off (at most %d of 32768 beside it), peak %d' % (far, loudest)


def address_of(name):
    return next(line.split()[1] for line in Path('port/names.txt').read_text().splitlines() if line.startswith('V ') and line.endswith(' ' + name))


# ===== The disc =====

def disc():
    folder = fresh('disc')
    for name, hertz in ('disc-WAOP-1', 441), ('disc-M00-3', 882), ('disc-E00-1', 1764):
        wav(folder / 'mod/music' / (name + '.wav'), tone(hertz, 20))
    script = '''let tune : sndTracks+$at:s2
let state : sndTracks+$more:s2
wait 10
music 0x20000
wait 180
$ask
until state >= 6 max 60
say begins
until tune < 0 max 9000
say ends
wait 60
'''.replace('$more', '%d').replace('$at', '%d').replace('$ask', '%s')
    asks = {'music': (0, 8, 'music 0x80004'), 'voice': (0x14, 0x1C, 'sound 0x80001')}

    def one(job):
        name, on = job
        log, sound = run('disc-%s-%s' % (name, on), script % asks[name], *(with_mod(folder) if on else []))
        volume = [int(n) for n in re.findall(r'SsSetSerialVol\( 0, (\d+)', log[:log.index('play: begins')])][-1]
        return [int(re.search(r'\[ *(\d+)\] port play: ' + word, log)[1]) for word in ('begins', 'ends')], sound, begins(log), volume

    jobs = [(name, on) for name in asks for on in (0, 1)]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    words = []
    for name, hertz in ('music', 882), ('voice', 1764):
        (times, plain, _, _), (mine, sound, began, volume) = found[name, 0], found[name, 1]
        assert times == mine, '%s: at frames %s, the original at %s' % (name, mine, times)
        out, theirs = (envelope(data, times[0] * BLANK, times[1] - times[0] + 50) for data in (sound, plain))
        loud = [i for i, level in enumerate(out) if level > 1000]
        heard = [i for i, level in enumerate(theirs) if level > 60]
        level, wanted = out[loud[len(loud) // 2]], 8000 * volume / 127
        assert abs(loud[0] - heard[0]) < 20 and loud[-1] <= mine[1] - mine[0] + 6, '%s: sounds from %d to %d, the original from %d to %d' % (
            name, loud[0], loud[-1], heard[0], heard[-1])
        assert 0.96 * wanted < level < 1.02 * wanted, '%s: as loud as %d, and the game wants %d' % (name, level, wanted)
        words.append('%s: %.1f s as the original\'s, at %d of 127' % (name, (mine[1] - mine[0]) / 59.94, volume))
    log, sound = run('disc-loop', 'wait 10\nmusic 0x20000\nwait 180\nmusic 0x80000\nwait 9000\n', *with_mod(folder))
    assert [name for _, name, _ in begins(log)] == ['disc-WAOP-1'] * 2, begins(log)
    first = int(begins(log)[0][0] * BLANK)
    out = envelope(sound, first, 1250)
    assert max(out[1210:1240]) < 40 < 6000 < out[600], 'a file that is shorter than the track: silence after it: %s' % out[1180:1240:8]
    second = begins(log)[1][0]
    assert max(envelope(sound, (second + 10) * BLANK, 20)) > 6000, 'it does not begin again'
    return '; '.join(words) + '; the one that repeats begins again after %.1f s, and a shorter file is followed by silence' % ((second - begins(log)[0][0]) / 59.94)


# ===== The game does what it does =====

BATTLE = '''wait 60
random 3
battle 1 1
menu
heal lasting
let i = 3
loop 6
    try health i 1
    let i = i + 1
end
fight max 9000
until running !& 0x60000000 max 1500
wait 200
random 5
battle 30 2
menu
wait 100
dump $name.ram
'''


def all_pieces():
    return re.findall(r'(?m)^((?:tune|disc)-\S+)$', subprocess.run([PROGRAM, '--list-music'], stdout=subprocess.PIPE).stdout.decode('latin1'))


def quiet_log(log):
    """without what only the mod and the paths say"""
    return [line for line in log.splitlines() if not re.search('^    0x|music: |mods: |drawing: |disc/|card[12]?[: ]|build/port|rows: |memory ', line)]


def same_words(a, b):
    return sum(x != y for x, y in zip(memoryview(a).cast('I'), memoryview(b).cast('I')))


def battle():
    folder = fresh('battle')
    data = tone(441, 3)
    wav(folder / 'mod/music/all.wav', data)
    (folder / 'mod/music/music.txt').write_text('%s = all.wav\n' % ', '.join(all_pieces()))
    jobs = ('battle-on', with_mod(folder)), ('battle-off', []), ('battle-again', [])
    found = list(POOL.map(lambda job: run(job[0], BATTLE, *job[1], save=LATE, limit=400), jobs))
    logs = [quiet_log(log) for log, _ in found]
    assert logs[1] == logs[2], 'the game itself does not do the same twice'
    different = [(a, b) for a, b in zip(logs[0], logs[1]) if a != b]
    assert logs[0] == logs[1], 'another course: %d and %d lines, %s' % (len(logs[0]), len(logs[1]), different[:2])
    rams = [(OUT / (name + '.ram')).read_bytes() for name, _ in jobs]
    words = same_words(rams[0], rams[1]), same_words(rams[1], rams[2])
    assert words[0] <= words[1] + 40, '%d words of the memory differ, and %d without a mod' % words
    order = [name for _, name, _ in begins(found[0][0])]
    assert order[1:3] == [BATTLE_TUNE, WON_TUNE] and order[3] == order[0] and order[4] == BATTLE_TUNE, order
    assert len(found[0][1]) == len(found[1][1])
    return 'the map, a battle, its end, the map from its beginning as the original, a battle; the same %d lines of calls, %d words of 2 MB differ (%d in two runs without)' % (
        len(logs[0]), *words)


def same():
    """everything the port notes about the game, in the field, and the random numbers"""
    folder = fresh('same')
    wav(folder / 'mod/music' / (TOWN_TUNE + '.wav'), tone(441, 3))
    script = 'wait 60\nmonkey 1500 7\ndump $name.ram\n'
    (log, sound), (plain_log, plain) = POOL.map(lambda job: run(job[0], script, *job[1]), (('same-on', with_mod(folder)), ('same-off', [])))
    assert begins(log) and quiet_log(log) == quiet_log(plain_log), 'another course'
    words = same_words(*((OUT / name).read_bytes() for name in ('same-on.ram', 'same-off.ram')))
    assert words <= 40 and len(sound) == len(plain) and sound != plain, '%d words' % words
    return '1500 frames of any button: the same calls, %d words of the memory differ' % words


def record(title, *options, program=PROGRAM, wave=True, scene='field'):
    path = OUT / (title + '.record')
    statetests.OUT = OUT
    name, at, count = statetests.AGAIN[scene]
    code, log = statetests.play(title, name, '--state-test=%d:%d' % (at, count), '--state-record=%s' % path, '--wav=%s' % path.with_suffix('.wav'), *options, program=program)
    assert code == 0 and path.exists(), '%s: exit %d' % (title, code)
    return path, log


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    folder = fresh('before')
    patch = patches.ppf1(patches.Disc().raw_changes('EXE/WILDARMS.EXE', [mods.item_name()]))
    (folder / 'berry.ppf').write_bytes(patch)
    scripts = {'field': ('wait 60\nmonkey 1500 7\ndump $name.ram\n', TOWN), 'battle': (BATTLE, LATE)}
    jobs = [(name, who, options) for name in scripts for who, options in (('old', []), ('new', []), ('patch', ['--mods=%s' % folder, '--mod=berry.ppf']))]

    def one(job):
        name, who, options = job
        script, save = scripts[name]
        log, sound = run('before-%s-%s' % (name, who), script, *options, save=save, limit=400, program=(old if who == 'old' else PROGRAM,))
        return quiet_log(log), sound.tobytes(), (OUT / ('before-%s-%s.ram' % (name, who))).read_bytes()

    found = dict(zip([job[:2] for job in jobs], POOL.map(one, jobs)))
    most = 0
    for name in scripts:
        for who in 'new', 'patch':
            a, b = found[name, 'old'], found[name, who]
            assert a[0] == b[0], '%s, %s: another log' % (name, who)
            assert a[1] == b[1], '%s, %s: another sound' % (name, who)
        most = max(most, same_words(found[name, 'new'][2], found[name, 'patch'][2]))
    assert most < 800, '%d words of the memory' % most          # the two programs have other addresses of ours in it: quickbattle.py leaves those out
    quickbattle.POOL, quickbattle.OUT = POOL, OUT
    memory = quickbattle.before()
    # a state of both programs, part by part
    (a, _), (b, _) = POOL.map(lambda job: record(job[0], program=job[1]), (('before-state-old', old), ('before-state-new', PROGRAM)))
    a, b = statetests.read_record(a)[0], statetests.read_record(b)[0]
    wrong = {part: statetests.words_differ(a[part], b[part]) for part in a if part in b and a[part] != b[part]}
    leftovers = wrong.pop('memory', 0)
    assert set(a) == set(b) and leftovers < 200 and not wrong, 'the parts of a state: %s, %s' % (set(a) ^ set(b), wrong)
    return 'the field and a battle, also with a patch: the same sound to the sample, the same calls; a state has the same %d parts (%d words of the memory differ); memory and video memory: %s' % (
        len(a), leftovers, memory)


# ===== The files of a mod =====

def check(folder, program=(PROGRAM,)):
    done = subprocess.run(['timeout', '300', *program, '--mods=%s' % folder, '--check-mods'], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    return done.stdout.decode('utf-8', 'replace').replace('\r', ''), done.stderr.decode('utf-8', 'replace').replace('\r', '')


def text():
    folder = fresh('text')
    data = tone(441, 3)
    wav(folder / 'mod/music/one.wav', data)
    wav(folder / 'mod/music/two words; and = signs.wav', data)
    wav(folder / 'mod/music' / (WON_TUNE + '.wav'), data)
    wav(folder / 'mod/music/nobody.wav', data)
    lines = ['\ufeff# a comment', 'loudness 50', '', '%s = one.wav;from 0.5;to 2.5' % TOWN_TUNE, '%s,%s = "Two Words; and = signs.wav" ; once ; loudness 120' % (BATTLE_TUNE, RUN_TUNE),
             'disc-m00-3 = one.wav', 'nonsense', 'tune-123 = one.wav', '%s = gone.wav' % BATTLE_TUNE, '%s = one.wav ; faster 3' % BATTLE_TUNE, 'x = ../one.wav',
             'loudness 5000', '= one.wav', 'disc-M00-4 = one.wav ; from 2 ; to 1']
    (folder / 'mod/music/music.txt').write_text('\r\n'.join(lines), encoding='utf-8')
    said, log = check(folder)
    twice = 'two words; and = signs.wav, 3.0 s, loudness 120'
    wanted = {TOWN_TUNE: 'one.wav, 3.0 s, repeats from 0.500 to 2.500, loudness 50', BATTLE_TUNE: twice, RUN_TUNE: twice, 'disc-M00-3': 'one.wav, 3.0 s, loudness 50',
              WON_TUNE: WON_TUNE + '.wav, 3.0 s, repeats from 0.000 to 3.000, loudness 50', 'disc-M00-4': 'one.wav, 3.0 s, repeats from 0.000 to 3.000, loudness 50'}
    for name, words in wanted.items():
        assert '  %s: %s\n' % (name, words) in said, '%s: %s, not in\n%s' % (name, words, said)
    wrong = [int(n) for n in re.findall(r'music\.txt, line (\d+) cannot be played', log)]
    assert wrong == [7, 8, 9, 10, 11, 12] and '6 of its sound files or lines' in said, '%s\n%s\n%s' % (wrong, log, said)
    return '%d pieces as they were said, %d wrong lines told' % (len(wanted), len(wrong))


def broken(program=(PROGRAM,), more=''):
    folder = fresh('broken' + more)
    good = ogg(fresh('broken-source' + more) / 'good.ogg', noise(6)).read_bytes()
    files = {'cut': good[:len(good) // 2], 'head': good[:3000], 'empty': b'', 'text': b'no sound at all ' * 100, 'middle': good[:20000] + bytes(3000) + good[23000:]}
    for name, data in files.items():
        path = folder / name / 'music' / (TOWN_TUNE + '.ogg')
        path.parent.mkdir(parents=True)
        path.write_bytes(data)
    for end, data in ('mp3', b'ID3' + bytes(5000)), ('flac', b'fLaC' + bytes(5000)):
        (folder / end / 'music').mkdir(parents=True)
        (folder / end / 'music' / (TOWN_TUNE + '.' + end)).write_bytes(data)
    said, _ = check(folder, program)
    plain = run('broken%s-plain' % more, 'wait 600\n', program=program)[1]

    def one(name):
        log, sound = run('broken%s-%s' % (more, name), 'wait 600\n', *with_mod(folder, name), program=program)
        return begins(log), sound

    names = [*files, 'mp3', 'flac']
    words = []
    for name, (began, sound) in zip(names, POOL.map(one, names)):
        about = re.search(r'(?m)^%s\n((?:  .*\n?)*)' % name, said)[1]
        if name in ('head', 'empty', 'text', 'mp3', 'flac'):
            assert not began and sound == plain, '%s: the original does not play as ever' % name
            assert "the game's own music plays" in about, '%s: %s' % (name, about)
        elif began:                                 # what there is of it plays
            assert max(envelope(sound, 500 * BLANK, 60)) > 500, '%s: silence' % name
        words.append('%s: %s' % (name, 'its part plays' if began else 'the original'))
    return ', '.join(words)


STB = '-DSTB_VORBIS_NO_PUSHDATA_API -DSTB_VORBIS_NO_INTEGER_CONVERSION -DSTB_VORBIS_NO_COMMENTS -DSTB_VORBIS_MAX_CHANNELS=2 -DNDEBUG'.split()


def hostile():
    assert ' '.join(STB) in Path('port/Makefile').read_text(), 'other flags than the Makefile\'s'
    program = '/tmp/soundfile_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O1', '-g', '-w', '-fsanitize=address,undefined', '-fno-sanitize-recover=all', *STB, '-o', program,
                    'port/tests/soundfile_test.c', *('port/sys/%s.c' % name for name in ('soundfile', 'modfiles', 'zipfile', 'inflate')), 'port/stb/stb_vorbis.c', '-lm'], check=True)
    folder = fresh('hostile')
    data = noise(4)
    files = [ogg(folder / 'usual.ogg', data, tags=('LOOPSTART=44100', 'LOOPLENGTH=100000')), ogg(folder / 'best.ogg', data, quality=10), ogg(folder / 'least.ogg', data, quality=-1),
             ogg(folder / 'one.ogg', data, 22050, 1), wav(folder / 'plain.wav', data, loop=(10, 100000)), wav(folder / 'bits.wav', data[:50000], bits=24)]
    for path in files:
        done = subprocess.run([program, 'places', path, '3', '1000'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        assert done.returncode == 0, '%s: %s' % (path, done.stdout.decode()[-300:])
    count = int(os.environ.get('COUNT', 5000))

    def one(seed):
        done = subprocess.run(['timeout', '1000', program, 'broken', str(seed), str(count), str(folder / ('temp%d' % seed)), *map(str, files)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        assert done.returncode == 0, 'seed %d: exit %d\n%s' % (seed, done.returncode, done.stdout.decode('latin1')[-2000:])
        return done.stdout.decode('latin1').splitlines()[-1]

    return '%d of %d kinds; the last words: %s' % (count * 5, len(files), list(POOL.map(one, range(1, 6)))[-1])


def order():
    folder = fresh('order')
    one, two = tone(441, 3), tone(882, 3)
    wav(folder / 'a/music' / (TOWN_TUNE + '.wav'), one)
    wav(folder / 'b/music' / (TOWN_TUNE + '.wav'), two)
    (folder / 'berry.ppf').write_bytes(patches.ppf1(patches.Disc().raw_changes('EXE/WILDARMS.EXE', [mods.item_name()])))
    words = []
    for names, hertz in (('a', 'berry.ppf', 'b'), 882), (('b', 'a'), 441):
        log, sound = run('order-' + names[0], 'wait 300\n', *with_mod(folder, *names))
        part = sound[(begins(log)[0][0] + 60) * 736 * 2::2][:RATE]
        crossings = sum((x < 0) != (y < 0) for x, y in zip(part, part[1:]))
        assert abs(crossings - 2 * hertz) < 6, '%s: another file: %d' % (names, crossings)
        words.append('%s: %s' % (', '.join(names), names[-1]))
    return '; '.join(words)


# ===== With the rest of the port =====

def states(program=(PROGRAM,), more=''):
    folder = fresh('states' + more)
    data = noise(7)
    wav(folder / 'mod/music' / (TOWN_TUNE + '.wav'), data)
    row = endless(data, 0, 7 * RATE, 40 * RATE)
    kept = {}
    for name, options in ('with', with_mod(folder)), ('without', []):
        kept[name] = fresh('states-kept%s-%s' % (more, name))
        log, sound = run('states-keep%s-%s' % (more, name), 'wait 300\nsay kept\n' + mods.STATES + 'press cross\nwait 4\n', '--states=%s' % kept[name], *options, program=program)
        assert (kept[name] / 'state-01.wastate').exists(), name + ': not kept'
    began, now = begins(run('states-when' + more, 'wait 300\nsay kept\n', *with_mod(folder), program=program)[0])[0][0], None
    ways = [(a, b) for a in kept for b in ('with', 'without')]

    def one(way):
        state, on = way
        copy = OUT / ('states-%s%s-%s' % (state, more, on))
        shutil.rmtree(copy, ignore_errors=True)
        shutil.copytree(kept[state], copy)
        # another place in the same music, so that going on there would show
        log, sound = run('states-%s%s-in-%s' % (state, more, on), 'wait 500\n' + mods.TAKE + 'wait 400\n', '--states=%s' % copy, *(with_mod(folder) if on == 'with' else []), program=program)
        assert 'is taken up' in log, '%s: not taken up' % (way,)
        return log, sound

    words = []
    for way, (log, sound) in zip(ways, POOL.map(one, ways)):
        began = begins(log)
        if way[1] == 'without':
            assert not began and max(map(abs, sound[-RATE * 4:])) > 500, '%s: %s' % (way, began)
            continue
        frame, name, second = began[-1]
        assert name == TOWN_TUNE and len(began) == 2, began
        # it goes on at that second of the piece: the row from there is in the sound. From four seconds later on: first the menu's tones
        # are in it, and the echo of the original where that was heard before
        start = round((second + 4) * RATE)
        at = place_of(sound, row[start * 2:], round(frame * BLANK) + 4 * RATE, 3000)
        far = farthest(sound, row[start * 2:], at, 4000, 2 * RATE, loudness(sound, row[start * 2:], at, 2 * RATE))
        assert far < (2.5 if way[0] == 'with' else 6) and 4.9 < second < 7, '%s: from %.2f s on, %.1f beside it' % (way, second, far)
        words.append('%s the file: from %.2f s on' % (way[0], second))
    if more:
        return 'a state made ' + ', '.join(words)
    path, _ = record('states-again', *with_mod(folder))
    path.unlink()
    good, said = statetests.one_again(('field', 0))
    code, log = statetests.play('states-twice', 'field', '--state-test=1500:600', '--wav=%s' % (OUT / 'states-twice.wav'), *with_mod(all_folder()))
    memory, others = statetests.differences(log)
    noises = statetests.compare_sounds(statetests.first_sounds(log, OUT / 'states-twice.wav'), statetests.second_sounds(log, OUT / 'states-twice.wav'))
    assert good and code == 0 and begins(log.replace('sys ', 'snd ')) is not None and not others and not memory, 'played twice: %s %s %s' % (said, others, memory)
    # the port sets the file down between two samples of its own fade: only the first twelve milliseconds after it may differ
    assert noises and noises[0][2] <= 2 * 1300, 'played twice, the sound: %s' % noises
    return 'a state made ' + ', '.join(words) + '; played twice it is the same game, and the same sound after %d samples' % (noises[0][2] // 2)


def all_folder():
    """a mod with a file for every tune"""
    folder = OUT / 'every'
    if not (folder / 'mod/music/music.txt').exists():
        fresh('every')
        wav(folder / 'mod/music/all.wav', noise(5))
        (folder / 'mod/music/music.txt').write_text('%s = all.wav\n' % ', '.join(all_pieces()))
    return folder


def speed():
    folder = fresh('speed')
    data = noise(4)
    wav(folder / 'mod/music' / (TOWN_TUNE + '.wav'), data)
    wav(folder / 'mod/music' / (BATTLE_TUNE + '.wav'), data)
    row = endless(data, 0, 4 * RATE, 40 * RATE)
    log, sound = run('speed-field', 'wait 60\npress r3\nwait 2400\n', '--fast-forward=4', *with_mod(folder))
    assert len(sound) // 2 < 1000 * 736, 'it was not faster: %d s' % (len(sound) / 2 / RATE)
    first = begins(log)[0][0]
    at = place_of(sound, row, round(first * BLANK), 4000)
    gain = loudness(sound, row, at, 6 * RATE)
    count = len(sound) // 2 - at - 100
    far = farthest(sound, row, at, 1500, count, gain)
    assert far < 2.5, 'fast forward: %.1f beside the file' % far
    # a battle has sounds over its tune: the file is where it should be when it fits there far better than anywhere near
    long = noise(60, seed=2)
    wav(folder / 'battle/music' / (BATTLE_TUNE + '.wav'), long)
    log, sound = run('speed-battle', BATTLE.split('battle ')[0] + 'battle 1 1\nmenu\nheal lasting\nfight max 5000\n', '--battle-speed=4', '--mods=%s' % folder,
                     '--mod=battle', save=LATE, limit=400)
    first = begins(log)[0][0]
    shifts = []
    for second in 1, 5:
        near = round(first * BLANK + second * RATE)
        points = [(k, long[(second * RATE + k) * 2]) for k in range(0, RATE, 11)]
        fits = [sum(sound[(near + shift + k) * 2] * value for k, value in points) for shift in range(-1200, 1200)]
        best = max(range(len(fits)), key=lambda i: fits[i])
        rest = max(abs(value) for i, value in enumerate(fits) if abs(i - best) > 40)
        assert fits[best] > 2 * rest, 'a battle at 4 x: the file is not there after %d s (%.1f)' % (second, fits[best] / rest)
        shifts.append(best)
    assert shifts[0] == shifts[1], 'a battle at 4 x: the file is %d samples from its pace' % (shifts[1] - shifts[0])
    return '4 x for %.1f s: the file sample for sample (%.1f beside it); in a battle at 4 x at its own pace too' % (count / RATE, far)


def page():
    folder = fresh('page')
    data = tone(441, 2)
    wav(folder / 'Music of a friend/music' / (TOWN_TUNE + '.wav'), data)
    wav(folder / 'Music of a friend/music/all.wav', data)
    (folder / 'Music of a friend/music/music.txt').write_text('%s = all.wav\n' % ', '.join(all_pieces()[:9]))
    (folder / 'Two that fail/music').mkdir(parents=True)
    (folder / 'Two that fail/music' / (TOWN_TUNE + '.mp3')).write_bytes(bytes(3000))
    (folder / 'Two that fail/music' / (WON_TUNE + '.ogg')).write_bytes(b'OggS')
    wav(folder / 'Two that fail/music' / (BATTLE_TUNE + '.wav'), data)
    go = 'shot %s\n'
    names = 'page-list', 'page-friend', 'page-fail'
    script = 'wait 60\n' + mods.PAGE + go % (OUT / 'page-list.png') + 'press cross\nwait 4\n' + go % (OUT / 'page-friend.png')
    script += 'press circle\nwait 4\npress down\nwait 4\npress cross\nwait 4\n' + go % (OUT / 'page-fail.png')
    run('page', script, '--mods=%s' % folder, '--settings=%s' % (fresh('page-settings') / 'settings.txt'))
    compare.sheet(OUT / 'sheet-page.png', 3, *(OUT / (name + '.png') for name in names))
    return 'look at %s' % (OUT / 'sheet-page.png')


# ===== By the clock =====

def cost():
    program = '/tmp/soundfile_fast'
    subprocess.run(['gcc', '-m32', '-msse2', '-mfpmath=sse', '-std=gnu11', '-O2', '-w', *STB, '-o', program, 'port/tests/soundfile_test.c', 'port/sys/soundfile.c',
                    'port/stb/stb_vorbis.c', '-lm'], check=True)
    folder = fresh('cost')
    path = ogg(folder / 'long.ogg', noise(60), quality=7)
    said = subprocess.run([program, 'info', path], stdout=subprocess.PIPE).stdout.decode()
    import time
    start = time.monotonic()
    subprocess.run([program, 'places', path, '1', '0'], stdout=subprocess.PIPE, check=True)
    took = time.monotonic() - start
    return 'a minute of Ogg Vorbis is decoded in %.0f ms, %.2f %% of one core; reading it takes %s bytes' % (took * 1000, took / 60 * 100, re.search(r'memory (\d+)', said)[1])


def device():
    folder = fresh('device')
    data = noise(5)
    wav(folder / 'mod/music' / (TOWN_TUNE + '.wav'), data)
    ogg(fresh('device-ogg') / 'x.ogg', data)
    (folder / 'ogg/music').mkdir(parents=True)
    shutil.copy(OUT / 'device-ogg/x.ogg', folder / 'ogg/music' / (TOWN_TUNE + '.ogg'))
    row = endless(data, 0, 5 * RATE, 40 * RATE)
    words = []
    for title, busy in ('device', 0), ('device-busy', 6):
        others = [subprocess.Popen([sys.executable, '-c', 'while 1: pass']) for _ in range(busy)]
        raw = OUT / (title + '.raw')
        env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='disk', SDL_DISKAUDIOFILE=str(raw))
        try:
            log, sound = run(title, 'wait 900\n', *with_mod(folder), env=env, fast=())
        finally:
            for other in others:
                other.kill()
                other.wait()
        theirs = array('h', raw.read_bytes())
        raw.unlink()
        at = place_of(sound, row, round(begins(log)[0][0] * BLANK), 30000)
        count = len(sound) // 2 - at - 100
        far = farthest(sound, row, at, 1500, count, loudness(sound, row, at, 8 * RATE))
        assert far < 2.5 and count > 13 * RATE, '%s: %.1f beside the file in %.1f s' % (title, far, count / RATE)
        middle = sound[(at + 5 * RATE) * 2:(at + 6 * RATE) * 2].tobytes()
        assert middle in theirs.tobytes(), title + ': the device got something else'
        words.append('%s%.1f s without a gap' % ('beside %d busy processes ' % busy if busy else '', count / RATE))
    return ', '.join(words)


def lost():
    folder = fresh('lost')
    wav(folder / 'mod/music/disc-M00-3.wav', tone(882, 20))
    script = '''let tune : sndTracks:s2
let state : sndTracks+8:s2
wait 10
music 0x20000
wait 60
music 0x80004
until state >= 6 max 60
say begins
until tune < 0 max 900
say ends
'''
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='alsa')
    times = []
    for on in 1, 0:
        log, _ = run('lost-%d' % on, script, *(with_mod(folder) if on else []), env=env, fast=())
        a, b = (int(re.search(r'\[ *(\d+)\] port play: ' + word, log)[1]) for word in ('begins', 'ends'))
        times.append((b - a) / 59.94)
    assert abs(times[0] - times[1]) < 0.3, times
    return 'the track ends after %.2f s, the original after %.2f' % tuple(times)


# ===== The other programs =====

def other_program(name, program, env=None):
    os.environ.update(env or {})
    words = [function((*program,), '-' + name) for function in (exact, kinds, broken, states)]
    # sound for sound what the program for Linux makes, of an Ogg Vorbis with another rate too
    folder = all_folder()
    (folder / 'second/music').mkdir(parents=True, exist_ok=True)
    ogg(folder / 'second/music' / (TOWN_TUNE + '.ogg'), noise(6), 48000)
    script = 'wait 200\nmusic 0x10000\nwait 100\nmusic 0\nwait 200\nmusic 0x20000\nmusic 0x80004\nwait 300\n'
    here, there = (run('%s-%s' % (name, who), script, *with_mod(folder, 'mod', 'second'), program=by)[1] for who, by in (('linux', (PROGRAM,)), ('there', program)))
    assert here == there, 'another sound than on Linux, from sample %d of %d on' % (next((i for i, (a, b) in enumerate(zip(here, there)) if a != b), -1), len(here))
    lists = [subprocess.run([*by, '--list-music'], stdout=subprocess.PIPE).stdout.replace(b'\r', b'') for by in ((PROGRAM,), program)]
    assert lists[0] == lists[1], 'another list'
    return 'the sound and the list are those of Linux; ' + '; '.join(words)


def windows():
    if not shutil.which('wine') or not Path(WINDOWS).exists():
        return 'left out: it needs the image wildarms-wine and the program for Windows'
    env = dict(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    os.environ.update(env)
    subprocess.run(['wineboot', '-i'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return other_program('windows', ('wine', WINDOWS))


def wasm():
    if not Path(WASM).exists():
        return 'left out: no %s' % WASM
    return other_program('wasm', (WASM,))


CHECKS = (list_, exact, kinds, mono, fades, sounds, disc, battle, same, before, text, broken, hostile, order, states, speed, page, cost, device, lost, windows, wasm)


def main(names):
    OUT.mkdir(parents=True, exist_ok=True)
    mods.disc = patches.Disc()
    failed = done = 0
    for one in CHECKS:
        name = one.__name__.rstrip('_')
        if names and not any(name.startswith(start) for start in names):
            continue
        done += 1
        try:
            print('%-9sok: %s' % (name, one()), flush=True)
        except AssertionError as error:
            failed += 1
            print('%-9sFAILS: %s' % (name, error), flush=True)
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
