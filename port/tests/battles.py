#!/usr/bin/env python3
"""battles.py -- runs every action of a battle once, eight at a time: all ARMs, Fast Draws, spells, Forces, items, Guardians
and the monsters' skills, each in a battle of its own with a picture of its middle; then what else can happen in one.

    port/pk port/tests/battles.py [--cover] [--sheets] [--twins N] [--resolution N] [--aspect W:H] [NAME...]

NAME picks runs by the start of their names. One action each (port/tests/battle/action.play): attack, defend, arm, draw,
learn, spell, item, mystic, force, guardian, high, skill, or skill_017. The other scripts of port/tests/battle/: state (every
state of a unit), auto (every Auto Battle plan), encounter (all 420 groups of monsters: some turns and an end), event
(the battles the maps' scripts end) and scene (the menu by its buttons, running away, counters, reflected spells, revival,
level up, defeat ...).

Each run loads a save from build/port/cards/, mostly the first of SCEVMC0-SCUS94608.mcd, a party of level 99.
What it writes goes to build/port/battles/ (never into git): NAME.log, NAME.png, with --sheets sheet_*.png with 40
pictures each in the order of the list, with --cover NAME.hits for port/tools/cover.py. --twins N compares every Nth call of a handwritten
drawing function with the original's (port/sys/twins.c). --resolution N draws N times as fine (2 to 4), --aspect 16:10 or
16:9 wider, --aspect 3440x1440 as wide as that screen. --log sys,mid logs more. PROGRAM=FILE tries another program.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

OUT = Path(os.environ.get('OUT', 'build/port/battles'))
PROGRAM = os.environ.get('PROGRAM', 'build/port/wildarms')
CARDS = Path('build/port/cards')
BEST = ('SCEVMC0-SCUS94608', 0)                     # (card, save): a party of level 99
YOUNG = ('wild-arms.14496', 12)                     # one of level 10, 9 and 9
HALFWAY = ('wild-arms.14502', 12)                   # one of level 22
LOAD_ADDRESS = 0x80011420
ENCOUNTERS, ENCOUNTER_BYTES = 420, 0x47800          # in CDEN.BIN
RUDY, JACK, CECILIA, FIRST_MONSTER = 0, 1, 2, 3
ATTACK, DEFEND, SKILL, ITEM, GUARDIAN = 1, 2, 3, 4, 5
RUNES = 21
FALLBACK = 5                                        # a group of one large monster, for skills no monster has
STATES = [*range(10), 11, 12, 14, *range(16, 19), *range(20, 27), *range(28, 33), *range(40, 44)]    # UST_*
AUTO_ENCOUNTERS = (1, 60, 150, 240, 330, 390)
EVENTS = (0x37, 0x43, 0xD1, 0xD5, 0xD6, 0xD7, 0xDE, *range(0xE7, 0xEF), 0xF2, *range(0xF6, 0xFC))    # eventEncounters
ONE_PICTURE = ('action', 'auto', 'encounter', 'flee', 'protect', 'reflect', 'finish')
ALWAYS_NULL = {'Btl_UpdateGauge'}                   # reads unit->cmd before the first turn has set it, in every battle

exe = Path('extracted/WILDARMS.EXE').read_bytes()[0x800:]
symbols = {}
for text in Path('config/symbols.main.txt').read_text().splitlines():
    match = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+);', text)
    if match:
        symbols[match.group(1)] = int(match.group(2), 16)


def read(layout, address):
    return struct.unpack_from('<' + layout, exe, address - LOAD_ADDRESS)


def name(table, i):
    at = read('I', symbols[table] + 4 * i)[0] - LOAD_ADDRESS
    if not 0 <= at < len(exe):
        return '?'
    text = exe[at + 1:exe.index(b'\0', at + 1)]      # the first byte is the icon
    return text.decode('ascii', 'replace')


def monsters_with_skills():
    """for every skill of the monsters: (encounter, the monster's place in it) of the first that has it. A 0
    is also what stands in places that are not used, whose animation need not exist: skill 0 has to have a chance."""
    found = {}
    with open('extracted/CDEN.BIN', 'rb') as file:
        for encounter in range(ENCOUNTERS):
            file.seek(encounter * ENCOUNTER_BYTES + 0x100)
            data = file.read(0x700)
            place = 0
            for group in range(struct.unpack_from('<h', data, 6)[0]):
                record = data[0x2C + group * 0xCC:]
                for k in range(8):
                    if record[108 + k] != 0xFF and (record[116 + k] or record[128] and record[108 + k]):
                        found.setdefault(record[108 + k], (encounter, place))
                place += record[0]
    return found


def actions():
    """(name, label, script, names for the script, save) of every single action"""
    result = []
    for title, label, encounter, who, kind, number, group, target, force in single_actions():
        result.append((title, label, 'action', dict(encounter=encounter, backdrop=encounter % 67, who=who, kind=kind,
                                                    action=number, group=group, target=target, force=force), BEST))
    return result


def scenes():
    """the same for everything else"""
    result = []

    def add(title, label, script, save=BEST, **names):
        names.setdefault('encounter', FALLBACK)
        names.setdefault('backdrop', names['encounter'] % 67)
        result.append((title, label, script, names, save))

    add('scene_menu', 'all windows', 'menu')
    add('scene_ring', 'Equip, Unit, Auto, Run', 'ring')
    add('scene_flee', 'running away', 'flee', encounter=1)
    add('scene_protect', 'Protector, counters', 'protect')
    add('scene_answers', 'Bomb, Life Guard, Banish', 'answers')
    add('scene_reflect', 'Reflect, Awaken, Prison', 'reflect', skill=26, sleep=164)
    add('scene_element', 'the eight elements', 'element')
    add('scene_revive', 'death and revival', 'revive')
    add('scene_level', 'level up, items', 'won', save=YOUNG, encounter=150)
    add('scene_lost', 'the party is beaten', 'lost', save=YOUNG, encounter=390)
    for title, who, kind, number, force, event in (
            ('arm', RUDY, SKILL, 0, 0, 0), ('draw', JACK, SKILL, 0, 0, 0), ('spell', CECILIA, SKILL, 26, 0, 0),
            ('guardian', RUDY, GUARDIAN, 2, 2, 0), ('attack', RUDY, ATTACK, 0, 0, 0)):
        add('scene_finish_' + title, 'the last blow', 'finish', who=who, kind=kind, action=number, force=force, event=0)
    for encounter in EVENTS:
        add('event_%03d' % encounter, 'an event battle', 'finish', encounter=encounter, who=RUDY, kind=ATTACK, action=0,
            force=0, event=1)
    for bit in STATES:
        add('state_%02d' % bit, 'a unit state', 'state', bit=bit)
    for plan in range(1, 6):
        for encounter in AUTO_ENCOUNTERS:
            for hurt in range(4):
                add('auto_%d_%03d_%d' % (plan, encounter, hurt), 'Auto Battle', 'auto', plan=plan, encounter=encounter,
                    save=(BEST, HALFWAY)[hurt & 1], seed=encounter + hurt, hurt=hurt, lasting=0)
    for encounter in range(ENCOUNTERS):
        add('encounter_%03d' % encounter, 'group of monsters', 'encounter', encounter=encounter)
    return result


def single_actions():
    """(name, label, encounter, who, kind, action, group, target, force); group -2: whom the action is meant for"""
    group = 1                                       # two monsters
    result = [('attack_%d' % who, 'Attack', group, who, ATTACK, 0, -2, -2, 0) for who in range(3)]
    result += [('attack_3', 'Attack', group, FIRST_MONSTER, ATTACK, 0, -2, -2, 0)]
    result += [('defend_%d' % who, 'Defend', group, who, DEFEND, 0, -2, -2, 0) for who in range(3)]
    for i in range(8):
        result.append(('arm_%d' % i, name('armNames', i), group, RUDY, SKILL, i, -2, -2, 0))
    for i in range(16):
        result.append(('draw_%02d' % i, name('fastDrawNames', i), group, JACK, SKILL, i, -2, -2, 0))
    for i in range(16):
        result.append(('learn_%02d' % i, name('fastDrawNames', i), group, JACK, SKILL, i | 0x10, -2, -2, 0))
    for i in range(100):
        if read('H', symbols['spellDefs'] + 14 * i + 6)[0] & 1:
            result.append(('spell_%02d' % i, name('spellNames', i), group, CECILIA, SKILL, i, -2, -2, 0))
    for i in range(181):
        use, mystic = (read('H', symbols['itemDefs'] + 36 * i + at)[0] for at in (2, 28))
        if use >> 1 & 1:
            result.append(('item_%03d' % i, name('itemNames', i), group, RUDY, ITEM, i, -2, -2, 0))
        if mystic >> 9 & 1:
            result.append(('mystic_%03d' % i, name('itemNames', i), group, CECILIA, ITEM, i, -2, -2, 1))
    for i in range(8):
        result.append(('force_lockon_%d' % i, 'Lock On', group, RUDY, SKILL, i, -2, -2, 1))
        result.append(('force_fury_%d' % i, 'Fury Shot', group, RUDY, SKILL, i, -2, -2, 4))
    result.append(('force_protector', 'Protector', group, RUDY, DEFEND, 0, -2, -2, 3))
    result.append(('force_accelerator', 'Accelerator', group, JACK, ATTACK, 0, -2, -2, 1))
    result.append(('force_sonic', 'Sonic Vision', group, JACK, ATTACK, 0, -2, -2, 3))
    for i in range(RUNES):
        who = i % 3                                 # any of the three summons
        result.append(('guardian_%02d' % i, name('guardianNames', i), group, who, GUARDIAN, i, -1, -1, 2))
        result.append(('high_%02d' % i, name('guardianNames', i), group, CECILIA, GUARDIAN, i + RUNES, -1, -1, 3))
    owners = monsters_with_skills()
    for i in range(214):
        encounter, place = owners.get(i, (FALLBACK, 0))
        result.append(('skill_%03d' % i, name('enemySkillNames', i) + ('' if i in owners else ' (no monster has it)'),
                       encounter, FIRST_MONSTER + place, SKILL, i, -2, -2, 0))
    return result


OPTIONS = []                                        # more of them, from widescreen.py


def run(action, cover, twins, resolution, aspect, options=None, log='sys', keep=False):
    title, label, script, given, (card_name, slot) = action
    base = OUT / title
    for old in OUT.glob(title + '.*'):
        old.unlink()
    card = base.with_suffix('.mcd')
    shutil.copy(CARDS / (card_name + '.mcd'), card)
    names = dict(given, slot=slot, picture=base.with_suffix('.png') if script in ONE_PICTURE else base)
    command = ['timeout', str(100 * resolution), PROGRAM, '--skip-intro', '--headless', '--fast', '--card1=%s' % card,
               '--card2=none', '--log=' + log,
               '--play=port/tests/battle/%s.play,' % script + ','.join('%s=%s' % item for item in names.items())]
    if resolution > 1:
        command.insert(3, '--resolution=%d' % resolution)
    if aspect:
        command[3:3] = ['--aspect=' + aspect] if ':' in aspect else ['--aspect=screen', '--screen=' + aspect]
    command[3:3] = [option.replace('NAME', str(base)) for option in (OPTIONS if options is None else options)]
    if twins:
        command.insert(3, '--twins=%d' % twins)
    if cover:
        command.insert(3, '--cover=%s:%s' % (OUT / 'places', base.with_suffix('.hits')))
    done = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    if not keep:
        card.unlink()
    log = done.stdout.decode('latin1')
    base.with_suffix('.log').write_text(log)
    turns = re.findall(r'battle: (?:\S+\.png|alone): (.*)', log)
    ends = re.findall(r'battle: ((?:goes on|is over|is lost) after .*)', log)
    stop = re.findall(r'STOP.*|play: \w+\.play:\d+: .*', log)
    said = re.findall(r'port play: (.*)', log)
    if done.returncode:
        verdict = 'FAILS (exit %d) %s' % (done.returncode, stop[-1] if stop else '')
    elif any(end.startswith('goes on') for end in ends):
        verdict = 'FAILS: the battle ' + ends[-1]
    elif script == 'auto':
        verdict = 'ok: ' + ends[-1] if ends else 'FAILS: no battle'
    elif script != 'action':
        verdict = 'ok: %d turns' % len(turns) + ''.join('; ' + text for text in said if ' try ' not in text)
    elif not turns:
        verdict = 'FAILS: no turn'
    else:
        verdict = 'ok: ' + turns[0]
    odd = sorted(set(re.findall(r'(?:reads|writes) address .*, in\n\s+0x\w+\s+(\w+)', log)) - ALWAYS_NULL)
    if odd:
        verdict += '; through NULL: ' + ' '.join(odd)
    return '%-18s %-24s %s' % (title, label[:24], verdict)


def sheets(chosen):
    for old in OUT.glob('sheet_*.png'):
        old.unlink()
    pictures = [str(path) for action in chosen for path in sorted(OUT.glob(action[0] + '.*png'))]
    for i in range(0, len(pictures), 40):
        path = OUT / ('sheet_%02d.png' % (i // 40))
        subprocess.run([sys.executable, 'port/tools/compare.py', 'sheet', str(path), '5'] + pictures[i:i + 40], check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('names', nargs='*')
    parser.add_argument('--cover', action='store_true')
    parser.add_argument('--sheets', action='store_true')
    parser.add_argument('--twins', type=int, metavar='N')
    parser.add_argument('--resolution', type=int, metavar='N', default=1)
    parser.add_argument('--aspect', metavar='W:H')
    parser.add_argument('--log', metavar='KINDS', default='sys')
    parser.add_argument('--option', action='append', default=[], help='for the program; NAME in it is the place of what it writes')
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    chosen = [a for a in actions() + scenes() if not args.names or any(a[0].startswith(n) for n in args.names)]
    if args.cover:
        subprocess.run([sys.executable, 'port/tools/cover.py', 'places', PROGRAM, str(OUT / 'places')], check=True)
    with ThreadPoolExecutor(8) as pool:
        lines = []
        for line in pool.map(lambda action: run(action, args.cover, args.twins, args.resolution, args.aspect, args.option, args.log), chosen):
            print(line, flush=True)
            lines.append(line)
    if args.twins:
        total = {}
        for action in chosen:
            for twin, *numbers in re.findall(r'twins: (\w+) +(\d+) calls, +(\d+) compared, +(\d+) words written, (\d+) differ',
                                             (OUT / (action[0] + '.log')).read_text()):
                total[twin] = [a + int(b) for a, b in zip(total.get(twin, [0] * 4), numbers)]
        for twin, numbers in total.items():
            print('%-20s %8d calls, %6d compared, %8d words written, %d differ' % (twin, *numbers))
    kinds = {}
    for action, text in zip(chosen, lines):
        count = kinds.setdefault(action[0].split('_')[0], [0, 0])
        count[0] += ' ok: ' in text
        count[1] += 1
    print('\n' + ', '.join('%s %d of %d' % (kind, *count) for kind, count in kinds.items()))
    if args.sheets:
        sheets(chosen)
    return any(' ok: ' not in text for text in lines)


if __name__ == '__main__':
    sys.exit(main())
