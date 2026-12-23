#!/usr/bin/env python3
"""Memory card images: lists their files, checks the format strictly, compares two cards.

    cards.py list IMAGE...          the files, and what the game wrote in a Wild Arms save
    cards.py check IMAGE...         every rule of the format; exit 1 when one is broken
    cards.py compare A B            the files that differ, and where
"""
import struct
import sys

SECTOR, BLOCK, SIZE = 128, 8192, 131072
FIRST, MIDDLE, LAST = 0x51, 0x52, 0x53
FREE = (0xA0, 0xA1, 0xA2, 0xA3)


def read(path):
    data = open(path, 'rb').read()
    if len(data) != SIZE:
        raise SystemExit(f'{path}: {len(data)} bytes, not {SIZE}')
    return data


def checksum(sector):
    total = 0
    for byte in sector[:127]:
        total ^= byte
    return total


def entry(card, number):
    e = card[number * SECTOR:(number + 1) * SECTOR]
    state, size, following = struct.unpack_from('<IIH', e)
    return state, size, following, e[10:31]


def files(card):
    """name -> (blocks, contents), for the files in use"""
    found = {}
    for number in range(1, 16):
        state, size, following, name = entry(card, number)
        if state != FIRST:
            continue
        blocks = [number]
        while following != 0xFFFF and len(blocks) < 16:
            blocks.append(following + 1)
            following = entry(card, following + 1)[2]
        data = b''.join(card[b * BLOCK:(b + 1) * BLOCK] for b in blocks)
        found[name.split(b'\0')[0].decode('ascii', 'replace')] = (blocks, data[:size])
    return found


def faults(path):
    """the rules of the format that a card breaks"""
    card, wrong = read(path), []

    def expect(truth, text):
        if not truth:
            wrong.append(text)

    expect(card[:2] == b'MC', 'sector 0 does not begin with MC')
    for sector in range(36):
        s = card[sector * SECTOR:(sector + 1) * SECTOR]
        expect(checksum(s) == s[127], f'sector {sector}: checksum {s[127]:02X}, not {checksum(s):02X}')
    owner = {}
    for number in range(1, 16):
        state, size, following, name = entry(card, number)
        expect(state in (FIRST, MIDDLE, LAST) + FREE, f'block {number}: state 0x{state:X}')
        if state != FIRST:
            continue
        text = name.split(b'\0')[0]
        expect(size and size % BLOCK == 0, f'block {number}: size 0x{size:X}')
        expect(0 < len(text) <= 20 and all(0x20 <= c < 0x7F for c in text), f'block {number}: name {text!r}')
        chain, at = [number], following
        while at != 0xFFFF and at < 15 and at + 1 not in chain:
            chain.append(at + 1)
            at = entry(card, at + 1)[2]
        expect(at == 0xFFFF, f'block {number}: a broken chain {chain}')
        expect(len(chain) * BLOCK == size, f'block {number}: {len(chain)} blocks for 0x{size:X} bytes')
        for place, block in enumerate(chain):
            expect(block not in owner, f'block {block} belongs to two files')
            owner[block] = number
            want = FIRST if place == 0 else LAST if place == len(chain) - 1 else MIDDLE
            expect(entry(card, block)[0] == want, f'block {block}: state 0x{entry(card, block)[0]:X}, not 0x{want:X}')
        header = card[number * BLOCK:number * BLOCK + 4]
        expect(header[:2] == b'SC', f'block {number}: the file does not begin with SC')
        expect(header[2] in (0x11, 0x12, 0x13), f'block {number}: icon type 0x{header[2]:X}')
        expect(header[3] == len(chain), f'block {number}: its header says {header[3]} blocks')
    names = [entry(card, n)[3].split(b'\0')[0] for n in range(1, 16) if entry(card, n)[0] == FIRST]
    expect(len(names) == len(set(names)), 'two files with one name')
    for number in range(1, 16):
        if entry(card, number)[0] in (MIDDLE, LAST):
            expect(number in owner, f'block {number}: in use by no file')
    return wrong


def check(path):
    wrong = faults(path)
    print(f'{path}: ' + (f'good, {len(files(read(path)))} files' if not wrong else f'{len(wrong)} faults'))
    for text in wrong:
        print('    ' + text)
    return not wrong


def describe(name, data):
    """what the game's save screen shows of a save (include/ut0/ut0.h, saveData_t)"""
    if 'WILDARM' not in name or len(data) != BLOCK:
        return ''
    save = data[0x200:]
    minutes, hours = save[0x222], save[0x223]
    leader = save[0x224:0x236].split(b'\0')[0].decode('latin-1')
    place, party = struct.unpack_from('<h3i', save, 0x236)[0], struct.unpack_from('<3i', save, 0x238)
    levels = struct.unpack_from('<3H', save, 0x244)
    known = [f'{level + 1}' for who, level in zip(party, levels) if who != -1]
    return f'{leader:8} {hours:02}:{minutes:02}  map {place:3}  levels {"/".join(known)}'


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('list', 'check', 'compare'):
        raise SystemExit(__doc__)
    what, paths = sys.argv[1], sys.argv[2:]
    if what == 'list':
        for path in paths:
            print(path)
            for name, (blocks, data) in files(read(path)).items():
                print(f'  {",".join(map(str, blocks)):8} {name:20} {describe(name, data)}')
    elif what == 'check':
        sys.exit(not all([check(path) for path in paths]))
    else:
        a, b = (files(read(path)) for path in paths)
        same = True
        for name in sorted(set(a) | set(b)):
            if name not in a or name not in b:
                print(f'{name}: only on {paths[name in b]}')
                same = False
            elif a[name][1] != b[name][1]:
                places = [i for i, (x, y) in enumerate(zip(a[name][1], b[name][1])) if x != y]
                print(f'{name}: {len(places)} bytes differ, from 0x{places[0]:X} to 0x{places[-1]:X}')
                same = False
        print('the same files' if same else 'not the same')
        sys.exit(not same)


if __name__ == '__main__':
    main()
