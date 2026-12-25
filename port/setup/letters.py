#!/usr/bin/env python3
"""letters.py UNIFONT.hex.gz LETTERS.xz -- the letters that Setup's own font does not have, for draw.c: the dots of GNU Unifont, 16 high and 8 or 16 wide

What is in the file: 65536 bytes, for every letter 0 (there is none), 1 or 2, how many bytes one of its 16 lines has; then the lines of all that there are.
"""
import gzip
import lzma
import sys

dots = {}
with gzip.open(sys.argv[1], 'rt') as file:
    for line in file:
        code, digits = line.strip().split(':')
        if int(code, 16) < 0x10000:
            dots[int(code, 16)] = bytes.fromhex(digits)
assert len(dots) > 50000 and all(len(lines) in (16, 32) for lines in dots.values())
data = bytes(len(dots.get(code, b'')) // 16 for code in range(0x10000)) + b''.join(dots[code] for code in sorted(dots))
with open(sys.argv[2], 'wb') as file:
    file.write(lzma.compress(data, check=lzma.CHECK_CRC32, preset=9 | lzma.PRESET_EXTREME))
