#!/usr/bin/env python3
"""mirror.py -- the console's memory stands three times more behind its 2 MB: what the game reads there is what it read before; half a minute

    port/pk port/tests/mirror.py [PROGRAM...]

On the console the 2 MB at 0x80000000 are also at 0x80200000, 0x80400000 and 0x80600000. An animation that goes on when its file has made room for
another takes numbers of the wrong file and may come there (it did, after a Guardian; Btl_StepQuadAnim). Here all animations of a battle are sent
there on purpose, to the right numbers (battle/mirror.play), and every picture has to be the one of the same battle without that. The 32-bit program
says where it helped (port/sys/lowmem.c); in the 64-bit one the memory simply is there (port/wasm/outside/block.c).

Without PROGRAM: both, as far as they have been built. What it writes goes to build/port/mirror/ (never into git).
"""
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests']
import battles                                      # noqa: E402

PROGRAMS = ('build/port/wildarms', 'build/port/wasm/x86-64/wildarms')
ORDERS = {                                          # that show animations of that file
    'item': dict(who=battles.RUDY, kind=battles.ITEM, action=0, force=0),
    'spell': dict(who=battles.CECILIA, kind=battles.SKILL, action=26, force=0),
    'guardian': dict(who=battles.RUDY, kind=battles.GUARDIAN, action=12, force=2)
}
AWAY = (0x200000, 0x400000, 0x600000)
OUT = Path('build/port/mirror')


def pictures(program, order, by):
    card, slot = battles.BEST
    names = dict(ORDERS[order], slot=slot, encounter=1, seed=7, by=by)
    done = subprocess.run(['timeout', '100', program, '--skip-intro', '--headless', '--fast', '--no-sound', '--card1=%s' % (battles.CARDS / (card + '.mcd')),
                           '--card2=none', '--settings=none', '--no-mods', '--log=dots', '--play=port/tests/battle/mirror.play,'
                           + ','.join('%s=%s' % item for item in names.items())], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    (OUT / ('%s_%s_%X.log' % (Path(program).parent.name, order, by))).write_text(log)
    return done.returncode, re.findall(r'frame \d+: picture .*', log), '  Btl_StepQuadAnim + ' in log


def check(job):
    program, order, by = job
    code, seen, said = pictures(program, order, by)
    _, right, _ = pictures(program, order, 0)
    if code:
        return 'FAILS: exit %d' % code
    if len(right) < 100 or seen != right:
        return 'FAILS: %d pictures, %d without, the first other one is %s' % (len(seen), len(right), next((a for a, b in zip(seen, right) if a != b), 'none'))
    if program == PROGRAMS[0] and not said:
        return 'FAILS: nothing was read there'
    return 'ok: %d pictures' % len(seen)


OUT.mkdir(parents=True, exist_ok=True)
jobs = [(program, order, by) for program in sys.argv[1:] or [p for p in PROGRAMS if Path(p).exists()] for order in ORDERS for by in AWAY]
failed = 0
with ThreadPoolExecutor(6) as pool:
    for job, verdict in zip(jobs, pool.map(check, jobs)):
        print('%-36s %-9s 0x%X  %s' % (*job, verdict), flush=True)
        failed += 'FAILS' in verdict
sys.exit(failed > 0)
