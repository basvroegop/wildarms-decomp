#!/usr/bin/env python3
"""words.py -- other words in the game's texts: the line "text" of a mod.txt (port/sys/modwords.c, port/game/words.c); some minutes with JOBS=5

    port/pk port/tests/words.py [NAME...]          (the image wildarms-test)

NAME picks checks by the start of their names; without one, all of them.

    rules       which words are found, their large and small letters, and where lines break: by a list of examples, and with anything at all under the
                compiler's guards (words_test.c)
    box         what the text box shows with a mod is to the dot what it shows without one of a text that has the new words in it
    menus       the same of names in menus, a question's answers, and a battle's messages
    names       what the player has called somebody stays
    states      a state kept in the middle of a changed word: taken up with the mod, without it, and the other way round. Nothing of the mod is in it
    off         with a mod that is off, or has only words that the game never says, the memory is to the byte what it is without
    places      every text of the disc with a word of port/mods/translation-fixed: look at sheet-places-N.png
    windows     (image wildarms-wine) box and states with the program for Windows
    wasm        (image wildarms-wasm) the same with the 64-bit program

The texts are ours, but for "places", which reads the player's disc. What it writes goes to build/port/words/ (never into git).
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
import music                                        # noqa: E402
import patches                                      # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = Path('build/port/words')
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 5)))
SCRIPT = 0x80110630                                 # workBuffer: free while the party is on a map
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


def main(names):
    OUT.mkdir(parents=True, exist_ok=True)
    checks = {name.rstrip('_'): what for name, what in list(globals().items()) if name in ('rules', 'box', 'menus', 'names', 'states', 'off', 'places', 'windows', 'wasm')}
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
