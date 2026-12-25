"""patches.py -- makes mods for the tests of the port: patches in every format it reads, from the player's own disc

A change is a pair: a place and the bytes that come there. The places are those of the raw disc image, or of one file. Nothing here is taken from
a real mod; what is made goes to build/port/mods/ and never into git, for a patch has bytes of the game.
"""
import mmap
import struct
import zlib
from pathlib import Path

RAW, HEAD, DATA = 2352, 24, 2048
BLOCK_AT, BLOCK = 0x9320, 1024                      # the part of the image that PPF looks at
TABLE = []
for value in range(256):
    for _ in range(8):
        value = value >> 1 ^ (0xD8018001 if value & 1 else 0)
    TABLE.append(value)


def check_sum(data):
    value = 0
    for byte in data:
        value = value >> 8 ^ TABLE[(value ^ byte) & 255]
    return struct.pack('<I', value)


class Disc:
    def __init__(self, path='disc/Wild Arms (USA).bin'):
        self.path = Path(path)
        self.file = open(path, 'rb')
        self.raw = mmap.mmap(self.file.fileno(), 0, access=mmap.ACCESS_READ)
        self.files = {}
        root = self.sector(16)[156:]
        self._look(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')

    def _look(self, sector, size, path):
        data = b''.join(self.sector(sector + i) for i in range(size // DATA))
        at = 0
        while at < len(data):
            if not data[at]:
                at = (at // DATA + 1) * DATA
                continue
            length, name = data[at], data[at + 33:at + 33 + data[at + 32]]
            place, bytes_ = struct.unpack_from('<I', data, at + 2)[0], struct.unpack_from('<I', data, at + 10)[0]
            if len(name) > 1 or name[0] > 1:
                name = name.decode().split(';')[0]
                if data[at + 25] & 2:
                    self._look(place, bytes_, path + name + '/')
                else:
                    self.files[path + name] = place, bytes_
            at += length

    def sector(self, number):
        return self.raw[number * RAW + HEAD:number * RAW + HEAD + DATA]

    def read(self, name, at=0, size=None):
        sector, whole = self.files[name]
        size = whole - at if size is None else size
        first, last = at // DATA, (at + size + DATA - 1) // DATA
        return b''.join(self.sector(sector + i) for i in range(first, last))[at % DATA:at % DATA + size]

    def raw_changes(self, name, changes, sums=True):
        """from changes in a file to changes in the image, with new check bytes for every sector, as tools write them"""
        sector, _ = self.files[name]
        found, touched = [], {}
        for at, data in changes:
            while data:
                here = data[:DATA - at % DATA]
                number = sector + at // DATA
                found.append((number * RAW + HEAD + at % DATA, here))
                touched.setdefault(number, bytearray(self.raw[number * RAW:(number + 1) * RAW]))[
                    HEAD + at % DATA:HEAD + at % DATA + len(here)] = here
                at, data = at + len(here), data[len(here):]
        for number, raw in touched.items() if sums else ():
            found.append((number * RAW + HEAD + DATA, check_sum(raw[16:HEAD + DATA]) + b'\x5A' * 276))
        return sorted(found)


def split(changes, most):
    for at, data in changes:
        for i in range(0, len(data), most):
            yield at + i, data[i:i + most]


# ===== PPF =====

def ppf1(changes, about='made by a test'):
    return b'PPF10\0' + about.encode().ljust(50) + b''.join(struct.pack('<IB', at, len(d)) + d for at, d in split(changes, 255))


def ppf2(changes, disc, about='made by a test', size=None, block=None, text=''):
    block = disc.raw[BLOCK_AT:BLOCK_AT + BLOCK] if block is None else block
    text = b'@BEGIN_FILE_ID.DIZ' + text.encode() + b'@END_FILE_ID.DIZ' + struct.pack('<I', len(text)) if text else b''
    return (b'PPF20\1' + about.encode().ljust(50) + struct.pack('<I', len(disc.raw) if size is None else size) + block
            + b''.join(struct.pack('<IB', at, len(d)) + d for at, d in split(changes, 255)) + text)


def ppf3(changes, disc, about='made by a test', block=True, undo=True, text=''):
    """block: whether it looks at the disc, or the bytes it wants there; undo: the bytes that were there, or a function that gives other ones"""
    head = b'PPF30\2' + about.encode().ljust(50) + bytes((0, bool(block), bool(undo), 0))
    if block:
        head += disc.raw[BLOCK_AT:BLOCK_AT + BLOCK] if block is True else block
    body = []
    for at, data in split(changes, 255):
        body.append(struct.pack('<QB', at, len(data)) + data)
        if undo:
            old = disc.raw[at:at + len(data)]
            body.append(undo(old) if callable(undo) else old)
    text = b'@BEGIN_FILE_ID.DIZ' + text.encode() + b'@END_FILE_ID.DIZ' + struct.pack('<H', len(text)) if text else b''
    return head + b''.join(body) + text


# ===== IPS =====

def ips(changes, runs=True, cut=None):
    body = []
    for at, data in split(changes, 0xFFFF):
        if at == 0x454F46:                          # "EOF" would end it
            raise ValueError('a change at that place cannot be in an IPS file')
        if runs and len(data) > 8 and data == data[:1] * len(data):
            body.append(struct.pack('>I', at)[1:] + b'\0\0' + struct.pack('>H', len(data)) + data[:1])
        else:
            body.append(struct.pack('>I', at)[1:] + struct.pack('>H', len(data)) + data)
    return b'PATCH' + b''.join(body) + b'EOF' + (struct.pack('>I', cut)[1:] if cut else b'')


# ===== VCDIFF =====

def number(n):
    out = bytes((n & 127,))
    while n > 127:
        n >>= 7
        out = bytes((n & 127 | 128,)) + out
    return out


def vcdiff(old, changes, size=None, window=1 << 23, app=None, sums=True, wrong_sum=False):
    """without a second packing, and without copies from elsewhere; xdelta3 itself makes the others"""
    size = len(old) if size is None else size
    out = [b'\xD6\xC3\xC4\0', bytes((4,)) + number(len(app)) + app.encode() if app else b'\0']
    todo = sorted(changes)
    for start in range(0, size, window):
        end = min(size, start + window)
        from_, to = min(start, len(old)), min(end, len(old))
        parts, at = [], start
        for place, data in todo:
            place, data = max(place, start), data[max(0, start - place):]
            data = data[:max(0, end - place)]
            if not data or place < at:
                continue
            if place > at:
                parts.append((at, place, None))
            parts.append((place, place + len(data), data))
            at = place + len(data)
        if at < end:
            parts.append((at, end, None))
        adds, codes, places, target = [], [], [], zlib.adler32(b'')
        for a, b, data in parts:
            if data is None:
                codes.append(b'\x13' + number(b - a))           # copy, by the place itself
                places.append(number(a - from_))
                data = old[a:b] if sums else b''
            elif len(data) > 8 and data == data[:1] * len(data):
                codes.append(b'\0' + number(b - a))             # the same byte again and again
                adds.append(data[:1])
            else:
                codes.append(b'\1' + number(b - a))
                adds.append(data)
            target = zlib.adler32(data, target) if sums else 0
        adds, codes, places = b''.join(adds), b''.join(codes), b''.join(places)
        body = number(end - start) + b'\0' + number(len(adds)) + number(len(codes)) + number(len(places))
        body += struct.pack('>I', target ^ wrong_sum) if sums else b''
        body += adds + codes + places
        out.append(bytes(((to > from_) | (4 if sums else 0),)))
        if to > from_:
            out.append(number(to - from_) + number(from_))
        out.append(number(len(body)) + body)
    return b''.join(out)
