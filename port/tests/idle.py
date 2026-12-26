#!/usr/bin/env python3
"""idle.py -- the option "Idle in menus": in a battle those who wait go on breathing while a menu is open; some ten minutes with JOBS=6

    port/pk env JOBS=6 port/tests/idle.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else four).

    course      battles of battles.py, off and on: the console's memory at many moments, in the menus and between them, its video memory but for the
                picture, every step of every unit, the sounds and the length are the same. ALL=1: every tenth of them
    buttons     the same while any buttons are pressed: windows open and close at once, every page, every target; also at 3 x, wide and with "60 fps"
    before      only with BEFORE=FILE, the program as it was before this option: with it off memory, pictures and log are the same as there
    moves       in every eighth group of monsters (ALL=1: all 420) the picture moves in the menu; off it does not. All models have room
    still       for each state of a unit, for one who has fallen and in 38 groups of monsters: in the menu move those whom the game moves outside of it, and no others
    goes_on     when the menu closes the fighters go on from where they stand: no picture differs more from the one before than in the menu
    signs       the arrow, bars and marks stand where they stand with the option off
    states      a save state from an open menu, taken up at once and later: the same memory as with the option off, and they move again
    sixty       with "60 fps" nobody jumps and no corner is there twice; and the pictures between move too
    shapes      in a wider and in a finer picture: the game's menu, everything else as off
    cost        what a picture takes, on and off, in a menu (by the clock: alone on the machine)

    sheet       sheet.png: four moments of an open menu, off in the upper row and on in the lower one

What it writes goes to build/port/idle/ (never into git).
"""
import os
import re
import struct
import sys
import zlib
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import battles                                      # noqa: E402
import battlespeed                                  # noqa: E402
import compare                                      # noqa: E402
import forward                                      # noqa: E402
import quickbattle                                  # noqa: E402
from battlespeed import POOL, run                   # noqa: E402
from deck import PROGRAM                            # noqa: E402

OUT = battlespeed.OUT = Path('build/port/idle')
PLAYS = 'port/tests/idle/'
ON, OFF = '--idle-in-menus', '--no-idle-in-menus'
PICTURE = 320, 480                                  # of the video memory: both halves of the display
FIGHTERS = 6                                        # as many as still.play looks at


def rows_of(path):
    return compare.read_png(path)


def differing(one, other):
    """how many dots"""
    return sum(a != b for p, q in zip(one, other) if p != q for a, b in zip(p, q))


def box(one, other):
    """(from x, to x, from y, to y) of what differs, or None"""
    places = [(x, y) for y, (p, q) in enumerate(zip(one, other)) if p != q for x, (a, b) in enumerate(zip(p, q)) if a != b]
    return tuple(f(place[i] for place in places) for i in (0, 1) for f in (min, max)) if places else None


def masks(log):
    """[(frame, what the script had said last, the fighters that move there as bits)]"""
    found, part = [], None
    for frame, said, mask in re.findall(r'\[ *(\d+)\] (?:port play: (.*)|mid +idle: fighters 0x(\w+))', log):
        part = said or part
        if mask:
            found.append((int(frame), part, int(mask, 16)))
    return found


# ===== The course =====

def textures(png):
    """the console's video memory without the picture itself"""
    width, height = struct.unpack('>II', png[16:24])
    at, packed = 8, b''
    while at < len(png):
        size, kind = struct.unpack('>I4s', png[at:at + 8])
        packed += png[at + 8:at + 8 + size] if kind == b'IDAT' else b''
        at += size + 12
    raw, step = zlib.decompress(packed), 3 * width + 1
    assert len(raw) == step * height and not any(raw[::step]), 'video memory in another form'
    return b''.join(raw[y * step + 1 + (3 * PICTURE[0] if y < PICTURE[1] else 0):(y + 1) * step] for y in range(height))


def steady(off, on):
    """the addresses of the words that are the same in all memories of a kind, and never that in the other kind"""
    found, block = [], 4096
    for at in range(0, len(off[0]), block):
        if any(one[at:at + block] != off[0][at:at + block] for one in off[1:] + on):
            views = [memoryview(one[at:at + block]).cast('I') for one in off + on]
            for i in range(block // 4):
                kinds = [{view[i] for view in part} for part in (views[:len(off)], views[len(off):])]
                if not kinds[0] & kinds[1] and min(map(len, kinds)) == 1:
                    found.append(at + i * 4)
    return found


def same(battle, count, *more):
    """a battle four times off and four times on, looked at at so many moments; how many frames, and how many of them had fighters of ours.
    more: options for both; then nobody counts, for with "60 fps" that log takes long"""
    title = 'course-' + battle[0]
    length = int(re.search(r'end after (\d+)', battlespeed.look(title, battle, (), *more)[3])[1])
    moments = sorted({length * i // count for i in range(count // 6, count)} | {length - 2})
    _, _, script, given, (card, slot) = battle
    differ, logs = {moment: None for moment in moments}, []
    for number in range(12):                        # a place of this program's may be the same in all runs of a kind by chance: then more of them
        some = []
        for i in range(8):
            name = OUT / ('%s-%02d' % (title, number * 8 + i))
            left = [moment for moment in moments if differ[moment] is None or differ[moment]]
            log = run(name.name, 'port/tests/battle/%s.play' % script, (OFF, ON)[i & 1], *more, log='sys' if more else 'sys,mid', card=battles.CARDS / (card + '.mcd'),
                      *['--%s=%s' % (kind, ','.join('%d:%s-%d.%s' % (at, name, at, end) for at in left)) for kind, end in
                        (('dump', 'ram'), ('shot-vram', 'vram.png'))],
                      picture=name, **{key: value for key, value in given.items() if key != 'slot'}, slot=slot)
            logs.append([re.sub('0x[0-9a-f]{5,}', '', line).replace(name.name, '') for line in log.splitlines()
                         if not re.search(r'drawing: |between: |middle: |picture[: ]|memory |disc/|settings: | mid ', line)])
            some.append(name)
            shown = masks(log)
        for log in logs:
            assert log == logs[0], '%s: another log: %s' % (battle[0], [pair for pair in zip(log, logs[0]) if pair[0] != pair[1]][:1])
        for at in left:
            memory = [Path('%s-%d.ram' % (name, at)).read_bytes() for name in some]
            video = [textures(Path('%s-%d.vram.png' % (name, at)).read_bytes()) for name in some]
            assert all(one == video[0] for one in video), '%s: at %d another video memory' % (battle[0], at)
            now = set(steady(memory[::2], memory[1::2]))
            differ[at] = now if differ[at] is None else differ[at] & now
        for name in some:
            for path in OUT.glob(name.name + '*'):
                path.unlink()
        if not any(differ.values()):
            break
    assert not any(differ.values()), '%s: other words: %s' % (battle[0], {at: [hex(word) for word in list(words)[:4]] for at, words in differ.items() if words})
    return length, len(moments), len(shown)


def told(found):
    frames, moments, moving = (sum(one[i] for one in found) for i in range(3))
    assert moving > frames / 6, 'fighters move in %d of %d frames' % (moving, frames)
    return '%d battles the same at %d moments; fighters move in %d of %d frames' % (len(found), moments, moving, frames)


def course():
    found = list(POOL.map(lambda battle: same(battle, 30 if battle[0] in ('scene_menu', 'scene_ring') else 8), battlespeed.courses() +
                          ([] if os.environ.get('ALL') else [one for one in battles.scenes() if one[0] == 'scene_ring'])))
    return told(found)


def buttons():
    def one(seed):
        encounter = seed * 37 % 420
        return same(('buttons-%d' % seed, '', '../idle/buttons', dict(encounter=encounter, backdrop=encounter % 67, seed=seed, frames=900),
                     battles.BEST), 24, *(() if seed & 1 else ('--battle-speed=3', '--sixty', '--aspect=16:10', '--resolution=2')))

    found = list(POOL.map(one, range(1, 9)))
    return told(found)


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    chosen, places = [one for one in battlespeed.courses() if one[0] in ('scene_menu', 'attack_0', 'spell_26', 'auto_1_060_1', 'encounter_150')] , \
        quickbattle.symbols()

    def one(battle):
        title = 'before-' + battle[0]
        length = battlespeed.length_of(title, battle)
        found = [battlespeed.look('%s-%d' % (title, i), battle, [length // 3, length // 2, length - 2], program=(old, PROGRAM)[i % 2])
                 for i in range(8)]
        assert all(other[1:3] == found[0][1:3] for other in found), battle[0] + ': another log or picture'
        for at in range(3):
            _, steady = quickbattle.others([memoryview(other[0][at]).cast('I') for other in found[::2] + found[1::2]], 4, places)
            assert not steady, '%s: %d words differ: %s' % (battle[0], len(steady), [hex(at * 4) for at in steady[:4]])

    list(POOL.map(one, chosen))
    return 'off: %d battles as in the program before, with their pictures' % len(chosen)


# ===== Who moves =====

def look(title, encounter, option, *options, log='sys,mid', **names):
    """the first menu of a battle: its six pictures and the log"""
    text = run(title, PLAYS + 'look.play', option, *options, log=log, encounter=encounter, backdrop=encounter % 67, **names)
    for path in OUT.glob(title + '-*.ram'):
        path.unlink()
    return [rows_of(OUT / ('%s-%d.png' % (title, i))) for i in range(1, 7)], text


def moves():
    def one(encounter):
        off, on = (look('moves-%03d-%s' % (encounter, option[2:4]), encounter, option) for option in (OFF, ON))
        assert 'no room' not in on[1], '%d: no room for the models' % encounter
        assert not masks(off[1]), '%d: off, and fighters move' % encounter
        now = [mask for _, _, mask in masks(on[1])]
        assert now and now[-1] & 7 == 7, '%d: the party does not move: %s' % (encounter, now[-1:])
        # the cursor blinks, so pictures are compared between off and on: the game's stand as they stood
        changed = [differing(a, b) for a, b in zip(off[0], on[0])]
        assert min(changed[1:]) > 0 and max(changed) > 300, '%d: the picture does not move: %s' % (encounter, changed)
        for path in OUT.glob('moves-%03d-*.png' % encounter):
            path.unlink()
        return bin(now[-1] >> 3).count('1'), sum(changed[1:]) / 5

    found = list(POOL.map(one, range(0, 420, 1 if os.environ.get('ALL') else 8)))
    return '%d battles: the party and %d monsters move, %d dots differ on average' % (
        len(found), sum(one[0] for one in found), sum(one[1] for one in found) / len(found))


def still():
    def one(job):
        bit, encounter = job
        title = 'still-%d-%d' % job
        log = run(title, PLAYS + 'still.play', ON, log='sys,mid', encounter=encounter, backdrop=5, bit=bit)
        in_menu = {mask for _, part, mask in masks(log) if part == 'the menu'}
        cursors = [re.findall(r':4 ?= (-?\d+)', line) for line in re.findall(r'play: (btlObjs.*)', log)]
        assert len(cursors) == 14 and len(cursors[0]) == FIGHTERS, '%s: %s' % (job, cursors[:1])
        game = sum((len({line[i] for line in cursors}) > 1) << i for i in range(FIGHTERS))
        assert len(in_menu) == 1, '%s: in the menu move %s' % (job, in_menu)
        ours = in_menu.pop() & (1 << FIGHTERS) - 1
        # Cecilia casts meanwhile
        assert ours & 0xFB == game & 0xFB and ours & 4, '%s: in the menu move 0x%X, by the game 0x%X' % (job, ours, game)
        return ~ours & 0xB

    bits = [-1, *battles.STATES]
    found = dict(zip(bits, POOL.map(one, [(bit, battles.FALLBACK if bit < 0 else 60) for bit in bits])))
    groups = range(3, 420, 11)
    list(POOL.map(one, [(-2, encounter) for encounter in groups]))
    who = {bit: [name for i, name in ((1, 'Jack'), (3, 'the monster')) if left >> i & 1] for bit, left in found.items()}
    who = {bit: names for bit, names in who.items() if names}
    assert 8 in who and -1 in who, 'nobody sleeps or has fallen: %s' % who
    return '%d states and %d groups of monsters as the game does outside the menu; still stand: %s' % (len(bits), len(groups), who)


def goes_on():
    def one(encounter):
        title, play = 'close-%d' % encounter, PLAYS + 'close.play'
        closing = int(re.search(r'\[ *(\d+)\] port play: closing', run(title, play, ON, encounter=encounter, backdrop=5))[1])
        moved = {}
        for option in OFF, ON:
            frames = range(closing - 40, closing + 24)              # the camera starts later
            files = [OUT / ('%s-%s-%d.png' % (title, option[2:4], frame)) for frame in frames]
            run(title + option[2:4], play, option, '--shot=' + ','.join('%d:%s' % pair for pair in zip(frames, files)),
                encounter=encounter, backdrop=5)
            # where monsters stand and no window is
            pictures = [[row[:110] for row in rows_of(path)[40:150]] for path in files]
            moved[option] = [differing(a, b) for a, b in zip(pictures, pictures[1:])]
            for path in files:
                path.unlink()
        assert max(moved[OFF][:40]) == 0, '%d: off, and something moves in the menu' % encounter
        before, after = max(moved[ON][:38]), max(moved[ON][38:])
        assert 0 < after < before * 1.3, '%d: up to %d dots change in the menu, %d after it' % (encounter, before, after)
        return before, after

    found = list(POOL.map(one, (60, 150)))
    return 'dots that change from picture to picture, in the menu and when it closes: %s' % ', '.join('%d and %d' % pair for pair in found)


def signs():
    marks = '--enemy-hp=always', '--enemy-weakness=always'
    found = []
    for encounter in 60, 150:
        boxes = []
        for option in OFF, ON:
            plain, marked = (look('signs-%d-%s-%d' % (encounter, option[2:4], len(more)), encounter, option, *more)[0] for more in ((), marks))
            boxes += [box(a, b) for a, b in zip(plain, marked)]
        assert len(set(boxes)) == 1 and boxes[0], '%d: bars and marks move: %s' % (encounter, sorted(set(boxes)))
        found.append(boxes[0])
    return 'bars and marks within %s and %s in each picture, off and on' % tuple(found)


def states():
    def one(job):
        late, number = job
        title = 'states-%d-%d' % job
        log = run(title, PLAYS + 'state.play', (OFF, ON)[number & 1], log='sys,mid', encounter=60, backdrop=5, late=late)
        taken = int(re.findall(r'\[ *(\d+)\].*state: taken up', log)[0])
        if number & 1:
            assert [mask for frame, _, mask in masks(log) if taken < frame < taken + 15], 'nobody moves after a state'
        memory = [(OUT / ('%s-%d.dump' % (title, i))).read_bytes() for i in (1, 2)]
        for i in 1, 2:
            (OUT / ('%s-%d.dump' % (title, i))).unlink()
        return memory

    jobs = [(late, number) for late in (0, 1) for number in range(8)]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    for late in 0, 1:
        for i, where in enumerate(('in the menu', 'at the end')):
            odd = steady(*[[found[late, number][i] for number in range(first, 8, 2)] for first in (0, 1)])
            assert not odd, 'late %d, %s: other words: %s' % (late, where, [hex(at) for at in odd[:4]])
    return 'kept and taken up in an open menu: the same memory in the menu and at the end of the turn, and they move again'


def sixty():
    def one(job):
        battle, option = job
        _, _, script, given, (card, slot) = battle
        title = 'sixty-%s-%s' % (battle[0], option[2:4])
        log = run(title, 'port/tests/battle/%s.play' % script, option, '--sixty', log='sys,mid', card=battles.CARDS / (card + '.mcd'),
                  picture=OUT / title, **{key: value for key, value in given.items() if key != 'slot'}, slot=slot)
        pictures, twice, full = map(int, re.search(r'mid +pictures (\d+) cuts \d+ twice (\d+) full (\d+)', log).groups())
        shapes, middle, _, jump = map(int, re.search(r'mid +kind fighter (\d+) (\d+) (\d+) (\d+)', log).groups())
        between, strange = map(int, re.search(r'middle: (\d+) pictures, (\d+) strange dots', log).groups())
        return pictures, twice, full, shapes, middle, jump, between, strange

    chosen = [battle for battle in battlespeed.courses() if battle[0] in ('attack_0', 'spell_26', 'scene_menu', 'encounter_150')]
    found = list(POOL.map(one, [(battle, option) for battle in chosen for option in (OFF, ON)]))
    text = []
    for battle, off, on in zip(chosen, found[::2], found[1::2]):
        where = '%s: %s and %s' % (battle[0], off, on)
        assert on[0] == off[0] and on[6] == off[6], where + ': other pictures between'
        assert on[1] == on[2] == 0, where + ': corners twice, or no room for one'
        assert on[5] <= off[5], where + ': fighters jump'
        assert on[4] / on[3] > off[4] / off[3] - 0.01, where + ': fewer have a middle'
        text.append('%.2f and %.2f' % (off[7] / off[6], on[7] / on[6]))
    return 'nobody jumps; strange dots in a picture between, off and on: ' + ', '.join(text)


def shapes():
    text = []
    for name, options in (('fine', ('--resolution=3',)), ('wide', ('--aspect=16:10', '--fill-strips')),
                          ('ultra', ('--aspect=screen', '--screen=3440x1440', '--resolution=2', '--fill-strips'))):
        off, on = (look('shapes-%s-%s' % (name, option[2:4]), 60, option, *options)[0] for option in (OFF, ON))
        dots = len(off[0]) * len(off[0][0])
        parts = [differing(a, b) / dots for a, b in zip(off, on)]
        assert 0.002 < max(parts) < 0.12, '%s: %s of the picture differ' % (name, parts)
        text.append('%s %.1f%%' % (name, 100 * max(parts)))
    return 'of the picture others than off, at most: ' + ', '.join(text)


def cost():
    text = []
    for name, options in (('1 x', ()), ('4 x, 60 fps', ('--resolution=4', '--sixty'))):
        found = {OFF: [], ON: []}
        for i in range(6):
            option = (OFF, ON)[i & 1]
            log = run('cost', PLAYS + 'cost.play', option, *options, encounter=60, backdrop=5, frames=900)
            found[option].append(float(re.search(r'([\d.]+) ms a frame in all', log)[1]))
        text.append('%s: %.2f and %.2f' % (name, min(found[OFF]), min(found[ON])))
        assert min(found[ON]) < min(found[OFF]) + 1.5, 'ms a frame: ' + text[-1]
    return 'ms a frame in all, off and on: ' + '; '.join(text)


def sheet():
    """two battles, each off in the upper row and on in the lower one"""
    files = []
    for encounter in 60, 33:
        for option in OFF, ON:
            title = 'sheet-%d-%s' % (encounter, option[2:4])
            look(title, encounter, option, '--resolution=2', '--enemy-hp=always', '--enemy-weakness=always')
            files += [OUT / ('%s-%d.png' % (title, i)) for i in (1, 3, 5, 6)]
    compare.sheet(OUT / 'sheet.png', 4, *files)
    return 'two battles, off and on, to look at'


CHECKS = [course, buttons, before, moves, still, goes_on, signs, states, sixty, shapes, cost, sheet]


def main():
    names = sys.argv[1:]
    for folder in OUT, quickbattle.OUT:
        folder.mkdir(parents=True, exist_ok=True)
    forward.OUT = OUT
    failed = done = 0
    for check in CHECKS:
        if names and not any(check.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-8s ok      %s' % (check.__name__, check()), flush=True)
        except AssertionError as error:
            failed += 1
            print('%-8s FAILED  %s' % (check.__name__, error), flush=True)
    print('%d checks, %d failed' % (done, failed))
    return 1 if failed or not done else 0


if __name__ == '__main__':
    sys.exit(main())
