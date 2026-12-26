#!/usr/bin/env python3
"""words.py -- other words in the game's texts: the line "text" of a mod.txt (port/sys/modwords.c, port/game/words.c); some minutes with JOBS=5

    port/pk port/tests/words.py [NAME...]          (the image wildarms-test)

NAME picks checks by the start of their names; without one, all of them.

    rules       which words are found, their large and small letters, and where lines break: by a list of examples, and with anything at all under the
                compiler's guards (words_test.c)
    box         what the text box shows with a mod is to the dot what it shows without one of a text that has the new words in it
    menus       the same of names in menus, a question's answers, and a battle's messages
    many        a mod with 9000 lines, as a translation would have: how often each word is on the disc, by a second count, and how long all takes
    called      what the player has called somebody stays
    states      a state kept in the middle of a changed word: taken up with the mod, without it, and the other way round. Nothing of the mod is in it
    off         with a mod that is off, or has only words that the game never says, the memory is to the byte what it is without
    places      every text of the disc with a word of port/mods/translation-fixed: look at sheet-places-N.png
    windows     (image wildarms-wine) box and states with the program for Windows
    wasm        (image wildarms-wasm) the same with the 64-bit program

The texts are ours, but for "places", which reads the player's disc. What it writes goes to build/port/words/ (never into git).
"""
import os
import re
import random
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import mods                                         # noqa: E402
import music                                        # noqa: E402
import patches                                      # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = Path('build/port/words')
WASM = music.WASM
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 5)))
SCRIPT = 0x80110630                                 # workBuffer: free while the party is on a map
IN_FILE = 0x80011420 - 0x800                       # what an address of WILDARMS.EXE is more than the place in the file
WAIT, CLEAR, LINE = b'\x10', b'\x0c', b'\r'


def fresh(name):
    folder = OUT / name
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    return folder


def mod(title, *pairs):
    """a folder with a mod of these words"""
    folder = fresh(title + '-mods')
    (folder / 'words').mkdir()
    (folder / 'words/mod.txt').write_text('name %s\n' % title + ''.join('text "%s" = "%s"\n' % pair for pair in pairs))
    return folder


def pokes(at, data):
    data += bytes(-len(data) % 4)
    return ''.join('poke 0x%08x:4 = 0x%x\n' % (at + i, int.from_bytes(data[i:i + 4], 'little')) for i in range(0, len(data), 4))


def pokes_of(at, new, data):
    """the same for a place in the program that is not at a whole word"""
    first = at & ~3
    size = (at + len(new) + 3 & ~3) - first
    old = bytearray(data[first - IN_FILE:][:size])
    old[at - first:at - first + len(new)] = new
    return pokes(first, bytes(old))


def says(text):
    """lines for the scripted player: a script of the map that says a text of ours, and ends"""
    return pokes(SCRIPT, b'\x03\0\x06' + text + b'\0\x04\x02') + 'script 0x%08x\n' % SCRIPT


def play(title, script, *options, program=(PROGRAM,)):
    return music.run('../words/' + title, script, '--settings=%s' % (fresh(title + '-keeps') / 'settings.txt'), *options, program=program)[0]


def same(one, other):
    assert one.exists() and one.read_bytes() == other.read_bytes(), '%s is not as %s' % (one, other)


def pages(text, count, title='$name'):
    """a picture while it is typed and one at the end of each page"""
    script = 'wait 30\n' + says(text)
    for k in range(count):
        script += 'wait 30\nshot %s-%da.png\nwait 170\nshot %s-%d.png\npress cross\n' % (title, k, title, k)
    return script + 'wait 60\nshot %s-end.png\n' % title


# ===== What it shows =====

PAIRS = ('Zepet', 'Gepetto'), ('Holmcross', 'Homunculus'), ('is what', 'was once what'), ('Mr', 'the old man of the mountains')
SAID = (b'Zepet:\r@This is what Zepet says of\r the Holmcross, and of\r nothing else.' + WAIT + LINE + b"@Zepet's ZEPET zepet Zepetto, a\r Holmcross and Zepet.\x0f" + WAIT
        + CLEAR + b'\x050:\r@Zepet?!' + WAIT + LINE + b'@Mr and Mr went\r up the hill, and there they were.' + WAIT + LINE + b'@The end.')
# the same as a mod with those words has to show it
SHOWN = (b'Gepetto:\r@This was once what Gepetto says\r of the Homunculus, and of\r nothing else.' + WAIT + LINE + b"@Gepetto's GEPETTO gepetto\r Zepetto, a Homunculus and\r Gepetto.\x0f" + WAIT
         + CLEAR + b'\x050:\r@Gepetto?!' + WAIT + LINE + b'@the old man of the mountains\r and the old man of the\r mountains went up the hill, and' + WAIT + LINE + b' there they were.' + WAIT + LINE + b'@The end.')


def box(program=(PROGRAM,), more=''):
    folder = mod('box' + more, *PAIRS)
    count = SHOWN.count(WAIT) + 1
    ours, wanted = pages(SAID, count), pages(SHOWN, count)
    list(POOL.map(lambda job: play(*job, program=program), (('box%s-with' % more, ours, '--mods=%s' % folder, '--mod=words'), ('box%s-wanted' % more, wanted))))
    shots = ['-%d' % k for k in range(count)] + ['-end']
    compare.sheet(OUT / ('sheet-box%s.png' % more), 3, *(OUT / ('box%s-with%s.png' % (more, k)) for k in shots))
    for k in shots:
        same(OUT / ('box%s-with%s.png' % (more, k)), OUT / ('box%s-wanted%s.png' % (more, k)))
    return '%d pages to the dot as the same text without a mod: sheet-box.png' % count



def rules():
    test = OUT / 'words_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O1', '-g', '-Wall', '-fwrapv', '-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-o', test,
                    'port/tests/words_test.c', 'port/sys/modwords.c'], check=True)
    return subprocess.run([test, '20000'], check=True, stdout=subprocess.PIPE).stdout.decode().strip().split('\n')[-1]


# ===== Names, in menus and battles =====

NAMES = ('Heal Berry', 'Mole Berry'), ('Balloon', 'Bellows'), ('Critical', 'Precious'), ('Rudy', 'Ruby')
ANSWERS = SCRIPT + 0x800
VARS = 0x8010dfb8                                   # scriptBlock.vars
FIGHT = 'wait 60\nrandom 3\nbattle 1 1\nmenu\nwait 30\n' + ''.join('wait 40\nshot $name-%02d.png\n%s' % (k, 'press cross\n' if k % 3 == 2 else '') for k in range(16))
USE = 'wait 60\nrandom 3\nbattle 1 1\nmenu\nwait 30\norder 0 4 0\nturn max 1500 $name-used.png\n'


def patched(title, *pairs):
    """a mod that has the same names in the program itself. Not the first one's: they are the player's"""
    folder, data = fresh(title + '-mods'), mods.disc.read(mods.EXE)
    changes = [(at.start(), new.encode()) for old, new in pairs for at in re.finditer(rb'\b%s\b' % old.encode(), data)]
    assert len(changes) >= len(pairs), 'a name is not in the program'
    (folder / 'words').mkdir()
    (folder / 'words/WILDARMS.EXE.ips').write_bytes(patches.ips(sorted(changes)))
    return folder


def menus():
    question = says(b'@Which one?\r\x1a0') + pokes(ANSWERS, b'Heal Berry\0\0') + pokes(ANSWERS + 16, b'my balloon\0\0')
    question = 'wait 30\npoke 0x%x:4 = 0x%x\npoke 0x%x:4 = 0x%x\n' % (VARS + 40, ANSWERS, VARS + 44, ANSWERS + 16) + question + 'wait 120\nshot $name-asked.png\npress cross\n'
    page = 'wait 60\npress triangle\nuntil running & 4\nwait 40\npress cross\nwait 60\nshot $name-items.png\npress cross\nwait 20\npress cross\nwait 40\nshot $name-one.png\n'
    scripts = dict(items=page, fight=FIGHT, use=USE, asked=question)
    ours, theirs = mod('names', *NAMES), patched('named', *NAMES[:3])
    jobs = []
    for name, script in scripts.items():
        jobs.append(('names-' + name, script, '--mods=%s' % ours, '--mod=words'))
        jobs.append(('named-' + name, script.replace(pokes(ANSWERS + 16, b'my balloon\0\0'), pokes(ANSWERS + 16, b'my bellows\0\0'))
                     .replace(pokes(ANSWERS, b'Heal Berry\0\0'), pokes(ANSWERS, b'Mole Berry\0\0')), '--mods=%s' % theirs, '--mod=words'))
        jobs.append(('plain-' + name, script))
    list(POOL.map(lambda job: play(*job), jobs))
    count = other = 0
    for one in sorted(OUT.glob('names-*.png')):
        same(one, OUT / one.name.replace('names-', 'named-'))
        count += 1
        other += one.read_bytes() != (OUT / one.name.replace('names-', 'plain-')).read_bytes()
    compare.sheet(OUT / 'sheet-menus.png', 5, *sorted(OUT.glob('names-*.png')))
    assert count > 18 and other > 8, '%d pictures, %d of them other than without' % (count, other)
    return '%d pictures of menus, a question and a battle to the dot as with the names in the program; %d of them are others without a mod' % (count, other)


COMMON = 'the', 'you', 'a', 'I', 'monster', 'in the', 'castle', 'what', 'is', 'guardian', 'O', 'heal berry', 'this is'


def many():
    rng = random.Random(9)
    made = {''.join(rng.choice('bcdfgklmnprstvw') + rng.choice('aeiou') for _ in range(rng.randint(1, 3))) + 'q' + rng.choice('aeio') for _ in range(20000)}
    pairs = [(word, word[::-1]) for word in sorted(made)[:9000 - len(COMMON)]]
    folder = mod('many', *pairs[:4000], *((word, word) for word in COMMON), *pairs[4000:])
    begun = time.time()
    said = subprocess.run([PROGRAM, '--check-mods', '--mods=%s' % folder], stdout=subprocess.PIPE, check=True).stdout.decode()
    took = time.time() - begun
    disc, files = patches.Disc(), []
    for name in disc.files:
        if not name.endswith(('.STR', '.IXA')):
            files.append(disc.read(name))
    for word in COMMON:
        pattern = (r'(?<![A-Za-z0-9])' + word.replace(' ', r'[ \r]+') + r'(?![A-Za-z0-9])').encode()
        count = sum(len(re.findall(pattern, data, re.I)) for data in files)
        assert '"%s" becomes "%s": in %d place' % (word, word, count) in said, (word, count, re.findall('.*"%s" becomes.*' % word, said))
    folder = mod('manymore', *pairs, *PAIRS)
    times = []
    for name, options in ('many-with', ('--mods=%s' % folder, '--mod=words')), ('many-wanted', ()):
        begun = time.time()
        play(name, pages(SHOWN if options == () else SAID, 6), *options)
        times.append(time.time() - begun)
    for k in range(6):
        same(OUT / ('many-with-%d.png' % k), OUT / ('many-wanted-%d.png' % k))
    return '9000 lines looked through in %.1f s; a play of six pages takes %.1f s with them and %.1f s without' % (took, *times)


def called():
    call = pokes(0x80011abc, b'Zepet\0\0\0')         # charNames[0]
    folder = mod('called', *PAIRS[:2])
    fight = call + 'wait 60\nrandom 3\nbattle 1 1\nmenu\nwait 60\nshot $name-menu.png\npress cross\nwait 60\nshot $name-one.png\n'
    status = call + 'wait 60\npress triangle\nuntil running & 4\nwait 40\nshot $name-party.png\n'
    jobs = [('called-with', call + pages(b'\x050 and Zepet: \x050', 1), '--mods=%s' % folder, '--mod=words'), ('called-wanted', call + pages(b'\x050 and Gepetto: \x050', 1))]
    jobs += [('called-%s-%s' % (name, one), script, *more) for name, script in (('fight', fight), ('status', status))
             for one, more in (('with', ('--mods=%s' % folder, '--mod=words')), ('wanted', ()))]
    # an ARM as the game calls it, and one that the player has given a name
    data = mods.disc.read(mods.EXE)
    arm = int.from_bytes(data[0x80015dd0 - IN_FILE:][:4], 'little') + 1        # armNames[0], behind its first byte
    old = data[arm - IN_FILE:].split(b'\0')[0].decode()
    renamed, page = fresh('arms-mods'), 'wait 60\npress triangle\nuntil running & 4\nwait 40\npress down\npress cross\nwait 40\npress cross\nwait 40\nshot $name.png\n'
    (renamed / 'words').mkdir()
    (renamed / 'words/mod.txt').write_text('text "%s" = "Fist"\ntext Zepet = Gepetto\n' % old)
    ours, new = ('--mods=%s' % renamed, '--mod=words'), lambda name: pokes_of(arm, name + bytes(len(old) + 1 - len(name)), data)
    jobs += [('called-arm-with', page, *ours), ('called-arm-wanted', new(b'Fist') + page), ('called-own-with', new(b'Zepet') + page, *ours), ('called-own-wanted', new(b'Zepet') + page)]
    list(POOL.map(lambda job: play(*job), jobs))
    compare.sheet(OUT / 'sheet-called.png', 4, *(OUT / ('called-%s.png' % name) for name in ('arm-with', 'own-with', 'fight-with-one', 'status-with-party')))
    assert (OUT / 'called-arm-with.png').read_bytes() != (OUT / 'called-own-with.png').read_bytes()
    count = 0
    for one in sorted(OUT.glob('called-*with*.png')):
        same(one, OUT / one.name.replace('with', 'wanted'))
        count += 1
    assert count == 8, count
    return 'a player who calls somebody Zepet: %d pictures of the box, the menu and a battle show that name, and an ARM has the word only as long as nobody has named it' % count


# ===== States, and nothing of the mod in the game's memory =====

TEXT = b'@Now Zepet and the Holmcross\r and Zepet!' + WAIT + CLEAR + b'@The Holmcross again,\r and Zepet.' + WAIT
OTHER = b'@Now Gepetto and the Homunculus\r and Gepetto!' + WAIT + CLEAR + b'@The Homunculus again,\r and Gepetto.' + WAIT
REST = 'wait 200\nshot $name-0.png\npress cross\nwait 200\nshot $name-1.png\npress cross\nwait 60\nshot $name-2.png\n'


def box_of(name):
    """the letters in the text box of a picture: what walks about on the map shines through, and may be a frame further"""
    return [[min(dot) > 144 for dot in row[30:290]] for row in compare.read_png(OUT / (name + '.png'))[157:205]]


def of_the_console(one, other):
    """whether every word that an address of the game is in without the mod has one with it as well"""
    a, b = (memoryview((OUT / (name + '.ram')).read_bytes()[:0x200000]).cast('I') for name in (one, other))
    differ = [(k * 4, x, y) for k, (x, y) in enumerate(zip(a, b)) if x != y]
    wrong = [d for d in differ if (0x80000000 <= d[2] < 0x80200000) != (0x80000000 <= d[1] < 0x80200000)]
    assert not wrong, 'at 0x%x: 0x%x, without 0x%x' % wrong[0]
    return len(differ)


def states(program=(PROGRAM,), more=''):
    folder = mod('states' + more, *PAIRS[:2])
    on = '--mods=%s' % folder, '--mod=words'
    frames = (17, 20, 23, 26, 29, 32, 35, 38, 41, 44) if not more else (17, 38)
    kept = {}

    def keep(job):
        which, frame = job
        title = 'keep%s-%s-%d' % (more, which, frame)
        kept[job] = fresh(title)
        play(title, 'wait 30\n' + says(TEXT) + 'wait %d\nshot $name.png\ndump $name.ram\n' % frame + mods.STATES + 'press cross\nwait 4\n', '--states=%s' % kept[job], *(on if which == 'with' else ()),
             program=program)

    def take(job):
        which, frame, now = job
        title = 'take%s-%s-%d-%s' % (more, which, frame, now)
        play(title, 'wait 20\n' + mods.TAKE + REST, '--states=%s' % shutil.copytree(kept[which, frame], fresh(title), dirs_exist_ok=True), *(on if now == 'with' else ()),
             program=program)

    straight = [('straight%s-with' % more, 'wait 30\n' + says(OTHER) + REST), ('straight%s-without' % more, 'wait 30\n' + says(TEXT) + REST)]
    list(POOL.map(lambda job: play(*job, program=program), straight))
    list(POOL.map(keep, [(which, frame) for which in ('with', 'without') for frame in frames]))
    takes = [(which, frame, now) for which in ('with', 'without') for frame in frames for now in ('with', 'without')]
    list(POOL.map(take, takes))
    for which, frame, now in takes:
        for page in (0, 1, 2) if which == now else (1, 2):      # the page that was half there has some of both
            name = 'take%s-%s-%d-%s-%d' % (more, which, frame, now, page)
            assert page == 2 or sum(map(sum, box_of(name))) > 500 and box_of(name) == box_of('straight%s-%s-%d' % (more, now, page)), name + '.png is not as without a state'
    compare.sheet(OUT / ('sheet-states%s.png' % more), 4, *(OUT / ('take%s-%s-%d-%s-%d.png' % (more, *job, page)) for job in takes if job[0] != job[2] for page in (0, 1)))
    count = [of_the_console('keep%s-with-%d' % (more, frame), 'keep%s-without-%d' % (more, frame)) for frame in frames]
    return '%d states taken up, with the mod and without; at most %d words of the memory differ, and all addresses are the console\'s' % (len(takes), max(count))


def off():
    folder, never = mod('off', *PAIRS[:2]), mod('never', ('Zebediah', 'Bob'), ('Holmcros', 'Bob'))
    script = 'wait 30\n' + says(TEXT) + 'wait 20\ndump $name-0.ram\nwait 200\ndump $name-1.ram\npress cross\nwait 60\npress cross\nwait 60\nrandom 3\nbattle 1 1\nmenu\nwait 60\ndump $name-2.ram\n'
    jobs = [('off-none', script), ('off-off', script, '--mods=%s' % folder, '--no-mods'), ('off-never', script, '--mods=%s' % never, '--mod=words')]
    list(POOL.map(lambda job: play(*job), jobs))
    for name in 'off', 'never':
        for k in range(3):
            same(OUT / ('off-%s-%d.ram' % (name, k)), OUT / ('off-none-%d.ram' % k))
    return 'three times the whole memory, in a text and in a battle, with a mod that is off and one with words that nobody says'


# ===== Every place =====

def places():
    """the pages of the disc's texts with these words, as the box shows them with the mod"""
    data, words_ = mods.disc.read(mods.MAPS), re.compile(rb'Holmcross|Zepet')
    found = [at.start() for at in words_.finditer(data)]
    texts = {}
    for at in found:                                # from the end of the page before to the end of this one
        begin, end = at, at
        while data[begin - 1] >= 32 or data[begin - 1] in (13, 5) and data[begin - 1] != 0:
            begin -= 1
        while data[end] >= 32 or data[end] in (13, 5):
            end += 1
        texts.setdefault(data[begin:end].strip(b'\r'), []).append(at)
    texts = sorted(texts, key=lambda text: -max(len(row) for row in tidy(text).split(b'\r')))
    size = 13
    jobs = []
    for k in range(0, len(texts), size):
        script = 'wait 30\n' + ''.join(says(text) + 'wait 260\nshot $name-%02d.png\npress cross\nwait 60\n' % (k + n) for n, text in enumerate(texts[k:k + size]))
        jobs.append(('places-%d' % (k // size), script, '--mods=port/mods', '--mod=translation-fixed'))
    for old in OUT.glob('places-*.png'):
        old.unlink()
    list(POOL.map(lambda job: play(*job), jobs))
    boxes = []
    for one in sorted(OUT.glob('places-*.png'), key=lambda path: path.name.split('-')[2]):
        rows = compare.read_png(one)[150:220]
        boxes.append(one.with_name(one.name.replace('places-', 'place-')))
        compare.write_png(boxes[-1], rows)
    assert len(boxes) == len(texts)
    for k in range(0, len(boxes), 24):
        compare.sheet(OUT / ('sheet-places-%d.png' % (k // 24)), 3, *boxes[k:k + 24])
    return '%d places in %d pages; the longest line has %d letters. Look at sheet-places-N.png' % (
        len(found), len(texts), max(len(row) for text in texts for row in tidy(text).split(b'\r')))


def tidy(text):
    return re.sub(rb'\x05.', b'Cecilia', text.replace(b'Holmcross', b'Homunculus').replace(b'Zepet', b'Gepetto'))


# ===== The other programs =====

def windows():
    if not shutil.which('wine') or not Path(WINDOWS).exists():
        return 'left out: it needs the image wildarms-wine and the program for Windows'
    os.environ.update(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    subprocess.run(['wineboot', '-i'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return '; '.join(one(('wine', WINDOWS), '-windows') for one in (box, states))


def wasm():
    return '; '.join(one((WASM,), '-wasm') for one in (box, states)) if Path(WASM).exists() else 'left out: no %s' % WASM


def main(names):
    OUT.mkdir(parents=True, exist_ok=True)
    mods.disc = patches.Disc()
    checks = {one.__name__: one for one in (rules, box, menus, many, called, states, off, places, windows, wasm)}
    bad = 0
    for name, what in checks.items():
        if names and not any(name.startswith(n) for n in names):
            continue
        try:
            print('ok   %-10s %s' % (name, what()), flush=True)
        except Exception as problem:                # noqa: BLE001
            bad += 1
            print('BAD  %-10s %s' % (name, problem or repr(problem)), flush=True)
    return bad


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]) and 1)
