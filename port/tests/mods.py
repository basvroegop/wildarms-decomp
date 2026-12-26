#!/usr/bin/env python3
"""mods.py -- mods (port/sys/mods.c), with patches that are made here from the player's own disc; about five minutes

    port/pk port/tests/mods.py [NAME...]            (the image wildarms-test has xdelta3 as well)

NAME picks checks by the start of their names; without one, all of them.

    formats     the same change as PPF 1, 2 and 3, IPS, xdelta, a file and a folder: each gives the game the same memory and the same pictures, and another
                one than without. Look at sheet-text.png: a dialogue, an item's name
    xdelta      patches that xdelta3 itself has made (only with that program): packed or not, small and large windows, bytes that have moved
    before      only with BEFORE=FILE, the program as it was before there were mods: without a mod that is on all is the same
    code        what changes machine code, tables of a switch, a program's head, texts that the port has in itself: refused, and why
    other       patches for another disc, another kind of image, another file; packed ones, ones of an unknown kind
    longer      files that are longer or shorter than the disc's, and films and sound
    order       two that change the same bytes: the later one wins. The choices are kept, and one that is gone is told
    hostile     thousands of damaged ones, in a program with the compiler's guards against reading and writing where nothing is (mods_test.c)
    page        the page of the menu, and the game that begins anew; look at sheet-page.png
    states      a save state with other mods than now: told, and refused where the files lie elsewhere
    achievements  the server is asked with the sum of the disc as it is with the mods
    windows     (image wildarms-wine) the same with the program for Windows

What it writes goes to build/port/mods/ (never into git): patches have bytes of the game in them.
"""
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import patches                                      # noqa: E402
import quickbattle                                  # noqa: E402
import resolution                                   # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402

OUT = Path('build/port/mods')
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')      # or build/port/wasm/windows/wildarms.exe, the 64-bit one
POOL = ThreadPoolExecutor(8)
EXE = 'EXE/WILDARMS.EXE'
MAPS = 'BIN/CDSTG.BIN'
BEGIN = 'include port/tests/load.play\nwait 60\n'
# to the last part of the settings menu: seven options, the achievements, and it
PAGE = 'press l3+r3\nwait 10\npress l1\nrow Mods\npress cross\nwait 30\n'
disc = None


def fresh(name):
    folder = OUT / name
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    return folder


def put(folder, name, data):
    path = folder / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    return path


def look(folder, *options, program=(PROGRAM,), code=None):
    """what the port says of every mod in a folder: name -> (kind, bytes, sum, about, why not or a note)"""
    done = subprocess.run(['timeout', '300', *program, '--mods=%s' % folder, '--check-mods', *options], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    text = done.stdout.decode('latin1').replace('\r', '')
    assert done.returncode in (0, 1), 'exit %d: %s' % (done.returncode, done.stderr.decode('latin1')[-300:])
    found = {}
    for name, kind, size, sum_, rest in re.findall(r'^(\S.*)\n  (.*?), (\d+) bytes, sum (\w+)(.*(?:\n  .*)*)', text, re.M):
        about = re.search(r'\n  "(.*)"', rest)
        why = re.search(r'\n  (?!")(.*)$', rest)
        found[name] = kind, int(size), sum_, about.group(1) if about else '', why.group(1) if why else ''
    assert re.search(r'^%d mods in' % len(found), text, re.M), text
    return found


def is_good(one):
    return not one[4].startswith('cannot be used')


def run(title, script, *options, slot=12, card=CARD, limit=100, program=(PROGRAM,), code=0, begin=BEGIN):
    play, copy = OUT / (title + '.play'), OUT / (title + '.mcd')
    shutil.copy(card, copy)
    play.write_text(begin + script + 'stop\n')
    done = subprocess.run(['timeout', str(limit), *program, '--headless', '--fast', '--skip-intro', '--log=sys,cd', '--card1=%s' % copy, '--card2=none',
                           '--play=%s,slot=%d,name=%s' % (play, slot, OUT / title), *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == code, '%s: exit %d %s' % (title, done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


# ===== The changes =====

def item_name():
    """an item has another name: text among the game's data in the program"""
    at = disc.read(EXE).index(b'Heal Berry')
    return at, b'Mole Berry'


def map_texts(letter=b'e'):
    """what everybody says on every map: each a in a text is another letter"""
    data = disc.read(MAPS)
    return [(m.start() + n.start(), letter) for m in re.finditer(rb"[A-Za-z ,.'!?]{12,}", data) for n in re.finditer(b'a', m.group())]


TALK = '''press up 12
mash cross 30 until running & 2 max 200
wait 100
shot $name-talk.png
dump $name-talk.ram
press circle
wait 60
press cross
until running !& 2 max 300
press triangle
until running & 4
wait 40
press cross
wait 60
shot $name-items.png
'''


def make(kind, folder, name):
    """the changes above as a mod of one kind"""
    texts, item = map_texts(), item_name()
    raw = sorted(disc.raw_changes(EXE, [item]) + disc.raw_changes(MAPS, texts))
    if kind == 'ppf1':
        put(folder, name + '.ppf', patches.ppf1(raw))
    elif kind == 'ppf2':
        put(folder, name + '.ppf', patches.ppf2(raw, disc, about='The other letters', text='Every a is an e.\r\nBy a test.'))
    elif kind == 'ppf3':
        put(folder, name + '.ppf', patches.ppf3(raw, disc))
    elif kind == 'ppf3plain':
        put(folder, name + '.PPF', patches.ppf3(raw, disc, block=False, undo=False))
    elif kind == 'xdelta':
        put(folder, name + '.xdelta', patches.vcdiff(disc.raw, raw))
    elif kind == 'files':                           # one patch for each file, in a folder
        whole = disc.read(MAPS)
        put(folder, name + '/WILDARMS.EXE.ips', patches.ips([item]))
        put(folder, name + '/CDSTG.xdelta', patches.vcdiff(whole, texts, app='new.bin//CDSTG.BIN/'))
    elif kind == 'folder':
        for path, changes in (EXE, [item]), (MAPS, texts):
            data = bytearray(disc.read(path))
            for at, new in changes:
                data[at:at + len(new)] = new
            put(folder, name + '/' + path, data)
        put(folder, name + '/read me.txt', b'What a maker writes.')


KINDS = 'ppf1', 'ppf2', 'ppf3', 'ppf3plain', 'xdelta', 'files', 'folder'


def formats():
    folder = fresh('formats')
    list(POOL.map(lambda kind: make(kind, folder, kind), KINDS))
    found = look(folder)
    assert len(found) == len(KINDS), 'seen: %s' % ', '.join(found)
    wrong = ['%s: %s' % (name, one[4]) for name, one in found.items() if not is_good(one)]
    assert not wrong, '; '.join(wrong)
    assert len({one[1:3] for one in found.values()}) == 1, 'not all the same: %s' % found
    assert found['ppf2.ppf'][3] == 'Every a is an e. By a test.', found['ppf2.ppf']

    def one(name):
        title = 'formats-' + (name or 'none').split('.')[0]
        run(title, TALK, *(['--mods=%s' % folder, '--mod=' + name] if name else []))
        return [(OUT / (title + end)).read_bytes() for end in ('-talk.ram', '-talk.png', '-items.png')]

    plain, first, *others = POOL.map(one, [None, *found])
    assert all(a != b for a, b in zip(plain, first)), 'nothing has changed'
    for name, other in zip(list(found)[1:], others):
        assert first[1:] == other[1:], '%s: other pictures' % name
        assert sum(a != b for a, b in zip(first[0], other[0])) < 800, '%s: another memory' % name
    compare.sheet(OUT / 'sheet-text.png', 2, *(OUT / ('formats-%s-%s.png' % (who, what)) for who in ('none', 'xdelta') for what in ('talk', 'items')))
    return '%d kinds, %d bytes: the same game with each' % (len(found), found['ppf1.ppf'][1])


def xdelta():
    """old is the disc itself; new one has the change, and a part of a film put elsewhere"""
    if not shutil.which('xdelta3'):
        return 'left out: no xdelta3 here'
    folder, temp = fresh('xdelta'), fresh('xdelta-temp')
    texts, item = map_texts(), item_name()
    new = temp / 'new.bin'
    shutil.copy(disc.path, new)
    with open(new, 'r+b') as file:
        for at, data in sorted(disc.raw_changes(EXE, [item]) + disc.raw_changes(MAPS, texts)):
            file.seek(at)
            file.write(data)
    data = bytearray(disc.read(MAPS))
    for at, letter in texts:
        data[at:at + 1] = letter
    (temp / 'maps-new.bin').write_bytes(data)
    (temp / 'CDSTG.BIN').write_bytes(disc.read(MAPS))
    exe = bytearray(disc.read(EXE))
    exe[item[0]:item[0] + 10] = item[1]
    (temp / 'exe-new.bin').write_bytes(exe)
    (temp / 'WILDARMS.EXE').write_bytes(disc.read(EXE))
    ways = {'usual': (), 'best': ('-9',), 'plain': ('-S', 'none'), 'small': ('-W', '16384'), 'quick': ('-1',), 'nosum': ('-n',), 'lzma': ('-S', 'lzma', '-3')}

    def one(way):
        name, options = way
        if name in ('usual', 'plain'):              # the whole disc
            subprocess.run(['xdelta3', '-e', '-f', '-B', '700000000', *options, '-s', disc.path, new, folder / (name + '.xdelta')], check=True)
            return
        (folder / name).mkdir()
        for old, made in ('CDSTG.BIN', 'maps-new.bin'), ('WILDARMS.EXE', 'exe-new.bin'):
            subprocess.run(['xdelta3', '-e', '-f', '-B', '80000000', *options, '-s', temp / old, temp / made, folder / name / (old + '.xdelta')], check=True)

    list(ThreadPoolExecutor(4).map(one, ways.items()))
    for packing in 'djw', 'fgk':
        subprocess.run(['xdelta3', '-e', '-f', '-S', packing, '-s', temp / 'WILDARMS.EXE', temp / 'exe-new.bin', folder / (packing + '.xdelta')], check=True)
    found = look(folder)
    shutil.rmtree(temp)
    for packing in 'djw', 'fgk':
        why = found.pop(packing + '.xdelta')[4]
        assert 'packed in a way' in why or not why, '%s: %s' % (packing, why)
    assert len(found) == len(ways) and all(map(is_good, found.values())), found
    assert len({one[1:3] for one in found.values()}) == 1, 'not all the same: %s' % found
    make('ppf1', folder, 'same')
    assert look(folder)['same.ppf'][1:3] == found['usual.xdelta'][1:3], 'not what a PPF gives'
    return '%d ways of writing them, the same as a PPF' % len(ways)


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    folder = fresh('before')
    make('ppf1', folder, 'off')
    choices = put(fresh('before-settings'), 'mods.txt', b'off off.ppf\n')
    quickbattle.POOL, quickbattle.OUT = POOL, OUT
    said = quickbattle.before()

    def one(options):
        title = 'before-%d' % len(' '.join(options))
        run(title, TALK, *options)
        return [(OUT / (title + end)).read_bytes() for end in ('-talk.png', '-items.png', '-talk.ram')]

    none, empty, off, no = POOL.map(one, ([], ['--mods=%s' % fresh('before-empty')], ['--mods=%s' % folder, '--settings=%s' % choices.with_name('s.txt')],
                                          ['--mods=%s' % folder, '--mod=off.ppf', '--no-mods']))
    for other in empty, off, no:
        assert none[:2] == other[:2] and sum(a != b for a, b in zip(none[2], other[2])) < 800, 'a mod that is off changes something'
    return said + '; the same with an empty folder, with a mod that is off, and with --no-mods'


# ===== What cannot work =====

def code():
    """places of the programs, by their addresses in the matching build"""
    folder = fresh('code')
    exe = disc.read(EXE)

    def program(addr):
        return addr - 0x80011420 + 0x800

    def ppf(name, *changes, file=EXE):
        put(folder, name + '.ppf', patches.ppf1(disc.raw_changes(file, changes), about=name))

    table = open('build/port/modules.s').read()
    ranges = [(int(a, 16), int(b, 16), int(c)) for a, b, c in
              re.findall(r'\.long (0x\w+), (0x\w+), (\d)', table[table.index('\nmain_ranges:'):].split(', 0, 0\n')[0])]
    first = {kind: next(r for r in ranges if r[2] == kind and r[1] - r[0] > 8) for kind in (1, 2, 3)}
    start = first[1][0]
    item = item_name()
    ppf('code', (program(start + 8), b'\0\0\0\0'))
    ppf('between', (program(start + 8), b'\0\0\0\0'), item)
    ppf('switch', (program(first[2][0]), bytes(reversed(exe[program(first[2][0]):program(first[2][0]) + 4]))))
    fixed = next(r for r in ranges if r[2] == 3 and exe[program(r[0])])
    ppf('fixed', (program(fixed[0]), bytes((exe[program(fixed[0])] ^ 1,))))
    ppf('some', (program(fixed[0]), bytes((exe[program(fixed[0])] ^ 1,))), item)
    ppf('head', (0x18, b'\0\0\2\x80'))
    ppf('date', (0x4C, b'x'), item)                 # a remark in the head, which nobody reads
    # a table of functions: another one of the game's may stand there, a new one not
    text = Path('config/symbols.main.txt').read_text()
    handlers = int(re.search(r'^btlStateHandlers = (0x\w+)', text, re.M).group(1), 16)
    here = program(handlers)
    assert 0x80020000 < int.from_bytes(exe[here:here + 4], 'little') < 0x800D0000, 'no table there'
    ppf('swap', (here, exe[here + 4:here + 8]))
    ppf('new function', (here, (0x8001F000).to_bytes(4, 'little')))
    here = int(re.search(r'\ncdstg005_ranges:(?:\n.*?)*?\n\t\.long (0x\w+), 0x\w+, 1', table).group(1), 16)
    ppf('map code', (0x91000 * 5 + here - 0x8014F000, b'\1\2\3\4'), file=MAPS)
    found = {name[:-4]: one for name, one in look(folder).items()}
    want = {'code': 'nothing would happen', 'between': 'only half', 'switch': 'nothing would happen', 'fixed': 'has in itself', 'head': 'nothing would happen',
            'new function': 'nothing would happen', 'map code': 'CDSTG.BIN'}
    for name, words in want.items():
        assert not is_good(found[name]) and words in found[name][4], '%s: %s' % (name, found[name])
    for name in 'swap', 'date':
        assert is_good(found[name]) and not found[name][4], '%s: %s' % (name, found[name])
    assert is_good(found['some']) and 'do nothing' in found['some'][4], found['some']
    log = run('code', 'wait 10\n', '--mods=%s' % folder, '--mod=code.ppf')
    assert 'code.ppf is left out' in log, 'it is on'
    return 'refused: %s' % ', '.join(want)


def other():
    folder = fresh('other')
    raw = disc.raw_changes(EXE, [item_name()])
    foreign = bytes((i * 7) & 255 for i in range(1024))
    exe = disc.read(EXE)
    put(folder, 'block2.ppf', patches.ppf2(raw, disc, block=foreign))
    put(folder, 'block3.ppf', patches.ppf3(raw, disc, block=foreign))
    put(folder, 'undo.ppf', patches.ppf3(raw, disc, block=False, undo=lambda old: bytes(255 - b for b in old)))
    put(folder, 'sum.xdelta', patches.vcdiff(disc.raw, raw, wrong_sum=True))
    put(folder, 'file.xdelta', patches.vcdiff(exe[:-2048] + bytes(2048) * 9, [(3000, b'xyz')], app='a//WILDARMS.EXE/'))
    put(folder, 'smaller sectors.ppf', patches.ppf1([(at // 2352 * 2048 + 16, b'\1' * 200) for at in range(0, 2352 * 30, 2352)]))
    old = [(at, bytes(b ^ 0x55 for b in data) if at % 2352 < 2072 else data) for at, data in raw]
    put(folder, 'check bytes.ppf', patches.ppf1(old))
    put(folder, 'packed.zip', b'PK\3\4' + bytes(100))
    put(folder, 'unknown.bps', b'BPS1' + bytes(100))
    put(folder, 'nothing.ppf', patches.ppf1([(at, disc.raw[at:at + len(data)]) for at, data in raw]))
    put(folder, 'cut.ppf', patches.ppf1(raw)[:-3])
    put(folder, 'empty.ppf', b'')
    put(folder, 'notes.txt', b'no mod')
    put(folder, 'large.ips', patches.ips(raw))
    put(folder, 'nothing here/picture.png', b'no mod either')
    found = look(folder)
    words = {'block2.ppf': 'another disc', 'block3.ppf': 'another disc', 'undo.ppf': 'another disc', 'sum.xdelta': 'another disc',
             'file.xdelta': 'another file', 'smaller sectors.ppf': 'another kind of disc image', 'check bytes.ppf': 'another disc',
             'packed.zip': 'no whole zip', 'unknown.bps': 'cannot be read here', 'nothing.ppf': 'changes nothing', 'cut.ppf': 'damaged',
             'empty.ppf': ''}
    for name, word in words.items():
        assert name in found, '%s is not in the list' % name
        assert not is_good(found[name]) and word in found[name][4], '%s: %s' % (name, found[name][4])
    assert 'notes.txt' not in found, 'a text is a mod'
    assert is_good(found['large.ips']), found['large.ips']              # that file lies within the 16 MB that an IPS file reaches
    (OUT / 'other.txt').write_text(''.join('%-24s%s\n' % (name, one[4]) for name, one in found.items()))
    shutil.rmtree(folder)
    return '%d refused, each with its reason (build/port/mods/other.txt)' % len(words)


# ===== Whole files =====

def longer():
    folder = fresh('longer')
    maps, ut0 = disc.read(MAPS), disc.read('SYS/UT0.BIN')
    item = item_name()
    exe = bytearray(disc.read(EXE))
    exe[item[0]:item[0] + 10] = item[1]
    put(folder, 'long/EXE/WILDARMS.EXE', bytes(exe) + bytes(5000))
    put(folder, 'long/SYS/UT0.BIN', ut0 + b'\0' * 4096)
    put(folder, 'maps/CDSTG.BIN', maps + b'more')
    put(folder, 'short/WILDARMS.EXE', exe[:0x90000])
    put(folder, 'tail/CDSTG.BIN', maps[:-1])
    put(folder, 'nofile/CDSTG.BIN', b'')
    stream = next(name for name in disc.files if name.startswith('STR/'))
    sector, size = disc.files[stream]
    raw = disc.raw[sector * 2352:(sector + size // 2048) * 2352]
    leaf = stream.split('/')[1]
    changed = bytearray(raw)
    changed[2352 * 9 + 100] ^= 1
    put(folder, 'film/' + leaf, changed)
    put(folder, 'film 2336/' + leaf, b''.join(changed[i + 16:i + 2352] for i in range(0, len(changed), 2352)))
    put(folder, 'film 2048/' + leaf, bytes(4096))
    found = look(folder)
    good = 'same.ppf', 'long', 'maps', 'tail', 'film', 'film 2336'
    for name, one in found.items():
        assert is_good(one) == (name in good), '%s: %s' % (name, one)
    assert 'a part of WILDARMS.EXE that' in found['short'][4], found['short']
    assert found['film'][1:3] == found['film 2336'][1:3] and found['film'][1] == 1, found
    put(folder, 'same.ppf', patches.ppf1(disc.raw_changes(EXE, [item])))
    list(POOL.map(lambda name: run('longer-' + name[:4], TALK, '--mods=%s' % folder, '--mod=' + name), ('long', 'same.ppf')))
    for end in '-talk.png', '-items.png':
        assert (OUT / ('longer-long' + end)).read_bytes() == (OUT / ('longer-same' + end)).read_bytes(), 'the longer file gives another game'
    return 'a longer file runs from behind the disc; refused: %s' % ', '.join(name for name in found if name not in good)


def order():
    folder, home = fresh('order'), fresh('order-settings')
    at, _ = item_name()
    for name, text in ('a', b'Aaaa Berry'), ('b', b'Bbbb Berry'):
        put(folder, name + '.ppf', patches.ppf1(disc.raw_changes(EXE, [(at, text)]), about='The letter ' + name))
    addr = at - 0x800 + 0x80011420
    script = 'show 0x%08x:1\n' % addr

    def first(title, *options):
        return chr(int(re.search(r'play: 0x.*\(0x(\w+)\)', run(title, script, '--mods=%s' % folder, *options)).group(1), 16))

    assert first('order-ab', '--mod=a.ppf', '--mod=b.ppf') == 'B', 'the first one wins'
    assert first('order-ba', '--mod=b.ppf', '--mod=a.ppf') == 'A', 'the first one wins'
    settings = '--settings=%s' % (home / 'settings.txt')
    # by the page: a is new and on at once, b beside it, as it wants the same, is not; both on, then the first one down, then anew
    log = run('order-page', PAGE + 'press down\npress right\nwait 4\npress up\npress cross\nwait 4\nshot $name-1.png\npress down\npress cross\nwait 4\n'
              'shot $name-2.png\npress circle\nwait 2\npress circle\nwait 2\npress circle\nwait 20\n' + script, settings, '--mods=%s' % folder)
    assert (home / 'mods.txt').read_text().splitlines()[1:] == ['on b.ppf', 'on a.ppf'], (home / 'mods.txt').read_text()
    assert first('order-kept', settings) == 'A', 'the choice is not kept'
    (folder / 'a.ppf').unlink()
    log = run('order-gone', script, settings, '--mods=%s' % folder)
    assert 'a.ppf is left out' in log and 'b.ppf is on' in log, 'one that is gone is not told'
    return 'the later one wins, on the command line and by the page, and at the next start'


MOD_TEXT = '''name One of everything
author Somebody ; and another
version 1.0
about A text that is
about longer
needs 0.0.1
disc wa2 = SCUS_944.84 ; title Wild Arms 2, disc 1 ; echo 3 0x2000
piece battle = wa2:SYS/SYSSND.BIN ; bank 0x10860 ; samples 0x10F60 ; tunes 0x29AE0 ; tune 0
piece xa = wa2:IXA/E15.IXA ; sectors 0-19701 ; xa 1 0 ; from 3.2 ; to 60
piece "a b" = music/a.wav ; from 0.1 ; to 0.4 ; loudness auto 80
use more
music tune-A44EDC6B = "a b"
heading Battles
option Ordinary battles
help What plays in most battles.
for tune-DCE85F3C, tune-B6F6509A
value This game's
value Battle = battle
value Sound = music/a.wav ; once ; loudness 40
default Sound
option Strength
value As ever
value More
  use other
  music tune-0E31051A = a b
switch Other
  use WILDARMS.EXE
  text "Heal Berry" = "A berry with a long name"
text "is what" = 'was'
default Off
'''


def hostile():
    import music
    program = '/tmp/mods_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-D_FILE_OFFSET_BITS=64', '-O1', '-g', '-Wall', '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
                    '-fno-sanitize=alignment', '-o', program, 'port/tests/mods_test.c',
                    *('port/sys/%s.c' % name for name in ('disc', 'layer', 'modppf', 'modips', 'modvcdiff', 'unxz', 'modcontent', 'modcheck', 'modmusic', 'music', 'musicfeed',
                                                                  'soundfile', 'inflate', 'zipfile', 'modfiles', 'modtext', 'modimage', 'otherimage', 'modwords')), *music.STB, '-w', 'port/stb/stb_vorbis.c', '-lm', '-pthread'], check=True)
    folder = fresh('hostile')
    raw = disc.raw_changes(EXE, [item_name(), (0x1500, b'abcdefgh' * 40), (0x3000, bytes(500))])
    exe = disc.read(EXE)
    small = [item_name(), (0x1500, b'abcdefgh' * 40), (0x3000, b'\7' * 500)]
    files = {'ppf1.ppf': patches.ppf1(raw), 'ppf2.ppf': patches.ppf2(raw, disc, text='A text'), 'ppf3.ppf': patches.ppf3(raw, disc, text='A text'),
             'plain.ppf': patches.ppf3(raw, disc, block=False, undo=False), 'WILDARMS.EXE.ips': patches.ips(small, cut=len(exe) - 100),
             'raw.xdelta': patches.vcdiff(disc.raw, raw, sums=False), 'sums.xdelta': patches.vcdiff(exe, small, app='x//WILDARMS.EXE/', window=100000),
             'nosums.xdelta': patches.vcdiff(exe, small, app='x//WILDARMS.EXE/', sums=False, window=100000), 'UT0.BIN': bytes(3000)}
    kinds = [[put(folder, name, data)] for name, data in files.items()]
    if shutil.which('xdelta3'):
        old, new = put(folder, 'work/WILDARMS.EXE', exe), bytearray(exe)
        for at, data in small:
            new[at:at + len(data)] = data
        new[0x4000:0x4000] = os.urandom(3000)
        put(folder, 'work/new', new)
        for name, options in ('lzma', ('-W', '65536')), ('lzmanosum', ('-n', '-W', '65536')):
            path = folder / (name + '.xdelta')
            subprocess.run(['xdelta3', '-e', '-f', '-S', 'lzma', *options, '-s', old, folder / 'work/new', path], check=True)
            kinds.append([path])
    pieces = ', '.join(('tune-0E31051A', 'tune-DCE85F3C', 'disc-M00-3'))
    kinds.append([put(folder, 'list/music.txt', ('# music\nloudness 80\n%s = one.wav ; from 0.1 ; to 0.4\r\ntune-A44EDC6B = "one.wav" ; once ; loudness 200\n' % pieces).encode())])
    music.wav(folder / 'one.wav', music.noise(0.5))
    # mod.txt, a zip with a mod in it, and one with a disc image
    import modoptions
    work = folder / 'mod'
    modoptions.make_mod(work)
    (work / 'mod.txt').write_text(MOD_TEXT)
    for name in 'more', 'other':
        put(work, name + '/WILDARMS.EXE.ips', patches.ips([(0x3000, b'12')]))
    kinds.append([work / 'mod.txt'])
    kinds += [[modoptions.zipped(folder / name, work, packed=packed)] for name, packed in (('packed.zip', True), ('stored.zip', False))]
    put(folder, 'disc/mod.txt', modoptions.DISC_TEXT.encode())
    modoptions.disc_image(folder / 'disc/any.bin')
    kinds.append([modoptions.zipped(folder / 'disc.zip', folder / 'disc')])
    count = int(os.environ.get('COUNT', 20000))

    def one(job):
        kind, seed = job
        temp = fresh('hostile/temp-%d-%d' % (kind, seed))
        (temp / 'music').mkdir()
        shutil.copy(folder / 'one.wav', temp / 'music')
        if kinds[kind][0].name == 'mod.txt':
            shutil.copytree(work, temp / 'music', dirs_exist_ok=True)
        done = subprocess.run(['timeout', '1200', program, str(disc.path), str(seed), str(count), str(temp), *map(str, kinds[kind])],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=dict(os.environ, ASAN_OPTIONS='max_allocation_size_mb=600:detect_leaks=1'))
        text = done.stdout.decode('latin1')
        assert done.returncode == 0, '%s, seed %d: exit %d; what it read is in %s\n%s' % (kinds[kind][0].name, seed, done.returncode, temp, text[-3000:])
        shutil.rmtree(temp)
        return [int(n) for n in re.search(r'(\d+) refused, (\d+)', text).groups()]

    found = list(POOL.map(one, [(kind, seed) for kind in range(len(kinds)) for seed in (1, 2)]))
    return '%d of %d kinds; %d refused, %d still of use' % (count * len(found), len(kinds), sum(a for a, _ in found), sum(b for _, b in found))


# ===== The page =====

def page():
    folder = fresh('page')
    names = ['page-empty', 'page-list', 'page-open', 'page-wrong', 'page-overlap', 'page-on', 'page-anew', 'page-after']
    run('page-e', PAGE + 'shot %s\n' % (OUT / 'page-empty.png'), '--mods=%s' % folder)
    raw = disc.raw_changes(EXE, [item_name()])
    make('ppf2', folder, 'All o')
    put(folder, 'Mole berries.xdelta', patches.vcdiff(disc.raw, disc.raw_changes(EXE, [(item_name()[0], b'Moon Berry')])))
    put(folder, 'New battles by somebody with a long name for it.ppf', patches.ppf1(disc.raw_changes(EXE, [(0x20000, b'\1\2\3\4'), item_name()])))
    put(folder, 'Spanish.zip', b'PK\3\4' + bytes(10))
    put(folder, 'European/patch.ppf', patches.ppf2(raw, disc, block=bytes(1024)))
    go = 'shot %s\n'
    # All o, European/patch, Mole berries, New battles, Spanish, and Back
    script = PAGE + go % (OUT / 'page-list.png') + 'press cross\nwait 4\n' + go % (OUT / 'page-open.png')
    script += 'press cross\nwait 4\npress circle\nwait 4\npress down 2\nwait 2\npress down 2\nwait 2\npress down 2\nwait 2\npress cross\nwait 4\n' + go % (OUT / 'page-wrong.png')
    script += 'press circle\nwait 4\npress up\nwait 2\npress right\nwait 4\npress cross\nwait 4\n' + go % (OUT / 'page-overlap.png')
    script += 'press circle\nwait 4\n' + go % (OUT / 'page-on.png') + 'press up\npress up\npress up\npress up\npress cross\nwait 4\n'
    script = script.replace('press up\npress up\npress up\npress up\n', 'press up\nwait 2\n' * 4)
    script += go % (OUT / 'page-anew.png') + 'press cross\nwait 10\n'
    script += 'program main\nwait 200\ninclude port/tests/load.play\nwait 60\n' + TALK + go % (OUT / 'page-after.png')
    log = run('page', script, '--mods=%s' % folder, '--settings=%s' % (fresh('page-settings') / 'settings.txt'))
    assert 'the game begins anew' in log and log.count('program ') >= 2, 'it has not begun anew'
    compare.sheet(OUT / 'sheet-page.png', 4, *(OUT / (name + '.png') for name in names))
    return 'look at %s' % (OUT / 'sheet-page.png')


# ===== With the rest of the port =====

STATES = 'press l3+r3\nwait 10\npress down\npress cross\nwait 4\n'
TAKE = STATES + 'press down\nwait 4\npress cross\nwait 4\npress cross\nwait 4\n'


def states():
    folder = fresh('states')
    item = item_name()
    put(folder, 'berry.ppf', patches.ppf1(disc.raw_changes(EXE, [item])))
    make('ppf1', folder, 'texts')
    put(folder, 'longer/CDSTG.BIN', disc.read(MAPS) + b'more')
    addr = item[0] - 0x800 + 0x80011420
    kept = {name: fresh('states-' + name) for name in ('none', 'berry', 'longer')}

    def keep(name, *options):
        run('states-keep-' + name, STATES + 'press cross\nwait 4\n', '--states=%s' % kept[name], '--mods=%s' % folder, *options)
        assert (kept[name] / 'state-01.wastate').exists(), name + ': not kept'

    list(POOL.map(lambda job: keep(*job), (('none',), ('berry', '--mod=berry.ppf'), ('longer', '--mod=longer'))))

    # state, what is on when it is taken up, the presses it needs: 1, 2, or 0 for not at all
    def take(job):
        state, on, presses = job
        title = 'states-%s-%s' % (state, '-'.join(on) or 'none')
        copy = fresh(title)
        shutil.copy(kept[state] / 'state-01.wastate', copy)
        log = run(title, TAKE + 'say one press\nshot $name.png\npress cross\nwait 30\nshow 0x%08x:1\n' % addr, '--states=%s' % copy, '--mods=%s' % folder,
                  *('--mod=' + name for name in on))
        before, after = log.split('play: one press')
        found = 1 if 'is taken up' in before else 2 if 'is taken up' in after else 0
        assert found == presses, '%s with %s: %d presses' % (state, on, found)
        letter = chr(int(re.search(r'play: 0x.*\(0x(\w+)\)', after).group(1), 16))
        assert not presses or letter == ('M' if state == 'berry' else 'H'), '%s with %s: the memory is not that of the state' % (state, on)
        assert presses or 'had the files elsewhere' in log, '%s with %s: not told why' % (state, on)

    jobs = (('none', (), 1), ('none', ('berry.ppf',), 2), ('berry', ('berry.ppf',), 1), ('berry', (), 2), ('berry', ('texts.ppf',), 2), ('berry', ('texts.ppf', 'berry.ppf'), 2),
            ('none', ('longer',), 0), ('longer', (), 0), ('longer', ('longer',), 1))
    list(POOL.map(take, jobs))
    compare.sheet(OUT / 'sheet-states.png', 2, OUT / 'states-berry-none.png', OUT / 'states-longer-none.png')
    old, said = os.environ.get('BEFORE'), ''
    if old:                                         # a port from before there were mods
        for name, words in ('none', 'is taken up'), ('berry', 'from a newer port'):
            log = run('states-old-' + name, TAKE + 'press cross\nwait 30\n', '--states=%s' % kept[name], program=(old,))
            assert words in log, 'the port from before: not "%s"' % words
        said = '; the port from before takes one without mods, and says of the other that it is newer'
    return '%d ways: at once with the same mods, after being told with others, not at all where the files lie elsewhere%s' % (len(jobs), said)


def achievements():
    """the sum by which the server knows the game is that of the disc with the mods: it is over the program that the disc starts"""
    import achieve
    from achieve_server import Server
    achieve.OUT = OUT
    folder = fresh('achievements')
    boot = 'EXE/SCUS_946.08'
    data = disc.read(boot)
    at = next(m.start() for m in re.finditer(rb'[A-Za-z ]{8,}', data) if m.start() > 0x800)
    put(folder, 'boot.ppf', patches.ppf1(disc.raw_changes(boot, [(at, bytes((data[at] ^ 0x20,)))])))
    make('ppf1', folder, 'texts')
    sums = {}

    def one(on):
        server = Server()
        try:
            title = 'achievements-' + (on or 'none').split('.')[0]
            log = achieve.run(title, 'wait 200\n', '--mods=%s' % folder, *(['--mod=' + on] if on else []), server=server, settings=achieve.fresh(title))
        finally:
            server.close()
        sums[on] = re.findall(r"the disc's sum is (\w+)", log)
        assert len(sums[on]) == 1 and sums[on][0] in str(server.of('achievementsets')), '%s: %s' % (on, sums[on])

    list(POOL.map(one, (None, 'boot.ppf', 'texts.ppf')))
    assert sums[None] == sums['texts.ppf'] != sums['boot.ppf'], sums
    # by the page, while the game runs: the server is asked anew
    server = Server()
    try:
        settings = achieve.fresh('achievements-page')
        log = achieve.run('achievements-page', 'wait 100\n' + PAGE + 'press right\nwait 4\npress down 2\npress down 2\nwait 2\npress cross\nwait 4\npress cross\nwait 300\n',
                          '--mods=%s' % folder, server=server, settings=settings)
    finally:
        server.close()
    found = re.findall(r"the disc's sum is (\w+)", log)
    assert found == [sums[None][0], sums['boot.ppf'][0]], 'by the page: %s' % found
    return 'other texts leave the sum as it is, another program that the disc starts does not; the server is asked again when the game begins anew'


def windows():
    if not shutil.which('wine') or not Path(WINDOWS).exists():
        return 'left out: it needs the image wildarms-wine and the program for Windows'
    wine = 'wine', WINDOWS
    folder = fresh('windows')
    raw = disc.raw_changes(EXE, [item_name()])
    exe = disc.read(EXE)
    list(POOL.map(lambda kind: make(kind, folder, kind), KINDS))
    put(folder, 'other.ppf', patches.ppf2(raw, disc, block=bytes(1024)))
    put(folder, 'z damaged.xdelta', patches.vcdiff(disc.raw, raw)[:-9])
    put(folder, 'longer/WILDARMS.EXE', exe + bytes(3000))
    put(folder, 'Ünïcode \u65e5.ppf', patches.ppf1(raw))
    here, there = look(folder), look(folder, program=wine)
    assert list(here.values()) == list(there.values()) and len(here) == len(KINDS) + 4, 'here: %s\nthere: %s' % (here, there)

    def one(job):
        name, program = job
        title = 'windows-%s-%s' % (name.split('.')[0], 'wine' if program == wine else 'linux')
        run(title, TALK, '--mods=%s' % folder, '--mod=' + name, program=program, limit=600)
        return [(OUT / (title + end)).read_bytes() for end in ('-talk.png', '-items.png')]

    jobs = [(name, program) for name in ('xdelta.xdelta', 'folder', 'longer') for program in ((PROGRAM,), wine)]
    found = list(ThreadPoolExecutor(3).map(one, jobs))
    for i in range(0, len(jobs), 2):
        assert found[i] == found[i + 1], '%s: other pictures' % jobs[i][0]
    settings = fresh('windows-settings') / 'settings.txt'
    log = run('windows-page', PAGE + 'press right\nwait 4\npress up 2\nwait 2\npress up 2\nwait 2\npress cross\nwait 4\npress cross\nwait 100\n', '--mods=%s' % folder,
              '--settings=%s' % settings, program=wine, limit=600)
    kept = (settings.parent / 'mods.txt').read_text(encoding='utf-8')
    assert 'the game begins anew' in log and re.search('^on ', kept, re.M) and 'Ünïcode' in kept, 'the page: %s' % kept
    return '%d mods are what they are on Linux, 3 of them give the same pictures; the page keeps its choice' % len(here)


CHECKS = formats, xdelta, before, code, other, longer, order, hostile, page, states, achievements, windows


def main(names):
    global disc
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = OUT
    disc = patches.Disc()
    failed = done = 0
    for check in CHECKS:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-13sok: %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            failed += 1
            print('%-13sFAILS: %s' % (check.__name__, error), flush=True)
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
