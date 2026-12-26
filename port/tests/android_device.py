#!/usr/bin/env python3
"""android_device.py -- the app on a device: leaving it and coming back, its page, Android's picker, the network; four minutes, and one for the disc

    IMAGE=wildarms-apk ... port/tests/android_device.py [CHECK...]      with adb connected (port/android/thor.sh), the app installed and the disc in its place
    MINE=1 ... port/tests/android_device.py                             although somebody seems to be using the device (thor.sh busy)

    away        to the start screen and back: the same process, the whole picture without Android's bars
    dark        the screen off and on again (left out when the device wants a code then)
    dialog      Android's own notifications over the game, and away again
    gone        Android ends the game's process meanwhile: the player is back where they were, by themselves, in the field and in a battle; twice
    stopped     the game stops with a message: the app's page has it, and starts the game again; Close closes
    ended       "Quit the game" leaves nothing behind
    page        the page over the game, by the settings menu; all of it with a controller's buttons; Back; the game goes on
    saves       out by the picker and in again: a ZIP file, a card; the question before anything is replaced, and "no"
    disc        only when asked for: a start without the disc image (ours is moved aside), the wrong file, the right one by the picker, with its bar
    network     the achievements by Java's way to the network: the test server of achieve_server.py, logged in, earned; a server with a certificate of nobody's

The player's own saves are not touched: for half an hour the app uses the folder test/ instead (Folders.java), and at the end that is taken away. What the picker writes goes to the
folder Download, has "holmcross-test" in its name, and is taken away as well. Pictures and logs: build/android/device/test/.
"""
import os
import re
import shutil
import ssl
import subprocess
import sys
import time
import xml.etree.ElementTree as ElementTree
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import achieve_server                               # noqa: E402

THOR = 'port/android/thor.sh'
APP = 'app.holmcross'
OWN = Path('build/android/device')
OUT = OWN / 'test'
THERE = '/sdcard/Android/data/%s/files' % APP
TEST = THERE + '/test'
DATA = TEST + '/wildarms'
DOWNLOAD = '/sdcard/Download'
CARD = 'build/port/cards/wild-arms.14496.mcd'
DEVICE = (OWN / 'address').read_text().strip()
ENV = dict(os.environ, HOME=str((OWN / 'adb').resolve()), ANDROID_USER_HOME=str((OWN / 'adb').resolve()))


def adb(*words, limit=60, binary=False):
    done = subprocess.run(['adb', '-s', DEVICE, *words], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=limit, env=ENV)
    return done.stdout if binary else done.stdout.decode(errors='replace').strip()


def shell(line, limit=60):
    return adb('shell', line, limit=limit)


def ours():
    """thor.sh busy: what follows is not the player's use"""
    (OWN / 'ours').write_text('%d\n' % time.time())
    (OWN / 'ours-game').write_text(game() + '\n')


def game():
    return shell('pidof %s:game' % APP)


def key(*names):
    for name in names:
        shell('input keyevent ' + name)
        time.sleep(0.25)
    ours()


def front():
    return ' '.join(re.findall(r'ResumedActivity: .*? u0 (\S+?)[ }]', shell('dumpsys activity activities')))


def wait(what, test, limit=20):
    end = time.monotonic() + limit
    while True:
        found = test()
        if found:
            return found
        assert time.monotonic() < end, 'not within %d s: %s' % (limit, what)
        time.sleep(0.5)


def launch():
    shell('am start -W -a android.intent.action.MAIN -c android.intent.category.LAUNCHER -n %s/.Holmcross' % APP)
    time.sleep(1)
    ours()


def play(text):
    """a script in one piece: the files that it includes are not there"""
    lines = []
    for line in text.splitlines():
        found = re.match(r'\s*include (\S+)', line)
        if found:
            near = Path('port/tests') / found[1]
            lines += play((near if near.exists() else Path(found[1])).read_text()).splitlines()
        else:
            lines.append(line)
    return '\n'.join(lines) + '\n'


def push(data, there):
    here = OUT / 'pushed'
    here.write_bytes(data if isinstance(data, bytes) else data.encode())
    said = adb('push', str(here), there)
    assert 'pushed' in said, said
    shell('chmod 666 ' + there)


def begin(script=None, *options, card=True, settings='volume = 0\n', resume=False):
    """the app anew, in the folder of the tests; no script: only that folder"""
    shell('am force-stop %s; touch %s/test-now; rm -rf %s' % (APP, THERE, '' if resume else TEST))
    if not resume:
        push('--no-resume\n--headless\n--frames=1\n', THERE + '/arguments.txt')
        launch()                                    # makes its folders, so that they are its own
        wait('its folder', lambda: 'wildarms' in shell('ls ' + TEST))
        time.sleep(2)
        shell('am force-stop ' + APP)
        if card:
            push(Path(CARD).read_bytes(), DATA + '/card1.mcd')
        push(settings, DATA + '/settings.txt')
    if script is not None:
        push(play(script), TEST + '/script.play')
        options += ('--play=%s/script.play,slot=2' % TEST, '--skip-intro')
    push('\n'.join(options) + '\n', THERE + '/arguments.txt')
    launch()
    if script is not None:
        wait('the game', game)


def log():
    return shell('cat %s/log.txt' % DATA)


def says(text, limit=30, times=1):
    return wait('"%s" in the log' % text, lambda: log().count(text) >= times, limit)


def picture(name):
    """what the upper display shows; and without Android's bars"""
    display = re.findall(r'^Display (\d+) ', shell('dumpsys SurfaceFlinger --display-id'), re.M)[0]
    (OUT / (name + '.png')).write_bytes(adb('exec-out', 'screencap', '-d', display, '-p', binary=True))


def whole(name):
    """the game has the whole display"""
    time.sleep(1.5)
    picture(name)
    now = shell('dumpsys window | grep -E "mCurrentFocus|InsetsSource.*(STATUS_BAR|NAVIGATION_BAR)|type=ITYPE_(STATUS|NAVIGATION)_BAR"; dumpsys window windows | grep -A25 "Window{.*%s/.*Game}" | grep -E "Frames:|frame="' % APP)
    (OUT / (name + '.window.txt')).write_text(now)
    assert '.Game' in front(), front()
    shown = [line for line in now.splitlines() if re.search('STATUS_BAR|NAVIGATION_BAR', line) and re.search(r'(mV|v)isible=true', line)]
    assert not shown, '%s: Android\'s bars are there: %s' % (name, shown)


# ===== The page, as Android describes it =====

def nodes():
    text = adb('exec-out', 'uiautomator', 'dump', '/dev/tty', limit=30)
    text = text[text.find('<?xml'):text.rfind('>') + 1]
    try:
        return list(ElementTree.fromstring(text).iter('node'))
    except ElementTree.ParseError:
        return []


def texts():
    return [node.get('text') for node in nodes() if node.get('text')]


def on_page(text, limit=20):
    wait('"%s" on the page' % text, lambda: any(text in t for t in texts()), limit)


def choose(text):
    """with the buttons of a controller alone"""
    for _ in range(12):
        all_ = nodes()
        chosen = [node.get('text') for node in all_ if node.get('focused') == 'true' and node.get('text')]
        if chosen and text in chosen[0]:
            key('KEYCODE_BUTTON_A')
            return
        key('KEYCODE_DPAD_DOWN')
    raise AssertionError('"%s" is not reached; the page: %s' % (text, texts()))


def tap(text, exact=False):
    """in Android's own picker, which is not ours to test"""
    def there():
        return [node for node in nodes() if (node.get('text') == text if exact else text.lower() in (node.get('text') or '').lower())]
    node = wait('"%s" in the picker' % text, there)[0]
    x0, y0, x1, y1 = map(int, re.findall(r'\d+', node.get('bounds')))
    shell('input tap %d %d' % ((x0 + x1) // 2, (y0 + y1) // 2))
    time.sleep(1)
    ours()


# ===== The checks =====

FIELD = 'include port/tests/load.play\nexplore 100000 3\n'
STAND = 'include port/tests/load.play\nwait 40\nsay the player stands\nwait 100000\n'


def away():
    begin(FIELD)
    time.sleep(12)
    whole('away-before')
    before = game()
    for i in range(2):
        key('KEYCODE_HOME')
        says('has been kept', times=i + 1)
        time.sleep(2)
        launch()
        assert game() == before, 'another process'
        whole('away-after-%d' % (i + 1))
    assert 'STOP' not in log()
    assert not shell('ls %s/states 2>/dev/null | grep resume' % DATA), 'the state stays when the player is back'


def dark():
    begin(FIELD)
    time.sleep(12)
    before = game()
    key('KEYCODE_SLEEP')
    time.sleep(6)
    key('KEYCODE_WAKEUP')
    time.sleep(1)
    if 'mInputRestricted=true' in shell('dumpsys window') or 'isKeyguardShowing=true' in shell('dumpsys activity activities'):
        shell('wm dismiss-keyguard')
        time.sleep(2)
        if '.Game' not in front() or 'isKeyguardShowing=true' in shell('dumpsys activity activities'):
            print('    (the device wants its owner: left out)')
            return
    assert game() == before, 'another process'
    whole('dark')


def dialog():
    begin(FIELD)
    time.sleep(12)
    shell('cmd statusbar expand-notifications')
    time.sleep(2)
    shell('cmd statusbar collapse')
    whole('dialog')


def gone():
    for name, script in ('field', STAND), ('battle', Path('port/tests/deck/battle.play').read_text()):
        begin(script)
        says('the player stands', 60) if name == 'field' else time.sleep(30)
        picture('gone-%s-before' % name)
        for i in range(2 if name == 'field' else 1):
            key('KEYCODE_HOME')
            says('has been kept')
            time.sleep(1)
            before = game()
            shell('am kill ' + APP)
            wait('its end', lambda: not game(), 5)
            launch()
            wait('the game', game)
            says('Back where you were', 40)
            assert game() != before
            whole('gone-%s-after-%d' % (name, i + 1))
        assert 'STOP' not in log()


def stopped():
    begin('wait 200\nfail the test wants it so\n')
    on_page('The game has stopped', 40)
    assert any('the test wants it so' in t for t in texts()), texts()
    picture('stopped')
    choose('Start again')
    wait('the game', game)
    time.sleep(6)
    whole('stopped-again')
    shell('kill -9 %s 2>/dev/null; run-as %s kill -9 %s' % (game(), APP, game()))        # as a fault of the program would end it
    on_page('The game has stopped', 20)
    assert any('without a word' in t for t in texts()), texts()
    choose('Close')
    wait('the start screen', lambda: APP not in front(), 10)


def ended():
    begin('wait 200\npress l3+r3\nwait 10\n' + 'press up\nwait 3\n' * 2 + 'press cross\nwait 5\npress cross\nwait 100\npress up\nwait 3\npress cross\nwait 1000\n')
    wait('the start screen', lambda: APP not in front(), 30)
    assert not game(), 'the process is still there'
    assert APP not in shell('dumpsys activity recents | grep -i "realActivity\\|baseIntent"'), 'it is still in the list of apps'


def page():
    begin(STAND)
    says('the player stands', 60)
    before = game()
    key('KEYCODE_BACK')
    says('the menu opens')
    time.sleep(1)
    picture('page-menu')
    key(*['KEYCODE_DPAD_UP'] * 4)
    time.sleep(0.5)
    picture('page-row')
    key('KEYCODE_BUTTON_A')
    on_page('Files and saves')
    on_page('Back to the game')
    picture('page')
    key('KEYCODE_BUTTON_B')
    wait('the game in front', lambda: '.Game' in front())
    assert game() == before, 'another process'
    whole('page-after')


def saves():
    begin(settings='volume = 0\n')
    shell('rm -f %s/holmcross-test*' % DOWNLOAD)
    page_alone()
    choose('Copy all saves out')
    picker_save('holmcross-test.zip')
    on_page('are copied')
    kept = adb('exec-out', 'cat %s/holmcross-test.zip' % DOWNLOAD, binary=True)
    (OUT / 'out.zip').write_bytes(kept)
    names = subprocess.run(['unzip', '-Z1', OUT / 'out.zip'], stdout=subprocess.PIPE).stdout.decode().split()
    assert 'wildarms/card1.mcd' in names and 'wildarms/settings.txt' in names, names

    choose('Copy memory card 1')
    picker_save('holmcross-test.mcd')
    on_page('is copied')
    assert adb('exec-out', 'cat %s/holmcross-test.mcd' % DOWNLOAD, binary=True) == adb('exec-out', 'cat %s/card1.mcd' % DATA, binary=True), 'the card is another'

    choose('Take saves in')
    picker_open('holmcross-test.zip')
    on_page('Taken in')
    assert not any('What was here' in t for t in texts()), texts()

    was = shell('md5sum < %s/card1.mcd' % DATA)
    push(Path('build/port/cards/wild-arms.14504.mcd').read_bytes(), DATA + '/card1.mcd')
    other = shell('md5sum < %s/card1.mcd' % DATA)
    choose('Take saves in')
    picker_open('holmcross-test.zip')
    on_page('Replace what is here?')
    picture('saves-question')
    choose('No, leave')
    on_page('Files and saves')
    assert shell('md5sum < %s/card1.mcd' % DATA) == other, 'replaced after a no'
    choose('Take saves in')
    picker_open('holmcross-test.mcd')
    on_page('Which slot')
    choose('Slot 1')
    on_page('Replace what is here?')
    key('KEYCODE_DPAD_DOWN')
    choose('Replace')
    on_page('Taken in')
    assert shell('md5sum < %s/card1.mcd' % DATA) == was and 'before-' in shell('ls ' + DATA), shell('ls ' + DATA)
    shell('rm -f %s/holmcross-test*' % DOWNLOAD)


def page_alone():
    """without a game under it: the way of a start with something wrong"""
    shell('am force-stop %s' % APP)
    push('--no-resume\n--no-such-option\n', THERE + '/arguments.txt')
    launch()
    on_page('The game has stopped')
    choose('Files and saves')
    on_page('Take saves in')


def picker_save(name):
    time.sleep(1.5)
    for node in nodes():
        if node.get('class') == 'android.widget.EditText':
            break
    else:
        picture('picker')
        raise AssertionError('no field for the name: %s' % texts())
    x0, y0, x1, y1 = map(int, re.findall(r'\d+', node.get('bounds')))
    shell('input tap %d %d' % ((x0 + x1) // 2, (y0 + y1) // 2))
    key('KEYCODE_MOVE_END', *['KEYCODE_DEL'] * len(node.get('text')))
    shell('input text ' + name)
    picture('picker')
    tap('save', exact=False)


def picker_open(name):
    time.sleep(1.5)
    picture('picker-open')
    tap(name)


def disc():
    ours_ = THERE + '/disc/Wild Arms (USA).bin'
    aside = DOWNLOAD + '/holmcross-test.bin'
    begin()
    shell('am force-stop %s; rm -f %s/holmcross-test*' % (APP, DOWNLOAD))
    push('--no-resume\n--headless\n--frames=1\n', THERE + '/arguments.txt')
    said = shell('mv "%s" %s && ls -l %s' % (ours_, aside, aside), limit=300)
    assert '637163856' in said, said
    try:
        push(b'x' * 1000, DOWNLOAD + '/holmcross-test-wrong.bin')
        launch()
        on_page('The game needs the disc image')
        picture('disc-start')
        choose('Choose the disc image')
        picker_open('holmcross-test-wrong.bin')
        on_page('another release')
        choose('Choose the disc image')
        picker_open('holmcross-test.bin')
        on_page('copied and checked')
        picture('disc-bar')
        on_page('the right one', 120)
        choose('Start the game')
        wait('the game', game)
    finally:
        if '637163856' not in shell('ls -l "%s"' % ours_):
            print('    moved back: ' + shell('mv %s "%s"; ls -l "%s"' % (aside, ours_, ours_), limit=300))
        shell('rm -f %s/holmcross-test*' % DOWNLOAD)


def network():
    server = achieve_server.Server()
    port = server.url.rsplit(':', 1)[1]
    adb('reverse', 'tcp:' + port, 'tcp:' + port)
    begin(settings='volume = 0\nachievements = on\n')
    push('name %s\nkey %s\n' % (achieve_server.NAME, achieve_server.TOKEN), DATA + '/achievements.txt')
    begin('include names.play\ninclude port/tests/load.play\nwait 200\npoke gameState+0x404:4 = 1000\nwait 1000\n', '--achievements', '--achievements-server=' + server.url, resume=True)
    try:
        wait('something earned', lambda: server.of('awardachievement'), 90)
        time.sleep(1)
        picture('network')
        asked = [(fields['r'], fields['agent']) for fields in server.asked]
        print('    ' + str(asked[:4]))
        assert 'logged in' in log() and 'is earned' in log(), log()[-800:]
        assert 'Android' in asked[0][1], asked[0]
    finally:
        adb('reverse', '--remove', 'tcp:' + port)
        server.close()

    folder = OUT / 'key'
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    subprocess.run(['openssl', 'req', '-x509', '-newkey', 'rsa:2048', '-nodes', '-subj', '/CN=127.0.0.1', '-days', '2', '-keyout', folder / 'k', '-out', folder / 'c'], check=True, stderr=subprocess.DEVNULL)
    tls = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    tls.load_cert_chain(folder / 'c', folder / 'k')
    server = achieve_server.Server(tls)
    port = server.url.rsplit(':', 1)[1]
    adb('reverse', 'tcp:' + port, 'tcp:' + port)
    try:
        begin('wait 100000\n', '--achievements', '--achievements-server=' + server.url, '--log=net,sys,port', resume=True)
        time.sleep(12)
        assert not server.asked, 'the key was sent to a server with a certificate of nobody\'s'
        assert 'no secure connection' in log(), log()[-800:]
    finally:
        adb('reverse', '--remove', 'tcp:' + port)
        server.close()


def main():
    checks = [away, dialog, gone, stopped, ended, page, saves, network, dark]
    wanted = sys.argv[1:]
    assert not set(wanted) - {check.__name__ for check in checks + [disc]}, 'the checks: ' + ' '.join(check.__name__ for check in checks + [disc])
    if not os.environ.get('MINE'):
        busy = subprocess.run([THOR, 'busy'], stdout=subprocess.PIPE)
        if busy.returncode == 0:
            sys.exit('left alone: ' + busy.stdout.decode().strip())
    OUT.mkdir(parents=True, exist_ok=True)
    adb('connect', DEVICE)
    bad = 0
    try:
        for check in checks + [disc]:
            if check.__name__ in wanted or not wanted and check != disc:
                try:
                    check()
                    print('ok    ' + check.__name__, flush=True)
                except (AssertionError, subprocess.SubprocessError) as wrong:
                    bad += 1
                    picture('wrong-' + check.__name__)
                    (OUT / ('wrong-%s.txt' % check.__name__)).write_text(log())
                    print('WRONG %s: %s' % (check.__name__, str(wrong).replace(DEVICE, 'DEVICE')), flush=True)
    finally:
        shell('am force-stop %s; rm -rf %s %s/test-now %s/arguments.txt' % (APP, TEST, THERE, THERE))
        ours()
    print('%d wrong' % bad if bad else 'all right')
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
