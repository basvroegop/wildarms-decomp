#!/usr/bin/env python3
"""mapsheet.py -- draws the map of every room of every map that a script leads to, and sheets of them to look at

    port/pk port/tests/mapsheet.py [MAP...]             visits the maps (all: a quarter of an hour), then the sheets
    port/pk port/tests/mapsheet.py --sheets [MAP...]    only the sheets, of what is there

It needs the listings of `tools/dk make maps` for the places where one comes in. Each map is a game of its own, one after another;
the play visit.play has it write its rooms in the four looks of port/sys/mapdraw.h, a picture of the game at the entrance, and a
text with the rooms and doors. All of it goes to build/port/minimap/rooms/, the sheets to build/port/minimap/sheets/: game data,
never into git. It stops when it has written 300 MB.
"""
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
from deck import CARD, PROGRAM                      # noqa: E402
from resolution import FIELD, read, write           # noqa: E402

OUT = Path('build/port/minimap/rooms')
FREE_NEEDED = 20 << 30          # bytes on the disk, before anything is written
MOST_WRITTEN = 300 << 20        # bytes in build/port/minimap: then it stops
LARGEST = 4 << 10               # KB of one file; the system stops whoever writes more


def entrances():
    """for each map, the places (x, z, direction) where scripts bring the party"""
    found = {}
    for path in sorted(Path('build/maps').glob('map*.txt')):
        for m in re.finditer(r'GoTo (\d+), (\d+), (\d+), (-?\d+)', path.read_text('latin1')):
            to, x, z, d = map(int, m.groups())
            if to < 128 and x < 65534 and z < 65534:
                found.setdefault(to, []).append((x, z, max(d, 0)))
    return found


def visit(item):
    number, (x, z, d) = item
    name = OUT / ('m%03d' % number)
    card = name.with_suffix('.mcd')
    shutil.copy(CARD, card)
    limited = ['sh', '-c', 'ulimit -f %d; exec "$@"' % (LARGEST * 2), 'sh', 'timeout', '100']       # in blocks of 512 bytes
    play = 'port/tests/minimap/visit.play,slot=%s,name=%s,size=8,toMap=%d,toX=%d,toZ=%d,toDir=%d' % (FIELD, name, number, x, z, d)
    done = subprocess.run([*limited, PROGRAM, '--skip-intro', '--headless', '--fast', '--card2=none', '--card1=%s' % card,
                           '--play=' + play], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    card.unlink()
    log = done.stdout.decode('latin1')
    name.with_suffix('.log').write_text(log)
    return number, done.returncode, ' '.join(re.findall(r'STOP.*|play: map = .*', log)[-1:])


def halved(path):
    """a picture at half its size"""
    rows, found = read(path), []
    for one, two in zip(rows[0::2], rows[1::2]):
        row = bytearray(len(one) // 6 * 3)
        for c in range(3):
            row[c::3] = bytes((a + b + d + e) >> 2 for a, b, d, e in zip(one[c::6], one[c + 3::6], two[c::6], two[c + 3::6]))
        found.append(bytes(row))
    return found


def sheet(path, pictures, width=1600, gap=6):
    """pictures beside and below each other"""
    places, x, y, shelf = [], 0, 0, 0
    for rows in pictures:
        w = len(rows[0]) // 3
        if x and x + w > width:
            x, y, shelf = 0, y + shelf + gap, 0
        places.append((x, y, rows))
        x, shelf = x + w + gap, max(shelf, len(rows))
    whole = [bytearray(b'\x70\x00\x70' * width) for _ in range(y + shelf)]
    for x, y, rows in places:
        w = min(len(rows[0]) // 3, width - x)
        for i, row in enumerate(rows):
            whole[y + i][x * 3:(x + w) * 3] = row[:w * 3]
    write(path, whole)


def sheets(only):
    """the rooms of eight maps on each, in the game's tiles"""
    to = OUT.parent / 'sheets'
    to.mkdir(exist_ok=True)
    found = {}
    for path in sorted(OUT.glob('m*-r*-tiles.png')):
        if not only or int(path.name[1:4]) in only:
            found.setdefault(path.name[:4], []).append(path)
    for i in range(0, len(found), 8):
        names = sorted(found)[i:i + 8]
        sheet(to / ('%s-%s.png' % (names[0], names[-1])), [halved(path) for name in names for path in found[name]])
        print('sheet of', ' '.join(names), flush=True)


def written():
    return sum(p.stat().st_size for p in OUT.parent.rglob('*') if p.is_file())


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    if shutil.disk_usage(OUT).free < FREE_NEEDED:
        sys.exit('mapsheet: less than 20 GB free, nothing is written')
    only = {int(a) for a in sys.argv[1:] if a != '--sheets'}
    if '--sheets' in sys.argv:
        return sheets(only)
    places = {n: p[0] for n, p in entrances().items() if not only or n in only}
    for item in sorted(places.items()):                         # one after another
        print(*visit(item), flush=True)
        if written() > MOST_WRITTEN:
            sys.exit('mapsheet: more than 300 MB written, stopped')
    sheets(only)
    print('%.1f MB in %s' % (written() / 1e6, OUT.parent))


if __name__ == '__main__':
    main()
