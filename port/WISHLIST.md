# Wish list: improvements for after the port is stable

Things the original does not have, for when steps 4 to 7 of `README.md` are done. Rules for all of them:
- each is an option, and off by default: without options the port plays as the original does;
- nothing here changes `src/` outside `#ifdef PORT`.

The table is in the order of building (user, 2026-12-23): the settings menu, then resolution and aspect ratio, then the rest.

| wish | asked by | state |
|---|---|---|
| Settings menu in the game | user, 2026-12-23 | **done** (2026-12-23): F1, both sticks, or Options |
| Resolution | user, 2026-12-23 | **done** (2026-12-23): 2, 3 or 4 times the dots, in the settings menu |
| Aspect ratio (widescreen) | user, 2026-12-23 | **done** (2026-12-23): 16:10, 16:9 or as the screen, in the settings menu; small rooms, films and the title keep black sides |
| Button symbols: PlayStation, ABXY, Nintendo, ... | user, 2026-12-23 | **done** (2026-12-24): also the Steam Deck's, the keyboard's and "Automatic", in the settings menu; Nintendo's own controllers go by their letters; not tried with real controllers yet |
| Quick battle transition | user, 2026-12-23 | **done** (2026-12-24): the field fades over into the battle in 8 frames; in the settings menu |
| Fast forward, with the music at its normal speed | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first; on the right stick pressed (user, 2026-12-24; at first on R2) |
| Fix for the "255 item trick", on or off | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first |
| Minimap, and a large dungeon map on Select | user, 2026-12-23 | **done** (2026-12-24): both in the settings menu, off at first, with three looks to choose from |
| Chests, people and a trail on the maps | user, 2026-12-24 | **done** (2026-12-24): three lines in the settings menu, off at first |
| Dual screen | user, 2026-12-23 | only once there is an Android port |

## Settings menu in the game

Done. One place in the game itself for the port's settings, now with what the port could do already: full screen, picture size,
dithering, volume, the start, the keyboard. What it does and how an option is added: `README.md`, "The settings menu".

Every other wish of this list puts its options there: a variable where the work is done and an entry in the table of
`port/sys/settings.c`, with the part it belongs to (below, "The settings in their places"). What the table cannot do yet, because
nothing needed it: an option that only shows with another one's value.

## Resolution and aspect ratio

- Resolution: done. Polygons get sharp edges, the field's flat pictures stay as they are. How, and what a wider picture can build on:
  `README.md`, "A higher resolution".
- Aspect ratio: done. Battles, the world map and every room that is wide enough show more at the sides; what cannot is in the middle
  with black beside it. What each part does and why: `README.md`, "A wider picture".
- What could still be done there: people at the sides who move although the original lets them wait (only if it can be shown that nothing else
  in the game changes with it); the snow and sparks of single maps over the whole width.

## Button symbols

Done. The game shows buttons in two places, "Controller Config." and the title; its texts name none. How it works and which letter
stands where: `README.md`, "Button symbols".

- Decided (user, 2026-12-24) and done: on Nintendo's own controllers A, on the right, says yes and B goes back, as on their own console. All others go by the
  places, also with Nintendo's symbols chosen for them, and the letters follow what is really pressed.

## Fast forward

Done: 2, 3 or 4 times as fast, with a button to hold or to switch with. How, where it stays at normal speed, and what it does to the time played: `README.md`,
"Fast forward".

- Decided (user, 2026-12-24) and done: the button on a controller is the right stick pressed; any other can be given in "Controller Config.". What R2 does in the original, and what is lost, is in `README.md`: only a page down in lists.
- Proposed while R2 was the button, not built: R2 turns the page while a window with a list is open, and is fast forward's everywhere else. Then nothing is lost but the
  fast forward in lists. It needs a list of the windows that turn pages, and a rule for a button that is held while one opens.
- What could still be done: leaving out the drawing of pictures that are never shown (it would only help a machine that is too slow
  for the speed at a high resolution).

## Quick battle transition

Done, for both of the original's wipes. What it does and what differs: `README.md`, "Into a battle".

## The "255 item trick"

Done: a setting chooses between the original's behaviour and the fix. Decided (user, 2026-12-23): off at first, so the trick works
until the player turns the fix on. The cause, every other way to the same fault, and what happens when none is left: `README.md`,
'The "255 item trick"'.

- How players do it: have one of an item, and some Heal Berries. In a battle Rudy and Jack are told to use a Heal Berry each; then
  Cecilia swaps the berries with the item in the list and defends. After the turn there are 255 of the item.
- What could still be done: somebody who has no item left could do something else instead. The original has no such rule, so the
  fix keeps to what it does.

## Minimap and dungeon map

Done: a small map in a corner and a large one of the room on Select, in three looks, with what has been seen kept beside the memory card, and
with marks for chests, people and the last steps for who wants them. How they work: `README.md`, "Maps for the player".
Everything is read from the player's own disc while the game runs; no map was drawn or corrected by hand.

**Can it be done for all maps?** Yes, in the game's own tiles. All rooms of the 118 maps that a script leads to were drawn and looked at, and compared with
the game's picture at the entrance (65, 68, 76, 94, 109, 118, 121, 122 and 126 have no such entrance and were not visited):

| maps | verdict |
|---|---|
| 79 of the 118 | good: the map shows the place as the player sees it |
| 20, 45, 55, 59 | usable. 20: the ways under the trees do not show. 45: a dark cave where the party has a small light, and the map shows all that was in the picture. 55: a stray block of tiles in two rooms. 59: forest rooms that look alike |
| 0, 1 | the world: drawn right; it has a map of its own on Select since the second round, and no small one |
| 33 of 74 to 108 | scenes of the story, where nobody walks about: no map is wanted, and the conditions of the small map leave most of it out |

- *Platforms that move* (19 and others) are not on a map: they are actors. In some maps a room is only the picture behind another one
  (18, 35, 40, 48, 57, 58); the party never walks there, so the player never sees it as a map.
- *Rooms*: each is a rectangle, and the game always knows which one the party is in. 1005 in all; 149 are no larger than one screen.
- *Floors above each other* lie in one picture, the bridge over the way below, as in the game. The tiles show it right; the arrow does not say on which floor one is.
- *Hidden ways* do not show: tiles show no more than the game's picture, and a door has a mark only when it is a strip on the ground. 2258 of those
  marks were counted; of 745 different places around one, all but 84 have a dark opening, and those of the 84 that were looked at are ways out one can see.
- *A whole dungeon as one map* cannot be had: the rooms do not lie as they join. Put together by their doors they fit in 4 of the 49 maps with five rooms or more,
  nearly in 4, and not in 41. So the large map is of one room, and all rooms are a plan with lines between them (second round).
- *Chests and people* are known (actors), and are marked when the player asks for it. Save points are only known by a script that opens the save screen.

**The look.** Compared small and large, at 1 x and 4 x: the game's tiles, made lighter where a place is dark, are the best at both sizes, and one
recognises the place at once. Flat shapes of the ground are clearer, but wrong in some rooms: the ground holds no jumps, platforms or what opens later. The
tiles with the rest darker have the same fault, only less visible. In 19 rooms more ground is found now than in the trial; the rest joins when the party stands on it.

**Decided by the user** (2026-12-24):

1. The look: the player chooses. The game's picture is the default, the ground alone and the rest darkened are the others.
2. Only what has been seen.
3. It is kept with the save, in a file beside the memory card.
4. The large map shows the room one is in; since the second round all rooms are one press further.
5. The small map is offered in the upper right corner first, and the corner can be chosen; with that one the sign of fast forward goes to the upper left.
6. Chests and people can be marked, both off at first.
7. A trail of the last steps, off at first: for after a battle, when one no longer knows where one came from.

**Left as it was**: a door has its mark as soon as it has been in the picture; the dark cave of 45 shows all that was in the picture.

**Not done, and small**: a different number of tiles in the small map; a small map of the world.

## Dual screen

For handhelds with two screens, once there is an Android port (not planned yet): the game on one, and the map, the party's state or
the menu on the other. The map is ready for it: `MapDraw` (`port/sys/mapdraw.c`) draws into a buffer
of any size and does not know where that is shown.

## Quick battle transition

Instead of the wipe into a battle (0.8 seconds: the picture frays or whirls and goes dark) a short fade to black, then the
battle at once. It should be as quick as the port was before it waited for the wipe; the fade is there so that the change is
not jarring.

- Where: `Btl_DrawWipe` and `Btl_IsWipeRunning` (`src/main/fld_encounter.c`), which `Btl_Enter` waits for. Loading takes no
  noticeable time, so the fade alone sets the length: start with about 8 frames (0.13 seconds) and let the user judge it.
- Since then (user, 2026-12-24): no black in between, the field fades over into the battle.
- To decide then: whether it also replaces the whirl of the special battles (wipe mode 1).
- Its switch goes into the settings menu.

## New wishes (user, 2026-12-24, from playing on the Deck)

In the order of building; each is an option and off by default, as all of the above, unless it says otherwise.

| | wish | state |
|---|---|---|
| 1 | Select during a dash: the leader stands still behind the large map, as when the button is let go | **mended** (2026-12-24), for the settings menu too |
| 1 | World map, wide picture: a black bar at the side when a place is entered (Berry Cave) | **mended** (2026-12-24) |
| 1 | World map, wide picture: clouds only within the old 4:3 field | **mended** (2026-12-24), with snow, leaves and birds |
| 1 | World map, wide picture: figures cut at the old edge while a scene moves the view | **mended** (2026-12-24) |
| 1 | Fast forward on the right stick pressed (`r3`) by default, no longer on R2 | **done** (2026-12-24) |
| 1 | The quick way into a battle quicker still: without the scene at its start | **done** (2026-12-24); battles of the story keep it |
| 2 | Maps: the whole room from the start, or only what has been seen; what has not been seen is then see-through | **done** (2026-12-24): "Rooms on maps" |
| 2 | Maps: an open chest has a mark of its own | **done** (2026-12-24), empty ones too |
| 2 | Maps: how many chests are open, of how many (1/29), on both maps; and on the large one what is in each. An option | **done** (2026-12-24): "Chest counter", "Chest contents" |
| 2 | Maps: items in pots, crates and on shelves as treasure | **done** (2026-12-24): "Chests on maps", third choice |
| 2 | The large map shows all rooms of a dungeon; one is chosen with the cross or the stick and then shown close up | **done** (2026-12-24): triangle on the large map |
| 2 | The world on Select: over the whole screen, to zoom and to move about in, with the names of places and the trail | **done** (2026-12-24): in place of the game's Magic Map when the large map is on |
| | Maps, from playing (user, 2026-12-24): the houses of a town are missing from the overview | **mended** (2026-12-24): each is a room of its own |
| | The world map does not repeat: it stops at its edges | **done** (2026-12-24) |
| | A button on the world map that brings it back to the party | **done** (2026-12-24): triangle |
| | The world map shows for each place how many of its treasures have been found; Cross switches that on and off | **done** (2026-12-24): "Count per place", on with "Chests on maps" |
| 3 | Fast forward in "Controller Config.": a button to hold and one to switch with, and every button of the controller there | **done** (2026-12-24) |
| 3 | The port's settings where the game has a place for them; the maps get an entry of their own between "Screen" and "Icon" | **done** (2026-12-24) |
| 3 | Button symbols of the PS5: the PlayStation's, all in white | **done** (2026-12-24): "PlayStation 5" |
| 4 | No black strips above and below in battles | **done** (2026-12-24), in the field as well: "Black strips" on the page "Screen" |
| 4 | The game's windows at the sides of a wide picture: in a battle the monsters' to the left, the party's to the right | **done** (2026-12-24), without a setting |
| 5 | A study of a 64-bit port: what it takes, and what it means for save states | **done** (2026-12-24): `STUDY-64BIT-AND-STATES.md`. Save states need not wait for it; the Mac and phones later by way of wasm, with the 32-bit program kept for Linux and Windows |
| 6 | Save states: the game kept at any moment and taken up again there, from an entry of its own under "Settings" | begun, waits for the 60 pictures a second |
| 7 | 60 pictures a second in battles | begun; before the save states (user, 2026-12-24, in the evening); the largest of these |
| | RetroAchievements | user, 2026-12-24; proposed after 7; see below |
| | Mods: the player adds changes to the game, such as a fan translation or a romhack | user, 2026-12-24; not begun, its place in the order is open; see below |
| | An installer that builds the game from the player's own disc | when everything else is done |
| | A build for the Mac | needs the 64-bit port, see 5 and below |
| last | Bars for the HP of the enemies in battles, off by default | user, 2026-12-24; not begun; see below |

**The maps, second round.**
- *All rooms of a dungeon*: done, see `README.md`. They cannot be put together as they join (above: it fits in 4 of 49 maps). So: beside each other, each as far as possible on the side where its door is,
  with lines from door to door; the room one is in stands out. The cross or the stick goes from room to room, the button that says yes shows one close up, as the large map does now.
  Select still shows the room first. Not done: the trail is only in the room the party is in, and a way does not say that its door is locked.
- *Chests, hidden items, their number and contents*: done, see `README.md`, "Maps for the player". What was found out about all 127 maps (static, from the data and the scripts):
  - Chests: 479 with an item and 25 with money, each with a flag for when it is open; 24 more vanish when they are emptied; 5 have no flag, of which 3 (Ghost Ship) are full
    again at each visit and 2 (map 23) have no script. Many are on several maps, versions of one place: 373 different flags on the 116 maps that are drawn.
  - Empty chests stand only in the Memory Temple (four) and the Abyss (one). The other maps with such a kind do not place it.
  - Hidden items: about 141 actors without a picture (pots, shelves), 62 to be broken, 20 lying about; 123 different flags. Only an animal of Surf Village (Light Shroom) comes back.
  - Places of more than one map: only Malduke has chests on several (67 or its later version 120: 14, 69: 6, 71: 4, 72: 1). `placeNames` cannot tell which maps belong together; the doors can (`port/game/mapplaces.c`):
    behind the 50 marks of the two worlds are all treasures but those of Malduke and the Gate Generator, which only scenes lead to, and each is behind one mark.
  - Items that only a script gives: 129 actors with `item` -1 whose script gives something (people, guilds, runes, tools, places with a Fast Draw). Nothing in the data tells
    a place to look at from somebody to talk to. The places with a Fast Draw are marked by a list made by hand (user, 2026-12-24), the others have no mark.
- *The world* (user, 2026-12-24): done, see `README.md`. The game's own Magic Map is a picture of 128 x 128 dots in a small window, with a dot for each of the 15 places the party knows (`Menu_DrawMagicMap`,
  `teleportPlaces`, `FLAG_TELEPORT`). The large map drawn from the world's tiles takes its place when it is on; off, the game's comes as ever, and it opens under the same conditions.
  Names: `placeNames`, of the places the game holds for known, and of others once the party has been there (`seen.c` knows those maps); all of them when the whole map is shown from the start.
  The trail needs longer steps here. The map is one sheet (user, 2026-12-24), though the game goes round at the edges.
  - Filgaia has 256 x 256 tiles and 50 places with 47 different spots (some gates belong together), Elw 110 x 110 with 5.
  - The game opens its Magic Map by Select already, on the world map only, for who has the item: the port's comes in the same way.
  - Not on it: where the vehicles stand, and the battles' regions.

**Fast forward in "Controller Config."**: done, see `README.md`, "Fast forward". Two rows under "Dash" with two places each. Not tried with real buttons on the back: whether a controller
tells them apart is up to SDL, and on a Steam Deck to what Steam makes of them.

**The maps' button in "Controller Config."** (user, 2026-12-24): done, see `README.md`, "Maps for the player". One row for both maps, "Map", with two places, Select at first: it opens the
large one, and with that off it hides the small one and brings it back. (First there was a row for each.)

**The settings where a save is chosen** (user, 2026-12-24): done, see `README.md`, "The settings menu". A line at the bottom, on triangle; on the title as well.

**"Quit game"** (user, 2026-12-24): done. At the end of the page "Settings" and of the whole menu, pressed twice.

**"Have world map before acquiring it"** (user, 2026-12-24): done, "Have world map" on the page "Map", off by default. The map of the world on the large map's button without the Magic Map.

**The world map moves at one speed** (user, 2026-12-24): done. It no longer gets faster when the direction is held.

**The settings in their places.** The game's Options window has "Controller", "MVS", "Sound", "Screen Svr", "Cursor", "Screen", "Icon", "Window" and "Load".
Done (2026-12-24), see `README.md`, "The settings menu"; the last two of "Screen" when they are there:

| in the game | what it gets |
|---|---|
| "Screen" (now only the position of the picture) | full screen, picture size and shape, resolution, smooth corners, dithering, 60 pictures a second, the strips; the position stays as its last line |
| "Sound" (stereo or mono) | the volume |
| "Controller" | the buttons of fast forward and of the maps (rows of the original's "Controller Config.", the first line), the symbols, the keyboard beside the controller |
| "Map", new, between "Screen" and "Icon" (user) | all about the maps |
| "Settings", the port's | what has no such place: the quick transition, the 255 items, fast forward's speed, the start, "Quit game" |

F1 and both sticks pressed open all of them together, in the same groups: before a save is loaded the Options window cannot be reached.
What the original has behind an entry is a line of the port's page; it opens as it was. The Options window is full with eleven lines: a twelfth ("Save states") needs them closer together, or a place on the page "Settings".

**The black strips.** Done (2026-12-24), see `README.md`, "The black strips above and below". There is something to draw there in every battle and in every room, so nothing had to be made
larger. Films, the title, the choice of a save and the like have nothing there and are as they were.

**The windows in a wide picture** (user, 2026-12-24). Done (2026-12-24), see `README.md`, "A wider picture". Each is as far from the edge of the picture as it is from the edge of the
4:3 one: in a battle the monsters', the status and the equipment to the left, the party's to the right; in the main menu the party's with Equip and Auto Battle to the left, the icons to the
right. It goes by the shape of the picture; at 4:3 nothing changes.

**Save states** (user, 2026-12-24). An entry "Save states" of its own, right under "Settings" at the end of the game's menu, and in the port's menu (F1, both sticks pressed), so that it
can be reached in a battle and on the title too. A list of places, each with a small picture, where it was, the time played and the date; keep, take up, throw away, and a question
before one is written over. Beside the saves of the memory card, never in place of them: a state holds its own copy of the cards, and taking one up does not write to the player's.
- What has to be in one: the console's memory with the program that runs and its overlays, the picture memory, the sound chip with its music, the GTE, the game's stack and where it was, the
  clock and counters, and what the port itself holds (places in files of the disc, reads and streams under way, the trail and the seen parts of the maps).
- When: at the end of a picture, on the game's thread, with no read under way; so a press may wait a moment.
- The hard part: the game's memory holds addresses in our program (functions, the stack), and those move with every new build. So a state belongs to the version that wrote it. To
  find out: whether they can be translated, or whether a state also gets an ordinary save, from which a later version can at least go on. The player must be told, not met by a crash.
- The test: keep, go on for some hundreds of pictures, take up and go on again: pictures, sound and memory must be the same. In the field, menus, battles, scenes and films.

**60 pictures a second.** The field already has 60 (1104 pictures in 1105 vertical blanks); battles have 30 (`Btl_SetVSyncMode( 2 )`).
- Not by running the battle twice as fast with half steps: only the animations of the models go by the clock (`btlFrameSteps`). Everything else, over a hundred counters in the
  battle's code and its 34 overlays, counts pictures and would run at double speed.
- So a picture in between, half way between two that follow each other. The game itself runs on unchanged.
- **No delay.** The game draws a picture right after a vertical blank and shows it two blanks later, while the one before stands on the screen. So both neighbours are there when the
  blank in the middle comes: nothing has to be guessed, and no picture of the game comes later than now.
- **Which shape is the same one** (measured, `port/psyq/between.c`, `port/tests/sixty.py found`). Not by the primitives but by the corners, where the geometry unit makes them: the
  address of the vector and the record it belongs to. Over all 1108 battles of the test, 1.29 million pictures: 100 % of the ground's shapes have their place in the picture before,
  99.7 % of the fighters' and their shadows', 96.8 % of the sprites' and of the effects' models', 99.2 % of the lines'. Never did one name stand for two corners. The rest is new in that
  picture (0.3 to 2.8 %) or was put somewhere else (sprites 2.9 %: a row of them that is used again and again). Those are shown as in the new picture.
- **The middle is taken before the projection**: on the screen it would be more than a dot off for 6 % of the ground's shapes and 3 % of the fighters', the ones near the eye. A face that turns to or
  from the eye between the two (4.6 % of the fighters' faces, 0.7 % of their area) has its corners too, so whether it is seen can be asked again for the middle.
- **Cuts of the camera** (0.8 % of the pictures): one of its two points goes much further than the step of its move, and than in the picture before. There is no picture between those.
- Without a middle: the windows, texts, numbers and the backdrop's colours, some 48 shapes a picture. They are as in the new picture.
- Its price: twice the drawing, and some 0.3 ms on a PC to note the corners. It has to give way by itself when there is no time.

**RetroAchievements** (user, 2026-12-24). An achievement is a set of conditions on the console's memory, looked at after every picture. The port keeps the game's data at the
PlayStation's own addresses, so the conditions made for the original could work as they are. Ports are welcome without asking, in their casual mode only
(https://docs.retroachievements.org/general/recomps-and-decomps, read on 2026-12-24). Their rules:
- Never hardcore, and no leaderboards: `rc_client_set_hardcore_enabled( client, 0 )` right after `rc_client_create`, as the library has it on by itself. What only that mode forbids
  (save states, fast forward, the maps) can therefore stay.
- The set of the original game as it is, by the library's own conditions (rcheevos, `rc_client`); none of them written into the port. The game is known by the hash of the player's
  disc, never by a number in our code.
- A `User-Agent` of our own, the same with every request (`Name/1.0.0 (Linux)`). The owner of the project can tell them what it is; until then the player sees "Unknown Emulator".
- The password is only for the first time; after that the name and their token are kept, and the token goes into no log.
- Players bring faults of achievements to this project, not to them.

To find out: whether there is a set for the US disc, and whether its conditions look at anything that is different here (the stack, addresses of functions, the sound driver's
words): each address it uses is to be compared with a run of the original. How the disc's hash is made from the .cue the player has. What to use for the network, on Linux and on Windows.
Which of our options change memory that conditions look at. The page for it in the menu: log in, the list, a message when one is earned. Off by default: without it the port never uses the network.

**Mods** (user, 2026-12-24). A folder `mods` beside the saves, each mod a folder or a file in it, and a page "Mods" in the menu that lists them, each to be switched on and off, in an
order. The player's disc image is never written to: the port reads through the mods. Off without any. Nothing of others' mods comes with the port; the player gets them from their makers.
- *Patches of the disc* are what exists today (PPF, xdelta, and IPS for small ones): bytes for places in the image. The port reads sectors from it, so such a patch can be
  laid over them while reading. Changes of a sector's check bytes are to be left out.
- *What can work*: all that comes from the disc: the maps with their scripts and dialogue (`CDSTG.BIN`), pictures, letters, sound, films, and the tables and texts of the programs, which
  the port takes from the disc as well. *What cannot*: a change of the original's machine code, for the port has the game's code compiled from C. A romhack of numbers and texts works,
  one with new code needs its change made here. The port can see which it is (a patch that falls on code) and say so, and not start half of it.
- *A patch fits one disc.* It must say, or be found out, for which one it was made; a patch on another one only destroys. The example the user gave shows it (the Spanish one, number 2040 at
  romhacking.net): it holds 2815 bytes, corrections of letters and texts, for the Spanish PAL disc, not a translation of the US one. The places it changes are none of its texts on the US
  disc, nor on the English PAL one. The port plays the US disc only.
- So for *translations*, beside patches: whether the texts can be taken from another disc the player has (the Spanish, French, German or Italian one) and put into the US game. The maps are the same
  programs; their scripts and the lengths of the texts are to be compared. The same way would do for a list of texts of a translator's own, a plain file that is far easier to
  make than a patch: longer texts than the original's then need room that the original does not have.
- *Later*: replacements by name (a picture, a piece of music), and pictures in a higher resolution.
- To find out: accents in the game's letters; saves made with a mod and played without it; mods and achievements together (their sets are for known discs).

**The installer.** It builds the program on the player's machine, so that no code or text of the game is given away. Needed first: headers of our own in place of
Sony's (PsyQ), which a player does not have and we may not give, and a ready list of the addresses that now come from a finished build of the decompilation.

**The Mac** (user, 2026-12-24; to be tried on an Apple M2 with macOS 26). Not a matter of compiling once more:
- macOS runs no 32-bit programs, and ours is one because the files of the disc hold addresses of 4 bytes (`README.md`, "Decisions").
- A program for Apple's own processors gets no memory below 4 GB (to be verified), where the game wants the console's at 0x80000000. So an address of the game has to be
  translated at each use, not only be kept in 4 bytes.
- *A real one* therefore needs a 64-bit port. Android needs that too, and with it the wish for two screens. To study: types of our own for the addresses in the game's data, or
  letting a compiler do it for all of the game's code (built for a 32-bit machine such as WebAssembly's, and that turned into C).
- *A quick one* could be the Windows program with Wine in one package; Wine runs on Apple's processors through Rosetta, which Apple is going to phase out.

**Bars for the enemies' HP** (user, 2026-12-24). A setting, off by default. The original never tells how much an enemy has left. The game knows it: `hp` and `maxHp` of each unit
(`btlUnit_t`). So the port only has to read them and draw a small bar over or under each enemy, over the picture as it does with the maps. To find out: where a monster stands in the
picture while the camera moves; when to show it (all the time, or only while one chooses and after a hit); bosses that hide something behind their HP, such as a second shape or a battle that
ends before it is at nothing.
