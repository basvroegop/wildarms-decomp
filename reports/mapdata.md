# The map data in BIN\CDSTG.BIN

What the 127 maps consist of besides their program: the descriptor, the tables, the scripts and the
texts. The types are in `include/main/game_state.h` (`fldMap_t` and what it points at), the script
interpreter is `src/main/fld_script.c` with `src/main/fld_expr.c`, the text codes are in
`src/main/menu_text.c`. The names are invented (R7). This report describes the format only. The content is the
game's own: `tools/dk make maps` writes it from your own disc to `build/maps/`, which is never committed.

## 1. The tool

| command | what it does |
|---|---|
| `tools/dk make maps` | a listing per map (`build/maps/mapNNN.txt`) and the totals (`build/maps/summary.txt`), about 2 s |
| `tools/dk make maps M=cdstg005` | one map (also `005` or `5`) |
| `tools/dk make maps A=-c` | writes nothing, prints the coverage and the round trip per map |

It is `tools/src/mapdump.c`. The names and the order of the commands and operators come from main's tables
`scriptCmds` and `exprOps` through `config/symbols.main.txt`, the names in the comments of a listing (items,
places, characters) from your `WILDARMS.EXE`.

**How a map is read.** From every place main or the map's program can start a script, the tool follows the commands
through jumps, calls and branches. What an address operand or the program's code points at is a text or a record.
Bytes that nothing leads to are decoded as well when they read as whole commands or as one text up to the next known
byte; they are marked "not reached" and counted apart, because that is a guess. The rest stays `.byte`.

**The checks.**
- **Round trip:** the script part of the listing is assembled again from its text alone and must give the retail
  bytes: 127 of 127 maps do.
- **Script offsets:** each must lead to a command: 0 do not.
- **Coverage** of the data of all maps, from the descriptor to the program's code:

| kind | bytes | share |
|---|---|---|
| sounds (sequences and VAB heads) | 3,217,934 | 64.03% |
| texts (8693) | 724,117 | 14.41% |
| commands | 427,972 | 8.52% |
| tables | 325,172 | 6.47% |
| not reached | 291,883 | 5.81% |
| moves | 20,434 | 0.41% |
| descriptors, self-pointer words, padding, constants of the program | 18,056 | 0.36% |
| unknown | 212 | 0.00% |
| all | 5,025,780 | |

## 2. A map in the archive

An entry of CDSTG.BIN is 0x91000 bytes; entry N is map N, and entry 25 is no map.

| offset | what | loaded at |
|---|---|---|
| 0 | the program: an EXEC header of 0x40 bytes, the descriptor, the map data, the code | 0x8014F000 (resource -4) |
| 0x15000 | the graphics: a table of pointers and what it points at (colour tables, packed cells, tiles, attributes, images, animations, colour animations: the resources 200 to 499) | 0x80164000 (resource -5) |
| 0x59000 | the bodies of the map's VABs | 0x801A8000 (resource -11) |

The tool lists the pointer table of the graphics block and does not decode the block.

**The descriptor** is 18 pointers at 0x8014F040, which `Fld_LoadMapData` copies into `fldMap`:

| | member | what |
|---|---|---|
| 0 | `header` | `mapHeader_t` |
| 1 | `rects` | `mapRect_t`, one per rectangle |
| 2 | `areas` | `mapArea_t` |
| 3 | `tileAnims` | offsets of the animated tiles, 0xFFFF ends; each is a state, a tile, a count and pairs of tile and time |
| 4 | `images` | `mapImages_t`: where the images go in VRAM |
| 5 | `actorDefs` | `actorDef_t`, one per actor kind |
| 6 | `kindScripts` | a script offset per actor kind; 0 for none, 1 is not started |
| 7 | `rectScripts` | a script offset per rectangle |
| 8 | `scripts` | the offsets of the map's own scripts: 0 when the map is loaded, 1 for an item, 2 for the Guitar |
| 9 | `soundBanks` | a byte of flags: bits 0 and 1 the VABs, bit 7 the sequences |
| 10 | `sounds` | `sndSfx_t`, 0xFF ends |
| 11 | `encounterTables` | see below |
| 12 | `regions` | the world map's regions |
| 13 | `flightMask` | a byte per tile of the world map's large view (26 by 22) |
| 14 | `unk_48` | nothing reads it. guess: a second pointer to the sound bank flags; it equals `soundBanks` in 124 of the 127 maps, not in 015, 076 and 077 |
| 15 | `progRecs` | the program's effect records, in its own data, or NULL |
| 16 | `mapSoundOffsets` | words, -1 ends: where each VAB head and then each sequence starts in the next |
| 17 | `mapSoundData` | the VAB heads and the LZSS sequences |

**Separators.** Between the tables stand words that hold their own address. The pointer of an empty table
points at such a word; a NULL occurs too. They also occur between the scripts.

**Counts.** Most tables have none:
- `kindScripts` has as many entries as `actorDefs`.
- `rectScripts` and `scripts` end where the next table or the first script starts. In maps 045, 049, 050, 057, 077,
  084, 087, 091, 096, 106 and 111 `rectScripts` has fewer entries than the map has rectangles. A script that calls the
  rectangle's script in one of the rest would run from a wrong offset. The tool does not check whether one can.

**Encounters.** On most maps `encounterTables` is a pointer per rectangle to an `encounterSet_t`: a rate, a
backdrop and battle numbers, -1 ends. On the world maps (`worldMode` not 0) it points at two tables, on foot and in
a vehicle, each with a set per region. `regions` then points at two lists of `mapRegion_t`. The first region the
leader stands in counts, and the last one covers the whole map. Copies of that last one fill the list up.

## 3. Scripts

A script is a row of commands: an opcode byte and its operands, without alignment. A script offset is 16 bits and
counts from 0x80140000; one below 0xF000 is 0x10000 higher (`Fld_MapPtr`).

Operands: `b` a signed and `B` an unsigned byte, `w` a signed and `x` an unsigned halfword, `t` 24 bits, `o` a script
offset, `e` an expression, `s` a text, `a` an actor. An actor is a halfword: a kind, 0 for the party, -1 for the
script's own actor, a lower one for a script variable. Halfwords are little-endian.

| op | command | operands |
|---|---|---|
| 00 | Return | from a call; ends the script when there is none |
| 01 | Call | `o`; 0xFFFE is the script of the current rectangle |
| 02 | End | |
| 03 | PlaceTextBox | `B` place; place 3 adds `x` flags and `w w w w` x, y, w, h |
| 04 | CloseTextBox | (05 is its waiting stage and occurs in no script) |
| 06 | Text | `s` (07 is its waiting stage) |
| 08 | Let | `e e`: the target and the value (section 4) |
| 09 | Jump | `o` |
| 0A | Break | `o`: leaves a loop |
| 0B | If | `e o`: goes to `o` when `e` is 0 |
| 0C | While | `e o`: the same, and keeps the loop on the loop stack |
| 0D | GoTo | `B` kind, `x x` place, `b` direction. Below 0x80 the kind is a map; 0xFC, 0xFD and 0xFE add `b`, an area |
| 0E | Wait | `w`: above 0 a number of frames, else what to wait for; -4, -7, -13 and -14 add `a` |
| 0F, 10 | ShowActor | `a`: shows or hides it |
| 11 | PlaceActors | `a w w b b w b`: place, direction, layer, animation, state; -1 keeps one |
| 12 | Animate | `a w B` |
| 13 | Moves | `a` and moves (section 5) |
| 14 | Screen | `b` effect: 0 and 1 a fade; -1 a colour fade, `B` 8 times; -3 a scroll, `w w w`; -5 a shake, `B B`; -10 and -11 the view's move and turn, `b b b`; -12 the map's tint, `B B B w B`; -15 the clip window, `w w b` |
| 15 | Encounter | `b` backdrop, `w` battle, `B` wipe, `t` music |
| 16 | OpenMenu | `b` screen (`MSCREEN_*`), below 0 the party menu; 8 and 9 add `B`, 2 adds `B B`, 3 adds item numbers, 0xFF ends |
| 17 | MapProgram | `b`: starts an effect of the map's program |
| 18 | CallCode | a 32-bit address in the map's program |
| 19, 1D | Tint | `a b`; -1 adds `B B B` |
| 1A | Tiles | `B`: 0xFF copies tiles, pairs of `x`, 0xFFFF ends; 0xFE loads images, records of `x` and two rectangles, 0xFFFF ends; else a state for the animated tiles that follow, 0xFF ends |
| 1B | MoveActor | `a b w w w w` |
| 1C | BreakActor | `a B` |
| 1E | SetTarget | `a w w` |
| 1F | Window | `b w`; not 0 adds `w` 5 times |
| 20 | Timer | `w w w w o`: from minutes and seconds to minutes and seconds, and the script at the end (0 for none) |
| 21, 22 | Sound, Music | `t` |
| 23 | Vehicle | `b` vehicle, `b` state; a state of 0 or more adds `b w w b` |
| 24 | Ending | |
| 25 | SetEntrance | `x x b`: where the Escape spell goes |
| 26 | Nop | in no script |
| 27 | Restart | |
| 28 | AnimTile | `B B` |

## 4. Expressions

Prefix notation: an operator byte, then its operands. A comparison gives -1 or 0, Not gives 1 or 0.

| byte | operator |
|---|---|
| 00 to 05 | Eq, Ne, Gt, Ge, Lt, Le |
| 06 to 09 | And, Or, Xor (bitwise), Not (one operand) |
| 0A to 0E | Add, Sub, Mul, Div, Mod |
| 10 | Const: a signed halfword |
| 11 | Result: the result of the last command that gives one |
| 12 | Rand |
| 13 | Var `e`: a script variable; number -20 to -1 is variable 0 to 19 |
| 14 | Flag `e`: a game flag; -1 and -2 are the `showFlag` and `hideFlag` of the script's actor |
| 15 | Addr: a halfword, an address in the map data (a text) |
| 20 | PartySize |
| 21 | Gella |
| 22 | Party `e`: whether the character is in the party |
| 23, 24, 25 | Level, Exp, CharFlags `e` of a character |
| 26 to 2A | Item, Spell, Arm, FastDraw, Tool `e`: how many or whether the party has it |

0F, 16 to 1F are empty. Le, Xor, Div, Level and Exp are in no script that the tool reaches.

As the target of Let, Item, Spell, Arm, FastDraw and Tool read two expressions: -2 and a number takes one away,
anything else adds it. Party reads a second one after -1 (joins) and -2 (leaves).

**The script variables** are the 128 words of `scriptBlock_t`. What the scripts of all maps show:

| variables | member | use |
|---|---|---|
| 0 to 19 | `vars` | message arguments and work variables, in every map |
| 20 to 48 | `mapVars`, `mapVars30` | the current map's own. No map reads one that it does not write itself, and one number is a switch in one map and a counter or an actor kind in another. No script uses 47 and 48; the program of map 046 does |
| 49 | `arrival` | a map sets it just before the world map is loaded; the world map places the leader and the vehicle by it and clears it |
| 50 | `entrance` | the world map sets it before a map with two entrances; that map chooses its Escape place by it and clears it |
| 52 | `scene` | set just before maps 74, 78 and 127 are loaded, which play the scene of that number and clear it |
| 53 to 80 | `walkOnly` to `bestTimes` | as main's code shows |
| 81 to 96, 110 to 114 | in `scriptBlockExt_t.unk_144` and past it | partly kept from map to map. Not worked out |
| 100 to 106 | `wonMap` to `breakScriptForced` | as main's code shows |

The names `arrival`, `entrance` and `scene` rest on the scripts alone: main's code reads none of the three. That
`mapVars30` is an array of its own rests on the bytes of `Map_StepPlaceFall` (maps 027, 029, 117), which index it
from variable 30.

## 5. Moves

The moves of an actor are steps of two bytes. In the first, the low nibble is the direction (0 to 7: north, north
east and so on, clockwise; bit 3: stand still) and the high nibble the way it faces (0 to 7; 8 keeps it). The second
is the number of frames. With 15 in the high nibble three bytes follow: flip, animation, entry. 0xFE starts again,
0xFF ends.

The leader's moves have two more: 0xFD switches the leader's `BODYF_SOLID`, 0xF0 and a byte sets the mode.

## 6. Texts

A text is ASCII with some Shift-JIS (a first byte of 0x81 to 0x9F or 0xE0 to 0xFC takes a second). It ends at 0,
0xFD, 0xFE or 0xFF. Bytes below 0x20 are codes; the digits after one are ASCII. `n` is the number of a message
argument.

| code | what |
|---|---|
| 1 to 4 `n` | argument n as a string, a signed, an unsigned and a hexadecimal number |
| 5 `n` | the name of character n itself, no argument; 4 and up: the first one of the party |
| 6, 7, 10 `n` | the name of the item, the spell, the tool in argument n |
| 8, 9, 11 `n` | the icon with the number in argument n: from the item icons, from 0x100 on, from 0x200 on (the tools) |
| 12, 13, 15 | clear the box, a new line, scroll one line |
| 14, 20 | the small font |
| 16 | wait for a button |
| 17 `d` | colour |
| 18 `ddd` | a sound |
| 21, 22 `dd` | the speed, a wait |
| 23, 27 | the end; 27 without the command waiting |
| 24, 25 | switch the shadow bits |
| 26 `d` | the end of a question with two answers; d is the one the cursor starts at, 0 in every map |

## 7. What is unknown

- **212 bytes** that nothing points at. Map 017: 140 bytes with the shape of an encounter table that the descriptor
  does not name. Map 000: 64 bytes, spare regions and an encounter set without a pointer. Map 012: 8 bytes behind
  the descriptor, a second copy of its two sound pointers.
- **Not reached, 291,883 bytes:** most of it is a block of some 3000 bytes of common scripts and texts that many maps
  carry and do not use.
- **`mapRect_t.unk_F`** is copied and never read.
- **The sounds** are counted as a whole; the VAB heads and the LZSS sequences are not decoded.
- **The graphics block** at 0x15000 is not decoded.
- **The script variables 81 to 96 and 110 to 114.**
