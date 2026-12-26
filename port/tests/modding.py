#!/usr/bin/env python3
"""modding.py -- port/MODDING.md: every example on that page, as it stands there; about two minutes with JOBS=5

    port/pk port/tests/modding.py [NAME...]         (the image wildarms-test)

NAME picks checks by the start of their names; without one, all of them.

    examples    each mod.txt on the page (the blocks "ini"), with sounds and patches of the names that it uses
    tunes       the music.txt on the page
    lines       each line that stands in a table of the reference
    trees       each folder drawn on the page (the blocks "text")
    commands    each command (the blocks "sh"), in the order of the page and in one folder, as somebody would who follows it
    numbers     the chapter "Numbers", step by step, up to the price in the game; then the same as patches of the three usual kinds
    first       the first mod of the page in the game: it is on at once, says so, and the item has the new name
    messages    each thing that "it says" is one that the port can say
    links       lead somewhere

What it writes goes to build/port/modding/ (never into git).
"""
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import modoptions                                   # noqa: E402
import music                                        # noqa: E402
import patches                                      # noqa: E402
from deck import PROGRAM                            # noqa: E402

PAGE = Path('port/MODDING.md').read_text()
OUT = Path('build/port/modding').resolve()
GAME = Path(PROGRAM).resolve()
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 5)))
WORDS = 'name Something\ntext "Zepet" = "Gepetto"\n'
PRICE = 0x2DC6                                      # the page has it as well
NUMBER = iter(range(1, 60000))


def blocks(kind):
    return [body for name, body in re.findall(r'^```([\w.]+)\n(.*?)^```$', PAGE, re.M | re.S) if name == kind]


def fresh(name):
    folder = OUT / name
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    return folder


def fill(path):
    """something that a file of this name could be"""
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists():
        return
    if path.suffix in ('.ogg', '.wav'):
        (music.ogg if path.suffix == '.ogg' else music.wav)(path, music.tone(440, 1))
    elif path.suffix == '.ips':                     # each changes other bytes
        path.write_bytes(patches.ips([(PRICE if 'WILD' in path.name else 0x3000, struct.pack('<H', next(NUMBER)))]))
    elif path.name == 'WILDARMS.EXE':
        data = bytearray(patches.Disc().read('EXE/WILDARMS.EXE'))
        data[PRICE] = 100
        path.write_bytes(data)
    elif path.name == 'mod.txt':
        path.write_text(WORDS)
    else:                                           # a folder that "use" names
        fill(path / 'WILDARMS.EXE.ips')


def make(folder, text):
    """a mod with this mod.txt and with all files that it names"""
    folder.mkdir(parents=True)
    (folder / 'mod.txt').write_text(text)
    discs = re.findall(r'^\s*disc\s+(\w+)', text, re.M)
    pieces = re.findall(r'^\s*piece\s+(.*?)\s*=', text, re.M)
    for word, rest in re.findall(r'^\s*(\w+)\s+(.*)$', text, re.M):
        file = rest.split(' ;')[0].split('=')[-1].strip()
        if word == 'use' or word in ('music', 'value', 'piece') and '=' in rest and file not in pieces and file.split(':')[0] not in discs:
            fill(folder / file)


def fine(folder, text):
    """what --check-mods says, which has to be good"""
    said = modoptions.check(folder, code=0)
    assert 'mod.txt, line' not in said and 'cannot be used' not in said.replace('0 of them cannot be used', ''), '%s\n%s' % (text, said)
    return said


# ===== The checks =====

def examples():
    folder, all_ = fresh('examples'), blocks('ini')
    for number, text in enumerate(all_):
        make(folder / ('%02d' % number) / 'mod', text)
        said = fine(folder / ('%02d' % number), text)
        assert said.count(' becomes ') == len(re.findall(r'^ *text ', text, re.M)), '%s\n%s' % (text, said)
    assert len(all_) >= 9, len(all_)
    return '%d of them' % len(all_)


def tunes():
    folder, all_ = fresh('tunes'), blocks('music.txt')
    for text in all_:
        (folder / 'mod/music').mkdir(parents=True)
        for name in re.findall(r'= "?([^";]*?\.(?:ogg|wav))', text.replace('slow; and', 'slow and')):
            fill(folder / 'mod/music' / name.replace('slow and', 'slow; and'))
        (folder / 'mod/music/music.txt').write_text(text)
        said = modoptions.check(folder, code=0)
        assert 'line' not in said and len(re.findall(r'^  (?:tune|disc)-.*, loudness', said, re.M)) == 3, said
    return '%d of them' % len(all_)


def lines():
    folder, count = fresh('lines'), 0
    rows = re.findall(r'^\| `((?:name|author|version|about|needs|use|music|text) [^`]*)` \|', PAGE, re.M)
    for number, row in enumerate(rows):
        before = 'piece guitar = music/guitar.ogg\n' if row.endswith('= guitar') else ''
        make(folder / ('%02d' % number) / 'mod', before + row + '\n' + ('' if row.split()[0] in ('use', 'music', 'text') else WORDS.split('\n')[1]))
        fine(folder / ('%02d' % number), row)
        count += 1
    assert count >= 11, count
    return '%d of them' % count


def trees():
    folder, all_ = fresh('trees'), [text for text in blocks('text') if text.startswith('mods/')]
    for number, text in enumerate(all_):
        way = []
        for line in text.rstrip('\n').split('\n'):
            depth = (len(line) - len(line.lstrip())) // 4
            way[depth:] = [line.strip()]
            path = folder / ('%02d' % number) / Path(*way)
            path.mkdir(parents=True) if line.endswith('/') else fill(path)
        fine(folder / ('%02d' % number) / 'mods', text)
    assert len(all_) >= 4, len(all_)
    return '%d of them' % len(all_)


def commands():
    folder = fresh('commands')
    env = dict(os.environ, XDG_DATA_HOME=str(folder / 'data'), WILDARMS_DISC=str(Path('disc/Wild Arms (USA).bin').resolve()))
    lines_ = ['holmcross --new-mod="My second mod"'] + [line for text in blocks('sh') for line in text.strip().split('\n')]
    assert lines_[0] in PAGE
    (folder / 'try').mkdir()
    for line in lines_:
        words = shlex.split(line)
        if words[0] == 'xdelta3':                   # the maker has changed this one
            (folder / 'changed').mkdir()
            data = bytearray((folder / 'work/BIN/CDEN.BIN').read_bytes())
            data[0x178] = data[0x17C] = 99
            (folder / 'changed/CDEN.BIN').write_bytes(data)
        words[0] = str(GAME) if words[0] == 'holmcross' else words[0]
        done = subprocess.run(['timeout', '250', *words], cwd=folder, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        assert done.returncode == 0, '%s: %d %s' % (line, done.returncode, done.stdout.decode()[-500:])
    assert (folder / 'data/wildarms/mods/My second mod/mod.txt').exists() and len(list((folder / 'pieces').glob('*.wav'))) == 147
    text = (folder / 'work/places.txt').read_text()
    assert 'price 20 (at 02DC6)' in text and re.search(r'^ +1  004792C  .*HP 35 \(at 0047978\)', text, re.M), text[:2000]
    sums = dict(reversed(line.split()) for line in Path('config/extracted.sha1').read_text().splitlines())
    known = 0
    for path in (folder / 'work').rglob('*'):
        if 'extracted/' + path.name in sums:
            assert subprocess.run(['sha1sum', path], stdout=subprocess.PIPE).stdout.decode().split()[0] == sums['extracted/' + path.name], path
            known += 1
    assert known > 15, known
    patch = fresh('commands-patch')
    shutil.copy(folder / 'CDEN.BIN.xdelta', patch)
    said = fine(patch, 'the xdelta')
    assert '2 bytes' in said, said
    shutil.rmtree(folder)
    return '%d of them; the files are those of the disc, and the patch for the monsters changes two bytes' % len(lines_)


def numbers():
    folder = fresh('numbers')
    subprocess.run([PROGRAM, '--disc-files=%s' % (folder / 'work')], check=True, stdout=subprocess.PIPE)
    old = (folder / 'work/EXE/WILDARMS.EXE').read_bytes()
    place, before, after = (re.search(pattern, PAGE)[1] for pattern in (r'go to the place `(\w+)`', r'There stands `([\w ]+)`', r'Write `([\w ]+)` over it'))
    at, before, after = int(place, 16), bytes.fromhex(before), bytes.fromhex(after)
    assert old[at:at + 2] == before, old[at:at + 2]
    new = old[:at] + after + old[at + 2:]
    show = 'show 0x%08x:2\n' % (at - 0x800 + 0x80011420)
    (folder / 'old').write_bytes(old)
    (folder / 'new').write_bytes(new)

    def one(kind):
        mods = folder / kind / 'mods'
        (mods / 'Dear berries').mkdir(parents=True)
        to = mods / 'Dear berries/WILDARMS.EXE'
        if kind == 'file':
            to.write_bytes(new)
        elif kind == 'ips':
            to.with_name('WILDARMS.EXE.ips').write_bytes(patches.ips([(at, after)]))
        else:
            subprocess.run(['xdelta3', '-e', '-s', folder / 'old', folder / 'new', to.with_name('WILDARMS.EXE.xdelta')], check=True)
        said = fine(mods, kind)
        assert re.search(r'\b1 bytes', said), said
        log = music.run('../modding/numbers-' + kind, 'wait 5\n' + show, '--mods=%s' % mods, '--settings=%s' % (folder / kind / 'settings.txt'), '--mod=Dear berries')[0]
        assert '= 100 (' in log, log[-500:]

    list(POOL.map(one, ('file', 'ips', 'xdelta')))
    shutil.rmtree(folder / 'work')
    return 'a Heal Berry costs 100 Gella in the game: with the changed file, an IPS and an xdelta'


def first():
    folder = fresh('first')
    (folder / 'mods/My words').mkdir(parents=True)
    (folder / 'mods/My words/mod.txt').write_text(blocks('ini')[0])
    script = 'shot $name-start.png\nwait 700\npress triangle\nuntil running & 4\nwait 40\npress cross\nwait 60\nshot $name-items.png\n'
    for name, options in ('with', ('--mods=%s' % (folder / 'mods'),)), ('without', ()):
        log = music.run('../modding/first-' + name, script, '--settings=%s' % (folder / (name + '.txt')), *options)[0]
        assert ('words of the game' in log or '1 word' in log) == (name == 'with'), log[:1500]
    assert (OUT / 'first-with-items.png').read_bytes() != (OUT / 'first-without-items.png').read_bytes()
    kept = (folder / 'mods.txt').read_text()
    assert 'on My words' in kept, kept
    return 'on at once; look at first-with-items.png'


def messages():
    program = Path(PROGRAM).read_bytes().decode('latin1')
    said = re.findall(r'^\| `((?:mod\.txt, line|the game never|[A-Z]\w+ )[^|]*?)`(?: or `[^`]*`)? \|', PAGE.split('| it says |')[1].split('\n\n')[0], re.M)
    for one in said:
        # what stands for something else there is a % in the program
        parts = [part.strip() for part in re.split(r'\.\.\.|"|\b4\b|\b2\b|\(in|\)', one.replace('mod.txt, line 4: ...', 'mod.txt')) if len(part.strip()) > 2]
        assert parts and all(part in program for part in parts), '%s: %s' % (one, [part for part in parts if part not in program])
    assert len(said) >= 8, said
    return '%d of them' % len(said)


def links():
    titles = {re.sub(r'[^\w\- ]', '', line.lstrip('# ').lower()).replace(' ', '-') for line in PAGE.split('\n') if line.startswith('#')}
    found = re.findall(r'\]\(([^)]*)\)', PAGE)
    for to in found:
        assert to[1:] in titles if to[0] == '#' else (Path('port') / to).exists(), to
    return '%d of them' % len(found)


CHECKS = examples, tunes, lines, trees, commands, numbers, first, messages, links


def main(names):
    OUT.mkdir(parents=True, exist_ok=True)
    wrong = 0
    for one in CHECKS:
        if names and not any(one.__name__.startswith(name) for name in names):
            continue
        try:
            print('%-10s ok: %s' % (one.__name__, one()), flush=True)
        except (AssertionError, subprocess.CalledProcessError) as why:
            print('%-10s WRONG: %s' % (one.__name__, why), flush=True)
            wrong += 1
    return wrong > 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
