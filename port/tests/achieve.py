#!/usr/bin/env python3
"""achieve.py -- RetroAchievements (port/sys/achieve.c) against a server of our own on this machine (achieve_server.py); eight runs at a time

    port/pk port/tests/achieve.py [NAME...]

NAME picks checks by the start of their names; without one, all that the image can do (about a minute). Nothing here ever asks another machine.

    login       on the drawn keyboard, with a wrong password first; what is kept, and for whom; the next start needs no password; a key that the
                server no longer takes; logging out
    earn        a word, a count, a pointer, the scratch pad; not twice, not in the next run either; what the server has already; an
                achievement that looks into the console's system cannot be earned; nothing of a leaderboard is ever sent, and never "hardcore"
    away        no server at the start, and later one; it goes away in the middle: what was earned meanwhile is sent when it is back; it refuses
    nonsense    a page of a hotel, an error, half an answer, none at all, for every question there is: the game goes on, and nothing is lost
    states      a count goes on from where the state had it; a state earns nothing by being taken up, with the part and without
    same        the game's memory and picture at the end are the same with the option, without it, and without a server; off: no curl, no file
    exits       what was earned just before the end arrives
    slow        by the real clock, with answers that take seconds: no picture is late
    secrets     name, password and key are in no log, no command line, no state, no report of a crash
    scenes      the message in four shapes of the picture, in the field and in a battle; look at sheet-message.png
    order       the list: what is earned first, the last at the top
    pages       every page of the menu; look at sheet-menu.png

    curl        (an image with curl) the real one: it asks, and refuses a server without a good certificate
    desk_type   (image wildarms-test, with curl) a real keyboard: typed, taken back, pasted, Enter goes on
    windows     (image wildarms-wine) the program for Windows does the same with its own way to the network

What it writes goes to build/port/achieve/ (never into git).
"""
import os
import re
import shutil
import ssl
import stat
import subprocess
import sys
import time
from collections import deque
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import deck                                         # noqa: E402
from deck import CARD, PROGRAM                # noqa: E402
from achieve_server import ACHIEVEMENTS, NAME, PASSWORD, TOKEN, Server      # noqa: E402

OUT = Path('build/port/achieve')
STAND_IN = os.path.abspath('port/tests/achieve')    # its "curl"
WINDOWS = os.environ.get('WINDOWS', 'build/port/windows/wildarms.exe')      # or build/port/wasm/windows/wildarms.exe, the 64-bit one
POOL = ThreadPoolExecutor(8)
deck.OUT = OUT

# ===== What the scripts are made of (port/sys/play.c) =====

BEGIN = 'include port/tests/load.play\nwait 60\n'
# the first line of the settings menu
ROW = 'press l3+r3\nwait 10\n' + 'press up\nwait 2\n' * 5       # to "RetroAchievements", from the end
PAGE = ROW + 'press cross\nwait 4\n'
LIST = 'press l3+r3\nwait 10\npress cross\nwait 4\n'         # "Achievements", the first row
CLOSE = 'press circle\nwait 4\npress circle\nwait 20\n'
SWITCH = PAGE + 'press right\nwait 4\n' + CLOSE


def gella(count, wait=20):
    return 'poke gameState+0x404:4 = %d\nwait %d\n' % (count, wait)


def shot(name):
    return 'shot $name-%s.png\n' % name


# the drawn keyboard, as port/sys/typing.c has it
PAGES = [['1234567890-_', 'qwertyuiop.@', "asdfghjkl'!?", 'zxcvbnm,:/+='],
         ['1234567890-_', 'QWERTYUIOP.@', "ASDFGHJKL'!?", 'ZXCVBNM,:/+='],
         ['!"#$%&\'()*+,', '-./:;<=>?@[\\', ']^_`{|}~    ', '            ']]


def key_at(page, column, row):
    return ('page', 'space', 'erase', 'done')[column // 3] if row == 4 else PAGES[page][row][column].strip()


def moved(at, button):
    page, column, row = at
    across, down = {'left': (-1, 0), 'right': (1, 0), 'up': (0, -1), 'down': (0, 1)}[button]
    if row == 4 and across:
        return page, (column // 3 + across) % 4 * 3 + 1, row
    while True:
        column, row = (column + across) % 12, (row + down) % 5
        if row == 4 or key_at(page, column, row):
            return page, column, row


def typing(text, picture=None):
    """writes a text on the drawn keyboard and picks its last key"""
    at, presses = (0, 0, 0), []
    for want in [{' ': 'space'}.get(letter, letter) for letter in text] + ['done']:
        while want not in ('space', 'done') and not any(want in row for row in PAGES[at[0]]):
            at = (at[0] + 1) % 3, at[1], at[2]
            while at[2] < 4 and not key_at(*at):
                at = at[0], at[1], at[2] - 1 if at[2] else 4
            presses.append('r1')
        ways, seen = deque([(at, [])]), {at}
        while key_at(*ways[0][0]) != want:
            here, way = ways.popleft()
            for button in ('left', 'right', 'up', 'down'):
                to = moved(here, button)
                if to not in seen:
                    seen.add(to)
                    ways.append((to, way + [button]))
        at = ways[0][0]
        presses += ways[0][1] + ['cross']
    script = ['press %s 2\n' % button for button in presses]
    return ''.join(script[:-1]) + (shot(picture) if picture else '') + script[-1] + 'wait 2\n'


def log_in(name=NAME, password=PASSWORD):
    """on the page, with the cursor on the first row; after a try the name is still there"""
    return 'press down\npress cross\nwait 2\n' + typing(name) + typing(password) + 'wait 10\n'


# ===== Runs =====

def fresh(title, key=TOKEN):
    """a new folder for the settings of a run; key: as if somebody had logged in before"""
    folder = OUT / (title + '.folder')
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    if key:
        (folder / 'achievements.txt').write_text('name %s\nkey %s\n' % (NAME, key))
    return folder / 'settings.txt'


def run(title, script, *options, server=None, settings=None, slot=2, limit=60, on=True, env=None, program=(PROGRAM,), code=0):
    """a run without a window, by the fast clock, in which every answer is waited for; gives its log"""
    play, notes, card = (OUT / (title + end) for end in ('.play', '.curl', '.mcd'))
    notes.unlink(missing_ok=True)
    shutil.copy(CARD, card)
    play.write_text(BEGIN + gella(5) + script + 'stop\n')
    command = ['timeout', str(limit), *program, '--headless', '--fast', '--skip-intro', '--log=sys,pad,card', '--card1=%s' % card, '--card2=none',
               '--play=%s,slot=%d,name=%s' % (play, slot, OUT / title)]
    command += ['--achievements-server=' + server.url] if server else []
    command += ['--achievements'] if on else []
    command += ['--settings=%s' % (settings or fresh(title))]
    env = dict(os.environ, **{'PATH': STAND_IN + ':' + os.environ['PATH'], 'CURL_NOTES': str(notes.resolve()), **(env or {})})
    done = subprocess.run(command + list(options), stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == code, '%s: exit %d %s' % (title, done.returncode, ''.join(re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


def awards(server, well=False):
    return [int(fields['a']) for fields in server.of('awardachievement') if not well or fields['say'] == 'well']


def expect(what, is_so, want=True):
    assert is_so == want, '%s: %r and not %r' % (what, is_so, want)


# ===== The checks =====

def login():
    server, settings = Server(), fresh('login', None)
    key = settings.parent / 'achievements.txt'
    log = run('login', PAGE + log_in(password='wrong') + shot('wrong') + log_in('') + shot('in') + CLOSE + gella(1000), server=server, settings=settings)
    asked = server.of('login2')
    expect('passwords that arrived', [fields.get('p') for fields in asked], ['wrong', PASSWORD])
    expect('times it was refused', log.count('not logged in'), 1)
    expect('earned', awards(server), [101, 107])
    expect('the program says who it is', {fields['agent'] for fields in server.asked}, {'WildArmsPort/1.0.0 (Linux) rcheevos/12.5'})
    expect('for the player only', stat.S_IMODE(key.stat().st_mode), 0o600)
    text = key.read_text()
    assert NAME in text and TOKEN in text and PASSWORD not in text, 'the file has something else'

    run('login-again', 'wait 1\n', server=server, settings=settings)
    expect('the next start sends', [sorted(fields.keys() & {'p', 't'}) for fields in server.of('login2')[2:]], [['t']])
    server.say = 'token'
    log = run('login-old', PAGE + shot('page'), server=server, settings=settings)
    assert 'not logged in (-34)' in log or 'not logged in (-35)' in log, 'an old key is still good'
    assert not key.exists(), 'a key that is no longer good is still there'

    server.say = 'well'
    settings = fresh('login-out')
    count = len(server.asked)
    log = run('login-out', PAGE + 'press down\npress cross\nwait 2\n' + shot('sure') + 'press cross\nwait 4\n' + shot('out') + CLOSE
              + gella(4) + gella(1000), server=server, settings=settings)
    assert 'logged out' in log and not (settings.parent / 'achievements.txt').exists(), 'still logged in'
    expect('questions after logging out', [fields['r'] for fields in server.asked[count:]], ['login2', 'achievementsets', 'startsession'])


def earn():
    server = Server()
    script = (gella(1000, 60) + gella(4) + gella(1000) + gella(2000, 20) + gella(4) + gella(2000, 100) + gella(3000)
              + gella(3500) + gella(4000, 60))
    log = run('earn', script, server=server)
    expect('earned', awards(server), [101, 107, 102, 103, 104, 106])
    assert '1 cannot be earned here' in log, 'the one about the kernel can'
    expect('hardcore', {fields.get('h') for fields in server.asked if 'h' in fields}, {'0'})
    expect('other questions', {fields['r'] for fields in server.asked} - {'login2', 'achievementsets', 'startsession', 'awardachievement', 'ping'}, set())
    log = run('earn-again', script, server=server)
    expect('earned again', len(awards(server)), 6)
    assert '6 of %d are earned' % len(ACHIEVEMENTS) in log, 'they are not there the next time'

    server = Server()
    server.warning = True                           # what the real one does until it knows this program
    run('earn-warning', 'wait 260\n' + shot('warning'), server=server)
    expect('a warning is no achievement', awards(server), [])


def away():
    server = Server()
    server.plan = ['away'] * 3
    log = run('away-start', 'wait 3000\n' + gella(1000), server=server)
    expect('tries', log.count('asked again in'), 3)
    expect('earned', awards(server), [101, 107])

    server = Server()
    server.plan = ['well'] * 3 + ['away'] * 9
    log = run('away-middle', gella(1000, 100) + shot('gone') + PAGE + shot('page') + CLOSE + 'wait 9000\n' + shot('back'), server=server)
    assert 'no connection' in log and 'connected again' in log, 'the player is not told'
    expect('arrived', sorted(awards(server, well=True)), [101, 107])
    late = [int(fields.get('o', 0)) for fields in server.of('awardachievement') if fields['say'] == 'well']
    assert min(late) >= 1, 'the server is not told that they are late: %s' % late

    server = Server()
    log = run('away-never', gella(1000, 600), '--achievements-server=http://127.0.0.1:9')
    assert 'asked again' in log and 'logged in' not in log.replace('not logged in', ''), 'who answered?'

    server = Server()
    server.plan = ['well'] * 3 + ['no'] * 2
    log = run('away-no', gella(1000, 600), server=server)
    expect('a no is a no', awards(server), [101, 107])
    expect('the player is told', log.count('does not accept'), 2)

    server = Server()
    server.say = 'nogame'
    log = run('away-nogame', PAGE + shot('page') + CLOSE + gella(1000, 600), server=server)
    assert 'does not know this disc' in log, 'it does'
    expect('asked once', len(server.of('achievementsets')), 1)


def nonsense():
    def one(kind, at):
        server = Server()
        server.plan = ['well'] * at + [kind] * 2
        log = run('nonsense-%s-%d' % (kind, at), 'wait 2000\n' + gella(1000, 3000), server=server)
        expect('%s at question %d: arrived' % (kind, at), sorted(set(awards(server, well=True))), [101, 107])
        return log
    list(POOL.map(lambda a: one(*a), [(kind, at) for kind in ('html', 'hotel', 'cut', 'empty', 'other') for at in range(4)]))


def states():
    server = Server()
    # 60 are needed: 20 before the state and 30 after it; from the state on 30 more are not enough, and then 20 are
    log = run('states-count', gella(2000, 20) + 'state keep 0\nwait 30\nstate take 0\nwait 30\nsay not yet\nwait 20\n', server=server)
    expect('a count that goes on', awards(server), [102])
    assert log.index('not yet') < log.index('102 is earned'), 'the count is that of before the state was taken up'

    server = Server()
    run('states-earned', gella(1000) + 'state keep 0\nwait 10\n' + gella(4) + 'state take 0\nwait 60\n', server=server)
    expect('once only', awards(server), [101, 107])

    # a state of a time with 1000 Gella, kept without the part: 107 needs only that
    server = Server()
    log = run('states-without', SWITCH + gella(1000) + 'state keep 0\nwait 10\n' + gella(4) + SWITCH + 'state take 0\nwait 100\n' + gella(4)
              + 'state take 0\nwait 100\nsay nothing so far\n' + gella(4) + gella(1000), server=server)
    assert 'they begin anew' in log, 'there was a part'
    expect('earned by playing', awards(server), [101, 107])
    assert log.index('nothing so far') < log.index('107 is earned', log.index('begin anew')), 'the state has earned something'


def same():
    server, slow = Server(), Server()
    script = 'random 7\nexplore 900 3\nwait 400\ndump $name.ram\nshot-vram $name-end.png\n'
    runs = {'off': dict(on=False), 'on': dict(server=server), 'nobody': dict(settings=fresh('same-nobody', None)),
            'away': dict(server=slow)}
    slow.say = 'away'
    list(POOL.map(lambda item: run('same-' + item[0], script, **item[1]), runs.items()))
    first = [(OUT / ('same-off' + end)).read_bytes() for end in ('.ram', '-end.png')]
    for name in runs:
        expect('memory and picture, ' + name, [(OUT / ('same-%s%s' % (name, end))).read_bytes() for end in ('.ram', '-end.png')] == first)
    assert server.of('startsession'), 'nobody was logged in'
    assert not (OUT / 'same-off.curl').exists() and not (OUT / 'same-nobody.curl').exists(), 'the network has been asked for nothing'
    settings = fresh('same-files', None)
    run('same-files', 'wait 100\n', on=False, settings=settings)
    expect('files of a run without it', [path.name for path in settings.parent.iterdir()], [])


def real_time(title, script, server, *options, env=None, key=TOKEN, **more):
    play = OUT / (title + '.play')
    play.write_text(BEGIN + gella(5) + script)
    path = ':'.join(([] if shutil.which('curl') else [STAND_IN]) + [os.environ['PATH']])
    return deck.Game(title, '--achievements', '--achievements-server=' + server.url, '--settings=%s' % fresh(title, key), play='%s,slot=2' % play,
                     card=deck.copy_card(title), env=dict(PATH=path, CURL_NOTES=str((OUT / (title + '.curl')).resolve()), **(env or {})), **more)


def exits():
    server = Server()
    server.slow = 0.5
    game = real_time('exits', 'wait 200\n' + gella(1000, 100000), server)
    game.wait('107 is earned', limit=40)
    took, log = game.end()
    expect('arrived', awards(server), [101, 107])
    assert 0.3 < took < 3.2, 'it took %.1f s' % took


def slow():
    server = Server()
    server.slow = 3
    game = real_time('slow', 'wait 900\n' + gella(1000, 60) + gella(2000, 60) + gella(3000, 900) + 'say done\nwait 100000\n', server, hz=60)
    try:
        game.wait('done', limit=90)
    finally:
        took, log = game.end()
    shown, uneven, skipped = map(int, re.search(r'pictures: (\d+) shown, (\d+) of them at an uneven pace; (\d+) skipped', log).groups())
    most = int(re.search(r'looked \d+ times, (\d+) us at most', log)[1])
    print('  %d pictures, %d uneven, %d skipped; %d us at most for the achievements' % (shown, uneven, skipped, most))
    assert shown > 1000 and uneven <= 3 + shown // 100 and most < 6000, 'late pictures'
    assert len(awards(server)) >= 3, 'nothing was earned'


def secrets():
    server, settings = Server(), fresh('secrets', None)
    folder = OUT / 'secrets.states'
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    # logs in, keeps a state in a file, and then crashes
    state = 'press l3+r3\nwait 10\npress down\npress cross\nwait 4\npress cross\nwait 4\n' + CLOSE
    log = run('secrets', PAGE + log_in() + CLOSE + gella(1000) + state + 'say kept\n', '--log=all', '--states=%s' % folder, server=server, settings=settings)
    assert list(folder.iterdir()), 'no state was kept'
    with open(OUT / 'secrets-crash.log', 'wb') as to:
        program = subprocess.Popen([PROGRAM, '--headless', '--skip-intro', '--achievements', '--achievements-server=' + server.url,
                                    '--settings=%s' % settings, '--card1=none', '--card2=none'], stdout=to, stderr=to,
                                   env=dict(os.environ, PATH=STAND_IN + ':' + os.environ['PATH'], CURL_NOTES=str((OUT / 'secrets-crash.curl').resolve())))
        time.sleep(3)
        program.send_signal(8)
        program.wait(10)
    report = (OUT / 'secrets-crash.log').read_text()
    assert 'are earned' in report, 'nobody was logged in'
    assert 'STOP Floating point' in report, 'no report of the crash'
    looked = 0
    for path in OUT.rglob('*'):                     # of all the other checks too, that ran before
        if path.is_file() and path.suffix not in ('.play', '.mcd') and path.name != 'achievements.txt':
            data = path.read_bytes()
            looked += 1
            for secret in (PASSWORD, TOKEN, NAME):
                assert secret.encode() not in data, 'it is in %s' % path
    calls = [line for path in OUT.glob('*.curl') for line in path.read_text().splitlines()]
    expect('the command line of curl', {line.split(']')[0] for line in calls}, {"(['-q', '--config', '-'"})
    assert not any('LD_PRELOAD' in line or 'LD_LIBRARY_PATH' in line for line in calls), "Steam's surroundings"
    pads = re.findall(r'pad +(?:keyboard|controller): buttons', (OUT / 'secrets.log').read_text())
    print('  looked into %d files' % looked, '; %d lines about buttons' % len(pads))


SHAPES = {'1x': (), '3x': ('--aspect=16:10', '--resolution=3', '--small-map=upperright', '--fill-strips'),
          'left': ('--small-map=upperleft', '--resolution=2'), 'wide': ('--aspect=16:9', '--small-map=upperright')}
BATTLE = ('battle 20\nmenu\nwait 30\n' + shot('battle') + 'heal lasting\norder 0 1 0\norder 1 1 0\norder 2 3 24\n'
          + ''.join('poke gameState+0x404:4 = %d\nwait 2\n' % count for count in (3000, 4000, 3500, 1000)) + 'turn max 3000 $name-turn.png\n')


def sheet(name, columns, files):
    subprocess.run(['montage', *map(str, files), '-tile', '%dx' % columns, '-geometry', '384x+4+4', '-background', '#444', str(OUT / name)], check=True)


def scenes():
    def one(shape):
        # the four that are earned before the turn begins stay for 300 vertical blanks each: the picture of its middle has one of them
        run('scenes-' + shape, shot('field') + BATTLE, *SHAPES[shape], server=Server(), slot=12)
    list(POOL.map(one, SHAPES))
    sheet('sheet-message.png', 4, [OUT / ('scenes-%s-%s.png' % (shape, name)) for name in ('field', 'battle', 'turn') for shape in SHAPES])


def pages():
    def one(shape):
        title = 'pages-' + shape
        script = (LIST + shot('empty') + CLOSE + ROW + shot('row') + 'press cross\nwait 4\n' + shot('out')
                  + 'press down\npress cross\nwait 2\n' + typing(NAME, 'name') + 'press l1\nwait 2\n' + shot('signs') + 'press r1\n' + typing(PASSWORD, 'password') + 'wait 4\n' + shot('in')
                  + CLOSE + LIST + shot('list') + 'press down\n' * 2 + shot('long') + 'press r1\npress r1\n' + shot('end')
                  + CLOSE + PAGE + 'press down\npress cross\nwait 2\n' + shot('leave'))
        server = Server()
        server.unlocked = {104: 1600000000, 102: 1700000000}
        settings = fresh(title, None)
        settings.write_text('achievements = on\n')
        run(title, script, *SHAPES[shape], server=server, settings=settings, on=False)
    list(POOL.map(one, ('1x', '3x')))
    names = 'empty', 'row', 'out', 'name', 'signs', 'password', 'in', 'list', 'long', 'end', 'leave'
    sheet('sheet-menu.png', 4, [OUT / ('pages-1x-%s.png' % name) for name in names] + [OUT / ('pages-3x-%s.png' % name) for name in names[3:5]])


def order():
    """what has been earned stands at the top of the list, the last at the very top; also when the list is opened again"""
    server = Server()
    server.unlocked = {104: 1600000000, 102: 1700000000}
    look = LIST + '%s' + CLOSE
    log = run('order', 'wait 60\n' + look % shot('before') + gella(1000, 100) + look % ( shot('after') + 'press right\n' + shot('right') + 'press left\n' + shot('left')),
              '--log=all', server=server)
    before, after = ([int(number) for number in row.split()] for row in re.findall(r'the list: (.*)', log))
    expect('the first of the list', before[:2], [102, 104])
    expect('the first after two more', (set(after[:2]), after[2:4]), ({101, 107}, [102, 104]))
    expect('all of them', sorted(after), sorted(before))
    sheet('sheet-order.png', 4, [OUT / ('order-%s.png' % name) for name in ('before', 'after', 'right', 'left')])


def curl():
    if not shutil.which('curl'):
        return 'left out: this image has no curl'
    path = dict(PATH=os.environ['PATH'])
    server = Server()
    run('curl', PAGE + log_in() + CLOSE + gella(1000), server=server, settings=fresh('curl', None), env=path)
    expect('the password, through a real curl', [fields.get('p') for fields in server.of('login2')], [PASSWORD])
    expect('earned', awards(server), [101, 107])

    pair = OUT / 'certificate.pem'
    subprocess.run(['openssl', 'req', '-x509', '-newkey', 'rsa:2048', '-nodes', '-keyout', str(pair), '-out', str(OUT / 'c.pem'), '-days', '2', '-subj',
                    '/CN=127.0.0.1', '-addext', 'subjectAltName=IP:127.0.0.1'], check=True, stderr=subprocess.DEVNULL)
    pair.write_text(pair.read_text() + (OUT / 'c.pem').read_text())
    tls = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    tls.load_cert_chain(pair)
    server = Server(tls)
    home = OUT / 'curl.home'                        # a player who has turned the look at certificates off for himself
    home.mkdir(exist_ok=True)
    (home / '.curlrc').write_text('insecure\n')
    log = run('curl-certificate', PAGE + log_in() + shot('page') + CLOSE, server=server, settings=fresh('curl-certificate', None),
              env=dict(path, HOME=str(home.resolve())))
    expect('questions to a server that nobody vouches for', server.asked, [])
    assert 'no secure connection' in log, 'it says something else'
    log = run('curl-certificate-good', PAGE + log_in() + CLOSE, server=server, settings=fresh('curl-certificate-good', None),
              env=dict(path, CURL_CA_BUNDLE=str((OUT / 'c.pem').resolve())))
    assert server.of('startsession'), 'not even with a good one'
    done = subprocess.run([PROGRAM, '--headless', '--achievements-server=http://example.org'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    assert done.returncode, 'another machine can be given'


PASTE = """#include <SDL2/SDL.h>
int main( int count, char **words ) {
    SDL_Init( SDL_INIT_VIDEO );
    SDL_CreateWindow( "", 0, 0, 8, 8, 0 );
    SDL_SetClipboardText( words[1] );
    for ( ;; ) { SDL_PumpEvents(); SDL_Delay( 10 ); }
}
"""


def desk_type():
    """the menu by its own keys, then name and password by the keyboard; and once more with the password from the clipboard"""
    if not shutil.which('xdotool'):
        return 'left out: this image has no desktop'
    (OUT / 'paste.c').write_text(PASTE)
    subprocess.run(['gcc', '-m%d' % deck.bits(), '-o', str(OUT / 'paste'), str(OUT / 'paste.c'), '-lSDL2'], check=True)
    desk, server = deck.Desktop(37), Server()

    def one(title, second):
        game = real_time(title, 'wait 100000\n', server, env=dict(desk.env, SDL_VIDEODRIVER='x11'), key=None)
        try:
            game.wait('port program', limit=20)
            time.sleep(5)
            for key in ['F1'] + ['Up'] * 5 + ['Return', 'Down', 'Return']:
                desk.do('xdotool', 'keydown', key)
                time.sleep(0.05)
                desk.do('xdotool', 'keyup', key)
                time.sleep(0.12)
            desk.do('xdotool', 'type', '--delay', '40', NAME + 'x')
            desk.do('xdotool', 'key', 'BackSpace')
            time.sleep(0.2)
            desk.do('xdotool', 'key', '--delay', '60', 'Return')
            time.sleep(0.3)
            second()
            time.sleep(0.3)
            desk.do('xdotool', 'key', '--delay', '60', 'Return')
            game.wait('are earned', limit=10)
        finally:
            took, log = game.end()
        typed = [line for line in log.splitlines() if 'pad  keyboard' in line]
        assert len(typed) < 30, 'the letters are buttons too: %d' % len(typed)

    try:
        one('desk_type', lambda: desk.do('xdotool', 'type', '--delay', '40', PASSWORD))
        paste = subprocess.Popen([OUT / 'paste', PASSWORD], env=dict(os.environ, **desk.env, SDL_VIDEODRIVER='x11'))
        time.sleep(1)
        one('desk_paste', lambda: desk.do('xdotool', 'key', 'ctrl+v'))
        paste.kill()
    finally:
        desk.close()
    expect('passwords that arrived', [fields.get('p') for fields in server.of('login2')], [PASSWORD] * 2)


def windows():
    """the program for Windows in Wine, with WinHTTP"""
    if not shutil.which('wine') or not os.path.exists(WINDOWS):
        return 'left out: it needs the image with Wine and the program for Windows'
    env = dict(WINEDEBUG='-all', WINEDLLOVERRIDES='mscoree,mshtml=', WINEPREFIX='/tmp/wine')
    subprocess.run(['wineboot', '-i'], env=dict(os.environ, **env), check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    server, settings = Server(), fresh('windows', None)
    program = 'wine', WINDOWS
    run('windows', PAGE + log_in() + CLOSE + gella(1000), server=server, settings=settings, env=env, program=program)
    expect('the password', [fields.get('p') for fields in server.of('login2')], [PASSWORD])
    expect('earned', awards(server), [101, 107])
    expect('the program says who it is', {fields['agent'] for fields in server.asked}, {'WildArmsPort/1.0.0 (Windows) rcheevos/12.5'})
    assert TOKEN in (settings.parent / 'achievements.txt').read_text(), 'the key is not kept'
    server = Server()
    server.plan = ['well'] * 3 + ['away'] * 5 + ['hotel']
    log = run('windows-away', gella(1000, 4000), server=server, settings=settings, env=env, program=program)
    assert 'connected again' in log, 'what was earned is lost'


def main(names):
    OUT.mkdir(parents=True, exist_ok=True)
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()
    checks = [login, earn, away, nonsense, states, same, exits, slow, scenes, order, pages, curl, desk_type, windows, secrets]
    wrong = 0
    for check in checks:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        began = time.monotonic()
        try:
            said = check() or 'ok'
        except AssertionError as why:
            said, wrong = 'WRONG: %s' % why, wrong + 1
        print('%-10s %s (%.0f s)' % (check.__name__, said, time.monotonic() - began), flush=True)
    return wrong


if __name__ == '__main__':
    sys.exit(bool(main(sys.argv[1:])))
