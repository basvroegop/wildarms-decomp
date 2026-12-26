#!/usr/bin/env python3
"""hpbars.py -- the options "Enemy HP bars" and "Party HP bars"; about two minutes

    port/pk port/tests/hpbars.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one).

    alone       port/tests/hpbars_test.c, without the game: place and size at 1 to 4 x and in wide pictures, how much is filled, when a blow
                shows, the picture between two at 60 fps, windows, a flash, the three settings; the party's beside and over the enemies'
    place       small, large and long monsters, a group, a boss, at 4:3, 16:9 and 21:9, 1 x and 3 x, with filled strips: against the picture
                without bars nothing differs but one bar for each enemy, over its place in the console's memory, with its HP filled
    blow        an attack, picture by picture against the console's memory: the bar stands still until the number is whole, and has come
                to the HP that is left while the number is still there. An enemy that is beaten keeps an empty bar until it falls
    begin       no bar before the battle begins and none after it has ended: beaten, and run away
    analyze     "After Analyze": none before the spell, one for each of the same kind after it, also by the item that casts it; none for
                another kind, and none for a boss, of whom it tells nothing
    kept        what Analyze has told is there in the next battle and after a save and a new start; not in another save; noted with the option
                off as well; the card is the same as with it off. A file without it, or with nonsense in it, is read
    states      a save state from before the spell has no bars, one from after it has them
    party_place     "Party HP bars": parties of three, two and one, some with few HP and so on a knee, before and after "Formation", in four shapes:
                one bar for each, over its place and with its HP filled, and nothing else in the picture differs; with both options the bars of both
    party_leap  the bar goes along in the leap of an attack, and ends where it was
    party_blow  a boss hits all three, picture by picture: no bar moves before the numbers are whole, and each has come to the HP that is left
                while they are there. Who falls has an empty bar and then none; revived, it fills again from empty. With a save state from before the
                blow the bars have the HP of then at once
    party_begin     none before the battle begins and none after it has ended
    same_...    with the bars of both, with "After Analyze", at 60 fps, wide and fine the game is the same: memory, video memory, log and length
    sound       and the sound
    sheet       sheet.png and sheet-party.png, to look at: a small one, a large one, a group, a boss, a wide picture, after a blow, a Guardian, the arrow
    before      only with BEFORE=FILE, the program as it was before this option: with it off the pictures and the card are the same, and that
                program reads the file beside the card

What it writes goes to build/port/hpbars/ (never into git).
"""
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import compare                                      # noqa: E402
import quickbattle                                  # noqa: E402
import resolution                                   # noqa: E402
from deck import PROGRAM                      # noqa: E402
from resolution import BEST, action, read           # noqa: E402

OUT = Path('build/port/hpbars')
POOL = ThreadPoolExecutor(int(os.environ.get('JOBS', 1)))
ALWAYS, ANALYZED = '--enemy-hp=always', '--enemy-hp=analyzed'
PARTY = '--party-hp'
WIDEST = '--aspect=screen', '--screen=2520x1080'
WIDTHS, HIGH = (26, 38, 50), 4                      # hpbars.c
GOBLINS, HYDRA, MINATOUS, BOSTBABOON, HECARDES, BOSS = 60, 150, 43, 330, 390, 216       # groups of monsters
GOBLIN = 112                                        # in monsterNames
RUDY, JACK, CECILIA = 0, 1, 2
ANALYZE = 20
MYSTIC = 175                                        # the item that casts it
DAMAGE = 4                                          # kind of a number (btl_unit.h)
SMALL_PARTIES = Path('build/port/cards/wild-arms.14496.mcd')    # saves of the beginning: Rudy, Jack or Cecilia alone, and Rudy and Jack
TWO = Path('build/port/cards/wild-arms.14503.mcd')  # its save 9 has Jack and Cecilia


def run(title, play, *options, card=BEST, program=PROGRAM, keep=None, **names):
    """a play of port/tests/hpbars/; names: what it wants to know. keep: a card that stays, with what is beside it"""
    copy = keep or OUT / (title + '.mcd')
    if not keep:
        shutil.copy(card, copy)
    done = subprocess.run(['timeout', '200', program, '--headless', '--fast', '--skip-intro', '--log=sys', '--card1=%s' % copy, '--card2=none',
                           '--play=port/tests/hpbars/%s.play,name=%s%s' % (play, OUT / title, ''.join(',%s=%s' % pair for pair in names.items())),
                           *options], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if not keep:
        copy.unlink()
        copy.with_name(copy.name + '.maps').unlink(missing_ok=True)
    log = done.stdout.decode('latin1')
    (OUT / (title + '.log')).write_text(log)
    assert done.returncode == 0, '%s: exit %d, %s' % (title, done.returncode, re.findall(r'STOP.*|play: .*', log)[-1:])
    return log


def take(path):
    data = read(path) if path.suffix == '.png' else path.read_bytes()
    path.unlink()
    return data


def bars_play(title, encounter, *options, backdrop=5, hp=(-1, -1, -1), **more):
    return run(title, 'bars', *options, slot=0, encounter=encounter, backdrop=backdrop, hp0=hp[0], hp1=hp[1], hp2=hp[2], **more)


def act_play(title, encounter, who, kind, number, *options, backdrop=5, hp=-1, force=0, **more):
    return run(title, 'act', *options, slot=0, encounter=encounter, backdrop=backdrop, who=who, kind=kind, action=number, group=-2, target=-2,
               force=force, hp=hp, **more)


# ===== What the console's memory has of a battle =====

def word(ram, form, at):
    return struct.unpack_from('<' + form, ram, at & 0x1FFFFF)


PLACES = {}


def place_of(name):
    if not PLACES:
        PLACES.update((name, at) for at, name in quickbattle.symbols())
    return PLACES[name]


def enemies(ram):
    """[{hp, most, id, x, y, at}] of the monsters; at: its btlUnit_t; x and y: where the game puts the number of a hit (include/main/btl_local.h)"""
    groups = word(ram, 'I', place_of('btlCtx'))[0] + 0x50
    return units(ram, [word(ram, 'i', groups + 4 + i * 4)[0] for i in range(word(ram, 'i', groups)[0])])


def party(ram):
    """the same of those of the party who are there; id: 0 Rudy, 1 Jack, 2 Cecilia"""
    return units(ram, [4])


def units(ram, groups):
    found = []
    for number in groups:
        group = word(ram, 'I', place_of('btlCtx'))[0] + 0x64 + number * 0x780
        for j in range(word(ram, 'h', group + 0xA)[0]):
            unit = group + 0x1C + word(ram, 'i', group + 0xC + j * 4)[0] * 0x1D8
            number = word(ram, 'B', unit + 0x1D0)[0]
            x, y = word(ram, '2h', word(ram, 'I', place_of('btlObjs'))[0] + number * 0xA94 + 0x54)
            hp, most = word(ram, '2i', unit + 0xC)
            found.append(dict(hp=hp, most=most, id=number, x=x, y=y, at=unit))
    return found


def number_of_hit(ram, party=False):
    """the number at a monster, or at one of the party: (how far it has grown, 16 is all; pictures left), or None"""
    ctx = word(ram, 'I', place_of('btlCtx'))[0]
    for i in range(11):
        at = ctx + 0x7120 + i * 0x5C
        state, kind = word(ram, '2i', at)
        grow, _, frames, number = word(ram, 'H3i', at + 0x4E)[0], *word(ram, '3i', at + 0x50)
        if state and kind == DAMAGE and (number < 3) == party:
            return grow, frames
    return None


# ===== What a picture has =====

def spots(plain, barred):
    """where two pictures differ: [(x0, y0, x1, y1)] of each spot that hangs together"""
    assert len(plain) == len(barred) and len(plain[0]) == len(barred[0]), 'another size'
    dots = {(x, y) for y, (a, b) in enumerate(zip(plain, barred)) if a != b for x in range(len(a) // 3) if a[x * 3:x * 3 + 3] != b[x * 3:x * 3 + 3]}
    found = []
    while dots:
        todo, spot = [dots.pop()], []
        while todo:
            x, y = todo.pop()
            spot.append((x, y))
            for near in ((x + i, y + j) for i in range(-3, 4) for j in range(-3, 4)):   # a dot of a bar can have the picture's colour
                if near in dots:
                    dots.remove(near)
                    todo.append(near)
        xs, ys = [p[0] for p in spot], [p[1] for p in spot]
        found.append((min(xs), min(ys), max(xs) + 1, max(ys) + 1))
    return sorted(found)


def dots(rows):
    return [row[x:x + 3] for row in rows for x in range(0, len(row), 3)]


def is_filled(dot):
    red, green, blue = dot
    return max(red, green) - blue > 60


def filled(rows, spot, by=1):
    """how many columns of a bar have its colour"""
    row = rows[spot[1] + by]
    return sum(is_filled(row[x * 3:x * 3 + 3]) for x in range(spot[0], spot[2]))


def has_bars(plain, barred):
    return len(spots(plain, barred))


def check_bars(title, plain, rows, them, by):
    """that two pictures differ in one bar for each of them, at its place and with its HP"""
    beside = (len(rows[0]) // 3 // by - 320) // 2
    bars = spots(plain, rows)
    assert len(bars) == len(them), '%s: %d bars for %d: %s' % (title, len(bars), len(them), bars)
    for bar, one in zip(bars, sorted(them, key=lambda one: one['x'])):
        w, h = (bar[2] - bar[0]) / by, (bar[3] - bar[1]) / by
        assert w in WIDTHS and h == HIGH, '%s: %s is %.1f x %.1f' % (title, bar, w, h)
        x = (bar[0] + bar[2]) / 2 / by - beside
        assert abs(x - one['x']) <= 12 and bar[3] / by < one['y'], '%s: %s, and the place in memory is %d, %d' % (title, bar, one['x'], one['y'])
        part, wanted = filled(rows, bar, by) / by / (w - 2), one['hp'] / one['most']
        assert abs(part - wanted) <= 1.01 / (w - 2), '%s: %.2f of a bar, and %d of %d HP' % (title, part, one['hp'], one['most'])
    return bars


# ===== The checks =====

def alone():
    program = '/tmp/hpbars_test'
    subprocess.run(['gcc', '-m32', '-std=gnu11', '-O1', '-g', '-Wall', '-fsanitize=address,undefined', '-fno-sanitize-recover=all', '-o', program,
                    'port/tests/hpbars_test.c', '-lm'], check=True)
    done = subprocess.run(['timeout', '100', program], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = done.stdout.decode().strip()
    assert done.returncode == 0, text
    return text


def place():
    shapes = {'4x3': (1, ()), '4x3-filled-3': (3, ('--fill-strips', '--resolution=3')), '16x9': (1, ('--aspect=16:9',)),
              '21x9': (1, (*WIDEST, '--fill-strips'))}
    fights = {GOBLINS: (-1, 60, 20), HYDRA: (4000, -1, -1), BOSTBABOON: (900, -1, -1), HECARDES: (-1, 900, 100), BOSS: (30000, -1, -1)}
    jobs = [(encounter, shape, bars) for encounter in fights for shape in shapes for bars in ((), (ALWAYS,))]

    def one(job):
        encounter, shape, bars = job
        title = 'place-%d-%s-%d' % (encounter, shape, len(bars))
        bars_play(title, encounter, *shapes[shape][1], *bars, hp=fights[encounter])
        rows, ram = take(OUT / (title + '-menu.png')), take(OUT / (title + '-menu.ram'))
        for kind in '-pick.png', '-pick.ram':
            (OUT / (title + kind)).unlink()
        return rows, ram

    found, count = dict(zip(jobs, POOL.map(one, jobs))), 0
    for encounter in fights:
        for shape, (by, _) in shapes.items():
            title = 'encounter %d at %s' % (encounter, shape)
            plain, (rows, ram) = found[encounter, shape, ()][0], found[encounter, shape, (ALWAYS,)]
            count += len(check_bars(title, plain, rows, enemies(ram), by))
    return '%d bars over %d kinds of fight in %d shapes; nothing else in the pictures differs' % (count, len(fights), len(shapes))


def film(title, frames, *options, **names):
    """the pictures and memories of some frames of an attack of Rudy's on Minatous, without bars and with them"""
    def one(job):
        name, option, *bars = job
        name = '%s-%s' % (title, name)
        paths = [OUT / ('%s-%d.%s' % (name, frame, 'png' if option == '--shot' else 'ram')) for frame in frames]
        act_play(name, MINATOUS, RUDY, 1, 0, option + '=' + ','.join('%d:%s' % pair for pair in zip(frames, paths)), *bars, *options, **names)
        for path in OUT.glob(name + '-[am]*'):
            path.unlink()
        return [take(path) for path in paths]

    return POOL.map(one, (('plain', '--shot'), ('bars', '--shot', ALWAYS), ('memory', '--dump')))


def blow():
    text = []
    for hp in 4000, 500:
        frames = range(446, 508) if hp == 4000 else range(470, 532)
        plain, barred, rams = film('blow%d' % hp, frames, hp=hp)
        numbers = [number_of_hit(ram) for ram in rams]
        whole = next(i for i, number in enumerate(numbers) if number and number[0] == 16) + 1        # in the picture after that
        ends = next(i for i, number in enumerate(numbers) if number and number[1] <= 1) + 1
        looks = [filled(rows, spot[0]) if (spot := spots(a, rows)) else None for a, rows in zip(plain, barred)]
        first = next(i for i, look in enumerate(looks) if look != looks[whole - 1])
        assert looks[0] and first >= whole, 'the number is whole in picture %d, and the bar moves in %d: %s' % (whole, first, looks)
        left = enemies(rams[ends - 1])[0]
        if left['hp']:
            wanted = left['hp'] / left['most'] * (WIDTHS[2] - 2)      # the largest: it is wide
            still = next(i for i, look in enumerate(looks) if look == looks[ends])
            assert abs(looks[ends] - wanted) <= 1 and still <= ends, 'at the end of the number it has %s, not %.1f' % (looks[ends], wanted)
            assert sorted(looks[first:ends], reverse=True) == looks[first:ends], 'it goes up and down: %s' % looks
        else:
            assert 0 in looks and looks[-1] is None, 'the bar of the beaten one: %s' % looks
        text.append('%d HP: the number whole in picture %d, the bar moves from %d to %d' % (hp, whole, first, looks.index(looks[ends] if left['hp'] else 0)))
    return '; '.join(text)


# ===== The party's =====

WIDE_FINE = '--aspect=16:9', '--fill-strips', '--resolution=2'


def party_play(title, encounter, *options, backdrop=5, hp=(-1, -1, -1), turned=0, slot=0, card=BEST):
    run(title, 'party', *options, card=card, slot=slot, encounter=encounter, backdrop=backdrop, p0=hp[0], p1=hp[1], p2=hp[2], turned=turned)
    return take(OUT / (title + '-pick.png')), take(OUT / (title + '-pick.ram'))


def party_place():
    shapes = {'4x3': (1, ()), '16x10-3': (3, ('--aspect=16:10', '--resolution=3')), '21x9': (1, (*WIDEST, '--fill-strips')), '16x9-2': (2, WIDE_FINE)}
    hurt = 6000, 2000, 200
    parties = {'whole': dict(encounter=GOBLINS), 'hurt': dict(encounter=HYDRA, backdrop=12, hp=hurt), 'boss': dict(encounter=BOSS, backdrop=15, hp=hurt),
               'turned': dict(encounter=GOBLINS, hp=hurt, turned=1)}
    parties.update({name: dict(encounter=1, slot=slot, card=card) for name, slot, card in (
        ('Rudy', 0, SMALL_PARTIES), ('Jack', 3, SMALL_PARTIES), ('Cecilia', 4, SMALL_PARTIES), ('RudyJack', 8, SMALL_PARTIES), ('JackCecilia', 9, TWO))})
    jobs = [(name, shape, bars) for name in parties for shape in shapes for bars in ((), (PARTY,), (PARTY, ALWAYS), (ALWAYS,))
            if shape == '4x3' or len(bars) < 2 and bars != (ALWAYS,)]

    def one(job):
        name, shape, bars = job
        return party_play('party-%s-%s-%d' % (name, shape, len(''.join(bars))), parties[name]['encounter'], *shapes[shape][1], *bars,
                          **{key: value for key, value in parties[name].items() if key != 'encounter'})

    found = dict(zip(jobs, POOL.map(one, jobs)))
    count, places = 0, {}
    for name in parties:
        for shape, (by, _) in shapes.items():
            plain, (rows, ram) = found[name, shape, ()][0], found[name, shape, (PARTY,)]
            them = party(ram)
            bars = check_bars('%s at %s' % (name, shape), plain, rows, them, by)
            assert all(bar[2] - bar[0] == WIDTHS[0] * by for bar in bars), '%s: not all as wide as they should be' % name
            count, places[name] = count + len(bars), [one['id'] for one in sorted(them, key=lambda one: one['x'])]
        # what the party's option adds is the same with the enemies' bars there, but where one of those is drawn over
        plain, mine, both, theirs = (found[name, '4x3', bars][0] for bars in ((), (PARTY,), (PARTY, ALWAYS), (ALWAYS,)))
        wanted = [of if of != nothing else other for nothing, of, other in zip(*map(dots, (plain, mine, theirs)))]
        assert dots(both) == wanted, '%s: with the bars of both it is not the bars of each' % name
    assert places['whole'] != places['turned'], 'nobody has changed places'
    assert [len(places[name]) for name in parties] == [3, 3, 3, 3, 1, 1, 1, 2, 2], 'other parties: %s' % places
    return '%d bars over %d parties in %d shapes; nothing else in the pictures differs' % (count, len(parties), len(shapes))


def party_film(title, play, frames, encounter=None):
    """the pictures and memories of some frames, without bars and with the party's"""
    def one(job):
        name, option, *bars = job
        name = '%s-%s' % (title, name)
        paths = [OUT / ('%s-%d.%s' % (name, frame, 'png' if option == '--shot' else 'ram')) for frame in frames]
        play(name, option + '=' + ','.join('%d:%s' % pair for pair in zip(frames, paths)), *bars)
        return [take(path) for path in paths]

    return list(POOL.map(one, (('plain', '--shot'), ('bars', '--shot', PARTY), ('memory', '--dump'))))


def party_leap():
    frames = range(420, 456, 2)
    plain, barred, rams = party_film('leap', lambda name, *options: act_play(name, GOBLINS, RUDY, 1, 0, *options), frames)
    for path in OUT.glob('leap-*-[am]*'):
        path.unlink()
    # how far the lower edge of Rudy's bar is above the middle of the body, which does not leave the ground in the game's memory
    above = []
    for a, rows, ram in zip(plain, barred, rams):
        x, y = next((one['x'], one['y']) for one in party(ram) if one['id'] == RUDY)
        near = [spot for spot in spots(a, rows) if abs((spot[0] + spot[2]) / 2 - x) < 14]
        above.append(y - min(near, key=lambda spot: abs((spot[0] + spot[2]) / 2 - x))[3] if near else None)
    assert None not in above and max(above[:6]) - min(above[:6]) <= 3 and max(above) >= above[0] + 30 and above[-1] <= above[0] + 15, \
        'so far it is above the middle of the body: %s' % above
    return 'over the middle of the body it is %d dots in rest, %d in the leap and %d in front of the enemy' % (above[0], max(above), above[-1])


def party_blow():
    def play(name, *options):
        run(name, 'hurt', *options, slot=0)

    # the blow. The camera is far away, and the numbers lie over the bars until they go
    frames = range(494, 560, 2)
    plain, barred, rams = party_film('hurt', play, frames)
    menus = {name: {which: take(OUT / ('hurt-%s-%s' % (which, name))) for which in ('plain', 'bars')} for name in ('fallen.png', 'revived.png', 'taken.png')}
    rams_then = {name: party(take(OUT / ('hurt-bars-%s.ram' % name))) for name in ('fallen', 'revived', 'taken')}
    numbers = [number_of_hit(ram, party=True) for ram in rams]
    comes, goes = numbers.index(next(filter(None, numbers))), len(numbers) - numbers[::-1].index(next(filter(None, reversed(numbers))))
    looks = [spots(a, rows) for a, rows in zip(plain, barred)]
    assert comes > 0 and looks[0] and all(look == looks[0] for look in looks[:comes + 1]), 'they move before the numbers: %s' % looks[:comes + 1]
    for i in range(goes + 1, len(frames)):
        them = [one for one in party(rams[i]) if one['hp']]
        assert [one['id'] for one in them] == [RUDY, JACK], 'the boss has hit otherwise: %s' % them
        check_bars('picture %d, after the numbers' % frames[i], plain[i], barred[i], them, 1)
    # in the menu after it, after the item, and with the state from before
    for name, count in ('fallen', 2), ('revived', 3), ('taken', 3):
        them = [one for one in rams_then[name] if one['hp']]
        assert len(them) == count, '%s: %s' % (name, them)
        check_bars('hurt, ' + name, menus[name + '.png']['plain'], menus[name + '.png']['bars'], them, 1)
    assert [one['hp'] for one in rams_then['taken']] == [6000, 3000, 300], 'the state has another HP'

    # the item: Cecilia is the one on the left
    frames = range(828, 880)
    plain, barred, rams = party_film('revive', play, frames)
    for name in rams_then:
        for path in OUT.glob('*-%s.*' % name):
            path.unlink()
    comes = next(i for i, ram in enumerate(rams) if party(ram)[CECILIA]['hp'])
    looks = [filled(rows, spot[0]) if (spot := spots(a, rows)) else None for a, rows in zip(plain, barred)]
    first = next(i for i, look in enumerate(looks) if look)
    wanted = party(rams[-1])[CECILIA]['hp'] / party(rams[-1])[CECILIA]['most'] * (WIDTHS[0] - 2)
    still = next(i for i, look in enumerate(looks) if look and abs(look - wanted) <= 1)
    assert looks[:comes] == [None] * comes and looks[comes + 1] == 0 and first >= comes + 7 and still < comes + 32 \
        and looks[first:] == sorted(looks[first:]) and abs(looks[-1] - wanted) <= 1, 'revived in picture %d, to %.1f: %s' % (comes, wanted, looks)
    return 'three bars, then two; the revived one empty in picture %d, moves in %d and is there in %d; the state from before has those of then' % (
        comes + 1, first, still)


def party_begin():
    return begin(option=PARTY)


# ===== The battle, Analyze, the saves =====

def begin(encounter=GOBLINS, option=ALWAYS):
    """from the first picture of the battle to the map after it"""
    frames = {0: range(295, 1100, 14), 1: range(295, 720, 7)}   # by how it ends: won, run away
    FIGHTING = 6, 7, 8, 11, 12, 13, 14, 15, 16      # BTL_STATE_*: the enemies stand there, and nobody has won

    def one(job):
        end, look, *bars = job
        name = 'begin-%d-%s%d' % (end, look.strip('-'), len(bars))
        paths = [OUT / ('%s-%d.%s' % (name, frame, 'png' if look == '--shot' else 'ram')) for frame in frames[end]]
        run(name, 'end', look + '=' + ','.join('%d:%s' % pair for pair in zip(frames[end], paths)), *bars, slot=0, encounter=encounter, backdrop=5,
            end=end)
        found = []
        for path in paths:
            if path.exists() and look == '--shot':
                found.append(take(path))
            elif path.exists():
                ram = take(path)
                isBattle = word(ram, 'I', place_of('runFlags'))[0] >> 30 & 1
                found.append(isBattle and word(ram, 'h', word(ram, 'I', place_of('btlCtx'))[0] + 2)[0])
        return found

    jobs = [(end, *kind) for end in (0, 1) for kind in (('--shot',), ('--shot', option), ('--dump',))]
    found, text = list(POOL.map(one, jobs)), []
    for end, what in enumerate(('won', 'run away')):
        plain, barred, states = found[end * 3:end * 3 + 3]
        shown = [a != b for a, b in zip(plain, barred)]
        fights = [state in FIGHTING for state in states]
        first, last = fights.index(True), len(fights) - 1 - fights[::-1].index(True)
        # what is on the screen is two pictures older than the memory
        assert any(shown) and not any(shown[:first]) and not any(shown[last + 2:]) and len(states) > last + 3 and not states[-1], (
            '%s: states %s, shown %s' % (what, states, [int(there) for there in shown]))
        text.append('%s: they stand there from frame %d to %d, shown from %d to %d' % (
            what, frames[end][first], frames[end][last], frames[end][shown.index(True)], frames[end][len(shown) - 1 - shown[::-1].index(True)]))
    return '; '.join(text)


def analyze():
    cases = {'spell': (GOBLINS, 3, ANALYZE, 0, 3), 'item': (GOBLINS, 4, MYSTIC, 1, 3), 'boss': (BOSS, 3, ANALYZE, 0, 0), 'other': (GOBLINS, 3, 26, 0, 0)}

    def one(job):
        name, bars = job
        encounter, kind, number, force, _ = cases[name]
        title = 'analyze-%s-%d' % (name, len(bars))
        log = act_play(title, encounter, CECILIA, kind, number, *bars, force=force)
        ram = take(OUT / (title + '-after.ram'))
        return take(OUT / (title + '-menu.png')), take(OUT / (title + '-after.png')), log, len(enemies(ram))

    jobs = [(name, bars) for name in cases for bars in ((), (ANALYZED,))]
    found = dict(zip(jobs, POOL.map(one, jobs)))
    for name, (*_, wanted) in cases.items():
        plain, barred = found[name, ()], found[name, (ANALYZED,)]
        told = [re.findall(r'bars: enemy (\d+) is analyzed', part[2]) for part in (plain, barred)]
        assert told == [[str(GOBLIN)]] * 2 if wanted else told == [[], []], '%s: %s is noted' % (name, told)
        assert has_bars(plain[0], barred[0]) == 0, name + ': bars before it'
        count = has_bars(plain[1], barred[1])
        assert count == (wanted and barred[3]), '%s: %d bars after it' % (name, count)
    return 'by the spell and by the item each of the three gets one, without them and for a boss none; noted with the option off too'


def beside(card):
    return card.with_name(card.name + '.maps')


SEAL = dict(slot=0, encounter=GOBLINS, backdrop=5, look=0)  # a save in front of a seal, of a party that has Cecilia


def kept_pictures(title):
    return {path.stem[-1]: take(path) for path in sorted(OUT.glob(title + '-[0-9].png'))}


def summed(data):
    total = 2166136261
    for byte in data:
        total = (total ^ byte) * 16777619 & 0xFFFFFFFF
    return data + struct.pack('<I', total)


def kept():
    def play(title, *options, maps=None, card=BEST, **names):
        keep = OUT / (title + '.mcd')
        shutil.copy(card, keep)
        beside(keep).unlink(missing_ok=True)
        if maps:
            beside(keep).write_bytes(maps)
        log = run(title, 'kept', *options, keep=keep, **{**SEAL, 'state': 0, 'tell': 0, 'save': 0, 'to': 3, **names})
        return kept_pictures(title), log, keep

    save = dict(tell=1, save=1)
    off, on = POOL.map(lambda job: play(job[0], *job[1], **save), (('kept-off', ()), ('kept-on', (ANALYZED,))))
    assert has_bars(off[0]['0'], on[0]['0']) == 0 and has_bars(off[0]['1'], on[0]['1']) >= 1 and has_bars(off[0]['2'], on[0]['2']) == 3, \
        'in the first battle before and after the spell and in the next: %s' % [has_bars(off[0][i], on[0][i]) for i in '012']
    assert off[2].read_bytes() == on[2].read_bytes(), 'the card is another one'
    maps = beside(off[2]).read_bytes()
    assert maps == beside(on[2]).read_bytes(), 'the file beside it is another one'
    card = OUT / 'kept-card'
    shutil.copy(off[2], card)
    record = b'\x80\x01\x01' + bytes(((GOBLIN & 0x7F),))
    assert record in maps, 'the record is not in the file'
    older = summed(maps[:8] + maps[8:16] + struct.pack('<I', struct.unpack_from('<I', maps, 16)[0] - 4) + maps[20:-4].replace(record, b''))
    nonsense = summed(maps[:-4].replace(record, b'\x80\x01\xff\x7f'))
    jobs = {'plain': ((), maps, 3), 'again': ((ANALYZED,), maps, 3), 'first': ((ANALYZED,), maps, 0), 'without': ((ANALYZED,), None, 3),
            'older': ((ANALYZED,), older, 3), 'nonsense': ((ANALYZED,), nonsense, 3)}
    found = dict(zip(jobs, POOL.map(lambda job: play('kept-' + job[0], *job[1][0], maps=job[1][1], card=card, slot=job[1][2]), jobs.items())))
    counts = {name: has_bars(found['plain'][0]['0'], found[name][0]['0']) for name in jobs if name not in ('plain', 'first')}
    first = found['first'][0]['0']
    assert counts == dict(again=3, without=0, older=0, nonsense=0), 'bars after a new start: %s' % counts
    assert not any(is_bar_row(row) for row in first), 'bars in the save from before'
    for path in OUT.glob('kept*.mcd*'):
        path.unlink()
    card.unlink()
    return 'in the next battle, and after a save made with the option off and a new start; not in the save before, nor without the file; ' \
           'one without the record or with nonsense there is read; card and file are the same with the option on and off'


def is_bar_row(row):
    return b'\x60\xe8\x68' * 20 in row


def states():
    names = dict(SEAL, state=1, tell=1, save=0, to=0)
    for title, options in ('states-off', ()), ('states-on', (ANALYZED,)):
        run(title, 'kept', *options, card=BEST, **names)
    off, on = kept_pictures('states-off'), kept_pictures('states-on')
    counts = [has_bars(off[i], on[i]) for i in '134']
    assert counts[0] == counts[2] >= 1 and counts[1] == 0, 'bars after the spell, with the state from before it, with the one after: %s' % counts
    return 'after the spell %d bars, with the state from before it %d, with that from after it %d' % tuple(counts)


KINDS = {'always': (ALWAYS,), 'analyzed': (ANALYZED,), 'party': (PARTY,), 'both, 60 fps': (ALWAYS, PARTY, '--sixty'),
         'both, 21:9 at 3 x, filled': (ALWAYS, PARTY, *WIDEST, '--resolution=3', '--fill-strips')}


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


resolution.SCENES['analyze'] = (action(1, CECILIA, 3, ANALYZE, 0), BEST, (400, 470, 540))


def sound():
    waves = []
    for title, options in ('sound-off', ()), ('sound-on', (ALWAYS, PARTY)):
        wave = OUT / (title + '.wav')
        act_play(title, HECARDES, JACK, 1, 0, '--wav=%s' % wave, *options)
        waves.append(wave.read_bytes())
        for path in OUT.glob(title + '*'):
            path.unlink()
    assert waves[0] == waves[1] and len(waves[0]) > 1000000, 'other sound, of %d and %d bytes' % tuple(map(len, waves))
    return '%.1f s, the same to the byte' % (len(waves[0]) / 44100 / 4)


def sheet():
    def one(job):
        name, function = job
        path = OUT / ('sheet-%s.png' % name)
        path.unlink(missing_ok=True)
        function(path)
        for other in OUT.glob('sheet-%s-*' % name):
            other.unlink()
        return path

    def menu(encounter, *options, which='menu', backdrop=5, hp=(-1, -1, -1)):
        def make(path):
            bars_play(path.stem, encounter, ALWAYS, *options, backdrop=backdrop, hp=hp)
            (OUT / ('%s-%s.png' % (path.stem, which))).rename(path)
        return make

    def moment(encounter, frame, who, kind, number, *options, **names):
        def make(path):
            act_play(path.stem, encounter, who, kind, number, ALWAYS, *options, '--shot=%d:%s' % (frame, path), **names)
        return make

    jobs = {'small': menu(1, '--resolution=2', backdrop=3), 'large': menu(HYDRA, '--resolution=2', backdrop=12, hp=(1400, -1, -1)),
            'group': menu(HECARDES, '--resolution=2', which='pick', backdrop=8, hp=(-1, 900, 100)),
            'boss': menu(BOSS, '--resolution=2', backdrop=15, hp=(40000, -1, -1)),
            'blow': moment(HYDRA, 470, RUDY, 1, 0, '--resolution=2', hp=2000, backdrop=12),
            'after': moment(HYDRA, 486, RUDY, 1, 0, '--resolution=2', hp=2000, backdrop=12),
            'guardian': moment(HECARDES, 520, CECILIA, 5, 2, '--resolution=2', force=2, backdrop=8),
            'console': menu(GOBLINS, hp=(-1, 60, 20))}
    paths = list(POOL.map(one, jobs.items()))
    wide = {'wide-21x9': menu(HECARDES, '--resolution=2', *WIDEST, '--fill-strips', backdrop=8, hp=(-1, 900, 100)),
            'wide-16x9': menu(HYDRA, '--resolution=2', '--aspect=16:9', '--fill-strips', backdrop=5, hp=(900, -1, -1))}
    wides = list(POOL.map(one, wide.items()))
    compare.sheet(str(OUT / 'sheet.png'), 4, *map(str, paths))
    compare.sheet(str(OUT / 'sheet-wides.png'), 1, *map(str, wides))
    both = ALWAYS, PARTY

    def ours(encounter, *options, **names):
        def make(path):
            run(path.stem, 'party', *both, *options, slot=0, encounter=encounter, turned=0, **names)
            (OUT / (path.stem + '-pick.png')).rename(path)
        return make

    def hit(frame, *options):
        return lambda path: run(path.stem, 'hurt', *both, *options, '--shot=%d:%s' % (frame, path), slot=0)

    fine, hurt = ('--aspect=16:9', '--fill-strips', '--resolution=2'), dict(p0=6000, p1=2000, p2=200)
    party_jobs = {'party-small': ours(GOBLINS, *fine, backdrop=5, **hurt), 'party-large': ours(HYDRA, *fine, backdrop=12, **hurt),
                  'party-group': ours(HECARDES, *fine, backdrop=8, **hurt), 'party-boss': ours(BOSS, *fine, backdrop=15, **hurt),
                  'party-leap': moment(GOBLINS, 440, RUDY, 1, 0, PARTY, *fine), 'party-hit': hit(505, *fine), 'party-fallen': hit(560, *fine),
                  'party-revived': hit(860, *fine)}
    party_paths = list(POOL.map(one, party_jobs.items()))
    compare.sheet(str(OUT / 'sheet-party.png'), 2, *map(str, party_paths))
    for path in paths + wides + party_paths:
        path.unlink()
    return 'sheet.png (%s), sheet-wides.png and sheet-party.png' % ', '.join(jobs)


def before():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: BEFORE=FILE says which program'
    names, small = dict(SEAL, state=0, to=3, look=1), '--small-map=upperright'

    def play(title, program, card, maps, **more):
        keep = OUT / (title + '.mcd')
        shutil.copy(card, keep)
        beside(keep).unlink(missing_ok=True)
        if maps:
            shutil.copy(maps, beside(keep))
        log = run(title, 'kept', small, keep=keep, program=program, **{**names, **more})
        return kept_pictures(title), keep, log

    one, two = (play(title, program, BEST, None, tell=1, save=1) for title, program in (('before-old', old), ('before-new', PROGRAM)))
    assert one[0] == two[0] and one[1].read_bytes() == two[1].read_bytes(), 'other pictures or another card'
    card, maps = two[1], beside(two[1])
    reads = [play(title, old, card, file, slot=3, tell=0, save=0)[0]['5'] for title, file in (
        ('before-reads', maps), ('before-own', beside(one[1])), ('before-none', None))]
    assert reads[0] == reads[1], 'the program from before does not take the maps of the file'
    assert reads[0] != reads[2], 'the maps show nothing that is not in the picture anyway'
    for path in OUT.glob('before-*.mcd*'):
        path.unlink()
    return 'pictures and card are the same, and it takes the maps from the file with the new record as from its own'


CHECKS = [alone, place, blow, party_place, party_leap, party_blow, party_begin, begin, analyze, kept, states, same_battle, same_guardian, same_analyze, same_wipe, same_menus, same_save, sound, sheet, before]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    resolution.OUT = OUT
    resolution.POOL = POOL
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
