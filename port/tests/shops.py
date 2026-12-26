#!/usr/bin/env python3
"""shops.py -- inns, shops, guilds and who reloads the ARMs on the maps (port/game/services.c, port/sys/mapshops.c); about two minutes

    port/pk port/tests/shops.py [NAME...]

NAME picks checks by the start of their names; without one, all of them. JOBS=8 runs so many games at a time (else one). It needs the listings
of "make maps" (build/maps/): what the program finds in the scripts is compared with what a second reader, scripts() below, finds in them.

    table       who offers what on all maps: with the flags of a save, all clear, all set and at random twice, the same as in the listings
    doors       every town: the marks are at the doors that one has to go through to get there, and at no other
    beyond      a door of a town that leads to another map: nobody there offers anything but a place to save, so it has no mark
    reload      each town with somebody who reloads the ARMs: the symbol is on the small map above the door, and on that person
    milama      the inn there has the bed and the bullets, the other doors what is behind them
    story       a flag of the game changes while the party stands there: the marks go and come with it, in the picture too
    seen        "visited" shows whom the party has seen, and "all" everybody; the large map shows where they are
    shapes      two sizes of the picture, three shapes and three looks: each symbol whole, on the large map and on all rooms, and once in the legend of either
    world       the symbols under the names of the towns that are known, and none under another name; a merchant who stands in the world only where the party has been
    off         without the option every map is what it was, dot by dot, also with all the other marks, but for the line with the buttons; the world
                only without treasures, for their numbers come with the legend now (BEFORE=FILE: a program of before)
    same_field  with the option the game goes on as without: its memory, video memory, sound and log
    same_walk   the same through some doors
    select      with the large map and all rooms opened in a town: afterwards the same game
    states      a state that is saved is the same with the option and without

What it writes goes to build/port/shops/ (never into git).
"""
import os
import random
import re
import shutil
import struct
import sys
import zlib
from collections import Counter, defaultdict
from pathlib import Path

sys.path[:0] = ['port/tests', 'port/tools']
import forward                                      # noqa: E402
import largemaps                                    # noqa: E402
import minimap                                      # noqa: E402
from minimap import FIELD, POOL, PROGRAM, entrances, take        # noqa: E402

OUT = Path('build/port/shops')
SERVICES = 'inn', 'items', 'gear', 'guild', 'smith', 'reload', 'healer', 'save'          # service_t
COLOURS = dict(zip(SERVICES, (b'\x28\x58\xc8', b'\xc8\x28\x38', b'\x48\x58\x68', b'\x80\x30\xb0', b'\x88\x50\x20', b'\xd0\x70\x00',
                              b'\x18\x88\x48', b'\x10\x78\x88')))                        # mapshops.c
EDGE = b'\x10\x10\x18'
ALL = '--map-shops=all', '--small-map=upperright', '--large-map=on'
TOWNS = 4, 7, 8, 9, 11, 12, 13, 14, 30, 31, 32, 33
RELOADERS = {4, 7, 8, 9, 11, 12, 13, 14, 17, 27, 29, 30, 31, 32, 33, 117}                # one of them has no town: the Ancient Arena
FLAGS = 1280
ITEM_SIZE, ITEM_SLOTS = 0x24, 1                     # itemDef_t


def run(title, play, *options, program=PROGRAM, **names):
    minimap.OUT = forward.OUT = OUT
    return minimap.run(title, '../shops/' + play, *options, program=program, **names)


# ===== A second reader of the scripts =====

class Value:
    """a number of a script, or None: nobody can say"""
    def __init__(self, it):
        self.it = it

    def with_(self, other, how):
        other = other.it if isinstance(other, Value) else other
        return Value(None if self.it is None or other is None else int(how(self.it, other)))

    def __eq__(self, other): return self.with_(other, lambda a, b: a == b)
    def __ne__(self, other): return self.with_(other, lambda a, b: a != b)
    def __lt__(self, other): return self.with_(other, lambda a, b: a < b)
    def __le__(self, other): return self.with_(other, lambda a, b: a <= b)
    def __gt__(self, other): return self.with_(other, lambda a, b: a > b)
    def __ge__(self, other): return self.with_(other, lambda a, b: a >= b)
    def __add__(self, other): return self.with_(other, lambda a, b: a + b)
    def __radd__(self, other): return self.with_(other, lambda a, b: a + b)
    def __invert__(self): return Value(None if self.it is None else int(not self.it))

    def __and__(self, other):
        return Value(0) if 0 in (self.it, other.it) else self.with_(other, lambda a, b: a and b and 1)

    def __or__(self, other):
        return Value(1) if self.it or other.it else self.with_(other, lambda a, b: a or b)


class Unknown:
    def __getitem__(self, _):
        return Value(None)


class Flags:
    def __init__(self, words):
        self.words = words

    def __getitem__(self, flag):
        known = isinstance(flag, int) and 0 <= flag < FLAGS
        return Value(self.words[flag // 32] >> flag % 32 & 1 if known else None)


class Variables:
    def __init__(self, first):
        self.first = first

    def __getitem__(self, number):
        return Value(self.first if isinstance(number, int) and number == 0 else None)


NOBODY_SAYS = {name: Unknown() for name in ('party', 'item', 'tool', 'arm')}


def worth(text, first, flags):
    text = re.sub(r'!(?!=)', '~', text)
    names = dict(NOBODY_SAYS, flag=flags, var=Variables(first), result=Value(None), gella=Value(None), partySize=Value(None))
    value = eval(text, {'__builtins__': {}}, names)
    return value.it if isinstance(value, Value) else value


class Listing:
    """a map of "make maps": its people, its commands, and where the script of each kind of person begins"""
    def __init__(self, number):
        self.lines, self.places, self.kinds, self.scripts, self.people = [], {}, {}, {}, {}
        section = ''
        for line in Path('build/maps/map%03d.txt' % number).read_text('latin1').splitlines():
            section = line if line.startswith('; ') and not line.startswith('; Game') else section
            offset = re.match(r'  [0-9A-F]{5}  \.offset (?:L_([0-9A-F]{5}))?\S*\s*; (\d+)$', line)
            label, command = re.match(r'L_([0-9A-F]{5}):', line), re.match(r'  [0-9A-F]{5}  (.*)', line)
            person = re.match(r' *(\d+)  kind (\d+)  anim (-?\d+)', line) if 'actorDefs' in section else None
            if person:
                flag = {way: int(bit, 16) for way, bit in re.findall(r'(shown while|hidden by) flag (0x[0-9A-F]+)', line)}
                self.people[int(person[1])] = int(person[2]), int(person[3]), flag.get('shown while'), flag.get('hidden by')
            elif offset and ('kindScripts' in section or section.startswith('; scripts')):
                (self.kinds if 'kindScripts' in section else self.scripts)[int(offset[2])] = offset[1]
            elif label:
                self.places[label[1]] = len(self.lines)
            elif command:
                self.lines.append(re.sub(r'  ;.*', '', command[1]))

    def walk(self, start, flags):
        """every command that is reached with these flags: [(it, whether it always is)]"""
        ways, been, found = [(self.places.get(start), None, (), True)], set(), []
        while ways:
            at, first, back, sure = ways.pop()
            while at is not None and at < len(self.lines) and (at, first, back, sure) not in been:
                been.add((at, first, back, sure))
                line = self.lines[at]
                word, _, rest = line.partition(' ')
                to = re.search(r'L_([0-9A-F]{5})$', line)
                to = self.places.get(to[1]) if to else None
                found.append((line, sure))
                at += 1
                if word in ('End', 'Ending', 'Restart'):
                    at = None
                elif word == 'Return':
                    at, back = (back[-1], back[:-1]) if back else (None, back)
                elif word in ('Jump', 'Break'):
                    at = to
                elif word == 'Call' and to is not None and len(back) < 8:
                    at, back = to, back + (at,)
                elif word in ('If', 'While'):
                    value = worth(re.sub(r' (else|until) \S+$', '', rest), first, flags)
                    if value is None:
                        sure = False
                        ways.append((to, first, back, sure))
                    elif not value:
                        at = to
                elif re.match(r'Let var\[0\] =', line):
                    number = re.match(r'Let var\[0\] = (-?\d+)$', line)
                    first = int(number[1]) if number else None
        return found


def offers(listing, kind, flags, slots):
    found = set()
    for line, _ in listing.walk(listing.kinds.get(kind), flags):
        for name, service in (('Map_RestParty', 'inn'), ('Map_CureParty', 'healer')):
            if line.startswith('CallCode') and name in line:
                found.add(service)
        for name, service in (('ARM_UPGRADE', 'smith'), ('MAGIC_GUILD', 'guild'), ('CARD_SAVE', 'save'), ('RELOAD', 'reload')):
            if re.match('OpenMenu +' + name, line):
                found.add(service)
        items = re.match(r'OpenMenu +SHOP_BUY, \[(.*)\]', line)
        if items:
            worn = [slots[int(item)] != 0 for item in items[1].split()]
            found |= {name for name, count in (('gear', sum(worn)), ('items', len(worn) - sum(worn))) if count > 2}
    return found


def spawns(number):
    """who stands where, from the disc: [(x, z, the person)], in tiles"""
    with open('extracted/CDSTG.BIN', 'rb') as disc:
        disc.seek(number * 0x91000 + 0x15000)
        data = disc.read(0x91000 - 0x15000)
    at = struct.unpack_from('<6I', data)[4] - 0x80164000
    found = []
    for i in range(320):
        x, z, person, area = struct.unpack_from('<HHBB', data, at + i * 6)
        if area == 0xFF:
            break
        found.append((x, z, person))
    return found


def listed(numbers, words, slots):
    flags, lines = Flags(words), []
    for number in numbers:
        listing, away = LISTINGS[number], {}
        for start in listing.kinds.get(0), listing.scripts.get(0):
            for line, sure in listing.walk(start, flags):
                who = re.match(r'(ShowActor_hide|ShowActor|PlaceActors) +actor\((\d+)\)', line)
                if who and sure and int(who[2]) > 0:
                    away[int(who[2])] = who[1] == 'ShowActor_hide'
        for x, z, person in SPAWNS[number]:
            if person not in listing.people:
                continue
            kind, anim, show, hide = listing.people[person]
            if anim < 0 or away.get(kind) or show is not None and not flags[show].it or hide is not None and flags[hide].it:
                continue
            lines += ['%d %s %d %d' % (number, service, x, z) for service in offers(listing, kind, flags, slots)]
    return lines


LISTINGS, SPAWNS = {}, {}


def table():
    numbers = sorted(int(path.stem[3:]) for path in Path('build/maps').glob('map*.txt'))
    assert len(numbers) == 127, 'no listings: tools/dk make maps'
    LISTINGS.update((number, Listing(number)) for number in numbers)
    SPAWNS.update((number, spawns(number)) for number in numbers)
    chance, words = random.Random(7), 40
    kinds = {'saved': None, 'clear': [0] * words, 'set': [0xFFFFFFFF] * words, 'random': [chance.getrandbits(32) for _ in range(words)],
             'other': [chance.getrandbits(32) for _ in range(words)]}
    symbols = {name: at for at, name in forward.quickbattle.symbols()}
    play = OUT / 'table.play'
    lines = ['include port/tests/load.play\nwait 10\n']
    for name, bits in kinds.items():
        lines += ['poke gameFlags+%d:4 = %d\n' % (i * 4, word) for i, word in enumerate(bits or ())]
        lines += ['services $name-%s.txt\ndump $name-%s.ram\n' % (name, name)]
    play.write_text(''.join(lines + ['stop\n']))
    minimap.OUT = forward.OUT = OUT
    forward.run('table', '--skip-intro', '--play=%s,name=%s,slot=%d' % (play, OUT / 'table', FIELD), card=minimap.CARD)
    said = []
    for name in kinds:
        path = OUT / ('table-%s.ram' % name)
        ram = path.read_bytes()
        path.unlink()
        bits = struct.unpack_from('<%dI' % words, ram, symbols['gameFlags'] & 0x1FFFFF)
        slots = [ram[(symbols['itemDefs'] & 0x1FFFFF) + i * ITEM_SIZE + ITEM_SLOTS] for i in range(256)]
        found = [line.split() for line in (OUT / ('table-%s.txt' % name)).read_text().split('\n')[:-1]]
        found = ['%s %s %d %d' % (number, service, int(x) // 16, int(z) // 16) for number, service, x, z in found]
        wanted = listed(numbers, bits, slots)
        some, others = (sorted(line.split() for line in lines) for lines in (found, wanted))    # who stands behind a counter is a little nearer
        odd = [(a, b) for a, b in zip(some, others) if a[:2] != b[:2] or max(abs(int(a[i]) - int(b[i])) for i in (2, 3)) > 1]
        assert len(some) == len(others) and not odd, '%s: the program has %d, the listings %d; %s' % (name, len(some), len(others), odd[:4])
        reloading = {int(line.split()[0]) for line in found if ' reload ' in line}
        assert reloading <= RELOADERS and (name != 'clear' or reloading == RELOADERS), '%s: somebody reloads on %s' % (name, sorted(reloading))
        count = Counter(line.split()[1] for line in found)
        said.append('%s %d (%s) %08x' % (name, len(found), ' '.join('%d' % count[one] for one in SERVICES), zlib.crc32('\n'.join(sorted(found)).encode())))
    return '%s of 127 maps: %s' % ('/'.join(SERVICES), '; '.join(said))


# ===== The doors =====

def text_of(title):
    text = (OUT / (title + '.txt')).read_text('latin1')
    rooms = {int(a[0]): tuple(int(v) * 16 for v in a[1:]) for a in re.findall(r'^room (\d+) (\d+) (\d+) (\d+) (\d+)', text, re.M)}
    ways = [(x, z - h // 2, to, tx, tz) for x, z, h, to, tx, tz in (map(int, a) for a in re.findall(
        r'^door (\d+) (\d+) \d+ (\d+) height \d+ to (-?\d+) (\d+) (\d+)', text, re.M))]
    marks = [(a[0], *(int(v) if v else None for v in a[1:])) for a in re.findall(
        r'^service (\w+) (\d+) (\d+)(?: door (\d+) (\d+))?$', text, re.M)]
    return rooms, ways, marks


def room_at(rooms, x, z):
    return next((n for n, (x0, z0, x1, z1) in sorted(rooms.items()) if x0 <= x < x1 and z0 <= z < z1), None)


def town(number, *options, pages=0, at=None, title=None, program=PROGRAM, flags=''):
    """goes there; gives what is marked"""
    title = title or 'town-%d' % number
    x, z, way = at or entrances()[number][0]
    log = run(title, 'place', *options, program=program, pages=pages, toMap=number, toX=x, toZ=z, toDir=way)
    return (*text_of(title), minimap.states(log)[0])


def wanted_doors(rooms, ways, marks):
    """by trying: a door is one that has to be gone through when without it nobody gets there from outside"""
    links = [(room_at(rooms, x, z), room_at(rooms, tx, tz) if to < 0 else None, to, (x, z)) for x, z, to, tx, tz in ways]
    outside = {a for a, _, to, _ in links if to in (0, 1)} or {a for a, _, to, _ in links if to >= 2}
    outside.discard(None)

    def reached(start, without):
        """the rooms from there, not through a room"""
        been, todo = set(start) - {without}, list(set(start) - {without})
        while todo:
            here = todo.pop()
            for a, b, to, _ in links:
                if a == here and to < 0 and b is not None and b not in been and b != without:
                    been.add(b)
                    todo.append(b)
        return been

    wanted = set()
    for service, x, z, doorX, _ in marks:
        room = room_at(rooms, x, z)
        if doorX is not None or room in outside:
            continue
        for a, b, to, place in links:
            if to < 0 and None not in (a, b) and a != b:
                behind = reached({b}, a)
                if room in behind and not behind & outside and room not in (reached(outside, a) if a not in outside else ()):
                    wanted.add((service, x, z, *place))
    return wanted


def doors():
    numbers = sorted(set(range(2, 128)) & set(entrances()))
    said, towns = 0, 0

    def one(number):
        rooms, ways, marks, _ = town(number, *ALL)
        found = {mark for mark in marks if mark[3] is not None}
        wanted = wanted_doors(rooms, ways, marks) if {mark[0] for mark in marks} - {'save'} else set()
        assert found == wanted, 'map %d: marks at %s, and they should be at %s' % (number, sorted(found - wanted), sorted(wanted - found))
        for path in OUT.glob('town-%d-*.png' % number):
            path.unlink()
        return len(found)

    counts = dict(zip(numbers, POOL.map(one, numbers)))
    said, towns = sum(counts.values()), [number for number, count in counts.items() if count]
    assert said > 100 and set(TOWNS) <= set(towns), 'only %d on %s' % (said, towns)
    return '%d maps, %d marks at doors on %d of them (%s)' % (len(numbers), said, len(towns), ', '.join(map(str, towns)))


def beyond():
    if not LISTINGS:
        table()
    offered = defaultdict(set)
    for line in (OUT / 'table-clear.txt').read_text().split('\n')[:-1]:
        offered[int(line.split()[0])].add(line.split()[1])
    said = set()
    for number in TOWNS:
        ways = text_of('town-%d' % number)[1] if (OUT / ('town-%d.txt' % number)).exists() else town(number, *ALL)[1]
        for to in {way[2] for way in ways if way[2] >= 2}:
            if to == number or to in TOWNS:
                continue
            assert offered[to] <= {'save'}, 'from map %d to map %d, where there is %s' % (number, to, offered[to])
            said.add((number, to))
    return '%d ways from towns to other maps; nothing but places to save there' % len(said)


# ===== In the pictures =====

def symbols_in(rows, by):
    """the plates in a picture: [(service, the middle, the lower edge)], whole ones only"""
    found, w, h = [], len(rows[0]) // 3, len(rows)
    size = 11 * by
    for service, colour in COLOURS.items():
        for z in range(h - size + 1):
            row, start = rows[z + by], 0
            if colour not in row or EDGE not in rows[z]:
                continue
            while True:
                at = row.find(colour, start)
                if at < 0:
                    break
                start = at + 1
                if at % 3:
                    continue
                x = at // 3 - by
                if x < 0 or x + size > w or row[at - 3:at] != EDGE or rows[z + by - 1][at:at + 3] != EDGE:
                    continue
                corners = [rows[z + dz][(x + dx) * 3:(x + dx) * 3 + 3] for dx, dz in ((size - by - 1, by), (by, size - by - 1), (size - by - 1, size - by - 1))]
                if corners == [colour] * 3 and rows[z][x * 3:(x + size) * 3] == EDGE * size:
                    found.append((service, x + size / 2, z + size))
    return found


def off_place(rows, state, service, x, z, isDoor, by):
    """how many dots of the console the symbol on the small map is away from where the map has that place; None: that is not in the
    picture, or the arrow lies over somebody"""
    at = minimap.on_map(state, rows, by)(x, z)
    leader = minimap.on_map(state, rows, by)(state['x'] + state['centreX'], state['z'] + state['centreZ'])
    if not at:
        return None
    low = at[1] - by if isDoor else at[1] + 5.5 * by
    far = [max(abs(px - at[0]), abs(pz - low)) / by for name, px, pz in symbols_in(rows, by) if name == service]
    if not far and leader and max(abs(at[i] - leader[i]) for i in (0, 1)) < 14 * by:
        return None
    assert far, 'map %d room %d: no %s at %s on the small map; there is %s' % (state['map'], state['room'], service, at, symbols_in(rows, by))
    return min(far)


def below(rooms, x, z):
    """a place where the party can stand to have that one on its small map, and not under its arrow"""
    return x, next(z + more for more in (72, 28, 14, 0) if room_at(rooms, x, z + more) == room_at(rooms, x, z)), 0


def entered(number, door, *options, title, by=1):
    """through a door and out: the small maps' pictures, the large ones' and where the party was, three of each; and town()'s"""
    log = run(title, 'enter', *ALL, *options, '--resolution=%d' % by, toMap=number, toX=door[0], toZ=door[1] + 28, toDir=0)
    states = minimap.states(log)
    assert [state['area'] >= 0 for state in states] == [False, True, False], 'map %d: not in and out' % number
    return ([take(OUT / ('%s-%d.png' % (title, i))) for i in range(3)], [take(OUT / ('%s-large%d.png' % (title, i + 1))) for i in range(3)],
            states, *text_of(title))


HOUSES = 64                                         # mapview.h, VIEW_RECTS


def reload():
    """each with the save's flags; before and after some of them are on other maps, which are the same town"""
    def one(number):
        title = 'reload-%d' % number
        rooms, ways, marks, _ = town(number, *ALL, title=title)
        mine = [mark for mark in marks if mark[0] == 'reload']
        assert mine, 'map %d: nobody reloads' % number
        (x, z), at_doors = mine[0][1:3], [mark[3:] for mark in mine if mark[3] is not None]
        if not at_doors:                            # he sits in the street
            name = title + '-0'
            state = town(number, *ALL, '--resolution=4', at=below(rooms, x, z), title=name)[3]
            far = off_place(take(OUT / (name + '-0.png')), state, 'reload', x, z, False, 4)
            assert far is not None and far < 16, 'map %d: the symbol is %s dots away' % (number, far)
            return number, 0
        for i, door in enumerate(at_doors):
            name = '%s-%d' % (title, i)
            if room_at(rooms, *door) >= HOUSES:     # behind another door
                continue
            small, large, states, *_ = entered(number, door, title=name, by=4)
            far = off_place(small[0], states[0], 'reload', *door, True, 4)
            assert far is not None and far < 16, 'map %d: the symbol at the door is %s dots away' % (number, far)
            room = states[1]['area'] + HOUSES
            if room == room_at(rooms, x, z):
                inside = x - rooms[room][0] + states[1]['x0'] * 16, z - rooms[room][1] + states[1]['z0'] * 16
                far = off_place(small[1], states[1], 'reload', *inside, False, 4)
                assert far is None or far < 16, 'map %d: the symbol inside is %s dots away' % (number, far)
                assert any(name == 'reload' for name, *_ in symbols_in(large[1], 4)), 'map %d: not on the large map of the house' % number
        return number, len(at_doors)

    if not LISTINGS:
        table()
    there = {int(line.split()[0]) for line in (OUT / 'table-saved.txt').read_text().split('\n') if ' reload ' in line}
    numbers = sorted(there & set(entrances()) - {17})
    found = dict(POOL.map(one, numbers))
    assert found.keys() >= {4, 7, 8, 9, 11, 12, 13, 14}, 'only on %s' % sorted(found)
    return 'map and doors on the way: ' + ', '.join('%d %d' % pair for pair in found.items()) + '; each symbol at its door, and on the person'


NAMES = dict(zip(SERVICES, ('Inn', 'Items', 'Weapons', 'Magic Guild', 'ARM smith', 'Reload', 'Healer', 'Save')))


def in_legend(title, page, by):
    """the services that the legend of a large map has, by its symbols and by its words: page is "legend" or "rooms-legend\""""
    log = (OUT / (title + '.log')).read_text('latin1')
    lines = log[:log.index('%s-%s.png' % (title, page))].split('map: shows room' if page == 'legend' else 'chosen, at')[-2]
    words = Counter(name for name, _ in re.findall(r'legend: (.*) at \d+ (\d+)', lines))
    top = min(int(z) for z in re.findall(r'legend: .* at \d+ (\d+)', lines))
    symbols = Counter(one[0] for one in symbols_in(take(OUT / ('%s-%s.png' % (title, page))), by) if one[2] > top)
    assert symbols == Counter(service for service in SERVICES if NAMES[service] in words), '%s: %s beside %s' % (title, symbols, words)
    assert max(symbols.values(), default=1) == 1, '%s: one is there twice: %s' % (title, symbols)
    return set(symbols)


def fit(found, wanted, by):
    """found: symbols of a picture, wanted: (service, x, z) in the game's dots, z the lower edge. How far the farthest one is from a place that is
    wanted, for the best size and corner of the map; and that size"""
    best = 9999, 0
    for size in range(by, 24 * by + 1):
        for name, px, pz in found:
            for x, z in ((x, z) for other, x, z in wanted if other == name):
                left, top = px - x * size / 16, pz - z * size / 16
                far = max(min(max(abs(px - x * size / 16 - left), abs(pz - z * size / 16 - top)) for other, x, z in wanted if other == name)
                          for name, px, pz in found)
                best = min(best, (far, size))
    return best


def on_large(marks, rooms, room):
    """what the large map of a room has to show, with where"""
    return {(name, *(at if at[0] is not None else (x, z))) for name, x, z, *at in marks
            if room_at(rooms, *(at if at[0] is not None else (x, z))) == room}


def milama():
    said = []
    for by in 1, 4:
        title = 'milama-%d' % by
        rooms, ways, marks, _ = town(7, *ALL, '--map-rooms=whole', '--resolution=%d' % by, pages=3, title=title)
        at_doors = defaultdict(set)
        for name, x, z, *door in marks:
            if door[0] is not None:
                at_doors[tuple(door)].add(name)
        assert sorted(map(sorted, at_doors.values())) == sorted([['inn', 'reload'], ['healer'], ['items'], ['gear'], ['guild'], ['smith']]), (
            'the doors have %s' % dict(at_doors))
        rows = take(OUT / (title + '-large.png'))
        found, wanted = symbols_in(rows, by), on_large(marks, rooms, 0)
        legend, on_map = in_legend(title, 'legend', by), found
        assert legend == {one[0] for one in wanted}, 'the legend has %s' % legend
        assert Counter(one[0] for one in on_map) <= Counter(one[0] for one in wanted) and len(on_map) >= 7, (
            'on the map %s, and there should be %s' % (on_map, wanted))        # the smith's house is farther away than the map shows
        worst, size = fit(on_map, wanted, by)
        assert worst <= 16 * by, 'the symbols are not at the doors, one is %.1f dots away' % worst
        every = Counter(one[0] for one in symbols_in(take(OUT / (title + '-rooms.png')), by))
        assert not Counter(mark[0] for mark in marks) - every - Counter(('inn',)), 'all rooms: %s' % every       # at 1 x the bullets lie over the bed
        said.append('%d on the large map at %d x, %d on all rooms' % (len(on_map), by, sum(every.values())))
        take(OUT / (title + '-0.png'))
    return 'the inn has the bed and the bullets; ' + ', '.join(said)


def flag_lines(**flags):
    return ''.join('let word = gameFlags+{0}:4\nif word {1} {2}\n    poke gameFlags+{0}:4 = word {3} {2}\nend\n'.format(
        int(name[1:], 16) // 32 * 4, '!&' if value else '&', 1 << int(name[1:], 16) % 32, '+' if value else '-') for name, value in flags.items())


def story():
    """flags of the game by their numbers, before the party comes and while it stands there"""
    every = Counter(SERVICES)
    cases = ((2, dict(x5A=0), Counter(('inn', 'items', 'save'))), (2, dict(x5A=1), Counter(('save',))),                      # the village burns
             (14, dict(x121=0, x123=0), every), (14, dict(x121=1, x123=0), Counter(('save',))), (14, dict(x121=1, x123=1), every),
             (30, dict(x73=0, x150=0), every + Counter(('gear',)) - Counter(('inn',))), (30, dict(x73=1, x150=0), every + Counter(('gear',))))

    def one(job):
        i, (number, flags, wanted) = job
        title = 'story-%d' % i
        x, z, way = entrances()[number][0]
        play = OUT / (title + '.play')
        others = next(case[1] for case in cases if case[0] == number and case[2] != wanted)     # and then as it is in another part of the story
        play.write_text('include port/tests/load.play\nwait 10\n' + flag_lines(**flags) + 'include port/tests/goto.play\nwait 90\n'
                        'map 0 $name\nshot $name-a.png\n' + flag_lines(**others) + 'wait 3\nmap 0 $name-then\nshot $name-b.png\nstop\n')
        forward.OUT = OUT
        forward.run(title, '--skip-intro', *ALL, '--play=%s,name=%s,slot=%d,toMap=%d,toX=%d,toZ=%d,toDir=%d' % (
            play, OUT / title, FIELD, number, x, z, way), card=minimap.CARD)
        first, then = (Counter(mark[0] for mark in text_of(name)[2] if mark[3] is None) for name in (title, title + '-then'))
        assert first == wanted, 'map %d with %s: %s' % (number, flags, dict(first))
        pictures = [Counter(one[0] for one in symbols_in(take(OUT / ('%s-%s.png' % (title, name))), 1)) for name in 'ab']
        return number, first, then, pictures

    found = list(POOL.map(one, enumerate(cases)))
    assert found[0][2] == found[1][1] and found[1][2] == found[0][1], 'in Surf Village the marks do not go and come while the party stands there: %s' % found[:2]
    changed = sum(first != then for _, first, then, _ in found)
    return '%d states of three towns; in %d of them the marks change at once with a flag' % (len(cases), changed)


def seen():
    rooms, ways, marks, _ = town(7, *ALL, title='seen-first')
    inn = next(mark[3:] for mark in marks if mark[0] == 'inn' and mark[3] is not None)
    log = {}
    for kind in 'visited', 'all':
        small, large, *_ = entered(7, inn, '--map-shops=' + kind, title='seen-' + kind)
        log[kind] = [Counter(one[0] for one in symbols_in(rows, 1)) for rows in large]
    first, inside, after = log['visited']
    assert not first['inn'] and not first['reload'] and not first['guild'], 'before anybody went in: %s' % first
    assert inside['inn'] == inside['reload'] == 1, 'in the inn: %s' % inside
    assert after['inn'] == after['reload'] == 1 and not after['guild'], 'afterwards: %s' % after
    assert log['all'][0] == log['all'][2] and all(log['all'][0][name] for name in SERVICES if name != 'smith'), '"all": %s' % log['all'][0]
    return 'the inn\'s door has its symbols once the party has been in it; with "all" %d kinds are there from the start' % len(log['all'][0])


def shapes():
    kinds = {'4x3': (), '16x9': ('--aspect=16:9',), '21x9': ('--aspect=screen', '--screen=3440x1440')}
    jobs = [(kind, by, look) for kind in kinds for by in (1, 4) for look in ('tiles', 'flat', 'dark')]
    names = {}

    def one(job):
        kind, by, look = job
        title = 'shapes-%s-%d-%s' % job
        rooms, _, marks, _ = town(14, *ALL, *kinds[kind], '--resolution=%d' % by, '--map-look=' + look, '--map-rooms=whole', pages=3, title=title)
        large = take(OUT / (title + '-large.png'))
        every = Counter(one[0] for one in symbols_in(take(OUT / (title + '-rooms.png')), by))
        take(OUT / (title + '-0.png'))
        wanted = Counter(name for name, *_ in on_large(marks, rooms, 0))
        legend, on_map = in_legend(title, 'legend', by), symbols_in(large, by)
        assert legend == set(wanted), '%s: the legend has %s' % (title, legend)
        there = Counter(one[0] for one in on_map)
        assert there and there <= wanted, '%s: %s on the large map, of %s' % (title, there, wanted)
        assert every and set(every) <= {mark[0] for mark in marks}, '%s: %s on all rooms' % (title, every)
        legend = in_legend(title, 'rooms-legend', by)
        assert legend == {mark[0] for mark in marks}, '%s: the legend of all rooms has %s' % (title, legend)
        names[kind, by] = sum(there.values())
        return sum(every.values())

    found = list(POOL.map(one, jobs))
    return '%d pictures; %d to %d symbols on the large map, %d to %d on all rooms' % (
        len(jobs) * 4, min(names.values()), max(names.values()), min(found), max(found))


def world():
    names = dict(largemaps.WORLDS[0], known=largemaps.KNOWN)
    found = {}
    for kind in 'off', 'visited', 'all':
        run('world-' + kind, 'world', '--no-map-shops' if kind == 'off' else '--map-shops=' + kind, '--large-map=on', '--resolution=4', **names)
        found[kind] = [symbols_in(take(OUT / ('world-%s-%s.png' % (kind, page))), 4) for page in ('open', 'near', 'all')]
    assert not any(found['off']), 'symbols without the option'
    count = [Counter(one[0] for one in page) for page in found['all']]
    assert all(page['reload'] and page['inn'] for page in count) and count[0]['inn'] > 1, 'few of them: %s' % count     # smallest: one place has its name
    assert not any(page['save'] for page in count), 'places to save in the world'
    # on the smallest one only the nearest place has its name, so what comes with the entire map are merchants who stand in the world, where the party has not been
    run('world-whole', 'world', '--map-shops=all', '--map-rooms=whole', '--large-map=on', '--resolution=4', **names)
    whole = [Counter(one[0] for one in symbols_in(take(OUT / ('world-whole-%s.png' % page)), 4)) for page in ('open', 'near', 'all')][2]
    assert whole - count[2] == Counter(gear=2, items=1), 'merchants of the world: %s with the entire map, %s with explored areas' % (whole, count[2])
    return 'opened, close up and all of it: %s symbols, and with "visited" %s' % tuple(
        '/'.join(str(len(page)) for page in found[kind]) for kind in ('all', 'visited'))


# ===== Without it, and what the game notices =====

def off():
    old = os.environ.get('BEFORE')
    if not old:
        return 'left out: no BEFORE=FILE'
    every = '--map-rooms=whole', '--map-chests=hidden', '--map-count', '--map-contents', '--map-people', '--map-trail'
    jobs = [(number, by, i, program) for number in (7, 14) for by in (1, 4) for i in (0, 1) for program in (old, PROGRAM)]

    def one(job):
        number, by, i, program = job
        title = 'off-%d-%d-%d-%s' % (number, by, i, 'new' if program == PROGRAM else 'old')
        x, z, way = entrances()[number][0]
        run(title, 'pages', '--small-map=upperright', '--large-map=on', '--resolution=%d' % by, *(every if i else ()), program=program, pages=3,
            toMap=number, toX=x, toZ=z, toDir=way)
        line = largemaps.LINE * by
        found = [take(OUT / (title + '-0.png'))] + [take(OUT / ('%s-%s.png' % (title, page)))[:-line] for page in ('large', 'rooms')]
        if i:
            return found
        run(title, 'world', '--large-map=on', '--resolution=%d' % by, *(every if i else ()), program=program, known=largemaps.KNOWN,
            **largemaps.WORLDS[0])
        return found + [take(OUT / ('%s-%s.png' % (title, page)))[:-line] for page in ('open', 'near', 'all')]

    found = dict(zip(jobs, POOL.map(one, jobs)))
    for number, by, i, program in jobs[::2]:
        assert found[number, by, i, old] == found[number, by, i, PROGRAM], 'map %d at %d x: another picture' % (number, by)
    return '%d pictures the same as before' % sum(map(len, found.values()))


def same(scene):
    minimap.OUT = forward.OUT = OUT

    def one(number):
        return forward.look('same_%s-%d' % (scene, number), scene, *(ALL if number % 2 else ()))

    found = list(POOL.map(one, range(8)))
    text = forward.compare_scene(scene, found[::2], found[1::2])
    assert 'but' not in text, text
    return 'the same: ' + text


def same_field():
    return same('field')


def same_walk():
    return same('walk')


def select():
    minimap.OUT = forward.OUT = OUT
    x, z, way = entrances()[7][0]
    given = minimap.run
    minimap.run = lambda title, play, *options, **names: given(title, play, '--map-shops=all', *options, **names)
    try:
        return minimap.given_back('select', rooms=1, toMap=7, toX=x, toZ=z, toDir=way)
    finally:
        minimap.run = given


def states():
    import states as kept                           # not above: its folder is made at once

    def one(number):
        title, folder, parts = 'kept-%d' % number, OUT / ('states-%d' % number), []
        shutil.rmtree(folder, ignore_errors=True)
        forward.OUT = OUT
        forward.run(title, '--skip-intro', '--states=%s' % folder, *ALL[1:], *(ALL[:1] if number % 2 else ()),
                    '--play=port/tests/states/keep.play,slot=%d,name=%s' % (FIELD, OUT / title), card=minimap.CARD)
        (OUT / (title + '.ram')).unlink()
        kept.rebuilt((folder / 'state-01.wastate').read_bytes(), parts.extend)
        shutil.rmtree(folder)
        return {name: (version, data) for name, _, version, data in parts}

    found = list(POOL.map(one, range(8)))
    names = [list(one) for one in found]
    assert all(one == names[0] for one in names), 'other parts: %s' % sorted(set(names[0]) ^ set(names[1]))
    differ = [name for name in names[0] if len({one[name] for one in found[::2]}) == 1 and any(one[name] != found[0][name] for one in found[1::2])]
    if 'memory' in differ or len({one['memory'] for one in found[::2]}) > 1:
        views = [memoryview(one['memory'][1]).cast('I') for one in found]
        places = [at for at in range(len(views[0])) if len({view[at] for view in views[::2]}) == len({view[at] for view in views[1::2]}) == 1
                  and views[0][at] != views[1][at]]
        assert not places, 'other words: %s' % ['%X' % (at * 4) for at in places[:4]]
    assert not set(differ) - {'memory'}, 'they differ: %s' % differ
    return 'with %d parts, all alike' % len(names[0])


def main():
    names = sys.argv[1:]
    OUT.mkdir(parents=True, exist_ok=True)
    failed = done = 0
    for one in CHECKS:
        if names and not any(one.__name__.startswith(name) for name in names):
            continue
        done += 1
        try:
            print('%-12sok: %s' % (one.__name__, one()), flush=True)
        except AssertionError as error:
            print('%-12sFAILS: %s' % (one.__name__, error), flush=True)
            failed += 1
    print('\n%d of %d ok' % (done - failed, done))
    return failed != 0


CHECKS = [table, doors, beyond, reload, milama, story, seen, shapes, world, off, same_field, same_walk, select, states]

if __name__ == '__main__':
    sys.exit(main())
