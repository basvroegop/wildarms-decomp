#!/usr/bin/env python3
"""makemusic.py -- --make-music (port/sys/makemusic.c): a mod with the music of another game, from its disc; a minute or two

    port/pk port/tests/makemusic.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. All but the last use a tiny disc that is made here, with tables, instruments
and tunes of its own in the places where the real one has them. So they need nothing of the other game.

    made        three files and a music.txt; --check-mods takes them; the notes have their pitch, and are as long as the units and beats say
    seam        what is behind the end of the repeat is what is behind its beginning, and all of it plays at the loudness of the piece it is for
    sound       volume, sides, a bend, a vibrato, a new tempo, two tones on one key, a tune that ends
    packed      a tune that is packed with places in what came before gives the same file as one that is not
    all         --make-music-all: the other pieces and their list, and the mod is still only what it was
    wrong       no image, half of one, this game's disc, another version of the program, a folder that cannot be made: said, and it ends with 1
    hostile     thousands of damaged discs, in a program with the compiler's guards (makemusic_test.c)
    windows     (image wildarms-wine) the same files with the program for Windows
    wasm        (after make -C port WASM=1) the same files with the 64-bit program
    disc        only with the real one, WA2=FILE or wa2/disc1.bin: its three pieces, their length by the notes, no seam, nothing cut off; and a
                battle of this game with them is as loud as without

What it writes goes to build/port/makemusic/ (never into git: with the real disc it is others' music).
"""
import math
import os
import re
import shutil
import struct
import subprocess
import sys
from array import array
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import music                                        # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = Path('build/port/makemusic')
WA2 = Path(os.environ.get('WA2', 'wa2/disc1.bin'))
WAVCHECK = 'build/port/tools/wavcheck'
RATE = 44100
MOD = 'Battles of Wild Arms 2'
TUNES = {'battle': 'tune-DCE85F3C', 'boss battle': 'tune-B6F6509A', 'second boss battle': 'tune-88FA5BEF'}
LEVELS = {'battle': -18.1, 'boss battle': -16.6, 'second boss battle': -17.3}        # wa2disc.c
OTHERS = 17


# ===== A tiny disc =====

PROGRAM_AT, PROGRAM_HEAD = 0x80011124, 0x800
OWN = 1575.0                                        # hertz of the only sample at its own pitch: 28 samples, 14 up and 14 down
KEY = 60                                            # there
SETS = 15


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


def program():
    data = bytearray(0x800F5D30 - PROGRAM_AT + PROGRAM_HEAD)

    def put(at, *values, kind='H'):
        struct.pack_into('<%d%s' % (len(values), kind), data, at - PROGRAM_AT + PROGRAM_HEAD, *values)

    data[:8] = b'PS-X EXE'
    put(0x800F519C, *(round(0x1000 * 2 ** ((i - 0xD0) / 192)) for i in range(0x260)))
    put(0x800F565C, *(max(0, min(127, a * 4 + b * 4 - 64)) for b in range(32) for a in range(32)), kind='B')
    put(0x800F5A5C, *(n for i in range(32) for n in (min(128, 248 - 8 * i), min(128, 8 * i))), kind='B')
    # the fourth kind of echo: "studio, large", as every description of this console's sound chip lists it
    put(0x800F5A9C + 66 * 3, 0xF204, 0xE3, 0xA9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680, 0x5680, 0x52C0, 0xDFB, 0xB58, 0xD09, 0xA3C, 0xBD9, 0x973,
        0xB59, 0x8DA, 0x8D9, 0x5E9, 0x7EC, 0x4B0, 0x6EF, 0x3D2, 0x5EA, 0x31D, 0x31C, 0x238, 0x154, 0xAA, 0x8000, 0x8000)
    return data, put


def image(path, first, other=None, boot='SCUS_944.84', change=None):
    """first: the tune of the usual battle; other: (set, number) -> tune, of BATLSND.BIN"""
    code, put = program()
    if change:
        change(put)
    head, body, lists = sound_set([packed(first), packed(first)])
    common = bytearray(0x29AE0) + lists
    common[0x10860:0x10860 + len(head)] = head
    common[0x10F60:0x10F60 + len(body)] = body
    battles, sectors = bytearray(), [0]
    for number in range(SETS):
        head, body, lists = sound_set([(other or {}).get((number, k)) or packed(first) for k in range(2)])
        places = [0x20, 0x20 + len(head), 0x20 + len(head) + len(body)]
        battles += struct.pack('<8I', *(0x80140000 + place for place in places + [places[-1] + len(lists)] * 5)) + head + body + lists
        battles += bytes(-len(battles) % 2048)
        sectors.append(len(battles) // 2048)
    put(0x80027858, *sectors)

    files = {boot: b'boot', 'EXE/WILDARM2.EXE': bytes(code), 'SYS/SYSSND.BIN': bytes(common), 'BTL/BATLSND.BIN': bytes(battles)}
    data, at, folders = {}, 24, {}
    for name, what in files.items():
        folder, _, last = name.rpartition('/')
        folders.setdefault(folder, []).append((last + ';1', at, len(what), 0))
        data[at] = what
        at += (len(what) + 2047) // 2048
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
    out = bytearray(at * 2352)
    for sector in range(at):
        out[sector * 2352:sector * 2352 + 12] = b'\0' + b'\xFF' * 10 + b'\0'
    for first_sector, what in data.items():
        for k in range(0, len(what), 2048):
            place = (first_sector + k // 2048) * 2352 + 24
            out[place:place + len(what[k:k + 2048])] = what[k:k + 2048]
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

def make(title, disc, *options, code=0, program=(PROGRAM,), every=False, env=None):
    """gives (what it says, the folder music)"""
    mods = OUT / title
    shutil.rmtree(mods, ignore_errors=True)
    done = subprocess.run(['timeout', '300', *program, '--make-music%s=%s' % ('-all' if every else '', disc), '--mods=%s' % mods, *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=dict(os.environ, **(env or {})))
    text = done.stdout.decode('latin1').replace('\r', '')
    assert done.returncode == code, '%s: exit %d: %s' % (title, done.returncode, text[-400:])
    return text, mods / MOD / 'music'


def lines(folder):
    """{file: (pieces, from, to, loudness)}, in samples"""
    found = {}
    for line in (folder / 'music.txt').read_text().splitlines():
        if line.startswith('#'):
            continue
        what = re.fullmatch(r'(\S+) = (.+)\.wav(?: ; from ([\d.]+) ; to ([\d.]+))? ; loudness (\d+)', line)
        assert what, line
        found[what[2]] = what[1], *(round(float(n or 0) * RATE) for n in what.group(3, 4)), int(what[5])
    return found


def samples_of(path):
    data = path.read_bytes()
    assert struct.unpack_from('<I', data, 40)[0] == len(data) - 44 and struct.unpack_from('<I', data, 4)[0] == len(data) - 8, path
    return array('h', data[44:])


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


def tiny(name='tiny', first=None, **more):
    return image(OUT / (name + '.bin'), first or tune(PLAIN), **more)


def check_mods(folder, pieces=3):
    said = subprocess.run([PROGRAM, '--check-mods', '--mods=%s' % folder], stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout.decode('latin1')
    assert MOD in said and '%d pieces of music' % pieces in said and ' 0 of them cannot be used' in said and 'sound files' not in said, said


# ===== The checks =====

def made():
    text, folder = make('made', tiny())
    found = lines(folder)
    assert {name: one[0] for name, one in found.items()} == TUNES and sorted(p.name for p in folder.iterdir()) == sorted([n + '.wav' for n in TUNES] + ['music.txt']), found
    check_mods(folder.parents[1])
    data = samples_of(folder / 'battle.wav')
    # the first note, then the two that repeat, by their own pictures; the edges are left out
    at = [0, frames(ticks(480)), frames(ticks(960)), frames(ticks(1440))]
    for k, wanted in enumerate((60, 48, 55)):
        near(hertz(data, at[k] + 3000, at[k + 1] - 1000), OWN * 2 ** ((wanted - KEY) / 12), 0.004, 'note %d' % wanted)
    length = found['battle'][2] - found['battle'][1]
    assert length == (frames(ROUND) + 1) // 2 * 2, 'a round of %d samples, not %d' % (length, frames(ROUND))
    return 'the notes 60, 48 and 55; a round of %d pictures, %d samples' % (ROUND, length)


def farthest_at_seam(data, begin, end, reach):
    """how far apart what comes before the end and before the beginning is, at most"""
    return max(abs(data[2 * (begin - reach) + k] - data[2 * (end - reach) + k]) for k in range(2 * reach))


def check_seams(folder, reach):
    words = []
    for name, (_, begin, end, percent) in lines(folder).items():
        path = folder / (name + '.wav')
        data = samples_of(path)
        assert len(data) == 2 * end, '%s goes on behind its repeat' % name
        # the first sample of a round after the last one of the round before
        apart = max(abs(data[2 * begin + side] - data[2 * end - 2 + side]) for side in (0, 1))
        steps = max(abs(data[k + 2] - data[k]) for k in range(2 * begin, 2 * end - 2))
        assert apart <= steps, '%s: a jump of %d, and none beyond %d in it' % (name, apart, steps)
        # one round on from the beginning the file ends; in front of both there is the same
        far = farthest_at_seam(data, begin, end, min(reach, begin))
        loud = loudness(path, begin, end) + 20 * math.log10(percent / 100)
        assert abs(loud - LEVELS[name]) < 0.1 or percent == 400, '%s plays at %.2f LUFS, not %.1f' % (name, loud, LEVELS[name])
        words.append('%s: %d apart, %.1f LUFS' % (name, far, loud))
    return ', '.join(words)


def seam():
    # the echo of a round's end is in the beginning of the next: so the part that repeats begins where it has died away
    _, folder = make('seam', tiny('seam', tune([((0xC0, 5), 0)] + key(60, 480) + FROM + key(48, 960) + key(64, 240, hard=60) + TO)))
    _, begin, end, _ = lines(folder)['battle']
    late = begin - frames(ticks(480)) - frames(ticks(1200) + 1)
    assert RATE // 100 < late < RATE, 'the part that repeats begins %d samples after a round' % late
    return check_seams(folder, 400) + '; %.2f s after the beginning of a round' % (late / RATE)


def sound():
    half = ticks(480)
    events = [((0xB0, 7, 100), 0)] + key(60, 480) + [((0xB0, 7, 50), 0)] + key(60, 480) + [((0xB0, 7, 100), 0), ((0xB0, 10, 0), 0)] + key(60, 480)
    events += [((0xB0, 10, 127), 0)] + key(60, 480) + [((0xB0, 10, 64), 0)]
    events += [((0x90, 60, 127), 480), ((0xE0, 127), 480), ((0xE0, 0), 480), ((0x80, 60, 0), 0), ((0xE0, 64), 0)]      # two semitones, by the tone
    events += [((0xFF, 0x51, 60, 0), 0)] + key(60, 480) + [((0xFF, 0x51, 120, 0), 0)]
    events += [((0xC0, 2), 0)] + key(60, 480) + [((0xC0, 3), 0)] + key(60, 480) + [((0xC0, 4), 0)] + key(61, 480)
    first = packed(tune(events))
    shaking = packed(tune([((0xC0, 1), 0), ((0xB0, 1, 127), 0), ((0x90, 60, 127), 1920), ((0x90, 60, 0), 0)]))
    _, folder = make('sound', tiny('sound', other={(1, 0): first, (4, 0): shaking}))
    data = samples_of(folder / 'boss battle.wav')
    assert lines(folder)['boss battle'][1:3] == (0, 0), 'a tune that ends repeats'
    at = [frames(half * k) + 3500 for k in range(13)]
    long = 13000

    def part(k, side=0):
        return level(data, at[k], at[k] + long, side)

    near(part(1), part(0) / 2, 0.03, 'half the volume')
    assert part(2, 1) < 40 < part(2, 0) and part(3, 0) < 40 < part(3, 1), 'the sides: %s' % [round(part(k, side)) for k in (2, 3) for side in (0, 1)]
    for k, semitones in (4, 0), (5, 2 * 63 / 64), (6, -2):
        near(hertz(data, at[k], at[k] + long), OWN * 2 ** (semitones / 12), 0.004, 'bend %d' % k)
    assert part(7) > 1000 < part(8), 'half as fast, a note is twice as long'
    fifth = [strength(data, at[9], 8192, OWN * 2 ** (n / 12)) for n in (0, 7, 3)]
    assert min(fifth[:2]) > 5 * fifth[2], 'two tones: %s' % fifth
    assert part(10) < 60, 'an instrument that is not there sounds'
    near(hertz(data, at[11], at[11] + long), OWN, 0.004, 'a tone of its own')
    assert at[12] < len(data) // 2 < at[12] + 5 * RATE and level(data, len(data) // 2 - 4000, len(data) // 2) < 5, 'the end'
    data = samples_of(folder / 'second boss battle.wav')
    # one way there and back in 60 steps of 15 pictures' sixteenths: a semitone up and down
    pitches = [hertz(data, k, k + 735) for k in range(3000, 40000, 367)]
    near(max(pitches), OWN * 2 ** (1 / 12), 0.02, 'vibrato up')
    near(min(pitches), OWN * 2 ** (-1 / 12), 0.02, 'vibrato down')
    return 'volume, sides, bends, tempo, two tones, no tone, one for each key, an end; vibrato from %d to %d hertz' % (min(pitches), max(pitches))


def packed_():
    row = tune(PLAIN + PLAIN * 3)
    small = packed(row, True)
    assert len(small) < len(packed(row)) * 0.7
    _, folder = make('packed', tiny('packed', other={(1, 0): packed(row), (4, 0): small}))
    assert (folder / 'boss battle.wav').read_bytes() == (folder / 'second boss battle.wav').read_bytes(), 'another tune'
    return '%d bytes from %d' % (len(row), len(small))


def all_():
    text, folder = make('all', tiny('all'), every=True)
    others = list((folder / 'others').iterdir())
    listed = [line for line in (folder / 'others/list.txt').read_text().splitlines() if not line.startswith('#')]
    assert len(others) == OTHERS + 1 and len(listed) == OTHERS and list(lines(folder)) == list(TUNES), '%d files, %d lines' % (len(others), len(listed))
    check_mods(folder.parents[1])
    # as the list says: move the file, copy the line, a name in front
    name = re.match('tune- = (.*?) ;', listed[0])[1]
    shutil.move(folder / 'others' / name, folder / name)
    with open(folder / 'music.txt', 'a') as file:
        file.write(listed[0].replace('tune-', 'tune-3DB771F7', 1) + '\n')
    check_mods(folder.parents[1], 4)
    return '%d more, and one of them put to use' % OTHERS


def wrong():
    good = tiny('wrong')
    whole = good.read_bytes()
    jobs = {'nothing': (None, 'cannot be opened'), 'empty': (b'', 'no raw disc image'), 'text': (b'hello' * 9999, 'no raw disc image'),
            'half': (whole[:len(whole) // 2], 'is the image whole')}
    for name, (data, words) in jobs.items():
        path = OUT / (name + '.bin')
        path.unlink(missing_ok=True)
        if data is not None:
            path.write_bytes(data)
        text, folder = make('wrong-mods', path, code=1)
        assert words in text and not folder.exists(), '%s: %s' % (name, text)
    text, _ = make('wrong-mods', tiny('wrong-boot', boot='SCUS_944.98'), code=1)
    assert 'none of the discs' in text and 'Wild Arms 2, disc 1 (SCUS_944.84)' in text, text
    text, _ = make('wrong-mods', 'disc/Wild Arms (USA).bin', code=1)
    assert 'none of the discs' in text, text
    text, _ = make('wrong-mods', tiny('wrong-program', change=lambda put: put(0x800F519C + 0x1A0, 5)), code=1)
    assert 'another one than this knows' in text, text
    text, _ = make('wrong-mods', tiny('wrong-tune', other={(1, 0): b'\xFF\xFF\xFF\x7F' + bytes(40)}), code=1)
    assert 'boss battle: it is not where' in text and '1 pieces are missing' in text, text
    (OUT / 'file').write_text('')
    done = subprocess.run([PROGRAM, '--make-music=%s' % good, '--mods=%s' % (OUT / 'file')], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    assert done.returncode == 1 and b'cannot be written' in done.stdout, done.stdout
    return '%d kinds' % (len(jobs) + 5)


def hostile():
    test = '/tmp/makemusic_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O1', '-g', '-w', '-fwrapv', '-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-o', test,
                    'port/tests/makemusic_test.c', 'port/sys/otherimage.c', 'port/sys/wa2disc.c', 'port/sys/wa2play.c', '-lm'], check=True)
    # what is read of it: the directory, the program's tables, the sets
    disc = tiny('hostile', tune(PLAIN))
    data = disc.read_bytes()
    program_at, common = (data.index(what) - back for what, back in ((b'PS-X EXE', 0), (b'SShd', 12 + 0x10860 % 2048)))
    common -= 0x10860 // 2048 * 2352
    battles = data.index(b'SShd', data.index(b'SShd') + 4) - 12 - 0x20

    def place(base, at):
        return base + at // 2048 * 2352 + at % 2048
    parts = [(16 * 2352, 200), (18 * 2352 + 24, 300), (19 * 2352 + 24, 200), (20 * 2352 + 24, 200), (21 * 2352 + 24, 300)]
    parts += [(place(program_at, at - PROGRAM_AT + PROGRAM_HEAD), size) for at, size in ((0x80027858, 32), (0x800F519C, 1200), (0x800F565C, 1024), (0x800F5A9C, 330))]
    parts += [(place(common, 0x10860), 700), (place(common, 0x29AE0), 420), (battles + 2352, 1100), (battles + 4 * 2352, 1100)]
    words = []
    for seed in range(1, 5):
        done = subprocess.run(['timeout', '250', test, disc, str(seed), '1500', *('%d:%d' % part for part in parts)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        text = done.stdout.decode('latin1')
        assert done.returncode == 0, 'seed %d: exit %d: %s' % (seed, done.returncode, text[-1500:])
        words.append(text.strip().splitlines()[-1])
    return '; '.join(words)


def other_program(title, program, env=None):
    disc = tiny('other', tune(key(60, 480) + [((0xB0, 1, 90), 0)] + FROM + key(48, 480) + key(55, 480) + TO))
    folders = [make('other-' + who, disc, program=by, env=env, every=True)[1] for who, by in (('linux', (PROGRAM,)), (title, program))]
    files = [{str(p.relative_to(folder)): p.read_bytes() for p in folder.rglob('*') if p.is_file()} for folder in folders]
    assert files[0].keys() == files[1].keys(), 'other files'
    different = [name for name in files[0] if files[0][name] != files[1][name]]
    assert not different, 'other bytes in %s' % different
    return '%d files, the same bytes as on Linux' % len(files[0])


def windows():
    if not shutil.which('wine') or not Path(music.WINDOWS).exists():
        return 'left out: it needs the image wildarms-wine and the program for Windows'
    os.environ.update(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    subprocess.run(['wineboot', '-i'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return other_program('windows', ('wine', music.WINDOWS))


def wasm():
    if not Path(music.WASM).exists():
        return 'left out: no %s' % music.WASM
    return other_program('wasm', (music.WASM,))


def disc():
    if not WA2.exists():
        return 'left out: no %s' % WA2
    text, folder = make('disc', WA2)
    found = lines(folder)
    assert {name: one[0] for name, one in found.items()} == TUNES, found
    # by the notes of the disc: units of a round and beats a minute; the boss's slows down on its way
    rounds = {'battle': (53760, 175), 'second boss battle': (69120, 155)}
    for name, (units, beats) in rounds.items():
        length = found[name][2] - found[name][1]
        assert abs(length - units / 480 / beats * 60 * RATE) < 0.002 * length, '%s: a round of %.2f s' % (name, length / RATE)
    for name in TUNES:
        data = samples_of(folder / (name + '.wav'))
        assert max(map(abs, data)) < 24000, '%s is cut off somewhere' % name
    words = check_seams(folder, 200)
    check_mods(folder.parents[1])
    # the same battle with it and without: the sounds of the fight are in both
    music.OUT.mkdir(parents=True, exist_ok=True)
    options = ['--mods=%s' % folder.parents[1], '--mod=' + MOD]
    script = 'wait 60\nrandom 3\nbattle 1 1\nwait 1500\n'
    (log, with_it), (plain_log, plain) = music.POOL.map(lambda job: music.run(job[0], script, *job[1], save=music.LATE, limit=300),
                                                        (('disc-on', options), ('disc-off', [])))
    began = [one for one in music.begins(log) if one[1] == TUNES['battle']]
    assert began, 'the file does not begin'
    levels = []
    for title, data in ('disc-on', with_it), ('disc-off', plain):
        path = OUT / (title + '.wav')
        music.wav(path, data)
        first = round(began[0][0] * music.BLANK) + RATE
        levels.append(loudness(path, first, min(first + 20 * RATE, len(data) // 2)))
    assert abs(levels[0] - levels[1]) < 2, 'the battle is at %.1f LUFS with it, and %.1f without' % tuple(levels)
    return words + '; the battle in the game at %.1f LUFS with it and %.1f without' % tuple(levels)


CHECKS = (made, seam, sound, packed_, all_, wrong, hostile, windows, wasm, disc)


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
