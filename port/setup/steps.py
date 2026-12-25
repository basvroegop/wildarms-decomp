#!/usr/bin/env python3
"""steps.py -- makes Setup's list of steps out of what note.sh has noted of the makefiles' recipes

    port/setup/steps.py NOTES TREE > steps.txt          (port/setup/setup.mk does it)

TREE is the source as it is in the download. The list (port/setup/steps.c reads it) has one line for each thing, its words apart by tabs:

    longest N               the longest name of a file that comes to be, for systems that have a limit
    variable NAME=VALUE     what every program finds in its environment
    set N FILE...           files that many steps read, named @N below
    step TEXT               a new step; TEXT is for who watches
    reads FILE...           what it needs: of the source, or what other steps write. For these it waits, and for nothing else
    writes FILE...          what is there after it
    run PROGRAM WORD...     a command. A step may have several, one after another
    list FILE WORD...       a file with a word on each line

All paths are from the folder that Setup builds in; PROGRAM has no ".exe". What the recipes say of folders is left out, for Setup makes a folder before something is
written there, and begins with an empty one. Whatever needs a shell is a mistake here: a player's machine may have none.
"""
import os
import re
import shlex
import sys
from pathlib import Path

READY = 'tools/'                                    # what the download has ready made: its steps are left out


def words_of(command):
    lexer = shlex.shlex(command, posix=True, punctuation_chars=True)
    lexer.whitespace_split = True
    lexer.commenters = ''
    return list(lexer)


def recipes(notes):
    """(writes, reads, epoch, commands) of each step, in make's order"""
    found, last = [], None
    lines = Path(notes).read_text().splitlines()
    for at in range(0, len(lines), 4):
        writes, reads, epoch, command = (line.split(' ', 1)[1] for line in lines[at:at + 4])
        if writes != last:
            found.append((writes.split(), reads.split(), epoch, []))
            last = writes
        found[-1][3].append(command)
    return found


def commands_of(texts):
    """[('say' or 'run' or 'list', words)]"""
    for text in texts:
        words = words_of(text)
        while words:
            end = next((at for at, word in enumerate(words) if word in ('&&', ';')), len(words))
            one, words = words[:end], words[end + 1:]
            if one[0] == 'printf' and one[1] == '%s\\n' and one[-2] == '>':
                yield 'list', [one[-1]] + one[2:-2]
                continue
            assert not any(re.fullmatch(r'[;|<>&()]+', word) for word in one) and '$' not in one[0], 'this needs a shell: ' + text
            if one[0] == 'echo':
                yield 'say', one[1:]
            elif one[0] not in ('mkdir', 'rm'):
                assert '/' in one[0], 'which program is "%s"?  %s' % (one[0], text)
                yield 'run', one


def main():
    notes, tree = sys.argv[1], Path(sys.argv[2])
    steps, seen, sets = [], {}, {}
    for writes, reads, epoch, texts in recipes(notes):
        if writes[0].startswith(READY):
            continue
        reads = [name for name in reads if not name.startswith(READY) and not re.search(r'(^|/)(Makefile|[^/]*\.mk)$', name)]
        steps.append((writes, reads, epoch, list(commands_of(texts))))
        rest = tuple(sorted(reads[1:]))
        seen[rest] = seen.get(rest, 0) + 1

    made, everything = set(), set()
    text = []
    for writes, reads, epoch, commands in steps:
        for name in reads:
            assert name in made or (tree / name).is_file(), '%s needs %s, which nothing makes' % (writes[0], name)
        made.update(writes)
        everything.update(writes)
        rest = tuple(sorted(reads[1:]))
        if len(rest) > 20 and seen[rest] > 3:
            if rest not in sets:
                sets[rest] = len(sets) + 1
            reads = [reads[0], '@%d' % sets[rest]]
        says = [' '.join(words) for kind, words in commands if kind == 'say'] or [os.path.basename(writes[0])]
        text.append(['step', says[0]])
        text.append(['reads'] + reads)
        text.append(['writes'] + writes)
        for kind, words in commands:
            if kind != 'say':
                text.append([kind] + words)
                everything.update(word for word in words if word.startswith('build/'))
    head = [['longest', str(max(map(len, everything)))]]
    head += [['variable', 'SOURCE_DATE_EPOCH=' + epoch] for epoch in sorted({step[2] for step in steps})]
    # zig keeps what it builds of its own in there, and all the rest: nothing goes to the player's home
    head += [['variable', name] for name in ('ZIG_GLOBAL_CACHE_DIR=cache', 'ZIG_LOCAL_CACHE_DIR=cache', 'TMPDIR=tmp', 'TMP=tmp', 'TEMP=tmp')]
    head += [['set', str(number)] + list(names) for names, number in sets.items()]
    assert steps and not any('\t' in word or '\n' in word for line in head + text for word in line)
    print('# Written by port/setup/steps.py from the makefiles: what builds the game, step by step')
    for line in head + text:
        print('\t'.join(line))
    print('%d steps, %d commands' % (len(steps), sum(line[0] == 'run' for line in text)), file=sys.stderr)


main()
