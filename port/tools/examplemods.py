#!/usr/bin/env python3
"""examplemods.py -- makes the sounds and patches of the example mods in port/mods/ (needs oggenc: the image wildarms-test)

    port/pk port/tools/examplemods.py [FOLDER]      FOLDER instead of port/mods

The notes are worked out here and are nobody's; the patches have a few numbers of our own in them, and nothing of the game. The mod.txt files are written by hand and stay.
"""
import math
import struct
import subprocess
import sys
from pathlib import Path

RATE = 22050
# half tones above an A, a bar of four in a line
CHORDS = ((0, 7, 12, 16), (9, 12, 16, 21), (5, 9, 12, 17), (7, 11, 14, 19))
MARCH = ((0, 0, 7, 0), (3, 3, 10, 3), (5, 5, 12, 5), (7, 7, 14, 7))


def bell(along, hertz, second):
    return math.exp(-5 * second) * (math.sin(math.tau * hertz * second) + math.sin(math.tau * 2.76 * hertz * second) / 4)


def organ(along, hertz, second):
    return 0.5 * min(along / 0.05, 1, (1 - along) / 0.05) * sum(math.sin(math.tau * hertz * n * second) / n for n in (1, 2, 4))


def drum(along, hertz, second):
    return math.exp(-7 * second) * math.sin(math.tau * hertz * second) + math.exp(-30 * second) * math.sin(math.tau * 60 * second)


def write(path, bars, base, length, voice, loud=9000):
    """one side, so many seconds a note"""
    frames = round(length * RATE)
    data = []
    for note in (note for bar in bars for note in bar):
        hertz = base * 2 ** (note / 12)
        data += [round(loud * voice(i / frames, hertz, i / RATE)) for i in range(frames)]
    body = b'WAVEfmt ' + struct.pack('<IHHIIHH', 16, 1, 1, RATE, RATE * 2, 2, 16) + b'data' + struct.pack('<I', len(data) * 2) + struct.pack('<%dh' % len(data), *data)
    path.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(['oggenc', '-Q', '-q', '3', '-s', '1', '-o', path, '-'], input=b'RIFF' + struct.pack('<I', len(body)) + body, check=True)


# in the program WILDARMS.EXE, where the Heal Berry stands in the table of items: how much HP it gives back, and its price
HP, PRICE = 0x2DB4, 0x2DC6


def ips(path, *changes):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(b'PATCH' + b''.join(struct.pack('>I', at)[1:] + struct.pack('>H', 2) + struct.pack('<H', value) for at, value in changes) + b'EOF')


def main():
    folder = Path(sys.argv[1] if len(sys.argv) > 1 else 'port/mods')
    music = folder / 'example-music/music'
    write(music / 'bells.ogg', CHORDS, 440, 0.25, bell)
    write(music / 'organ.ogg', CHORDS[:1] + CHORDS, 220, 0.4, organ)
    write(music / 'drums.ogg', MARCH, 110, 0.2, drum)
    ips(folder / 'example-choices/one gella/WILDARMS.EXE.ips', (PRICE, 1))
    ips(folder / 'example-choices/hundred gella/WILDARMS.EXE.ips', (PRICE, 100))
    ips(folder / 'example-choices/stronger/WILDARMS.EXE.ips', (HP, 400))


if __name__ == '__main__':
    main()
