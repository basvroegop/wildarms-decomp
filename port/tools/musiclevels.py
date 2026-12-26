#!/usr/bin/env python3
"""musiclevels.py -- measures how loud each piece of this game's music is, for the table port/sys/musiclevels.c; about two minutes

    port/pk port/tools/musiclevels.py            writes the table anew. Look at the difference: no piece should change by more than 0.1
    port/pk port/tools/musiclevels.py --check    only says how far the table is from a few pieces (port/tests/music.py does this too)

"loudness auto" in a mod.txt (port/MODDING.md) makes another sound as loud as the piece that it stands for. The program could play that piece to itself
first and measure it, but that takes longer than making the other sound; and the disc is always the same one. So it was done once.

--list-music=FOLDER writes each piece as the game plays it, once through. What is measured is the part that repeats, or all of a piece that ends, as an
ear hears it (port/sys/loudness.h, in LUFS).
"""
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PROGRAM = 'build/port/wildarms'
WAVCHECK = 'build/port/tools/wavcheck'
FOLDER = Path('/tmp/musiclevels')
TABLE = Path('port/sys/musiclevels.c')
SOME = 9                                            # each so many pieces one is looked at with --check
APART = 0.15


def seconds(text):
    minutes, rest = text.split(':')
    return int(minutes) * 60 + float(rest)


def written():
    """writes them all, and gives what --list-music says"""
    shutil.rmtree(FOLDER, ignore_errors=True)
    return subprocess.run([PROGRAM, '--list-music=%s' % FOLDER], stdout=subprocess.PIPE, check=True).stdout.decode('latin1')


def pieces(said):
    """(name, length, where it repeats from)"""
    said = said[:said.index('\nVoices and sounds')]
    found = re.findall(r'^(tune-\w+|disc-\S+)\n +([\d:.]+)(?:, then again from ([\d:.]+))?', said, re.M)
    return [(name, seconds(length), seconds(begin) if begin else 0) for name, length, begin in found]


def level(piece, folder):
    name, length, begin = piece
    done = subprocess.run([WAVCHECK, folder / (name + '.wav'), 'loudness', str(begin if length - begin > 1 else 0), str(length)],
                          stdout=subprocess.PIPE, check=True)
    return name, float(done.stdout.split()[0])


def measured(said, folder, every=1):
    with ThreadPoolExecutor(4) as pool:
        return list(pool.map(lambda piece: level(piece, folder), pieces(said)[::every]))


def table():
    return {name: float(value) for name, value in re.findall(r'^    \{ "(\S+)", +(-?[\d.]+) \},$', TABLE.read_text(), re.M)}


def check(said, folder):
    """said, folder: what --list-music=FOLDER gave. How many were looked at, and the most that one is apart"""
    known, now = table(), measured(said, folder, SOME)
    assert len(known) == len(pieces(said)), 'the table has %d pieces' % len(known)
    far = max((abs(known.get(name, 0) - value), name) for name, value in now)
    assert far[0] <= APART, '%s is %.2f apart from the table: port/tools/musiclevels.py' % (far[1], far[0])
    return len(now), far[0]


def main():
    if sys.argv[1:] == ['--check']:
        print('%d pieces, at most %.2f apart' % check(written(), FOLDER))
        return
    text = TABLE.read_text()
    head, tail = text.index('levels[] = {\n') + len('levels[] = {\n'), text.index('};\n')
    rows = ''.join('    { "%s", %s%.1f },\n' % (name, ' ' * (14 - len(name)), value) for name, value in measured(written(), FOLDER))
    TABLE.write_text(text[:head] + rows + text[tail:])
    print('%d pieces' % rows.count('\n'))


if __name__ == '__main__':
    main()
