#!/usr/bin/env python3
"""sound.py -- checks the sound without ears, eight runs at a time, in about a minute

    port/pk port/tests/sound.py [NAME...]

NAME picks runs by the start of their names; without one, all but most of the maps.

    common, map_NNN     every sound and tune with --sound-twins: after every call and every tick the chip's registers must
                        be what the original's library writes (port/sys/soundtwins.c), and all is silent in the end.
                        `common map` does it for every map a script goes to: 118 runs, four minutes
    notes_ID            a tune's notes, read from its sequence, are in the sound at their time and pitch, and not a
                        semitone or a fifth of a second beside it
    town, menu, battle  two runs make the same sound; its level, cut-off samples and clicks
    track_...           a voice and a tune of the disc against a second, slow way to unpack the sectors in this file
    device_...          in real time with a device that writes to a file, one that is a dummy, none, and --no-sound: a track
                        ends in time, and the device gets just what --wav gets
What it writes goes to build/port/sound/ (never into git): NAME.log and NAME.wav.
"""
import math
import os
import re
import shutil
import struct
import subprocess
import sys
from array import array
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

OUT = Path('build/port/sound')
PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
WAVCHECK = 'build/port/tools/wavcheck'
CARDS = Path('build/port/cards')
DISC = Path('disc/Wild Arms (USA).bin')
YOUNG = ('wild-arms.14496', 0)                      # in a town with music
LATE = ('SCEVMC0-SCUS94608', 0)                     # the story is over: the maps' scripts leave a visitor alone
SOME_MAPS = (1, 40, 96)
RATE, BLANKS = 44100, 60000 / 1001
SECTORS = 150                                       # a second, at the speed of the music
LATE_END = 1.03                                     # the game compares the place in the track with one on the disc, which
#                                                     is two seconds of 75 sectors ahead, and needs two frames to act
TRACKS = {'voice': (1, 1, 108619, 1, 168), 'tune': (0, 4, 146011, 3, 1352)}
#                                     # alt, number (snd_driver.c), its file's first sector, channel, length in sectors


def entrances():
    """the first place in every map that a script goes to: map -> (x, z, direction)"""
    found = {}
    for path in sorted(Path('build/maps').glob('map*.txt')):
        for place in re.findall(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', path.read_text()):
            number, x, z, direction = map(int, place)
            if number < 128 and x < 65534 and z < 65534:
                found.setdefault(number, (x, z, max(direction, 0)))
    return found


def play(title, script, *options, save=YOUNG, limit=100, env=None, **names):
    """runs the game with a script of port/tests/; gives its log"""
    base = OUT / title
    card = base.with_suffix('.mcd')
    shutil.copy(CARDS / (save[0] + '.mcd'), card)
    names = ''.join(',%s=%s' % item for item in dict(names, slot=save[1]).items())
    done = subprocess.run(['timeout', str(limit), PROGRAM, '--skip-intro', '--card1=%s' % card, '--card2=none',
                           '--log=snd,cd',
                           '--wav=%s' % base.with_suffix('.wav'), *options, '--play=port/tests/%s.play%s' % (script, names)],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=dict(os.environ, **(env or {})))
    card.unlink()
    log = done.stdout.decode('latin1')
    base.with_suffix('.log').write_text(log)
    if done.returncode:
        stop = re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)
        raise AssertionError('exit %d %s' % (done.returncode, stop[-1] if stop else ''))
    return log


def wavcheck(title, *what):
    done = subprocess.run([WAVCHECK, str(OUT / (title + '.wav')), *map(str, what)], stdout=subprocess.PIPE)
    return done.returncode == 0, done.stdout.decode()


def totals(title):
    """seconds, peak, level, cut-off samples, clicks, longest silence"""
    return [float(n) for n in re.match(r'(\S+) s, peak (\d+), level (\d+), (\d+) clipped, (\d+) clicks.*silence (\S+) s',
                                       wavcheck(title)[1]).groups()]


def samples(title):
    """the left side"""
    data = array('h', (OUT / (title + '.wav')).read_bytes()[44:])
    return data[::2]


def twins(title, script, **names):
    log = play(title, script, '--headless', '--fast', '--sound-twins', limit=300, **names)
    calls, notes, wrong = map(int, re.findall(r'sound twins: (\d+) calls, (\d+) notes, (\d+) differences', log)[0])
    assert not wrong, '%d differences in %d calls' % (wrong, calls)
    seconds, peak, level, *_ = totals(title)
    rest = int(wavcheck(title, 'silent', seconds - 0.5, seconds - 0.1)[1].split()[-1])       # the end of the echo
    return '%d calls, %d sounds, %d notes, %d tunes as the original\'s; level %d, %s' % (
        calls, log.count('SsUtKeyOn('), notes, log.count('play: tune '), level,
        'silent in the end' if rest < 30 else 'the map goes on sounding')


# ===== notes =====

def sequence_notes(memory, address, seconds):
    """(channel, note, from, to) of a sequence up to its loop"""
    at = address & 0x1FFFFF
    beat = struct.unpack_from('>H', memory, at + 8)[0]
    tempo = int.from_bytes(memory[at + 10:at + 13], 'big')
    at += 15
    now, status, on, notes = 0.0, 0, {}, []
    while True:
        value, byte = 0, 0x80
        while byte & 0x80:
            byte = memory[at]
            value = value << 7 | byte & 0x7F
            at += 1
        now += value * tempo / beat / 1e6
        if now >= seconds:
            break
        if memory[at] & 0x80:
            status = memory[at]
            at += 1
        kind = status & 0xF0
        if kind == 0xF0:
            if memory[at] == 0x2F:
                break
            tempo = int.from_bytes(memory[at + 1:at + 4], 'big')
            at += 4
        elif kind == 0xC0:
            at += 1
        else:
            if kind == 0xB0 and memory[at] == 99 and memory[at + 1] == 30:
                break
            if kind == 0x90:
                key = status & 15, memory[at]
                if key in on:
                    notes.append((*key, on.pop(key), now))
                if memory[at + 1]:
                    on[key] = now
            at += 2
    return notes + [(*key, since, seconds) for key, since in on.items()]


def notes(title, number):
    step, seconds = 0.1, 40
    memory = OUT / (title + '.ram')
    log = play(title, 'tune', '--headless', '--fast', id=number, seconds=seconds, memory=memory)
    frame, address = re.findall(r'\[ *(\d+)\] snd  SsSeqOpen\( 0x(\w+)', log)[-1]
    score_notes = [n for n in sequence_notes(memory.read_bytes(), int(address, 16), seconds) if n[0] != 9]
    memory.unlink()
    rows = [[math.sqrt(float(x)) for x in line.split()] for line in wavcheck(title, 'notes', step)[1].splitlines()]
    means = [sum(row) / len(row) for row in rows]

    def score(semitones, late):
        """how much louder than the average the notes are where they should be"""
        total, begin = 0, int(frame) / BLANKS + late
        for _, note, since, until in score_notes:
            place = note + semitones - 36
            for i in range(int((begin + since) / step) + 1, min(int((begin + min(until, since + 1)) / step), len(rows))):
                total += rows[i][place] - means[i] if 0 <= place < 72 else 0
        return total

    right = score(0, 0)
    beside = max(score(shift, 0) for shift in range(-7, 8) if shift) / right
    late = max(range(-20, 21), key=lambda n: score(0, n / 50)) / 50
    assert right > 0 and beside < 0.7 and abs(late) <= 0.16, 'beside the notes %.2f, best %.2f s late' % (beside, late)
    return '%d notes; a wrong pitch fits %.2f as well at best, the best time is %+.2f s' % (len(score_notes), beside, late)


# ===== scenes =====

def scene(title, script, **names):
    with ThreadPoolExecutor(2) as pool:
        list(pool.map(lambda name: play(name, script, '--headless', '--fast', **names), (title, title + '_again')))
    seconds, peak, level, clipped, clicks, silence = totals(title)
    same, words = wavcheck(title, 'same', OUT / (title + '_again.wav'))
    assert same, 'two runs differ: ' + words
    assert 500 < level < 9000 and clipped < 50, 'level %d, peak %d, %d samples cut off' % (level, peak, clipped)
    return '%.0f s twice the same; level %d, peak %d, %d samples cut off, %d clicks, silent for %.1f s at most' % (
        seconds, level, peak, clipped, clicks, silence)


# ===== tracks of the disc =====

def unpack(first, channel, length):
    """the left side of a track: 37800 samples a second; all of the game's are of that kind"""
    out, last, older = [], 0, 0
    with DISC.open('rb') as disc:
        for sector in range(first, first + length):
            disc.seek(sector * 2352)
            raw = disc.read(2352)
            if raw[17] != channel or not raw[18] & 4:
                continue
            assert raw[19] == 1
            for group in range(24, 24 + 18 * 128, 128):
                for unit in (0, 2, 4, 6):
                    head = raw[group + 4 + unit]
                    a, b = ((0, 0), (60, 0), (115, -52), (98, -55))[head >> 4 & 3]
                    for i in range(28):
                        bits = raw[group + 16 + i * 4 + unit // 2] & 15
                        value = ((bits ^ 8) - 8 << 12 >> (head & 15)) + (last * a + older * b + 32 >> 6)
                        last, older = max(-32768, min(32767, value)), last
                        out.append(last)
    return out


def track(title, alt, number, first, channel, length):
    log = play(title, 'xa', '--headless', '--fast', track=number, alt=alt, most=length * 2)
    begin, end = (int(frame) / BLANKS for frame in re.findall(r'\[ *(\d+)\] port play: track \d+ (?:begins|ends)', log))
    assert abs(end - begin - LATE_END - length / SECTORS) < 0.1, 'lasts %.2f s for %.2f' % (end - begin, length / SECTORS)
    heard, packed = samples(title), unpack(first, channel, min(length, 400))
    start = next(i for i, value in enumerate(packed) if abs(value) > 1000)
    span = range(start, min(start + 20000, len(packed) - 2), 5)
    best = (0, 0, 0)
    about = int(begin * RATE)
    for lag in range(about - 6000, about + 6000):
        for thin in (16, 1):
            both = mine = theirs = 0
            for i in span[::thin]:
                place = i * 7 / 6
                j = lag + int(place)
                a = heard[j] + (heard[j + 1] - heard[j]) * (place % 1)
                both += a * packed[i]
                mine += a * a
                theirs += packed[i] * packed[i]
            fit = both / math.sqrt(mine * theirs) if mine else 0
            if fit < 0.5:
                break
        else:
            best = max(best, (fit, both / theirs, lag - about))
    assert wavcheck(title, 'silent', end + 0.1, end + 1.5)[0], 'sounds on after its end'
    volume = (116, 84)[alt] * 0x102 / 32768 * 0x7FFE / 32768
    clicks = totals(title)[4]
    assert best[0] > 0.99 and abs(best[1] / volume - 1) < 0.03 and not clicks, 'fits %.4f, volume %.3f for %.3f, %d clicks' % (
        *best[:2], volume, clicks)
    return '%.2f s; fits %.4f with the sectors, volume %.3f for %.3f, no clicks, silent after' % (
        end - begin, *best[:2], volume)


def loop(title):
    log = play(title, 'loop', '--headless', '--fast')
    plays = [int(frame) / BLANKS for frame in re.findall(r'\[ *(\d+)\] cd   CdRead2', log)]
    assert len(plays) == 2 and abs(plays[1] - plays[0] - LATE_END - 20088 / SECTORS) < 0.2, 'begins at %s' % plays
    clicks, silence = totals(title)[4:]
    assert not clicks and wavcheck(title, 'sounds', plays[1] + 3, plays[1] + 10)[0], '%d clicks' % clicks
    return 'begins again after %.2f s, no clicks, silent for %.1f s at most' % (plays[1] - plays[0], silence)


# ===== devices =====

def device(title, driver, *options):
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER=driver)
    raw = OUT / (title + '.raw')
    if driver == 'disk':
        env['SDL_DISKAUDIOFILE'] = str(raw)
    log = play(title, 'xa', *options, env=env, track=1, alt=1, most=600)
    begin, end = (int(frame) / BLANKS for frame in re.findall(r'\[ *(\d+)\] port play: track \d+ (?:begins|ends)', log))
    seconds, peak, level, *_ = totals(title)
    frames = int(re.findall(r'end after (\d+) frames', log)[0]) / BLANKS
    assert abs(end - begin - LATE_END - 168 / SECTORS) < 0.3, 'the track lasts %.2f s' % (end - begin)
    assert abs(seconds - frames) < 0.7 and level > 300, '%.2f s of sound in %.2f s' % (seconds, frames)
    words = '%.1f s of sound in %.1f s, the track %.2f s' % (seconds, frames, end - begin)
    if driver == 'disk':
        mine, theirs = (OUT / (title + '.wav')).read_bytes()[44:], raw.read_bytes()
        raw.unlink()
        middle = next(i for i in range(len(theirs) // 8 * 4, len(theirs), 4096) if len(set(theirs[i:i + 4096])) > 200)
        at = mine.find(theirs[middle:middle + 4096])                # the game's thread made what came before the device
        shift = at - middle
        size = min(len(mine) - shift, len(theirs))
        assert at >= 0 and mine[shift:shift + size] == theirs[:size], 'the device got something else'
        words += '; the device got the same %d samples' % (size // 4)
    return words


def runs():
    """(name, function, its arguments)"""
    result = [('common', twins, ('commonsound',), dict(seconds=20)),
              ('town', scene, ('listen',), dict(seconds=30)),
              ('menu', scene, ('menusound',), dict(save=LATE)),
              ('battle', scene, ('battle/menu',), dict(save=LATE, picture=OUT / 'battle')),
              ('notes_00000', notes, (0,), {}), ('notes_40000', notes, (0x40000,), {})]
    result += [('track_' + kind, track, about, {}) for kind, about in TRACKS.items()] + [('track_loop', loop, (), {})]
    result += [('device_file', device, ('disk',), {}), ('device_dummy', device, ('dummy',), {}),
               ('device_none', device, ('alsa',), {}), ('device_off', device, ('dummy', '--no-sound'), {}),
               ('device_headless', device, ('dummy', '--headless'), {})]
    for number, (x, z, direction) in entrances().items():
        result.append(('map_%03d' % number, twins, ('mapsound',),
                       dict(toMap=number, toX=x, toZ=z, toDir=direction, seconds=60, save=LATE)))
    return result


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    chosen = [run for run in runs() if any(run[0].startswith(name) for name in names) or (
        not names and (not run[0].startswith('map') or int(run[0][4:]) in SOME_MAPS))]

    def attempt(run):
        title, function, args, more = run
        try:
            return title, True, function(title, *args, **more)
        except AssertionError as error:
            return title, False, str(error)

    failed = 0
    with ThreadPoolExecutor(8) as pool:
        for title, good, text in pool.map(attempt, chosen):
            print('%-16s%s %s' % (title, 'ok:' if good else 'FAILS:', text), flush=True)
            failed += not good
    print('\n%d of %d ok' % (len(chosen) - failed, len(chosen)))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
