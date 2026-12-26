#!/usr/bin/env python3
"""cores.py -- the game's pictures drawn by several cores, and in fast forward only when they are looked at (port/sys/laid.c): every dot is
what it is when one core draws them one after another

    port/pk port/tests/cores.py CHECK [NAME...]

What is compared is a sum of every picture of a run, of every one between two of a battle's, and now and then of the whole video memory
(--log=dots). In fast forward the program looks at one picture in four, as the window does. CHECK is one of:

    scenes  the scenes of resolution.py: the field, menus, a battle, the ways into one, a Guardian, a spell, a flight, a save, film and title. NAME
            picks some. Each at 1, 2, 3 or 4 x and in one of the shapes below: one core, two, four, and fast forward at 4 x. ALL=1:
            each at every resolution in every shape, a quarter of an hour
    battles the battles of battles.py, at 3 x and 16:10 with the strips filled and "Battles at 60" (RESOLUTION, ASPECT; FILL=no). NAME picks
            some by the start of their names; without one all of them, which takes three hours. One core, four, and fast forward at 4 x
    before  the same pictures of the scenes as another program makes: BEFORE=FILE
    speed   how fast fast forward really is, by the real clock with a window: in the field, at 2, 3 and 4 x, at each resolution (a battle: battlespeed.py pace),
            16:10 with the strips filled; as it is, and with drawing 2 (about a Steam Deck) and 3 times as slow. Alone on
            the machine, three minutes

What it writes goes to build/port/cores/ (never into git).
"""
import hashlib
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
import deck                                         # noqa: E402
import forward                                      # noqa: E402
from resolution import SCENES                       # noqa: E402

OUT = Path('build/port/cores')
PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
POOL = ThreadPoolExecutor(8)
SHAPES = {
    '4:3': (),
    '16:10': ('--aspect=16:10',),
    '16:10 filled': ('--aspect=16:10', '--fill-strips'),
    '21:9': ('--aspect=screen', '--screen=3440x1440'),
    '21:9 filled': ('--aspect=screen', '--screen=3440x1440', '--fill-strips'),
    'from far, 16:10 filled': ('--aspect=16:10', '--fill-strips', '--field-zoom=1/2', '--world-zoom=1/2'),
    'from near': ('--field-zoom=3/2', '--world-zoom=4/3'),
}
BY = 4
AGAIN = 8
FORWARD = ('--fast-forward=%d' % BY, '--battle-speed=%d' % BY, '--press=100:tab*2')     # the second in battles
WAYS = {'one core': ('--cores=1',), 'two': ('--cores=2',), 'four': ('--cores=4',), 'fast forward': ('--cores=4', *FORWARD),
        'fast forward, one core': ('--cores=1', *FORWARD)}


def run(title, scene, *options, program=PROGRAM):
    play, card, _, *more = SCENES[scene]
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', '300', program, '--headless', '--fast', '--card2=none', '--card1=%s' % copy, *(more or ['--skip-intro']),
                           '--play=' + play.replace('folder=build/port/resolution', 'folder=%s' % OUT).replace('$title', title).replace(
                               '$', str(OUT / title)), *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    for path in OUT.glob(title + '*'):
        if '.look' not in path.name:
            path.unlink()
    log = done.stdout.decode('latin1')
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, log[-300:])
    return log


def sums(log):
    return re.findall(r'frame (\d+): ((?:picture|the one|and video).*)', log)


def differ(usual, other, forward):
    """what is wrong with the other's sums, or None"""
    if forward:                                     # after the first frames, for the button is not down yet
        usual, other = ([(frame, text) for frame, text in one if 'the one' not in text and int(frame) > BY
                         and ('and video' in text or int(frame) % BY == 0)] for one in (usual, other))
    if len(usual) < 5:
        return 'only %d pictures' % len(usual)
    for one, two in itertools.zip_longest(usual, other):
        if one != two:
            return 'frame %s: %s, not %s' % (*(two or ('-', 'nothing')), one and one[1])
    return None


def scenes(names):
    def one(job):
        number, (scene, factor, shape, way) = job
        return sums(run('scene%04d' % number, scene, '--log=dots', '--sixty', '--resolution=%d' % factor, *SHAPES[shape], *WAYS[way]))

    wanted = [scene for scene in SCENES if not names or scene in names]
    if os.environ.get('ALL'):
        kinds = list(itertools.product(wanted, (1, 2, 3, 4), SHAPES))
    else:
        kinds = [(scene, 1 + (i + j) % 4, list(SHAPES)[(2 * i + 3 * j) % len(SHAPES)]) for i, scene in enumerate(wanted) for j in range(4)]
    jobs = [(*kind, way) for kind in kinds for way in WAYS]
    found = dict(zip(jobs, POOL.map(one, enumerate(jobs))))
    wrong = pictures = 0
    for kind in kinds:
        usual = found[(*kind, 'one core')]
        pictures += len(usual)
        for way in list(WAYS)[1:]:
            text = differ(usual, found[(*kind, way)], 'forward' in way)
            wrong += text is not None
            if text:
                print('%s at %d x, %s, %s: %s' % (*kind, way, text), flush=True)
    print('%d scenes, %d pictures, each drawn in %d ways: %s' % (len(kinds), pictures, len(WAYS), '%d DIFFER' % wrong if wrong else 'all the same'))
    return wrong


def battles(names):
    """A few effects of the game read a variable that was never set, so what they draw can change from one run to the next, with one core too
    (port/README.md, "The notes lie beside the game's stack"). So a battle that differs is run with one core again, up to AGAIN times: it
    counts as the same when that draws it as well."""
    def play(way, folder, chosen):
        shutil.rmtree(folder, ignore_errors=True)
        folder.mkdir(parents=True)
        subprocess.run([sys.executable, 'port/tests/battles.py', '--log=dots,sys', '--resolution=' + os.environ.get('RESOLUTION', '3'),
                        '--aspect=' + os.environ.get('ASPECT', '16:10'), '--option=--sixty', *options,
                        *('--option=' + option for option in ways[way]), *chosen], env=dict(os.environ, OUT=str(folder)), stdout=subprocess.DEVNULL)
        for path in folder.glob('*.png'):
            path.unlink()
        return {path.stem: sums(path.read_text('latin1')) for path in sorted(folder.glob('*.log'))}

    ways = {'one core': WAYS['one core'], 'four': WAYS['four'], 'fast forward': WAYS['fast forward']}
    options = [] if os.environ.get('FILL') == 'no' else ['--option=--fill-strips']
    found = {way: play(way, OUT / ('battles%d' % i), names) for i, way in enumerate(ways)}
    usual = found['one core']
    open_ = {(name, way): differ(usual[name], found[way].get(name, []), 'forward' in way) for name in usual for way in list(ways)[1:]}
    open_ = {key: text for key, text in open_.items() if text}
    unset = set()
    for _ in range(AGAIN):
        if not open_:
            break
        more = play('one core', OUT / 'battles_again', sorted({name for name, _ in open_}))
        for name, way in list(open_):
            if differ(more.get(name, []), found[way].get(name, []), 'forward' in way) is None:
                del open_[name, way]
                unset.add(name)
    for (name, way), text in open_.items():
        print('%s, %s: %s' % (name, way, text))
    print('%d battles, %d pictures, each drawn in %d ways: %s%s' % (len(usual), sum(map(len, usual.values())), len(ways),
          '%d DIFFER' % len(open_) if open_ else 'all the same',
          '; one core draws these in more than one way: ' + ' '.join(sorted(unset)) if unset else ''))
    return len(open_)


def before(names):
    def one(job):
        number, (scene, factor, shape, program) = job
        title = 'before%04d' % number
        files = [OUT / ('%s-%d.look.png' % (title, frame)) for frame in frames]
        videos = [OUT / ('%s-%d.look.vram.png' % (title, frame)) for frame in frames[::6]]
        run(title, scene, '--shot=' + ','.join('%d:%s' % pair for pair in zip(frames, files)),
            '--shot-vram=' + ','.join('%d:%s' % pair for pair in zip(frames[::6], videos)),
            '--resolution=%d' % factor, *SHAPES[shape], program=program)
        looks = [hashlib.md5(path.read_bytes()).digest() if path.exists() else None for path in files + videos]
        for path in files + videos:
            path.unlink(missing_ok=True)
        return looks

    frames = range(301, 3000, 97)
    wanted = [scene for scene in SCENES if not names or scene in names]
    kinds = [(scene, 1 + (i + j) % 4, list(SHAPES)[(2 * i + 3 * j) % len(SHAPES)]) for i, scene in enumerate(wanted) for j in range(4)]
    jobs = [(*kind, program) for kind in kinds for program in (os.environ['BEFORE'], PROGRAM)]
    found = dict(zip(jobs, POOL.map(one, enumerate(jobs))))
    wrong = pictures = 0
    for kind in kinds:
        old, new = found[(*kind, os.environ['BEFORE'])], found[(*kind, PROGRAM)]
        others = [i for i, (a, b) in enumerate(zip(old, new)) if a != b]
        pictures += sum(look is not None for look in old)
        wrong += len(others)
        if others:
            print('%s at %d x, %s: %d differ, the first is number %d' % (*kind, len(others), others[0]))
    print('%d scenes, %d pictures: %s' % (len(kinds), pictures, '%d DIFFER' % wrong if wrong else 'as before'))
    return wrong


def speed(names):
    deck.PROGRAM = PROGRAM
    forward.OUT = deck.OUT = OUT
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
    for slow in 1, 2, 3:
        for place in ('field',):
            print('%s%s: times as fast at 4 x, and at 3 and 2 x if that is not reached' % (
                place, ', drawing %d times as slow' % slow if slow > 1 else ''))
            for factor in range(1, 5):
                found = []
                for by in 4, 3, 2:
                    if found and found[-1] > by + 0.95:
                        break
                    game = forward.beat('speed', '--fast-forward=%d' % by, '--resolution=%d' % factor, '--slow=%d' % slow,
                                        *SHAPES['16:10 filled'], each=1)
                    try:
                        forward.push(game, 1)
                        time.sleep(0.5)
                        found.append(forward.rate(game, 3) / forward.BLANKS)
                        forward.push(game, 0)
                        log = game.end()[1]
                    finally:
                        game.stop()
                at = re.findall(r'resolution: (\d) x', log)
                print('    at %d x:  %s%s' % (factor, '  '.join('%.2f' % rate for rate in found),
                                             '   (the resolution goes down to %s x)' % at[-1] if at and int(at[-1]) < factor else ''), flush=True)
    return 0


def main():
    check, *names = sys.argv[1:] or ['scenes']
    OUT.mkdir(parents=True, exist_ok=True)
    return {'scenes': scenes, 'battles': battles, 'before': before, 'speed': speed}[check](names) != 0


if __name__ == '__main__':
    sys.exit(main())
