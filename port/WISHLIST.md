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
| Fast forward, with the music at its normal speed | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first; the right stick pressed switches it on and off, outside battles only (user, 2026-12-25) |
| Fix for the "255 item trick", on or off | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first |
| Minimap, and a large dungeon map on Select | user, 2026-12-23 | **done** (2026-12-24): both in the settings menu, off at first, with three looks to choose from |
| Chests, people and a trail on the maps | user, 2026-12-24 | **done** (2026-12-24): three lines in the settings menu, off at first |
| Dual screen | user, 2026-12-23 | **built** (2026-12-26), off at first: `README.md`, "A second screen". In a battle the menu, the party and the monsters are below only, the messages above; whoever walks glides on the map (user, 2026-12-26). The ring is larger and takes a finger, as do the cards of the targets, and a bar of buttons. Works on the Thor, the user plays with it; the touch has still to be tried there |
| Large lists for the finger on the second screen: items, ARMs, spells and the other windows of a battle, still with the controller too | user, 2026-12-26 | **done** (2026-12-26): `README.md`, "A second screen". Each option is a button of 7.5 to 11 mm on the Thor, where the user has tried them |
| The main menu on the second screen, for a finger, and settings to choose which menus are there | user, 2026-12-26 | **built** (2026-12-26): `README.md`, "A second screen": icons, party, items, skills, equipment, status, Auto Battle, Options, tools. Not tried with a real finger yet |
| One bar on every page of the second screen, always in the same place and larger: speed, save states, quick save and quick load with a second tap, and the battery | user, 2026-12-26 | **built** (2026-12-26): `README.md`, "A second screen". Not tried with a real finger, nor with a real battery |
| The rest of the menus on the second screen: shops, the inn, the Magic Guild, the ARM smith, reloading, the name entry, saving and loading, the title | coordinator, 2026-12-26 | open, the next one: until then these windows are above as they are, and the controller works them. The pad (`port/sys/lowerpad.c`) could be there for all of them at once |
| Buttons on the screen, on Android without a controller | user, 2026-12-26 | **built** (2026-12-26): `README.md`, "Buttons on the screen". Not tried with real thumbs. **Not done**: putting them elsewhere by hand; what it takes is there too |
| Mods as a platform: a mod is one file, has settings of its own, and anybody can make one | user, 2026-12-26 | **done** (2026-12-26): a `.zip` in the folder is a mod and is on at once; `mod.txt` says what can be chosen: `README.md`, "Mods". For makers: `MODDING.md`, `--new-mod`, `--check-mods`, `--disc-files` |
| "Translation fixed": Homunculus for Holmcross, Gepetto for Zepett | user, 2026-12-26 | **done** (2026-12-26): `mods/translation-fixed/`, with the line `text`, which any mod can use |
| The music of Wild Arms 2, as a mod | user, 2026-12-26 | **done** (2026-12-26): an ordinary mod with 25 lines to choose from; the music comes from an own disc of that game: `README.md`, "Music of Wild Arms 2" |
| Encounter rate, and how much Exp and Gella a battle gives: lower or higher, in the settings | user, 2026-12-26 | open, last in the list. The original's at first; two or three lines on the page of the game. To look at: the steps are counted in `src/main/fld_encounter.c` (with Invisible and Curse), the rewards in the window after a battle, which has to show what one gets |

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

Done: 2, 3 or 4 times as fast, with a button that switches it on and off. How, where it stays at normal speed, and what it does to the time played: `README.md`,
"Fast forward".

- Decided (user, 2026-12-24) and done: the button on a controller is the right stick pressed; any other can be given in "Controller Config.". What R2 does in the original, and what is lost with it, is in `README.md`: only a page down in lists.
- Decided (user, 2026-12-25) and done: one button that switches it, none to hold. In a battle the same one goes to the next "Battle Speed" and fast forward rests; afterwards it is as it was before. One row in "Controller Config." for both, "Speed".
- Proposed while R2 was the button, not built: R2 turns the page while a window with a list is open, and is fast forward's everywhere else. Then nothing is lost but the
  fast forward in lists. It needs a list of the windows that turn pages, and a rule for a button that is held while one opens.
- Pictures that are never shown are not drawn any more (user, 2026-12-25), for a real 4 x on a Steam Deck at a high resolution: `README.md`, "Fast forward".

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

1. The look: the player chooses. The game's picture is the default, the ground alone is the other. (A third, the rest darkened, was taken out: user, 2026-12-25.)
2. Only what has been seen.
3. It is kept with the save, in a file beside the memory card.
4. The large map shows the room one is in; since the second round all rooms are one press further.
5. The small map is offered in the upper right corner first, and the corner can be chosen; with that one the sign of fast forward goes to the upper left.
6. Chests and people can be marked, both off at first.
7. A trail of the last steps, off at first: for after a battle, when one no longer knows where one came from.

**Left as it was**: a door has its mark as soon as it has been in the picture; the dark cave of 45 shows all that was in the picture.

**Not done, and small**: a different number of tiles in the small map; a small map of the world.

## Dual screen

For handhelds with two screens, with the Android port (`STUDY-ANDROID.md`, which says what is shown when): the game on one, and the map, the party's state or
the menu on the other. In a battle (user, 2026-12-26) the ring of commands and the HP of the party and the monsters are below, and on the maps the plan, as large as it goes. The map is ready for it: `MapDraw` (`port/sys/mapdraw.c`) draws into a buffer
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
| 2 | Maps: the whole room from the start, or only what has been seen; what has not been seen is then see-through | **done** (2026-12-24): "Minimap locations" |
| 2 | Maps: an open chest has a mark of its own | **done** (2026-12-24), empty ones too |
| 2 | Maps: how many chests are open, of how many (1/29), on both maps; and on the large one what is in each. An option | **done** (2026-12-24): "Chest counter", "Chest contents" |
| 2 | Maps: items in pots, crates and on shelves as treasure | **done** (2026-12-24): "Chests on maps", third choice |
| 2 | The large map shows all rooms of a dungeon; one is chosen with the cross or the stick and then shown close up | **done** (2026-12-24): triangle on the large map |
| 2 | The world on Select: over the whole screen, to zoom and to move about in, with the names of places and the trail | **done** (2026-12-24): in place of the game's Magic Map when the large map is on |
| | Maps, from playing (user, 2026-12-24): the houses of a town are missing from the overview | **mended** (2026-12-24): each is a room of its own |
| | The world map does not repeat: it stops at its edges | **done** (2026-12-24) |
| | A button on the world map that brings it back to the party | **done** (2026-12-24): triangle |
| | The world map shows for each place how many of its treasures have been found; Cross switches that on and off | **done** (2026-12-24): "Items on world map", on with "Chests on maps" |
| | Square on the title and where a save is chosen: straight to the save states; there they are no longer in the menu that Triangle opens | **done** (2026-12-26) |
| | "Legend" on Cross, on the map of a place and of the world: what all signs mean; on the world the numbers of found items come with it | **done** (2026-12-26): closed at first, then as it was left |
| 3 | Fast forward in "Controller Config.": a button to hold and one to switch with, and every button of the controller there | **done** (2026-12-24) |
| 3 | The port's settings where the game has a place for them; the maps get an entry of their own between "Screen" and "Icon" | **done** (2026-12-24) |
| 3 | Button symbols of the PS5: the PlayStation's, all in white | **done** (2026-12-24): "PlayStation 5" |
| 4 | No black strips above and below in battles | **done** (2026-12-24), in the field as well: "Black strips" on the page "Screen" |
| 4 | The game's windows at the sides of a wide picture: in a battle the monsters' to the left, the party's to the right | **done** (2026-12-24), without a setting |
| 5 | A study of a 64-bit port: what it takes, and what it means for save states | **done** (2026-12-24): `STUDY-64BIT-AND-STATES.md`. Save states need not wait for it; the Mac and phones later by way of wasm, with the 32-bit program kept for Linux and Windows |
| 6 | Save states: the game kept at any moment and taken up again there, from an entry of its own | **done** (2026-12-25): `README.md`, "Save states" |
| 6 | Achievements and save states as icons in the main menu, above "Options" (not one menu deeper), and at the top of the whole menu; "Load" where it was "Go on from here"; the whole party with names and levels beside a state | **done** (2026-12-25) |
| 7 | 60 pictures a second in battles | **done** (2026-12-24): "60 fps" on the page "Screen", off by default |
| 8 | RetroAchievements | **done** (2026-12-25): `README.md`, "RetroAchievements"; a player has logged in (2026-12-25, Windows) |
| 8 | What is earned at the top of the list, the last first; left and right a page; "Achievement (5)" for its points | **done** (2026-12-25) |
| 9 | Mods: the player adds changes to the game, such as a fan translation or a romhack | **done** (2026-12-25): `README.md`, "Mods"; no real mod of others has been tried yet; what is left for translators: below |
| | Bars for the HP of the enemies in battles, off by default | **done** (2026-12-25): "Enemy HP bars" in the settings menu; see below |
| | The same bars over the party (user, 2026-12-26), off by default | **done** (2026-12-26): "Party HP bars" in the settings menu, by itself or with the enemies'; `README.md`, "Bars for the party's HP" |
| | More cores, and a fast forward that is as fast as it says | **done** (2026-12-25): on a Steam Deck a battle at 3 times the dots goes 4 times as fast at 4 x (it was 2.5), and its pictures take 5 ms in place of 13 |
| | Battle speed: battles at 2, 3 or 4 times their speed, their menus and messages not | **done** (2026-12-25): "Battle Speed" in the settings menu, R3 in a battle; `README.md`, "The speed of battles". Without 1.5 x: at 60 Hz its pictures come unevenly |
| | How near the view is, on the field and on the world map | **done** (2026-12-25): "Location zoom" and "World map zoom" on the page "Screen"; `README.md`, "How near the view is". A room too small for a farther view keeps the original's |
| 1 | "Controller Config." feels glitchy: with A and B given to X and Y neither X nor Y dashes, a press gives a button at once, and an older save brings the older buttons back | **mended** (2026-12-26): `README.md`, "The buttons, and Controller Config." Not tried on the Thor yet |
| 1 | On an AYN Thor the Nintendo symbols stood at the wrong buttons (X shown as Y, B as A) | **mended** (2026-12-26): it sends its buttons by the letters already. Not tried on the Thor yet |
| | Quick save and quick load on buttons of their own | **done** (2026-12-26): L3 pressed or held, F5 and F9; `README.md`, "Save states" |
| | A build for the Mac | **done** (2026-12-25), 64 bits: `README.md`, "On a Mac" |

What is still to come, in this order (user, 2026-12-25). Two lanes run side by side: one for the port, one for the installer, so that it can go to others as soon as the features are what they should be.

| | wish | state |
|---|---|---|
| port 4 | Shops, inns and who reloads ARMs marked on the maps | **done** (2026-12-26): "Shops and inns", off at first; see below |
| port 5 | What an enemy is weak against, as a small mark at each, off by default | **done** (2026-12-26): "Enemy weakness" in the settings menu; whether with a "?" is to be decided; see below |
| port 6 | Android, with two screens, first of all on an AYN Thor | studied (2026-12-26): `STUDY-ANDROID.md`, with six lanes. The game itself plays the same there, without a window |
| port, last | Fighters that move on while a menu of the battle is open, off by default | **done** (2026-12-26): "Idle in menus" in the settings menu; see below |
| installer | It builds the game on the player's machine, from their own disc | **done** (2026-12-26), but for a try on a Deck and Apple's warning: `STUDY-INSTALLER.md`. Whether and where the downloads are published is the user's decision |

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

**Fast forward in "Controller Config."**: done, see `README.md`, "Fast forward". One row under "Dash" with two places, "Speed". Not tried with real buttons on the back: whether a controller
tells them apart is up to SDL, and on a Steam Deck to what Steam makes of them.

**The maps' button in "Controller Config."** (user, 2026-12-24): done, see `README.md`, "Maps for the player". One row for both maps, "Map", with two places, Select at first: it opens the
large one, and with that off it hides the small one and brings it back. (First there was a row for each.)

**Giving buttons** (user, 2026-12-26: "look into rebinding thoroughly once more"): done, see `README.md`, "The buttons, and Controller Config." A place is chosen first and then waits for its button, "Dash" goes along with the action it
shares a button with, no action is left without one, the player's choice counts in every save and state, and the port's own pages go by it too. What was decided while making it:
- As long as nobody has changed one, the save's buttons count, as in the original. "Reset" is a choice as well: the first buttons, in every save.
- L1, R1, L2, R2 and Select keep their fixed uses in the game's own lists beside an action that they are given to, as in the original. To make those into rows of their own would be a wish by itself; nobody has asked.

**The settings where a save is chosen** (user, 2026-12-24): done, see `README.md`, "The settings menu". A line at the bottom, on triangle; on the title as well.

**"Quit game"** (user, 2026-12-24): done. At the end of the page "Settings" and of the whole menu, pressed twice.

**"Have world map before acquiring it"** (user, 2026-12-24): done, "Early World Map" on the page "Map", off by default. The map of the world on the large map's button without the Magic Map.

**The world map moves at one speed** (user, 2026-12-24): done. It no longer gets faster when the direction is held.

**The settings in their places.** The game's Options window has "Controller", "MVS", "Sound", "Screen Svr", "Cursor", "Screen", "Icon", "Window" and "Load".
Done (2026-12-24), see `README.md`, "The settings menu"; the last two of "Screen" when they are there:

| in the game | what it gets |
|---|---|
| "Screen" (now only the position of the picture) | full screen, picture size and shape, resolution, smooth corners, dithering, 60 pictures a second, the strips; the position stays as its last line |
| "Sound" (stereo or mono) | the volume |
| "Controller" | the buttons of the speed and of the maps (rows of the original's "Controller Config.", the first line), the symbols, the keyboard beside the controller |
| "Map", new, between "Screen" and "Icon" (user) | all about the maps |
| "Settings", the port's | what has no such place: the quick transition, the 255 items, fast forward's speed, the start, "Quit game" |

F1 and both sticks pressed open all of them together, in the same groups: before a save is loaded the Options window cannot be reached.
What the original has behind an entry is a line of the port's page; it opens as it was. "Achievements" and "Save states" are icons in the main menu (2026-12-25, user: not one menu deeper), so the Options window has "Map" and "Settings" more than the original's. The column of icons is full now.

**The black strips.** Done (2026-12-24), see `README.md`, "The black strips above and below". There is something to draw there in every battle and in every room, so nothing had to be made
larger. Films, the title, the choice of a save and the like have nothing there and are as they were.

**The windows in a wide picture** (user, 2026-12-24). Done (2026-12-24), see `README.md`, "A wider picture". Each is as far from the edge of the picture as it is from the edge of the
4:3 one: in a battle the monsters', the status and the equipment to the left, the party's to the right; in the main menu the party's with Equip and Auto Battle to the left, the icons to the
right. It goes by the shape of the picture; at 4:3 nothing changes.

**Save states** (user, 2026-12-24). Done (2026-12-25): `README.md`, "Save states". Other than it was thought of here and in the study:
- A state has no copy of the memory cards. The game reads a card anew on each of its screens, so nothing would use the copy, and a save after a state goes to the card as it is now.
- No ordinary save lies beside a state. The study wanted one as a last way back when a later version cannot read a state. Instead linking fails when a part of a state changes without a way from the old one to the new.
- They go on being good in a new version, and go between Linux and Windows.

What could still be done: a button that keeps or takes up at once, without the menu.

**60 pictures a second.** Done (2026-12-24): `README.md`, "Battles at 60 pictures a second". Left, if a player should miss it:
- Colours in the middle: a flash or a fade goes by steps of 30 a second.
- Rows of sprites that the game uses again and again (3 % of the sprites) have only the camera's half step.
- Not by running the battle twice as fast with half steps, for whoever thinks of it again: only the animations of the models go by the clock (`btlFrameSteps`). Everything else, over a hundred
  counters in the battle's code and its 34 overlays, counts pictures and would run at double speed.

**RetroAchievements** (user, 2026-12-24). Done (2026-12-25): `README.md`, "RetroAchievements": their rules, how it works, and what is different in the memory. Left:
- The owner of the project tells them what `Holmcross` is (a message to RAdmin on their site); until then a player gets the warning "Unknown Emulator".
- Playing with an account: whether each achievement comes when it should. Which addresses they look at only somebody who is logged in can see.
- What was earned without a connection is lost when the game is closed before the connection is back: the library keeps it only while the program runs. Keeping it in a file is possible, but not something that library does.

**Mods** (user, 2026-12-24). Done (2026-12-25): `README.md`, "Mods": patches (PPF, IPS, xdelta) and files, on a page of their own; since 2026-12-26 a mod may be one `.zip` with settings of its own, and is on when it is new. Left, and what was found out:
- *A real mod.* None for the US disc was found on the web. The first one that a player has should be tried, PPF 1 and 2 above all: no description of those two by their makers was found.
- *A list of texts of a translator's own*, a plain file that is far easier to make than a patch: **done** (2026-12-26) as the line `text` of a `mod.txt`, by the words and not by their place, and a text may be longer than the original's. A whole
  translation that way has not been tried: a list of all texts to begin with would help (but it is the game's, so it has to be written from the player's disc, as `--disc-files` does). The other way: WA1Tools (https://github.com/cebix/wa1tools) can take the texts out of `CDSTG.BIN`, `WILDARMS.EXE`, `OPENING.EXE`, `CDFLR.BIN` and the
  `SYS` files and put them back, and what comes out works here as a folder of files. But each text has to fit where the original's was: names have 8 letters, spells 10, a window of dialogue 3 rows of 32. The texts of the maps lie
  within each map's block, with the scripts that point to them by their place.
- *Texts from another disc that the player has.* `CDSTG.BIN` of the English PAL disc has the same size as the US one, and 0.9 of its 76 MB are different. As a mod it is refused: 50 KB of that lie where the US disc
  has machine code, from map 3 on. So whole files cannot be taken over, only texts, map by map, and there where both have the same script. The Spanish, French, German and Italian discs were not looked at (only the English one is here).
- *Accents.* The US disc's letters are the 96 of ASCII and nothing else; the discs of the other languages have more. The letters are a picture on the disc, so a mod can put others in the place of signs that a language does
  not need. More letters than there are places need the port's help: its own printing of texts, with a wider table.
- *Texts in the port itself*, such as "OK?" and "MISS!" (`README.md`): a translation cannot reach them. They could be looked up on the disc instead; there are about 160, and the disc has each.
- *Replacements by name.* Music: **done** (2026-12-26), `README.md`, "Music of your own"; the voices of the disc go the same way, so a dub is possible. Pictures, also in a higher resolution: not begun. They lie packed or in blocks
  inside the disc's files, so this needs a list of what lies where first.
- *New code.* A romhack with new behaviour cannot work. Whoever wants one has the source here.
- *Within `CDSTG.BIN`* a change in one map refuses the whole mod when another part of it is code. One could offer the rest without that part; it was left out, for half a mod is not what its maker made.

**The installer.** It builds the program on the player's machine, so that no code or text of the game is given away: the player brings the disc image, and nothing else has to be found or
installed by hand. A build took four things that a player does not have (2026-12-25):
- *Sony's headers* (PsyQ): done. The port has its own, `port/include/psyq/`, and gives the same program with either.
- *The finished matching build*: done. `port/names.txt` has the names, addresses and sizes that the port took from it, and nothing of the game's content.
- *The pieces of data* that `src/` takes from `asm/` by `INCLUDE_ASM` and `INCLUDE_RODATA`: none are needed, the port reads them from the disc while it runs.
- *A compiler*: studied and tried, with a proposal, the lanes that are left and what the user has to decide: `STUDY-INSTALLER.md`. In short: zig, and the 64-bit program for every system.

What the player sees: one thing to start, which asks for the disc image (or finds it), checks it, says how far it is, puts the finished game where it belongs with an entry for Steam or the desktop, and can do the same again for a
newer version without touching saves and settings.

**The Mac** (user, 2026-12-24; to be tried on an Apple M2 with macOS 26). Not a matter of compiling once more:
- macOS runs no 32-bit programs, and ours is one because the files of the disc hold addresses of 4 bytes (`README.md`, "Decisions").
- A program for Apple's own processors gets no memory below 4 GB (to be verified), where the game wants the console's at 0x80000000. So an address of the game has to be
  translated at each use, not only be kept in 4 bytes.
- *A real one* therefore needs a 64-bit port. Android needs that too, and with it the wish for two screens. To study: types of our own for the addresses in the game's data, or
  letting a compiler do it for all of the game's code (built for a 32-bit machine such as WebAssembly's, and that turned into C).
- *A quick one* could be the Windows program with Wine in one package; Wine runs on Apple's processors through Rosetta, which Apple is going to phase out.

**Bars for the enemies' HP** (user, 2026-12-24 and 25). Done: "Enemy HP bars" with "Off", "After Analyze" and "Always"; see `README.md`. What was found out:
- The original does tell the HP, once: the spell Analyze does, but not of bosses. So "After Analyze" has none for those.
- No boss hides anything behind its HP: another shape is another battle. Only Boomerang and Luceid leave with the one beside them, with what they have left.

**What an enemy is weak against** (user, 2026-12-25, after the way Octopath Traveler does it). Done: "Enemy weakness" with "Off", "After Analyze" and "Always", with the bars or without them; see `README.md`. What was found out:
- No monster has more than one weakness: 152 of the 222 kinds have one, 70 none. So it is one mark and never a row, but there is room for one.
- Analyze tells nothing of a boss, so "After Analyze" has no mark for those either; "Always" has, for the 14 of 46 that have a weakness.
- In a battle only the spell Eraser changes it: the mark goes.
- To be decided by the user: a "?" at enemies that Analyze has not told of yet. It is made and off (`--weakness-asks`). As nobody has more than one, it would tell only which enemies have a weakness, which the original does not tell before the spell.

**Fighters that move on while a menu is open** (user, 2026-12-25). Done: "Idle in menus", off by default and only in battles; see `README.md`. What was found out:
- The game does not stop for the menu of a battle: `Btl_Frame` runs beside `Btl_RunMenu`, with camera, lights and effects. Only `Btl_AnimateObjs` waits. So there was less to hold back than was thought.
- The game's memory never has the moved fighters, not even while the menu is open: they are drawn a second time from copies. So there is nothing to put back before the battle goes on, and a state from an open menu is the same too.
- After the menu they go on from where they stand, until they do something. No jump.

**Shops and inns marked on the map** (user, 2026-12-25). A setting on the page "Map", off by default: a mark of its own for inns, weapon shops, item shops and the other kinds of building (Magic Guild, ARM smith, a place to
save), and for the one who reloads ARMs: often not the smith, but somebody who stands elsewhere, in Milama in the inn, and a player looks for that one in vain. To find out:
- What a building is follows from the scripts: a map's script opens the screen of a shop or lets the party rest (`Map_RestParty`). So a door leads to a shop when the script of someone behind that door opens such a screen.
  Whether that can be found for all towns by reading the scripts, or only once the player has been inside, is to be tried.
- Whether a mark is there from the start or after the first visit: the same choice as with the places on the world map.
- Done (2026-12-26). It can be found for every town from the scripts alone, nothing is listed by hand, and it follows the story. Somebody reloads ARMs in Adlehyde, Milama, Saint Centour, the Ship Graveyard, Rosetta and Court
  Seim in the inn, in Baskar and Port Timney in the open, and in the Ancient Arena; nobody does in Surf Village, Curan Abbey and Tarjon. The choices are off, visited and all. How it works: `README.md`,
  "Maps for the player".
- What could still be done: the game's own item icons in place of the drawn symbols, for the large map only, where there is room; the prices or goods of a shop on the map.

**Quick save and quick load** (user, 2026-12-25): **done** (2026-12-26). `README.md`, "Save states", says what it does. What was decided while making it:
- One button is enough, L3 (F5 and F9 on the keyboard): a short press saves, held for a second it loads while a bar fills. Let go while the bar fills it does nothing, or whoever thinks better of loading would lose the quick save.
- A quick save with other mods, or one that cannot be read, is not loaded by the button: it says "Look at the page Save states". The page asks, as it does for every state.

**The music of Alter Code: F** (user, 2026-12-25; the last of the list). The music of the remake for the PlayStation 2 in place of the original's. Built in, or a mod? Proposed: both halves where they belong.
- *The port* has learned one general thing: **done** (2026-12-26). A mod may bring a sound file for a piece of music, by its name (`README.md`, "Music of your own"). It serves every other arrangement as well, and nothing of it is about this game or
  that one. FLAC was left out.
- *The music itself* is a mod, on and off by "Mods" as any other. It cannot come with the port or stand on its page: it is others' music, as the disc is. So the player makes it from an own disc of the remake, at best with a small tool that reads
  that disc and writes the mod's folder. What we would make and may give away is that tool and the list of which piece belongs to which.
- *The frame* is there since the music of Wild Arms 2 (2026-12-26): a `mod.txt` names pieces on another disc and the port makes them (`MODDING.md`). A disc whose music is in the same formats needs nothing but such a list. One with others needs a
  reader beside `port/sys/seqplay.c`. What reads the image knows only discs of the first PlayStation so far.
- *What is left for that disc* (not begun): read the disc, find its pieces, and write `music/` with a file each, and `music.txt` with the names, where each repeats, and one `loudness`. What is known for that:
  - The original has 69 tunes and 17 tracks. `--list-music=FOLDER` writes them all as WAV files with their level, so one can hear or measure which belongs to which. The list of pairs is ours and may be given away.
  - Those without a counterpart stay the original's by themselves, and a tune can stand for several pieces in one line.
  - Music of the PlayStation 2 is mostly in Sony's packing of 4 bits a sample, that of this console's samples too, with the places where it repeats in it (a guess: nobody has looked at that disc). The tool could write WAV files, three to four times as
    large and with no encoder in it; or the port learns to read that packing, some 100 lines, and the tool only copies. The second is better if the guess is right. If its music is played from notes instead, as this game's tunes are, it is far more work.
  - A track of the disc ends when the original's does, for scenes wait for it. A longer arrangement of one is cut off there.
