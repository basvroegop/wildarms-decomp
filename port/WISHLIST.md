# Wish list: improvements for after the port is stable

Things the original does not have, for when steps 4 to 7 of `README.md` are done. Rules for all of them:
- each is an option, and off by default: without options the port plays as the original does;
- nothing here changes `src/` outside `#ifdef PORT`.

The table is in the order of building (user, 2026-12-23): the settings menu, then resolution and aspect ratio, then the rest.

| wish | asked by | state |
|---|---|---|
| Settings menu in the game | user, 2026-12-23 | **done** (2026-12-23): F1, both sticks, or Options, Settings; not tried on a Deck yet |
| Resolution | user, 2026-12-23 | **done** (2026-12-23): 2, 3 or 4 times the dots, in the settings menu |
| Aspect ratio (widescreen) | user, 2026-12-23 | **done** (2026-12-23): 16:10, 16:9 or as the screen, in the settings menu; small rooms, films and the title keep black sides |
| Button symbols: PlayStation, ABXY, Nintendo, ... | user, 2026-12-23 | **done** (2026-12-24): also the Steam Deck's, the keyboard's and "Automatic", in the settings menu; not tried with real controllers yet |
| Quick battle transition | user, 2026-12-23 | **done** (2026-12-24): a fade to black of 8 frames, in the settings menu |
| Fast forward, with the music at its normal speed | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first; not tried on a Deck yet |
| Fix for the "255 item trick", on or off | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first |
| Minimap, and a large dungeon map on Select | user, 2026-12-23 | to be looked into |
| Dual screen | user, 2026-12-23 | only once there is an Android port |

## Settings menu in the game

Done. One place in the game itself for the port's settings, now with what the port could do already: full screen, picture size,
dithering, volume, the start, the keyboard. What it does and how an option is added: `README.md`, "The settings menu".

Every other wish of this list puts its options there: a variable where the work is done and an entry in the table of
`port/sys/settings.c`. What the table cannot do yet, because nothing needed it: an option that only shows with another one's value, a
choice of a button ("press the button you want"), and pages (the menu scrolls from eight lines on).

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

- What could still be done, for Nintendo's controllers: swapping A and B (and X and Y), so that A on the right says yes, as games on
  their own console have it. Now only the symbols follow, and B, the lower one, says yes. It takes a setting and one place in
  `port/sys/window.c` (`padButtons`), and the letters in `buttonart.c` then have to follow.

## Fast forward

Done: 2, 3 or 4 times as fast, with a button to hold or to switch with. How, where it stays at normal speed, and what it does to the time played: `README.md`,
"Fast forward".

- What could still be done: leaving out the drawing of pictures that are never shown (it would only help a machine that is too slow
  for the speed at a high resolution); more buttons to choose from, such as those on the back of some controllers.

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

A small map in a corner of the screen, that can be switched on and off, and a large map of the dungeon on Select. First a study:

- The map's own tiles, with the ground's attributes (where one can walk), are in memory, so a map can be drawn from them without
  drawing 127 by hand. To be found out: how floors above each other, separate rooms on one map, and hidden passages come out.
- Only what the player has seen, or everything? Seen places would have to be kept per save, outside the memory card.
- The world already has a map, the Magic Map (`src/main/menu_map.c`): its looks can be the example.
- Select looks free while walking: in the game's C only menus and debug code read it there. Check it again before using it.

## Dual screen

For handhelds with two screens, once there is an Android port (not planned yet): the game on one, and the map, the party's state or
the menu on the other. Keep the minimap's drawing apart from the game's picture, so that it can go to another screen.

## Quick battle transition

Instead of the wipe into a battle (0.8 seconds: the picture frays or whirls and goes dark) a short fade to black, then the
battle at once. It should be as quick as the port was before it waited for the wipe; the fade is there so that the change is
not jarring.

- Where: `Btl_DrawWipe` and `Btl_IsWipeRunning` (`src/main/fld_encounter.c`), which `Btl_Enter` waits for. Loading takes no
  noticeable time, so the fade alone sets the length: start with about 8 frames (0.13 seconds) and let the user judge it.
- To decide then: whether it also replaces the whirl of the special battles (wipe mode 1).
- Its switch goes into the settings menu.

## New wishes (user, 2026-12-24, from playing on the Deck)

In the order proposed for building; each is an option and off by default, as all of the above.

| wish | state |
|---|---|
| Button symbols of the PS5: the PlayStation's, all in white | not begun; small |
| Fast forward in "Controller Config.": a button to hold and one to switch with, and every button of the controller there | not begun |
| The port's settings where the game has a place for them | not begun |
| No black strips above and below in battles | not begun |
| 60 pictures a second in battles | not begun; the largest of these |
| An installer that builds the game from the player's own disc | when everything else is done |

**Fast forward in "Controller Config."** (`src/main/menu_controller.c`) Two rows more under "Dash": fast forward while held, and on and off; like the others with two places each. The
rows for its buttons go from the settings menu then; the speed stays there.
- Every button of the controller can be given to them, also those the PlayStation's had not: the sticks pressed, and those on the back if the controller tells them apart. The game
  has pictures (`buttonGlyphs`) for its own 12 only, so the others need one in every set of symbols.
- A button has one meaning, by the screen's own rule: who gives it to another row takes it from the first.
- The game keeps its bindings in the save (`saveData_t.padMasks`), and that stays as the original wants it: fast forward's go into the port's settings.
- To find out: room for two rows (the panel is 160 of the 240 lines high), and both sticks pressed, which open the settings menu.

**The settings in their places.** The game's Options window has "Controller", "MVS", "Sound", "Screen Svr", "Cursor", "Screen", "Icon", "Window" and "Load". Proposed:

| in the game | what it gets |
|---|---|
| "Screen" (now only the position of the picture) | full screen, picture size and shape, resolution, smooth corners, dithering, 60 pictures a second, the strips; the position stays as its last line |
| "Sound" (stereo or mono) | the volume |
| "Controller" | fast forward's buttons, the symbols, the keyboard beside the controller |
| "Settings", the port's | what has no such place: the maps, the quick transition, the 255 items, fast forward's speed, the start |

F1 and both sticks pressed open all of them together, in the same groups: before a save is loaded the Options window cannot be reached.

**The black strips.** The game leaves 8 of the 240 lines free above and 8 below (`Gfx_UpdateDrawArea`, `src/main/gfx_screen.c`), everywhere and not only in battles: a television
hid them. In a battle there should be something to draw there, as at the sides of a wider picture. To find out: whether the backdrops reach that far, what
the menus and messages do at the edge, and what the field can show there (it draws 14 rows of tiles, 224 lines). Where nothing can be drawn, showing only the 224 lines, a little
larger, is the other way.

**60 pictures a second.** The field already has 60 (1104 pictures in 1105 vertical blanks); battles have 30 (`Btl_SetVSyncMode( 2 )`).
- Not by running the battle twice as fast with half steps: only the animations of the models go by the clock (`btlFrameSteps`). Everything else, over a hundred counters in the
  battle's code and its 34 overlays, counts pictures and would run at double speed.
- So a picture in between: the corners of the same shape in two pictures that follow each other, half way. The game itself runs on unchanged. The work is in knowing which shape
  is the same one, and in leaving out what jumps (a cut of the camera, a new effect, numbers and windows).
- Its price: what one sees is one picture of the battle later (1/30 second), and twice the drawing. On the Deck a battle at 3 times the resolution takes about 10 of
  the 16.7 milliseconds there are, a Guardian at its worst 27. So it has to give way by itself when there is no time.

**The installer.** It builds the program on the player's machine, so that no code or text of the game is given away. Needed first: headers of our own in place of
Sony's (PsyQ), which a player does not have and we may not give, and a ready list of the addresses that now come from a finished build of the decompilation.
