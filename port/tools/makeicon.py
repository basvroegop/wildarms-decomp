#!/usr/bin/env python3
"""makeicon.py -- draws the program's icon: port/tools/makeicon.py port/sys/windows/wildarms.ico [PNG of the largest one]

Our own drawing, nothing of the game's: a signpost at a crossing, two table mountains and the evening sun. Drawn at each size anew, as shapes, with 6 x 6 dots for
each dot of the icon.
"""
import struct
import sys
import zlib

SIZES = 16, 20, 24, 32, 40, 48, 64, 128, 256
FINE = 6


def mix(a, b, t):
    return tuple(x + (y - x) * t for x, y in zip(a, b))


def inside(x, y, points):
    odd = False
    for (ax, ay), (bx, by) in zip(points, points[1:] + points[:1]):
        if (ay > y) != (by > y) and x < ax + (y - ay) * (bx - ax) / (by - ay):
            odd = not odd
    return odd


FAR = [(0, .66), (.05, .66), (.09, .47), (.30, .47), (.35, .66), (1, .66), (1, 1), (0, 1)]
NEAR = [(0, .76), (.60, .76), (.66, .54), (.92, .54), (.97, .70), (1, .70), (1, 1), (0, 1)]
POST = [(.44, .20), (.50, .14), (.56, .20), (.56, 1), (.44, 1)]
RIGHT = [(.36, .27), (.78, .27), (.87, .345), (.78, .42), (.36, .42)]
LEFT = [(.64, .47), (.22, .47), (.13, .545), (.22, .62), (.64, .62)]


def colour(x, y):
    """of a place in the picture, 0 to 1 across and down; None: nothing is there"""
    corner = .17
    dx, dy = max(corner - x, x - 1 + corner, 0), max(corner - y, y - 1 + corner, 0)
    if dx * dx + dy * dy > corner * corner:
        return None
    if inside(x, y, RIGHT) or inside(x, y, LEFT):
        return (246, 226, 184)
    if inside(x, y, POST):
        return (214, 184, 134)
    if inside(x, y, NEAR):
        return (74, 30, 38)
    if inside(x, y, FAR):
        return (142, 56, 46)
    if (x - .60) ** 2 + (y - .56) ** 2 < .23 ** 2:
        return (255, 214, 110)
    return mix((38, 42, 92), (240, 126, 62), min(max((y - .05) / .6, 0), 1))


def draw(size):
    """the rows of dots, four numbers each: red, green, blue, how much"""
    rows = []
    for j in range(size):
        row = []
        for i in range(size):
            found = [colour((i + (a + .5) / FINE) / size, (j + (b + .5) / FINE) / size) for a in range(FINE) for b in range(FINE)]
            there = [c for c in found if c]
            row.append(tuple(round(sum(c[n] for c in there) / len(there)) for n in range(3)) + (round(255 * len(there) / len(found)),) if there else (0, 0, 0, 0))
        rows.append(row)
    return rows


def png(rows):
    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    data = b''.join(b'\0' + bytes(n for dot in row for n in dot) for row in rows)
    return b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', len(rows[0]), len(rows), 8, 6, 0, 0, 0)) + chunk(b'IDAT', zlib.compress(data, 9)) + chunk(b'IEND', b'')


def bitmap(rows):
    """as an icon has it: upside down, blue first, and behind it a mask of one bit a dot that nobody needs any more"""
    size = len(rows)
    head = struct.pack('<IiiHHIIiiII', 40, size, size * 2, 1, 32, 0, 0, 0, 0, 0, 0)
    dots = b''.join(bytes((b, g, r, a)) for row in reversed(rows) for r, g, b, a in row)
    return head + dots + bytes((size + 31) // 32 * 4 * size)


pictures = {size: draw(size) for size in SIZES}
images = [png(rows) if size >= 128 else bitmap(rows) for size, rows in pictures.items()]
at = 6 + 16 * len(images)
with open(sys.argv[1], 'wb') as out:
    out.write(struct.pack('<HHH', 0, 1, len(images)))
    for size, image in zip(SIZES, images):
        out.write(struct.pack('<BBBBHHII', size % 256, size % 256, 0, 0, 1, 32, len(image), at))
        at += len(image)
    out.write(b''.join(images))
if len(sys.argv) > 2:
    open(sys.argv[2], 'wb').write(png(pictures[256]))
