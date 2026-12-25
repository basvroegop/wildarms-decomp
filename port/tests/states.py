#!/usr/bin/env python3
"""states.py -- save states (port/sys/state.c); eight runs at a time

    port/pk port/tests/states.py CHECK [NAME...]

NAME picks scenes by the start of their names. CHECK is one of:

    again   a state is kept, the game plays on, the state is taken up, and the game plays the same again: with the same buttons every picture, every
            part of the state and the sound are the same as the first time (port/sys/statetest.c). In the field, on the way through doors, in
            the menus, in battles, in the air, in the middle of the wipe before a battle; also with a wider and finer picture

    other   a state and the pictures after it are written to a file, by the ordinary build. The other build (make -C port other) has every address
            of ours somewhere else: the same scene gives the same state there, for a state has no address of ours. And it takes up the
            first one's, from the title, from the choice of a save, from the field and from a battle, and plays the same

What it writes goes to build/port/states/ (never into git).
"""
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
from deck import PROGRAM                            # noqa: E402
import resolution                                   # noqa: E402

OUT = Path('build/port/states')
OTHER = 'build/port/wildarms-other'
POOL = ThreadPoolExecutor(len(os.sched_getaffinity(0)))
WAV_HEADER = 44
LEFTOVERS = 200                                     # words of the memory that may differ: see statetest.c
SHAPE = ('--aspect=16:10', '--fill-strips', '--resolution=2', '--small-map=upperright', '--buttons=xbox')
# a scene of resolution.py, the picture at which the state is kept, how many are played twice
AGAIN = {
    'field': ('field', 1500, 600),
    'talk': ('field', 2300, 600),
    'walk': ('walk', 600, 270),                         # then a card is looked at, which takes longer where it has not been looked at before
    'doors': ('walk', 1700, 600),
    'menu': ('menus', 700, 300),
    'shop': ('menus', 1700, 300),
    'battle': ('battle', 600, 230),
    'wipe': ('wipe', 320, 45),
    'guardian': ('guardian', 500, 110),
    'spell': ('spell', 380, 90),
    'flight': ('flight', 1500, 600),
}


def play(title, scene, *options, limit=600, program=PROGRAM):
    script, card, _, *more = resolution.SCENES[scene]
    base = OUT / title
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', str(limit), program, '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                           '--play=' + script.replace('$title', title).replace('$', str(base)).replace('build/port/resolution', str(OUT)),
                           *(more or ['--skip-intro']), *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    log = done.stdout.decode('latin1')
    base.with_suffix('.log').write_text(log)
    return done.returncode, log


def slice_of(log, wav, begins, ends):
    """the sound between two places that the log names"""
    data = memoryview(wav.read_bytes())[WAV_HEADER:].cast('h')
    return [data[int(a) // 2:int(b) // 2] for a, b in zip(re.findall(begins, log), re.findall(ends, log))]


def compare_sounds(first, second):
    """how many samples differ, and the first and last place, for each state of a run"""
    found = []
    for a, b in zip(first, second):
        if a == b:
            found.append((0, 0, 0))
            continue
        places = [i for i, (x, y) in enumerate(zip(a, b)) if x != y]
        found.append((len(places) + abs(len(a) - len(b)), places[0] if places else 0, places[-1] if places else 0))
    return found


def first_sounds(log, wav):
    return slice_of(log, wav, r'state-test: begins .* sound at (\d+)', r'state-test: first sound to (\d+)')


def second_sounds(log, wav):
    return slice_of(log, wav, r'state-test: again .* sound at (\d+)', r'state-test: ends .* sound to (\d+)')


def differences(log):
    """words of the memory at the end; the other parts"""
    memory = [int(n) for n in re.findall(r'state-test: differs: memory: (\d+) words', log)]
    return sum(memory), [line for line in re.findall(r'state-test: differs: (.*)', log) if not line.startswith('memory:')]


def one_again(job):
    name, wide = job
    scene, at, count = AGAIN[name]
    title = name + '-wide' * wide
    wav = OUT / (title + '.wav')
    code, log = play(title, scene, '--state-test=%d:%d' % (at, count), '--wav=%s' % wav, *(SHAPE if wide else ()))
    memory, others = differences(log)
    size = re.search(r'state-test: begins at frame (\d+), (\d+) bytes', log)
    screen = re.search(r'state-test: screen: (.*)', log)
    noise = compare_sounds(first_sounds(log, wav), second_sounds(log, wav)) if wav.exists() else []
    wav.unlink(missing_ok=True)
    good = code == 0 and size and screen and not others and noise and not noise[0][0] and memory <= LEFTOVERS
    return good, '%-14s %s: %s bytes; memory %d words; screen %s; sound %s%s%s' % (
        title, 'ok' if good else 'FAILS', size and size[2], memory, screen and screen[1], noise,
        '; exit %d' % code if code else '', ''.join('\n    ' + line for line in others))


def again(names):
    jobs = [(name, wide) for name in AGAIN if not names or name.startswith(tuple(names)) for wide in (0, 1)]
    good = True
    for ok, text in POOL.map(one_again, jobs):
        print(text, flush=True)
        good &= bool(ok)
    return good


def read_record(path):
    """the state and the end of a file of --state-record: the name and the bytes of each part"""
    data = path.read_bytes()
    at, bodies = 24, []
    for _ in range(2):
        size, = struct.unpack_from('<I', data, at)
        bodies.append(chunks(data[at + 4:at + 4 + size]))
        at += 4 + size
    return bodies


def chunks(body):
    parts, at = {}, 0
    while at < len(body):
        name, size, kind, version = struct.unpack_from('<56sIhh', body, at)
        parts[name.rstrip(b'\0').decode()] = body[at + 64:at + 64 + size]
        at += 64 + (size + 7) // 8 * 8
    return parts


def words_differ(a, b):
    return sum(x != y for x, y in zip(memoryview(a).cast('I'), memoryview(b).cast('I'))) if a != b else 0


# Some effects of spells count a number that the game has never set (port/README.md, "A higher resolution"): it is what earlier calls left on the
# stack, and that is another program's. A few of their sprites play longer or shorter there. Nothing else may differ.
BY_LEFTOVERS = {'spell': (1000, 'video memory')}


# where the other program is when it takes the state up: a frame and how it is started
PLACES = {
    'title': (1000, ('--intro',)),
    'saves': (250, ('--skip-intro',)),
    'field': (1200, 'field'),
    'battle': (700, 'battle'),
}


def one_other(name):
    """a state of the ordinary build, and what came after it: in the other build it has to be the same"""
    scene, at, count = AGAIN[name]
    most, but = BY_LEFTOVERS.get(name, (LEFTOVERS, 'nothing'))
    files = {program: OUT / ('%s-%s.record' % (name, program)) for program in ('this', 'other')}
    logs = {}
    for program, path in files.items():
        wav = path.with_suffix('.wav')
        code, logs[program] = play(path.stem, scene, '--state-test=%d:%d' % (at, count), '--state-record=%s' % path, '--wav=%s' % wav,
                                   program=PROGRAM if program == 'this' else OTHER)
        if code or not path.exists():
            return False, '%s: the run of the %s program failed: exit %d' % (name, program, code)
    lines, good = [], True

    # the same moment in both builds: whatever differs has an address of ours
    for what, a, b in zip(('state', 'end'), *map(read_record, files.values())):
        wrong = {part: words_differ(a[part], b[part]) for part in a if part not in b or a[part] != b[part]}
        leftovers = wrong.pop('memory', 0)
        extra = set(b) - set(a)
        fine = not wrong and leftovers <= LEFTOVERS and extra == {'sys/statetest.c:testPart'}
        good &= fine
        lines.append('%s of both builds %s: %d words of the memory%s' % (what, 'ok' if fine else 'FAILS', leftovers,
                                                                       ''.join(', %s %d' % item for item in wrong.items())))
    first = first_sounds(logs['this'], files['this'].with_suffix('.wav'))
    for place, (frame, options) in PLACES.items():
        title = '%s-in-%s' % (name, place)
        wav = OUT / (title + '.wav')
        replay = '--state-replay=%d:%s' % (frame, files['this'])
        if isinstance(options, str):
            code, log = play(title, options, replay, '--wav=%s' % wav, program=OTHER)
        else:
            card = OUT / (title + '.mcd')
            shutil.copy(resolution.CARD, card)
            done = subprocess.run(['timeout', '600', OTHER, '--headless', '--fast', '--log=sys', '--card1=%s' % card, '--card2=none', replay,
                                   '--wav=%s' % wav, '--frames=9000', *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            code, log = done.returncode, done.stdout.decode('latin1')
            (OUT / (title + '.log')).write_text(log)
            good &= card.read_bytes() == Path(resolution.CARD).read_bytes()
            card.unlink()
        memory, others = differences(log)
        screen = re.search(r'state-test: screen: (.*)', log)
        noise = compare_sounds(first, second_sounds(log, wav))
        wav.unlink(missing_ok=True)
        fine = (not code and screen and all(line.startswith(but) for line in others) and memory <= most and noise and not noise[0][0]
                and (others or screen[1].startswith('0 pictures')))
        good &= bool(fine)
        lines.append('taken up from the %s %s: memory %d words; screen %s; sound %s%s%s' % (
            place, 'ok' if fine else 'FAILS', memory, screen and screen[1], noise, '; exit %d' % code if code else '',
            ''.join('\n        ' + line for line in others)))
    for path in files.values():
        path.with_suffix('.wav').unlink()
        path.unlink()
    return good, name + ''.join('\n    ' + line for line in lines)


def other(names):
    good = True
    for ok, text in POOL.map(one_other, [name for name in AGAIN if not names or name.startswith(tuple(names))]):
        print(text, flush=True)
        good &= bool(ok)
    return good


def main():
    checks = dict(again=again, other=other)
    if len(sys.argv) < 2 or sys.argv[1] not in checks:
        print(__doc__)
        return 2
    OUT.mkdir(parents=True, exist_ok=True)
    return not checks[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    sys.exit(main())
