#!/usr/bin/env python3
"""deck.py -- the program on a player's machine: his cards, the window, the desktop; eight runs at a time

    port/pk port/tests/deck.py [NAME...]

NAME picks checks by the start of their names; without one, all of them (about two minutes).

    card_moment     a save over an older one, ended at every frame of it: the older save or the new one, nothing else
    card_battery    the same, ended before every single call that changes the file on the disk
    card_disk       a disk that is full, that fails, or that does not let the file be put in place: the card stays
    card_wrong      files that are no card, too: not touched; a damaged card is kept when the game formats it
    card_two        two copies of the program with the same card, one after the other and at the same time
    window_pace     35 seconds in the field on screens of 40 to 90 Hz: pictures at an uneven pace, pictures left out
    window_buttons  how long a press takes at 40 Hz; a controller that comes late, goes with buttons held, comes back
    window_load     processor time and wake-ups per second in the field, a battle and a film
    window_sleep    stopped for some seconds, as the Deck stops a game: it goes on where it was, with its sound
    window_away     a phone shows something else for some seconds: the game stands still, also in a film, a menu and fast forward, and
                    goes on; also when the graphics are lost meanwhile
    window_leave    ended without a word while something else is shown: the next start goes on where the player was. In the field, in a battle, with the
                    port's menu open and right after such a start; not in a film; a save on its way gets to the card; a damaged state does no harm
    window_end      told to end at any moment, also inside a save: at once, and the card is whole

These need a desktop, which the image of port/docker/Dockerfile.test has (Dockerfile.test64 for the 64-bit program). Without it they are left out:

    docker build -t wildarms-test -f port/docker/Dockerfile.test port/docker
    WILDARMS_IMAGE=wildarms-test port/pk port/tests/deck.py desk_

    desk_focus      another window takes the keyboard while a button is held; the window's cross
    desk_sound      the sound server comes late, changes its device, stops and comes back
    desk_film       the opening film with a sound server that takes its samples in small and in very large lumps, as a
                    Deck's does: every picture stays four blanks, but for a few
    desk_package    the package (port/package/make.sh first): wrong discs, a wrong card, a disc that goes away, a new
                    package over an old one, the entry in the menu

The window's checks run without a real screen: deck_shim.c plays one of any rate, and the controller. PROGRAM=FILE tries
another program. What the checks write goes to build/port/deck/ (never into git).
"""
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, 'port/tools')
import cards                                        # noqa: E402

OUT = Path('build/port/deck')
PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
TITLE = re.search(r'GAME_TITLE +"(.*)"', Path('port/sys/places.h').read_text())[1]     # of the window
SHIM = OUT / 'deck_shim.so'
CARD = Path('build/port/cards/wild-arms.14496.mcd')         # full: 15 saves
SLOT, TO = 1, 3                                     # a save on a seal, and the one it goes over
SAVE = 'BASCUS-94608WILDARM%X'
POOL = ThreadPoolExecutor(8)


def run(title, *options, card=None, env=None, limit=60, card2='none', save_log=True):
    """runs the program; gives (exit code, log)"""
    done = subprocess.run(['timeout', str(limit), PROGRAM, '--skip-intro', '--headless', '--fast', '--log=card',
                           '--card1=%s' % (card or 'none'), '--card2=%s' % card2, *options],
                          env=dict(os.environ, **(env or {})), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = done.stdout.decode('latin1')
    if save_log:
        (OUT / (title + '.log')).write_text(log)
    return done.returncode, log


def shim(**more):
    return dict(LD_PRELOAD=str(SHIM.resolve()), **more)


def frame_of(log, text):
    """the frame of the last message with that text"""
    return max(int(line[1:6]) for line in log.splitlines() if text in line)


def saving(to=TO, slot=SLOT):
    return '--play=port/tests/save.play,slot=%d,to=%d' % (slot, to)


def state(card, to=TO):
    """'old', 'new' or what is wrong with a card on which save `to` was written"""
    before, now = CARD.read_bytes(), card.read_bytes()
    if now == before:
        return 'old'
    if cards.faults(card):
        return 'a damaged card'
    old, new = cards.files(before), cards.files(now)
    if set(old) != set(new):
        return 'other files: ' + ' '.join(sorted(set(old) ^ set(new)))
    changed = [name for name in old if old[name][1] != new[name][1]]
    return 'new' if changed == [SAVE % to] else 'changed: ' + ' '.join(changed)


def copy_card(title):
    card = OUT / (title + '.mcd')
    shutil.copy(CARD, card)
    return card


def states(title, numbers, start):
    """what the card is after each of the runs start( number, card )"""
    def one(number):
        card = copy_card('%s-%d' % (title, number))
        start(number, card)
        found = state(card)
        for path in OUT.glob(card.name + '*'):
            path.unlink()
        return found

    found = list(ThreadPoolExecutor(8).map(one, numbers))
    bad = ['%d: %s' % pair for pair in zip(numbers, found) if pair[1] not in ('old', 'new')]
    assert not bad, '%d of %d: %s' % (len(bad), len(found), '; '.join(bad[:4]))
    assert 'old' in found and 'new' in found, 'only the ' + found[0]
    assert found == sorted(found, reverse=True), 'the old one came back'
    return '%d runs: %d times the older save, %d times the new one' % (len(found), found.count('old'),
                                                                       found.count('new'))


# ===== The cards =====

def card_moment():
    card = copy_card('moment')
    code, log = run('card_moment', saving(), card=card)
    assert code == 0 and state(card) == 'new', 'the save itself fails'
    frames = range(frame_of(log, 'card erase') - 2, frame_of(log, 'card rename') + 3)
    return states('moment', frames, lambda frame, card: run('', saving(), '--frames=%d' % frame, card=card,
                                                            save_log=False))


def card_battery():
    return states('battery', range(1, 9), lambda call, card: run('', saving(), card=card, save_log=False,
                                                                 env=shim(SHIM_CARD='kill:%d' % call)))


def card_disk():
    words = []
    for fault in 'full', 'sync', 'name':
        card = copy_card('disk-' + fault)
        code, log = run('card_disk-' + fault, '--play=port/tests/deck/failed.play,slot=%d,to=%d,fault=%s' % (SLOT, TO, fault),
                        card=card, env=shim(SHIM_CARD=fault))
        assert code == 0, '%s: exit %d' % (fault, code)
        assert card.read_bytes() == CARD.read_bytes(), fault + ': the card has changed'
        assert not list(OUT.glob(card.name + '.*')), fault + ': something is left beside it'
        words.append(fault)
    return ', '.join(words) + ': the game says that it failed, the card is the same to the byte'


def card_wrong():
    good = CARD.read_bytes()
    unformatted = b'\0' * 128 + good[128:]                      # its first sector is lost, the saves are not
    wrong = dict(empty=b'', half=good[:65536], longer=good + b'\0' * 128, header=b'\0' * 3904 + good)

    def look(title, data, form):
        card = OUT / ('wrong-%s.mcd' % title)
        for path in OUT.glob(card.name + '*'):
            path.unlink()
        if data is None:
            card.symlink_to('no-such-folder/card1.mcd')
        else:
            card.write_bytes(data)
        code, log = run('card_wrong-' + title, '--play=port/tests/deck/wrong.play,title=wrong-%s,format=%d' % (title, form),
                        card=card)
        assert code == 0, '%s: exit %d' % (title, code)
        beside = sorted(OUT.glob(card.name + '.*'))
        if form == 1:
            assert not cards.faults(card) and not cards.files(card.read_bytes()), title + ': not formatted'
            assert [path.read_bytes() for path in beside] == [data], title + ': the old card is not kept'
        else:
            assert card.is_symlink() if data is None else card.read_bytes() == data, title + ': the file has changed'
            assert not beside, title + ': something is left beside it'

    runs = [(title, data, 0) for title, data in wrong.items()]
    runs += [('nowhere', None, 0), ('no', unformatted, 2), ('yes', unformatted, 1)]
    list(ThreadPoolExecutor(8).map(lambda one: look(*one), runs))
    return '%d kinds of wrong files left alone; the unformatted one is kept as .old when the game formats it' % len(runs)


def card_two():
    def other(busy):
        """the first copy stands still, inside its own save or before it, while the second one saves"""
        card = copy_card('two-%d' % busy)
        first = subprocess.Popen([PROGRAM, '--skip-intro', '--headless', '--fast', '--log=card', '--card1=%s' % card,
                                  '--card2=none', '--play=port/tests/deck/two.play,slot=%d,to=%d,busy=%d' % (SLOT, TO, busy)],
                                 stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = b''
        for line in first.stdout:
            log += line
            if b'the other one may write now' in line:
                break
        first.send_signal(signal.SIGSTOP)
        code, _ = run('card_two-%d-second' % busy, saving(TO + 1), card=card)
        between = card.read_bytes()
        first.send_signal(signal.SIGCONT)
        rest = first.communicate(timeout=60)[0]
        log = (log + rest).decode('latin1')
        (OUT / ('card_two-%d.log' % busy)).write_text(log)
        assert code == 0 and first.returncode == 0, 'busy %d: exit %d and %d' % (busy, code, first.returncode)
        assert 'another program has changed' in log or not busy, 'not inside its save'
        assert not cards.faults(card), 'a damaged card'
        old, middle, now = (cards.files(data) for data in (CARD.read_bytes(), between, card.read_bytes()))
        changed = {name for name in now if old.get(name, 0)[1] != now[name][1]}
        assert changed == {SAVE % TO, SAVE % (TO + 1)}, 'changed: ' + ' '.join(sorted(changed))
        assert middle[SAVE % (TO + 1)][1] == now[SAVE % (TO + 1)][1], 'the second one has changed'

    def together(number):
        """four copies save to the same card, each its own save, as they please"""
        card = copy_card('together-%d' % number)
        results = list(ThreadPoolExecutor(4).map(
            lambda to: run('', saving(to), card=card, save_log=False), range(3, 7)))
        assert not cards.faults(card), 'a damaged card'
        old, now = cards.files(CARD.read_bytes()), cards.files(card.read_bytes())
        assert set(old) == set(now), 'files are lost'
        for to, (code, log) in zip(range(3, 7), results):
            done = old[SAVE % to][1] != now[SAVE % to][1]
            assert done or code, 'a save that the game called good is lost'
        return sum(code == 0 for code, _ in results)

    list(ThreadPoolExecutor(2).map(other, (0, 1)))
    good = list(ThreadPoolExecutor(2).map(together, range(8)))
    return 'both saves are there; of %d at the same time %d were done and are there, the others failed and said so' % (
        4 * len(good), sum(good))


# ===== The window =====

class Game:
    """the program with a window, by the real clock; its messages with the time they came"""

    def __init__(self, title, *options, play=None, env=None, card=None, screen='--no-fullscreen', **shim_options):
        self.title, self.lines = title, []
        self.fifo = OUT / (title + '.fifo')
        if self.fifo.exists():
            self.fifo.unlink()
        os.mkfifo(self.fifo)
        settings = dict(DISPLAY=':9', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software', SDL_AUDIODRIVER='dummy',
                        SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='1', SHIM_CONTROL=str(self.fifo))
        settings.update({'SHIM_' + name.upper(): str(value) for name, value in shim_options.items()})
        settings.update(env or {})
        if play:
            options += ('--skip-intro', '--play=' + play)
        options += (screen,) if screen else ()
        self.program = subprocess.Popen([PROGRAM, '--window', '--card2=none',
                                         '--card1=%s' % (card or 'none'), '--log=sys,pad', *options],
                                        env=dict(os.environ, LD_PRELOAD=str(SHIM.resolve()), **settings),
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        threading.Thread(target=self.read, daemon=True).start()
        self.control = os.open(self.fifo, os.O_RDWR)        # both ways: does not wait for the program

    def read(self):
        for line in self.program.stdout:
            self.lines.append((time.monotonic(), line.decode('latin1').rstrip()))

    def tell(self, line):
        before = time.monotonic()           # not after: on a busy machine the answer may be there before this thread goes on
        os.write(self.control, (line + '\n').encode())
        return before

    def wait(self, text, after=0.0, limit=20):
        """the time of the first message with that text since then"""
        end = time.monotonic() + limit
        while time.monotonic() < end:
            for when, line in list(self.lines):
                if when >= after and text in line:
                    return when
            assert self.program.poll() is None, 'the program ended: ' + self.lines[-1][1]
            time.sleep(0.002)
        raise AssertionError('no message "%s"' % text)

    def save(self):
        log = '\n'.join('%.3f %s' % line for line in self.lines)
        (OUT / (self.title + '.log')).write_text(log)
        return log

    def stop(self):
        """after a failure as well"""
        if self.program.poll() is None:
            self.program.kill()
            self.save()

    def end(self, number=signal.SIGTERM, limit=5):
        """tells it to end; gives (how long that took, the log)"""
        start = time.monotonic()
        if number:
            self.program.send_signal(number)
        try:
            code = self.program.wait(limit)
        except subprocess.TimeoutExpired:
            self.program.kill()
            raise AssertionError('it does not end')
        took = time.monotonic() - start
        time.sleep(0.05)
        os.close(self.control)
        self.fifo.unlink()
        log = self.save()
        assert code == 0, 'exit %d' % code
        return took, log


def walk(title, *options, **more):
    return Game(title, *options, play='port/tests/deck/field.play,slot=2', card=copy_card(title), **more)


def pace(log):
    return tuple(map(int, re.search(r'pictures: (\d+) shown, (\d+) of them at an uneven pace; (\d+) skipped', log).groups()))


def window_pace():
    def one(hz):
        game = walk('window_pace-%s' % hz, hz=hz, draw='none')
        time.sleep(35)
        shown, uneven, skipped = pace(game.end()[1])
        assert shown > min(hz, 59) * 33, '%s Hz: only %d pictures' % (hz, shown)
        if hz in (59.9, 60, 60.1):
            assert uneven < 12 and skipped < 4, '%s Hz: %d of %d uneven, %d skipped' % (hz, uneven, shown, skipped)
        return '%s Hz: %d uneven and %d skipped of %d' % (hz, uneven, skipped, shown)

    def battle(hz):                                         # 30 pictures a second, each of them once
        title = 'window_pace-battle-%s' % hz
        game = Game(title, play='port/tests/deck/battle.play,slot=9', card=copy_card(title), hz=hz, draw='none')
        time.sleep(35)
        shown, uneven, skipped = pace(game.end()[1])
        text = 'battle at %s Hz: %d uneven and %d skipped of %d' % (hz, uneven, skipped, shown)
        # (the seconds before the battle have 60 pictures each)
        assert shown < 1500 and skipped < (12 if hz == 60 else 150) and (hz != 60 or uneven < 25), text
        return text

    with ThreadPoolExecutor(7) as pool:
        fields = pool.map(one, (59.9, 60, 60.1, 40, 90))
        return '; '.join([*pool.map(battle, (60, 40)), *fields])


def window_buttons():
    # a screen slower than the game must not keep the buttons waiting
    game = walk('window_buttons', hz=40, draw='none')
    times = []
    time.sleep(1)
    game.wait('controller: ', game.tell('plug'))
    time.sleep(15)
    for _ in range(20):
        start = game.tell('button 0 1')
        times.append(game.wait('buttons 4000', start) - start)
        game.wait('buttons 0000', game.tell('button 0 0'))
        time.sleep(0.037)
    assert max(times) < 0.05, 'a button takes %.0f ms' % (1000 * max(times))
    # taken away with a button and the stick held
    game.wait('buttons 4000', game.tell('button 0 1'))
    game.wait('buttons 4020', game.tell('axis 0 30000'))
    start = game.tell('unplug')
    game.wait('a controller is gone', start)
    game.wait('buttons 0000', start)
    start = game.tell('plug')
    game.wait('controller: ', start)
    game.wait('buttons 0040', game.tell('axis 1 30000'))
    game.wait('buttons 0000', game.tell('axis 1 0'))
    game.end()
    return 'at 40 Hz a press takes %.0f ms, at most %.0f; plugged in late, pulled out with buttons held, plugged in again' % (
        1000 * sum(times) / len(times), 1000 * max(times))


def threads(pid):
    """per thread of a program: (nanoseconds it has run, times it was started)"""
    result = {}
    for task in Path('/proc/%d/task' % pid).iterdir():
        run_time, _, slices = map(int, (task / 'schedstat').read_text().split())
        result[int(task.name)] = (run_time, slices)
    return result


def window_load():
    """what a second of play costs, with a controller and sound; drawing on the graphics card is not in it"""
    seconds = 15

    def one(scene):
        options = dict(hz=60, draw='none')
        if scene == 'film':
            game = Game('window_load-film', **options)
            game.wait('program 2: opening', limit=60)
            time.sleep(1)
        else:
            game = Game('window_load-' + scene, play='port/tests/deck/%s.play,slot=9' % scene,
                        card=copy_card('load-' + scene), **options)
            time.sleep(12 if scene == 'field' else 25)
        game.tell('plug')
        time.sleep(1)
        before = threads(game.program.pid)
        time.sleep(seconds)
        after = threads(game.program.pid)
        game.end()
        used = [((after[t][0] - before[t][0]) / 1e6 / seconds, (after[t][1] - before[t][1]) / seconds)
                for t in after if t in before]
        used = sorted((one for one in used if one[1] > 1), reverse=True)
        total, wakes = sum(ms for ms, _ in used), sum(n for _, n in used)
        assert total < 200, '%s: %.0f ms a second' % (scene, total)
        return '%s %.0f ms, %.0f wake-ups (%s)' % (scene, total, wakes, ', '.join('%.0f/%.0f' % one for one in used))

    return 'a second takes: ' + '; '.join(ThreadPoolExecutor(3).map(one, ('field', 'battle', 'film')))


def window_sleep():
    """the whole program stands still for some seconds, as when the machine sleeps, or for less than one"""
    def one(scene, pause):
        title = 'window_sleep-%s-%.1f' % (scene, pause)
        pictures = OUT / (title + '.pictures')
        sound = OUT / (title + '.wav')
        options = dict(hz=60, draw='none', pictures=pictures)
        if scene == 'film':
            game = Game(title, '--log=cd', '--wav=%s' % sound, **options)
            game.wait('film: picture 30 ', limit=60)
        else:
            game = walk(title, '--wav=%s' % sound, **options)
            time.sleep(8)
        size = sound.stat().st_size
        game.program.send_signal(signal.SIGSTOP)
        time.sleep(pause)
        game.program.send_signal(signal.SIGCONT)
        start = time.monotonic()
        time.sleep(5)
        heard = (sound.stat().st_size - size) / 4 / 44100
        _, log = game.end()
        sound.unlink()
        shown = [when - start for when in (float(line.split()[0]) for line in pictures.read_text().splitlines())]
        first = min(when for when in shown if when > 0)
        inside = sum(0 < when < 1 for when in shown)
        assert first < 0.1, '%s: the picture stands still for %.2f s' % (title, first)
        usual = 15 if scene == 'film' else 60
        assert 0.9 * usual <= inside <= 1.1 * usual + 1, '%s: %d pictures in the first second' % (title, inside)
        assert 4.7 < heard < 5.3 + min(pause, 2), '%s: %.2f s of sound in 5 s' % (title, heard)
        if scene == 'film':
            behind = [int(at) - int(sector) for sector, at in
                      re.findall(r'film: picture \d+ of sector (\d+) shown, the disc at (\d+)', log)]
            # a picture goes three sectors early at most, and the film follows the average of the sound: seven sectors
            # to either side, a twentieth of a second; start.py allows as much
            assert len(behind) > 90 and max(behind) - min(behind) < 20, title + ': the film leaves its sound'
        return '%s %.1f s: %d pictures in the second after it, %.2f s of sound in five' % (scene, pause, inside, heard)

    runs = [('field', 6), ('field', 0.7), ('film', 6), ('film', 0.7)]
    return '; '.join(ThreadPoolExecutor(4).map(lambda r: one(*r), runs))


def window_away():
    """as Android tells it (port/sys/window.c, Seen)"""
    def one(scene, pause, lost):
        title = 'window_away-%s-%d%d' % (scene, pause, lost)
        pictures = OUT / (title + '.pictures')
        options = dict(hz=60, draw='none', pictures=pictures)
        if scene == 'film':
            game = Game(title, '--log=cd,sys', **options)
            game.wait('film: picture 30 ', limit=60)
        else:
            game = walk(title, *(['--fast-forward=3'] if scene == 'fast' else []), **options)
            time.sleep(8)
            if scene == 'menu':
                game.tell('plug')
                time.sleep(1)
                for value in 1, 0:                  # both sticks pressed
                    game.tell('button 7 %d' % value)
                    game.tell('button 8 %d' % value)
                    time.sleep(0.3)
                time.sleep(2)
        start = game.tell('away %d %d' % (pause, lost))
        back = game.wait('is seen again', start)
        time.sleep(5)
        _, log = game.end()
        shown = [float(line.split()[0]) for line in pictures.read_text().splitlines()]
        stood = [int(n) for n in re.findall(r'stood still for (\d+) vertical', log)]
        assert len(stood) == 1 and abs(stood[0] - pause * 59.94) < 8, '%s: it stood still for %s' % (title, stood)
        # the edges are when this test wrote and read, which other work on the machine puts off
        assert not [when for when in shown if start + 0.3 < when < back - 0.2], title + ': pictures while nobody looks'
        assert ('made anew' in log) == bool(lost), title + ': the graphics'
        inside = sum(back < when < back + 1 for when in shown)
        usual = 15 if scene == 'film' else 60
        assert 0.85 * usual <= inside <= 1.1 * usual + 2, '%s: %d pictures in the first second' % (title, inside)
        if scene == 'film':
            behind = [int(at) - int(sector) for sector, at in
                      re.findall(r'film: picture \d+ of sector (\d+) shown, the disc at (\d+)', log)]
            assert len(behind) > 60 and max(behind) - min(behind) < 20, title + ': the film leaves its sound'
        return '%s %d s: %d blanks left out, %d pictures in the second after' % (scene, pause, stood[0], inside)

    runs = [('field', 4, 0), ('field', 1, 1), ('film', 4, 0), ('menu', 3, 1), ('fast', 3, 0)]
    return '; '.join(ThreadPoolExecutor(5).map(lambda r: one(*r), runs))


def window_leave():
    """port/sys/leave.c. SIGKILL is how Android ends an app that nobody sees"""
    import states                                   # (it imports this file)

    def place(path):
        """the map, and the tile on which the leader stands"""
        data = path.read_bytes()
        head = struct.unpack_from(states.HEAD, data)
        memory = states.chunks(states.unpack(data[states.HEAD_BYTES + 3:], head[states.BODY]))['memory']
        return struct.unpack_from('<h', memory, 0x133DDE)[0], struct.unpack_from('<2h', memory, 0x132314)

    def folder_of(title):
        folder = OUT / title
        shutil.rmtree(folder, ignore_errors=True)
        folder.mkdir()
        return folder, folder / 'wildarms/states', dict(XDG_DATA_HOME=str(folder.resolve()))

    def leave(game, text='has been kept', seconds=30):
        start = game.tell('away %d 0' % seconds)
        game.wait(text, start, limit=12)
        time.sleep(0.5)
        game.program.kill()
        game.program.wait()
        game.save()

    def one(scene):
        title = 'window_leave-' + scene
        folder, there, env = folder_of(title)
        options = dict(hz=60, draw='none', env=env, card=copy_card(title))
        if scene == 'battle':
            game = Game(title, play='port/tests/deck/battle.play,slot=9', **options)
            time.sleep(25)
        else:
            game = Game(title, play='port/tests/deck/field.play,slot=2', **options)
            time.sleep(10)
        if scene == 'menu':
            game.tell('plug')
            time.sleep(1)
            for value in 1, 0:
                game.tell('button 7 %d' % value)
                game.tell('button 8 %d' % value)
                time.sleep(0.3)
            game.wait('settings: the menu opens')
        leave(game)
        was = place(there / 'resume.wastate')

        game = Game(title + '-back', *([] if scene == 'battle' else ['--skip-intro']), **options)
        if scene == 'twice':                        # gone again before it is there
            leave(game, 'is not seen')
            assert (there / 'resume.wastate').exists(), 'the state is lost when the player goes at once'
            game = Game(title + '-again', '--skip-intro', **options)
        game.wait('quick: Back where you were', limit=30)
        assert not (there / 'resume.wastate').exists() and (there / 'resumed.wastate').exists(), 'the files'
        time.sleep(1)
        start = game.tell('away 2 0')
        game.wait('has been kept', start)
        assert place(there / 'resume.wastate') == was or scene == 'battle', '%s: the player is elsewhere: %s, then %s' % (scene, was, place(there / 'resume.wastate'))
        game.wait('is seen again', start)
        time.sleep(1)
        assert not (there / 'resume.wastate').exists(), scene + ': the state stays when the player is back'
        _, log = game.end()
        assert 'STOP' not in log, scene
        game = Game(title + '-anew', '--skip-intro', **options)
        time.sleep(4)
        assert 'leave:' not in game.end()[1], scene + ': there is still something to take up'

    def film():
        folder, there, env = folder_of('window_leave-film')
        game = Game('window_leave-film', '--log=cd,sys', hz=60, draw='none', env=env)
        game.wait('film: picture 30 ', limit=60)
        leave(game, 'is not kept')
        assert not list(there.glob('*')), 'a state of a film'

    def save():
        title = 'window_leave-save'
        folder, there, env = folder_of(title)
        card = copy_card(title)
        game = Game(title, '--log=card,sys', play='port/tests/deck/away.play,slot=%d,to=%d' % (SLOT, TO), card=card, env=env, hz=60, draw='none')
        game.wait('card erase( "bu00:' + SAVE % TO, limit=60)
        leave(game, 'leave: ')
        assert state(card) == 'new', 'the save is lost: ' + state(card)

    def damaged():
        title = 'window_leave-damaged'
        folder, there, env = folder_of(title)
        there.mkdir(parents=True)
        (there / 'resume.wastate').write_bytes(b'WASTATE\n' + bytes(5000))
        game = Game(title, play='port/tests/deck/field.play,slot=2', card=copy_card(title), env=env, hz=60, draw='none')
        game.wait('quick: Not back where you were', limit=20)
        time.sleep(5)
        assert not (there / 'resume.wastate').exists() and (there / 'resumed.wastate').exists(), 'the files'
        game.end()

    jobs = [lambda scene=scene: one(scene) for scene in ('field', 'menu', 'battle', 'twice')] + [film, save, damaged]
    list(ThreadPoolExecutor(4).map(lambda job: job(), jobs))
    return 'back in the field, in a battle, from the menu and twice; nothing of a film; the save is on the card'


def window_end():
    """told to end in every way at any moment, also inside a save: at once, in order, and the card is whole"""
    def one(number):
        title = 'window_end-%d' % number
        card = copy_card(title)
        way = (signal.SIGTERM, signal.SIGINT, signal.SIGHUP)[number % 3]
        if number < 6:                                      # anywhere from the start on
            game = Game(title, card=card)
            time.sleep(0.1 + 0.7 * number)
        else:                                               # around the save
            game = Game(title, '--log=card', play=saving()[7:], card=card)
            game.wait('card read', limit=30)
            when = game.wait('card erase( "bu00:' + SAVE % TO, limit=40)
            time.sleep(max(0, when + (number - 6) * 0.018 - time.monotonic()))
        took, _ = game.end(way)
        found = state(card)
        assert found in ('old', 'new'), found
        assert took < 1, 'it takes %.1f s' % took
        return took, found

    found = list(ThreadPoolExecutor(8).map(one, range(22)))
    return '%d times, at most %.3f s; the card had the older save %d times, the new one %d times' % (
        len(found), max(took for took, _ in found), *(sum(f == want for _, f in found) for want in ('old', 'new')))


# ===== On a desktop: a window manager, a sound server (the image of port/docker/Dockerfile.test) =====

class Desktop:
    """a virtual screen with a window manager"""

    def __init__(self, number, size='1280x800', *more):
        self.env = dict(DISPLAY=':%d' % number)
        quiet = dict(stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        self.parts = [subprocess.Popen(['Xvfb', ':%d' % number, '-screen', '0', size + 'x24', *more],
                                       **quiet)]
        time.sleep(1)
        self.parts.append(subprocess.Popen(['openbox'], env=dict(os.environ, **self.env), **quiet))
        time.sleep(3)

    def do(self, *command):
        return subprocess.run(command, env=dict(os.environ, **self.env), stdout=subprocess.PIPE,
                              stderr=subprocess.DEVNULL).stdout.decode()

    def close(self):
        for part in reversed(self.parts):
            part.terminate()
            part.wait()


def desk_focus():
    desk = Desktop(31)
    game = Game('desk_focus', '--skip-intro', hz=60, env=dict(desk.env, SDL_VIDEODRIVER='x11',
                                                              SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS='0'))
    try:
        game.wait('window:')
        time.sleep(2)

        def other():                                        # another window comes up and takes the keyboard
            window = subprocess.Popen(['xev', '-event', 'keyboard'], env=dict(os.environ, **desk.env),
                                      stdout=subprocess.DEVNULL)
            return window

        start = time.monotonic()
        desk.do('xdotool', 'keydown', 'z')
        game.wait('keyboard: buttons 4000', start)
        start = time.monotonic()
        window = other()
        game.wait('buttons 0000', start)
        desk.do('xdotool', 'keyup', 'z')
        window.terminate()
        time.sleep(1)
        game.wait('controller: ', game.tell('plug'))
        game.wait('buttons 4020', (game.tell('button 0 1'), game.tell('axis 0 30000'))[0])
        start = time.monotonic()
        window = other()
        game.wait('buttons 0000', start)
        start = game.tell('button 1 1')                     # meant for the other window
        time.sleep(0.5)
        assert not any(when > start and 'buttons 2' in line for when, line in game.lines), 'plays without the focus'
        for line in 'button 1 0', 'button 0 0', 'axis 0 0':
            game.tell(line)
        window.terminate()
        time.sleep(1)
        assert [line for _, line in game.lines if ' buttons ' in line][-1].endswith('0000'), 'a button stays pressed'
        game.wait('buttons 4000', game.tell('button 0 1'))
        # the window's own cross
        desk.do('wmctrl', '-c', TITLE)
        _, log = game.end(0)
        assert 'the window is closed' in log, 'not closed by its cross'
    finally:
        game.stop()
        desk.close()
    return 'key, button and stick end with the focus, and work again after it; the cross of the window ends the game'


def desk_film():
    home = Path('/tmp/deck_film')
    home.mkdir(exist_ok=True)
    env = dict(XDG_RUNTIME_DIR=str(home), PULSE_RUNTIME_PATH=str(home), HOME=str(home), SDL_AUDIODRIVER='pulseaudio')
    server = subprocess.Popen(['pulseaudio', '-n', '--daemonize=no', '--exit-idle-time=-1', '--use-pid-file=no',
                               '-L', 'module-native-protocol-unix', '-L', 'module-null-sink sink_name=one'],
                              env=dict(os.environ, **env), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(1.5)

    def film(lumps):
        game = Game('desk_film-%d' % lumps, '--play=port/tests/start/clock.play,pictures=600', '--log=cd,win', hz=60,
                    draw='none', env=dict(env, PULSE_LATENCY_MSEC=str(lumps)))
        try:
            game.program.wait(75)
            time.sleep(0.2)
            log = game.save()
        finally:
            game.stop()
        # the blank of the first picture in the window after each new one of the film
        blanks = [int(blank) for blank in re.findall(r'film: picture \d+ of(?:(?!film: picture).)*?blank (\d+) shown', log, re.S)]
        stays = [after - before for before, after in zip(blanks, blanks[1:])]
        other = sum(stay != 4 for stay in stays)
        assert 'sound: pulseaudio' in log and len(stays) > 550, '%d pictures' % len(stays)
        assert other <= len(stays) // 50, '%d ms: %d of %d pictures do not stay four blanks' % (lumps, other, len(stays))
        return '%d ms: %d of %d' % (lumps, other, len(stays))

    try:
        return 'pictures that do not stay four blanks, with lumps of ' + ', '.join(POOL.map(film, (20, 100, 300)))
    finally:
        server.kill()
        server.wait()


def desk_sound():
    home = Path('/tmp/deck_sound')
    home.mkdir(exist_ok=True)
    env = dict(os.environ, XDG_RUNTIME_DIR=str(home), PULSE_RUNTIME_PATH=str(home), HOME=str(home))

    def server():
        started = subprocess.Popen(['pulseaudio', '-n', '--daemonize=no', '--exit-idle-time=-1', '--use-pid-file=no',
                                    '-L', 'module-native-protocol-unix', '-L', 'module-null-sink sink_name=one',
                                    '-L', 'module-rescue-streams'],
                                   env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        time.sleep(1.5)
        return started

    def loudest(sink):
        heard = subprocess.run(['timeout', '1.5', 'parec', '-d', sink + '.monitor', '--format=s16le'], env=env,
                               stdout=subprocess.PIPE).stdout
        return max(abs(int.from_bytes(heard[i:i + 2], 'little', signed=True)) for i in range(0, len(heard) - 1, 26))

    # without a server at first
    settings = {name: env[name] for name in ('XDG_RUNTIME_DIR', 'PULSE_RUNTIME_PATH', 'HOME')}
    game = walk('desk_sound', hz=60, draw='none', env=dict(settings, SDL_AUDIODRIVER='pulseaudio'))
    first = None
    try:
        game.wait('no sound')
        time.sleep(8)
        start = time.monotonic()
        first = server()
        came = game.wait('sound: pulseaudio', start) - start
        assert loudest('one') > 200, 'silence'
        # the device goes and another takes its place, as with headphones
        subprocess.run(['pactl', 'load-module', 'module-null-sink', 'sink_name=two'], env=env, stdout=subprocess.DEVNULL)
        modules = subprocess.run(['pactl', 'list', 'short', 'modules'], env=env, stdout=subprocess.PIPE).stdout.decode()
        number = next(line.split()[0] for line in modules.splitlines() if 'sink_name=one' in line)
        subprocess.run(['pactl', 'unload-module', number], env=env)
        time.sleep(1)
        assert loudest('two') > 200, 'silence on the second device'
        # the whole sound system goes, and comes back
        start = time.monotonic()
        first.kill()
        first.wait()
        game.wait('the sound device is gone', start)
        time.sleep(4)
        start = time.monotonic()
        first = server()
        back = game.wait('sound: pulseaudio', start) - start
        assert loudest('one') > 200, 'silence after the server came back'
        shown, uneven, _ = pace(game.end()[1])
    finally:
        game.stop()
        if first:
            first.kill()
    return ('found %.0f s after the sound system came up; goes along to another device; %.0f s after a restart; '
            '%d of %d pictures uneven meanwhile' % (came, back, uneven, shown))


def end_all(number):
    """the games that this check started, wherever they came from"""
    for process in Path('/proc').glob('[0-9]*'):
        try:
            if str((process / 'exe').readlink()).startswith('/tmp/deck/'):
                os.kill(int(process.name), number)
        except OSError:
            pass


def desk_package():
    """the package as a player has it: in a folder with an awkward name, started from elsewhere"""
    archive, name, program = ('Holmcross-linux64', 'Holmcross', 'Holmcross') if bits() == 64 else ('wildarms-linux', 'wildarms-linux', 'wildarms')
    package = OUT.parent / (archive + '.tar.gz')
    place = Path('/tmp/deck/my games $5 `new`')
    folder, home = place / name, Path('/tmp/deck/home')
    shutil.rmtree('/tmp/deck', ignore_errors=True)
    for path in place, home:
        path.mkdir(parents=True)
    subprocess.run(['tar', 'xzf', package.resolve(), '-C', place], check=True)
    disc = Path('disc/Wild Arms (USA).bin').resolve()
    data = home / '.local/share/wildarms'
    desk = Desktop(32)
    env = {name: value for name, value in dict(os.environ, HOME=str(home), SDL_AUDIODRIVER='dummy', **desk.env).items()
           if name not in ('XDG_DATA_HOME', 'WILDARMS_DISC')}

    def start(*options):
        """runs it from another folder"""
        return subprocess.Popen([folder / program, *options], cwd='/', env=env, stdin=subprocess.DEVNULL,
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    def log_with(text, what, limit=10.0):
        """waits for the log to have that text"""
        end = time.monotonic() + limit
        while True:
            log = (data / 'log.txt').read_text(errors='replace') if (data / 'log.txt').exists() else ''
            if text in log:
                return log
            assert time.monotonic() < end, '%s: %s' % (what, log[-400:])
            time.sleep(0.05)

    def finish(game):
        game.terminate()
        game.wait(5)
        return log_with('', 'the end')

    def box(what):
        for _ in range(100):
            if TITLE in desk.do('wmctrl', '-l'):
                return
            time.sleep(0.05)
        raise AssertionError(what + ': no box')

    def refused(text, what):
        game = start()
        log_with(text, what)
        box(what)
        game.kill()
        game.wait()
        time.sleep(0.3)

    try:
        refused('No disc image found', 'nothing')
        (folder / 'game.chd').write_bytes(b'x')
        refused('converted to BIN/CUE', 'a .chd')
        (folder / 'game.bin').write_bytes(b'x' * 1000)
        refused('has 1000 bytes', 'a part')
        with open(folder / 'game.bin', 'wb') as file:
            file.truncate(637163856)                            # the right size, nothing in it
        refused('no raw disc image', 'another file')
        (folder / 'game.bin').unlink()
        (folder / 'game.bin').symlink_to(disc)
        game = start('--skip-intro')
        log_with('program 1: main', 'does not start')
        box('the game')
        time.sleep(2)
        log = finish(game)
        assert 'told to end: Terminated' in log and 'pictures:' in log, 'does not end in order'
        assert all(not cards.faults(data / name) for name in ('card1.mcd', 'card2.mcd')), 'no cards'

        # a card that is none: said, and played on
        shutil.copy(CARD, data / 'card1.mcd')
        (data / 'card2.mcd').write_bytes(b'something else')
        game = start()
        log = log_with('Memory card 2 cannot be used', 'the wrong card')
        box('the wrong card')
        assert 'program 1' not in log, 'does not wait for the player'
        desk.do('xdotool', 'key', 'Return')
        log_with('program 1: boot', 'after the box')
        finish(game)

        # a new package over this one
        subprocess.run(['tar', 'xzf', package.resolve(), '-C', place], check=True)
        (data / 'card2.mcd').rename(data / 'other')
        game = start()
        log_with('program 1: boot', 'the new one')
        finish(game)
        assert (data / 'card1.mcd').read_bytes() == CARD.read_bytes(), 'the saves are gone'
        assert (data / 'other').read_bytes() == b'something else', 'the wrong card has changed'
        assert (data / 'log-previous.txt').exists(), 'no log of the time before'

        # Steam's entry
        applications = home / '.local/share/applications'
        entry, old = applications / 'holmcross.desktop', applications / 'wildarms.desktop'

        def add(text, *entries):
            words = subprocess.run(['sh', folder / 'add-to-steam.sh'], cwd='/', env=env, stdout=subprocess.PIPE,
                                  stderr=subprocess.STDOUT).stdout.decode()
            assert text in words and '0x' not in words, words
            assert sorted(applications.glob('*')) == sorted(entries), 'entries: %s' % list(applications.glob('*'))

        def starts(entry):
            valid = subprocess.run(['desktop-file-validate', entry], stdout=subprocess.PIPE)
            assert valid.returncode == 0, valid.stdout.decode()
            assert '\nName=Holmcross\n' in entry.read_text(), 'its name'
            (data / 'log.txt').unlink()
            subprocess.Popen(['gio', 'launch', entry], cwd='/', env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            log_with('program 1: boot', 'the entry')
            end_all(signal.SIGTERM)

        add('in the application menu', entry)
        starts(entry)
        written = entry.read_text()
        add('in the application menu', entry)                   # again: the same one
        assert entry.read_text() == written, 'another entry the second time'
        # the entry "Wild Arms" of before, for this folder: it becomes this one, and there is no second
        entry.rename(old)
        old.write_text(written.replace('Name=Holmcross\n', 'Name=Wild Arms\n').replace('Comment=Wild Arms (USA), a native port\n', '')
                       .replace('/%s"\n' % program, '/wildarms"\n'))
        add('in the application menu', old)
        assert old.read_text() == written, 'the old entry is not as the new one'
        starts(old)
        # and for another copy that is still there: left alone
        other = home / 'Downloads/wildarms-linux'
        other.mkdir(parents=True)
        (other / 'wildarms').write_bytes(b'')
        before = '[Desktop Entry]\nType=Application\nName=Wild Arms\nExec="%s/wildarms"\nPath=%s\nTerminal=false\n' % (other, other)
        old.write_text(before)
        add('has an entry for the game already', old)
        assert old.read_text() == before, 'the entry of another copy has changed'
        old.unlink()
        # what Steam has in its library already is not added again
        steam = home / '.local/share/Steam/userdata/1/config/shortcuts.vdf'
        steam.parent.mkdir(parents=True)
        steam.write_bytes(b'\0shortcuts\0\x000\0\1AppName\0Wild Arms\0\1Exe\0"%s/wildarms"\0' % str(other).encode())
        add('Steam has an entry for the game already', entry)
        steam.write_bytes(b'\0shortcuts\0\x000\0\1AppName\0Any\0\1Exe\0"%s"\0' % str(folder / program).encode())
        add('in its library already', entry)
        steam.unlink()
        (folder / 'game.bin').unlink()
        add('No disc image found', entry)

        # the disc away for two seconds, as after sleep, and then for good
        shutil.copy(disc, '/tmp/deck/disc.bin')
        (folder / 'game.bin').symlink_to('/tmp/deck/disc.bin')
        shutil.copy(disc, '/tmp/deck/new.bin')

        def play():                                             # started here, for the script's sake
            game = subprocess.Popen([folder / program, '--skip-intro', '--card1=%s' % copy_card('desk_package'),
                                     '--card2=none', '--play=port/tests/deck/field.play,slot=2'], env=env,
                                    stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            time.sleep(2)
            return game

        game = play()
        os.truncate('/tmp/deck/disc.bin', 0)
        log_with('cannot be read: ', 'the disc away', 30)
        time.sleep(2)
        os.rename('/tmp/deck/new.bin', '/tmp/deck/disc.bin')
        log = log_with('the disc image can be read again', 'the disc back')
        assert 'STOP' not in log, 'stopped: ' + log[-400:]
        finish(game)
        play()
        os.truncate('/tmp/deck/disc.bin', 0)
        log_with('cannot be read any more', 'the disc gone', 30)
        box('the disc gone')
    finally:
        end_all(signal.SIGKILL)
        desk.close()
        shutil.rmtree('/tmp/deck', ignore_errors=True)
    return 'four wrong discs named; saves stay under a new package; the entry for Steam starts it; a disc away for seconds'


def bits():
    """32 or 64: what kind of program it is (PROGRAM=build/port/wasm/x86-64/wildarms is the 64-bit one)"""
    with open(PROGRAM, 'rb') as file:
        return 32 * file.read(5)[4]


def build_shim():
    subprocess.run(['gcc', '-m%d' % bits(), '-shared', '-fPIC', '-O2', '-Wall', '-o', SHIM, 'port/tests/deck_shim.c', '-ldl'],
                   check=True)


def main():
    checks = [(name, value) for name, value in globals().items() if name.startswith(('card_', 'window_', 'desk_'))]
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    build_shim()

    def attempt(one):
        try:
            return one[0], True, one[1]()
        except AssertionError as error:
            return one[0], False, str(error)

    failed = 0
    chosen = [one for one in checks if not names or any(one[0].startswith(name) for name in names)]
    if not all(map(shutil.which, ('Xvfb', 'openbox', 'xdotool', 'pulseaudio'))):
        for title, _ in [one for one in chosen if one[0].startswith('desk_')]:
            print('%-16snot tried: needs the image of port/docker/Dockerfile.test' % title)
        chosen = [one for one in chosen if not one[0].startswith('desk_')]
    for title, good, text in ThreadPoolExecutor(3).map(attempt, chosen):
        print('%-16s%s %s' % (title, 'ok:' if good else 'FAILS:', text), flush=True)
        failed += not good
    print('\n%d of %d ok' % (len(chosen) - failed, len(chosen)))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
