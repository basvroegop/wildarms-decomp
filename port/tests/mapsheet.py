#!/usr/bin/env python3
"""mapsheet.py -- draws the maps of every room of every map (study)

    port/pk port/tests/mapsheet.py [MAP...]
"""
import re, shutil, subprocess, sys
from pathlib import Path
sys.path[:0] = ['port/tests', 'port/tools']
from deck import CARD, PROGRAM
from resolution import FIELD

OUT = Path('build/port/minimap/rooms')
FREE_NEEDED = 20 << 30          # bytes on the disk, before anything is written
MOST_WRITTEN = 300 << 20        # bytes in build/port/minimap: then it stops
LARGEST = 4 << 10               # KB of one file; the system stops whoever writes more


def entrances():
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
    done = subprocess.run(['sh', '-c', 'ulimit -f %d; exec "$@"' % (LARGEST * 2)      # dash counts blocks of 512
        , 'sh', 'timeout', '100', PROGRAM, '--skip-intro', '--headless', '--fast', '--card2=none', '--card1=%s' % card,
        '--play=port/tests/minimap/visit.play,slot=%s,name=%s,size=8,toMap=%d,toX=%d,toZ=%d,toDir=%d' % (FIELD, name, number, x, z, d)],
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    card.unlink()
    log = done.stdout.decode('latin1')
    name.with_suffix('.log').write_text(log)
    return number, done.returncode, ' '.join(re.findall(r'STOP.*|play: map=.*', log)[-1:])


def written():
    return sum(p.stat().st_size for p in OUT.parent.rglob('*') if p.is_file())


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    if shutil.disk_usage(OUT).free < FREE_NEEDED:
        sys.exit('mapsheet: less than 20 GB free, nothing is written')
    only = {int(a) for a in sys.argv[1:]}
    places = {n: p[0] for n, p in entrances().items() if not only or n in only}
    for item in sorted(places.items()):                         # one after another
        print(*visit(item), flush=True)
        if written() > MOST_WRITTEN:
            sys.exit('mapsheet: more than 300 MB written, stopped')
    print('%.1f MB in %s' % (written() / 1e6, OUT.parent))


if __name__ == '__main__':
    main()
