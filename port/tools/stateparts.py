#!/usr/bin/env python3
"""stateparts.py -- whether states that players have kept can still be taken up: port/Makefile runs it when the program is linked

    wildarms --state-parts | stateparts.py port/stateparts.txt [--add]

The list has every part that a save state has ever had, with its version and its size. A part of the program that is not in it is an error. What to
do is said with it; --add (make -C port state-parts) then writes it into the list. Nothing ever leaves the list.
"""
import sys
from pathlib import Path


def main():
    path, add = Path(sys.argv[1]), '--add' in sys.argv
    head, listed = [], set()
    for line in path.read_text().splitlines():
        if line and not line.startswith('#'):
            name, version, size = line.rsplit(' ', 2)
            listed.add((name, int(version), int(size)))
        else:
            head.append(line)
    parts = set()
    for line in sys.stdin:
        name, version, size = line.rsplit(' ', 2)
        parts.add((name, int(version), int(size)))
    new = parts - listed
    names = {name for name, _, _ in listed}
    bad = [part for part in sorted(new) if any(part[:2] == old[:2] for old in listed)]
    for name, version, size in bad:
        was = next(old[2] for old in listed if old[:2] == (name, version))
        print('%s has %d bytes in a save state, and version %d of it had %d. Give it version %d (port/include/state.h), and turn the old one into '
              'the new one in olderParts (port/sys/state.c)' % (name, size, version, was, version + 1))
    if add and not bad:
        path.write_text('\n'.join(head + ['%s %d %d' % part for part in sorted(listed | new)]) + '\n')
        return 0
    for part in sorted(new - set(bad)):
        print('%s is not in %s: %s. Then make -C port state-parts' % (part[0], path,
              'version %d has to be made from the old one in olderParts (port/sys/state.c)' % part[1] if part[0] in names else
              'a new part of a save state. A state without it lets it begin as at the start of the program: see that this is right'))
    return bool(new)


if __name__ == '__main__':
    sys.exit(main())
