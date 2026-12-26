#!/usr/bin/env python3
"""othermusic.py -- music from the disc of another game (port/sys/othermusic.c, seqplay.c, otherxa.c, otherimage.c); three minutes

    port/pk port/tests/othermusic.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. All but the last use a tiny disc that is made here, of a game that does not exist: its
instruments and tunes are this file's own. othermusic_test.c makes the pieces with nothing of the port around it.

    made        a pack with a head, three parts without one, a tune that is not packed: the notes have their pitch, and are as long as the units and beats say
    seam        what is behind the end of the repeat is what is behind its beginning, and it plays at the loudness that was asked for
    sound       volume, sides, a bend, a vibrato, a new tempo, two tones on one key, a tune that ends
    packed      a tune that is packed with places in what came before gives the same as one that is not
    recorded    recorded sound: its channel only, its pitch, its sides, its rates, what repeats
    images      an .iso and an image in a .zip, packed or not, give the same
    wrong       no image, half of one, no such file, no such place, no such tune: said in words
    hostile     thousands of damaged discs, in a program with the compiler's guards
    mod         the port itself: a mod.txt that names all these pieces, and --mod-music makes the same of them
    windows     (image wildarms-wine) the same samples from the program for Windows
    wasm        (after make -C port WASM=1) the same from the 64-bit program
    disc        only with the real one, WA2=FILE or wa2/disc1.bin: every piece of port/mods/wild-arms-2-music can be made, none has a seam, what two of them
                last by the notes, and a battle of this game with it is as loud as without

What it writes goes to build/port/othermusic/ (never into git: with the real disc it is others' music).
"""
import math
import os
import re
import shutil
import struct
import subprocess
import sys
import zipfile
from array import array
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import music                                        # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = Path('build/port/othermusic')
WA2 = Path(os.environ.get('WA2', 'wa2/disc1.bin'))
WAVCHECK = 'build/port/tools/wavcheck'
TEST = '/tmp/othermusic_test'
SOURCES = ['port/tests/othermusic_test.c',
           *('port/sys/%s.c' % name for name in ('othermusic', 'otherxa', 'seqplay', 'otherimage', 'modfiles', 'zipfile', 'inflate'))]
RATE = 44100
LEVEL = -18.0                                       # LUFS, what the pieces are to have here
MOD = 'Music of nowhere'
BOOT = 'TEST_001.23'


# ===== A tiny disc =====

OWN = 1575.0                                        # hertz of the only sample at its own pitch: 28 samples, 14 up and 14 down
KEY = 60                                            # there
BANK, SAMPLES, TUNES = 0x860, 0xF60, 0x29E0         # in PARTS.BIN: not at the beginning of a sector


def packed(data, back=False):
    """as the makers of both games pack; back: with places in what came before, where the last bytes come again"""
    out, at = bytearray(struct.pack('<I', len(data))), 0
    while at < len(data):
        kinds, items = 0, bytearray()
        for bit in range(8):
            if at == len(data):
                break
            best = (0, 0)
            if back:
                for far in range(1, min(at, 4000) + 1):
                    n = 0
                    while n < 18 and at + n < len(data) and data[at + n] == data[at + n - far]:
                        n += 1
                    best = max(best, (n, -far))
            if best[0] >= 3:
                place = (0xFEE + at + best[1]) % 4096
                items += bytes([place & 0xFF, place >> 4 & 0xF0 | best[0] - 3])
                at += best[0]
            else:
                kinds |= 1 << bit
                items.append(data[at])
                at += 1
        out.append(kinds)
        out += items
    return bytes(out)


def wait(units):
    out = [units & 0x7F]
    while units > 0x7F:
        units >>= 7
        out.insert(0, units & 0x7F | 0x80)
    return bytes(out)


def tune(events, beats=120, units=480, volume=100):
    """events: (bytes, units to wait after them)"""
    head = struct.pack('<BBHHHI4s', 100, 0, units, beats, 0, 0, b'SSsq')
    channels = b''.join(bytes([0, n, 0, volume, 64, 0, 0, 0, 0, 0, 64, 0, 16, 0, 0, 0]) for n in range(16))
    return head + channels + b''.join(bytes(what) + wait(after) for what, after in events) + b'\xFF\x2F\x00'


def key(number, units, channel=0, hard=127):
    return [((0x90 | channel, number, hard), units), ((0x90 | channel, number, 0), 0)]


FROM, TO = [((0xB0, 99, 20), 0)], [((0xB0, 99, 30), 0)]


def bank():
    """instrument 0: a plain tone; 1: the same with vibrato; 2: two tones on one key, a fifth apart; 3: a hole; 4: one tone for each key; 5: 0 with echo"""
    def tone(own=KEY, flags=1, wave=0):
        return struct.pack('<BBBbHHHBBBBBB', 0, 127, own, 0, 0, 0x80FF, 0x5FC0, 0, 100, 64, 2, wave, flags)

    instruments = [bytes([0, 127, 64, 0, 2, 0, 0, 0]) + tone(), bytes([0, 127, 64, 0, 2, 0, 0, 0]) + tone(flags=0x21, wave=0),
                   bytes([0x81, 127, 64, 0, 2, 0, 0, 0]) + tone() + tone(KEY - 7), None, bytes([0xFF, 127, 64, 0, 2, 0, KEY, 0]) + tone() + tone(KEY + 1),
                   bytes([0, 127, 64, 0, 2, 0, 0, 0]) + tone(flags=0x81)]
    places, body = [], b''
    for one in instruments:
        places.append(0xFFFF if one is None else 2 + 2 * len(instruments) + len(body))
        body += one or b''
    programs = struct.pack('<H%dH' % len(places), len(places) - 1, *places) + body
    touch = bytes(2) + bytes(range(128))
    waves = struct.pack('<HH', 0, 4) + bytes(round(127.5 + 127.5 * math.sin(2 * math.pi * i / 60)) for i in range(60))
    at = 0x80
    head = struct.pack('<II4x4sIIIII', 0, 32, b'SShd', at, at + len(programs), at + len(programs) + len(touch), 0xFFFFFFFF, 0xFFFFFFFF)
    out = head.ljust(at, b'\0') + programs + touch + waves
    return out + bytes(-len(out) % 16)


def samples():
    data = bytes([2, 7]) + bytes([0x77] * 7) + bytes([0x99] * 7)              # goes round by itself
    return data + data


def sound_set(tunes):
    lists, places = b'', []
    for one in tunes:
        places.append(16 + len(lists))
        lists += one + bytes(-len(one) % 4)
    lists = struct.pack('<4I', *(0x80100000 + place for place in (places + [places[0]] * 4)[:4])) + lists
    return bank(), samples(), lists


def pack(tunes):
    """a set as it lies on a disc: a head with places in the console's memory, instruments, samples, tunes"""
    head, body, lists = sound_set(tunes)
    places = [0x20, 0x20 + len(head), 0x20 + len(head) + len(body)]
    data = struct.pack('<8I', *(0x80140000 + place for place in places + [places[-1] + len(lists)] * 5)) + head + body + lists
    return data + bytes(-len(data) % 2048)


def xa_sector(left, right=None, half=False, file=1, channel=0):
    """a raw sector of recorded sound: left and right give a sample for its number, 12 bits of it"""
    data = bytearray(2352)
    data[:12] = b'\0' + b'\xFF' * 10 + b'\0'
    data[16:24] = bytes([file, channel, 0x64, (1 if right else 0) | (4 if half else 0)]) * 2
    sides, k = [left, right] if right else [left], 0
    for group in range(18):
        at = 24 + group * 128
        for unit in range(0, 8, len(sides)):
            for i in range(28):
                for side, one in enumerate(sides):
                    data[at + 16 + i * 4 + (unit + side) // 2] |= (one(k) >> 12 & 15) << (unit + side) % 2 * 4      # no filter, no shift: the four upper bits
                k += 1
    return bytes(data)


def image(path, files, boot=BOOT, iso=False):
    """files: {name: bytes, or a list of raw sectors}"""
    files = dict(files, **{'SYSTEM.CNF': ('BOOT = cdrom:\\%s;1\r\nTCB = 4\r\n' % boot).encode(), boot: b'boot'})
    data, raw, at, folders = {}, {}, 24, {}
    for name, what in files.items():
        folder, _, last = name.rpartition('/')
        size = len(what) * 2048 if isinstance(what, list) else len(what)
        folders.setdefault(folder, []).append((last + ';1', at, size, 0))
        if isinstance(what, list):
            raw.update((at + k, sector) for k, sector in enumerate(what))
        else:
            data[at] = what
        at += (size + 2047) // 2048
    for number, folder in enumerate(sorted(folders, reverse=True)):         # '' is the last one
        entries = b''
        for last, where, size, flags in [('\0', 0, 2048, 2), ('\1', 0, 2048, 2)] + sorted(folders[folder]):
            entry = struct.pack('<BBI4xI4x7xBBBH2xB', 0, 0, where, size, flags, 0, 0, 1, len(last)) + last.encode('latin1')
            entry += bytes(len(entry) % 2)
            entries += bytes([len(entry)]) + entry[1:]
        data[18 + number] = entries
        folders.setdefault('', []).append((folder, 18 + number, 2048, 2))
        root = 18 + number
    volume = bytearray(2048)
    volume[:6] = b'\1CD001'
    volume[156:156 + 34] = struct.pack('<BBI4xI4x7xBBBH2xB', 34, 0, root, 2048, 2, 0, 0, 1, 1) + b'\0'
    data[16] = bytes(volume)
    each, begin = (2048, 0) if iso else (2352, 24)
    out = bytearray(at * each)
    if not iso:
        for sector in range(at):
            out[sector * each:sector * each + 12] = b'\0' + b'\xFF' * 10 + b'\0'
    for first_sector, what in data.items():
        for k in range(0, len(what), 2048):
            place = (first_sector + k // 2048) * each + begin
            out[place:place + len(what[k:k + 2048])] = what[k:k + 2048]
    for sector, what in raw.items():
        out[sector * each:(sector + 1) * each] = what[24:24 + 2048] if iso else what
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(out)
    return path


def ticks(units, beats=120, of=480):
    """pictures until that many units are over, from a fresh start on"""
    left, step, count = units * 4096, of * beats * 4096 // 60 // 60, 0
    while left > 0:
        left -= step
        count += 1
    return count


def frames(count):
    return count * 147147 // 200


# ===== Runs =====

def build(to=TEST, *options):
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-D_FILE_OFFSET_BITS=64', '-O2', '-w', '-fwrapv', '-msse2', '-mfpmath=sse',
                    '-ffunction-sections', '-Wl,--gc-sections', *options, '-o', to, *SOURCES,
                    *([] if '-DFAKE_CHIP' in options else ['port/sys/makechip.c']), '-lm'], check=True)


def make(title, disc, lines, code=0):
    """lines: {name: what the line "piece" says behind "disc:"}. Gives ({name: (frames, from, to, apart, level, loudness) or why not}, the folder)"""
    if not Path(TEST).exists():
        build()
    folder = OUT / title
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    listed = ''.join('%s ; %s ; level %s\n' % (name, what, LEVEL) for name, what in lines.items())
    done = subprocess.run(['timeout', '300', TEST, disc, 'make', folder], input=listed.encode(), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = done.stdout.decode('latin1')
    assert done.returncode == code, '%s: exit %d: %s' % (title, done.returncode, text[-400:])
    found = {}
    for line in text.splitlines():
        name, _, rest = line.partition(': ')
        numbers = re.fullmatch(r'frames (\d+) from (\d+) to (\d+) apart (\d+) level (\S+) loudness (\d+)', rest)
        if name in lines:
            found[name] = tuple(float(n) if '.' in n else int(n) for n in numbers.groups()) if numbers else rest
    return (found if found else text), folder


def samples_of(path):
    data = path.read_bytes()
    size = struct.unpack_from('<I', data, 40)[0]
    assert data[36:40] == b'data' and size <= len(data) - 44 and struct.unpack_from('<I', data, 4)[0] == len(data) - 8, path
    return array('h', data[44:44 + size])


def hertz(data, begin, end, side=0):
    row = data[begin * 2 + side:end * 2 + side:2]
    middle = sum(row) / len(row)
    ups = [i for i in range(1, len(row)) if row[i - 1] <= middle < row[i]]
    return (len(ups) - 1) * RATE / (ups[-1] - ups[0])


def level(data, begin, end, side=0):
    row = data[begin * 2 + side:end * 2 + side:2]
    return math.sqrt(sum(n * n for n in row) / len(row))


def strength(data, begin, count, pitch):
    """of one pitch"""
    turn = 2 * math.pi * pitch / RATE
    row = data[begin * 2:(begin + count) * 2:2]
    return math.hypot(sum(n * math.cos(turn * i) for i, n in enumerate(row)), sum(n * math.sin(turn * i) for i, n in enumerate(row))) / count


def near(value, wanted, part, what):
    assert abs(value / wanted - 1) < part, '%s: %.1f, not %.1f' % (what, value, wanted)


def loudness(path, begin, end):
    done = subprocess.run([WAVCHECK, path, 'loudness', '%.6f' % (begin / RATE), '%.6f' % (end / RATE)], stdout=subprocess.PIPE, check=True)
    return float(done.stdout.split()[0])


PLAIN = key(60, 480) + FROM + key(48, 480) + key(55, 480) + TO          # half a second, and a second that repeats
ROUND = ticks(960) + 1                              # that game loses a picture each time a tune goes back


def files_of(first, others=()):
    """PARTS.BIN: three parts without a head, and a tune that is not packed; SETS.BIN: packs, two tunes in each; SOUND.XA: two tracks in turn"""
    head, body, lists = sound_set([packed(first), packed(tune(key(48, 480)))])
    parts = bytearray(TUNES) + lists
    parts[BANK:BANK + len(head)] = head
    parts[SAMPLES:SAMPLES + len(body)] = body
    sets = b''.join(pack([one, packed(tune(key(55, 480)))]) for one in (packed(first), *others))

    # 700 and 1400 hertz at 37800, 700 at 18900; the third track is on one side only
    def wave(pitch, rate):
        return lambda k: round(24000 * math.sin(2 * math.pi * pitch * k / rate))

    sound, count = [], {0: 0, 1: 0, 2: 0}
    for k in range(60):
        channel = k % 3
        rate, each = (18900, 4032) if channel == 1 else (37800, 2016)
        begin = count[channel]
        count[channel] += each
        left, right = {0: (700, 1400), 1: (700, None), 2: (700, 0)}[channel]
        turns = [one if one is None else lambda n, turn=wave(one, rate), begin=begin: turn(n + begin) for one in (left, right)]
        sound.append(xa_sector(*turns, half=channel == 1, channel=channel))
    return {'MUSIC/PARTS.BIN': bytes(parts) + bytes(-len(parts) % 16) + first, 'MUSIC/SETS.BIN': sets, 'SOUND.XA': sound}


LINES = {
    'set': 'MUSIC/SETS.BIN ; set 0',
    'set, second tune': 'MUSIC/SETS.BIN ; set 0 ; tune 1',
    'parts': 'MUSIC/PARTS.BIN ; bank 0x860 ; samples 0xF60 ; tunes 0x29E0',
    'stereo': 'SOUND.XA ; sectors 0-59 ; xa 1 0',
    'half rate': 'SOUND.XA ; sectors 0-59 ; xa 1 1 ; from 0.5 ; to 1.5',
    'one side': 'SOUND.XA ; sectors 0-59 ; xa 1 2 ; once',
}


def tiny(name='tiny', first=None, others=(), **more):
    return image(OUT / (name + '.bin'), files_of(first or tune(PLAIN), others), **more)


def with_sequence(first):
    """LINES, and the tune in PARTS.BIN that is not packed: it lies behind the others"""
    parts = files_of(first)['MUSIC/PARTS.BIN']
    return dict(LINES, sequence='MUSIC/PARTS.BIN ; bank 0x860 ; samples 0xF60 ; sequence 0x%X' % (len(parts) - len(first)))


# ===== The checks =====

def made():
    first = tune(PLAIN)
    found, folder = make('made', tiny('made', first), with_sequence(first))
    data = samples_of(folder / 'set.wav')
    # the first note, then the two that repeat, by their own pictures; the edges are left out
    at = [0, frames(ticks(480)), frames(ticks(960)), frames(ticks(1440))]
    for k, wanted in enumerate((60, 48, 55)):
        near(hertz(data, at[k] + 3000, at[k + 1] - 1000), OWN * 2 ** ((wanted - KEY) / 12), 0.004, 'note %d' % wanted)
    count, begin, end = found['set'][:3]
    assert count == end and end - begin == (frames(ROUND) + 1) // 2 * 2, 'a round of %d samples, not %d' % (end - begin, frames(ROUND))
    for name in 'parts', 'sequence':
        assert found[name] == found['set'] and samples_of(folder / (name + '.wav')) == data, '%s gives another sound than set' % name
    near(hertz(samples_of(folder / 'set, second tune.wav'), 3000, 20000), OWN * 2 ** (-5 / 12), 0.004, 'the second tune')
    return 'the notes 60, 48 and 55; a round of %d pictures, %d samples; three kinds of places' % (ROUND, end - begin)


def farthest_at_seam(data, begin, end, reach):
    """how far apart what comes before the end and before the beginning is, at most"""
    return max(abs(data[2 * (begin - reach) + k] - data[2 * (end - reach) + k]) for k in range(2 * reach))


def jump(data, begin, end):
    """from the last sample of a round to the first of the next, and the largest step within one"""
    across = max(abs(data[2 * begin + side] - data[2 * end - 2 + side]) for side in (0, 1))
    return across, max(abs(data[k + 2] - data[k]) for k in range(2 * begin, 2 * end - 2))


def seam():
    # the echo of a round's end is in the beginning of the next: so the part that repeats begins where it has died away
    first = tune([((0xC0, 5), 0)] + key(60, 480) + FROM + key(48, 960) + key(64, 240, hard=60) + TO)
    found, folder = make('seam', tiny('seam', first), {'set': LINES['set']})
    count, begin, end, apart, loud, percent = found['set']
    late = begin - frames(ticks(480)) - frames(ticks(1200) + 1)
    assert RATE // 100 < late < RATE, 'the part that repeats begins %d samples after a round' % late
    data = samples_of(folder / 'set.wav')
    step, steps = jump(data, begin, end)
    assert step <= steps, 'a jump of %d, and none beyond %d in it' % (step, steps)
    real = loudness(folder / 'set.wav', begin, end)
    assert abs(real - loud) < 0.1 and abs(real + 20 * math.log10(percent / 100) - LEVEL) < 0.1, \
        'it says %.2f LUFS and %d percent, and is at %.2f' % (loud, percent, real)
    return '%d apart, %.1f LUFS and %d percent; %.2f s after the beginning of a round' % (farthest_at_seam(data, begin, end, 400), real, percent, late / RATE)


def sound():
    half = ticks(480)
    events = [((0xB0, 7, 100), 0)] + key(60, 480) + [((0xB0, 7, 50), 0)] + key(60, 480) + [((0xB0, 7, 100), 0), ((0xB0, 10, 0), 0)] + key(60, 480)
    events += [((0xB0, 10, 127), 0)] + key(60, 480) + [((0xB0, 10, 64), 0)]
    events += [((0x90, 60, 127), 480), ((0xE0, 127), 480), ((0xE0, 0), 480), ((0x80, 60, 0), 0), ((0xE0, 64), 0)]      # two semitones, by the tone
    events += [((0xFF, 0x51, 60, 0), 0)] + key(60, 480) + [((0xFF, 0x51, 120, 0), 0)]
    events += [((0xC0, 2), 0)] + key(60, 480) + [((0xC0, 3), 0)] + key(60, 480) + [((0xC0, 4), 0)] + key(61, 480)
    shaking = packed(tune([((0xC0, 1), 0), ((0xB0, 1, 127), 0), ((0x90, 60, 127), 1920), ((0x90, 60, 0), 0)]))
    found, folder = make('sound', tiny('sound', tune(events), others=[shaking]), {'set': LINES['set'], 'shaking': 'MUSIC/SETS.BIN ; set 0x800'})
    data = samples_of(folder / 'set.wav')
    assert found['set'][1:3] == (0, 0), 'a tune that ends repeats'
    at = [frames(half * k) + 3500 for k in range(13)]
    long = 13000

    def part(k, side=0):
        return level(data, at[k], at[k] + long, side)

    near(part(1), part(0) / 2, 0.03, 'half the volume')
    # the left end of that library's table of sides leaves an eighth on the right
    assert part(2, 1) < part(2, 0) / 7 and part(3, 0) < 40 < 1000 < part(3, 1), 'the sides: %s' % [round(part(k, side)) for k in (2, 3) for side in (0, 1)]
    for k, semitones in (4, 0), (5, 2 * 63 / 64), (6, -2):
        near(hertz(data, at[k], at[k] + long), OWN * 2 ** (semitones / 12), 0.004, 'bend %d' % k)
    assert part(7) > 1000 < part(8), 'half as fast, a note is twice as long'
    fifth = [strength(data, at[9], 8192, OWN * 2 ** (n / 12)) for n in (0, 7, 3)]
    assert min(fifth[:2]) > 5 * fifth[2], 'two tones: %s' % fifth
    assert part(10) < 60, 'an instrument that is not there sounds'
    near(hertz(data, at[11], at[11] + long), OWN, 0.004, 'a tone of its own')
    over = len(data) // 2 - frames(half * 12)
    assert -200 < over < RATE, 'it ends %d samples after its last note' % over
    data = samples_of(folder / 'shaking.wav')
    # one way there and back in 60 steps of 15 pictures' sixteenths: a semitone up and down
    pitches = [hertz(data, k, k + 735) for k in range(3000, 40000, 367)]
    near(max(pitches), OWN * 2 ** (1 / 12), 0.02, 'vibrato up')
    near(min(pitches), OWN * 2 ** (-1 / 12), 0.02, 'vibrato down')
    return 'volume, sides, bends, tempo, two tones, no tone, one for each key, an end; vibrato from %d to %d hertz' % (min(pitches), max(pitches))


def packed_():
    row = tune(PLAIN + PLAIN * 3)
    small = packed(row, True)
    assert len(small) < len(packed(row)) * 0.7
    first = pack([packed(row)] * 2)
    disc = image(OUT / 'packed.bin', {'SETS.BIN': first + pack([small] * 2)})
    _, folder = make('packed', disc, {'plain': 'SETS.BIN ; set 0', 'small': 'SETS.BIN ; set %d' % len(first)})
    assert (folder / 'plain.wav').read_bytes() == (folder / 'small.wav').read_bytes(), 'another tune'
    return '%d bytes from %d' % (len(row), len(small))


def recorded():
    found, folder = make('recorded', tiny('recorded'), {name: LINES[name] for name in ('stereo', 'half rate', 'one side')})
    all_ = 20 * 2016 * 7 // 6                       # 20 sectors of each track
    for name, count, begin, end in ('stereo', all_, 0, all_), ('half rate', 66150, 22050, 66150), ('one side', all_, 0, 0):
        assert abs(found[name][0] - count) < 3 and found[name][1] == begin and abs(found[name][2] - end) < 3, '%s: %s' % (name, found[name])
    data = samples_of(folder / 'stereo.wav')
    near(hertz(data, 1000, 40000), 700, 0.002, 'the left side')
    near(hertz(data, 1000, 40000, 1), 1400, 0.002, 'the right side')
    data = samples_of(folder / 'half rate.wav')
    near(hertz(data, 1000, 40000), 700, 0.002, 'half the rate')
    assert data[::2] == data[1::2], 'one track of one side is not on both'
    data = samples_of(folder / 'one side.wav')
    assert level(data, 1000, 40000) > 8000 and level(data, 1000, 40000, 1) < 20, 'silence is none'
    return 'stereo, one side, half the rate; a part of it that repeats, and once'


def images():
    first = tune(PLAIN)
    lines = {name: what for name, what in with_sequence(first).items() if 'XA' not in what}
    whole = tiny('images', first)
    image(OUT / 'images.iso', files_of(first), iso=True)
    for name, how in ('stored', zipfile.ZIP_STORED), ('packed', zipfile.ZIP_DEFLATED):
        with zipfile.ZipFile(OUT / ('images-%s.zip' % name), 'w', how) as file:
            file.writestr('mod.txt', 'name nothing\n')
            file.write(whole, 'folder/disc.bin')
    wanted, folder = make('images', whole, lines)
    for path in OUT / 'images.iso', OUT / 'images-stored.zip/folder/disc.bin', OUT / 'images-packed.zip/folder/disc.bin':
        found, other = make('images-other', path, lines)
        assert found == wanted, '%s: %s' % (path, found)
        assert all((folder / (name + '.wav')).read_bytes() == (other / (name + '.wav')).read_bytes() for name in lines), '%s gives other sounds' % path
    found, _ = make('images-other', OUT / 'images.iso', {'stereo': LINES['stereo']}, code=1)
    assert 'whole sectors' in found['stereo'], found
    return 'an .iso, a .zip that is stored and one that is packed: %d pieces each; an .iso has no recorded sound, and that is said' % len(lines)


def wrong():
    good = tiny('wrong')
    whole = good.read_bytes()
    jobs = {'nothing': None, 'empty': b'', 'text': b'hello' * 9999}
    for name, data in jobs.items():
        path = OUT / (name + '.bin')
        path.unlink(missing_ok=True)
        if data is not None:
            path.write_bytes(data)
        text, _ = make('wrong-made', path, LINES, code=1)
        assert isinstance(text, str) and len(text.split()) > 3, '%s: %s' % (name, text)
    (OUT / 'half.bin').write_bytes(whole[:whole.index(b'SShd')])
    found, _ = make('wrong-made', OUT / 'half.bin', LINES, code=1)
    assert isinstance(found, str) or all(isinstance(one, str) for one in found.values()), found
    bad = {'no file': ('NO/SUCH.BIN ; set 0', 'there is no NO/SUCH.BIN'), 'no place': ('MUSIC/SETS.BIN ; set 0x10', 'not in that place'),
           'far away': ('MUSIC/SETS.BIN ; set 0x7FFFFFF0', 'not in that place'),
           'no parts': ('MUSIC/PARTS.BIN ; bank 0 ; samples 0 ; tunes 0', 'not in that place'),
           'no echo': (LINES['set'] + ' ; echo 10 0', 'no such echo'), 'no channel': ('SOUND.XA ; sectors 0-59 ; xa 1 7', 'no sound of that'),
           'behind': ('SOUND.XA ; sectors 0-900000 ; xa 1 0', 'damaged'), 'backwards': ('SOUND.XA ; sectors 9-3 ; xa 1 0', 'no such sectors'),
           'from': ('SOUND.XA ; sectors 0-59 ; xa 1 0 ; from 99', 'behind its end'), 'no sound': ('MUSIC/SETS.BIN ; sectors 0-0 ; xa 1 0', 'no sound of that')}
    found, _ = make('wrong-made', good, dict(LINES, **{name: line for name, (line, _) in bad.items()}), code=1)
    for name, (_, words) in bad.items():
        assert words in str(found[name]), '%s: %s' % (name, found[name])
    assert all(isinstance(found[name], tuple) for name in LINES), 'and the good ones are gone: %s' % found
    return '%d kinds' % (len(jobs) + 1 + len(bad))


def hostile():
    test = '/tmp/othermusic_hostile'
    build(test, '-DFAKE_CHIP', '-g', '-O1', '-fsanitize=address,undefined', '-fno-sanitize-recover=all')
    first = tune(PLAIN)
    lines = ''.join('%s ; %s\n' % one for one in with_sequence(first).items()).encode()

    def one(seed):
        disc = tiny('hostile-%d' % seed, first)
        data = disc.read_bytes()
        # what is read of it: the directory, the instruments and tunes of both files, the heads of recorded sound
        bank = data.index(b'SShd')
        parts = [(16 * 2352, 200), *((sector * 2352 + 24, 300) for sector in (18, 19, 20))]
        for name in b'SShd', b'SSsq':
            at = data.find(name)
            while at >= 0:
                parts.append((max(0, at - 0x30), 700))
                at = data.find(name, at + 1)
        record = data.index(bytes([1, 0, 0x64, 1]) * 2)
        parts += [(record + k * 2352, 40) for k in range(6)]
        places = ['%d:%d' % part for part in parts]
        done = subprocess.run(['timeout', '280', test, disc, 'hostile', str(seed), os.environ.get('COUNT', '1200'), *places], input=lines,
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        text = done.stdout.decode('latin1')
        assert done.returncode == 0 and bank, 'seed %d: exit %d: %s' % (seed, done.returncode, text[-1500:])
        return text.strip().splitlines()[-1]
    return '; '.join(music.POOL.map(one, range(1, 5)))


# ===== In the port =====

def mod_music(title, disc, lines, *program):
    """a mod with these pieces and nothing to choose, and what --mod-music writes of it"""
    folder, to = OUT / title / 'mods', OUT / title / 'made'
    shutil.rmtree(OUT / title, ignore_errors=True)
    (folder / 'nowhere').mkdir(parents=True)
    text = 'name %s\ndisc it = %s ; title Nowhere\n' % (MOD, BOOT) + ''.join('piece %s = it:%s\n' % one for one in lines.items())
    (folder / 'nowhere/mod.txt').write_text(text)
    shutil.copy(disc, folder / 'nowhere/disc.bin')
    done = subprocess.run(['timeout', '300', *program, '--mods=%s' % folder, '--mod-music=%s:%s' % (MOD, to)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = done.stdout.decode('latin1')
    assert done.returncode == 0 and '%d of %d pieces' % (len(lines), len(lines)) in text, text[-600:]
    return {name: samples_of(to / (name + '.wav')) for name in lines}


SHAKEN = key(60, 480) + [((0xB0, 1, 90), 0)] + FROM + key(48, 480) + key(55, 480) + TO


def the_same(title, *program):
    first = tune(SHAKEN)
    # a comma ends a name in no line of a mod.txt, but a file's name is plainer without
    lines = {name.replace(', ', ' '): what for name, what in with_sequence(first).items()}
    disc = tiny('mod', first)
    _, folder = make(title + '-alone', disc, lines)
    found = mod_music(title, disc, lines, *program)
    different = [name for name in lines if found[name] != samples_of(folder / (name + '.wav'))]
    assert not different, 'other samples in %s' % different
    return '%d pieces, sample for sample the same' % len(lines)


def mod():
    return the_same('mod', PROGRAM)


def windows():
    if not shutil.which('wine') or not Path(music.WINDOWS).exists():
        return 'left out: it needs the image wildarms-wine and the program for Windows'
    os.environ.update(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    subprocess.run(['wineboot', '-i'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return the_same('windows', 'wine', music.WINDOWS)


def wasm():
    if not Path(music.WASM).exists():
        return 'left out: no %s' % music.WASM
    return the_same('wasm', music.WASM)


# ===== The real one =====

def disc():
    if not WA2.exists():
        return 'left out: no %s' % WA2
    text = Path('port/mods/wild-arms-2-music/mod.txt').read_text()
    lines = {name.strip(): what for name, what in re.findall(r'^piece +(.*?) = \w+:(.*)$', text, re.M)}
    used = set(re.findall(r'^value .* = (.*?)(?: ;.*)?$', text, re.M))
    assert used <= set(lines), 'values without a piece: %s' % (used - set(lines))

    def part(k):
        return make('disc-%d' % k, WA2, dict(list(lines.items())[k::4]))
    if not Path(TEST).exists():
        build()
    found, folders = {}, {}
    for some, folder in music.POOL.map(part, range(4)):
        found.update(some)
        folders.update((name, folder) for name in some)
    assert set(found) == set(lines), 'missing: %s' % (set(lines) - set(found))
    # by the notes of the disc: units of a round and beats a minute
    for name, (units, beats) in {'battle': (53760, 175), 'cocytus': (69120, 155)}.items():
        length = found[name][2] - found[name][1]
        assert abs(length - units / 480 / beats * 60 * RATE) < 0.002 * length, '%s: a round of %.2f s' % (name, length / RATE)
    worst, rounds, limit = 0, 0, []
    for name, (count, begin, end, apart, loud, percent) in found.items():
        assert 5 < count / RATE < 600 and -45 < loud < -8, '%s: %.1f s at %.1f LUFS' % (name, count / RATE, loud)
        data = samples_of(folders[name] / (name + '.wav'))
        cut = sum(abs(n) >= 32767 for n in data)
        assert cut < 20, '%s is cut off in %d samples' % (name, cut)
        if percent == 400:
            limit.append(name)
        if end:
            step, steps = jump(data, begin, end)
            assert step <= steps and apart <= 16, '%s: a jump of %d, and none beyond %d in it; %d apart' % (name, step, steps, apart)
            worst, rounds = max(worst, apart), rounds + 1
        (folders[name] / (name + '.wav')).unlink()
    # a battle of this game with the mod and without: the sounds of the fight are in both
    folder = OUT / 'disc-mods'
    shutil.rmtree(folder, ignore_errors=True)
    shutil.copytree('port/mods/wild-arms-2-music', folder / 'wild-arms-2-music')
    (folder / 'disc.bin').symlink_to(WA2.resolve())
    script = 'wait 60\nrandom 3\nbattle 1 1\nwait 1500\n'
    music.OUT.mkdir(parents=True, exist_ok=True)
    (log, with_it), (_, plain) = music.POOL.map(lambda job: music.run(job[0], script, *job[1], save=music.LATE, limit=300),
                                                (('disc-on', ['--mods=%s' % folder, '--mod=wild-arms-2-music']), ('disc-off', [])))
    began = [one for one in music.begins(log) if one[1] == 'tune-DCE85F3C']
    assert began, 'the piece does not begin in a battle'
    levels = []
    for title, data in ('disc-on', with_it), ('disc-off', plain):
        path = OUT / (title + '.wav')
        music.wav(path, data)
        first = round(began[0][0] * music.BLANK) + RATE
        levels.append(loudness(path, first, min(first + 20 * RATE, len(data) // 2)))
    assert abs(levels[0] - levels[1]) < 2, 'the battle is at %.1f LUFS with it, and %.1f without' % tuple(levels)
    return ('%d pieces, %d of them repeat, at most %d apart there; too quiet to be made as loud as %.0f LUFS: %s; a battle at %.1f LUFS with it and %.1f '
            'without'
            % (len(found), rounds, worst, LEVEL, ', '.join(limit) or 'none', *levels))


CHECKS = (made, seam, sound, packed_, recorded, images, wrong, hostile, mod, windows, wasm, disc)


def main(names):
    OUT.mkdir(parents=True, exist_ok=True)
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
