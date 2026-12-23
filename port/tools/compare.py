#!/usr/bin/env python3
"""compare.py -- compares the port with the original, from files both have written

  compare.py pictures OURS.png ORIGINAL.png [OUT.png]
      Counts the dots that differ in the screen's 5 bits a colour. OUT shows ours, the original and the difference.
  compare.py lists OURS.ram ORIGINAL.ram
      Compares the primitives at the same address in two dumps of the 2 MB of memory (--dump, and the original's read
      through a debugger): places, colours, texture places and the link to the next one. Both have to be at the same
      frame of the same scene. That tests the game and the geometry functions without any drawing.
  compare.py sheet OUT.png COLUMNS PICTURE.png...
      Puts many pictures on one sheet, left to right, to look them over at once.

A picture of an emulator is no measure for the last bit: some round texture places down or leave the dithering out."""
import struct
import sys
import zlib
from collections import Counter


def read_png(path):
    data = open(path, 'rb').read()
    at, packed = 8, b''
    while at < len(data):
        size, kind = struct.unpack('>I4s', data[at:at + 8])
        body = data[at + 8:at + 8 + size]
        if kind == b'IHDR':
            width, height, _, colours = struct.unpack('>IIBB', body[:10])
        elif kind == b'IDAT':
            packed += body
        at += size + 12
    step = {2: 3, 6: 4}[colours]
    raw, rows, above = zlib.decompress(packed), [], bytearray(width * step)
    for y in range(height):
        start = y * (width * step + 1)
        line = bytearray(raw[start + 1:start + 1 + width * step])
        for x in range(width * step) if raw[start] else ():
            left = line[x - step] if x >= step else 0
            corner = above[x - step] if x >= step else 0
            guess = left + above[x] - corner
            nearest = min((left, above[x], corner), key=lambda v: abs(guess - v))
            line[x] = line[x] + (0, left, above[x], (left + above[x]) // 2, nearest)[raw[start]] & 255
        above = line
        rows.append([tuple(line[x * step:x * step + 3]) for x in range(width)])
    return rows


def write_png(path, rows):
    def chunk(kind, body):
        return struct.pack('>I', len(body)) + kind + body + struct.pack('>I', zlib.crc32(kind + body))
    raw = b''.join(b'\0' + b''.join(map(bytes, row)) for row in rows)
    head = struct.pack('>IIBBBBB', len(rows[0]), len(rows), 8, 2, 0, 0, 0)
    with open(path, 'wb') as out:
        out.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', head) + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))


def pictures(ours, original, out=None):
    a, b = read_png(ours), read_png(original)
    rows, count, one_step = [], 0, 0
    for p, q in zip(a, b):
        most = [max(abs((c >> 3) - (d >> 3)) for c, d in zip(x, y)) for x, y in zip(p, q)]
        count += sum(m > 0 for m in most)
        one_step += sum(m == 1 for m in most)
        rows.append(p + q + [(min(255, 60 + m * 24), 0, 0) if m else tuple(c // 4 for c in y) for m, y in zip(most, q)])
    print(f'{count} of {len(a) * len(a[0])} dots differ, {one_step} of them by one step')
    if out:
        write_png(out, rows)


def sheet(out, columns, *paths):
    columns, rows = int(columns), []
    for start in range(0, len(paths), columns):
        row = [read_png(path) for path in paths[start:start + columns]]
        width, height = max(len(p[0]) for p in row), max(len(p) for p in row) + 4
        blank = [(255, 0, 255)] * (width + 4)
        for y in range(height):
            rows.append(sum((p[y] + blank[len(p[y]):] if y < len(p) else blank for p in row), []))
    full = max(map(len, rows))
    write_png(out, [row + [(0, 0, 0)] * (full - len(row)) for row in rows])


# the words after the tag for each command, without the semi-transparency bit
LENGTHS = {0x20: 4, 0x24: 7, 0x28: 5, 0x2C: 9, 0x30: 6, 0x34: 9, 0x38: 8, 0x3C: 12, 0x40: 3, 0x50: 4, 0x60: 3, 0x64: 4,
           0x74: 3, 0x7C: 3}


def lists(ours, original):
    a, b = open(ours, 'rb').read(), open(original, 'rb').read()
    same, link, other = Counter(), Counter(), Counter()
    for at in range(0x20000, len(a) - 56, 4):
        code, words = a[at + 7], a[at + 3]
        # the same length and command in both, or it is no primitive
        if LENGTHS.get(code & ~2) != words or b[at + 3] != words or b[at + 7] != code:
            continue
        if a[at + 4:at + 4 + 4 * words] == b[at + 4:at + 4 + 4 * words]:
            same[code] += 1
            link[code] += a[at:at + 3] == b[at:at + 3]
        else:
            other[code] += 1
    print('command  equal  linked equally  different')
    for code in sorted(set(same) | set(other)):
        print(f'0x{code:02X} {same[code]:10} {link[code]:15} {other[code]:10}')


if __name__ == '__main__':
    if len(sys.argv) < 4 or sys.argv[1] not in ('pictures', 'lists', 'sheet'):
        sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
