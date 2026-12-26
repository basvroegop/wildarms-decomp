Holmcross, a native port of Wild Arms (USA, SCUS-94608) for Linux: test version, the whole game from the logos on

1. Copy your own disc image "Wild Arms (USA).bin" (637163856 bytes) into this folder.
   Holmcross Setup has seen to that already: the game knows from it where the image is.
2. Start "Holmcross": it is the program itself and starts full screen.
3. To have it in Steam: run add-to-steam.sh once (in the file manager: double-click, Execute). Or right-click the
   file "Holmcross" and choose "Add to Steam".

When Holmcross Setup has made this folder: start Setup again for a newer version, to repair the game or to remove it.

A newer version of the archive: unpack it over this folder. The disc image can stay, and your saves are somewhere else:
~/.local/share/wildarms/card1.mcd and card2.mcd, the 128 KB format that most emulators use. A file that is no such
card is left alone, and the game says so when it starts.

Controller: A = cross (yes, dash), B = circle (no), X = square (tool), Y = triangle (menu), Start = characters and
tools; left stick or direction pad. While a controller is connected the keyboard does not play (Settings can change that).
Keyboard: arrows; Z or Enter = cross, X or Escape = circle, A = square, S = triangle, Q W 1 2 = L1 R1 L2 R2,
Space = Start, Backspace = Select. F11 = full screen, F10 = enlarge by whole numbers.
Settings: press both sticks (L3 + R3) or F1 at any moment, or open Options in the game's own menu, where they are
behind Screen, Sound, Controller, Map and Settings: full screen, picture size, picture shape, black strips,
how near the view is, resolution, smooth movement, dithering, battles at 60, volume, button symbols, the keyboard, the
maps, the way into a battle, the speed of battles, the 255 item fix, fast forward, the start (with or without the film).
On the title and where you choose a save, Triangle (Y) opens them too.
"Quit game" at the end of them ends the program: press it twice. What you have not saved is lost.
They are kept in ~/.local/share/wildarms/settings.txt; delete that file to have everything as it came. The menu does not
open over a film or while a save is read or written.
Save states: the second line of that menu, and an icon in the game's own menu. On the title and where you choose a save
Square (X; keyboard: A) opens them at once. "Save new state"
saves the game as it is at that moment, in a battle too. To load one, press A (cross) on it in the list and choose "Load";
"Overwrite" and "Delete" are there as well. Your saves on the memory card are not touched by them, and your settings stay
as they are. They lie in the folder "states" beside the saves, 2 MB each, and stay good when you unpack a newer version.
Not while a film runs or on the screens where you save and load.
Quick save: press the left stick (L3; keyboard: F5), and the game is saved without a menu. Quick load: hold the left stick
until the bar in the corner is full (keyboard: F9), and it goes on from there. There is one quick save, the first in the list;
a new one takes its place without a question. Other buttons, also one for each: Options, Controller, "Controller Config.".
Aspect ratio: 4:3 is the original's. 16:10, 16:9 and "Screen Size" (up to 21:9) show more at the sides of battles,
the world map and every place that is wide enough. Small rooms, films and the title have nothing there and keep black
sides. The game itself goes on exactly as in 4:3, so somebody far at the side may stand still until you come nearer.
In battles and in the menu the windows stand at the sides of the wider picture.
Black strips: the original keeps a narrow black strip above and below its picture. "Filled" draws maps and battles up to the
edge there. Films, the title and the choice of a save have nothing there and stay as they are.
Location zoom, World map zoom: towns and dungeons, and the world, from farther off (1/2 x, 2/3 x) or nearer (4/3 x to 2 x). A
room that is too small for a farther view keeps the original's, and so do scenes in which the game moves the view. The game
itself goes on exactly as before. So that all dots stay the same size, 2/3 x and 4/3 x are drawn at 3 x, 1/2 x and 3/2 x
at 2 x or 4 x, whatever the resolution is set to.
Resolution: 1 x is the original's picture. 2 x to 4 x draw battles and the view from the air with sharper edges; maps,
people and letters stay as they are. Smooth movement keeps slowly moving models from trembling, from 2 x on. On a machine
that is too slow the resolution goes down a step by itself; the game keeps its speed.
60 fps: battles have 30 pictures a second, as in the original. "On" shows one more between every two of them, so
everything moves more smoothly; the speed stays the same. A machine that has no time for them shows 30 as before.
Button symbols: the game shows buttons in "Controller Config." and on the title. They can be those of PlayStation (also 5), Xbox,
Steam Deck or Nintendo, the keys of the keyboard, or, with "Automatic", those of the controller you use.
Nintendo controllers go by their letters: A, on the right, is cross (yes), B, below, is circle (no), X is square and Y is
triangle. All others go by the places. When Steam stands in between (Steam Input) the game cannot see that it is a
Nintendo controller: then B, below, says yes; "Nintendo", chosen by hand, shows it so.
Battle transition: "Fast" lets the field fade over into the battle, where everybody stands ready: without the picture that
  breaks up, and without the scene at the start of a battle. Battles that belong to the story fade to black and keep that scene.
Enemy HP bars: a small bar over each enemy in a battle shows how much HP it has left, always or, with "After Analyze", only
for the kinds of enemy on which you have cast that spell. It tells nothing about bosses, so they have a bar with "Always" only.
Party HP bars: the same bar over Rudy, Jack and Cecilia. Who has fallen has none until revived.
Enemy weakness: a small mark at each enemy shows the element that hits it double: mountain earth, drop water, flame fire,
curling lines wind, zigzag thunder, star holy, crescent evil. An enemy without a mark has no weakness. The choices are those
of the bars; with "After Analyze" no mark can also mean that you have not cast the spell on that kind yet, or a boss.
Idle in menus: in the original everybody in a battle freezes while its menu is open. With "On" those who stand and wait
keep moving. Nothing else changes: who sleeps or has fallen lies still.
Battle Speed: battles go 2, 3 or 4 times as fast; their menus and messages keep their pace, and so does the music. In a battle
the right stick pressed (R3; keyboard: Tab) changes it, for the next battles too. The upper right corner shows it. Another
button: Options, Controller, "Controller Config.", "Speed".
255 item fix: swapping items while a battle's commands are given can turn one item into 255, as in the original. "On"
takes that out.
Fast forward: off until you choose 2, 3 or 4 x in Settings. Then the right stick pressed (R3; keyboard: Tab) switches
it on and off, and the game runs that much faster while the music plays on as it was. In a battle it rests, and the same
button changes the speed of battles. Other buttons for both: Options, Controller, "Controller Config.", "Speed". Every
button of your controller will do. R2, for one, then no longer turns a page down in lists. Two small triangles in a corner show
it. Films and the title keep their speed. The time played in your saves counts along: ten minutes at 3 x are half an hour.
Maps: off until you switch them on in Settings, "Map". That page has two parts, for the place you are in and for the world.
Location Map. "Minimap" puts a map into a corner while you walk about. "Map style": the game's own picture made small, or a
silhouette of the ground you can walk on; that one can lack ground that you have not stood on yet. The maps show what you
have seen; "Minimap locations" can show the entire map from the start instead, what is new to you see-through. They can
also mark chests (pink: closed, grey: open or empty), people (green) and your last steps (dots), each if you want. "Chests on
maps" can mark hidden items as well, in pots, crates and on shelves (blue), and the places where Jack can learn a Fast
Draw (a blue cross). "Chest counter" shows how many of the place's chests are open, "Chest contents" writes on the large
map what is in each: that one gives secrets away. In dark rooms, where a candle shows only what is around you, there are
no maps; "Maps in the dark" brings them there too.
"Shops and inns" puts symbols on both maps, on the door and on the person inside: a bed for an inn, a flask for items, a
sword for weapons and armour, a star for the Magic Guild, a hammer for the ARM smith, bullets for whoever reloads your
ARMs (often somebody in the inn), a cross for a healer, a disk for a place to save. The large map's legend says what each
means, and on the world map they are under the names of the towns. "Visited" shows those you have seen, "all" every one.
World Map. "Better World Map" gives you a large map, with Select (keyboard: Backspace); the direction pad moves it, Select
or B closes it. Cross (A) opens and closes the legend: what each sign on the map means. In a room it shows that one;
Triangle (Y) shows all rooms of the place with the ways between them: go from one to the next, Triangle (Y) shows it close
up, B goes back, L1 and R1 zoom. On the world map it shows the world if you have the Magic Map, in place of the game's
own: L1 and R1 make it larger and smaller, Triangle (Y) brings it back to you, yellow places are those you know. "Early
World Map" shows it before you have found the Magic Map; you do not get the item by that. "Locations on map" can hide the
land where you have not been. With chests marked and "Items on world map" on, the legend there comes with how many of the
chests of each place you have, beside its name, green when that is all of them. Other
buttons for the large map are in Options, Controller, "Controller Config.", as for fast forward. Without a large map
that button hides the small one and brings it back.
What you have seen is kept when you save: in card1.mcd.maps beside your card. It is a file of this port only. Your saves
do not need it: without it the maps begin empty again. To take the maps along, copy both files.
Achievements: off until you switch them on, at "RetroAchievements" in the Settings. The list is an icon in the game's
own menu. With an account at retroachievements.org what you do in the game counts there, in their casual mode. "Log in"
asks for your name and password there: type them on a keyboard or choose the letters with the direction pad. Your
password is not kept; what is kept instead is a key of theirs, in achievements.txt beside the settings: do not show that file to anybody. "Log
out" removes it. Without a connection the game plays as ever; what you earn meanwhile is sent later, but only if you do
not close the game before. With the option off the game never uses the network. Something wrong with an achievement?
Tell the maker of this port, not them.
The connection is made by the program "curl", which SteamOS and most systems have.
Mods: changes of the game that others have made, such as other words or other music. A mod is one file, a .zip or a patch (.ppf, .ips,
.xdelta), or a folder. Put it into ~/.local/share/wildarms/mods, as it is. It is on from the
next start, and the game says so. Settings, "Mods" has them all: there you switch them on and off, and choose what a mod lets you
choose: a page of its own for each. Music and words change at once, the rest when the game begins anew, which the page can do.
Your disc image is not changed. A mod has to be made for the US disc (SCUS-94608), and one with new program code cannot work here: the
page says so. Of two that change the same, the one further down wins. Saves on the memory card know nothing of mods; a save state
says when it was made with others.
To make one yourself you need no more than a text editor: modding/MODDING.txt in the game's folder shows how, step by step.
The folder mods in there has four to try. "Music of Wild Arms 2" is one of them: copy its folder wild-arms-2-music into your
folder of mods, and put the image of your own disc of that game (the first one, American, .bin) into it, or pack both as a .zip.
Its music plays in this game then, and you choose where.
Start skips the film and the demonstration. On the title it goes on to the game: the first press completes PUSH START
BUTTON, the second one goes on. Start, Select, L1, L2, R1 and R2 together for half a second lead from the game back to
the title. To go straight to your saves: Settings, "Boot", or "./Holmcross --skip-intro" in a terminal.

On a Steam Deck: start it from Steam; on the desktop itself, Steam's own layout turns the buttons into keys. The game
makes 60 pictures a second: set the screen to 60 Hz (button "...", Performance, Refresh Rate or Frame Limit). At 90 Hz
walking looks less even, at 40 Hz every third picture is left out. Resolution: 3 x is a good choice for the Deck's own
screen; 4 x is playable too, but shows little more there and asks more of the processor. Aspect ratio: 16:10
fills the Deck's own screen; "Screen Size" fills that one and any other you connect, up to 21:9.

When something goes wrong: ~/.local/share/wildarms/log.txt, and log-previous.txt of the time before. When it does not
start at all: "./Holmcross --check" in a terminal says what is missing. It needs the 32-bit libraries that Steam needs.

Built from your own disc's data and for your own use: do not pass this folder on.
