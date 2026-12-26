#!/usr/bin/env python3
"""modoptions.py -- mods in one file, with mod.txt and its options (port/sys/modtext.c, modpage.c, zipfile.c, modmade.c); some minutes with JOBS=5

    port/pk port/tests/modoptions.py [NAME...]          (the image wildarms-test)

NAME picks checks by the start of their names; without one, all of them.

    examples    the mods in port/mods/ and the one that --new-mod writes have no mistake, and every value of theirs can be used
    zip         a mod as a folder, as a .zip that is packed or not, with a folder around it: the same changes and the same sound, sample for sample
    zipwrong    zips with a password, lying sizes, names with "..", doubled ones, zip64: refused, and why
    mistakes    every mistake in a mod.txt is told with its line, and what is only about music leaves the rest alone
    choices     a choice works after a new beginning, is kept in mods.txt, and a new version under another file name still has it
    atonce      music that is chosen on the page plays at once in the game behind it, and what does not change goes on
    listen      a press plays what is chosen, the game is silent as long, and goes on afterwards
    new         a new mod is on at once and the player is told; one that is wrong, in the way of another, or a whole disc is off; switched off it stays so
    otherdisc   music of another disc: its image in the zip, packed or not, beside it, or not there; the cache, and a piece that is wanted while it is made
    page        a mod with thirty options; look at sheet-page.png
    unpack      the port's own unpacking against zlib, whole and damaged, with the compiler's guards (inflate_test.c)
    windows     (image wildarms-wine) zip, choices, listen and otherdisc with the program for Windows
    wasm        (image wildarms-wasm) the same with the 64-bit program

Thousands of damaged zips, mod.txt files and images are in mods.py hostile. What it writes goes to build/port/modoptions/ (never into git).
"""
import math
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import zipfile
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import othermusic as others                         # noqa: E402
import music                                        # noqa: E402
import patches                                      # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = Path('build/port/modoptions')
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')
WASM = music.WASM
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 5)))
TOWN, BATTLE = music.TOWN_TUNE, music.BATTLE_TUNE
RATE, BLANK = music.RATE, music.BLANK
PRICE, HP = 0x2DC6, 0x2DB4                          # in WILDARMS.EXE: of the Heal Berry (port/tools/examplemods.py)
IN_MEMORY = 0x80011420 - 0x800


def fresh(name):
    folder = OUT / name
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    return folder


def put(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data.encode() if isinstance(data, str) else data)
    return path


def ips(*changes):
    return patches.ips([(at, struct.pack('<H', value)) for at, value in changes])


def zipped(path, folder, packed=True, around=''):
    """the folder as a .zip"""
    with zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED if packed else zipfile.ZIP_STORED) as out:
        for file in sorted(folder.rglob('*')):
            if file.is_file():
                out.write(file, around + file.relative_to(folder).as_posix())
    return path


def check(folder, program=(PROGRAM,), code=None):
    """what --check-mods says"""
    done = subprocess.run(['timeout', '100', *program, '--mods=%s' % folder, '--check-mods'], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    text = done.stdout.decode('latin1').replace('\r', '')
    assert done.returncode in ((0, 1) if code is None else (code,)), 'exit %d: %s%s' % (done.returncode, text, done.stderr.decode('latin1')[-500:])
    return text


# ===== The page =====

PAGE = 'press l3+r3\nwait 10\npress l1\nrow Mods\npress cross\nwait 30\n'
OPEN = PAGE + 'press cross\nwait 4\n'               # and the first mod there
CLOSE = 'press circle\nwait 4\n' * 3


def play(title, script, folder, *options, settings=None, program=(PROGRAM,), clean=True):
    """a run with a place to keep the choices in; gives (log, sound)"""
    keeps = settings or fresh(title + '-keeps')
    return music.run('../modoptions/' + title, script, '--mods=%s' % folder, '--settings=%s' % (keeps / 'settings.txt'), *options, program=program)


def kept(title):
    path = OUT / (title + '-keeps') / 'mods.txt'
    return path.read_text() if path.exists() else ''


def shows(address, log):
    return [int(value, 16) for value in re.findall(r'0x%08x:\d *= -?\d+ \(0x(\w+)\)' % address, log, re.I)]


# ===== The checks =====

def examples():
    text = check('port/mods', code=0)
    assert 'mod.txt, line' not in text and text.count('\n  "Example') == 2 and '\n  "Translation fixed' in text, text
    folder = fresh('examples')
    for code in 0, 1:                               # and a second time it refuses
        done = subprocess.run([PROGRAM, '--mods=%s' % folder, '--new-mod=My mod'], stdout=subprocess.PIPE)
        assert done.returncode == code, done.stdout
    new = check(folder, code=0)
    assert 'mod.txt, line' not in new and 'notes.wav' in new, new
    # what is behind a # in there works as well, once it is there
    path = folder / 'My mod/mod.txt'
    lines = path.read_text().splitlines()
    first = next(i for i, line in enumerate(lines) if line.startswith('# More that a mod can have'))
    words = re.compile(r'# *(switch|heading|option|value|use|text) ')
    path.write_text('\n'.join(line[1:] if i > first and words.match(line) else line for i, line in enumerate(lines)) + '\n')
    for name, value in ('harder', 1), ('strong', 2), ('very strong', 3):
        put(folder / 'My mod' / name / 'WILDARMS.EXE.ips', ips((PRICE, value)))
    more = check(folder, code=0)
    assert 'mod.txt, line' not in more and '3 options' in more, more
    return 'the examples and the new one, also with all that it only mentions'


def make_mod(folder):
    """something of everything"""
    music.wav(folder / 'music/a.wav', music.noise(3))
    put(folder / 'BIN/WILDARMS.EXE.ips', ips((HP, 321)))
    put(folder / 'more/WILDARMS.EXE.ips', ips((PRICE, 7)))
    put(folder / 'mod.txt', '\ufeffname One of everything\r\nmusic %s = music/a.wav ; from 1 ; to 2\r\noption Price\r\nvalue Low\r\nuse more\r\nvalue As ever\r\n' % TOWN)


def zip_(program=(PROGRAM,), more=''):
    folder = fresh('zip' + more)
    make_mod(folder / 'folder')
    zipped(folder / 'packed.zip', folder / 'folder')
    zipped(folder / 'stored.zip', folder / 'folder', packed=False)
    zipped(folder / 'around.ZIP', folder / 'folder', around='One of everything 1.0/')
    text = check(folder, program, code=0)
    sums = re.findall(r'(\d+) bytes, sum (\w+)', text)
    assert len(sums) == 4 and len(set(sums)) == 1 and sums[0][0] != '0' and 'mod.txt, line' not in text, text
    row = music.endless(music.noise(3), RATE, 2 * RATE, 9 * RATE)

    def one(name):
        script = 'wait 500\nshow 0x%08x:2 0x%08x:2\n' % (PRICE + IN_MEMORY, HP + IN_MEMORY)
        log, sound = music.run('../modoptions/zip%s-%s' % (more, name), script, '--mods=%s' % folder, '--mod=' + name, program=program)
        assert (shows(PRICE + IN_MEMORY, log), shows(HP + IN_MEMORY, log)) == ([7], [321]), '%s: not in the memory: %s' % (name, log[-300:])
        music.check_row(name, log, sound, row, 7)
        return sound

    found = list(POOL.map(one, ('folder', 'packed.zip', 'stored.zip', 'around.ZIP')))
    assert all(sound == found[0] for sound in found), 'not the same sound'
    return 'a folder and three kinds of .zip: the same %s bytes, and the sound the same to the sample' % sums[0][0]


def zipwrong():
    folder, good = fresh('zipwrong'), fresh('zipwrong-good')
    make_mod(good / 'one')
    data = zipped(good / 'good.zip', good / 'one').read_bytes()

    def changed(name, *changes, tail=b''):
        out = bytearray(data)
        for at, value in changes:
            out[at:at + len(value)] = value
        put(folder / (name + '.zip'), bytes(out) + tail)

    first = data.index(b'PK\1\2')
    end = data.rindex(b'PK\5\6')
    changed('password', (first + 8, b'\1'), (6, b'\1'))
    changed('larger than it says', (first + 24, struct.pack('<I', 50)))
    changed('smaller than it says', (first + 24, struct.pack('<I', 0x7000000)))
    changed('other sum', (first + 16, b'abcd'))
    changed('method', (first + 10, b'\x0c'))
    changed('several parts', (end + 4, b'\1'))
    changed('zip64', (end + 8, b'\xff\xff\xff\xff'))
    changed('outside', (first + 42, b'\xf0\xff\xff\x7f'))
    put(folder / 'cut off.zip', data[:len(data) // 2])
    put(folder / 'nothing.zip', b'')
    for name, names in {'upwards': ('../x.ips',), 'upwards within': ('a/../../x',), 'absolute': ('/etc/x',), 'drive': ('C:/x',), 'doubled': ('a.txt', 'A.TXT'),
                        'file and folder': ('a', 'a/b')}.items():
        with zipfile.ZipFile(folder / (name + '.zip'), 'w') as out:
            for one in names:
                out.writestr(one, b'x')
    with zipfile.ZipFile(folder / 'a bomb.zip', 'w', zipfile.ZIP_DEFLATED) as out:
        out.writestr('WILDARMS.EXE', bytes(900_000_000))
    text = check(folder, code=1)
    parts = re.split(r'(?m)^(?=\S)', text)
    told = {part.split('\n')[0]: re.search(r'cannot be used: (.*)', part) for part in parts if '.zip' in part.split('\n')[0] and 'mods in' not in part}
    assert len(told) == len(list(folder.iterdir())), 'not all are listed: %s' % text
    assert all(told.values()), 'taken: %s\n%s' % ([name for name, why in told.items() if not why], text)
    put(OUT / 'zipwrong.txt', text)
    return '%d kinds, each refused with its reason (zipwrong.txt)' % len(told)


MISTAKES = '''name One
frobnicate the whole
option First
value A
use nothing here
option Second
default No
value No
default Maybe
option Third
for tune-DCE85F3C
value B = music/none.ogg
value C = music/a.wav ; from x
value D = music/a.wav
music tune-DCE85F3C = music/a.wav ; loudness 9000
disc x = SCUS_123.45 ; echo 12 1
piece p = y:FILE
piece q = x:FILE ; tune 9
piece q = music/a.wav
option Fourth
value Yes = q
needs 99.0
music tune-1234 = q
text Zepet
text "Zepet" = "G\xe9petto"
text "Frobnicator" = "Thing"
'''


def mistakes():
    folder = fresh('mistakes')
    music.wav(folder / 'one/music/a.wav', music.noise(1))
    put(folder / 'one/mod.txt', MISTAKES)
    text = check(folder, code=1)
    lines = {int(number): what for number, what in re.findall(r'mod.txt, line (\d+): (.*)', text)}
    put(OUT / 'mistakes.txt', text)
    wanted = {2, 5, 9, 12, 13, 15, 16, 17, 18, 19, 21, 22, 23, 24, 25, 26}
    assert set(lines) >= wanted, 'nothing about line %s\n%s' % (sorted(wanted - set(lines)), text)
    assert not set(lines) - wanted - {7}, 'too much: %s' % text
    # only about music: the rest works
    put(folder / 'two/mod.txt', 'use x\nmusic %s = none.ogg\nfrobnicate\n' % TOWN)
    put(folder / 'two/x/WILDARMS.EXE.ips', ips((PRICE, 3)))
    shutil.rmtree(folder / 'one')
    text = check(folder, code=0)
    assert text.count('(the rest works)') == 2 and '1 bytes' in text, text
    return '%d lines with mistakes, each told; look at mistakes.txt' % len(lines)


def choices(program=(PROGRAM,), more=''):
    folder, title = fresh('choices' + more), 'choices' + more
    shutil.copytree('port/mods/example-choices', folder / 'mods/version 1')
    show = 'show 0x%08x:2 0x%08x:2\n' % (PRICE + IN_MEMORY, HP + IN_MEMORY)
    script = 'wait 60\n' + show + OPEN + 'row Price\npress right\nwait 30\nrow Stronger\npress left\nwait 30\nshot $name-1.png\n'
    script += 'row Begin anew\npress cross\nwait 4\nshot $name-2.png\npress cross\nwait 10\nprogram main\nwait 200\n' + music.BEGIN + 'wait 60\n' + show
    log, _ = play(title, script, folder / 'mods', program=program)
    assert 'the game begins anew' in log, 'it has not begun anew'
    assert shows(PRICE + IN_MEMORY, log) == [1, 100] and shows(HP + IN_MEMORY, log) == [200, 400], 'price %s, HP %s' % (
        shows(PRICE + IN_MEMORY, log), shows(HP + IN_MEMORY, log))
    said = kept(title)
    assert 'on version 1' in said and 'choice Price of a Heal Berry = 100 Gella' in said and 'choice Stronger Heal Berry = On' in said, said
    # a new version, in one file, with an option less and one more
    text = (folder / 'mods/version 1/mod.txt').read_text().replace('switch  Stronger Heal Berry', 'switch  Another name')
    put(folder / 'mods/version 1/mod.txt', text)
    zipped(folder / 'two.zip', folder / 'mods/version 1')
    shutil.rmtree(folder / 'mods/version 1')
    shutil.move(folder / 'two.zip', folder / 'mods/version 2.zip')
    log, _ = play(title, 'wait 60\n' + show, folder / 'mods', settings=OUT / (title + '-keeps'), program=program)
    assert shows(PRICE + IN_MEMORY, log) == [100] and shows(HP + IN_MEMORY, log) == [200], 'the new version: %s' % log[-400:]
    said = kept(title)
    assert 'on version 2.zip' in said and 'version 1' not in said and 'choice Stronger Heal Berry = On' in said, said
    return 'chosen, begun anew, kept; and the new version takes the place of the old one'


def tones(folder):
    """a mod for the town: a noise, or another"""
    music.wav(folder / 'music/one.wav', music.noise(3, 1))
    music.wav(folder / 'music/two.wav', music.noise(3, 2))
    put(folder / 'mod.txt', 'name Tones\noption Town\nfor %s\nvalue None\nvalue One = music/one.wav\nvalue Two = music/two.wav\ndefault One\noption Battle\nfor %s\n'
        'value None\nvalue Two = music/two.wav\n' % (TOWN, BATTLE))


def atonce():
    folder = fresh('atonce')
    tones(folder / 'mod')
    # from "One" to "Two" while the town plays; the option for the battle after it leaves the town alone
    log, sound = play('atonce', 'wait 120\n' + OPEN + 'row Town\npress right\nwait 20\n' + CLOSE + 'wait 200\nsay second\n' + OPEN + 'row Battle\npress right\nwait 20\n' + CLOSE
                      + 'wait 100\n', folder)
    files = re.findall(r'music: %s plays from \S+/(\w+)\.wav' % TOWN, log)
    assert files == ['one', 'two'], 'the town played %s' % files
    end = len(sound) // 2 - 6 * 735
    row = music.endless(music.noise(3, 2), 0, 3 * RATE, 40 * RATE)
    at = find(sound, row, end)
    return 'the other file began at once, and went on through a change that is not about it (%s)' % at


def find(sound, row, end):
    """that the last four seconds, with the second visit of the page in them, are one piece of the row"""
    probe = end - 90 * 735                          # after the page
    step = [k for k in range(0, 700, 7)]
    best = min(range(0, 3 * RATE), key=lambda at: sum(abs(sound[(probe + k) * 2] - row[(at + k) * 2]) for k in step[:12]))
    far = max(abs(sound[(probe + k) * 2] - row[(best + k) * 2]) for k in range(0, 80 * 735, 11))
    assert far < 60, 'not the file: %d beside it' % far
    return 'at most %d beside it' % far


def listen(program=(PROGRAM,), more=''):
    folder, title = fresh('listen' + more), 'listen' + more
    music.wav(folder / 'mod/music/tone.wav', music.tone(500, 3))
    # in the town, about the battle: nothing of it is to be heard but on the page
    put(folder / 'mod/mod.txt', 'name Tone\noption Battle\nfor %s\nvalue None\nvalue Tone = music/tone.wav ; to 1\nvalue Once = music/tone.wav ; once\n' % BATTLE)
    script = 'wait 200\n' + OPEN + 'say plain\nwait 60\nrow Battle\npress right\nwait 120\nsay tone\nwait 120\nshot $name.png\npress cross\nwait 30\nsay stopped\nwait 60\npress cross\n'
    script += 'wait 60\nsay again\nwait 60\n' + CLOSE + 'wait 30\nsay back\nwait 60\n'
    log, sound = play(title, script, folder, program=program)
    assert BATTLE + ' plays from' in log, 'nothing was played: %s' % log[-300:]
    # by the sound itself: how much of a second is the pure tone
    seconds = [strength(sound, k * RATE // 4, RATE // 4 - 1, 500)
               for k in range(len(sound) // 2 // (RATE // 4))]
    on = [part > 0.95 for part in seconds]
    runs = [(k, on[k:].index(False) if False in on[k:] else len(on) - k) for k in range(len(on)) if on[k] and (k == 0 or not on[k - 1])]
    assert len(runs) == 2 and runs[0][1] >= 12 and runs[1][1] >= 4, 'the tone alone, in quarters of a second: %s of %d' % (runs, len(on))
    assert not any(on[runs[1][0] + runs[1][1]:]) and max(map(abs, sound[-RATE:])) > 300, 'the game is not heard again'
    return 'the tone alone %.1f s and %.1f s long, the town before, between and after' % tuple(length / 4 for _, length in runs)


def strength(data, begin, count, pitch):
    """how much of the sound is one pitch: 1 is all of it"""
    row = data[begin * 2:(begin + count) * 2:2]
    turn, power = 2 * math.pi * pitch / RATE, sum(n * n for n in row)
    a, b = sum(n * math.cos(turn * i) for i, n in enumerate(row)), sum(n * math.sin(turn * i) for i, n in enumerate(row))
    return 2 * (a * a + b * b) / len(row) / power if power else 0


def new():
    folder = fresh('new')
    put(folder / 'a price/WILDARMS.EXE.ips', ips((PRICE, 9)))
    make_mod(folder / 'work')
    zipped(folder / 'b other price.zip', folder / 'work')
    shutil.rmtree(folder / 'work')
    put(folder / 'c wrong/mod.txt', 'option One\nvalue A\nuse nowhere\n')
    maps = patches.Disc().read(music.mods.MAPS)
    (folder / 'd longer').mkdir()
    (folder / 'd longer/CDSTG.BIN').write_bytes(maps + b'more')
    show = 'wait 30\nshot $name-1.png\nwait 300\nshot $name-2.png\nwait 300\nshot $name-3.png\nshow 0x%08x:2\n' % (PRICE + IN_MEMORY)
    log, _ = play('new', show, folder)
    first = kept('new')
    assert re.findall(r'(?m)^(on|off|wrong) (.*)$', first) == [('on', 'a price'), ('off', 'b other price.zip'), ('wrong', 'c wrong'), ('on', 'd longer')], first
    assert shows(PRICE + IN_MEMORY, log) == [9], 'not on at once'
    told = re.findall(r'mods: (A.*?|\d.*?): (.*)', log)
    assert any('a price' in b or 'on' in a for a, b in told) and any('changes the same as' in b for _, b in told) and any('cannot be used' in a for a, _ in told), told
    # once more: nothing is new, nothing is told
    log, _ = play('new', 'wait 60\n', folder, settings=OUT / 'new-keeps')
    assert not re.search('mods: A new|cannot be used:', log) and kept('new') == first, 'told again: %s' % kept('new')
    # switched off it stays off, and when the wrong one is mended it is new again
    log, _ = play('new', 'wait 30\n' + PAGE + 'row a price\npress cross\nwait 4\npress cross\nwait 4\npress circle\nwait 4\npress circle\nwait 4\npress circle\nwait 10\n', folder,
                  settings=OUT / 'new-keeps')
    assert '\noff a price' in '\n' + kept('new'), kept('new')
    put(folder / 'c wrong/mod.txt', 'name Mended\noption One\nvalue A\n')
    log, _ = play('new', 'wait 60\n', folder, settings=OUT / 'new-keeps')
    said = kept('new')
    assert '\noff a price' in '\n' + said and '\non c wrong' in '\n' + said and 'Mended' in log, said
    # a run that keeps nothing switches nothing on
    log, _ = music.run('../modoptions/new-nothing', 'wait 60\n', '--mods=%s' % folder)
    assert ' is on' not in log, log[-500:]
    # with achievements one that changes the program stays off
    # (they are for the first program of the disc)
    put(folder / 'e start/SCUS_946.08.ips', patches.ips([(0x1500, b'x')]))
    for more, wanted in ('--achievements', 'off'), ('--no-achievements', 'on'):
        play('new' + more, 'wait 30\n', folder, more)
        assert '\n%s e start' % wanted in kept('new' + more), kept('new' + more)
    compare.sheet(OUT / 'sheet-new.png', 3, *(OUT / ('new-%d.png' % k) for k in (1, 2, 3)))
    return 'on at once, off when another has the place or it is wrong, told once; off stays off; look at sheet-new.png'


BOOT = 'TEST_000.01'
DISC_TEXT = """name Another disc
disc it = TEST_000.01 ; title Our own test
piece first = it:SYS/SOUND.BIN ; set 0 ; tune 0
option Town
for %s
value None
value First = first
value Second = first ; loudness 50
default First
""" % TOWN


def disc_image(path):
    """large enough to be taken for a disc"""
    tune = others.packed(others.tune(others.PLAIN))
    return others.image(path, {'SYS/SOUND.BIN': others.pack([tune, tune]), 'FILL.BIN': bytes(1200000)}, boot=BOOT)


def otherdisc(program=(PROGRAM,), more=''):
    base = fresh('otherdisc' + more)
    image = disc_image(base / 'made/some name.bin')
    ways = {}
    for name in 'packed', 'stored', 'beside', 'within', 'missing':
        mods = base / name / 'mods'
        put(mods / 'mod/mod.txt', DISC_TEXT)
        if name in ('packed', 'stored', 'within'):
            shutil.copy(image, mods / 'mod/any.bin')
        elif name == 'beside':
            shutil.copy(image, mods / 'any.bin')
        if name in ('packed', 'stored'):
            zipped(mods / 'mod.zip', mods / 'mod', packed=name == 'packed')
            shutil.rmtree(mods / 'mod')
        ways[name] = mods

    def one(name):
        said = check(ways[name], program)
        log, sound = music.run('../modoptions/otherdisc%s-%s' % (more, name), 'wait 400\n', '--mods=%s' % ways[name], '--mod=mod' + ('.zip' if name in ('packed', 'stored') else ''),
                               program=program)
        assert (TOWN + ' plays from' in log) == (name != 'missing'), '%s: %s' % (name, log[-600:])
        return said, sound, log

    found = dict(zip(ways, POOL.map(one, ways)))
    assert BOOT in found['missing'][0] and 'Our own test' in found['missing'][0], 'it does not say which image is missing: %s' % found['missing'][0]
    assert all(found[name][1] == found['packed'][1] for name in ways if name != 'missing'), 'not the same sound'
    made = [sorted(path.name for path in (base / name / 'mods-cache').glob('piece-*.wav')) for name in ('packed', 'within')]
    assert len(made[0]) == len(made[1]) == 1, made
    # what is in the cache is not made again; and when somebody throws it away or damages it, it is made anew
    log = one('packed')[2]
    assert 'made in' not in log, 'made a second time'
    for path in (base / 'packed/mods-cache').rglob('*'):
        if path.is_file():
            path.write_bytes(path.read_bytes()[:70])
    again = one('packed')
    assert again[1] == found['packed'][1], 'from a damaged cache: another sound'
    assert 'could not' not in again[2], again[2][-500:]
    # by the clock: the game's own plays until the piece is there, and then the piece
    shutil.rmtree(base / 'packed/mods-cache')
    log, _ = music.run('../modoptions/otherdisc%s-clock' % more, 'wait 300\n', '--mods=%s' % ways['packed'], '--mod=mod.zip', program=program, fast=('--headless',))
    assert TOWN + ' plays from' in log, 'it never came: %s' % log[-500:]
    return 'packed, not packed, beside and in the folder: the same sound; without it the game\'s own, and which disc is missing'


def page():
    folder = fresh('page')
    text = 'name Everything there is to choose\nauthor A maker with a name\nversion 3\nabout %s\n' % ('What this is about, at some length. ' * 7)
    for k in range(30):
        text += 'heading Part %d\n' % (k // 6 + 1) if k % 6 == 0 else ''
        text += 'option Choice number %d\nhelp Help of number %d.%s\nvalue None\nvalue The other one\n' % (k + 1, k + 1, ' It goes on into a second line of help.' if k % 2 else '')
    put(folder / 'large/mod.txt', text)
    put(folder / 'small/mod.txt', 'name Small\nswitch The only one\n')
    shutil.copytree('port/mods/wild-arms-2-music', folder / 'wa2')
    shot = lambda k: 'shot $name-%d.png\n' % k      # noqa: E731
    script = 'wait 30\n' + PAGE + shot(1) + 'row Everything\npress cross\nwait 4\n' + shot(2) + 'row Choice number 2\npress right\nwait 20\n' + shot(3)
    script += 'press r1\nwait 4\n' + shot(4) + 'row Choice number 30\n' + shot(5) + 'row About\npress cross\nwait 4\n' + shot(6) + 'press circle\nwait 4\npress circle\nwait 4\n'
    script += 'row Music of\npress cross\nwait 4\n' + shot(7) + 'row Bosses\npress cross\nwait 4\n' + shot(8) + 'press circle\nwait 4\nrow Small\npress cross\nwait 4\n' + shot(9)
    play('page', script, folder)
    compare.sheet(OUT / 'sheet-page.png', 3, *(OUT / ('page-%d.png' % k) for k in range(1, 10)))
    return 'look at sheet-page.png'


def unpack():
    dice, path = random.Random(7), fresh('unpack') / 'pieces'
    with path.open('wb') as out:
        for k in range(600):
            size, kind = dice.randrange(200000) if k > 5 else k, k % 5
            if kind == 0:
                raw = dice.randbytes(size)
            elif kind == 1:
                raw = bytes(dice.choices(b'abcde ', k=size))
            elif kind == 2:                         # repetitions from far back
                part = dice.randbytes(32768 - dice.randrange(3))
                raw = (part * (size // len(part) + 1))[:size]
            elif kind == 3:
                raw = bytes(dice.choices(range(256), [1.1 ** -i for i in range(256)], k=size))      # codes of up to 15 bits
            else:
                raw = bytes(size)
            packing = zlib.compressobj(dice.randrange(10), zlib.DEFLATED, -15, dice.randrange(1, 10), dice.randrange(5))
            packed = packing.compress(raw) + packing.flush()
            out.write(struct.pack('<II', len(packed), len(raw)) + packed + raw)
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O1', '-g', '-Wall', '-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-o', '/tmp/inflate_test',
                    'port/tests/inflate_test.c', 'port/sys/inflate.c'], check=True)
    done = subprocess.run(['/tmp/inflate_test', path], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    path.unlink()
    assert done.returncode == 0, done.stdout.decode()[-2000:]
    return done.stdout.decode().strip()


def other_program(name, program):
    return '; '.join(one(program, '-' + name) for one in (zip_, choices, listen, otherdisc))


def windows():
    if not shutil.which('wine') or not Path(WINDOWS).exists():
        return 'left out: it needs the image wildarms-wine and the program for Windows'
    os.environ.update(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    subprocess.run(['wineboot', '-i'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return other_program('windows', ('wine', WINDOWS))


def wasm():
    return other_program('wasm', (WASM,)) if Path(WASM).exists() else 'left out: no %s' % WASM


def main(names):
    checks = [examples, zip_, zipwrong, mistakes, choices, atonce, listen, new, otherdisc, page, unpack]
    wanted = [one for one in checks if not names or any(one.__name__.strip('_').startswith(name) for name in names)]
    wanted += [one for one in (windows, wasm) if one.__name__ in names]
    OUT.mkdir(parents=True, exist_ok=True)
    wrong = 0
    for one in wanted:
        try:
            print('%-10s ok: %s' % (one.__name__.strip('_'), one()), flush=True)
        except (AssertionError, subprocess.CalledProcessError) as why:
            print('%-10s WRONG: %s' % (one.__name__.strip('_'), why), flush=True)
            wrong += 1
    print('%d checks, %d wrong' % (len(wanted), wrong))
    return wrong > 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
