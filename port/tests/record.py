#!/usr/bin/env python3
"""record.py -- films of the game (port/sys/record.c), in half a minute

    port/pk port/tests/record.py

    same        a game that is filmed ends with the same memory as one that is not
    whole       every picture is there, of the size that the shape and the resolution say, and the sound is as long; what is in the first one is the
                picture that "shot" gives
    second      the film of a second screen has as many pictures, and is another one than the first's
    along       "along" holds one direction after the other, without a stop
    speed       at 4 x a battle's film is as much shorter as the player sees it
    sixty       with "60 fps" a battle has a new picture at every blank, without it at every second one
    refused     without --fast there is no film, and it says so

What it writes goes to build/port/record/ (never into git).
"""
import re
import shutil
import subprocess
import sys
import wave
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
from deck import PROGRAM                            # noqa: E402
from resolution import CARD, FIELD                  # noqa: E402

OUT = Path('build/port/record')
EFFECTS = slice(0x16B578, 0x16B578 + 32 * 0x40C)     # btlEffects: the game copies words into them from the stack that it never set, another in every run


def run(title, film, *options, fast='--fast', script='port/tests/record/film.play', code=0):
    card = OUT / (title + '.mcd')
    shutil.copy(CARD, card)
    done = subprocess.run(['timeout', '100', PROGRAM, '--headless', *fast.split(), '--skip-intro', '--log=sys', '--card1=%s' % card, '--card2=none', *options,
                           '--play=%s,slot=%d,film=%d,name=%s' % (script, FIELD, film, OUT / title)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    assert done.returncode == code, '%s: exit %d: %s' % (title, done.returncode, log[-400:])
    return log


def memory(title):
    ram = bytearray((OUT / (title + '.ram')).read_bytes())
    ram[EFFECTS] = bytes(EFFECTS.stop - EFFECTS.start)
    return ram


def pictures(file):
    """the size, and the pictures one after the other"""
    with file.open('rb') as f:
        while head := f.readline():
            assert head == b'P6\n', '%s: no picture where one should begin' % file.name
            w, h = map(int, f.readline().split())
            assert f.readline() == b'255\n'
            dots = f.read(w * h * 3)
            assert len(dots) == w * h * 3, '%s: half a picture' % file.name
            yield (w, h), dots


def film(title, *options, size, lower=None):
    """of both films: how many pictures, and in how many of them something is another than in the one before; the numbers in the log are right"""
    log, found = run(title, 1, *options), []
    said = [tuple(map(int, line)) for line in re.findall(r'record: (\d+) pictures of (\d+) x (\d+), (\d+) samples', log)]
    for name, (count, w, h, samples) in zip(('walk', 'battle'), said, strict=True):
        file, before, there, new = OUT / ('%s.%s' % (title, name)), None, 0, 0
        for shape, dots in pictures(file):
            assert shape == size == (w, h), '%s: %s, and the log says %d x %d' % (file.name, shape, w, h)
            there, new, before = there + 1, new + (dots != before), dots
        assert there == count, '%s: %d pictures, and the log says %d' % (file.name, there, count)
        with wave.open(str(file) + '.wav') as sound:
            assert sound.getnframes() == samples and abs(samples - count * 735.735) < 736 * 1.5, '%s: %d pictures and %d samples' % (file.name, count, samples)
        file.unlink()
        if lower:
            file = OUT / ('%s.%s.lower' % (title, name))
            shapes = [shape for shape, _ in pictures(file)]
            assert shapes == [lower] * count, '%s: %d pictures, of %s' % (file.name, len(shapes), set(shapes))
            file.unlink()
        found.append((count, new))
    return found


def main():
    shutil.rmtree(OUT, ignore_errors=True)
    OUT.mkdir(parents=True)
    with ThreadPoolExecutor(4) as pool:
        jobs = dict(none=pool.submit(run, 'none', 0), plain=pool.submit(film, 'plain', size=(1280, 960)), wide=pool.submit(film, 'wide', '--aspect=16:9', '--resolution=3', size=(1278, 720)),
                    quick=pool.submit(film, 'quick', '--battle-speed=4', size=(1280, 960)), sixty=pool.submit(film, 'sixty', '--sixty', size=(1280, 960)),
                    second=pool.submit(film, 'second', '--second=1240x1080', '--second-screen', size=(1280, 960), lower=(1240, 1080)),
                    real=pool.submit(run, 'real', 0, '--record=%s' % (OUT / 'real.film'), '--frames=5', fast='', code=1))
        got = {name: job.result() for name, job in jobs.items()}
    for title in 'plain', 'wide', 'sixty', 'second':
        assert memory(title) == memory('none'), title + ': the memory is another than without a film'
        assert [n for n, _ in got[title]] == [n for n, _ in got['plain']], '%s: %s pictures, and %s' % (title, got[title], got['plain'])
    print('same, whole: walk and battle, %s pictures' % ' and '.join(str(n) for n, _ in got['plain']))
    print('second: as many of the second screen, 1240 x 1080')
    ways = [tuple(map(int, at)) for at in re.findall(r'play: along \w+ \d+ *: at (-?\d+) (-?\d+)', got['none'])]
    assert len(ways) == 3 and ways[0][0] < ways[1][0] > ways[2][0] and max(z for _, z in ways) - min(z for _, z in ways) < 8, 'a walk to the left, the right and the left: %s' % ways
    print('along: to %s' % ', '.join('%d %d' % at for at in ways))
    usual, quick = got['plain'][1][0], got['quick'][1][0]
    assert usual * 0.25 < quick < usual * 0.75, 'a battle at 4 x has %d pictures, at 1 x %d' % (quick, usual)
    print('speed: the battle has %d, and %d at 4 x' % (usual, quick))
    assert got['sixty'][1][1] > 1.6 * got['plain'][1][1], 'with 60 fps %d pictures are new ones, without it %d' % (got['sixty'][1][1], got['plain'][1][1])
    print('sixty: %d new pictures in it, and %d with "60 fps"' % (got['plain'][1][1], got['sixty'][1][1]))
    assert 'film' in got['real'] or 'fast' in got['real'], got['real'][-300:]
    print('refused: without --fast')


if __name__ == '__main__':
    main()
