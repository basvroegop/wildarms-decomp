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
| Quick battle transition | user, 2026-12-23 | open |
| Fast forward, with the music at its normal speed | user, 2026-12-23 | open; the sound allows for it since step 5 |
| Fix for the "255 item trick", on or off | user, 2026-12-23 | open; the cause is known |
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

A button that makes the game run faster while the music goes on at its own speed. The player picks the button and the speed (2, 3,
4 times ...) in the settings menu.

- The game counts vertical blanks, and the port makes those (`port/sys/clock.c`): faster blanks make a faster game. A frame takes
  about 1 ms of the 16.7 on the server this is built on, so there is room; the pictures in between need not be shown.
- The music has a clock of its own, the samples made (`port/sys/sound.c`), so only the blanks have to change. Sound effects start
  when the game asks and play at their normal pitch. Fades of the music follow the game: twice as fast, half as long.
- Where the game keeps time with sound it should go at normal speed: the title screen (waits for the end of its track) and the
  films. In the rest of the game nothing waits for music or a voice to end; a script only waits until a track has started.
- To decide then: hold the button or switch with it, or a choice between the two.

## The "255 item trick"

A well-known fault of the original that turns one item into 255. A setting chooses between the original's behaviour and the fix.

- How players do it: have one of the item. In a battle Rudy and Jack are told to use a Heal Berry each; then Cecilia swaps the berry
  with the item in the list and defends. After the turn there are 255 of the item.
- The cause, read in the source: a command remembers the item (`cmd->action`) and its *place in the list* (`cmd->entry`). The swap
  (`src/main/btl_memberwin.c`) changes the list but not the commands that were given before. `Btl_UseItem` (`src/main/game_item.c`)
  then does what a berry does, but `Game_UseUpItem` takes one away from whatever is at the old place now: 1 - 1 = 0 for Rudy,
  0 - 1 = 255 for Jack, because a count is one byte without a sign and nothing looks whether any are left.
- The fix: `Btl_UseItem` looks up where the item is now (`Game_FindItemSlot`) before it is used, and never takes from a count of 0.
  Under `#ifdef PORT` or in `port/`.
- To be tested then: the trick with the setting on and off (`order` of the scripted player), one berry left with two who want to use
  it (what the second one does), and the mystic use of items (Force "Mystic"), which goes by the list as well.
- Decided (user, 2026-12-23): off at first, so the trick works until the player turns the fix on.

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
