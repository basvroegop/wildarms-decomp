#!/usr/bin/env python3
"""achieve.py -- RetroAchievements (port/sys/achieve.c) against a server of our own on this machine (achieve_server.py)"""
import os
import re
import shutil
import ssl
import subprocess
import sys
import time
from collections import deque
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import deck                                         # noqa: E402
from deck import CARD, PROGRAM                      # noqa: E402
from achieve_server import NAME, PASSWORD, TOKEN, Server        # noqa: E402

OUT = Path('build/port/achieve')
PLAYS = 'port/tests/achieve/'
POOL = ThreadPoolExecutor(8)

# the drawn keyboard, as port/sys/typing.c has it
PAGES = [['1234567890-_', 'qwertyuiop.@', "asdfghjkl'!?", 'zxcvbnm,:/+='],
         ['1234567890-_', 'QWERTYUIOP.@', "ASDFGHJKL'!?", 'ZXCVBNM,:/+='],
         ['!"#$%&\'()*+,', '-./:;<=>?@[\\', ']^_`{|}~    ', '            ']]


def key_at(page, column, row):
    return ('page', 'space', 'erase', 'done')[column // 3] if row == 4 else PAGES[page][row][column].strip()


def pressed(at, button):
    page, column, row = at
    across, down = {'left': (-1, 0), 'right': (1, 0), 'up': (0, -1), 'down': (0, 1)}[button]
    if row == 4 and across:
        return page, (column // 3 + across) % 4 * 3 + 1, row
    while True:
        column, row = (column + across) % 12, (row + down) % 5
        if row == 4 or key_at(page, column, row):
            return page, column, row


def typing(text):
    """the presses that write a text on the drawn keyboard and pick its last key"""
    at, presses = (0, 0, 0), []
    for want in [{' ': 'space'}.get(letter, letter) for letter in text] + ['done']:
        while want not in ('space', 'done') and not any(want in row for row in PAGES[at[0]]):
            at = (at[0] + 1) % 3, at[1], at[2]
            while at[2] < 4 and not key_at(*at):
                at = at[0], at[1], at[2] - 1 if at[2] else 4
            presses.append('r1')
        row, seen = deque([(at, [])]), {at}
        while key_at(*row[0][0]) != want:
            here, way = row.popleft()
            for button in ('left', 'right', 'up', 'down'):
                to = pressed(here, button)
                if to not in seen:
                    seen.add(to)
                    row.append((to, way + [button]))
        at = row[0][0]
        presses += row[0][1] + ['cross']
    return presses


def write_typing(title, name=NAME, password=PASSWORD):
    """a script that logs in, from the row "Log in" on"""
    lines = ['press cross', 'wait 2']
    for i, text in enumerate((name, password)):
        lines += ['press %s 2' % button for button in typing(text)[:-1]]
        lines += ['if shots == 1', '    shot $name-typing%d.png' % i, 'end', 'press %s 2' % typing(text)[-1], 'wait 2']
    path = OUT / (title + '.typing.play')
    path.write_text('\n'.join(lines) + '\n')
    return path


def run(title, play, server=None, *options, env=None, limit=60, settings=None, slot=2, **values):
    """a run without a window, by the fast clock; gives its log"""
    here = OUT / title
    notes = OUT / (title + '.curl')
    if notes.exists():
        notes.unlink()
    card = OUT / (title + '.mcd')
    shutil.copy(CARD, card)
    values = dict(dict(slot=slot, name=here, shots=0), **values)
    script = OUT / (title + '.play')
    script.write_text(Path(PLAYS + play + '.play').read_text().replace('include typing.play', 'include %s.typing.play' % here))
    command = ['timeout', str(limit), PROGRAM, '--headless', '--fast', '--skip-intro', '--log=sys,pad', '--card1=%s' % card, '--card2=none',
               '--play=%s,%s' % (script, ','.join('%s=%s' % pair for pair in values.items()))]
    command += ['--achievements-server=' + server.url] if server else []
    command += ['--settings=%s' % settings] if settings else []
    env = dict(os.environ, PATH=os.path.abspath(PLAYS) + ':' + os.environ['PATH'], CURL_NOTES=str(notes.resolve()), **(env or {}))
    done = subprocess.run(command + list(options), stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


def fresh(title):
    folder = OUT / (title + '.folder')
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    return folder / 'settings.txt'


SHAPES = {'1x': (), '3x': ('--aspect=16:10', '--resolution=3', '--small-map=upperright', '--fill-strips'),
          'left': ('--small-map=upperleft', '--resolution=2'), 'wide': ('--aspect=16:9', '--small-map=upperright')}


def log_in(settings, key=TOKEN):
    """as if somebody had logged in before"""
    (settings.parent / 'achievements.txt').write_text('name %s\nkey %s\n' % (NAME, key))


def scenes():
    def one(shape):
        title = 'scenes-' + shape
        settings = fresh(title)
        log_in(settings)
        run(title, 'scenes', Server(), '--achievements', *SHAPES[shape], settings=settings, slot=12)
    list(POOL.map(one, SHAPES))


def look():
    server = Server()
    settings = fresh('look')
    write_typing('look')
    print(run('look', 'login', server, '--achievements', settings=settings, shots=1)[-3000:])
    for asked in server.asked:
        print({k: v for k, v in asked.items() if k not in ('t', 'p')})


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    globals()[sys.argv[1]]()
