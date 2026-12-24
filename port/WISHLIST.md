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
| Minimap, and a large dungeon map on Select | user, 2026-12-23 | **looked into, with a trial** (2026-12-24): both in the settings menu, off at first; it works, the choices below are open |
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

Looked into, with a trial that can be played: a small map in a corner and a large one on Select. How they work: `README.md`, "Maps for the player".
Everything is read from the player's own disc while the game runs; no map was drawn or corrected by hand.

**Can it be done for all maps?** Yes, in the game's own tiles. All rooms of the 118 maps that a script leads to were drawn and looked at, and compared with
the game's picture at the entrance (65, 68, 76, 94, 109, 118, 121, 122 and 126 have no such entrance and were not visited):

| maps | verdict |
|---|---|
| 79 of the 118 | good: the map shows the place as the player sees it |
| 20, 45, 55, 59 | usable. 20: the ways under the trees do not show. 45: a dark cave where the party has a small light, and the map shows all that was in the picture. 55: a stray block of tiles in two rooms. 59: forest rooms that look alike |
| 0, 1 | the world: drawn right, but the game has its Magic Map, so there is none |
| 33 of 74 to 108 | scenes of the story, where nobody walks about: no map is wanted, and the conditions of the small map leave most of it out |

- *Platforms that move* (19 and others) are not on a map: they are actors. In some maps a room is only the picture behind another one
  (18, 35, 40, 48, 57, 58); the party never walks there, so the player never sees it as a map.
- *Rooms*: each is a rectangle, and the game always knows which one the party is in. 1005 in all; 149 are no larger than one screen.
- *Floors above each other* lie in one picture, the bridge over the way below, as in the game. The tiles show it right; the arrow does not say on which floor one is.
- *Hidden ways* do not show: tiles show no more than the game's picture, and a door has a mark only when it is a strip on the ground. 2258 of those
  marks were counted; of 745 different places around one, all but 84 have a dark opening, and those of the 84 that were looked at are ways out one can see.
- *A whole dungeon as one map* cannot be had: the rooms do not lie as they join. Put together by their doors they fit in 4 of the 49 maps with five rooms or more,
  nearly in 4, and not in 41. So the large map is of one room.
- *Chests and people* are known (actors), and left out on purpose. Save points are only known by a script that opens the save screen.

**The look.** Compared small and large, at 1 x and 4 x: the game's tiles, made lighter where a place is dark, are the best at both sizes, and one
recognises the place at once. Flat shapes of the ground are clearer, but wrong in some rooms: the ground holds no jumps, platforms or what opens later. The
tiles with the rest darker have the same fault, only less visible. The trial has the tiles.

**To be decided by the user**, with the advice of the lane:

1. The look: the tiles (as in the trial).
2. Only what has been seen, not everything: yes.
3. Keep it with the save, so that it is still there tomorrow: yes, as the next step; now it lasts until the program ends or a save is loaded.
4. The large map: the room one is in (trial), or all rooms seen of the map beside each other, without how they join. The first.
5. Doors: a mark as soon as they have been in the picture (trial), or only after having gone through. The first.
6. The dark cave of 45: leave it, or show only what the light has reached. Leave it.
7. Which corner to start with when it is switched on: the upper right one. The sign of fast forward is drawn over it there.
8. A button for the large map when Select has a meaning in "Controller Config.": none for now; a key or the other stick could be a setting later.

**Keeping it with the save** (not built). A bit for each tile is 136 KB for all maps together, 4.6 KB for the largest, and packs to far less. The save itself
has to stay as the game makes it, so: a file beside the memory card with an entry for each save, found by a sum over the save's own block. Written when the
game writes a save (`port/sys/card.c` knows when one is complete), read when one is loaded. A save the file does not know, from
another emulator, starts with nothing seen, and nothing else is lost with the file. About 150 lines and a test, half of it for
copied, deleted and swapped cards.

**Not done, and small**: a different number of tiles in the small map; the world map; people or chests on it.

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
- To decide then: whether it also replaces the whirl of the special battles (wipe mode 1).
- Its switch goes into the settings menu.
