# Wish list: improvements for after the port is stable

Things the original does not have, for when steps 4 to 7 of `README.md` are done. Rules for all of them:
- each is an option, and off by default: without options the port plays as the original does;
- nothing here changes `src/` outside `#ifdef PORT`.

| wish | asked by | state |
|---|---|---|
| Quick battle transition | user, 2026-12-23 | open |

## Quick battle transition

Instead of the wipe into a battle (0.8 seconds: the picture frays or whirls and goes dark) a short fade to black, then the
battle at once. It should be as quick as the port was before it waited for the wipe; the fade is there so that the change is
not jarring.

- Where: `Btl_DrawWipe` and `Btl_IsWipeRunning` (`src/main/fld_encounter.c`), which `Btl_Enter` waits for. Loading takes no
  noticeable time, so the fade alone sets the length: start with about 8 frames (0.13 seconds) and let the user judge it.
- To decide then: whether it also replaces the whirl of the special battles (wipe mode 1).
- Needs a place for the port's own options (a settings file, a menu); there is none yet, only the command line.
