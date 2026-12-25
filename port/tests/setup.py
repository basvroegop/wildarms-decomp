#!/usr/bin/env python3
"""setup.py -- the tests of Setup's downloads (port/README.md, "Setup"), and the checksums that they have in them

    port/tests/setup.py pictures            writes port/setup/pictures.txt anew, with the 32-bit program: after a change of what the game shows
    port/tests/setup.py contents            looks through build/port/setup/*.zip and *.tar.gz: nothing of the game, of Sony, of asm/ or of this machine
    port/tests/setup.py build SYSTEM DISC   for linux, in a bare container: builds the game out of the folder build/port/setup/linux, says what it takes, and goes on
                                            with what can go wrong: a folder that cannot be written, a full disk, a stop, a second Setup, an older game

port/pk runs the first two (the second in the image wildarms-setup); for the third port/tests/setup.sh makes the container. On Windows and on a Mac the program is
started by hand; port/README.md says how.
"""
import hashlib
import io
import os
import re
import subprocess
import sys
import tarfile
import zipfile
from pathlib import Path

KEY = os.environ.get('PROGRAM', 'build/port/wildarms')
PICTURES = Path('port/setup/pictures.txt')
# (options, frames, every how many a picture is in the file). Together 300 pictures. The first has the logos, the film and the title, so the programs of the disc
# before the game; the second a new game, with somebody who walks about and
# gets into a battle.
RUNS = (
    (['--intro', '--frames=3700'], 150),
    (['--skip-intro', '--play=port/setup/trial.play,who=1,seed=2,frames=9000', '--frames=12000'], 150),
)


def said(options):
    result = subprocess.run([KEY, '--headless', '--fast', '--card1=none', '--card2=none', '--settings=none', '--no-mods', '--log=dots'] + options,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True).stdout.decode(errors='replace')
    return re.findall(r'^.*?(frame \d+: picture \d+ x \d+, [0-9a-f]{8})$', result, re.M)


def pictures():
    text = ['# Written by port/tests/setup.py: checksums of pictures that the game shows, for Setup to compare (port/setup/trial.c)']
    for options, wanted in RUNS:
        lines = said(options)
        assert lines == said(options), 'two runs are not the same'
        # those that differ from the one before say most: they come first, spread over the whole run
        new = [line for before, line in zip([''] + lines, lines) if line.split(', ')[-1] != before.split(', ')[-1]]
        assert len(new) >= wanted, '%s: only %d pictures' % (options, len(new))
        chosen = [new[i * (len(new) - 1) // (wanted - 1)] for i in range(wanted)]
        text += ['\t'.join(['play'] + options)] + chosen
        print('%s: %d pictures, %d differ from the one before; %d taken, %s to %s' % (options, len(lines), len(new), wanted, chosen[0], chosen[-1]))
    PICTURES.write_text('\n'.join(text) + '\n')


if __name__ == '__main__':
    os.chdir(Path(__file__).resolve().parents[2])
    if len(sys.argv) < 2 or sys.argv[1] not in ('pictures', 'contents', 'build'):
        sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
