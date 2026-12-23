#!/usr/bin/env python3
"""cover.py -- which functions and lines of the game have run (with the port's option --cover, port/sys/cover.c)

    cover.py places PROGRAM PLACES          the start of every function of the game and of every line in it
    cover.py report PROGRAM HITS... [-m PATTERN] [-l]
                                            the runs added up: per module and unit the functions and lines that ran, then
                                            each function that never did. -m: only units whose path matches; -l: also the
                                            lines that never ran in the functions that did

A place is an address, so PLACES and HITS belong to one build of the program.
"""
import argparse
import bisect
import pathlib
import re
import subprocess
import sys


def output(*command):
    return subprocess.run(command, stdout=subprocess.PIPE, text=True, check=True).stdout


def functions(program):
    """the program's functions, in the order of their addresses: (address, end, name)"""
    found = {}
    for line in output('nm', '-S', program).splitlines():
        fields = line.split()
        if len(fields) == 4 and fields[2] in 'tT':
            found[int(fields[0], 16)] = (int(fields[0], 16) + int(fields[1], 16), fields[3])
    return [(address, end, name) for address, (end, name) in sorted(found.items())]


def game_lines(program):
    """every (address, unit, line) of the game's own sources"""
    paths = {path.name: str(path) for path in pathlib.Path('src').glob('*/*.c')}     # the table has some names only
    unit = None
    result = []
    for text in output('objdump', '--dwarf=decodedline', program).splitlines():
        header = re.match(r'(?:CU: )?(\S+\.[ch]):$', text)
        if header:
            unit = re.sub(r'^(\./|/work/)', '', header.group(1))
            unit = paths.get(unit, unit)
            continue
        row = re.match(r'\S+\s+(\d+)\s+0x([0-9a-f]+)', text)
        if row and unit and unit.startswith('src/'):
            address = int(row.group(2), 16)
            if address >= 0x400000:                 # else the linker left the function out
                result.append((address, unit, int(row.group(1))))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('what', choices=['places', 'report'])
    parser.add_argument('program')
    parser.add_argument('files', nargs='+')
    parser.add_argument('-m', dest='pattern', default='')
    parser.add_argument('-l', dest='lines', action='store_true')
    args = parser.parse_args()

    lines = game_lines(args.program)
    known = functions(args.program)
    starts = [f[0] for f in known]

    def function_at(address):
        i = bisect.bisect_right(starts, address) - 1
        return known[i] if i >= 0 and address < known[i][1] else None

    rows = [(address, unit, line, function_at(address)) for address, unit, line in lines]
    rows = [row for row in rows if row[3]]
    if args.what == 'places':
        with open(args.files[0], 'w') as file:
            for address in sorted({row[0] for row in rows} | {row[3][0] for row in rows}):
                print('%x' % address, file=file)
        return

    hits = set()
    for path in args.files:
        with open(path) as file:
            hits.update(int(line, 16) for line in file)
    units = {}
    for address, unit, line, function in rows:
        if re.search(args.pattern, unit):
            ran = units.setdefault(unit, {}).setdefault(function, {})
            ran[line] = ran.get(line, False) or address in hits
    never, parts = [], []
    total = [0, 0, 0, 0]
    for unit, found in sorted(units.items()):
        count = [0, 0, 0, 0]
        for function, ran in sorted(found.items()):
            entered = function[0] in hits
            count[0] += entered
            count[1] += 1
            count[2] += sum(ran.values())
            count[3] += len(ran)
            if not entered:
                never.append((unit, function[2]))
            elif not all(ran.values()):
                parts.append((unit, function[2], sorted(line for line in ran if not ran[line])))
        total = [a + b for a, b in zip(total, count)]
        print('%-44s %4d of %4d functions, %5d of %5d lines' % (unit, *count))
    print('%-44s %4d of %4d functions, %5d of %5d lines' % ('all', *total))
    print('\nnever ran:')
    for unit, name in never:
        print('    %-44s %s' % (unit, name))
    if args.lines:
        print('\nlines that never ran:')
        for unit, name, missing in parts:
            print('    %s %s: %s' % (unit, name, ' '.join(map(str, missing))))


if __name__ == '__main__':
    sys.exit(main())
