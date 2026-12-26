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

    files   files that are damaged, cut off, changed, foreign, of another disc, of older and newer ports: each is said to be what it is, or taken up,
            and the game goes on; the player's card, settings and the file are the same afterwards

    look    what the page shows of a state, with one, two and three in the party, is the same from the file as from the game; the list on the title.
            Look at sheet-look.png and sheet-list.png

    ring    a state from the icon in the main menu, taken up when that is closed: it is open again with the cursor there

    save    a state is taken up and then the game is saved at a seal: that save is good and loads, with the maps that the party has seen in it, and the
            others on the card are as they were

    windows (image wildarms-wine, with both programs) a state of Linux in the program for Windows, and the other way round
    wasm    the same with the 64-bit program (make -C port WASM=1) in place of the one for Windows

    maps    a walk through every map (as tour.sh; it needs the listings of tools/dk make maps), with "again" every few seconds. The walk has to end as
            it does without: at the same place, with the same words in the log
    battles the same with every battle of battles.py: every action, state, group of monsters. NAME: as there. About 15 minutes
    plays   the same with other long scripts: menus, editors, saving, a new game, the title and the films

What it writes goes to build/port/states/ (never into git).
"""
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
from deck import PROGRAM                            # noqa: E402
import cards                                        # noqa: E402
import compare                                      # noqa: E402
import resolution                                   # noqa: E402

OUT = Path('build/port/states')
OTHER = 'build/port/wildarms-other'
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')      # or build/port/wasm/windows/wildarms.exe, the 64-bit one
WASM = 'build/port/wasm/x86-64/wildarms'
POOL = ThreadPoolExecutor(len(os.sched_getaffinity(0)))
WAV_HEADER = 44
LEFTOVERS = 200                                     # words of the memory that may differ in another program: see BY_LEFTOVERS
SHAPE = ('--aspect=16:10', '--fill-strips', '--resolution=3', '--small-map=upperright', '--buttons=xbox', '--sixty', '--quick-battle')
ZOOM = ('--field-zoom=1/2', '--world-zoom=2/3')       # with that one: port/game/zoom.c has a picture of its own of the field
# a scene of resolution.py, the picture at which the state is kept, how many are played twice
AGAIN = {
    'field': ('field', 1500, 600),
    'talk': ('field', 2300, 600),
    'walk': ('walk', 600, 270),                         # then a card is looked at, which takes longer where it has not been looked at before
    'doors': ('walk', 1700, 600),
    'menu': ('menus', 700, 300),
    'shop': ('menus', 1700, 300),
    'battle': ('battle', 600, 230),
    'into': ('battle', 295, 200),                       # also with the quick way into a battle, whose hidden part has no states
    'wipe': ('wipe', 320, 45),
    'guardian': ('guardian', 500, 110),
    'spell': ('spell', 380, 90),
    'flight': ('flight', 1500, 600),
}


def shape_of(name, without_quick=('wipe',)):
    return [option for option in SHAPE if name not in without_quick or option != '--quick-battle']


def other_shape_of(name):
    """for a state of a run without them; the quick way into a battle takes another course than the original's"""
    return shape_of(name, ('wipe', 'into'))


def command_of(program):
    return ['wine', program] if program == WINDOWS else [program]


def play(title, scene, *options, limit=600, program=PROGRAM):
    script, card, _, *more = resolution.SCENES[scene]
    base = OUT / title
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', str(limit), *command_of(program), '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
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
    title = name + ('', '-wide', '-zoom')[wide]
    wav = OUT / (title + '.wav')
    code, log = play(title, scene, '--state-test=%d:%d' % (at, count), '--wav=%s' % wav, *(shape_of(name) if wide else ()), *(ZOOM if wide == 2 else ()))
    memory, others = differences(log)
    size = re.search(r'state-test: begins at frame (\d+), (\d+) bytes', log)
    screen = re.search(r'state-test: screen: (.*)', log)
    noise = compare_sounds(first_sounds(log, wav), second_sounds(log, wav)) if wav.exists() else []
    wav.unlink(missing_ok=True)
    good = code == 0 and size and screen and not others and noise and not noise[0][0] and not memory
    return good, '%-14s %s: %s bytes; memory %d words; screen %s; sound %s%s%s' % (
        title, 'ok' if good else 'FAILS', size and size[2], memory, screen and screen[1], noise,
        '; exit %d' % code if code else '', ''.join('\n    ' + line for line in others))


def again(names):
    jobs = [(name, wide) for name in AGAIN if not names or name.startswith(tuple(names)) for wide in (0, 1, 2)]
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


# what the port notes only with some settings on: the quick way into a battle, and doors for the maps
BY_SETTINGS = 'psyq/wide.c:wipeQuick', 'game/mapview.c:'


def replayed(name, place, record, first, program, shape=()):
    """takes up a record in another program, which is at that place; with other settings the screen shows another picture of the same"""
    most, but = BY_LEFTOVERS.get(name, (LEFTOVERS, 'nothing'))
    frame, options = PLACES[place]
    title = '%s-in-%s%s' % (record.stem, place, '-wide' * bool(shape))
    wav = OUT / (title + '.wav')
    replay = '--state-replay=%d:%s' % (frame, record)
    same_card = True
    if isinstance(options, str):
        code, log = play(title, options, replay, '--wav=%s' % wav, *shape, program=program)
    else:
        card = OUT / (title + '.mcd')
        shutil.copy(resolution.CARD, card)
        done = subprocess.run(['timeout', '600', *command_of(program), '--headless', '--fast', '--log=sys', '--card1=%s' % card, '--card2=none',
                               replay, '--wav=%s' % wav, '--frames=9000', *options, *shape], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        code, log = done.returncode, done.stdout.decode('latin1')
        (OUT / (title + '.log')).write_text(log)
        same_card = card.read_bytes() == Path(resolution.CARD).read_bytes()
        card.unlink()
    memory, others = differences(log)
    screen = re.search(r'state-test: screen: ([^\r\n]*)', log)
    noise = compare_sounds(first, second_sounds(log, wav))
    wav.unlink(missing_ok=True)
    fine = (not code and screen and all(line.startswith(but) or shape and line.startswith(BY_SETTINGS) for line in others) and memory <= most and noise and not noise[0][0]
            and (others or shape or screen[1].startswith('0 pictures')) and same_card)
    return bool(fine), 'taken up from the %s%s %s: memory %d words; screen %s; sound %s%s%s%s' % (
        place, ' in another shape' * bool(shape), 'ok' if fine else 'FAILS', memory, screen and screen[1], noise, '; exit %d' % code if code else '',
        '' if same_card else '; THE CARD HAS CHANGED', ''.join('\n        ' + line for line in others))


def one_across(name, second):
    """a state of each program and what came after it, in the other one"""
    scene, at, count = AGAIN[name]
    lines, good = [], True
    for system, program, there in ('linux', PROGRAM, second), ('windows' if second == WINDOWS else 'wasm', second, PROGRAM):
        path = OUT / ('%s-%s.record' % (name, system))
        wav = path.with_suffix('.wav')
        code, log = play(path.stem, scene, '--state-test=%d:%d' % (at, count), '--state-record=%s' % path, '--wav=%s' % wav, program=program)
        if code or not path.exists():
            return False, '%s: the run of %s failed: exit %d' % (name, program, code)
        for shape in (), SHAPE:
            fine, text = replayed(name, 'saves', path, first_sounds(log, wav), there, shape and other_shape_of(name))
            good &= fine
            lines.append('a state of %s %s' % (system.capitalize(), text))
        wav.unlink()
        path.unlink()
    return good, name + ''.join('\n    ' + line for line in lines)


def windows(names):
    os.environ.update(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    subprocess.run(['wineboot', '-i'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return across(names, WINDOWS)


def wasm(names):
    return across(names, WASM)


def across(names, second):
    parts = [sorted(subprocess.run([*command_of(program), '--state-parts'], stdout=subprocess.PIPE, check=True).stdout.decode().split('\n'))
             for program in (PROGRAM, second)]
    parts[1] = sorted(line.rstrip('\r') for line in parts[1])
    good = parts[0] == parts[1] and len(parts[0]) > 100
    print('the parts of both programs: %s' % ('the same' if good else 'DIFFERENT ' + ', '.join(sorted(set(parts[0]) ^ set(parts[1]))[:20])))
    for program, there in (PROGRAM, second), (second, PROGRAM):
        state, same_card = keep(program)
        for start in 1, 2, 3:                       # the title, the field, the choice of a save
            ok, text = one_case(('whole-of-' + Path(program).stem + '-' + Path(program).suffix[1:], state, None, start, there))
            print(text)
            good &= ok and same_card
    with ThreadPoolExecutor(4) as pool:
        for ok, text in pool.map(lambda name: one_across(name, second), [name for name in AGAIN if not names or name.startswith(tuple(names))]):
            print(text, flush=True)
            good &= ok
    return good


def one_other(name):
    """a state of the ordinary build, and what came after it: in the other build it has to be the same"""
    scene, at, count = AGAIN[name]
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
    for place in PLACES:
        fine, text = replayed(name, place, files['this'], first, OTHER)
        good &= fine
        lines.append(text)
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


# ===== Files =====

HEAD = '<8s4I28s6i6I'                               # stateHead_t of port/sys/statefile.c
HEAD_BYTES = struct.calcsize(HEAD)
VERSION, DISC, PICTURE_W, BODY, PACKED, REST_SUM, HEAD_SUM = 1, 3, 12, 14, 15, 16, 17         # places in it


def more(data, count, at):
    while count >= 15:
        count, at = count + data[at], at + 1
        if data[at - 1] != 255:
            break
    return count, at


def unpack(data, size):
    """pack.c, the other way round"""
    out, at = bytearray(), 0
    while at < len(data):
        step, at = data[at], at + 1
        plain, count = step >> 4, step & 15
        plain, at = more(data, plain, at)
        out += data[at:at + plain]
        at += plain
        if at == len(data):
            break
        back, at = data[at] | data[at + 1] << 8, at + 2
        count, at = more(data, count, at)
        for _ in range(count + 4):
            out.append(out[-back])
    assert len(out) == size
    return bytes(out)


def pack(body):
    """all of it in one step, as it is"""
    more, count = bytearray(b'\xF0'), len(body) - 15
    return bytes(more + b'\xFF' * (count // 255) + bytes([count % 255]) + body)


def with_sums(head, rest):
    head = list(head)
    head[REST_SUM] = zlib.crc32(rest)
    head[HEAD_SUM] = zlib.crc32(struct.pack(HEAD, *head)[:-4])
    return struct.pack(HEAD, *head) + rest


def changed(data, **values):
    """a state with other numbers in its head"""
    head = list(struct.unpack_from(HEAD, data))
    for name, value in values.items():
        head[globals()[name]] = value
    return with_sums(head, data[HEAD_BYTES:])


def rebuilt(data, change):
    """a state whose parts have been changed: change gets the rows [name, kind, version, bytes]"""
    head = list(struct.unpack_from(HEAD, data))
    picture = head[PICTURE_W] * head[PICTURE_W + 1] * 3
    body, at, rows = unpack(data[HEAD_BYTES + picture:], head[BODY]), 0, []
    while at < len(body):
        name, size, kind, version = struct.unpack_from('<56sIhh', body, at)
        rows.append([name.rstrip(b'\0').decode(), kind, version, body[at + 64:at + 64 + size]])
        at += 64 + (size + 7) // 8 * 8
    change(rows)
    body = b''.join(struct.pack('<56sIhh', name.encode(), len(part), kind, version) + part + bytes(-len(part) % 8)
                    for name, kind, version, part in rows)
    packed = pack(body)
    head[BODY], head[PACKED] = len(body), len(packed)
    return with_sums(head, data[HEAD_BYTES:HEAD_BYTES + picture] + packed)


def set_part(name, version=None, size=None):
    def change(rows):
        row = next(row for row in rows if row[0] == name)
        row[2] = row[2] if version is None else version
        row[3] = row[3] if size is None else (row[3] + bytes(size))[:size]
    return change


def change_jump(rows):
    """to a function that there is not"""
    row = next(row for row in rows if row[0] == 'jumps')
    row[3] = row[3][:4] + b'\x01\0\0\x80' + row[3][8:]


def without(name):
    def change(rows):
        rows[:] = [row for row in rows if row[0] != name]
    return change


PART = 'psyq/libc.c:randomSeed'


def cases(good):
    """a file, and what the log has to say; None: it is taken up"""
    damaged = 'This file is damaged.'
    flip = random.Random(7)

    def flipped(at):
        return good[:at] + bytes([good[at] ^ 1 << flip.randrange(8)]) + good[at + 1:]

    yield 'whole', good, None
    yield 'empty', b'', damaged
    for size in 5, HEAD_BYTES - 9, HEAD_BYTES, HEAD_BYTES + 1000, len(good) // 2, len(good) - 1:
        yield 'cut-%d' % size, good[:size], damaged
    yield 'longer', good + b'x', damaged
    yield 'foreign', bytes(flip.randrange(256) for _ in range(5000)), 'This file is not a save state.'
    yield 'card', Path(resolution.CARD).read_bytes(), 'This file is not a save state.'
    for at in 9, 30, 60, HEAD_BYTES - 1:
        yield 'head-%d' % at, flipped(at), 'newer port' if 8 <= at < 12 else damaged
    for at in HEAD_BYTES + 5, len(good) // 2, len(good) - 5:
        yield 'body-%d' % at, flipped(at), damaged
    yield 'newer', changed(good, VERSION=3), 'It is from a newer port than this.'
    yield 'no-mods', changed(good, VERSION=2), damaged            # 2 is one that was made with mods (mods.py tries those)
    yield 'disc', changed(good, DISC=1), 'It belongs to another disc.'
    yield 'huge', changed(good, BODY=0xFFFFFFF0), damaged
    yield 'wrong-size', changed(good, BODY=struct.unpack_from(HEAD, good)[BODY] + 8), damaged
    yield 'repacked', rebuilt(good, lambda rows: None), None
    yield 'other-order', rebuilt(good, lambda rows: rows.reverse()), None
    yield 'part-newer', rebuilt(good, set_part(PART, version=9)), 'It is from a newer port than this.'
    yield 'part-older', rebuilt(good, set_part(PART, version=0)), 'It is from an older port than this can read.'
    yield 'part-size', rebuilt(good, set_part(PART, size=12)), 'It is from an older port than this can read.'
    yield 'part-missing', rebuilt(good, without(PART)), None
    yield 'part-unknown', rebuilt(good, lambda rows: rows.append(['sys/none.c:nothing', 1, 3, b'12345678'])), None
    yield 'no-memory', rebuilt(good, without('memory')), 'This state is damaged.'
    yield 'no-when', rebuilt(good, without('when')), 'This state is damaged.'
    yield 'small-memory', rebuilt(good, set_part('memory', size=4096)), 'This state is damaged.'
    yield 'jumps', rebuilt(good, set_part('jumps', size=1003)), 'This state is damaged.'
    yield 'jump-to-none', rebuilt(good, change_jump), 'This state is damaged.'
    yield 'turned', rebuilt(good, lambda rows: rows.append(['sys/statetest.c:testPart', 1, 1, bytes(8)])), None


def take(title, folder, start=3, program=PROGRAM, *options):
    card = OUT / (title + '.mcd')
    shutil.copy(resolution.CARD, card)
    done = subprocess.run(['timeout', '300', *command_of(program), '--headless', '--fast', '--log=sys', '--card1=%s' % card, '--card2=none',
                           '--states=%s' % folder, '--play=port/tests/states/take.play,slot=%d,from=%d,name=%s' % (
                               resolution.FIELD, start, OUT / title), '--intro' if start == 1 else '--skip-intro', *options],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    same_card = card.read_bytes() == Path(resolution.CARD).read_bytes()
    card.unlink()
    return done.returncode, log, same_card


def one_case(case):
    name, data, says, start, program = case
    title = 'file-%s-%d%s' % (name, start, '-other' * (program == OTHER))
    folder = OUT / title
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    path = folder / 'state-01.wastate'
    path.write_bytes(data)
    settings = OUT / (title + '.txt')
    settings.write_text('volume = 4\n')
    code, log, same_card = take(title, folder, start, program, '--settings=%s' % settings)
    taken = 'state: taken up' in log
    wrong = ['exit %d' % code] if code else []
    wrong += ['it says ' + ' / '.join(re.findall(r'state(?:s)?: (.*)', log)[-3:])] if taken != (says is None) or says and says not in log else []
    wrong += ['the card has changed'] * (not same_card)
    wrong += ['the settings have changed'] * (settings.read_text() != 'volume = 4\n')
    wrong += ['the file has changed'] * (not path.exists() or path.read_bytes() != data)
    wrong += ['nothing is turned'] * (name == 'turned' and program == OTHER and 'has version 1, and is made into 2' not in log)
    if not wrong:
        shutil.rmtree(folder)
    return not wrong, '%-24s %s' % (title[5:], 'ok: ' + (says or 'taken up') if not wrong else 'FAILS: ' + '; '.join(wrong))


def keep(program=PROGRAM):
    """the menu keeps a state: the file, and whether the card is as it was"""
    folder = OUT / 'kept'
    shutil.rmtree(folder, ignore_errors=True)
    card = OUT / 'kept.mcd'
    shutil.copy(resolution.CARD, card)
    subprocess.run(['timeout', '300', *command_of(program), '--headless', '--fast', '--card1=%s' % card, '--card2=none', '--skip-intro',
                    '--states=%s' % folder, '--play=port/tests/states/keep.play,slot=%d,name=%s' % (resolution.FIELD, OUT / 'kept')],
                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    good = card.read_bytes() == Path(resolution.CARD).read_bytes()
    state = (folder / 'state-01.wastate').read_bytes()
    print('kept by %s: %d bytes; the card %s' % (program, len(state), 'as it was' if good else 'HAS CHANGED'))
    return state, good


def files(names):
    state, good = keep()
    every = [(*case, 3, PROGRAM) for case in cases(state)]
    every += [('whole', state, None, 1, PROGRAM), ('whole', state, None, 2, PROGRAM), ('whole', state, None, 1, OTHER)]
    every += [(*case, 3, OTHER) for case in cases(state) if case[0] in ('turned', 'whole', 'part-newer')]
    for ok, text in POOL.map(one_case, [case for case in every if not names or case[0].startswith(tuple(names))]):
        print(text, flush=True)
        good &= ok
    return good


LOOKS = {'one': 0, 'two': 8, 'three': 13}           # saves with so many in the party


def look(_):
    folder = OUT / 'look'
    shutil.rmtree(folder, ignore_errors=True)
    (folder / 'all').mkdir(parents=True)

    def run(title, script, *options):
        done = subprocess.run(['timeout', '120', PROGRAM, '--headless', '--fast', '--log=sys', '--play=port/tests/states/' + script,
                               '--card1=%s' % resolution.CARD, '--card2=none', *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = done.stdout.decode('latin1')
        assert done.returncode == 0, '%s: exit %d: %s' % (title, done.returncode, log[-500:])
        return log

    def one(name):
        run(name, 'look.play,slot=%d,name=%s' % (LOOKS[name], folder / name), '--skip-intro', '--states=%s' % (folder / name))
        now, kept = (compare.read_png(str(folder / ('%s-%s.png' % (name, which)))) for which in ('now', 'kept'))
        assert [row[170:] for row in now[34:190]] == [row[170:] for row in kept[34:190]], name + ': the file shows something else'

    list(POOL.map(one, LOOKS))
    for number in range(1, 10):                     # more than a page
        shutil.copy(folder / list(LOOKS)[number % 3] / 'state-01.wastate', folder / 'all' / ('state-%02d.wastate' % number))
    log = run('list', 'list.play,name=%s,count=9' % (folder / 'list'), '--intro', '--states=%s' % (folder / 'all'))
    reads = [int(ms) for ms in re.findall(r'the party of state \d+ is read, (\d+) ms', log)]
    assert len(reads) >= 9 and max(reads) < 100, 'read in ms: %s' % reads
    compare.sheet(OUT / 'sheet-look.png', 3, *(folder / ('%s-%s.png' % (name, which)) for which in ('now', 'kept', 'choice') for name in LOOKS))
    compare.sheet(OUT / 'sheet-list.png', 3, *(folder / ('list-%s.png' % name) for name in ('top', 1, 2, 3, 'page', 'back')))
    print('the same from the file, names and all; %d ms at most to read who is in a state' % max(reads))
    return True


def ring(_):
    folder = OUT / 'ring'
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    done = subprocess.run(['timeout', '120', PROGRAM, '--headless', '--fast', '--log=sys', '--skip-intro', '--card1=%s' % resolution.CARD, '--card2=none',
                           '--states=%s' % folder, '--play=port/tests/states/ring.play,slot=%d,name=%s' % (resolution.FIELD, folder / 'ring')],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    assert done.returncode == 0, 'exit %d: %s' % (done.returncode, log[-500:])
    opened = re.findall(r'the menu opens(?:, page (.*))?', log)
    assert opened == ['Save states', '', 'Save states', 'Achievements'], 'opened: %s' % opened
    kept, again = (compare.read_png(str(folder / ('ring-%s.png' % which))) for which in ('kept', 'again'))
    column = [[row[290:316] for row in rows[20:190]] for rows in (kept, again)]
    assert column[0] == column[1], 'the icons are others'
    print('the main menu is open again, with the cursor on the same icon')
    return True


def save(_):
    folder = OUT / 'seal'
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    card, to = folder / 'card1.mcd', 9

    def run(script, *options):
        done = subprocess.run(['timeout', '300', PROGRAM, '--headless', '--fast', '--log=sys', '--card1=%s' % card, '--card2=none', '--skip-intro', '--small-map=upperright',
                               '--play=port/tests/' + script, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = done.stdout.decode('latin1')
        assert done.returncode == 0, '%s: exit %d: %s' % (script, done.returncode, log[-500:])
        return log

    shutil.copy(resolution.CARD, card)
    states = '--states=%s' % (folder / 'states')
    run('states/keep.play,slot=%d,name=%s' % (resolution.SEAL, folder / 'kept'), states)
    maps = Path(str(card) + '.maps')
    assert not maps.exists() and card.read_bytes() == Path(resolution.CARD).read_bytes(), 'a file of the player has changed'
    before = cards.files(card.read_bytes())
    log = run('states/seal.play,to=%d' % to, states)
    assert 'state: taken up' in log and 'saved to slot' in log, 'not saved'
    subprocess.run([sys.executable, 'port/tools/cards.py', 'check', str(card)], check=True, stdout=subprocess.DEVNULL)
    after = cards.files(card.read_bytes())
    changed = sorted(name for name in {*before, *after} if before.get(name) != after.get(name))
    assert len(changed) == 1 and maps.exists(), 'changed on the card: %s' % changed
    log = run('load.play,slot=%d' % to, '--dump=700:%s' % (folder / 'later.ram'), '--frames=701')
    found = re.search(r'maps: (\d+) bytes for this save', log)
    assert found and int(found[1]) > 0, 'the save has no maps'
    print('a save after a state: one more on the card, the others the same; it loads, with %s bytes of maps' % found[1])
    shutil.rmtree(folder)
    return True


# ===== All over the game =====

OFTEN = '--state-test=%d:%d:%d'                     # from this picture on, so many are played twice, every so many


# the fourth part of `to` in the first entry's move of an effect (btlEffects: 32 records of 0x40C bytes): the game copies it from the stack, never sets
# it and never reads it. "Bomb, Life Guard, Banish" has effects that do so.
UNSET = {0x16B578 + record * 0x40C + 0x34 for record in range(32)}


def without_unset(log):
    """the log without those words, as long as all that differ are named in it"""
    def judged(found):
        words = re.findall(r'memory \+0x(\w+):', found[1])
        left = [word for word in words if int(word, 16) not in UNSET]
        return found[0] if left or len(words) != int(found[2]) else ''
    return re.sub(r'((?:.*state-test: memory \+0x.*\n)+).*state-test: differs: memory: (\d+) words.*\n', judged, log)


def tests_in(log):
    """how many states were taken up in a run, and what was wrong with them"""
    log = without_unset(log)
    begun, ended = (len(re.findall('state-test: ' + word, log)) for word in ('begins', 'ends'))
    _, others = differences(log)
    wrong = sorted(set(re.sub(r':? \d+ words.*', '', line) for line in others))
    most = max([int(n) for n in re.findall(r'state-test: differs: memory: (\d+) words', log)], default=0)
    screens = [line for line in re.findall(r'state-test: screen: (\d+) pictures', log) if line != '0']
    wrong += ['%d words of the memory' % most] if most else []
    return ended, begun, wrong, ['the screen in %d of them' % len(screens)] if screens else []


# "Controller Config." has pictures of buttons that only the port draws. The list in a state is without them, so they are missing in the first picture
# after it, which the player does not get to see (Rush_Cover). At the end nothing may differ there either.
FIRST_PICTURE = re.compile(r'.*differs: video memory: 0 words at the end, \d pictures from 1 to 2\n(.*screen: 1 pictures from 2 to 2\n)?')
IN_CONTROLLER = 'menus',


def both_ways(title, run, options):
    """run( title, options ) gives the exit code, the log and what the run came to: with states and without them"""
    code, log, came = run(title + '-states', [OFTEN % options])
    plain_code, _, plain = run(title + '-plain', [])
    ended, begun, wrong, screens = tests_in(FIRST_PICTURE.sub('', log) if title in IN_CONTROLLER else log)
    # that script goes through the port's own settings, which are not in a state: resolution, shape
    wrong += [] if title == 'options' else screens
    wrong += ['exit %d %s' % (code, ''.join(re.findall(r'STOP.*', log)[-1:]))] if code or plain_code else []
    wrong += ['it ends in another way: %s, not %s' % (came, plain)] if came != plain else []
    return not wrong, '%-24s %s' % (title, ('ok' if not wrong else 'FAILS: ' + '; '.join(wrong)) + ': %d states' % ended
                                    + (', and one not yet at its end' if begun > ended else '')), ended


def count(jobs):
    good, states = True, 0
    for ok, text, ended in POOL.map(lambda job: both_ways(*job), jobs):
        print(text, flush=True)
        good &= ok
        states += ended
    print('%d runs, %d states%s' % (len(jobs), states, '' if good else '; SOME FAIL'))
    return good


def said(log):
    """what the script and the game said, without the numbers of pictures"""
    return re.findall(r'port (?:play: (?!memory).*|program .*)', log.replace('-states', '').replace('-plain', ''))


def run_play(title, script, card, options, limit=300):
    copy = OUT / (title + '.mcd')
    shutil.copy(card, copy)
    done = subprocess.run(['timeout', str(limit), PROGRAM, '--headless', '--fast', '--log=sys', '--card2=none', '--card1=%s' % copy,
                           '--play=' + script, *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    came = said(log) + [zlib.crc32(copy.read_bytes())]
    copy.unlink()
    for path in OUT.glob(title + '*.png'):
        path.unlink()
    return done.returncode, log, came


def maps(names):
    places = {}
    for path in sorted(Path('build/maps').glob('map*.txt')):
        for to in re.findall(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', path.read_text()):
            number, x, z, direction = map(int, to)
            if number < 128 and x < 65534 and z < 65534:
                places.setdefault(number, set()).add((x, z, max(direction, 0)))
    Path('build/port/shots/tour').mkdir(parents=True, exist_ok=True)
    jobs = []
    for number, found in sorted(places.items()):
        if not names or str(number) in names:
            x, z, direction = min(found)
            script = 'port/tests/tour.play,slot=%d,toMap=%d,toX=%d,toZ=%d,toDir=%d,frames=700' % (resolution.FIELD, number, x, z, direction)
            jobs.append(('map-%d' % number, lambda title, options, script=script: run_play(
                title, script, resolution.CARD, ['--skip-intro', *options]), (430, 70, 190)))
    return count(jobs)


def battles_(names):
    import battles

    battles.OUT = OUT / 'battles'
    battles.OUT.mkdir(parents=True, exist_ok=True)

    def one(action):
        def run(title, options):
            verdict = battles.run((title, *action[1:]), False, None, 1, None, options)
            log = (battles.OUT / (title + '.log')).read_text()
            for path in battles.OUT.glob(title + '.*'):
                if path.suffix != '.log':
                    path.unlink()
            return int('FAILS' in verdict), log, re.search(r'(ok|FAILS).*', verdict)[0].replace(title, '')
        return action[0], run, (400, 50, 170)
    return count([one(action) for action in battles.actions() + battles.scenes() if not names or action[0].startswith(tuple(names))])


PLAYS = {                                           # script, card, how the program begins
    'menus': ('menus.play,slot=%d,save=$name' % resolution.FIELD, resolution.CARD, '--skip-intro'),
    'options': ('options.play,slot=%d,save=$name' % resolution.FIELD, resolution.CARD, '--skip-intro'),
    'ring': ('settings/ring.play,slot=%d,name=build/port/states/$name' % resolution.FIELD, resolution.CARD, '--skip-intro'),
    'editors': ('editors.play,slot=%d,save=$name' % resolution.FIELD, resolution.CARD, '--skip-intro'),
    'save': ('save.play,slot=%d,to=5' % resolution.SEAL, resolution.CARD, '--skip-intro'),      # the card is compared as well
    'explore': ('explore.play,slot=%d,save=$name,seed=3,frames=6000' % resolution.FIELD, resolution.CARD, '--skip-intro'),
    'monkey': ('monkey.play,slot=%d,save=$name,seed=5,frames=9000' % resolution.FIELD, resolution.CARD, '--skip-intro'),
    'world': ('explore.play,slot=6,save=$name,seed=2,frames=6000', resolution.WORLD, '--skip-intro'),
    'newgame-0': ('newgame.play,who=0,seed=1,frames=900', resolution.CARD, '--skip-intro'),
    'newgame-1': ('newgame.play,who=1,seed=2,frames=900', resolution.CARD, '--skip-intro'),
    'newgame-2': ('newgame.play,who=2,seed=3,frames=900', resolution.CARD, '--skip-intro'),
}


def plays(names):
    for folder in 'menus', 'explore', 'monkey', 'newgame':
        Path('build/port/shots', folder).mkdir(parents=True, exist_ok=True)
    return count([(name, lambda title, options, given=given: run_play(
        title, 'port/tests/' + given[0].replace('$name', title), given[1], [given[2], *options]), (260, 60, 170))
                  for name, given in PLAYS.items() if not names or name.startswith(tuple(names))])


def main():
    checks = dict(again=again, other=other, files=files, look=look, ring=ring, save=save, windows=windows, wasm=wasm, maps=maps, battles=battles_, plays=plays)
    if len(sys.argv) < 2 or sys.argv[1] not in checks:
        print(__doc__)
        return 2
    OUT.mkdir(parents=True, exist_ok=True)
    return not checks[sys.argv[1]](sys.argv[2:])


if __name__ == '__main__':
    sys.exit(main())
