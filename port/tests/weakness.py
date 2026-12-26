#!/usr/bin/env python3
"""weakness.py -- the option "Enemy weakness": the marks at the enemies; two minutes with JOBS=6

    port/pk env JOBS=6 port/tests/weakness.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=6 runs so many games at a time (else one). The drawing without the
game (places, edges, windows, fades, between two pictures) is in hpbars_test.c: `hpbars.py alone`.

    kinds       for every kind of monster on the disc the marks say what the game's own functions reckon for a blow with each element alone,
                also under Eraser
    place       each of the seven elements, small and large ones and bosses, at 4:3, 16:10, 16:9 and 21:9, 1 x to 4 x, with bars and without:
                every enemy that is weak has its mark, whole and beside its head, the others have none, and nothing else in the picture differs
    crowds      every group of four or five monsters: no mark is hidden by another, with bars and without
    settings    all three settings beside all three of the bars', before Analyze and after it
    told        with "After Analyze" the mark comes with the message that tells the weakness, not before
    eraser      the spell that takes all elements away takes the mark away
    boss        a boss that is weak: "Always" shows it, Analyze tells nothing and so nothing is shown, "?" neither
    asks        the test switch --weakness-asks: a "?" before the spell, the element after it, nothing at those without a weakness
    begin       none before the battle begins and none after it has ended
    states      a save state from before the spell has none, one from after it has them, and so has the next battle
    same_...    with the marks in every kind, at 60 fps, wide and fine the game is the same: memory, video memory, log and length
    sound       and the sound
    sheet       sheet.png and others, to look at
    before      only with BEFORE=FILE, the program as it was before this option: with it off the pictures are the same, with bars and without

What it writes goes to build/port/weakness/ (never into git).
"""
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import hpbars                                       # noqa: E402
import resolution                                   # noqa: E402
from deck import PROGRAM                      # noqa: E402
from hpbars import CECILIA, POOL, RUDY, WIDEST, act_play, bars_play, enemies, place_of, run, spots, take, word     # noqa: E402
from resolution import BEST, action                 # noqa: E402

OUT = Path('build/port/weakness')
BARS = {'off': (), 'analyzed': ('--enemy-hp=analyzed',), 'always': ('--enemy-hp=always',)}
MARKS = {'off': (), 'analyzed': ('--enemy-weakness=analyzed',), 'always': ('--enemy-weakness=always',)}
ALWAYS, ANALYZED, ASKING = MARKS['always'], MARKS['analyzed'], ('--enemy-weakness=analyzed', '--weakness-asks')
SIDE, ASKS = 11, 7                                  # weakmarks.h
ELEMENTS = 'evil', 'holy', 'thunder', 'wind', 'fire', 'water', 'earth', '?'
# groups of monsters: by their element; without one; a boss that is weak and one that is not
HECARDES, GOBLINS, STRONG, WEAK_BOSS = 390, 60, 216, 224
FIGHTS = {39: 'evil', 1: 'holy', HECARDES: 'thunder', 320: 'wind', 150: 'fire', 3: 'water', 33: 'earth', GOBLINS: None, STRONG: None, WEAK_BOSS: 'fire',
          246: 'holy', 219: 'thunder'}
ANALYZE, ERASER = 20, 50                            # spells


# ===== What there is =====

def weak_of(ram, enemy):
    """the elements that hit it double, as numbers of marks, by the memory (btlUnit_t weakElements, resistElements, absorbElements, nullElements)"""
    weak, resists, absorbs, voids = word(ram, '4B', enemy['at'] + 0xF1)
    return [i for i in range(7) if (weak & ~(resists | absorbs | voids)) >> i + 1 & 1]


DRAWN = {}


def drawn():
    """the marks by how fine they are: [{(x, y): the three bytes of a dot that covers all below it}], one for each"""
    if not DRAWN:
        program = '/tmp/weakness_sheet'
        subprocess.run(['gcc', '-m32', '-std=gnu11', '-O2', '-Wall', '-o', program, 'port/tests/weakness/sheet.c', '-lm'], check=True)
        for line in subprocess.run([program], stdout=subprocess.PIPE, check=True).stdout.decode().splitlines():
            mark, by, x, y, colour, part = map(int, line.split())
            dots = DRAWN.setdefault(by, [{} for _ in ELEMENTS])[mark]
            if part == 256:
                dots[x, y] = colour.to_bytes(3, 'big')
    return DRAWN


def marks_in(rows, by):
    """[(x, y, mark)] of every mark that is whole in a picture, x and y in its dots"""
    found = []
    for mark, dots in enumerate(drawn()[by]):
        middle = SIDE * by // 2
        first = min(x for x, y in dots if y == middle)
        line = b''.join(dots[x, middle] for x in range(first, SIDE * by - first))
        for y in range(middle, len(rows) - middle):
            at = rows[y].find(line)
            while at >= 0:
                x = at // 3 - first
                if at % 3 == 0 and x >= 0 and all(rows[y - middle + j][(x + i) * 3:(x + i) * 3 + 3] == dot for (i, j), dot in dots.items()):
                    found.append((x, y - middle, mark))
                at = rows[y].find(line, at + 1)
    return sorted(found)


def look(rows, ram, by, title):
    """That every enemy that is weak has its mark, near its head and whole, and that there is no other; gives them"""
    beside = (len(rows[0]) // 3 // by - 320) // 2
    left = marks_in(rows, by)
    shown = list(left)
    for enemy in sorted(enemies(ram), key=lambda enemy: enemy['x']):
        for element in weak_of(ram, enemy):
            near = [mark for mark in left if mark[2] == element and -62 <= mark[0] / by - beside - enemy['x'] <= 0 and mark[1] / by < enemy['y']]
            assert near, '%s: the enemy at %d, %d has no mark of %s; there are %s' % (title, enemy['x'], enemy['y'], ELEMENTS[element], shown)
            left.remove(min(near, key=lambda mark: abs(mark[0] / by - beside - enemy['x'] + 25)))
    assert not left, '%s: marks that belong to nobody: %s' % (title, left)
    return shown


def only_marks(plain, rows, marks, by, title):
    """that two pictures differ in no dot but those of the marks"""
    for y, (a, b) in enumerate(zip(plain, rows)):
        if a != b:
            here = [x for x, top, _ in marks if top <= y < top + SIDE * by]
            for x in range(len(a) // 3):
                if a[x * 3:x * 3 + 3] != b[x * 3:x * 3 + 3] and not any(left <= x < left + SIDE * by for left in here):
                    raise AssertionError('%s: a dot beside the marks differs, at %d, %d' % (title, x, y))


def fight(title, encounter, *options, which='pick', **more):
    """the picture and the memory at the menu, or where the player picks whom to hit"""
    bars_play(title, encounter, *options, **more)
    found = take(OUT / ('%s-%s.png' % (title, which))), take(OUT / ('%s-%s.ram' % (title, which)))
    for path in OUT.glob(title + '-*'):
        path.unlink()
    return found


# ===== The checks =====

def kinds():
    log = run('kinds', '../weakness/kinds', slot=0)
    text = re.findall(r'weaknesses: (.*)', log)
    assert len(text) == 2 and ' 0 wrong' in text[1] and 'Eraser 0 ' in text[1], text
    return '; '.join(text)


SHAPES = {'4x3': (1, ()), '4x3-filled-4': (4, ('--fill-strips', '--resolution=4')), '16x10-2': (2, ('--aspect=16:10', '--resolution=2')),
          '16x9-3': (3, ('--aspect=16:9', '--fill-strips', '--resolution=3')), '21x9': (1, (*WIDEST, '--fill-strips'))}


def place():
    jobs = [(encounter, shape, bars, marks) for encounter in FIGHTS for shape in SHAPES for bars in ('off', 'always') for marks in ('off', 'always')]

    def one(job):
        encounter, shape, bars, marks = job
        return fight('place-%d-%s-%s-%s' % job, encounter, *SHAPES[shape][1], *BARS[bars], *MARKS[marks])

    found, count = dict(zip(jobs, POOL.map(one, jobs))), 0
    for encounter, element in FIGHTS.items():
        for shape, (by, _) in SHAPES.items():
            for bars in 'off', 'always':
                title = 'encounter %d at %s, bars %s' % (encounter, shape, bars)
                plain, (rows, ram) = found[encounter, shape, bars, 'off'][0], found[encounter, shape, bars, 'always']
                assert marks_in(plain, by) == [], title + ': a mark with it off'
                marks = look(rows, ram, by, title)
                assert {ELEMENTS[mark[2]] for mark in marks} == ({element} if element else set()), '%s: %s' % (title, marks)
                only_marks(plain, rows, marks, by, title)
                count += len(marks)
    return '%d marks over %d kinds of fight in %d shapes; nothing else in the pictures differs' % (count, len(FIGHTS), len(SHAPES))


def crowds():
    """the groups by their numbers of monsters, from the disc (btlFile_t: groupCount at 6; a group has 0xCC bytes from 0x2C, how many first)"""
    groups = []
    with open('extracted/CDEN.BIN', 'rb') as file:
        for number in range(420):
            file.seek(number * 0x47800 + 0x100)
            head = file.read(0x700)
            if sum(head[0x2C + i * 0xCC] for i in range(head[6])) >= 4:
                groups.append(number)
    jobs = [(number, bars) for number in groups for bars in ('off', 'always')]
    found, count, hidden = POOL.map(lambda job: fight('crowd-%d-%s' % job, job[0], *BARS[job[1]], *ALWAYS), jobs), 0, []
    for job, (rows, ram) in zip(jobs, found):
        try:
            count += len(look(rows, ram, 1, 'group %d, bars %s' % job))
        except AssertionError as error:
            hidden.append(str(error))
    assert not hidden, '%d of %d: %s' % (len(hidden), len(jobs), '; '.join(hidden[:6]))
    return '%d groups, %d marks' % (len(groups), count)


def settings():
    jobs = [(bars, marks) for bars in BARS for marks in MARKS]

    def one(job):
        title = 'settings-%s-%s' % job
        act_play(title, HECARDES, CECILIA, 3, ANALYZE, *BARS[job[0]], *MARKS[job[1]])
        (OUT / (title + '-after.ram')).unlink()
        return [take(OUT / ('%s-%s.png' % (title, which))) for which in ('menu', 'after')]

    found = dict(zip(jobs, POOL.map(one, jobs)))
    for (bars, marks), pictures in found.items():
        for isAfter, rows in enumerate(pictures):
            title = 'bars %s, marks %s, %s the spell' % (bars, marks, 'after' if isAfter else 'before')
            count, there = marks_in(rows, 1), 3 * (marks == 'always' or (marks == 'analyzed' and isAfter))
            assert [mark[2] for mark in count] == [ELEMENTS.index('thunder')] * there, '%s: %s' % (title, count)
            only_marks(found[bars, 'off'][isAfter], rows, count, 1, title)
            hasBars = len(spots(found['off', 'off'][isAfter], found[bars, 'off'][isAfter]))
            assert hasBars == 3 * (bars == 'always' or (bars == 'analyzed' and isAfter)), '%s: %d bars' % (title, hasBars)
    return 'nine, each before the spell and after it'


def step_of(ram):
    """which step of a skill Cecilia is at (btlUnit_t step, handler), or 0"""
    ctx = word(ram, 'I', place_of('btlCtx'))[0]
    unit = ctx + 0x50 + 0x14 + 4 * 0x780 + 0x1C + CECILIA * 0x1D8
    return word(ram, 'B', unit + 0x18D)[0]


def told():
    log = act_play('told', HECARDES, CECILIA, 3, ANALYZE, *ANALYZED)
    for path in OUT.glob('told-*'):
        path.unlink()
    start = int(re.search(r'\[ *(\d+)\].*bars: enemy \d+ is analyzed', log).group(1))
    frames = range(start - 2, start + 180, 3)          # the program takes 64 at most

    def one(option):
        paths = [OUT / ('told%s-%d' % (option, frame)) for frame in frames]
        paths = [path.with_name(path.name + ('.png' if option == '--shot' else '.ram')) for path in paths]
        act_play('told' + option, HECARDES, CECILIA, 3, ANALYZE, *ANALYZED, option + '=' + ','.join('%d:%s' % pair for pair in zip(frames, paths)))
        for path in OUT.glob('told%s-[am]*' % option):
            path.unlink()
        return [take(path) for path in paths if path.exists()]

    pictures, rams = POOL.map(one, ('--shot', '--dump'))
    steps = [step_of(ram) for ram in rams]
    shown = [len(marks_in(rows, 1)) for rows in pictures]
    first, message = next(i for i, count in enumerate(shown) if count), next(i for i, step in enumerate(steps) if step >= 39)
    assert max(steps[:message]) == 38 and message <= first <= message + 1 and max(shown) == 3, 'steps %s, marks %s' % (steps, shown)
    return 'the HP is told at frame %d, the weakness at %d, the marks are there from %d' % (start, frames[message], frames[first])


def eraser():
    title = 'eraser'
    act_play(title, HECARDES, CECILIA, 3, ERASER, *ALWAYS)
    before, after, ram = [take(OUT / (title + name)) for name in ('-menu.png', '-after.png', '-after.ram')]
    left = look(after, ram, 1, title)
    count = len(marks_in(before, 1))
    assert count == 3 and len(left) < 3, '%d marks before it, %d after it' % (count, len(left))
    return '%d marks before it, %d after it, and the memory says the same' % (count, len(left))


def boss():
    jobs = {'always': ALWAYS, 'analyzed': ANALYZED, 'asks': ASKING}

    def one(name):
        title = 'boss-' + name
        log = act_play(title, WEAK_BOSS, CECILIA, 3, ANALYZE, *jobs[name])
        (OUT / (title + '-after.ram')).unlink()
        assert 'is analyzed' not in log, 'the spell told something'
        return [[ELEMENTS[mark[2]] for mark in marks_in(take(OUT / ('%s-%s.png' % (title, which))), 1)] for which in ('menu', 'after')]

    found = dict(zip(jobs, POOL.map(one, jobs)))
    assert found == dict(always=[['fire']] * 2, analyzed=[[]] * 2, asks=[[]] * 2), found
    return 'before the spell and after it: with "Always" its element, else nothing'


def asks():
    def one(encounter):
        title = 'asks-%d' % encounter
        act_play(title, encounter, CECILIA, 3, ANALYZE, *ASKING)
        (OUT / (title + '-after.ram')).unlink()
        return [[ELEMENTS[mark[2]] for mark in marks_in(take(OUT / ('%s-%s.png' % (title, which))), 1)] for which in ('menu', 'after')]

    found = list(POOL.map(one, (HECARDES, GOBLINS)))
    assert found == [[['?'] * 3, ['thunder'] * 3], [[], []]], found
    return 'three "?", then three marks; at those without a weakness nothing, before and after'


def begin():
    return hpbars.begin(1, ALWAYS[0])


def states():
    title = 'states'
    run(title, 'kept', *ANALYZED, card=BEST, **dict(hpbars.SEAL, encounter=HECARDES, state=1, tell=1, save=0, to=0))
    found = {name: len(marks_in(rows, 1)) for name, rows in hpbars.kept_pictures(title).items() if name in '01234'}
    assert found == {'0': 0, '1': 3, '3': 0, '4': 3, '2': 3}, found
    return 'after the spell 3, with the state from before it 0, with that from after it 3, in the next battle 3'


KINDS = {'always': ALWAYS, 'analyzed': ANALYZED, '"?"': ASKING, 'with bars, 60 fps': (*ALWAYS, *BARS['always'], '--sixty'),
         '21:9 at 3 x, filled': (*ALWAYS, *WIDEST, '--resolution=3', '--fill-strips')}


def same(scene):
    return resolution.same(scene, KINDS)


def same_battle():
    return same('battle')


def same_guardian():
    return same('guardian')


def same_analyze():
    return same('analyze')


def same_wipe():
    return same('wipe')


def same_menus():
    return same('menus')


def same_save():
    return same('save')


resolution.SCENES['analyze'] = (action(HECARDES, CECILIA, 3, ANALYZE, 0), BEST, (400, 470, 540))


def sound():
    waves = []
    for title, options in ('sound-off', ()), ('sound-on', ALWAYS):
        wave = OUT / (title + '.wav')
        act_play(title, HECARDES, RUDY, 1, 0, '--wav=%s' % wave, *options)
        waves.append(wave.read_bytes())
        for path in OUT.glob(title + '*'):
            path.unlink()
    assert waves[0] == waves[1] and len(waves[0]) > 1000000, 'other sound, of %d and %d bytes' % tuple(map(len, waves))
    return '%.1f s, the same to the byte' % (len(waves[0]) / 44100 / 4)


def sheet():
    both = (*ALWAYS, *BARS['always'])
    fine = '--resolution=2', '--aspect=16:10', '--fill-strips'                     # as on a Steam Deck
    singles = {                                     # name: encounter, backdrop, options, what else
        'bars-and-marks': (HECARDES, 8, (*both, *fine), dict(hp=(-1, 900, 100))), 'marks-alone': (HECARDES, 8, (*ALWAYS, *fine), {}),
        'without-asks': (3, 5, (*ANALYZED, *fine), {}), 'with-asks': (3, 5, (*ASKING, *fine), {}),
        'boss': (WEAK_BOSS, 15, (*both, *fine), {}), 'console': (1, 3, both, {}),
        'finest': (33, 5, (*both, '--resolution=4', '--aspect=16:9', '--fill-strips'), {}),
    }

    def one(name):
        encounter, backdrop, options, more = singles[name]
        rows, _ = fight('sheet-' + name, encounter, *options, backdrop=backdrop, **more)
        path = OUT / (name + '.png')
        compare.write_png(str(path), [[tuple(row[x:x + 3]) for x in range(0, len(row), 3)] for row in rows])

    for _ in POOL.map(one, singles):
        pass
    seven = [encounter for encounter, element in FIGHTS.items() if element][:7]
    paths = [OUT / ('seven-%d-%d.png' % (isAlone, encounter)) for encounter in seven for isAlone in (0, 1)]

    def small(path):
        _, isAlone, encounter = path.stem.split('-')
        bars_play(path.stem, encounter, *(ALWAYS if isAlone == '1' else both), '--resolution=2')
        (OUT / (path.stem + '-pick.png')).rename(path)
        for other in OUT.glob(path.stem + '-*'):
            other.unlink()

    for _ in POOL.map(small, paths):
        pass
    compare.sheet(str(OUT / 'sheet.png'), 4, *map(str, paths))
    for path in paths:
        path.unlink()
    return 'sheet.png (the seven elements, with bars and without), ' + ', '.join(name + '.png' for name in singles)


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: BEFORE=FILE says which program'
    jobs = [(encounter, shape, bars, program) for encounter in (HECARDES, 150, WEAK_BOSS) for shape in SHAPES for bars in ('off', 'always')
            for program in (old, PROGRAM)]
    found = list(POOL.map(lambda job: fight('before-%d-%s-%s-%d' % (*job[:3], job[3] == old), job[0], *SHAPES[job[1]][1], *BARS[job[2]],
                                            program=job[3])[0], jobs))
    for job, one, other in zip(jobs[::2], found[::2], found[1::2]):
        assert one == other, 'encounter %d at %s, bars %s: another picture' % job[:3]
    return '%d pictures are the same with it off, half of them with bars' % (len(jobs) // 2)


CHECKS = [kinds, place, crowds, settings, told, eraser, boss, asks, begin, states, same_battle, same_guardian, same_analyze, same_wipe, same_menus,
          same_save, sound, sheet, before]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    hpbars.OUT = resolution.OUT = OUT
    resolution.POOL = POOL
    drawn()
    failed = 0
    for check in CHECKS:
        if sys.argv[1:] and not any(check.__name__.startswith(name) for name in sys.argv[1:]):
            continue
        try:
            print('%-14s ok    %s' % (check.__name__, check()), flush=True)
        except (AssertionError, StopIteration) as error:
            failed += 1
            print('%-14s FAILS %s' % (check.__name__, error), flush=True)
    sys.exit(failed > 0)


if __name__ == '__main__':
    main()
