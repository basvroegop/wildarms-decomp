#!/usr/bin/env python3
"""lower.py -- the second screen; about three minutes

    port/pk port/tests/lower.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one).

    same_...    with it, also in a shape of its own, the game is the same: memory, video memory, log and length. In the field the main menu is opened, and it is on "In-game"
                for that: below it is another picture, which has a test of its own, mainmenu.py
    above       of the pictures above only those of a battle change by it, and there the menu is gone and the party's names and HP. The arrow at a target, the numbers of
                the hits and the messages (a skill's name, what a victory brings) are where they were. The menu is below, with the small icons, and the messages are not
    enemies     of a monster below there is only what the settings for the bars and the weaknesses tell above: nothing, all, or what Analyze has told.
                With a save state from before the spell it is as before it
    map         the map below follows the settings too: what has not been explored, chests, hidden items, people
    walk        somebody who walks: in every single frame the arrow below is so far on as the leader is above, and by even steps; straight on, slanting and on the map of
                the world. On a map that does not fit it stops at last, and the map goes on under it by the same steps
    sides       the cards of a battle stand as the figures above: with the left button the arrow above and the mark below both go to the left, over the enemies and over the party
    rests       after a minute without anything new it has half the light, after ten it is black, but not while a battle's menu waits
    dark        a dark room: only its name, and the party
    row         its page is in the settings menu only when there is a second screen; the settings get into the file. Without one nothing is written of
                them, and a file that has them changes nothing and keeps them
    choices     with "Battle menus" on "In-game" the pictures above are those without a second screen, and below are the party and the enemies without the menu.
                Changed while a list is open, it goes on in the other place
    sizes       from 320 x 240 to 2160 x 1920, upright too: a picture of that size with something on it
    gone        it goes away while the game runs, and comes back with other sizes: when it is gone everything is above
    title       the logos, the film and the title have the name only
    touch       a finger gives the orders of a turn on the menu below: the commands are the same as with the buttons.
                The large lists have a test of their own, touchlists.py
    dead        one that lies at the rim, stays too long, slides away or comes where nothing is asked does nothing, and the buttons work beside it. In between the
                port's own menu opens and closes
    buttons     the speed, the save states, quick save and quick load below, on a map and in a battle
    bar         the bar at the top is the same, dot for dot, above every page, at every size, but for buttons that are dark there: "Quick load" without a quick save, and all of
                them while a page of the port is open. Without "Extra buttons" it is a thin one with the battery, and without a battery there is none
    taps        "Quick save" and "Quick load" want two taps: one does nothing, nor do two with three seconds, something else or another page between them
    battery     how full it is, another colour when that is little, the sign while it is charged; it does not light the screen again
    pace        by the real clock, one game after the other: how even the pictures above come without it and with it, and how long the game's thread is kept.
                It says how it is, for that hangs on the machine
    desk        on a desktop (the image wildarms-test, port/tests/deck.py): a window of its own with the picture in it. The game's own window has the keyboard, and
                the cross of either ends the game

What it writes goes to build/port/lower/ (never into git).
"""
import os
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import deck                                         # noqa: E402
import buttons as others                            # noqa: E402
import resolution                                   # noqa: E402
import settings                                     # noqa: E402
from deck import PROGRAM                            # noqa: E402
from resolution import BEST, read                   # noqa: E402

OUT = Path('build/port/lower')
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 1)))
THOR = '--second=1240x1080'
ON = THOR, '--second-screen'
ONE, FOUR = dict(kind=43, group=5), dict(kind=390, group=5)         # one monster that says little, and four of a kind
BAR = 39                                            # the height of the bar, of the console's dots
WEAK = dict(kind=350, group=5)                      # four that are soon beaten
CAVE = dict(toMap=37, toX=2424, toZ=1320, toDir=0, dark=0)
TOWN = dict(toMap=14, toX=1016, toZ=900, toDir=0, dark=0)
SHOP = dict(toMap=14, toX=1200, toZ=672, toDir=0)


def run(title, play, *options, intro=False, keep=False, **names):
    """a play of port/tests/lower/; its pictures by their names, as rows of bytes; keep: they stay there"""
    copy = OUT / (title + '.mcd')
    shutil.copy(BEST, copy)
    text = ''.join(',%s=%s' % pair for pair in names.items())
    done = subprocess.run(['timeout', '200', PROGRAM, '--headless', '--fast', *([] if intro else ['--skip-intro']), '--log=sys', '--card1=%s' % copy, '--card2=none',
                           '--play=%s,slot=0,name=%s%s' % (play if '/' in str(play) else 'port/tests/lower/%s.play' % play, OUT / title, text), *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    copy.unlink()
    copy.with_name(copy.name + '.maps').unlink(missing_ok=True)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d, %s' % (title, done.returncode, re.findall(r'STOP.*|play: .*', log)[-1:])
    found = {}
    for path in OUT.glob(title + '-*.png'):
        found[path.stem[len(title) + 1:]] = read(path)
        if not keep:
            path.unlink()
    return found


def colours(rows):
    return {bytes(row[x:x + 3]) for row in rows for x in range(0, len(row), 3)}


def outside(rows):
    """without the place of the box at the foot, with the party's names and HP"""
    return [row for y, row in enumerate(rows) if not 200 <= y < 232]


def part(rows, y0, y1):
    return rows[len(rows) * y0 // 100:len(rows) * y1 // 100]


# ===== The game above =====

KINDS = {'on': ON, 'on, upright': ('--second=480x854', '--second-screen')}
INGAME = '--main-menu=ingame'


def same_field():
    return resolution.same('field', {name: (*options, INGAME) for name, options in KINDS.items()})


def same_menus():
    return resolution.same('menus', KINDS)


def same_battle():
    return resolution.same('battle', KINDS)


def same_guardian():
    return resolution.same('guardian', KINDS)


def same_title():
    return resolution.same('title', KINDS)


def above():
    jobs = [(scene, name, options) for scene in ('field', 'menus', 'title') for name, options in (('off', ()), ('on', (*ON, INGAME)))]

    def one(job):
        scene, name, options = job
        title = 'above-%s-%s' % (scene, name)
        option, files = resolution.pictures(title, scene)
        resolution.run(title, scene, option, *options)
        found = [path.read_bytes() for path in files]
        for path in files:
            path.unlink()
        resolution.tidy(title)
        return found

    found = dict(zip([job[:2] for job in jobs], POOL.map(one, jobs)))
    count = 0
    for scene in 'field', 'menus', 'title':
        assert found[scene, 'off'] == found[scene, 'on'], scene + ': another picture above'
        count += len(found[scene, 'off'])

    def both(play, monsters):
        return POOL.map(lambda job: run('above-%s-%s' % (play, job[0]), play, *job[1], **monsters), (('off', (THOR,)), ('on', ON)))

    off, on = both('battle', FOUR)
    for name in 'ring', 'fight', 'aim', 'skill', 'item', 'action', 'action2':
        assert off[name] != on[name], name + ': the windows are still above'
    for name in 'action', 'action2':            # there is a skill's name in it, and numbers
        assert outside(off[name]) == outside(on[name]), name + ': more has gone than the names and the HP'
    arrow = sum(row[x] < 60 and row[x + 1] > 170 and 90 < row[x + 2] < 200 for row in on['aim'] for x in range(0, len(row), 3))
    assert arrow > 20, 'no arrow at the target: %d of its dots' % arrow
    red = sum(row[x] > 150 and row[x + 1] < 60 and row[x + 2] < 60 for row in part(on['item-lower'], 30, 74) for x in range(0, len(row), 3))
    assert red > 100, 'the window of the items has no icons: %d red dots' % red
    off, on = both('won', WEAK)
    for name in 'message', 'won1', 'won2':
        assert outside(off[name]) == outside(on[name]), name + ': not only the party\'s box has gone'
        between = [row[len(row) // 12 * 3:len(row) // 12 * 9] for row in part(on[name + '-lower'], 40, 74)]
        assert len(colours(between)) == 1, name + ': there is something between the cards and the buttons'
    return '%d pictures are the same with it; in a battle the menu is below and gone above; the arrow, the numbers, messages and spoils are above' % count


# ===== What the player may know =====

def enemies():
    def one(job):
        name, options = job
        return run('enemies-' + name, 'told', *ON, *options, **FOUR)

    kinds = dict(off=(), hp=('--enemy-hp=always',), hp_told=('--enemy-hp=analyzed',), weak=('--enemy-weakness=always',), weak_told=('--enemy-weakness=analyzed',),
                 both=('--enemy-hp=always', '--enemy-weakness=always'), party=('--party-hp',))
    found = dict(zip(kinds, POOL.map(one, kinds.items())))
    before = {name: part(pictures['before-lower'], 15, 30) for name, pictures in found.items()}
    told = {name: part(pictures['told-lower'], 15, 30) for name, pictures in found.items()}

    def bars(rows):
        return sum(row[x + 1] > max(row[x], row[x + 2]) + 60 for row in rows for x in range(0, len(row), 3))

    assert not bars(before['off']) and bars(before['hp']), 'bars: %d without the option, %d with it' % (bars(before['off']), bars(before['hp']))
    for name in 'hp_told', 'weak_told', 'party':
        assert before[name] == before['off'], name + ': tells something before the spell'
    assert len({b''.join(before[name]) for name in ('off', 'hp', 'weak', 'both')}) == 4, 'the options do not all show'
    assert told['off'] == before['off'], 'the spell tells something without the options'
    assert told['hp_told'] == told['hp'] and told['weak_told'] == told['weak'], 'after the spell'
    for name in kinds:
        back, was = found[name]['back-lower'], found[name]['before-lower']
        assert part(back, 0, 15) + part(back, 80, 100) == part(was, 0, 15) + part(was, 80, 100), name + ': with the save state it is not as before'
    return 'nothing without the options; bars, marks or both with them; "After Analyze" only after the spell, and no more with the save state from before it'


def map_():
    """drawn flat, for the tiles of a torch are others from one moment to the next"""
    kinds = dict(plain=(), whole=('--map-rooms=whole',), chests=('--map-rooms=whole', '--map-chests'), hidden=('--map-rooms=whole', '--map-chests=hidden'),
                 people=('--map-rooms=whole', '--map-people'))
    jobs = [(place, kind) for place in ('cave', 'town') for kind in kinds]
    found = dict(zip(jobs, POOL.map(lambda job: run('map-%s-%s' % job, 'place', *ON, '--map-look=flat', *kinds[job[1]], **(CAVE if job[0] == 'cave' else TOWN))['there-lower'], jobs)))

    def same(place):
        return [kind for kind in kinds if kind != 'whole' and found[place, kind] == found[place, 'whole']]

    # a chest in the cave; in the town none, but people and something hidden
    assert same('cave') == ['people'] and found['cave', 'chests'] == found['cave', 'hidden'], 'the cave: like the one with whole rooms alone is %s' % same('cave')
    assert same('town') == ['chests'], 'the town: like the one with whole rooms alone is %s' % same('town')
    return 'explored only, whole rooms, chests, what is hidden, people: each by its own setting, and nothing that is not there'


def dark():
    found = run('dark', 'place', *ON, '--map-rooms=whole', '--map-chests=hidden', **dict(CAVE, dark=1))['there-lower']
    middle = colours(part(found, 21, 80))
    assert len(middle) == 1, 'there is something on the map: %d colours' % len(middle)
    return 'no map, but the name and the party'


LEFT, SLANT = 0, 3              # ways of walk.play


def walk():
    def arrow(rows, by, title):
        """the middle of what is red, of the map's place; a dot that is half red, at its edge, counts half"""
        rows = rows[(BAR + 17) * by:-34 * by]
        found = [(x // 3, y) for y, row in enumerate(rows) for x in range(0, len(row), 3) if row[x] > 0xD0 and row[x + 1] < 0x60 and row[x + 2] < 0x50]
        assert found, 'no arrow: ' + title
        (x0, y0), (x1, y1) = map(min, zip(*found)), map(max, zip(*found))
        red = [(rows[y][x * 3] - rows[y][x * 3 + 1], x, y) for y in range(y0 - 1, y1 + 2) for x in range(x0 - 1, x1 + 2)]
        red = [(much, x, y) for much, x, y in red if much > 20 and rows[y][x * 3] > 0xD0]
        return [sum(dot[0] * dot[i] for dot in red) / sum(dot[0] for dot in red) for i in (1, 2)]

    def moved(old, new):
        """how far to the right the map lies in the newer picture"""
        def same(by):
            return sum(old[y][x * 3:x * 3 + 3] == new[y][(x + by) * 3:(x + by) * 3 + 3] for y in range(40, len(old) - 50, 7) for x in range(20, len(old[0]) // 3 - 20, 3))
        return max(range(-6, 7), key=lambda by: (same(by), -abs(by)))

    def steps(job):
        title, by, options, names = job
        found = run('walk-' + title, 'walk' if title != 'world' else 'walkworld', *options, **names)
        rows = [found['%d-lower' % (100 + i)] for i in range(names['frames'])]
        places = [arrow(row, by, title) for row in rows]
        return rows, [(new[0] - old[0], new[1] - old[1]) for old, new in zip(places, places[1:])]

    small = '--second=480x480', '--second-screen', '--map-look=flat'
    straight, slant, world, along = POOL.map(steps, (
        ('straight', 4, ON, dict(CAVE, way=LEFT, before=10, frames=40)), ('slant', 4, ON, dict(SHOP, way=SLANT, before=10, frames=16)),
        ('world', 4, ON, dict(toMap=0, toX=2800, toZ=1500, known=32767, frames=40)), ('along', 1, small, dict(SHOP, way=LEFT, before=4, frames=110))))
    by = straight[1][0][0]
    assert by < -1 and all(abs(x - by) < 0.1 and abs(z) < 0.1 for x, z in straight[1]), 'straight on: %s' % straight[1]
    assert all(0.9 < x < 1.7 and abs(x - z) < 0.3 for x, z in slant[1]), 'slanting: %s' % slant[1]
    mean = sum(x for x, _ in world[1]) / len(world[1])
    assert mean > 0.2 and all(abs(x - mean) < 0.3 for x, _ in world[1]), 'on the world: %s' % world[1]
    rows, by_arrow = along
    by_map = [moved(old, new) for old, new in zip(rows[75:], rows[76:])]
    both = [round(x - m, 1) for (x, _), m in zip(by_arrow[75:], by_map)]
    assert any(by_map) and all(abs(step + 2) < 0.2 for step in both), 'a map that goes along: %s, of that the map %s' % (both, by_map)
    return 'a step in every frame: %.1f dots straight on, 1.0 to 1.5 each way slanting, %.2f on the world; a map that goes along does it by the same' % (-by, mean)


def sides():
    def where(rows, y0, y1, like):
        """how far to the right the dots of a colour are, on average"""
        found = [x // 3 for row in part(rows, y0, y1) for x in range(0, len(row), 3) if like(*row[x:x + 3])]
        assert len(found) > 20, 'nothing is pointed at'
        return sum(found) / len(found) / (len(rows[0]) // 3)

    def arrow(r, g, b):
        return r < 60 and g > 170 and 90 < b < 200

    def mark(r, g, b):
        return (r, g, b) == (255, 224, 112)

    def one(kind):
        found = run('sides-%d' % kind, 'sides', *ON, kind=kind, group=5)
        above_ = [where(found['foe%d' % i], 0, 100, arrow) for i in range(3)], [where(found['friend%d' % i], 0, 100, arrow) for i in range(3)]
        below = [where(found['foe%d-lower' % i], 15, 37, mark) for i in range(3)], [where(found['friend%d-lower' % i], 74, 100, mark) for i in range(3)]
        for what, places in ('above', above_), ('below', below):
            for list_ in places:
                assert list_[0] > list_[1] > list_[2], '%d, %s: %s' % (kind, what, list_)

    kinds = 390, 350                # three, and four in two rows
    list(POOL.map(one, kinds))
    return 'the arrow and the mark go to the left together'


def rests():
    found = run('rests', 'rests', *ON)
    light = {name[:-6]: sum(map(sum, rows)) for name, rows in found.items()}
    assert 0.4 < light['map1'] / light['map'] < 0.51 and not light['map11'], 'the map: %s' % light
    assert 0.4 < light['menu11'] / light['menu'] < 1.1, 'the menu of a battle: %s' % light
    return 'half the light after a minute, black after ten; awake for a battle, and its menu stays'


# ===== The setting =====

def row():
    at, said = settings.line_of('volume'), []
    settings.OUT.mkdir(parents=True, exist_ok=True)
    for name, options in ('without', ()), ('with', (THOR,)):
        path = OUT / ('row-%s.txt' % name)
        path.write_text('volume = 3\n')
        settings.run('row-' + name, *options, play='change.play,row=%d,steps=1,picture=%s' % (at, OUT / ('row-' + name)), settings=path)
        said.append(re.sub(' +#.*', '', path.read_text()))
    assert said[0] == 'volume = 4\n', said[0]
    assert 'volume = 3\n' in said[1] and 'secondscreen = on\n' in said[1], said[1]
    path, theirs = OUT / 'row-theirs.txt', 'secondscreen = on\nbattlemenus = ingame\nmainmenu = ingame\nsecondbuttons = off\n'
    path.write_text('volume = 3\n' + theirs)
    settings.run('row-theirs', play='change.play,row=%d,steps=1,picture=%s' % (at, OUT / 'row-theirs'), settings=path)
    text = re.sub(' +#.*', '', path.read_text())
    assert text == 'volume = 4\n' + theirs, text
    assert (OUT / 'row-theirs.png').read_bytes() == (OUT / 'row-without.png').read_bytes(), 'another menu because of the lines in the file'
    return 'no line for it without one, and what the file has of it stays there; with one its page is behind "60 fps" and gets into the file'


def middle(rows):
    """what is between the cards of the enemies and those of the party, on the Thor"""
    return [row[len(row) // 12 * 3:len(row) // 12 * 9] for row in part(rows, 40, 74)]


def choices():
    ingame = *ON, '--battle-menus=ingame'
    for play, monsters in ('battle', FOUR), ('won', WEAK):
        off, on, lean = POOL.map(lambda job: run('choices-%s-%s' % (play, job[0]), play, *job[1], **monsters), (('off', (THOR,)), ('on', ingame), ('lean', (*ingame, '--no-second-buttons'))))
        for name in off:
            if not name.endswith('lower'):
                assert off[name] == on[name] == lean[name], '%s: another picture above' % name
            elif name in ('ring-lower', 'skill-lower', 'item-lower'):
                assert len(colours(on[name])) > 8, name + ': nothing below'
                assert len(colours(middle(on[name]))) == len(colours(middle(lean[name]))) == 1, name + ': there is a menu below'
    found = run('choices', 'choices', *ON, option='Battle menus', **FOUR)
    assert found['list'] != found['above'] and found['closed'] != found['above'], 'the list is not above'
    assert found['list-lower'] == found['again-lower'], 'the list is not below again'
    return 'with "In-game" everything above is as without it; a list changes its place while it is open'


def sizes():
    def one(size):
        rows = run('sizes-' + size, 'place', '--second=' + size, '--second-screen', **TOWN)['walked-lower']
        w, h = map(int, size.split('x'))
        assert (len(rows[0]) // 3, len(rows)) == (w, h), '%s: %d x %d' % (size, len(rows[0]) // 3, len(rows))
        assert len(colours(rows)) > 8, size + ': nothing on it'
        fight = run('sizes-fight-' + size, 'battle', '--second=' + size, '--second-screen', '--enemy-hp=always', **FOUR)['skill-lower']
        assert len(fight) == h and len(colours(fight)) > 8, size + ': nothing on it in a battle'

    every = '320x320', '640x480', '480x854', '1240x1080', '1920x1080', '2160x1920'
    list(POOL.map(one, every))
    for wrong in '--second=1240', '--second=200x1080', '--second=9999x100':
        assert subprocess.run([PROGRAM, '--headless', wrong], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode == 1, wrong + ' is taken'
    return 'a map and a battle at ' + ', '.join(every)


# ===== A finger on it =====

def touch():
    others.OUT = OUT

    def one(job):
        fingers, kind = job
        title, play, options = 'touch%d%s' % job, 'touch', ()
        if kind:                                            # the player's own buttons: a finger does the same, whichever they are
            play, options = others.moved_play(title, 'port/tests/lower/touch.play', others.SWAPS[kind]), others.given(others.SWAPS[kind])
        run(title, play, *ON, *options, fingers=fingers, **FOUR)
        return re.findall(r'play: (btlCtx.*)', (OUT / (title + '.log')).read_text())

    jobs = [(0, ''), (1, ''), (0, 'letters'), (1, 'letters'), (1, 'shoulders')]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    wanted = found[0, '']
    for job in jobs:
        assert found[job] == wanted and len(wanted) == 1, '%s: %s, by the buttons %s' % (job, found[job], wanted)
    return 'the same three commands as with the buttons, also when the player has given them to others'


def dead():
    run('dead', 'touchdead', *ON, **FOUR)
    return 'nothing chosen by eight that should not, and the buttons work'


def buttons():
    folder = OUT / 'buttons-states'
    shutil.rmtree(folder, ignore_errors=True)
    found = run('buttons', 'touchrow', *ON, '--states=%s' % folder, **FOUR)
    log = [line for line in re.findall(r'(?:sys|play:|port) +(on the map|in a battle|end$|quick: (?:Quick|No|Not|Look).*|battle speed.*|settings: the menu opens.*)', (OUT / 'buttons.log').read_text(), re.M)]
    assert log == ['on the map', 'quick: Quick saved', 'quick: Quick loaded', 'settings: the menu opens, page Save states', 'in a battle', 'battle speed: 2 x', 'battle speed: 3 x', 'quick: Quick saved',
                   'quick: Quick loaded', 'end'], log
    assert part(found['fast-lower'], 0, 14) != part(found['map-lower'], 0, 14), 'the speed is not shown'
    return 'fast forward although it was "Off", 3 x in a battle, saved, loaded, the page'


def by_of(size):
    w, h = map(int, size.split('x'))
    return w, h, max(1, min(w // 310, h // 270))


def places(w, by):
    """the four buttons, from left to right"""
    step = min((w // by - 54) // 4, 96)
    return [((2 + i * step) * by, (i * step + step) * by) for i in range(4)]


def dark_in(rows, light, w, by, title):
    """which of the buttons are dark, by a bar that has all of them; everything else has to be the same"""
    found, buttons_ = [], places(w, by)
    for y, (row, like) in enumerate(zip(rows[:BAR * by], light)):
        at = 0
        for x0, x1 in buttons_:
            assert row[at * 3:x0 * 3] == like[at * 3:x0 * 3], '%s: the bar is another one at %d, %d' % (title, x0, y)
            at = x1
        assert row[at * 3:] == like[at * 3:], '%s: the bar is another one at its end, row %d' % (title, y)
    for i, (x0, x1) in enumerate(buttons_):
        now, usual = (b''.join(bytes(row[x0 * 3:x1 * 3]) for row in some[:BAR * by]) for some in (rows, light))
        if now != usual:
            frame = [(row[x0 * 3:x1 * 3], like[x0 * 3:x1 * 3]) for row, like in zip(rows[by:(BAR - 1) * by], light[by:(BAR - 1) * by])]
            assert all(a == b >> 2 for one, other in frame for a, b in zip(one, other)), '%s: button %d is neither as it is nor dark' % (title, i)
            found.append('speed states save load'.split()[i])
    return ' '.join(found)


def bar():
    pages = 'icons', 'items', 'target', 'status', 'tools', 'ring', 'plans', 'aim'

    def one(size):
        w, h, by = by_of(size)
        folder = OUT / ('bar-states-' + size)
        shutil.rmtree(folder, ignore_errors=True)
        found = run('bar-' + size, 'bar', '--second=' + size, '--second-screen', '--states=%s' % folder, '--battery=76', **FOUR)
        light = found['map-lower']
        dark_ = {name: dark_in(found[name + '-lower'], light, w, by, '%s, %s' % (size, name)) for name in ('new', 'pad', 'settings') + pages}
        assert dark_ == dict(dict.fromkeys(pages, ''), new='load', pad='speed states save load', settings='speed states save load'), '%s: %s' % (size, dark_)
        (x0, x1), armed = places(w, by)[2], found['armed-lower']
        rest = [(row[:x0 * 3], row[x1 * 3:]) for row in armed[:BAR * by]]
        assert rest == [(row[:x0 * 3], row[x1 * 3:]) for row in found['new-lower'][:BAR * by]] and armed[:BAR * by] != found['new-lower'][:BAR * by], size + ': the first tap does not show'
        shutil.rmtree(folder)

    every = '1240x1080', '320x320', '640x480', '480x854', '1920x1080', '2160x1920'
    list(POOL.map(one, every))

    def lean(job):
        title_, *options = job
        return [found['%s-lower' % name] for play, names, monsters in (('place', ('there', 'menu'), TOWN), ('battle', ('ring', 'item'), FOUR))
                for found in (run('bar-%s-%s' % (title_, play), play, *ON, '--no-second-buttons', *options, **monsters),) for name in names]

    thin, none = POOL.map(lean, (('thin', '--battery=76'), ('none',)))
    high = 15 * 4
    assert all(rows[:high] == thin[0][:high] for rows in thin) and len(colours(thin[0][:high])) > 4, 'the thin bar is not the same everywhere'
    assert len({b''.join(map(bytes, rows[:high])) for rows in none}) == len(none), 'without buttons and battery there is a bar'
    return '%d pages at %s; a thin bar without the buttons, and none without a battery' % (len(pages) + 3, ', '.join(every))


def taps():
    folder = OUT / 'taps-states'
    shutil.rmtree(folder, ignore_errors=True)
    found = run('taps', 'bartaps', *ON, '--states=%s' % folder)
    stages, now = {}, None
    for said in re.findall(r'(?:sys|play:|port) +(one .*|the .*|a tap .*|too .*|two .*|another .*|its .*|end$|quick: (?:Quick|No|Not|Look).*)', (OUT / 'taps.log').read_text(), re.M):
        if said.startswith('quick'):
            now.append(said[7:])
        else:
            now = stages.setdefault(said, [])
    done = {stage: what for stage, what in stages.items() if what}
    assert len(stages) == 14 and done == {'two taps': ['Quick saved'], 'two in the main menu': ['Quick saved'], 'two to load': ['Quick loaded']}, stages
    look = {name[:-6]: rows[:BAR * 4] for name, rows in found.items()}
    assert look['armed'] != look['late'] and look['load'] != look['saved'], 'a first tap does not show'
    assert dark_in(look['late'], look['saved'], 1240, 4, 'late') == 'load' and dark_in(look['page'], look['saved'], 1240, 4, 'page') == '', 'a first tap still shows'
    assert dark_in(look['dark'], look['saved'], 1240, 4, 'dark') == 'speed states save load', 'not dark on the page of the states'
    shutil.rmtree(folder)
    return 'two taps save and load, also after a pause; nothing in %d other cases' % (len(stages) - 4)


def battery():
    found = {name[:-6]: rows for name, rows in run('battery', 'battery', *ON).items()}
    place = {name: [row[1040 * 3:] for row in rows[:BAR * 4]] for name, rows in found.items()}

    def count(name, like):
        return sum(like(*row[x:x + 3]) for row in place[name] for x in range(0, len(row), 3))

    green, red, yellow = lambda r, g, b: (r, g, b) == (0x60, 0xC8, 0x60), lambda r, g, b: (r, g, b) == (0xF0, 0x40, 0x38), lambda r, g, b: (r, g, b) == (0xFF, 0xE0, 0x70)
    full = [count(name, green) for name in ('b100', 'b50', 'b16')]
    assert full[0] == 2 * full[1] and full[1] > 3 * full[2] - 100 and full[2] and not any(count(name, red) for name in ('b100', 'b50', 'b16')), 'how full it is: %s' % full
    assert not count('b15', green) and count('b15', red) > count('b3', red) > 0, 'it is not red'
    assert count('charging', yellow) and not count('b50', yellow), 'no sign that it is charged'
    assert len(colours(place['off'])) == 1, 'there is something although it is not known'
    light = {name: sum(map(sum, found[name])) for name in ('b50', 'half', 'half2', 'black')}
    assert 0.4 < light['half'] / light['b50'] < 0.51 and 0.4 < light['half2'] / light['b50'] < 0.51 and found['half'] != found['half2'] and not light['black'], 'the light: %s' % light

    def switched(where):                        # "Extra buttons" is switched off and on again in the settings, with the pad below or with a page that has to stay
        rows = run('switch-' + where, 'barswitch', *ON, '--main-menu=' + where, '--battery=76', option='Extra')
        high = [bytes(rows[name + '-lower'][20 * 4][:3 * 1000]) for name in ('on', 'off', 'again')]
        assert rows['on-lower'][:BAR * 4] == rows['again-lower'][:BAR * 4] and high[0] != high[1], where + ': the bar is not as it was'
        light_ = rows['open-lower'][:BAR * 4]
        assert dark_in(light_, rows['on-lower'], 1240, 4, where) in ('speed states save load', 'speed states'), where + ': not dark while the settings are open'
        return rows['off-lower'][:15 * 4]

    ways = POOL.map(switched, ('second', 'ingame'))
    assert next(ways) == next(ways), 'not the same thin bar'
    return 'its picture, red with 15 per cent and less, the sign; it changes in the half dark, and wakes nothing; the bar goes and comes with "Extra buttons"'


def gone():
    sizes_ = {}
    for title_, options in ('gone', ON), ('gone-off', (THOR,)):
        found = run(title_, 'gone', *options)
        sizes_[title_] = {name: (len(rows[0]) // 3, len(rows)) for name, rows in found.items() if name.endswith('lower')}
        sizes_[title_ + ' above'] = found['without']
    assert set(sizes_['gone'].values()) == {(1240, 1080)} and len(sizes_['gone']) == 2, sizes_['gone']
    assert sizes_['gone above'] == sizes_['gone-off above'], 'without the screen the menu is not above again'
    return 'a hundred times gone and back with other sizes, on a map, into a battle and in its menu; when it is gone the menu is above'


def title():
    found = run('title', 'start', *ON, intro=True)
    lower = {b''.join(rows) for name, rows in found.items() if name.endswith('lower')}
    assert len(lower) == 1, 'the logos, the film and the title have %d different ones' % len(lower)
    return 'the name, and nothing of the game'


# ===== By the real clock =====

def pace():
    deck.OUT.mkdir(parents=True, exist_ok=True)
    deck.build_shim()

    def one(job):
        name, play, slot, options = job
        title = 'lower_pace-' + name
        game = deck.Game(title, *options, '--resolution=3', play='port/tests/deck/%s.play,slot=%d' % (play, slot), card=deck.copy_card(title), hz=60, draw='none')
        try:
            time.sleep(35)
            log = game.end()[1]
        finally:
            game.stop()
        steps = [tuple(map(int, found)) for found in re.findall(r'a step took (\d+) us, the longest (\d+)', log)]
        return '%s: %d shown, %d uneven, %d skipped' % (name, *deck.pace(log)) + (', a step %d us, the longest %d' % (
            sum(mean for mean, _ in steps) // len(steps), max(most for _, most in steps)) if steps else '')

    return '; '.join(one(('%s-%s' % (play, name), play, slot, options)) for play, slot in (('field', 2), ('battle', 9)) for name, options in (('off', ()), ('on', ON)))


# ===== A window of its own =====

def desk():
    if not shutil.which('Xvfb') or not shutil.which('openbox'):
        return 'left out: no desktop in this image'
    desktop = deck.Desktop(33, '2000x1200')
    env = dict(os.environ, **desktop.env, SDL_VIDEODRIVER='x11')

    def start():
        return subprocess.Popen([PROGRAM, '--window', '--skip-intro', '--no-sound', '--card1=none', '--card2=none', '--log=pad,win', *ON], env=env, stdout=(OUT / 'desk.log').open('w'),
                                stderr=subprocess.STDOUT)

    def windows():
        return {line.split(None, 3)[3]: line.split()[0] for line in desktop.do('wmctrl', '-l').splitlines()}

    ended = []
    try:
        for which in ' - the second screen', '':
            game = start()
            time.sleep(6)
            names = windows()
            assert set(names) == {deck.TITLE, deck.TITLE + ' - the second screen'}, 'windows: %s' % names
            assert int(desktop.do('xdotool', 'getactivewindow') or 0) == int(names[deck.TITLE], 16), 'the second one has the keyboard'
            size = desktop.do('xdotool', 'getwindowgeometry', str(int(names[deck.TITLE + ' - the second screen'], 16)))
            desktop.do('wmctrl', '-c', deck.TITLE + which) if which else desktop.do('wmctrl', '-i', '-c', names[deck.TITLE])
            ended.append(game.wait(10))
        assert ended == [0, 0], 'ended with %s' % ended
    finally:
        game.kill()
        desktop.close()
    return 'two windows, the keyboard is the game\'s, the cross of either ends it; the second is %s' % re.findall(r'\d+x\d+', size)[-1]


CHECKS = [same_field, same_menus, same_battle, same_guardian, same_title, above, enemies, map_, walk, sides, rests, dark, row, choices, sizes, touch, dead, buttons, bar, taps, battery, gone, title, pace, desk]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = OUT
    resolution.POOL = POOL
    failed = 0
    for check in CHECKS:
        name = check.__name__.strip('_')
        if sys.argv[1:] and not any(name.startswith(wanted) for wanted in sys.argv[1:]):
            continue
        try:
            print('%-14s ok    %s' % (name, check()), flush=True)
        except (AssertionError, StopIteration) as error:
            failed += 1
            print('%-14s FAILS %s' % (name, error), flush=True)
    sys.exit(failed > 0)


if __name__ == '__main__':
    main()
