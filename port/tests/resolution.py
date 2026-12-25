#!/usr/bin/env python3
"""resolution.py -- the option "Resolution": a finer picture, and the same game; about two minutes

    port/pk port/tests/resolution.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    drawing         port/tests/finer_test.c, without the game: flat things are blocks, no seams between polygons, the edges
                    where the console has them, no fraction of a corner lost, nothing written elsewhere
    same_...        the same play at 1, 2, 3 and 4 x: the console's video memory, its whole memory, the calls of the libraries
                    and the length are the same at several moments and at the end. In the field, in menus, a battle, the
                    way into one, a Guardian, a flight over the world, a save, and from the logos over the film and the title to the
                    choice of a save
    flat            menus, the title, a film and the field: made smaller again a higher picture is that of 1 x, dot for dot
    fights          battles made smaller again: nearly the picture of 1 x, and nothing has moved by a dot
    slow            a machine on which drawing takes too long: the resolution goes down, the game keeps its pace
    speed           what drawing costs in the field, in menus and in heavy battles, one after the other
    load            the processor time of the whole program with a window, by the real clock

same_... at another resolution from moment to moment is in port/tests/settings.py, whose menu changes it as it opens.

What it writes goes to build/port/resolution/ (never into git); sheet.png has scenes at 1 x above the same at 4 x.
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import deck                                         # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402

OUT = Path('build/port/resolution')
BEST = Path('build/port/cards/SCEVMC0-SCUS94608.mcd')       # a party of level 99
WORLD = Path('build/port/cards/wild-arms.14504.mcd')         # its save 6 has the vehicle that flies
FIELD, SEAL = 12, 1                                 # saves of CARD: on a map with fights, on a seal
FACTORS = (2, 3, 4)
POOL = ThreadPoolExecutor(8)
deck.OUT = OUT


def same_play(scene, slot):
    return 'port/tests/settings/same.play,scene=%d,slot=%d,seed=1,every=0,name=$' % (scene, slot)


def action(encounter, who, kind, number, force=2):
    return ('port/tests/battle/action.play,slot=0,encounter=%d,backdrop=%d,who=%d,kind=%d,action=%d,group=-2,target=-2,'
            'force=%d,picture=$-turn' % (encounter, encounter % 67, who, kind, number, force))


# the script ($: where it may write; $title: the name alone), the card, frames to look at, how it starts
SCENES = {
    'field': (same_play(1, FIELD), CARD, (400, 1500, 2900)),
    'walk': (same_play(4, FIELD), CARD, (600, 1600, 2400)),
    'menus': (same_play(3, FIELD), CARD, (330, 700, 1700, 2600)),
    'battle': (same_play(2, FIELD), CARD, (400, 600, 900)),
    'wipe': ('port/tests/resolution/wipe.play,slot=%d,name=$' % FIELD, CARD, (305, 312, 320, 330, 345, 360, 411)),
    'guardian': (action(1, 0, 5, 2), BEST, (400, 443, 500, 600, 700)),
    'spell': (action(1, 2, 3, 26), BEST, (340, 380, 420)),
    'flight': ('port/tests/vehicle.play,slot=6,kind=1,folder=%s,save=$title' % OUT, WORLD, (900, 1500, 2100)),
    'save': (same_play(5, SEAL), CARD, (450, 560)),
    'title': (same_play(6, FIELD), CARD, (200, 400, 650, 730, 900, 1070), '--intro'),
}


def run(title, scene, *options, limit=100):
    """one scene without a window; gives its log"""
    play, card, _, *more = SCENES[scene]
    base = OUT / title
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', str(limit), PROGRAM, '--headless', '--fast', '--log=sys,cd', '--card2=none',
                           '--card1=%s' % copy, '--play=' + play.replace('$title', title).replace('$', str(base)), *(more or ['--skip-intro']),
                           *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    base.with_suffix('.log').write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(
        re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


def tidy(title):
    """away with what the scripts themselves write"""
    for path in *OUT.glob(title + '-turn*'), *OUT.glob(title + '-1-*.png'), OUT / (title + '.ram'), OUT / (title + '.png'):
        path.unlink(missing_ok=True)


def pictures(title, scene):
    """the option for pictures of a scene's moments, and their files"""
    files = [OUT / ('%s-%d.png' % (title, frame)) for frame in SCENES[scene][2]]
    return '--shot=' + ','.join('%d:%s' % pair for pair in zip(SCENES[scene][2], files)), files


# ===== Without the game =====

def drawing():
    program = '/tmp/finer_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O2', '-msse2', '-mfpmath=sse', '-mstackrealign', '-fwrapv',
                    '-fno-strict-aliasing', '-Wall', '-Wno-parentheses', '-DWORTH_IT=0', '-Iport/sys',
                    '-Iport/psyq', '-o', program, 'port/tests/finer_test.c',
                    'port/psyq/raster.c', 'port/psyq/finer.c', 'port/psyq/corners.c', 'port/sys/fine.c', 'port/sys/laid.c',
                    'port/sys/stage.c'], check=True)
    done = subprocess.run([program, '40'], stdout=subprocess.PIPE)
    text = done.stdout.decode().strip()
    assert done.returncode == 0, text
    return text


# ===== The same game =====

KINDS = {**{'%d x' % factor: ('--resolution=%d' % factor,) for factor in FACTORS}, '4 x, --no-smooth': ('--resolution=4', '--no-smooth')}


def same(scene, kinds=KINDS):
    """kinds: the options to try, by the name for them.
    Some words of the game's memory are places of this program's, which the system puts somewhere else at each start:
    the words in which four runs at 1 x differ are left out, or eight more, for some of these places are often the same."""
    moments = SCENES[scene][2]

    def one(number, *options):
        title = 'same_%s-%d' % (scene, number)
        dumps = [OUT / ('%s-%d.dump' % (title, frame)) for frame in moments]
        videos = [OUT / ('%s-%d.vram.png' % (title, frame)) for frame in moments]
        log = run(title, scene, '--dump=' + ','.join('%d:%s' % pair for pair in zip(moments, dumps)),
                  '--shot-vram=' + ','.join('%d:%s' % pair for pair in zip(moments, videos)), *options)
        last = OUT / (title + '.ram')
        files = [path for path in dumps + videos + [last] if path.exists()]
        found = {path.name[len(title):]: path.read_bytes() for path in files}
        for path in files:
            path.unlink()
        tidy(title)
        lines = [re.sub(r'0x[0-9a-f]{5,}', '', line) for line in log.splitlines()
                 if not re.search('resolution: |drawing: |picture[: ]|memory |port battle: |disc/', line)]
        return found, lines

    first, *others = POOL.map(lambda pair: one(pair[0], *pair[1]), enumerate([()] * 4 + list(kinds.values())))
    assert len(first[0]) >= 2 * len(moments), 'only %d of the moments' % len(first[0])
    most, again = 0, []
    for name, data in first[0].items():
        differ = [[i for i, (a, b) in enumerate(zip(data, other[0][name])) if a != b] if data != other[0][name] else []
                  for other in others]
        noise = {at // 4 * 4 + i for at in set().union(*differ[:3]) for i in range(4)}
        assert name.endswith(('.dump', '.ram')) or not noise, name + ': two runs at 1 x differ'
        most = max(most, len(noise))
        for kind, places in zip(kinds, differ[3:]):
            if set(places) - noise and name.endswith(('.dump', '.ram')):
                again = again or [found[0] for found in POOL.map(one, range(10, 18))]
                noise |= {at // 4 * 4 + i for other in again for at in range(len(data)) if data[at] != other[name][at] for i in range(4)}
            new = sorted(set(places) - noise)
            assert not new, '%s at %s: %d bytes differ, the first at 0x%X' % (name, kind, len(new), new[0])
    for kind, other in zip(kinds, others[3:]):
        assert other[1] == first[1], 'another log at ' + kind
    return '%d looks at the memories, the log and the length are the same%s' % (
        len(first[0]), ' (%d bytes of 2 MB differ anyway)' % most if most else '')


def same_field():
    return same('field')


def same_walk():
    return same('walk')


def same_menus():
    return same('menus')


def same_battle():
    return same('battle')


def same_wipe():
    return same('wipe')


def same_guardian():
    return same('guardian')


def same_flight():
    return same('flight')


def same_save():
    return same('save')


def same_title():
    return same('title')


# ===== The same picture =====

def read(path):
    """a picture of the game's own (screen.c, no filters): its rows as bytes, three a dot"""
    data = path.read_bytes()
    width, height = struct.unpack('>II', data[16:24])
    size = data.index(b'IDAT') - 4
    raw = zlib.decompress(data[size + 8:size + 8 + int.from_bytes(data[size:size + 4], 'big')])
    return [raw[at + 1:at + 1 + width * 3] for at in range(0, height * (width * 3 + 1), width * 3 + 1)]


def blocks(path, plain):
    """how many of the dots of 1 x are not one block of the same colour in the finer picture, how many of those are another
    colour altogether (more than two of the console's 32 steps away on the average), of how many; and that picture's factor"""
    fine, rows = read(path), read(plain)
    by = len(fine) // len(rows)
    other = far = 0
    for y, row in enumerate(rows):
        lines = fine[y * by:y * by + by]
        wide = b''.join(row[x:x + 3] * by for x in range(0, len(row), 3))
        for x in range(0, len(row), 3) if any(line != wide for line in lines) else ():
            block = b''.join(line[x * by:(x + 3) * by] for line in lines)
            if block != row[x:x + 3] * by * by:
                other += 1
                far += any(abs(sum(block[i::3]) / by / by - row[x + i]) > 17 for i in range(3))
    return other, far, len(rows) * len(rows[0]) // 3, by


def flat():
    """What differs are gradients (the shadows of the windows: finer steps), pictures that are stretched (the icon that is
    chosen: each of its dots as wide as the next), and in the field people that turn or lie down, their shadows, lights."""
    def one(scene, factor):
        title = 'flat-%s-%d' % (scene, factor)
        option, files = pictures(title, scene)
        run(title, scene, option, '--resolution=%d' % factor)
        tidy(title)
        return files

    scenes = {'menus': (6, 0.5), 'field': (6, 0.5), 'save': (1, 0), 'title': (0, 0)}
    jobs = [(scene, factor) for scene in scenes for factor in (1, *FACTORS)]
    files = dict(zip(jobs, POOL.map(lambda job: one(*job), jobs)))
    text = []
    for scene, limits in scenes.items():
        found = [blocks(path, plain) for factor in FACTORS for path, plain in zip(files[scene, factor], files[scene, 1])]
        other, far = (100 * sum(looks[i] for looks in found) / sum(looks[2] for looks in found) for i in (0, 1))
        assert other <= limits[0] and far <= limits[1], '%s: %.2f%% of the dots differ, %.2f%% much' % (scene, other, far)
        assert any(looks[3] > 1 for looks in found), scene + ': never finer'
        text.append('%s %.2f%% (%.2f%%)' % (scene, other, far))
    return 'dots that are no blocks of the dots at 1 x (and are another colour): ' + ', '.join(text)


def smaller(path):
    """the greens of a picture, by the console's dots: (rows, factor)"""
    rows = read(path)
    by = max(1, len(rows) // 232)
    result = []
    for y in range(0, len(rows), by):
        lines = [row[1::3] for row in rows[y:y + by]]
        parts = [line[i::by] for line in lines for i in range(by)]
        result.append([sum(dot) / len(dot) for dot in zip(*parts)])
    return result


def fights():
    """The console asks for each dot whether its upper left corner lies in a polygon, so its slanted edges lie half a dot to the
    right and down of the true ones on the average: for a picture without much else that is nearly as near as no move at all.
    That corners and upright edges are exactly in their places is in `drawing`."""
    def one(scene, factor):
        title = 'fights-%s-%d' % (scene, factor)
        option, files = pictures(title, scene)
        run(title, scene, option, '--resolution=%d' % factor)
        tidy(title)
        return files

    def distance(one, other, x, y):
        total = count = 0
        for row, line in zip(one[8 + y:200 + y:3], other[8:200:3]):
            total += sum(abs(a - b) for a, b in zip(row[8 + x:300 + x], line[8:300]))
            count += 292
        return total / count

    scenes = 'battle', 'guardian', 'spell'
    jobs = [(scene, factor) for scene in scenes for factor in (1, 2, 4)]
    files = dict(zip(jobs, POOL.map(lambda job: one(*job), jobs)))
    text = []
    for scene in scenes:
        worst = 0
        for factor in 2, 4:
            for path, plain in zip(files[scene, factor], files[scene, 1]):
                small, console = smaller(path), smaller(plain)
                still = distance(small, console, 0, 0)
                moved = min(distance(small, console, x, y) for x, y in ((-1, 0), (1, 0), (0, -1), (0, 1)))
                assert still < moved * 1.05, '%s: nearer when moved: %.2f, %.2f' % (path.name, still, moved)
                assert still < 12, '%s: %.2f of 255 away' % (path.name, still)
                worst = max(worst, still)
        text.append('%s %.1f' % (scene, worst))
    return 'made smaller, at most so far from 1 x on the average, of 255: ' + ', '.join(text)


# ===== Time =====

def slow(*shape):
    """by the real clock; --slow=N makes drawing take N times as long"""
    def one(number, *options):
        play, card, *_ = SCENES['guardian']
        base = OUT / ('slow-%d' % number)
        copy = base.with_suffix('.mcd')
        shutil.copy(card, copy)
        done = subprocess.run(['timeout', '100', PROGRAM, '--headless', '--skip-intro', '--log=sys', '--card2=none',
                               '--card1=%s' % copy, '--play=' + play.replace('$', str(base)), *options],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = done.stdout.decode('latin1')
        base.with_suffix('.log').write_text(log)
        copy.unlink()
        for path in OUT.glob('slow-%d-turn*' % number):
            path.unlink()
        assert done.returncode == 0, 'exit %d' % done.returncode
        blanks = int(re.search(r'(\d+) vertical blanks', log).group(1))
        return blanks, re.findall(r'resolution: (\d) x', log)

    (usual, _), (blanks, steps) = one(1), one(2, '--resolution=4', '--slow=8', *shape)
    assert steps[0] == '4' and steps[1:2] == ['3'], 'the resolution does not go down: %s' % steps
    assert blanks < usual * 1.08, '%d vertical blanks, not %d' % (blanks, usual)
    return 'drawing eight times as slow: %s x; %d vertical blanks for %d' % (' x, '.join(steps), blanks, usual)


def speed():
    """speed.sh, which runs on another machine as well"""
    done = subprocess.run(['port/tests/speed.sh'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = done.stdout.decode().strip()
    assert done.returncode == 0, text
    for scene, *numbers in (line.replace('/', ' ').split() for line in text.splitlines()[2:]):
        assert float(numbers[-2]) < 12, '%s: %s ms a frame at 4 x' % (scene, numbers[-2])
    return text


def load():
    seconds, text = 8, []
    for scene in 'field', 'battle':
        numbers = []
        for factor in 1, *FACTORS:
            game = deck.Game('load', '--resolution=%d' % factor, play='port/tests/deck/%s.play,slot=9' % scene,
                             card=deck.copy_card('load'), hz=60, draw='none')
            try:
                time.sleep(9 if scene == 'field' else 20)
                before = deck.threads(game.program.pid)
                time.sleep(seconds)
                after = deck.threads(game.program.pid)
                game.end()
            finally:
                game.stop()
            numbers.append(sum(after[t][0] - before[t][0] for t in after if t in before) / 1e6 / seconds)
        text.append('%s %s' % (scene, ' '.join('%.0f' % number for number in numbers)))
    return 'ms of processor time a second, at 1 2 3 4 x: ' + '; '.join(text)


# ===== The sheet =====

SHEET = (('field', 1500), ('menus', 700), ('battle', 600), ('guardian', 443), ('guardian', 600), ('spell', 380), ('flight', 1500),
         ('wipe', 320), ('wipe', 345), ('title', 900))


def write(path, rows):
    def chunk(kind, body):
        return struct.pack('>I', len(body)) + kind + body + struct.pack('>I', zlib.crc32(kind + body))

    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', len(rows[0]) // 3, len(rows), 8, 2, 0, 0, 0)) +
                     chunk(b'IDAT', zlib.compress(b''.join(b'\0' + row for row in rows))) + chunk(b'IEND', b''))


def sheet():
    """scenes at 1 x and at 4 x, as large as each other"""
    def one(job):
        scene, factor = job
        title = 'sheet-%s-%d' % (scene, factor)
        option, files = pictures(title, scene)
        run(title, scene, option, '--resolution=%d' % factor)
        tidy(title)
        return dict(zip(SCENES[scene][2], files))

    jobs = [(scene, factor) for scene in dict(SHEET) for factor in (1, 4)]
    files = dict(zip(jobs, POOL.map(one, jobs)))
    rows = []
    for scene, frame in SHEET:
        pair = []
        for factor in 1, 4:
            picture = read(files[scene, factor][frame])
            by = 1280 * 3 // len(picture[0])
            wide = [b''.join(row[x:x + 3] * by for x in range(0, len(row), 3)).ljust(1280 * 3, b'\0') for row in picture]
            pair.append([row for row in wide for _ in range(max(1, 960 // len(picture)))])
        height = max(map(len, pair))
        for part in pair:
            part += [bytes(1280 * 3)] * (height - len(part))
        rows += [left + b'\xff\0\xff' * 8 + right for left, right in zip(*pair)] + [b'\xff\0\xff' * 2568] * 8
    write(OUT / 'sheet.png', rows)
    for job in files.values():
        for path in job.values():
            path.unlink()
    return '%d scenes, at 1 x beside 4 x' % len(SHEET)


CHECKS = (drawing, same_field, same_walk, same_menus, same_battle, same_wipe, same_guardian, same_flight, same_save,
          same_title, flat, fights, sheet)
ALONE = (slow, speed, load)                         # these measure time


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    deck.SHIM = OUT / 'deck_shim.so'
    subprocess.run(['gcc', '-m32', '-shared', '-fPIC', '-O2', '-Wall', '-o', deck.SHIM, 'port/tests/deck_shim.c', '-ldl'],
                   check=True)
    failed = tried = 0
    for check in CHECKS + ALONE:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        try:
            good, text = True, check()
        except AssertionError as error:
            good, text = False, str(error)
        print('%-14s%s %s' % (check.__name__, 'ok:' if good else 'FAILS:', text), flush=True)
        tried, failed = tried + 1, failed + (not good)
    print('\n%d of %d ok; the pictures: %s' % (tried - failed, tried, OUT / 'sheet.png'))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
