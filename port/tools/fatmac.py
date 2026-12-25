#!/usr/bin/env python3
"""fatmac.py -- puts programs for several kinds of Mac together in one, as Apple's lipo does

    fatmac.py TO PROGRAM...

Before them comes a list: of each its processor, where it begins and how long it is.
"""
import struct
import sys

PAGE = 14                                           # each begins at a page of a Mac's: 1 << 14


def main():
    to, *names = sys.argv[1:]
    programs = [open(name, 'rb').read() for name in names]
    head = struct.pack('>II', 0xCAFEBABE, len(programs))
    body = b''
    at = 1 << PAGE
    for program in programs:
        magic, processor, kind = struct.unpack_from('<III', program)
        assert magic == 0xFEEDFACF, 'no 64-bit program for a Mac'
        head += struct.pack('>IIIII', processor, kind, at, len(program), PAGE)
        body += b'\0' * (at - (1 << PAGE) - len(body)) + program
        at = (at + len(program) + (1 << PAGE) - 1) >> PAGE << PAGE
    with open(to, 'wb') as file:
        file.write(head.ljust(1 << PAGE, b'\0') + body)


if __name__ == '__main__':
    main()
