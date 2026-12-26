#!/usr/bin/env python3
"""settings.py -- the settings menu and its file; eight runs at a time, about a minute

    port/pk port/tests/settings.py [NAME...]

NAME picks checks by the start of their names; without one, all of them.

    file_read       every way to write the file; unknown lines, wrong values, damaged files, a file cut off anywhere
    file_write      what the menu changes is in the file, and nothing else of it has changed; "All defaults"
    file_place      no file, a folder that cannot be written, a link, no file at all without a window, one that is damaged
    file_order      the command line wins over the file, the file over the defaults
    same_...        the same play with the menu opening every second or so and without it: the same memory at the end,
                    in the field, a dialogue, on the way through doors, in the menus, a battle, a save, from the title on
    closing         the button that closes the menu, or was held when it opened, does not reach the game
    quit            "Quit game", over the title, at the saves, in the field and in a battle: asked twice, and then as the window's close box:
                    exit code 0, what was changed in the settings file, the card as it was
    ring            the two icons of the port in the game's main menu: with the cursor on each, each opens its page, and back to the icon; and square, which
                    opens the save states from any icon
    entry           the way in from the game's own Options window
    pages           the pages behind its other entries, and the way on from them to the game's own page and back
    frame           the menu has the windows that the player has drawn in the game's own editor
    busy            no menu over a film; over the logos, the title and the choice of a save there is one
    startline       the title and the choice of a save say what opens it there, and the page of the save states, and those buttons do; what is chosen stays; not in the
                    game's own Options, "Load"; the title's secret sequence of buttons works as ever
    dithering, volume, start    what these options do
    clock           by the real clock, with a window: the game loses no time, and its pictures come evenly again

These need a desktop, which the image wildarms-test has (port/tests/deck.py):

    desk_keys       F1, F10, F11 and Alt+Enter, and that the file keeps them; the menu with the keyboard beside a controller
    desk_quit       "Quit game" from the full screen
    desk_window     the window follows the menu: full screen, whole numbers

What it writes goes to build/port/settings/ (never into git): the logs, the pictures, and sheet.png with the ways in and
every row of the menu.
"""
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import time
import wave
from array import array
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import deck                                         # noqa: E402
from deck import CARD, PROGRAM, shim                # noqa: E402

OUT = Path('build/port/settings')
PLAYS = 'port/tests/settings/'
OWN = Path('build/port/cards/wild-arms.72.mcd'), 14   # a save with a window its player has drawn
SLOT, SEAL = 12, 1                                  # a save on a map with fights, and one on a seal
DEFAULTS = dict(screen=0, size=0, aspect=0, strips=0, fieldzoom=2, worldzoom=2, resolution=0, smooth=0, dithering=0, sixty=0, volume=10, buttons=0, keyboard=0,
                smallmap=0, maplook=0, maprooms=0, mapchests=0, mapcount=0, mapcontents=0, mappeople=0, mapshops=0, maptrail=0, mapdark=0,
                largemap=0, earlyworldmap=0, worldonmap=0, mapplaces=1,
                battle=0, battlespeed=0, enemyhp=0, partyhp=0, enemyweakness=0, idleinmenus=0, itemfix=0, forward=0, start=0)
ROWS = list(DEFAULTS)                               # in the menu's order


def line_of(name):
    """how often down it is to that option from the first line: "Achievements" and "Save states" are before all of them"""
    return ROWS.index(name) + 2


# numbers of buttons; these have no line there
DEFAULTS.update(achievements=0, mapbutton=9, mapbutton2=0,
                speedbutton=11, speedbutton2=20, quicksavebutton=10, quicksavebutton2=23, quickloadbutton=10, quickloadbutton2=24)
OTHER = dict(screen=('full', 1), size=('whole', 1), aspect=('16:10', 1), strips=('filled', 1), fieldzoom=('4/3', 3), worldzoom=('2', 5),
             resolution=('2', 1), smooth=('off', 1),
             dithering=('off', 1), sixty=('on', 1), volume=('3', 3), buttons=('ps5', 1), keyboard=('beside', 1),
             smallmap=('upperright', 1), largemap=('on', 1), earlyworldmap=('on', 1), worldonmap=('explored', 1), maplook=('flat', 1),
             maprooms=('whole', 1), mapchests=('hidden', 2), mapcount=('on', 1), mapplaces=('off', 0), mapcontents=('on', 1),
             mappeople=('on', 1), mapshops=('all', 2), maptrail=('on', 1), mapdark=('on', 1),
             battle=('quick', 1), battlespeed=('3', 2), enemyhp=('always', 2), partyhp=('on', 1), enemyweakness=('analyzed', 1), idleinmenus=('on', 1),
             itemfix=('on', 1), forward=('2', 1), start=('saves', 1),
             achievements=('on', 1), mapbutton=('touchpad', 19), mapbutton2=('r1', 4),
             speedbutton=('back2', 15), speedbutton2=('f', 21),
             quicksavebutton=('back1', 14), quicksavebutton2=('f9', 24), quickloadbutton=('back3', 16), quickloadbutton2=('f5', 23))
# each: a word of the file and its value
POOL = ThreadPoolExecutor(8)
deck.OUT = OUT


def run(title, *options, play=None, card=None, settings=None, env=None, save_log=True, limit=60, intro=False):
    """runs the program without a window; gives its log"""
    command = ['timeout', str(limit), PROGRAM, '--headless', '--fast', '--log=sys', '--card2=none']
    if card:
        copy = OUT / (title + '.mcd')
        shutil.copy(CARD if card is True else card, copy)
        command.append('--card1=%s' % copy)
    else:
        command.append('--card1=none')
    command += [] if intro else ['--skip-intro']
    command += ['--settings=%s' % settings] if settings else []
    command += ['--play=' + PLAYS + play] if play else ['--frames=1']
    done = subprocess.run(command + list(options), stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          env=dict(os.environ, **(env or {})))
    log = done.stdout.decode('latin1')
    if save_log:
        (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d %s' % (title, done.returncode, ''.join(
        re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)[-1:]))
    return log


def in_effect(log, skip_intro=True):
    """what the options are after the command line and the file; run() itself asks for --skip-intro"""
    found = dict(DEFAULTS, start=int(skip_intro))
    found.update((name, int(value)) for name, value in re.findall(r'settings: (\w+) is (\d+)(?: \(|$)', log, re.M))
    return found


def is_picture_same(one, other):
    return (OUT / one).read_bytes() == (OUT / other).read_bytes()


# ===== The file =====

def file_read():
    every = ''.join('%s = %s\n' % (name, word) for name, (word, _) in OTHER.items())
    all_set = {name: value for name, (_, value) in OTHER.items()}
    quiet = dict(DEFAULTS, start=1)

    cases = {
        'every': (every, all_set, 0),
        'windows': ('\ufeff' + every.replace('\n', '\r\n'), all_set, 0),            # as Windows' editor writes it
        'loose': (every.replace(' = ', '=').upper() + '\n\n  # Volume = 1\n', all_set, 0),
        'spaces': (every.replace(' =', '\t =  ').replace('\n', '   # and why\n').rstrip('\n'), all_set, 0),
        'twice': ('volume = 2\nvolume = 4\n', dict(quiet, volume=4), 0),
        'unknown': ('widescreen = 16:9\nvolume = 4\nhello\n= 3\n===\n', dict(quiet, volume=4), 4),
        'wrong': ('volume = 11\nvolume = -1\nvolume = loud\nvolume = 7up\nvolume =\nvolume\nsize = 3\nscreen = 1\n'
                  'volume = 99999999999999999999\ndithering = off\n', dict(quiet, dithering=1), 9),
        'long': ('volume = ' + '4' * 5000 + '\n' + 'x' * 5000 + ' = 1\nvolume = 5', dict(quiet, volume=5), 2),
        'before': ('mapchests = on           # off, on\nmappeople = on\n', dict(quiet, mapchests=1, mappeople=1), 0),  # it had two choices
        'darker': ('maplook = dark\n', quiet, 0),                                             # a look that is no more
        'select': ('largemap = select        # off, select\n', dict(quiet, largemap=1), 0),     # and this one another word
        # when each map had two of its own; the small one's are gone, and that is no fault
        'buttons': ('largemapbutton = l3\nlargemapbutton2 = tab\nsmallmapbutton = back1\nsmallmapbutton2 = none\nvolume = 4\n',
                    dict(quiet, mapbutton=10, mapbutton2=20, volume=4), 0),
        'empty': ('', quiet, 0),
        'zeros': ('volume = 4\n' + '\0' * 100, quiet, 1),
        'huge': ('volume = 4\n' + 'a' * 70000, quiet, 1),
    }

    def one(title):
        text, wanted, complaints = cases[title]
        path = OUT / ('read-%s.txt' % title)
        path.write_bytes(text.encode())
        log = run('file_read-' + title, settings=path)
        found = in_effect(log)
        assert found == wanted, '%s: %s' % (title, found)
        said = len(re.findall(r'settings: (?:line|build)', log))
        assert said == complaints, '%s: %d messages, not %d' % (title, said, complaints)
        assert path.read_bytes() == text.encode(), title + ': the file has changed'

    def damaged(number):
        dice = random.Random(number)
        data = bytearray(every.encode())
        if number < len(data):
            data = data[:number]                            # cut off anywhere
        else:
            for _ in range(dice.randrange(1, 30)):
                data[dice.randrange(len(data))] = dice.choice((dice.randrange(256), dice.randrange(32, 127), 10, 61))
        path = OUT / ('damaged-%d.txt' % number)
        path.write_bytes(data)
        run('', settings=path, save_log=False)
        path.unlink()

    list(POOL.map(one, cases))
    count = len(every) + 40
    list(POOL.map(damaged, range(count)))
    return '%d files read as they should be; %d cut off or damaged ones harm nothing' % (len(cases), count)


def change(title, row, steps, path, **more):
    return run(title, play='change.play,row=%d,steps=%d,picture=build/port/settings/%s' % (row, steps, title),
               settings=path, **more)


def file_write():
    mine = '# my own remarks\nwidescreen = 16:9\n\nVolume=4 # not too loud\ngarbage\nvolume = 6\n'

    def one(name):
        row, path = line_of(name), OUT / ('write-%s.txt' % name)
        path.write_text(mine)
        # to the right, to the other choice, or one louder; from the last choice (on) that is the first one (off)
        value = OTHER[name][1]
        steps = 1 if name == 'volume' or value < DEFAULTS[name] else value - DEFAULTS[name]
        change('file_write-' + name, row, steps, path)
        now, before = path.read_text().splitlines(), mine.splitlines()
        if name == 'volume':
            assert now[:3] == before[:3] and re.match(r'volume = 7 +# 0 to 10$', now[3]) and now[4:] == before[4:5], now
        else:
            word = 'intro' if name == 'start' else OTHER[name][0]       # it was at "saves", by the command line
            assert now[:-1] == before and re.match(r'%s = %s +# [\w:/]+(, [\w:/]+)+$' % (name, word), now[-1]), now
        found = in_effect(run('file_write-again', settings=path, save_log=False))
        assert found == dict(DEFAULTS, start=1, volume=7 if name == 'volume' else 6,
                             **({name: value} if name not in ('volume', 'start') else {})), found

    list(POOL.map(one, ROWS))
    # all the way round is no change, and nothing is written
    path = OUT / 'write-round.txt'
    path.write_text(mine)
    log = change('file_write-round', line_of('size'), 2, path)
    assert path.read_text() == mine and 'written to' not in log, 'written without a change'
    # all defaults
    path = OUT / 'write-defaults.txt'
    path.write_text(mine + ''.join('%s = %s\n' % (n, w) for n, (w, _) in OTHER.items()))
    run('file_write-defaults', play='defaults.play', settings=path)
    assert path.read_text() == '# my own remarks\nwidescreen = 16:9\n\ngarbage\n', path.read_text()
    return '%d options written, each alone; remarks and unknown lines stay; "All defaults" takes them all out' % len(ROWS)


def file_place():
    data = OUT / 'home'
    shutil.rmtree(data, ignore_errors=True)
    data.mkdir()
    # without a window nothing is read or written that was not asked for
    own = data / 'wildarms/settings.txt'
    own.parent.mkdir()
    own.write_text('volume = 3\n')
    log = change('file_place-none', line_of('size'), 1, None, env=dict(XDG_DATA_HOME=str(data.resolve())))
    assert 'size is 1 now' in log and in_effect(log)['volume'] == 10, 'the player\'s file is read'
    assert own.read_text() == 'volume = 3\n' and len(list(own.parent.iterdir())) == 1, 'the player\'s file is written'
    # a new file, in folders that are not there
    path = data / 'a/b/settings.txt'
    change('file_place-new', line_of('size'), 1, path)
    text = path.read_text()
    assert text.startswith('# Holmcross') and text.count('\n') == 2 and 'size = whole' in text, text
    assert [p.name for p in path.parent.iterdir()] == ['settings.txt'], 'something is left beside it'
    # nothing changed: no file
    path = data / 'c/settings.txt'
    change('file_place-nothing', 0, 0, path)
    assert not path.parent.exists(), 'a file without a change'
    # a link stays one
    path, target = data / 'link.txt', data / 'target.txt'
    target.write_text('volume = 4\n')
    path.symlink_to('target.txt')
    change('file_place-link', line_of('size'), 1, path)
    assert path.is_symlink() and 'size = whole' in target.read_text(), 'the link is gone'
    # a damaged one stays beside the new one
    path, damage = data / 'damaged.txt', b'volume = 4\n\0\1\2'
    path.write_bytes(damage)
    change('file_place-damaged', line_of('size'), 1, path)
    assert 'size = whole' in path.read_text() and (data / 'damaged.txt.old').read_bytes() == damage
    # places where nothing can be written: the menu says so, the game goes on with the change
    folder = data / 'folder.txt'
    folder.mkdir()
    for title, path in ('readonly', 'extracted/settings.txt'), ('folder', folder):
        log = change('file_place-' + title, line_of('size'), 1, path)
        assert 'size is 1 now' in log and 'cannot be written: ' in log, title + ': no message'
        assert is_picture_same('file_place-%s-closed.png' % title, 'file_place-link-closed.png') is False, 'not said'
    return 'none, new, a link, damaged, not to be written; without a window the player\'s own is left alone'


def file_order():
    path = OUT / 'order.txt'
    path.write_text(''.join('%s = %s\n' % (name, word) for name, (word, _) in OTHER.items()))
    text = path.read_text()
    options = dict(screen='--no-fullscreen', size='--scale=fit', aspect='--aspect=4:3', strips='--no-fill-strips',
                   fieldzoom='--field-zoom=original', worldzoom='--world-zoom=original', resolution='--resolution=1',
                   smooth='--smooth', dithering='--dither', sixty='--no-sixty', buttons='--buttons=playstation', volume='--volume=9',
                   battle='--no-quick-battle', battlespeed='--battle-speed=1',
                   enemyhp='--enemy-hp=off', partyhp='--no-party-hp', enemyweakness='--enemy-weakness=off',
                   idleinmenus='--no-idle-in-menus', itemfix='--no-item-fix', forward='--fast-forward=off',
                   speedbutton='--speed-button=r3', speedbutton2='--speed-button2=tab', mapbutton='--map-button=select', mapbutton2='--map-button2=none',
                   quicksavebutton='--quick-save-button=l3', quicksavebutton2='--quick-save-button2=f5',
                   quickloadbutton='--quick-load-button=l3', quickloadbutton2='--quick-load-button2=f9',
                   smallmap='--small-map=off', largemap='--large-map=off', earlyworldmap='--no-early-world-map', worldonmap='--world-on-map=whole', maplook='--map-look=tiles',
                   maprooms='--map-rooms=seen', mapchests='--no-map-chests', mapcount='--no-map-count', mapplaces='--map-places',
                   mapcontents='--no-map-contents', mappeople='--no-map-people', mapshops='--no-map-shops', maptrail='--no-map-trail', mapdark='--no-map-dark', keyboard='--no-keyboard',
                   achievements='--no-achievements')
    found = in_effect(run('file_order', *options.values(), settings=path))
    assert found == dict(DEFAULTS, volume=9, start=1), found
    assert in_effect(run('file_order-look', '--map-look=dark', settings=path))['maplook'] == 0, 'the look that is no more'
    # the names of the maps' buttons before, over the file
    found = in_effect(run('file_order-names', '--large-map-button=l3', '--large-map-button2=none', '--small-map-button=back1',
                          '--small-map-button2=none', settings=path))
    assert found == dict({name: value for name, (_, value) in OTHER.items()}, mapbutton=10, mapbutton2=0), found
    # changed in the menu it is written, and the command line's other options are not
    log = run('file_order-change', *options.values(), settings=path,
              play='change.play,row=%d,steps=1,picture=build/port/settings/file_order' % line_of('volume'))
    assert 'volume is 10 now' in log, 'not changed'
    assert re.sub(' +#.*', '', path.read_text()) == text.replace('volume = 3', 'volume = 10'), path.read_text()
    for wrong in '--volume=11', '--volume=', '--scale=2', '--resolution=5', '--aspect=4:4', '--field-zoom=3', '--screen=16:9', '--settings=':
        code = subprocess.run([PROGRAM, '--headless', wrong], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode
        assert code == 1, wrong + ' is taken'
    return 'the command line, then the file, then the defaults; only what the menu changes is written'


# ===== The game stands still =====

# What the sound driver has in memory about which effect sounds on which of the chip's voices, and for how long. That
# hangs on the voices the music has free, and the music plays on while the menu is open.
VOICES = ((0x80104A70, 0x18), (0x80104F10, 0x60), (0x800F7EB8, 0x30))       # voiceSlots, voiceSfx, voiceFrames


QUITS = 'saves', 'title', 'field', 'battle'          # the numbers in quit.play
SCENES = ('', 'field', 'battle', 'menus', 'walk', 'save', 'title', 'talk')   # the numbers in same.play


def same(scene, slot, every=40, seeds=(1, 2, 3), intro=False):
    def one(seed, every):
        title = 'same_%s-%d-%d' % (scene, seed, every)
        log = run(title, card=True, limit=100, intro=intro,
                  play='same.play,scene=%s,slot=%d,seed=%d,every=%d,name=%s/%s' % (SCENES.index(scene), slot, seed, every, OUT, title))
        path = OUT / (title + '.ram')
        memory = bytearray(path.read_bytes())
        path.unlink()
        for at, size in VOICES:
            memory[at - 0x80000000:at - 0x80000000 + size] = bytes(size)
        return (memory, (OUT / (title + '.png')).read_bytes(), (OUT / (title + '.mcd')).read_bytes(),
                log.count('the menu opens'), log.count('not now'))

    runs = list(ThreadPoolExecutor(4).map(lambda pair: one(*pair), [(seed, n) for seed in seeds for n in (0, every)]))
    opened = refused = 0
    for seed, without, other in zip(seeds, runs[::2], runs[1::2]):
        differ = [0x80000000 + i for i, (a, b) in enumerate(zip(without[0], other[0])) if a != b]
        assert not differ, 'seed %d: %d bytes of memory differ, the first at 0x%08X' % (seed, len(differ), differ[0])
        assert without[1] == other[1], 'seed %d: another picture' % seed
        assert without[2] == other[2], 'seed %d: another memory card' % seed
        assert other[3], 'the menu has not opened'
        opened, refused = opened + other[3], refused + other[4]
    text = 'opened %d times in %d runs; memory, picture and card are the same' % (opened, len(seeds))
    return text + ('; %d times it did not open' % refused if refused else '')


def same_field():
    return same('field', SLOT)


def same_walk():
    return same('walk', SLOT)


def same_talk():
    return same('talk', SLOT, every=8)


def same_menus():
    return same('menus', SLOT)


def same_battle():
    return same('battle', SLOT)


def same_save():
    text = same('save', SEAL, every=2)
    assert 'did not open' in text, 'never asked for while the card was written'
    return text


def same_title():
    return same('title', SLOT, intro=True)


# ===== Ways in and out =====

def closing():
    run('closing', play='closing.play,slot=%d' % SLOT, card=True)
    return 'circle, F1, "Back" and other buttons held on: the game sees none of them, and the next press again'


def quit():
    def one(place):
        path = OUT / ('quit-%s.txt' % place)
        path.write_text('volume = 4\n')
        log = run('quit-' + place, settings=path, card=True, intro=place == 'title',
                  play='quit.play,place=%d,slot=%d,name=%s/quit-%s' % (QUITS.index(place), SLOT, OUT, place))
        assert 'the player quits' in log and 'goes on' not in log.split('last time')[1], place + ': not that way'
        assert re.match('volume = 5 ', path.read_text()), place + ': the settings are not kept'
        assert (OUT / ('quit-%s.mcd' % place)).read_bytes() == Path(CARD).read_bytes(), place + ': another card'

    list(POOL.map(one, QUITS))
    return ', '.join(QUITS) + ': asked twice, and out with what was changed kept'


def ring():
    def one(shape):
        name, options = shape
        log = run('ring-' + name, *options, play='ring.play,slot=%d,name=%s/ring-%s' % (SLOT, OUT, name), card=True)
        opened = re.findall(r'the menu opens(?:, page (.*))?', log)
        assert opened == ['Achievements', 'Save states', 'Save states', 'Settings', 'Save states'], 'opened: %s' % opened

    list(POOL.map(one, RINGS.items()))
    for name in RINGS:
        compare.sheet(OUT / ('ring-%s.png' % name), 3, *(OUT / ('ring-%s-%d.png' % (name, place)) for place in range(8)))
    return 'eight icons, the last of them "Options"; each of the port\'s opens its page and is left with the cursor on it: ' + ', '.join(RINGS)


def entry():
    log = run('entry', play='entry.play,slot=%d' % SLOT, card=True)
    opened = re.findall(r'the menu opens, page (.*)', log)
    assert opened == ['Settings', 'Controller'], 'opened: %s' % opened
    before, after = (compare.read_png(str(OUT / name)) for name in ('entry-2.png', 'entry-4.png'))
    changed = [y for y, rows in enumerate(zip(before, after)) if rows[0] != rows[1]]
    assert not changed or max(changed) - min(changed) < 14, 'the Options window has changed'        # the cursor moves
    return '"Settings" after the original entries opens it, and it closes to the same window'


def pages():
    log = run('pages', play='pages.play,slot=%d,name=%s/page' % (SLOT, OUT), card=True)
    opened = re.findall(r'the menu opens(?:, page (.*))?', log)
    assert opened == ['Controller', 'Sound', 'Screen', 'Map', 'Settings', 'Save states', 'Achievements', ''], 'opened: %s' % opened
    log = run('originals', play='originals.play,slot=%d,name=%s/original' % (SLOT, OUT), card=True)
    opened = re.findall(r'the menu opens(?:, page (.*))?', log)
    assert opened == ['Controller', 'Sound', 'Screen', 'Screen'], 'opened: %s' % opened
    return 'seven pages, and all of them by the sticks; the game\'s own pages behind the first three, and "Load"'


def frame():
    """the menu's windows are the ones of the game, also when the player has drawn them"""
    def one(name, card, slot):
        run('frame-' + name, play='frame.play,slot=%d,name=%s' % (slot, name), card=card)
        return [row[24:296] for row in compare.read_png(str(OUT / ('frame-%s.png' % name)))[4:12]]

    assert one('usual', True, SLOT) != one('own', *OWN), 'the same frame'
    return 'the windows a player has drawn are the menu\'s as well'


def busy():
    log = run('busy', play='busy.play', card=True, intro=True)
    film = log[log.index('program 2: opening'):log.index('the film is over')]
    assert 'the menu opens' not in film and film.count('not now') >= 10, 'opened over the film'
    assert log.count('the menu opens') == 3, 'opened %d times' % log.count('the menu opens')
    return 'asked %d times during the film and not opened; over the logos, the title and the saves it is' % (
        film.count('not now'))


def startline():
    log = run('startline', play='startline.play,slot=%d,name=%s/startline' % (SLOT, OUT), card=True, intro=True)
    opened = re.findall(r'the menu opens(?:, page (.*))?', log)
    assert opened == ['', 'Save states', '', '', 'Save states', 'Save states', ''], 'opened: %s' % opened
    part, whole = (compare.read_png(str(OUT / ('startline-title-%s.png' % name))) for name in ('menu', 'whole'))
    by = len(part[0]) // 320                        # the title has more dots than the game
    bright = lambda rows, y: [min(dot) > 0xC0 for dot in rows[y * by][30 * by:150 * by]]      # the letters; there is no value so far left
    row, first = 16, 34 + 11                        # setmenu.c's ROW_H and LIST_Y
    assert all(bright(part, y) == bright(whole, y) for y in range(first, first + row)), 'the first line is another one'
    assert any(any(bright(whole, y)) for y in range(first + row, first + 2 * row)), 'nothing on the second line'
    assert all(bright(part, y) == bright(whole, y + row) for y in range(first + row, first + 6 * row)), 'more is gone than "Save states"'

    code = run('startline-code', play='startcode.play', intro=True)
    assert 'the menu opens' not in code
    return 'settings and save states on the title and at the saves, there and back; not in its own Options; the menu there has all but "Save states"; the secret sequence works'


# ===== What the options do =====

def dithering():
    def one(name, change, *options):
        run('dithering-' + name, *options, card=True,
            play='pictures.play,slot=%d,dither=%d,row=%d,name=%s' % (SLOT, change, line_of('dithering'), name))

    list(POOL.map(lambda args: one(*args), (('on', 0), ('menu', 1), ('option', 0, '--no-dither'))))
    assert is_picture_same('battle-menu.png', 'battle-option.png'), 'the menu and --no-dither differ'
    assert not is_picture_same('battle-menu.png', 'battle-on.png'), 'no difference'
    return 'a battle with it, without it by the menu, and by the command line'


def sound_of(path):
    with wave.open(str(path)) as file:
        return array('h', file.readframes(file.getnframes()))


def volume():
    def one(name, change, *options):
        path = OUT / ('volume-%s.wav' % name)
        run('volume-' + name, '--wav=%s' % path, *options, card=True,
            play='volume.play,slot=%d,change=%d,row=%d' % (SLOT, change, line_of('volume')))
        return sound_of(path)

    full, ten, seven, one_, none, menu = POOL.map(lambda args: one(*args), (
        ('none', 0), ('10', 0, '--volume=10'), ('7', 0, '--volume=7'), ('1', 0, '--volume=1'), ('0', 0, '--volume=0'),
        ('menu', 1)))
    assert max(map(abs, full)) > 2000, 'nothing to hear'
    assert full == ten, 'the volume changes the sound at 10'
    assert not any(none), 'not silent at 0'
    for name, now, part in ('7', seven, 0.49), ('1', one_, 0.01):
        off = max(abs(a * part - b) for a, b in zip(full, now))
        assert off < 1 + 32768 * 0.0011, 'at %s off by %.0f' % (name, off)
    # changed on the way: the same up to there, and a quarter of it at the end, without a jump
    opened = next(i for i, (a, b) in enumerate(zip(full, menu)) if a != b)
    assert opened > 44100 * 2 * 4, 'different before the menu'
    jump = max(abs(a - b) for a, b in zip(menu[opened::2], menu[opened + 2::2]))
    usual = max(abs(a - b) for a, b in zip(full[::2], full[2::2]))
    assert jump <= usual * 1.5, 'a jump of %d, the music has %d' % (jump, usual)
    loud = sum(a * a for a in full[-44100 * 6:]) ** 0.5
    soft = sum(a * a for a in menu[-44100 * 6:]) ** 0.5
    assert 0.15 < soft / loud < 0.35, 'at 5 it is %.2f of what it was' % (soft / loud)
    for path in OUT.glob('volume-*.wav'):
        path.unlink()
    return 'at 10 not a bit differs, at 7 and 1 it is 0.49 and 0.01 of it, at 0 silent; 5 in the menu: %.2f' % (soft / loud)


def start():
    path = OUT / 'start.txt'
    path.write_text('start = saves\n')
    log = run('start-saves', settings=path, intro=True)
    assert 'program 1: main' in log, 'not at the saves'
    log = run('start-intro', '--intro', settings=path, intro=True)
    assert 'program 1: boot' in log, '--intro does not win'
    return 'straight to the saves by the file; --intro wins over it'


def clock():
    """with a window and by the real clock: three times in the menu, for a second and more"""
    card = OUT / 'clock.mcd'
    shutil.copy(CARD, card)
    path = OUT / 'clock.txt'
    path.unlink(missing_ok=True)
    game = deck.Game('clock', '--settings=%s' % path, play=PLAYS + 'stand.play,slot=2', card=card, hz=60, draw='none')
    try:
        time.sleep(1)
        game.wait('controller: ', game.tell('plug'))
        time.sleep(7)
        for press in ('button 7 ', 'button 8 '), ('button 8 ', 'button 7 '), ('button 7 ', 'button 8 '):
            begin = game.tell(press[0] + '1')
            game.tell(press[1] + '1')
            opened = game.wait('the menu opens', begin, 2)
            assert opened - begin < 0.1, 'it takes %.2f s to open' % (opened - begin)
            for line in press:
                game.tell(line + '0')
            time.sleep(1.2)
            game.tell('button 12 1')
            time.sleep(0.1)
            game.tell('button 12 0')
            time.sleep(0.1)
            end = game.tell('button 1 1')
            game.wait('the game goes on', end, 2)
            game.tell('button 1 0')
            time.sleep(2)
        host = time.monotonic() - game.lines[0][0]
        _, log = game.end()
    finally:
        game.stop()
    shown, uneven, skipped = deck.pace(log)
    assert 'behind' not in log, 'vertical blanks lost'
    assert uneven < 40 and skipped < 10, '%d of %d pictures uneven, %d skipped' % (uneven, shown, skipped)
    seen = int(re.search(r'(\d+) vertical blanks', log).group(1)) / 59.94
    assert 3 < host - seen < 6, 'the game has seen %.1f of %.1f seconds' % (seen, host)
    return 'the game has seen %.1f of %.1f seconds; %d of %d pictures uneven, %d skipped' % (seen, host, uneven, shown,
                                                                                            skipped)


# ===== The desktop =====

def screen_of(folder):
    """what the virtual screen shows: (width, height, a function of x and y)"""
    data = (folder / 'Xvfb_screen0').read_bytes()
    head = struct.unpack('>25I', data[:100])
    size, width, height, row, colours = head[0], head[4], head[5], head[12], head[19]
    first = size + colours * 12
    return width, height, lambda x, y: data[first + y * row + x * 4:first + y * row + x * 4 + 3]


def border(folder):
    """how many rows at the top and columns at the left of a full screen are black"""
    width, height, dot = screen_of(folder)
    rows = next(y for y in range(height) if any(dot(x, y) != b'\0\0\0' for x in range(width // 2 - 150, width // 2 + 150, 7)))
    columns = next(x for x in range(width) if any(dot(x, y) != b'\0\0\0' for y in range(height // 2 - 150, height // 2 + 150, 7)))
    return rows, columns


def desk_keys():
    home = OUT / 'desk_keys'
    shutil.rmtree(home, ignore_errors=True)
    (home / 'wildarms').mkdir(parents=True)
    path = home / 'wildarms/settings.txt'
    desk = deck.Desktop(41)
    env = dict(desk.env, SDL_VIDEODRIVER='x11', XDG_DATA_HOME=str(home.resolve()))
    game = deck.Game('desk_keys', '--skip-intro', screen=None, hz=60, env=env)

    def key(name, text=None):
        begin = time.monotonic()
        desk.do('xdotool', 'key', '--delay', '60', name)
        return game.wait(text, begin, 4) if text else time.sleep(0.3)

    def is_full():
        return 'FULLSCREEN' in desk.do('xprop', '-name', deck.TITLE, '_NET_WM_STATE')

    try:
        game.wait('window:')
        time.sleep(3)
        assert not path.exists() and not is_full(), 'it starts with something set'
        key('F11', 'settings: written')
        assert is_full() and 'screen = full' in path.read_text(), 'F11 is not kept'
        key('F10', 'settings: written')
        assert 'size = whole' in path.read_text(), 'F10 is not kept'
        key('alt+Return', 'settings: written')
        assert not is_full() and 'screen = window' in path.read_text(), 'Alt+Enter is not kept'
        # with a controller the keyboard is silent, but not in the menu
        game.wait('controller: ', game.tell('plug'))
        key('F1', 'the menu opens')
        for name in ['Down'] * line_of('dithering') + ['Right'] + ['Down'] * (line_of('volume') - line_of('dithering')):
            key(name)
        for name in 'Left', 'Left':
            key(name)
        key('F1', 'the game goes on')
        text = path.read_text()
        assert 'dithering = off' in text and 'volume = 8' in text, text
        key('F1', 'the menu opens')
        key('Escape', 'the game goes on')
        begin = time.monotonic()
        key('z')
        assert not any(when > begin and 'buttons 4000' in line for when, line in game.lines), 'the keyboard plays'
        # the option for that, and the program ends with the menu open: kept all the same
        key('F1', 'the menu opens')
        for name in ['Down'] * line_of('keyboard') + ['Right']:
            key(name)
        desk.do('wmctrl', '-c', deck.TITLE)
        game.end(0)
        assert 'keyboard = beside' in path.read_text(), 'what was changed when the window closed is lost'
        # and all of it is there the next time
        game = deck.Game('desk_keys-again', '--skip-intro', screen=None, hz=60, env=env)
        game.wait('window:')
        _, log = game.end()
        assert in_effect(log) == dict(DEFAULTS, size=1, dithering=1, volume=8, start=1, keyboard=1), in_effect(log)
    finally:
        game.stop()
        desk.close()
    return 'F1 opens and closes it, F10, F11 and Alt+Enter are kept, all is there at the next start'


def desk_quit():
    """ "Quit game" with the keyboard, in the full screen, while the music plays"""
    home = OUT / 'desk_quit'
    shutil.rmtree(home, ignore_errors=True)
    home.mkdir()
    desk = deck.Desktop(43)
    game = deck.Game('desk_quit', '--skip-intro', screen=None, hz=60,
                     env=dict(desk.env, SDL_VIDEODRIVER='x11', XDG_DATA_HOME=str(home.resolve())))

    def key(name, text=None):
        begin = time.monotonic()
        desk.do('xdotool', 'key', '--delay', '60', name)
        return game.wait(text, begin, 4) if text else time.sleep(0.3)

    try:
        game.wait('window:')
        time.sleep(3)
        key('F11')
        time.sleep(1.5)
        assert 'FULLSCREEN' in desk.do('xprop', '-name', deck.TITLE, '_NET_WM_STATE'), 'no full screen'
        key('F1', 'the menu opens')
        for name in 'Up', 'Up', 'z':
            key(name)
        assert game.program.poll() is None, 'asked only once'
        desk.do('xdotool', 'key', '--delay', '60', 'z')
        took, log = game.end(0)
        assert 'the player quits' in log and 'screen = full' in (home / 'wildarms/settings.txt').read_text(), 'not all is kept'
        assert took < 1, 'it takes %.1f s' % took
    finally:
        game.stop()
        desk.close()
    return 'from the full screen in %.2f s, exit code 0' % took


def desk_window():
    folder = Path('/tmp/desk_window')
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir()
    desk = deck.Desktop(42, '1280x800', '-fbdir', str(folder))
    env = dict(desk.env, SDL_VIDEODRIVER='x11', XDG_DATA_HOME=str(folder))
    game = deck.Game('desk_window', '--skip-intro', screen=None, env=env)

    def key(name):
        desk.do('xdotool', 'key', '--delay', '60', name)
        time.sleep(0.3)

    try:
        game.wait('window:')
        time.sleep(3)
        key('F1')
        for _ in range(line_of('screen')):
            key('Down')
        key('Right')                                        # full screen
        time.sleep(1.5)
        assert 'FULLSCREEN' in desk.do('xprop', '-name', deck.TITLE, '_NET_WM_STATE'), 'no full screen'
        fill = border(folder)
        key('Down')
        key('Right')                                        # whole numbers: at once, also in the menu
        time.sleep(0.5)
        whole = border(folder)
        key('Up')
        key('Left')
        time.sleep(1.5)
        assert 'FULLSCREEN' not in desk.do('xprop', '-name', deck.TITLE, '_NET_WM_STATE'), 'no window again'
        game.end()
    finally:
        game.stop()
        desk.close()
    # the first screen of the game is black, and the menu's windows start 16 to the right and 4 down in it: on 1280 x 800
    # 3 1/3 times as large behind a border of 107 columns, or 3 times behind 160 columns and 40 rows
    for found, wanted in (fill, (13, 160)), (whole, (52, 208)):
        assert max(abs(a - b) for a, b in zip(found, wanted)) <= 1, 'borders %s and %s' % (fill, whole)
    return 'full screen and back; the picture at 3 1/3 times its size, and at 3 times with whole numbers'


CHECKS = (file_read, file_write, file_place, file_order, same_field, same_talk, same_walk, same_menus, same_battle,
          same_save, same_title, closing, quit, ring, entry, pages, frame, busy, startline, dithering, volume, start)
ALONE = (clock, desk_keys, desk_quit, desk_window)             # these measure time


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    deck.SHIM = OUT / 'deck_shim.so'
    deck.build_shim()

    def attempt(check):
        try:
            return check.__name__, True, check()
        except AssertionError as error:
            return check.__name__, False, str(error)

    failed = tried = 0
    desk = all(map(shutil.which, ('Xvfb', 'openbox', 'xdotool')))
    for checks, together in (CHECKS, 3), (ALONE, 1):
        chosen = [one for one in checks if not names or any(one.__name__.startswith(name) for name in names)]
        for one in chosen:
            if one.__name__.startswith('desk_') and not desk:
                print('%-14snot tried: needs the image of port/docker/Dockerfile.test' % one.__name__)
        chosen = [one for one in chosen if desk or not one.__name__.startswith('desk_')]
        for title, good, text in ThreadPoolExecutor(together).map(attempt, chosen):
            print('%-14s%s %s' % (title, 'ok:' if good else 'FAILS:', text), flush=True)
            tried, failed = tried + 1, failed + (not good)
    pictures = [OUT / name for name in SHEET if (OUT / name).exists()]
    if pictures:
        subprocess.run([sys.executable, 'port/tools/compare.py', 'sheet', str(OUT / 'sheet.png'), '3', *map(str, pictures)])
    print('\n%d of %d ok; the pictures: %s' % (tried - failed, tried, OUT / 'sheet.png'))
    return failed != 0


CORNERS = 'upperright', 'upperleft', 'lowerright', 'lowerleft'
RINGS = {'4x3': (), '16x10': ('--aspect=16:10', '--resolution=3'), '16x9': ('--aspect=16:9', '--fill-strips'),
         '4x3-filled': ('--fill-strips',), '16x9-strips': ('--aspect=16:9', '--no-fill-strips'),
         **{'map-' + corner: ('--aspect=16:10', '--small-map=' + corner) for corner in CORNERS}}

SHEET = ['entry-1.png', 'entry-2.png', 'entry-3.png',
         *('page-%s.png' % name for name in ('controller', 'sound', 'screen', 'map', 'settings', 'all', 'all2', 'all3')),
         *('original-%s.png' % name for name in ('config', 'stereo', 'position')),
         'way-field.png', 'way-talk.png', 'way-battle.png', 'frame-own.png',
         *('file_write-%s.png' % name for name in ROWS), 'defaults-sure.png', 'defaults-done.png',
         'file_place-readonly-closed.png', 'way-logo.png', 'way-title.png', 'way-saves.png']

if __name__ == '__main__':
    sys.exit(main())
