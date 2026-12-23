#!/usr/bin/env python3
"""deck.py -- the program on a player's machine: his cards, and later the window; eight runs at a time

    port/pk port/tests/deck.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    card_moment   a save over an older one, ended at every frame of it: the older save or the new one, nothing else
    card_battery  the same, ended before every single call that changes the file on the disk
    card_disk     a disk that is full, that fails, or that does not let the file be put in place: the card stays
    card_wrong    files that are no card, too: not touched; a damaged card is kept when the game formats it
    card_two      two copies of the program with the same card, one after the other and at the same time
What it writes goes to build/port/deck/ (never into git).
"""
import os
import shutil
import signal
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, 'port/tools')
import cards                                        # noqa: E402

OUT = Path('build/port/deck')
PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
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


def main():
    checks = [(name, value) for name, value in globals().items() if name.startswith(('card_',))]
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    subprocess.run(['gcc', '-m32', '-shared', '-fPIC', '-O2', '-Wall', '-o', SHIM, 'port/tests/deck_shim.c', '-ldl'],
                   check=True)

    def attempt(one):
        try:
            return one[0], True, one[1]()
        except AssertionError as error:
            return one[0], False, str(error)

    failed = 0
    chosen = [one for one in checks if not names or any(one[0].startswith(name) for name in names)]
    for title, good, text in ThreadPoolExecutor(3).map(attempt, chosen):
        print('%-16s%s %s' % (title, 'ok:' if good else 'FAILS:', text), flush=True)
        failed += not good
    print('\n%d of %d ok' % (len(chosen) - failed, len(chosen)))
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
