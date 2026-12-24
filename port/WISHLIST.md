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
| Button symbols: PlayStation, ABXY, Nintendo, ... | user, 2026-12-23 | **done** (2026-12-24): also the Steam Deck's, the keyboard's and "Automatic", in the settings menu; Nintendo's own controllers go by their letters; not tried with real controllers yet |
| Quick battle transition | user, 2026-12-23 | **done** (2026-12-24): a fade to black of 8 frames, in the settings menu |
| Fast forward, with the music at its normal speed | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first; on R2 (user, 2026-12-24) |
| Fix for the "255 item trick", on or off | user, 2026-12-23 | **done** (2026-12-24): in the settings menu, off at first |
| Minimap, and a large dungeon map on Select | user, 2026-12-23 | **done** (2026-12-24): both in the settings menu, off at first, with three looks to choose from |
| Chests, people and a trail on the maps | user, 2026-12-24 | **done** (2026-12-24): three lines in the settings menu, off at first |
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

- Decided (user, 2026-12-24) and done: on Nintendo's own controllers A, on the right, says yes and B goes back, as on their own console. All others go by the
  places, also with Nintendo's symbols chosen for them, and the letters follow what is really pressed.

## Fast forward

Done: 2, 3 or 4 times as fast, with a button to hold or to switch with. How, where it stays at normal speed, and what it does to the time played: `README.md`,
"Fast forward".

- Decided (user, 2026-12-24) and done: the button on a controller is R2; the right stick and pressing one of the sticks can be chosen. What R2
  does in the original, and what is lost, is in `README.md`: only a page down in lists, and a meaning given to it in "Controller Config.".
- Proposed, not built: R2 turns the page while a window with a list is open, and is fast forward's everywhere else. Then nothing is lost but the
  fast forward in lists. It needs a list of the windows that turn pages, and a rule for a button that is held while one opens.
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

Done: a small map in a corner and a large one of the room on Select, in three looks, with what has been seen kept beside the memory card, and
with marks for chests, people and the last steps for who wants them. How they work: `README.md`, "Maps for the player".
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
- *Chests and people* are known (actors), and are marked when the player asks for it. Save points are only known by a script that opens the save screen.

**The look.** Compared small and large, at 1 x and 4 x: the game's tiles, made lighter where a place is dark, are the best at both sizes, and one
recognises the place at once. Flat shapes of the ground are clearer, but wrong in some rooms: the ground holds no jumps, platforms or what opens later. The
tiles with the rest darker have the same fault, only less visible. In 19 rooms more ground is found now than in the trial; the rest joins when the party stands on it.

**Decided by the user** (2026-12-24):

1. The look: the player chooses. The game's picture is the default, the ground alone and the rest darkened are the others.
2. Only what has been seen.
3. It is kept with the save, in a file beside the memory card.
4. The large map shows the room one is in.
5. The small map is offered in the upper right corner first, and the corner can be chosen; with that one the sign of fast forward goes to the upper left.
6. Chests and people can be marked, both off at first.
7. A trail of the last steps, off at first: for after a battle, when one no longer knows where one came from.

**Left as it was**: a door has its mark as soon as it has been in the picture; the dark cave of 45 shows all that was in the picture; when Select has a
meaning in "Controller Config." there is no button for the large map (a key or the other stick could be a setting later).

**Not done, and small**: a different number of tiles in the small map; the world map.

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
