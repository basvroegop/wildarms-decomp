#!/usr/bin/env python3
"""start.py -- checks the start of the game and everything that leads back to it, eight runs at a time, in a minute

    port/pk port/tests/start.py [NAME...]

NAME picks runs by the start of their names (port/tests/start/NAME.play); without one, all of them.

    logos       the start-up program: its pictures, the console's reset, and START held to go around the title
    cycle       nobody touches anything: film, title until its music ends, demonstration, title, film
    demo        START ends the demonstration, and the title leads into the game
    back        three times from the title into a save and back with the buttons; then a battle, won
    newgame     a new game from the title, its first map, and back
    skip        START after 0, 1, 6, 31, 156, 781 and 2014 pictures of the film, each time from the console's start
    ending      the script's command for the end, the last film whole, the title, and the game once more
    unpack_...  every picture of both films unpacked by the original's own code beside ours (--film-twins)
    clock_...   the film by the real clock: with a window, without one, with no sound, and on a processor that is busy
In every run every film's pictures have to follow each other without a gap, each at the same distance behind the sound.
What it writes goes to build/port/start/ (never into git): NAME.log, the pictures, and sheet.png with all of them.
"""
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

OUT = Path('build/port/start')
PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
CARD = Path('build/port/cards/wild-arms.14496.mcd')
SLOT = 12                                           # a save of the first hours, on a map with fights
SECTORS = 150                                       # the disc passes that many a second while a film plays
MOST_DRIFT = 20                                     # sectors: two pictures' time; SDL's dummy sound device goes 5% too fast
PICTURE_TIME = 1000 / 15                            # ms
MOVES = {'logos': ['boot', 'boot', 'main'],
         'cycle': ['boot', 'opening', 'main', 'opening'],
         'demo': ['boot', 'opening', 'main', 'opening', 'main'],
         'back': ['boot'] + 4 * ['opening', 'main'],
         'newgame': ['boot', 'opening', 'main', 'opening'],
         'skip': 8 * ['boot', 'opening'],
         'ending': ['boot', 'opening', 'main', 'opening', 'main']}
WHOLE = {'cycle': 2019, 'ending': 4839}             # films to their end, in the pictures the game shows of them
BUSY = 5                                            # programs that never rest beside the game, on its processor


def run(title, *options, env=None, before=()):
    """runs the program; gives its log"""
    done = subprocess.run([*before, 'timeout', '100', PROGRAM, '--card2=none', *options],
                          env=dict(os.environ, **(env or {})), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    if done.returncode:
        stop = re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)
        raise AssertionError('exit %d %s' % (done.returncode, stop[-1] if stop else ''))
    return log


def films(log, most=MOST_DRIFT):
    """checks the films of a log: (pictures of each, sectors that the distance to the sound varies by at most)"""
    counts, drift = [], 0
    for part in re.split(r'film: \d+ pictures shown.*', log):
        shown = [tuple(map(int, found)) for found in
                 re.findall(r'film: picture (\d+) of sector (\d+) shown, the disc at (\d+)', part)]
        if shown:
            assert [number for number, *_ in shown] == list(range(shown[0][0], shown[0][0] + len(shown))), 'a gap'
            behind = [disc - sector for _, sector, disc in shown]
            drift = max(drift, max(behind) - min(behind))
            counts.append(len(shown))
    assert all(out == '0' for out in re.findall(r'pictures shown, (\d+) left out', log)), 'pictures were left out'
    assert drift <= most, 'the pictures move %d sectors against the sound' % drift
    return counts, drift


def costs(log):
    """(milliseconds of work a frame takes, the most)"""
    return tuple(map(float, re.search(r'drawing: ([\d.]+) ms a frame, ([\d.]+) ms at most', log).groups()))


def play(title):
    card = OUT / (title + '.mcd')
    shutil.copy(CARD, card)
    log = run(title, '--headless', '--fast', '--log=sys,cd', '--card1=%s' % card,
              '--play=port/tests/start/%s.play,slot=%d' % (title, SLOT))
    card.unlink()
    programs = re.findall(r'port program \d+: (\w+)', log)
    assert programs == MOVES[title], 'the programs were ' + ' '.join(programs)
    counts, drift = films(log)
    if title in WHOLE:
        assert WHOLE[title] in counts, 'the film has %s pictures' % counts
    words = '%d programs' % len(programs)
    if counts:
        words += '; films of %s pictures, none left out' % ', '.join(map(str, counts))
        words += ', %.0f ms of drift; %.1f ms a frame, at most %.1f' % (1000 * drift / SECTORS, *costs(log))
    return words


def unpack(title, film):
    with open(PROGRAM, 'rb') as file:
        if file.read(5)[4] == 2:
            return 'left out: the 64-bit program does not have the original\'s code'
    log = run(title, '--headless', '--film-twins=' + film)
    assert re.search(r'scales for brightness equal, for colour equal, cosines equal', log), 'the tables differ'
    frames, codes, differ, time = re.search(r'(\d+) frames, (\d+) codes, (\d+) frames differ;.* ([\d.]+) ms a frame',
                                            log).groups()
    assert differ == '0', differ + ' pictures differ'
    return '%s pictures, %s codes, all equal; %s ms to unpack one' % (frames, codes, time)


def clock(title, *options, busy=0):
    env = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy')
    core = str(max(os.sched_getaffinity(0)))
    before = ('taskset', '-c', core) if busy else ()
    others = [subprocess.Popen([*before, sys.executable, '-c', 'while True: pass']) for _ in range(busy)]
    try:
        log = run(title, '--no-fullscreen', '--card1=none', '--log=cd', *options,
                  '--play=port/tests/start/clock.play,pictures=400', env=env, before=before)
    finally:
        for other in others:
            other.kill()
            other.wait()
    # starved of its processor the dummy device goes 10% too slow, in fits; the film follows by the average of a second
    counts, drift = films(log, 2 * MOST_DRIFT if busy else MOST_DRIFT)
    assert counts and counts[0] >= 400, 'the film has %s pictures' % counts
    most = costs(log)[1]
    assert most < PICTURE_TIME / 2 or busy, 'a picture takes %.1f ms' % most
    return '%d pictures, none left out, %.0f ms of drift; %.1f ms a frame, at most %.1f' % (
        counts[0], 1000 * drift / SECTORS, *costs(log))


def runs():
    """(name, function, its arguments), the longest first"""
    result = [(name, play, (), {}) for name in ('cycle', 'ending')]
    result += [('clock_window', clock, ('--window',), {}), ('clock_headless', clock, ('--headless',), {}),
               ('clock_silent', clock, ('--window', '--no-sound'), {}),
               ('clock_busy', clock, ('--window',), dict(busy=BUSY))]
    result += [(name, play, (), {}) for name in MOVES if name not in WHOLE]
    return result + [('unpack_opening', unpack, ('\\STR\\WAOP.STR;1',), {}),
                     ('unpack_ending', unpack, ('\\STR\\WAEND.STR;1',), {})]


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    chosen = [one for one in runs() if not names or any(one[0].startswith(name) for name in names)]

    def attempt(one):
        title, function, args, more = one
        try:
            return title, True, function(title, *args, **more)
        except AssertionError as error:
            return title, False, str(error)

    failed = 0
    with ThreadPoolExecutor(8) as pool:
        for title, good, text in pool.map(attempt, chosen):
            print('%-16s%s %s' % (title, 'ok:' if good else 'FAILS:', text), flush=True)
            failed += not good
    pictures = sorted(path for name in MOVES for path in OUT.glob(name + '-*.png'))
    if pictures:
        subprocess.run([sys.executable, 'port/tools/compare.py', 'sheet', str(OUT / 'sheet.png'), '6',
                        *map(str, pictures)])
    print('\n%d of %d ok; the pictures: %s' % (len(chosen) - failed, len(chosen), OUT / 'sheet.png'))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
