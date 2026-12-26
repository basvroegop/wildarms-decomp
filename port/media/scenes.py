"""scenes.py -- what make.py makes: for each heading of the text the films and pictures, how they are played and what they show"""
import shutil
import sys
import time
from pathlib import Path

from PIL import Image

from pictures import FONT, both, enlarged, rows

sys.path[:0] = ['port/tests', 'port/tools']


WORK = Path('build/port/media/work')
BEST = 'SCEVMC0-SCUS94608'                          # one save, a party of level 99 with everything
CARD1, CARD2, CARD3, CARD4 = 'wild-arms.14496', 'wild-arms.14502', 'wild-arms.14503', 'wild-arms.14504'     # one play from beginning to end

WIDE = '--aspect=screen --screen=428x240 --resolution=4 --fill-strips --sixty'      # 16:9 with not a column missing: 3840 / 9
ORIGINAL = '--resolution=1'

ATTACK, DEFEND, SKILL, ITEM, GUARDIAN = 1, 2, 3, 4, 5
RUDY, JACK, CECILIA = 0, 1, 2

SCENES = []


def scene(name, what, play=None, options=WIDE, **more):
    """the function below it makes the scene's films and pictures"""
    def keep(function):
        SCENES.append({'name': name, 'what': what, 'play': play, 'options': options, 'make': function, **more})
        return function
    return keep


def fight(encounter, backdrop, *acts, then=(), slot=0, seed=7, hold=60, alone=1, lasting=1, hp=()):
    """names for fight.play; acts, and then those of the second turn: (who, kind, action[, group[, force]]); hp: what Rudy, Jack, Cecilia and the
    first three monsters have left, 0: all"""
    names = dict(slot=slot, encounter=encounter, backdrop=backdrop, seed=seed, hold=hold, alone=alone, lasting=lasting)
    for i in range(6):
        names['hp%d' % i] = hp[i] if i < len(hp) else 0
        who, kind, action, group, force = -1, 0, 0, 0, 0
        turn = acts if i < 3 else then
        if i % 3 < len(turn):
            who, kind, action, *more = turn[i % 3]
            group, force = (*more, *(-2, 0)[len(more):])
        for name, value in ('who', who), ('kind', kind), ('act', action), ('group', group), ('force', force):
            names['%s%d' % (name, i + 1)] = value
    return names


# ===== 01: the picture =====

ARCH_SMASH, TRUMP_CARD, FIRE = (RUDY, SKILL, 7), (JACK, SKILL, 15), (CECILIA, GUARDIAN, 2, -1, 2)


@scene('01/battle', 'A battle in 16:9, four times as fine, at 60 pictures a second: Rudy and Jack against three monsters of the plains', 'fight',
       names=fight(77, 1, ARCH_SMASH, TRUMP_CARD))
def battle(job):
    base = job.run()
    job.film(base, master=1)
    job.picture(job.frame(base, 330), best=1)
    job.picture(job.frame(base, 840), '01/battle-2')


@scene('01/before-after', 'The same moment of the same battle: the original beside 16:9, 4x, without the black strips', 'fight',
       names=fight(77, 1, ARCH_SMASH, TRUMP_CARD))
def before_after(job):
    moments = 240, 330, 840, 215
    old, new = job.run(options=ORIGINAL, more='-old'), job.run(more='-new')
    for i, n in enumerate(moments):
        job.compare(job.frame(old, n), 'Original', job.frame(new, n), 'Holmcross: 16:9, 4x, no strips', '01/before-after-%d' % (i + 1), best=i == 0)
    job.wipe(old, new, '01/before-after', at=3.2, takes=3)


@scene('01/shapes', 'The same moment at 4:3, 16:10, 16:9 and 21:9', 'fight', names=fight(77, 1, ARCH_SMASH, TRUMP_CARD))
def shapes(job):
    moments = 240, 840
    parts = {n: [] for n in moments}
    for words, screen in ('4:3', '320x240'), ('16:10', '384x240'), ('16:9', '428x240'), ('21:9', '2560x1080'):
        base = job.run(options=WIDE.replace('428x240', screen), more='-' + screen)
        for n in moments:
            parts[n].append((enlarged(job.frame(base, n), None, None, 4), words))
            if words == '21:9':
                job.picture(enlarged(job.frame(base, n), None, None, 9), '01/ultrawide-%d' % n, 'A battle in 21:9')
    for n in moments:
        job.picture(rows(parts[n][:2], parts[n][2:]), '01/shapes-%d' % n, best=n == 840)


@scene('01/closeup', 'The same monster at 1x (the original), 2x, 3x and 4x', 'fight', names=fight(378, 2))
def closeup(job):
    parts = []
    for n in 1, 2, 3, 4:
        base = job.run(options=WIDE.replace('resolution=4', 'resolution=%d' % n), more='-%dx' % n)
        im = enlarged(job.frame(base, 20), None, None, 12)
        parts.append((im.crop((110 * 12, 25 * 12, 190 * 12, 145 * 12)), '%d x%s' % (n, ' (original)' if n == 1 else '')))
    job.picture(rows(parts), '01/closeup', best=1)


@scene('01/sixty', 'The same battle with 30 pictures a second, as on the console, and with 60', 'fight', names=fight(77, 1, ARCH_SMASH, TRUMP_CARD))
def sixty(job):
    thirty, both = job.run(options=WIDE.replace('--sixty', ''), more='-30'), job.run(more='-60')
    halves = "[0:v]crop=iw/2,drawtext=fontfile=%s:text='30 fps':fontsize=U*3:fontcolor=white:borderw=U/3:x=U*3:y=U*3[a];" \
             "[1:v]crop=iw/2,drawtext=fontfile=%s:text='60 fps':fontsize=U*3:fontcolor=white:borderw=U/3:x=U*3:y=U*3[b];[a][b]hstack" % (FONT, FONT)
    job.cut((both, thirty), halves.replace('[0:v]', '[x]').replace('[1:v]', '[0:v]').replace('[x]', '[1:v]') + '[v]', '01/sixty', part=(0, 720))
    job.cut((thirty, both), halves + ',setpts=2*PTS,fps=60000/1001[v]', '01/sixty-slow',
            'The same at half the speed: 15 and 30 pictures a second, so the difference shows on any screen', part=(180, 540), sound=None)


def place(slot=0, to=(), closed=0, **more):
    """names for place.play: to = (map, x, z, direction), or nothing: where the save is"""
    names = dict(slot=slot, closed=closed, **more)
    return names | dict(zip(('toMap', 'toX', 'toZ', 'toDir'), to or (-1, 0, 0, 0)))


ADLEHYDE = place(0, (4, 1152, 1264, 0))
CENTOUR = place(1)                                  # of CARD2
# in by the gate, over the square, up the stairs, and to the shop; the main street of Adlehyde to a house
CENTOUR_WALK = place(1, (11, 640, 1230, 0), route='none 30 up 225 right 100 up 104 up+right 54 up 40 left 105 up 18 none 40')
ADLEHYDE_WALK = ADLEHYDE | dict(route='none 20 up 285 left 144 up 12 none 60')


@scene('01/town', 'A walk through Saint Centour: begins as the original and becomes 16:9 at four times the resolution, in step', 'town', card=CARD2, names=CENTOUR_WALK)
def town(job):
    old, new = job.run(options=ORIGINAL, more='-old'), job.run(more='-new')
    job.wipe(old, new, '01/town-before-after', at=4.2, takes=2)
    job.film(new, what='A walk through Saint Centour in 16:9, four times the resolution', master=1)
    for n in 285, 700:
        job.compare(job.frame(old, n), 'Original', job.frame(new, n), 'Holmcross: 16:9, no strips', '01/town-before-after-%d' % n)


# ===== 07: bars and weaknesses =====

SEEN = ' --enemy-hp=always --enemy-weakness=always --party-hp'


@scene('07/bars', 'Bars of the HP of both sides and the element that hits each enemy double, in a fight of two turns', 'fight', card=CARD2, options=WIDE + SEEN,
       names=fight(203, 1, (CECILIA, SKILL, 29), (3, ATTACK, 0), (RUDY, SKILL, 2), then=((JACK, SKILL, 0),), slot=12, lasting=0, hold=70, hp=(600, 0, 300)))
def bars(job):
    base = job.run()
    job.film(base, part=(80, 900), master=1)
    job.picture(job.frame(base, 60), best=1)
    job.picture(job.frame(base, 505), '07/bars-spell', 'Thunder hits the two Sirens it is marked on double')


@scene('07/analyze', '"After Analyze": bars and weaknesses come once the spell has told of them', 'fight', card=CARD2,
       options=WIDE + ' --enemy-hp=analyzed --enemy-weakness=analyzed',
       names=fight(203, 2, (CECILIA, SKILL, 20), slot=12, hold=80, lasting=0))
def analyze(job):
    base = job.run()
    job.film(base)
    job.compare(job.frame(base, 60), 'Before Analyze', job.frame(base, 640), 'After Analyze', '07/analyze-before-after', best=1)


# ===== 02: nearer and farther =====

ON = dict(battle='quick', enemyhp='always', partyhp='on', enemyweakness='always', idleinmenus='on', itemfix='on', forward='3', largemap='on', mapchests='hidden', mapshops='all',
          mapcount='on')


def in_file(job, **more):
    """WIDE as a player has it, in a file of the settings: of an option of the command line the menu says that it is one"""
    folder = WORK / (job.title() + '-settings')         # with a mods.txt of its own
    shutil.rmtree(folder, ignore_errors=True)
    folder.mkdir(parents=True)
    (folder / 'settings.txt').write_text(''.join('%s = %s\n' % pair for pair in dict(aspect='screen', resolution='4', strips='filled', sixty='on', **more).items()))
    return '--screen=428x240 --settings=%s' % (folder / 'settings.txt')


KNOWN = 0x4FF000                                    # the spell Teleport knows eight of the towns
WORLD = dict(slot=0, known=KNOWN)
# from the plain between the mountains to Adlehyde, and the last part of it
WORLD_WALK = dict(WORLD, toX=1415, toZ=900, large=0, route='none 20 down 190 down+right 110 right 150 down 25 none 40')
WORLD_MAP = dict(WORLD, toX=1492, toZ=1164, large=1, route='none 30 right 148 down 22 none 40')
ZOOMS = ('1/2', '1/2x'), ('original', 'Original'), ('2', '2x')


def zoomed(job, option, name, what, moment):
    bases = [job.run(options='%s --%s-zoom=%s' % (WIDE, option, zoom), more='-%s' % zoom.replace('/', '-')) for zoom, _ in ZOOMS]
    far, plain, near = bases
    job.turns((plain, far, plain, near), ('Original', '1/2x', 'Original', '2x'), 2.0, name, what)
    for base, (_, words) in zip(bases, ZOOMS):
        job.picture(job.frame(base, moment), '%s-%s' % (name, words.split()[0].lower().replace('/', '-')), '%s: %s' % (what, words))
    job.picture(rows([(enlarged(job.frame(base, moment), None, None, 4), words) for base, (_, words) in zip(bases, ZOOMS)]), name + '-all', what, best=1)


@scene('02/town', 'A town from farther off and from nearer', 'town', names=ADLEHYDE_WALK)
def zoom_town(job):
    zoomed(job, 'field', '02/town', 'Adlehyde from farther off and from nearer, on the same walk', 400)


@scene('02/world', 'The world map from farther off and from nearer', 'world', names=WORLD_WALK)
def zoom_world(job):
    zoomed(job, 'world', '02/world', 'The world map from farther off and from nearer, on the same walk', 470)


@scene('02/menu', 'The zoom of towns chosen in the menu while one plays', 'zoom_menu', card=CARD2, names=CENTOUR)
def zoom_menu(job):
    base = job.run(options=in_file(job))
    job.film(base, master=1)
    job.picture(job.frame(base, 215), what='"Location zoom" in the settings')


# ===== 03: the settings =====

@scene('03/settings', 'All of the settings over the game, part by part (F1, or both sticks pressed)', 'settings', card=CARD2, names=CENTOUR)
def settings(job):
    base = job.run(options=in_file(job, **ON))
    job.film(base)
    for n, name in (215, 'screen'), (450, 'maps'), (550, 'battle'):
        job.picture(job.frame(base, n), '03/settings-' + name, best=name == 'battle')


@scene('03/options', 'The settings inside the game\'s own Options window: a page behind each of its entries', 'options', card=CARD2, names=CENTOUR)
def options(job):
    base = job.run(options=in_file(job, **ON))
    job.film(base, part=[(60, 250), (480, 1380)])
    for n, name in (490, 'window'), (610, 'screen'), (900, 'map'), (1210, 'battle'):
        job.picture(job.frame(base, n), '03/options-' + name, best=name == 'window')


# ===== 04: save states =====

STATES, QUICK = WORK / 'states', WORK / 'quick-states'


def keep(job, *places):
    """a folder with a save state of each of these places, the last one on top"""
    shutil.rmtree(STATES, ignore_errors=True)
    for i, (card, encounter, backdrop, names) in enumerate(places):
        job.run('keep', WIDE + ' --states=%s' % STATES, more='-keep%d' % i, films=(), card=card, **dict(names, encounter=encounter, backdrop=backdrop))


@scene('04/states', 'Save states from the main menu: square, a list with pictures, and one in the middle of a battle is taken up', 'states', card=CARD2, names=CENTOUR | dict(which=1),
       options=WIDE + ' --states=%s' % STATES)
def states(job):
    keep(job, (CARD1, -1, 0, place(0)), (CARD1, -1, 0, place(9)), (CARD1, -1, 0, place(14)), (CARD2, -1, 0, place(9)), (CARD2, 203, 1, place(12)))
    base = job.run()
    job.film(base, part=(0, 640))
    job.picture(job.frame(base, 90), '04/main-menu', 'The main menu says which button opens them')
    job.picture(job.frame(base, 200), what='The list, each with its picture, who is in the party and when it was', best=1)
    job.picture(job.frame(base, 290), '04/load', 'One of them chosen: load, overwrite, delete')


@scene('04/quick', 'Quick save with the left stick pressed, and quick load with it held', 'quicksave', card=CARD2, names=CENTOUR | dict(route='down 28 left 110'),
       options=WIDE + ' --states=%s' % QUICK)
def quick_save(job):
    shutil.rmtree(QUICK, ignore_errors=True)
    base = job.run()
    job.film(base)
    job.picture(job.frame(base, 70), what='Quick save: a word in the corner, and the game goes on')


# ===== 05: speed =====

@scene('05/town', 'Fast forward: three times as fast for a part of the way, while the music keeps its pace', 'forward', options=WIDE + ' --fast-forward=3',
       names=ADLEHYDE | dict(route='none 20 up 110 up+r3 4 up 84 left 336 up 80 up+r3 4 up 44'))
def forward(job):
    base = job.run()
    job.film(base, master=1)
    job.picture(job.frame(base, 215), what='Fast forward in a town: the sign in the corner')


@scene('05/battle', 'A battle at four times its speed; menu and music keep their pace', 'fight', options=WIDE + ' --battle-speed=4', names=fight(77, 1, ARCH_SMASH, TRUMP_CARD))
def battle_speed(job):
    fast, usual = job.run(), job.run(options=WIDE, more='-usual')
    job.film(fast, master=1)
    job.halves((usual, fast), ('1x', '4x'), '05/battle-beside', length=960)
    job.compare(job.frame(usual, 330), '1x', job.frame(fast, 330), '4x', '05/battle-same-moment', 'Five and a half seconds after the same start', best=1)


# ===== 08: maps =====

# the films show what the port does by itself: only where one has been. WHOLE is for the pictures of all rooms
MAPS = ' --small-map=upperright --large-map=on --map-rooms=seen --map-chests=hidden --map-people --map-shops=all --map-count'
WHOLE = MAPS.replace('rooms=seen', 'rooms=whole')


def pictures_of_maps(job, base, whole):
    job.film(base, master=1)
    job.picture(job.frame(base, 120), job.name + '-small', 'The small map in the corner')
    job.picture(job.frame(base, 265), job.name + '-large', 'The large map of where one is', best=1)
    job.picture(job.frame(whole, 390), job.name + '-all', 'All rooms of the place and how they hang together')


@scene('08/town', 'The small map of a town, the large one, and all of its houses', 'maps', options=WIDE + MAPS, names=ADLEHYDE | dict(route='up 110'))
def map_town(job):
    pictures_of_maps(job, job.run(), job.run(options=WIDE + WHOLE, more='-whole'))
    small = job.run(options=WIDE + ' --small-map=upperright --map-rooms=seen --map-people --map-shops=all --map-look=flat', more='-flat')
    job.picture(job.frame(small, 120), '08/town-small-flat', 'The small map drawn flat')


@scene('08/dungeon', 'A dungeon: the small map, the room, all rooms with their chests', 'maps', options=WIDE + MAPS, names=place(0, (37, 256, 496, 0), 1, route='up 110'))
def map_dungeon(job):
    explored, whole = job.run(), job.run(options=WIDE + WHOLE, more='-whole')
    pictures_of_maps(job, explored, whole)
    job.picture(job.frame(whole, 570), '08/dungeon-room', 'Another room, looked at from all rooms: two chests')
    job.compare(job.frame(explored, 390), 'Explored areas', job.frame(whole, 390), 'Whole map', '08/dungeon-explored-whole', 'All rooms: only those one has been in, or everything')


# ===== 09: the world's map =====

@scene('09/world', 'The Magic Map made larger: shops of each town, what is left to find, nearer and farther', 'world', options=WIDE + MAPS, names=WORLD_MAP)
def world_map(job):
    whole, explored = job.run(), job.run(options=WIDE + MAPS + ' --world-on-map=explored', more='-explored')
    job.film(whole, master=1)
    job.picture(job.frame(whole, 310), what='The world with its places and the shops of each town', best=1)
    job.picture(job.frame(whole, 430), '09/legend', 'The legend, and at each place what is found and how much there is', spoiler='Names three places of late in the game in its last line')
    job.picture(job.frame(whole, 540), '09/near', 'Nearer')
    job.compare(job.frame(explored, 310), 'Explored areas', job.frame(whole, 310), 'Whole map', '09/explored-whole', 'Only the land that one has seen, or all of it')


# ===== 10: into a battle, and idle =====

@scene('10/into', 'The way into a battle: the original, and the fast one', 'into', card=CARD2, names=CENTOUR | dict(encounter=77, backdrop=1, wipe=0, hold=190, seed=7))
def into(job):
    old, new = job.run(more='-old'), job.run(options=WIDE + ' --quick-battle', more='-new')
    job.film(old, '10/into-original', 'The original\'s way into a battle, until its menu is open')
    job.film(new, '10/into-fast', 'The fast way: the field fades into the battle', master=1)
    job.picture(job.frame(new, 58), '10/into-fast', 'Not a second after the walk in the town: everybody stands ready')
    job.compare(job.frame(old, 150), 'Original', job.frame(new, 150), 'Fast', '10/into-same-moment', 'The same moment after the same walk in the town', best=1)
    job.halves((old, new), ('Original', 'Fast'), '10/into-beside', length=480)


@scene('10/idle', 'The menu of a battle stays open: they stand frozen in the original, and go on breathing with "Idle in menus"', 'idle', options=WIDE + SEEN,
       names=dict(slot=0, encounter=77, backdrop=1, seed=7, hold=480))
def idle(job):
    still, moving = job.run(more='-still'), job.run(options=WIDE + SEEN + ' --idle-in-menus', more='-moving')
    job.film(moving)
    job.halves((still, moving), ('Original', 'Idle in menus'), '10/idle-beside', length=480)
    job.picture(job.frame(moving, 200), what='An open menu, while everybody goes on breathing (a still cannot show it)')


# ===== 06: two screens =====

BOTH = WIDE + ' --second=1240x1080 --second-screen --large-map=on --map-rooms=seen --map-chests=hidden --map-people --map-shops=all --map-count' \
       ' --battery=76 --states=%s' % (WORK / 'two-states')


def on_two(job, base, *moments):
    """(picture, name, what it shows): both screens, tightly round them, and each alone"""
    for i, (n, name, what) in enumerate(moments):
        above, below = job.frame(base, n), job.frame(Path('%s-lower' % base), n)
        job.picture(both(above, below), name, what, best=i == 0)
        job.picture(both(above, below, wide=False), name + '-upright', what)
        job.picture(above, name + '-a', what + ': the upper screen', half=1)
        job.picture(enlarged(below, None, None, 9), name + '-b', what + ': the lower screen', half=1)


@scene('06/town', 'A handheld with two screens (AYN Thor): the game above, the map of the town below, on a walk', 'town', card=CARD2, options=BOTH, names=CENTOUR_WALK)
def two_town(job):
    base = job.run()
    job.both(base, master=1)
    on_two(job, base, (285, '06/town', 'A town above, its map below'))


@scene('06/world', 'The world above, its map below', 'town', options=BOTH, names=WORLD_WALK)
def two_world(job):
    base = job.run('world')
    job.both(base)
    on_two(job, base, (330, '06/world', 'The world above, its map below'))


@scene('06/battle', 'A battle with a finger on the lower screen: the ring, a target, a list of spells that is drawn along, and the speed; the light spot is where the finger is', 'second_battle',
       options=BOTH + ' --idle-in-menus', names=dict(slot=0, encounter=77, backdrop=1, seed=7))
def two_battle(job):
    base = job.run()
    job.both(base, master=1)
    on_two(job, base, (640, '06/list', 'Spells, large enough for a finger'), (20, '06/battle', 'The menu of a battle on the lower screen'), (680, '06/target', 'Who is it for: a tap on a card'),
           (1040, '06/action', 'Everybody acts'))


@scene('06/phone', 'A phone without a controller, 20:9: buttons on the screen')
def phone(job):
    import touch
    import make
    if make.LOOK:
        return
    touch.OUT.mkdir(parents=True, exist_ok=True)
    touch.deck.build_shim()
    for name, what, card, names, aspect, finger in (
            ('field', 'over a picture as wide as the screen, with a thumb on the directions', CARD2, CENTOUR | dict(fights=0), 'screen', 1),
            ('battle', 'beside the picture of a battle in the original\'s shape', BEST, place() | dict(fights=1, encounter=77, backdrop=1, seed=7), '4:3', 0)):
        file = touch.OUT / ('media-%s.mcd' % name)
        shutil.copy(make.CARDS / (card + '.mcd'), file)
        game = touch.Phone('media-' + name, '--touch=always', '--aspect=' + aspect, '--resolution=4', '--fill-strips', '--sixty', *SEEN.split(), card=file,
                           play=','.join(['port/media/phone.play', *('%s=%s' % pair for pair in names.items())]))
        try:
            game.wait('it stands', limit=90)
            if finger:
                x, y = game.places()['pad']
                game.finger('down', x + 70, y)
                time.sleep(0.4)
            job.picture(Image.open(game.shot('media-' + name)).convert('RGB'), '06/phone-' + name, 'A phone without a controller, 20:9: buttons on the screen, ' + what)
            game.end()
        finally:
            game.stop()


# ===== 11: achievements =====

class Achievements:
    """the pretend server of the tests, with achievements that are made up here, on numbers that the plays set"""

    LIST = [(101, 10, 'Pocket money', 'Carry 1000 Gella.', 1000), (102, 25, 'With both hands', 'Win a fight in which nobody defends.', 2000),
            (103, 5, 'Early bird', 'See the sun rise over a village.', 10), (104, 10, 'Good neighbour', 'Talk to everybody in a town.', 11),
            (105, 25, 'Not a scratch', 'Come out of ten fights in a row without losing HP.', 12), (106, 50, 'Cartographer', 'See every room of a dungeon.', 13),
            (107, 5, 'Berry good', 'Eat a berry that was not needed.', 14), (108, 10, 'Window shopper', 'Look at everything a shop has, and buy nothing.', 15)]

    def __enter__(self):
        import os
        import achieve_server
        achieve_server.ACHIEVEMENTS[:] = [(number, points, name, what, '0xX%x=%d' % (achieve_server.GELLA, gella)) for number, points, name, what, gella in self.LIST]
        self.server = achieve_server.Server()
        self.server.unlocked = {103: 1796000000, 104: 1796500000, 107: 1797000000}
        folder = WORK / 'achievements'
        shutil.rmtree(folder, ignore_errors=True)
        folder.mkdir(parents=True)
        (folder / 'achievements.txt').write_text('name %s\nkey %s\n' % (achieve_server.NAME, achieve_server.TOKEN))
        self.options = ' --achievements --achievements-server=%s --settings=%s' % (self.server.url, folder / 'settings.txt')
        self.env = {'PATH': os.path.abspath('port/tests/achieve') + ':' + os.environ['PATH'], 'CURL_NOTES': str(folder.resolve() / 'notes')}
        return self

    def __exit__(self, *_):
        self.server.close()


@scene('11/earned', 'An achievement is earned, and the list of them (a pretend server, invented names)', 'earn', card=CARD2, names=dict(slot=1))
def earned(job):
    with Achievements() as server:
        base = job.run(options=WIDE + server.options, env=server.env)
        job.film(base, part=(300, 2000))
        job.picture(job.frame(base, 560), '11/earned')
        job.picture(job.frame(base, 860), '11/list', 'The list: earned in yellow, the others in white')


@scene('11/battle', 'An achievement in a battle (a pretend server, invented names)', 'earn_battle',
       names=dict(slot=0, encounter=77, backdrop=1, seed=7, who=0, kind=3, act=7, group=-2, force=0))
def earned_battle(job):
    with Achievements() as server:
        base = job.run(options=WIDE + server.options, env=server.env)
        job.film(base, part=(0, 1000), master=1)
        job.picture(job.frame(base, 660), best=1)


# ===== 12: the trick =====

@scene('12/trick', 'The original: two of an item are used, their place is swapped, and there are 255', 'trick', names=dict(slot=0))
def trick(job):
    old, new = job.run(), job.run(options=WIDE + ' --item-fix', more='-fixed')
    part = [(90, 1035), (2690, 2910)]
    job.film(old, part=part)
    job.film(new, '12/fixed', 'The same with the fix: the item that was used is counted, and the other stays 1', part=part)
    job.compare(job.frame(old, 2800), 'Original', job.frame(new, 2800), '255 item fix', '12/before-after', 'The list in the turn after', best=1)


# ===== 13: mods =====

MODS = WORK / 'mods'


def mods_folder(folder, *names):
    shutil.rmtree(MODS / folder, ignore_errors=True)
    for name in names:
        shutil.copytree(Path('port/mods') / name, MODS / folder / name)
    return ' --mods=%s' % (MODS / folder)


@scene('13/page', 'The page "Mods", and what a mod lets the player choose', 'mods', card=CARD2, names=dict(slot=1))
def mods(job):
    base = job.run(options=in_file(job) + mods_folder('page', 'example-choices', 'translation-fixed'))
    job.film(base)
    job.picture(job.frame(base, 445), what='The page "Mods"')
    job.picture(job.frame(base, 620), '13/choices', 'What a mod lets the player choose', best=1)
    job.picture(job.frame(base, 800), '13/translation', 'The two names of "Translation fixed", each to be switched off')


@scene('13/words', '"Holmcross" becomes "Homunculus": the mod "Translation fixed"', 'words', names=place(0, (16, 312, 656, 0), text=0x50460),
       spoiler='A scientist says one sentence about an old project; not who it is about')
def words(job):
    plain = job.run(more='-plain')
    fixed = job.run(options=WIDE + mods_folder('words', 'translation-fixed') + ' --mod=translation-fixed')
    job.film(fixed)
    job.compare(job.frame(plain, 460), 'Original', job.frame(fixed, 460), 'The mod "Translation fixed"', '13/words-before-after', best=1)


MUSIC = Path('build/port/media-mods/wa2.zip')     # with the player's own disc of that game in it; without it, these two are left out


@scene('13/music-page', 'What the mod "Music of Wild Arms 2" lets the player choose (the sound is the game\'s own)', 'music', card=CARD2, names=dict(slot=1))
def music_page(job):
    if MUSIC.exists():
        base = job.run(options=in_file(job) + ' --mods=%s' % MUSIC.parent)
        job.film(base)
        job.picture(job.frame(base, 640))


@scene('13/music', 'The same battle with the music of Wild Arms 2: another game\'s music, so not to be published', 'fight', private=1,
       names=fight(77, 1, ARCH_SMASH, TRUMP_CARD))
def music(job):
    if MUSIC.exists():
        job.film(job.run(options=WIDE + ' --mods=%s --mod=%s' % (MUSIC.parent, MUSIC.name)))


# ===== 14: controls =====

SETS = ('playstation', 'PlayStation'), ('ps5', 'PlayStation 5'), ('xbox', 'Xbox'), ('deck', 'Steam Deck'), ('nintendo', 'Nintendo'), ('keyboard', 'Keyboard')


@scene('14/controller', '"Controller Config." with the symbols of six controllers', 'controller', card=CARD2, names=dict(slot=1))
def controller(job):
    bases = [job.run(options=WIDE + ' --large-map=on --buttons=' + name, more='-' + name) for name, _ in SETS]
    job.turns(bases, [words for _, words in SETS], 1.8, '14/controller')
    job.picture(rows(*[[(enlarged(job.frame(b, 60), None, None, 4), words) for b, (_, words) in zip(bases[i:i + 3], SETS[i:])] for i in (0, 3)]), best=1)


@scene('14/rebind', '"Controller Config.": a button for the map, and one for a quick save', 'rebind', card=CARD2, names=dict(slot=1))
def rebind(job):
    base = job.run(options=in_file(job, largemap='on') + ' --buttons=xbox')
    job.film(base)
    job.picture(job.frame(base, 260), what='A button is being given: "Press.."')


# ===== 00: the top, and plain play =====

@scene('00/title', 'The title', 'title', options=WIDE + ' --intro')
def title(job):
    job.film(job.run(), master=1)


@scene('00/summoning', 'Cecilia summons Moa Gault', 'fight', names=fight(77, 1, FIRE))
def summoning(job):
    base = job.run()
    job.film(base, master=1)
    for n in 300, 390, 450:
        job.picture(job.frame(base, n), '00/summoning-%d' % n)


@scene('00/flying', 'Over the world', 'fly', card=CARD4, names=dict(slot=6, kind=1), spoiler='A vehicle of late in the game')
def flying(job):
    base = job.run()
    job.film(base, master=1)


@scene('00/heroes', 'For the top of the page: 16:9, and 21:9 as a banner')
def heroes(job):
    for name, what, moment, script, options, card, names in (
            ('world', 'The world map, seen from farther off', 330, 'world', ' --world-zoom=1/2', BEST, WORLD_WALK),
            ('battle', 'A battle', 240, 'fight', '', BEST, fight(77, 1, ARCH_SMASH, TRUMP_CARD)),
            ('summoning', 'Moa Gault, the Guardian of fire', 450, 'fight', '', BEST, fight(77, 1, FIRE)),
            ('town', 'Saint Centour, seen from a little farther off', 285, 'town', ' --field-zoom=2/3', CARD2, CENTOUR_WALK)):
        for shape, screen in ('', '428x240'), ('-banner', '2560x1080'):
            base = job.run(script, WIDE.replace('428x240', screen) + options, more='-%s%s' % (name, shape), card=card, **names)
            job.picture(enlarged(job.frame(base, moment), None if shape else 3840, None if shape else 2160), '00/hero-%s%s' % (name, shape), what, best=name != 'summoning')


@scene('00/reel', 'The game with the options on, in half a minute; the music is that of the world map')
def reel(job):
    pieces = []
    for name, script, options, card, names, *parts in (
            ('title', 'title', ' --intro', BEST, {}, (60, 180)),
            ('walk', 'town', ' --field-zoom=2/3', CARD2, CENTOUR_WALK, (230, 380)),
            ('world', 'world', MAPS.replace('--small-map=upperright', '') + ' --world-zoom=2/3', BEST, WORLD_MAP, (40, 180), (280, 370)),
            ('into', 'into', ' --quick-battle' + SEEN, CARD2, CENTOUR | dict(encounter=77, backdrop=1, wipe=0, hold=60, seed=7), (10, 120)),
            ('bars', 'fight', SEEN, CARD2, fight(203, 1, (CECILIA, SKILL, 29), slot=12, lasting=0, hold=70), (430, 610)),
            ('smash', 'fight', '', BEST, fight(77, 1, ARCH_SMASH, TRUMP_CARD), (215, 360), (720, 860)),
            ('dungeon', 'maps', MAPS, BEST, place(0, (37, 256, 496, 0), 1, route='up 110'), (50, 150), (210, 280), (330, 390)),
            ('fire', 'fight', '', BEST, fight(77, 1, FIRE), (290, 500))):
        pieces += job.pieces(job.run(script, WIDE + options, more='-' + name, card=card, **names), *parts)
    job.join(pieces, job.run('stand', WIDE, more='-sound', **dict(WORLD, toX=1492, toZ=1164, hold=1900)), '00/reel', best=1, master=1)
