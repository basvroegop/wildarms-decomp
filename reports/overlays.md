# Overlays and data files of SYS\ and BIN\ (Wild Arms USA, SCUS-94608)

What every file in `SYS\` and `BIN\` is, where the game loads it, and which of them are code. Each code
overlay is a module with its own byte gate (`config/<m>.yaml`, `config/checksums.sha1`). Data files are not
modules. The EXEs (`EXE\`) are the modules main, boot and opening (AGENTS.md, section 6 item 4). `IXA\` (XA
audio) and `STR\` (movies) are outside this report.

**Unit names.** Since lane 134 (2026-12-22) the units have invented names (`btl_fx_*`, `btl_guardian_*`,
`map_*`, `card_*`); before, a unit was called after the offset of its text. The parts that log a lane ("Part
6" ..) and the appendix keep the offsets; `reports/units.md`, section 12, converts them.

**Open functions.** The logs call functions "parked" or "still open" as they stood then. What is open now stands in
`reports/open.md`.

Status after this lane: 165 byte gates OK after `rm -rf build asm && make split && make -j12 check`.

## 1. How it was determined

- **File ids.** SCUS_946.08 holds the file table at 0x800114B0: `struct { u8 dir, ext, ?, ?; char *name; }`,
  one entry per file id, with the directory names `\EXE\ \SYS\ \BIN\ \IXA\ \STR\` and the extensions
  `.BIN .EXE .STR .IXA .OVR` just before it. Main looks files up by id: func_80023220 (cd_file) points
  D_800D2EA4 at id 0, D_800D2EEC at id 2, D_800D2EB8 at id 16, D_800D2EA0 at id 17 and D_800D2EDC at
  id 23. The CD positions of the ids are the CdlLOC table at 0x80011020, which boot fills in.
- **Loaders.** Each file was followed from its id to the read call (func_8002356C in cd_file, the read state
  machine Btl_StepRead in btl_main), its destination and size. The destination buffers are the fixed
  blocks of Sys_GetResource (sys_res): block -1 0x80164000, -2 0x8013F000, -3 0x801A8000, -4 0x8014F000,
  -5 0x80164000, -6 0x801C8000, -7 0x801A7FFC, -11 0x801A8000 (sys_res .sdata).
- **Load addresses, checked in the data.** Every resource file starts with a table of absolute pointers
  into its own load address (for example SY0.BIN: 0x80164100, 0x80164F00, ...), which confirms the
  address the loader gives.
- **Code or data.** Code markers were counted per file: `jr $ra` words, `addiu $sp,$sp,-n` prologues, and
  `sw $ra,n($sp)` words. Compiled code has many of each. Random data has roughly one `jr $ra` per 4G
  words and one prologue per 128K words. CH_*.BIN is LZSS-packed (func_80064DA8, sys_lz) and was counted
  after unpacking it with the same algorithm.
- **Calls from main.** These are the `jal` targets in main outside main, the function pointers main passes
  as callbacks (constants into 0x8017C000), and the BIOS `Exec` calls on a loaded header.
- **Libraries.** The overlay images were matched against the public PsyQ signature set
  (`lab313ru/psx_psyq_signatures`, all versions), the way main's libraries were identified.
- **Shared code.** Each function was hashed with its relocated operands masked (the `j`/`jal` targets and
  the `%hi`/`%lo`/`%gp_rel` immediates), then compared across all modules.

## 2. Summary

| id | file | kind | loaded at | bytes loaded | loader (main) | module(s) |
|---|---|---|---|---|---|---|
| 2 | SYS\SY0.BIN | data (resource table) | 0x80164000 (block -1) | 0x51000 | Sys_LoadSyBin (fld_load) | - |
| 3 | SYS\SY1.BIN | data (resource table) | 0x80164000 (block -1) | 0x5B000 | Sys_LoadSyBin, when attractMode is set | - |
| 4 | SYS\PC0.BIN | data (resource table) | 0x8013F000 (block -2) | 0xCC00 | Sys_LoadPcBin (fld_load) | - |
| 5 | SYS\PC1.BIN | data (resource table) | 0x8013F000 (block -2) | 0xCC00 | Sys_LoadPcBin, when attractMode is set | - |
| 6 | SYS\UT0.OVR | **code** | 0x801B0000 | 0x10800 (file 0xFA20) | Menu_EnterOverlayScreen (sys_res) | ut0 |
| 7 | SYS\UT0.BIN | data (resource table) | 0x801A8000 (block -3) | 0x7000 | Sys_LoadUtBin (sys_res), which 0 | - |
| 8 | SYS\UT1.BIN | data (resource table) | 0x801A8000 (block -3) | 0x2000 | Sys_LoadUtBin, which 1 | - |
| 9 | SYS\UT2.BIN | data (resource table) | 0x801A8000 (block -3) | 0x2000 | Sys_LoadUtBin, which 2 | - |
| 10 | SYS\OP0.BIN | data (image data) | 0x80080000 | 0x40000 | OPENING.EXE func_80143C8C (not main) | - |
| 11-15 | SYS\CH_R/Z/T/S/H.BIN | data (LZSS-packed) | 0x801A7FFC (block -7), unpacked to 0x801C8000 (block -6) | 0x16000 | Sys_LoadChBin (fld_load) | - |
| 16 | BIN\CDSTG.BIN | **code** + data, 128 entries of 0x91000 | 0x8014F000 (block -4 / -5) | 0x91000 | Fld_SeekMap, Fld_ReadMap, Fld_MoveMap (fld_load) | cdstg000-cdstg127 (not 025) |
| 17 | BIN\CDFLR.BIN | data, 67 entries of 0x3A000 | 0x80183000 | 0x3A000 | Btl_LoadFile state 1 (btl_main) | - |
| 18 | BIN\CDPL00.BIN | data (resource table) | 0x801A3000 | 0x2D000 / 0x35800 | Btl_LoadFile states 2, 5, 20, 50 | - |
| 19 | BIN\CDPL01.BIN | data (resource table) | 0x801A3000 | as CDPL00 | the same states, when D_8010E004 is set | - |
| 20 | BIN\CDEN.BIN | data, 420 entries of 0x47800 | 0x801D0000 / 0x801D0800 | 0x20000 + 0x27800 | Btl_LoadFile states 3, 4, 30, 40 | - |
| 21 | BIN\CDGD.BIN | **code** + data, 21 entries of 0x2D000 | 0x801A3000; first 0x2000 copied to 0x8017C000 | 0x2D000 | Btl_LoadFile state 6, Btl_PartySummon (btl_party) | cdgd00-cdgd20 |
| 22 | BIN\CDEF.BIN | **code**, 13 entries of 0x7000 | 0x8017C000 | 0x7000 | Btl_LoadFile state 7 | cdef00-cdef12 |

So there are 165 code modules for the overlays: 1 + 13 + 21 + 127. In each of them the
signature set finds at most one library object (NONE2.OBJ in the CDSTG programs). The overlays reach
libraries and game services through WILDARMS.EXE, not through their own copies.

## 3. SYS\UT0.OVR: module ut0 (part 1)

- **Load:** Menu_EnterOverlayScreen (sys_res) reads 0x10800 bytes of file id 6 (`sysFileIds[4]`) to
  ut0Buffer (= 0x801B0000). On the PCsim host it reads the file of the same name from directory "UT0".
  Then it calls Menu_EnterScreen.
- **Layout:** there is no header. The file is .rodata, .text and .data from offset 0, 0xFA20 bytes in all.
  It links against WILDARMS.EXE: calls and data outside the overlay are main's symbols
  (`build/symbols.main_ext.txt`).
- **Contents:** the memory cards' file screen and save screen, and the two editors, of the menu icons
  and of the windows' frame. A map with the groups and suggested files is in reports/units.md, section 5.
  Its strings include the default spell and character names (`defaultSpellNames`, `defaultCharNames`)
  and the save-file names `bu%02X:BASCUS-94608WILDARM%X`.
- **Units:** five, from the rodata breaks (reports/units.md, section 1). Their rodata starts at 0x0, 0x338,
  0x620, 0x7C8 and 0x964; the text cuts are at 0x9AC, 0x20A0, 0x5A48, 0x8794 and 0x9E5C. The rodata starts
  are certain. Each text cut is placed just before the unit's first rodata user, so the functions between
  the previous unit's last user and that point can belong to either side. The .data at 0xE23C is not
  attributed yet.
- **Entry points main calls:** 16 `jal` targets in four groups of four, one of each per screen
  (`MSCREEN_CARD_FILES`, `MSCREEN_CARD_SAVE`, `MSCREEN_ICON_EDITOR`, `MSCREEN_WINDOW_EDITOR`):

  | menu_screen | file screen | save screen | icon editor | window editor |
  |---|---|---|---|---|
  | Menu_EnterScreen | Card_OpenFileScreen | Card_OpenSaveScreen | Menu_OpenIconEditor | Menu_OpenWindowEditor |
  | Menu_LeaveScreen | Card_CloseFileScreen | Card_CloseSaveScreen | Menu_CloseIconEditor | Menu_CloseWindowEditor |
  | Menu_ScreenInput | Card_FileScreenFrame | Card_SaveScreenFrame | Menu_IconEditorFrame | Menu_WindowEditorFrame |
  | Menu_DrawScreen | Card_DrawFileScreen | Card_DrawSaveScreen | Menu_DrawIconEditor | Menu_DrawWindowEditor |

  Sys_ReadPads (sys_pad) calls Card_PollEvents as well. All 17 are in `config/symbols.ut0.txt` and
  `config/symbols.main.txt`.
- **Libraries:** none (`config/original_asm.ut0.txt`). Every libapi/libgpu/libc call (`_card_*`,
  `open`/`read`/`erase`, `TestEvent`, `SetPolyFT4`, `sprintf`, ...) goes to WILDARMS.EXE's copy.
- **Build flags (2026-11-28):** `-G0`, like the battle overlays (Makefile, `build/ut0/%.o: GSIZE := 0`).
  None of the 47 functions addresses anything through `$gp` (0 of ~16000 instructions; main has
  ~2300), while its small initialised data (the word cardEvent, the halfwords cardEventsOpen and
  eraseTries on) sits in its .data and is reached with `lui`/`addiu`, where `-G8` would give it a
  .sdata of its own.
- **Source lineage:** the memory card layer follows the PsyQ card samples: the eight events
  SwCARD/HwCARD x IOE/ERROR/TIMOUT/NEW of `sample/old/ETC/CARD/CARD.C` (Card_OpenEvents,
  Card_CloseEvents), its `_clear_event`/`_card_event_x` (Card_ClearEvents with UnDeliverEvent as in
  `addons/etc/CARD/MAX/CARD.C`, Card_WaitHwEvent), and the kanji sample's `ascii2sjis` (Card_AsciiToSjis,
  the int-returning `sample/kanji/ASC2SJIS/ASC2SJIS.C`, statement for statement; its two tables are
  asciiTable/asciiKTable). They are compiled into the overlay, not library objects.
- **Calls without a prototype:** UT0's source had no prototype of Gfx_LoadImage/Gfx_StoreImage (game_save)
  in scope: 12 functions pass lhu-loaded halfwords and computed ints unextended into their s16
  parameters.
- **Unit evidence found while matching:**
  - Card_SaveScreenFrame (unit card_savescreen by its jump table at 0x638) loads "bu%02X:" and "bu%02X:*.*"
    from card_files's rodata (0x354, 0x35C), and card_savescreen's own rodata has no copy. Either card_files
    defines them as named const arrays that card_savescreen declares, or the card_files/card_savescreen cut is
    wrong; the jump-table order (card_files's at 0x378-0x620, then card_savescreen's strings at 0x620)
    supports the cut, so the arrays are the likelier reading.
  - The .data table defaultSpellNames (the 64 spells' names, Card_CopyNames) points at card_events's rodata strings
    (0x0-0x2EC), so the first .data object belongs to unit card_events.
- **Shared code:** Card_ForgetEvents, 0x10 bytes. Its masked bytes equal SsSetStereo/_SsVmDamperOff in
  main, boot and opening, but it is only a two-instruction store and is not a library copy.
- **Progress:** all 47 functions matched under the rules. The .data is still assembly.
- **Placeholders left (lane 133):** the two empty functions without a caller (`func_801B5A40`,
  `func_801B9E54`) and four words that are set and never read (`D_801BF3F8`, `D_801BF3FC`, `D_801BF400`,
  `D_801BF404`).

## 4. BIN\CDEF.BIN: modules cdef00-cdef12 (part 1)

- **Load:** Btl_LoadFile (btl_main), state 7, reads entry effectOverlay (0x7000 bytes at 0x7000 * n) whole to
  0x8017C000.
- **Layout:** no header. Each entry is rodata, text and data from 0x8017C000.
- **Size per entry** (offsets of the .data / of the stale tail):

  | entry | .data | stale tail |
  |---|---|---|
  | 00 | 0x44A8 | 0x4570 |
  | 01 | 0x4C68 | 0x4D14 |
  | 02 | 0x4AFC | 0x4BA4 |
  | 03 | 0x634C | 0x6480 |
  | 04 | 0xA40 | 0xA94 |
  | 05 | 0x5464 | 0x5CB0 |
  | 06 | 0x1E34 | 0x1E58 |
  | 07 | 0x3CAC | 0x3EDC |
  | 08 | 0x3974 | 0x39D8 |
  | 09 | 0x4B10 | 0x4BB8 |
  | 10 | 0x36DC | 0x3718 |
  | 11 | 0x1708 | 0x1734 |
  | 12 | 0x1CD0 | 0x1CF4 |
- **The stale tail:** the rest of each 0x7000 slot holds stale bytes of an earlier, larger image left in
  the archive builder's buffer: code that starts in the middle of a function. The module carries it as a
  `bin` subsegment.
- **Units:** one per entry, except cdef08 (text cut at 0x30AC), from the rodata breaks. cdef02 was cut at
  0x34A0 until lane 77: its pad word at 0x34 is the 8-alignment of a jump table within one object.
- **Entry points main calls:** main calls these at 0x8017C000 directly:
  - from Btl_PartyAim (btl_party): func_8017C000, Btl_FxFuryShot (0x8017C0B4) and Btl_FxMystic (0x8017C170);
  - from Btl_ArmWildBunch (btl_armcmd): Btl_FxWildBunchStart (0x8017CE20), Btl_FxWildBunch (0x8017CEB0) and
    Btl_FxWildBunchSpray (0x8017CFD0).

  The battle command handlers in btl_armcmd to btl_itemcmd also pass constants into 0x8017C000 as
  callbacks (`config/symbols.main.txt`, "Battle overlays"). Main refers to 80 distinct addresses there.
  Each of them is a function start in at least one CDEF or CDGD module:

  | module | addresses | module | addresses |
  |---|---|---|---|
  | cdef01 | 5 | cdef07 | 14 |
  | cdef02 | 6 | cdef08 | 14 |
  | cdef03 | 2 | cdef09 | 13 |
  | cdef04 | 4 | cdef10 | 12 |
  | cdef05 | 3 | cdef11 | 5 |
  | cdef06 | 10 | cdef12 | 8 |

  14 of cdgd00-cdgd20 hold 1 to 3 each. The overlays are effect programs with a common calling convention, and
  which entry is loaded decides which addresses are valid. 0x8017C654 was long listed here as no function
  start: it is cdef06's empty Btl_FxSheriffWhop, which btl_itemcmd calls for the Sheriff Whop.
- **Libraries:** none.
- **Shared code:**
  - cdef00-cdef03 share a set of functions: 0x40, 0x4C, 0x100 and two 0x1C4-byte functions, and in cdef00
    and cdef02 a 0x4EC-byte one.
  - cdef05/cdef09, cdef05/cdef12 and cdef03/cdef08 each share one function.
  - Nothing is shared with main except 0x20-byte call wrappers whose masked bytes are generic.
- **Progress:** 6 of 363 functions in C (the empty functions).

### What cdef00-cdef12 serve, and their names (naming rounds 128 and 129, 2026-12-22)

All names are invented (R7). **Which skill an entry serves is strong evidence:** main's action files name the
entry (actionFiles_t.ids[0], by action), btl_armcmd's armCmds, btl_fastdrawcmd's fastDrawCmds,
btl_spellcmd's spellCmds, btl_itemcmd's itemCmds, btl_enemycmd's enemySkillKinds and btl_party's Btl_PartyAim name the callbacks, and
armNames, fastDrawNames, spellNames, itemNames, enemySkillNames and the Force texts name the skill. **What a
helper does is behaviour only**: Scatter, Glow, Spray, Models, SkyBeam, CirclingOrbs, StretchIn (cdef00-03);
Aura, Motes, Spread, Swell, Gather, Sparkle, Coil, RiseRing, TargetLight, BlastRise, FreezeModel, FlashRing
(cdef06-11); and in cdef05, where one kind serves many skills, Attack, Ailment, Magic, Bolt, Blast, Missile,
Beam, Breath, Fireball, Invert. The tables below give each address less 0x80100000.

| entry | kinds | serves |
|---|---|---|
| cdef00 | 900-903 | ARMs 0-3: "Hand Cann.", "Prism Ray", "Rocket L.", "Twin Orbs" |
| cdef01 | 1400-1406 | ARMs 4-7: "Bazooka", "Phaser", "Wild Bunch", "Arch Smash" |
| cdef02 | 1000-1006 | Fast Draws 0-7: "Psycho Crack", "Sonic Buster", "Meteor Dive", "Trickster", "Heal Blade", "Divide Shot", "Blast Charge", "Slash Rave" |
| cdef03 | 1301-1305 | Fast Draws 8-15: "Soul Breaker", "Guilty Blade", "Magnum Fang", "Shadow Bind", "Phazer Zapp", "Cosmic Nova", "Void", "Trump Card"; enemy skills 136 "Guilty Blade!" and 137 "Magnum Fang!" |
| cdef04 | 300-302 | Force commands "ARM Lock On", "Fury Shot", "Mystic" (also loaded for "Accelerator" and "Sonic Vision", which run main's Btl_ForceRings) |
| cdef05 | 800-813 | most enemy skills (enemySkillKinds), from "Brutal Attack!", "Poison!" and "Megid Flame!" to "EM Laser!", "Crimson Storm!" and "Negative Rainbow!" |
| cdef06 | 200-204 | the battle items: the berries, Magic Carrot, Revive Fruit, Full Revive, the cures, Nectar, Ambrosia, Bullet Clip (items 0-13, 15, 16, 25); an empty function for the Sheriff Whop |
| cdef07 | 400-409 | spells on allies: "Shield", "Protect", "Suction", "Hide", "Revive", "Heal", "Field", "Dark Blow", "Light Blow", "Rage", "Reflect", "Air Screen", "Quick" and their stronger ones; also what Btl_LoadDefaultEffects loads |
| cdef08 | 500-507 | spells on enemies: "Break", "Arm. Down", "Slow Down", "Sleep", "Analyze", "Freeze", "Dispell", "Prison", their stronger ones and the ailments; enemy skills of rocks ("Stardust!") and ice ("Blizzard Breath!") |
| cdef09 | 1100-1110 | spells on enemies: "Flash", "Blast", "Flame", "Confusion", "Valkyrie", "Spark", "Silence", "Vortex" and their stronger ones; enemy skills "Death Wing!", "Flash Bomb!" |
| cdef10 | 600-609 | spells on allies: "Life Guard", "Hyper", "Hi-Revive", "Hi-Heal", "Restore", "Counter Up", "Anti Magic", "Bomb", "Soul Guard", "Lock State" and their stronger ones |
| cdef11 | 700-705 | spells on enemies: "Saint", "Glow Blast", "Hi Saint", "Life Drain", "Banish", "Hi Vanish"; enemy skill "Body Power Steal!" |
| cdef12 | 1200-1203 | spells on enemies: "Rainbow", "Hi Rainbow", "Darkness", "Dark Ray", "Hi Dark", "MP Drain", "Lucky Shot", "Best Shot"; enemy skills of darkness ("Evil Quasar!", "The 7th Moon!", "Graviton!", "Resonance Wave!") |

**The naming pattern**, for the other effect overlays:

| form | meaning |
|---|---|
| `Btl_Fx<Skill>[Part]` | an effect of a skill that main (or another effect) starts, by the skill's own name; parts Start, Muzzle, Gather, Hit, Blast, Spray, Ring; `Btl_FxEnemy<Skill>` for an enemy skill |
| `Btl_SpawnEffects` | the spawner: starts the records the static `spawn` (btlSpawn_t) describes; `Btl_Spawn<Name>` fills it for `FXKIND_<NAME>`; `Btl_SetSpawn*`, `Btl_SetObj*` set what it or the handlers read |
| `Btl_Effect<Name>` | the handler of `FXKIND_<NAME>` in cdefNNEffectFns, as main's own Btl_Effect* |
| `Btl_Step<Mode>`, `Btl_Move<Mode>` | the two halves of a mode `MODELS_<MODE>` of Btl_EffectModels: at the end of each leg (1 while the entry lives), and on the frames in between (FXF_MOVE) |
| `Btl_PlaceMove`, `Btl_TurnAlongMove[Neg]`, `Btl_ScatterMove`, `Btl_SetSprayMove` | helpers on an entry's btlMove_t |
| `FXKIND_CDEFnn` + n, `FXF_*` | main's bases of the kinds and the flags several overlays read (`btl_local.h`); an overlay's header has its own kinds, modes and private flags (`SPRAYF_*`, `GLOWF_*`, `MODELSF_*`) |
| `Btl_Fx<Skill>Start`, `Btl_Fx<Skill>`, `Btl_Fx<Skill>Hit` | the first, second and last callback of a skill with more than one (cdef08 "Sleep", "Dispell"; cdef09 "Flash") |
| `Btl_Run<Skill>Spell` | a whole command handler that lives in the overlay, as main's own Btl_Run*Spell (cdef07 "Blow", cdef08 "Analyze", "Prison", cdef09 "Valkyrie") |
| `Btl_FxEnemy<Family>` | a callback of an enemySkillKinds record that serves many skills, by what they share |
| `Btl_Spawn<Name>` | in an overlay without the spawner: starts `FXKIND_<NAME>` itself, for the callbacks that share it |

Further rules of the pattern:
- A function that several overlays carry has one name in all of them (Btl_EffectHeal, Btl_EffectTargetLight,
  Btl_FxRainbowHit, ...), also where only a CLUT row differs.
- A name must not equal a function of main at another address: the module's symbols include main's, and the overlay
  silently loses the function (the gate fails, one function fewer in `make progress`). So cdef08 has Btl_EffectRiseRing
  (main has Btl_EffectRise) and cdef11 Btl_EffectAwakenCopy (main has its byte twin Btl_EffectAwaken).
- A kind that no skill and no caller reaches keeps `func_`, starter and handler, unless it is a copy of a named one.

**cdef00** (`src/cdef00/btl_fx_arm1.c`)

| group | functions |
|---|---|
| The spawner and its settings | 7C070 Btl_SpawnEffects, 7C598 Btl_SetObjColorMatrix, 7C610 Btl_SetSpawnScale, 7C650 Btl_SetSpawnTurn, 7C690 func_8017C690, 7C6DC Btl_PlaceMove |
| The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) | 7C7DC Btl_SpawnScatter, 7C8AC Btl_SpawnGlow, 7C980 Btl_SpawnSpray |
| The ARMs' effects | 7CA40 Btl_FxHandCannon, 7CC10 Btl_FxShotHit, 7CC70 Btl_FxPrismRayMuzzle, 7CD4C Btl_FxPrismRay, 7CF30 Btl_FxRocketLauncher, 7D110 Btl_FxTwinOrbs, 7D204 Btl_FxCirclingOrbs |
| Turning models and scattering moves | 7D2EC Btl_TurnAlongMove, 7D4B0 Btl_TurnAlongMoveNeg, 7D674 Btl_ScatterMove |
| The shared effects' handlers | 7D7F0 Btl_EffectScatter, 7DCDC Btl_EffectGlow, 7E1FC Btl_SetSprayMove, 7E4E0 Btl_EffectSpray |
| The steps of the models (FXKIND_MODELS) | 7E758 Btl_StepPrismRay, 7E9D8 Btl_MovePrismRay, 7EA28 Btl_StepRocket, 7EB90 Btl_MoveRocket, 7ED20 Btl_StepTwinOrbs, 7F4D8 Btl_MoveTwinOrbs, 7F7A0 Btl_StepCirclingOrbs, 7F940 Btl_MoveCirclingOrbs |
| The models' handler | 7FAF4 Btl_EffectModels |
| .data | 804A8 objColorMatrix, 804C8 objBackColor, 804CC lightBackColor, 804D0 spawnScale, 804E0 spawnTurn, 80508 rocketSwaysX, 80520 rocketSwaysY, 80548 spawn, 8056C modelsFrames |

**cdef01** (`src/cdef01/btl_fx_arm2.c`)

| group | functions |
|---|---|
| The spawner and its settings | 7C08C Btl_SpawnEffects, 7C5B4 Btl_SetObjColorMatrix, 7C62C Btl_SetSpawnScale, 7C66C Btl_SetSpawnTurn, 7C6AC func_8017C6AC, 7C6F8 Btl_PlaceMove |
| The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) | 7C7F8 Btl_SpawnScatter, 7C8C8 Btl_SpawnGlow, 7C99C Btl_SpawnSpray |
| The ARMs' effects | 7CA5C Btl_FxBazooka, 7CC50 Btl_FxBazookaBlast, 7CDC0 Btl_FxShotHit, 7CE20 Btl_FxWildBunchStart, 7CEB0 Btl_FxWildBunch, 7CFD0 Btl_FxWildBunchSpray, 7D05C Btl_FxSkyBeam, 7D178 func_8017D178 |
| Turning models and scattering moves | 7D1D8 Btl_TurnAlongMove, 7D39C Btl_TurnAlongMoveNeg, 7D560 Btl_ScatterMove |
| The shared effects' handlers | 7D6DC Btl_EffectScatter, 7DBC8 Btl_EffectGlow, 7E0E8 Btl_SetSprayMove, 7E3CC Btl_EffectSpray |
| The steps of the models (FXKIND_MODELS) | 7E6D0 Btl_StepBazooka, 7E80C Btl_StepBazookaBlast, 7EAA8 Btl_MoveBazookaBlast, 7ECC4 Btl_StepWildBunch, 7EFF4 Btl_MoveStretchIn |
| The models' handler | 7F084 Btl_EffectModels |
| The effects of their own kind: the sky beam, "Phaser", "Arch Smash" | 7F90C Btl_EffectSkyBeam, 7FE20 Btl_FxPhaser, 7FFEC Btl_EffectPhaser, 80490 Btl_FxArchSmashBlast, 80698 Btl_EffectArchSmash |
| .data | 80C68 objColorMatrix, 80C88 archSmashBackColor, 80C8C objBackColor, 80C90 lightBackColor, 80C94 spawnScale, 80CA4 spawnTurn, 80CE8 spawn, 80D0C modelsFrames, 80D10 sprayRestarts |

**cdef02** (`src/cdef02/btl_fx_fastdraw1.c`)

| group | functions |
|---|---|
| The spawner and its settings | 7C0AC Btl_SpawnEffects, 7C608 Btl_SetObjColorMatrix, 7C680 Btl_SetSpawnScale, 7C6C0 Btl_SetSpawnTurn, 7C700 func_8017C700, 7C74C Btl_TurnAlongMove, 7C910 Btl_PlaceMove |
| The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) | 7CA10 Btl_SpawnScatter, 7CAAC Btl_SpawnGlow, 7CB80 Btl_SpawnSpray |
| The Fast Draws' effects | 7CC44 Btl_FxPsychoCrack, 7CDE4 Btl_FxFastDrawHit, 7CE6C Btl_FxSonicBuster, 7CFC8 Btl_FxMeteorDiveStart, 7D040 Btl_FxMeteorDiveHit, 7D104 Btl_FxTrickster, 7D214 Btl_FxHealBlade, 7D2C8 Btl_FxHealBladeRing, 7D408 Btl_FxDivideShot, 7D54C func_8017D54C, 7D554 Btl_FxBlastCharge, 7D5FC Btl_FxSlashRave |
| The shared effects' handlers | 7D674 Btl_ScatterMove, 7D7F0 Btl_EffectScatter, 7DCDC Btl_EffectGlow, 7E32C Btl_SetSprayMove, 7E5C8 Btl_EffectSpray |
| The steps of the models (FXKIND_MODELS) | 7E8B8 Btl_StepSonicBuster, 7E9D0 Btl_StepTrickster, 7EDCC Btl_MoveTrickster, 7EF64 Btl_StepBlastCharge, 7F198 Btl_MoveBlastCharge, 7F280 Btl_StepPhazerZapp, 7F4A0 Btl_StepHealBlade, 7F718 Btl_MoveHealBlade |
| The models' handler | 7F7E0 Btl_EffectModels |
| The effects of their own kind: "Heal Blade", "Divide Shot", "Psycho Crack" | 800EC Btl_EffectHealBladeRing, 80484 Btl_EffectDivideShot, 8082C Btl_EffectPsychoCrack |
| .data | 80AFC objColorMatrix, 80B1C objBackColor, 80B20 lightBackColor, 80B24 spawnScale, 80B34 spawnTurn, 80B5C spraySoundFrames, 80B7C spawn, 80BA0 modelsFrames |

**cdef03** (`src/cdef03/btl_fx_fastdraw2.c`)

| group | functions |
|---|---|
| The spawner and its settings | 7C0D4 Btl_SpawnEffects, 7C630 Btl_SetObjColorMatrix, 7C6A8 Btl_SetSpawnScale, 7C6E8 Btl_TurnAlongMove, 7C8AC Btl_TurnAlongMoveNeg, 7CA70 Btl_PlaceMove |
| The shared effects (FXKIND_GLOW, _SPRAY) | 7CB70 Btl_SpawnGlow, 7CC44 Btl_SpawnSpray |
| The Fast Draws' effects | 7CD0C Btl_FxSoulBreaker, 7CE8C Btl_FxSoulBreakerHit, 7D024 Btl_FxGuiltyBlade, 7D18C Btl_FxEnemyGuiltyBlade, 7D21C Btl_FxGuiltyBladeHit, 7D24C Btl_FxEnemyGuiltyBladeHit, 7D29C Btl_FxMagnumFang, 7D3C4 Btl_FxMagnumFangHit, 7D44C Btl_FxEnemyMagnumFangHit, 7D49C Btl_FxShadowBind |
| "Phazer Zapp" | 7D5A8 Btl_FxPhazerZappGather, 7D6F0 Btl_FxPhazerZapp, 7D850 Btl_FxPhazerZappHit, 7D924 Btl_FxPhazerEarth, 7DA54 Btl_FxPhazerWater, 7DB58 Btl_FxFreezeHit, 7DBF0 Btl_FxPhazerFire, 7DC6C Btl_FxPhazerWind, 7DD94 Btl_FxPhazerThunder, 7DEBC Btl_FxPhazerHoly, 7DF38 Btl_FxPhazerEvil, 7DFB4 Btl_FxPhazerPlain |
| "Cosmic Nova", "Void" and "Trump Card" | 7E034 Btl_FxCosmicNova, 7E128 Btl_FxVoid, 7E264 Btl_SpawnTrumpCardSprays, 7E390 Btl_FxTrumpCardGather, 7E3BC Btl_FxTrumpCard, 7E4C4 func_8017E4C4 |
| The shared effects' handlers | 7E4CC Btl_EffectGlow, 7EB3C Btl_SetSprayMove, 7EDD8 Btl_EffectSpray |
| The steps of the models (FXKIND_MODELS) | 7F158 Btl_StepTrumpCard, 7F4F8 Btl_MoveTrumpCard, 7F558 Btl_StepSoulBreaker, 7F7D8 Btl_MoveSoulBreaker, 7F8D4 Btl_StepGuiltyBlade, 7FBC8 Btl_MoveGuiltyBlade, 7FC78 Btl_StepMagnumFang, 7FF10 Btl_MoveMagnumFang, 7FFE8 Btl_StepPhazerZapp, 80194 Btl_MovePhazerZapp, 801C8 Btl_StepPhazerEarth, 804B8 Btl_MovePhazerEarth, 8053C Btl_StepPhazerWind, 806BC Btl_MovePhazerWind, 80708 Btl_StepPhazerThunder, 8088C Btl_MovePhazerThunder, 80974 Btl_StepShadowBind, 80BC4 Btl_MoveShadowBind, 80C04 Btl_StepCosmicNova, 80F30 Btl_MoveStretchIn |
| The models' handler | 80FC0 Btl_EffectModels |
| The effects of their own kind: "Phazer Zapp" with water, "Void" | 81BB8 Btl_EffectPhazerWater, 81EE4 Btl_EffectVoid |
| .data | 8234C objColorMatrix, 8236C objBackColor, 82370 lightBackColor, 82374 spawnScale, 82384 spawnTurn, 823AC voidPlaces, 823DC trumpCardSprays, 823E4 trumpCardSprays2, 823EC spraySoundFrames, 823F0 magnumFangTurns, 82408 magnumFangPitches, 82420 phazerZappCluts, 82458 spawn, 8247C modelsFrames |

**cdef04** (`src/cdef04/btl_fx_force.c`)

| group | functions |
|---|---|
| The Force commands' effects | 7C000 Btl_FxLockOn, 7C0B4 Btl_FxFuryShot, 7C168 func_8017C168, 7C170 Btl_FxMystic |
| Their handlers | 7C270 Btl_EffectLockOn, 7C7F4 Btl_EffectMystic |
| .data | 7CA40 lockOnFromX, 7CA4C lockOnFromY, 7CA58 lockOnScaleX, 7CA64 lockOnScaleY, 7CA70 lockOnShrinkX, 7CA7C lockOnShrinkY |

**cdef05** (`src/cdef05/btl_fx_enemy.c`)

| group | functions |
|---|---|
| The enemy skills' hits | 7C000 Btl_FxEnemyAttack, 7C07C Btl_FxEnemyAilment, 7C0FC Btl_FxEnemyFlame, 7C198 Btl_FxEnemyFreeze, 7C234 Btl_FxEnemyMagic |
| The enemy skills' effects | 7C2B4 Btl_FxEnemyBolt, 7C394 Btl_FxEnemyBlast, 7C49C Btl_FxEnemyMissile, 7C5AC Btl_FxEnemyBeam, 7C714 Btl_FxEnemyBreath, 7C85C Btl_FxEnemyFireball, 7C9B8 Btl_FxEnemyFireBreath, 7CAE4 func_8017CAE4, 7CB80 Btl_FxEnemyMindDamage, 7CCCC Btl_FxEnemyEmLaser, 7CE34 func_8017CE34, 7CF2C func_8017CF2C, 7D010 Btl_FxEnemyCrimsonStorm, 7D178 Btl_FxEnemyInvert, 7D1E8 Btl_FxEnemyNegativeRainbow, 7D448 Btl_FxRainbowHit |
| Their handlers | 7D4C0 Btl_EffectBolt, 7D778 Btl_EffectBlast, 7DB18 Btl_EffectMissile, 7DEB0 Btl_EffectBeam, 7E484 Btl_EffectBreath, 7E8B0 Btl_EffectFireBreath, 7ECB0 func_8017ECB0, 7EEDC Btl_EffectMindDamage, 7F220 Btl_EffectEmLaser, 7FB40 Btl_EffectCrimsonStorm, 80114 func_80180114, 804E4 func_801804E4, 8087C Btl_EffectInvert, 80E80 Btl_EffectNegativeRainbow |
| .data | 81464 rainbowCluts, 8146C rainbowSprites, 814AC lightBackColor, 814B0 invertCluts |

**cdef06** (`src/cdef06/btl_fx_item.c`)

| group | functions |
|---|---|
| The shared effects | 7C000 Btl_SpawnHeal, 7C14C Btl_SpawnGather |
| The items' effects | 7C290 Btl_FxHealBerry, 7C2B4 Btl_FxPotionBerry, 7C2D8 Btl_FxMegaBerry, 7C2FC Btl_FxMagicCarrot, 7C328 Btl_SpawnRevive, 7C474 Btl_FxReviveFruit, 7C494 Btl_FxFullRevive, 7C5FC Btl_FxCure, 7C628 Btl_FxNectar, 7C654 Btl_FxSheriffWhop, 7C65C Btl_FxBulletClip |
| Their handlers | 7C798 Btl_EffectHeal, 7CB60 Btl_EffectBulletClip, 7CF60 Btl_EffectGather, 7D4F0 Btl_EffectRevive, 7DA38 Btl_EffectSparkle |
| .data | 7DE34 cureSprites, 7DE54 lightBackColor |

**cdef07** (`src/cdef07/btl_fx_ally1.c`)

| group | functions |
|---|---|
| The shared effects | 7C000 Btl_SpawnAura, 7C120 Btl_SpawnMotes, 7C328 Btl_SpawnSpread, 7C488 Btl_SpawnSwell, 7C5C4 Btl_SpawnHeal, 7C704 Btl_SpawnGather |
| The spells' effects | 7C848 Btl_FxShield, 7C8E8 Btl_FxProtect, 7C988 Btl_FxSuction, 7C9A8 Btl_FxHide, 7CAF0 Btl_SpawnRevive, 7CC30 Btl_FxRevive, 7CC50 Btl_FxHeal, 7CC78 Btl_FxAwaken, 7CC98 Btl_FxField, 7CD34 Btl_FxDarkBlow, 7CD54 Btl_FxLightBlow, 7CD74 Btl_StepBlowRays, 7CFD4 Btl_RunBlowSpell, 7D368 Btl_FxRage, 7D3E8 Btl_FxReflect, 7D408 Btl_FxAirScreen, 7D4FC Btl_FxQuick |
| Their handlers | 7D59C Btl_EffectAura, 7DB0C Btl_EffectMotes, 7DD20 Btl_EffectSpread, 7E128 Btl_EffectHeal, 7E4F0 Btl_EffectGather, 7EA80 Btl_EffectHide, 7EFC8 Btl_EffectRevive, 7F510 Btl_EffectField, 7F978 Btl_EffectAirScreen |
| .data | 7FCD4 blowRays, 7FED4 lightBackColor, 7FED8 hideBackColor |

**cdef08** (`src/cdef08/btl_fx_foe1.c`, `src/cdef08/btl_fx_dispell.c`)

| group | functions |
|---|---|
| Break, Arm. Down, Slow Down and the ailments | 7C0C4 Btl_SpawnRiseRing, 7C1F0 Btl_FxBreak, 7C354 Btl_FxBreakHit, 7C3D0 Btl_FxArmDown, 7C3F8 Btl_FxSlowDown |
| Sleep | 7C420 Btl_FxSleepStart, 7C4D8 Btl_FxSleep, 7C634 Btl_FxSleepHit |
| Analyze | 7C6F4 Btl_RunAnalyzeSpell |
| Freeze | 7CC60 Btl_FxFreeze, 7CDA4 Btl_FxFreezeModel, 7CE90 Btl_FxFreezeHit |
| Dispell | 7CF28 Btl_FxDispell, 7CF98 Btl_FxDispellHit |
| Prison | 7D090 Btl_FxPrison, 7D18C Btl_FxPrisonHit, 7D1D8 Btl_RunPrisonSpell |
| The handlers | 7DA18 Btl_EffectBreak, 7E008 Btl_LeaveRingTrail, 7E06C Btl_EffectRiseRing, 7E45C Btl_EffectSleep, 7E82C Btl_EffectFreeze, 7EDDC Btl_EffectFreezeModel |
| The handlers, continued | 7F0AC Btl_EffectTargetLight, 7F2B8 Btl_EffectDispell, 7F5D8 Btl_EffectPrison |
| .data | 7F994 analyzeDelays, 7F9D4 lightBackColor |

**cdef09** (`src/cdef09/btl_fx_foe2.c`)

| group | functions |
|---|---|
| Flash | 7C054 Btl_FxFlashStart, 7C07C Btl_FxFlash, 7C1BC Btl_FxEnemyAilment |
| Blast | 7C23C Btl_FxBlast, 7C334 Btl_FxBlastRise |
| Flame | 7C528 Btl_FxFlame, 7C6E8 Btl_FxFlameHit |
| Confusion | 7C764 Btl_FxConfusion, 7C878 Btl_FxConfusionHit |
| Valkyrie | 7C8C4 Btl_FxValkyrie, 7CBCC Btl_RunValkyrieSpell |
| Spark | 7CFE8 Btl_FxSpark |
| Silence | 7D140 Btl_FxSilence, 7D2B0 Btl_FxSilenceHit |
| Vortex | 7D398 Btl_FxVortex, 7D468 Btl_FxVortexHit |
| Their handlers | 7D4D8 Btl_EffectBlast, 7DD28 Btl_EffectBlastRise, 7E194 Btl_EffectFlame, 7E9F0 Btl_EffectConfusion, 7EDA8 Btl_EffectValkyrie, 7F1B8 Btl_EffectSpark, 7F53C Btl_EffectSilence, 7F7CC Btl_EffectSilenceHit, 7FAEC Btl_EffectVortex, 803AC Btl_SetFlashRing, 804EC Btl_EffectFlashRing, 8074C Btl_EffectFlash |
| .data | 80B3C valkyrieGroups, 80B5C valkyrieSlots, 80B7C lightBackColor, 80B80 flashLightPos, 80BB0 flashRadii |

**cdef10** (`src/cdef10/btl_fx_ally2.c`)

| group | functions |
|---|---|
| The shared effects | 7C000 Btl_SpawnAura, 7C120 Btl_SpawnMotes, 7C328 Btl_SpawnSpread, 7C488 Btl_SpawnSwell, 7C5C4 Btl_SpawnHeal, 7C710 Btl_SpawnGather |
| The spells' effects | 7C854 Btl_FxLifeGuard, 7C874 Btl_FxHyper, 7C940 Btl_SpawnRevive, 7CA80 Btl_FxHiRevive, 7CBF4 Btl_FxHiHeal, 7CC1C Btl_FxRestore, 7CD74 Btl_FxCounterUp, 7CDA4 Btl_FxAntiMagic, 7CE40 Btl_FxBomb, 7CF80 Btl_FxSoulGuard, 7D0C0 Btl_FxLockState |
| Their handlers | 7D1D8 Btl_EffectAura, 7D770 Btl_EffectMotes, 7D984 Btl_EffectSpread, 7DD8C Btl_EffectHeal, 7E154 Btl_EffectRevive, 7E69C Btl_EffectSparkle, 7EA98 Btl_EffectGather, 7F028 Btl_EffectField, 7F490 Btl_EffectCoil |
| .data | 7F6DC restoreSprites, 7F6E4 auraCluts, 7F714 lightBackColor |

**cdef11** (`src/cdef11/btl_fx_foe3.c`)

| group | functions |
|---|---|
| The spells' effects | 7C024 Btl_FxSaint, 7C168 Btl_FxSaintHit, 7C200 func_8017C200, 7C208 Btl_FxLifeDrain, 7C34C Btl_FxBanish, 7C3BC Btl_FxBanishHit, 7C500 func_8017C500 |
| Their handlers | 7C508 Btl_EffectSaint, 7CA8C Btl_EffectAwakenCopy, 7CE9C Btl_EffectLifeDrain, 7D188 Btl_EffectTargetLight, 7D394 Btl_EffectBanish, 7D700 func_8017D700 |
| .data | 7D720 lightBackColor, 7D728 banishShrink |

**cdef12** (`src/cdef12/btl_fx_foe4.c`)

| group | functions |
|---|---|
| The spells' effects | 7C000 Btl_FxRainbow, 7C258 Btl_FxRainbowHit, 7C2D0 Btl_FxDarkness, 7C414 Btl_FxDarknessHit, 7C4AC Btl_FxMpDrain, 7C5F0 Btl_FxLuckyShot, 7C7EC Btl_FxLuckyShotHit |
| Their handlers | 7C854 Btl_EffectRainbow, 7CE3C Btl_EffectDarkness, 7D3C0 Btl_EffectMpDrain, 7D6AC Btl_EffectLuckyShot |
| .data | 7DCD0 rainbowCluts, 7DCD8 rainbowSprites, 7DCF0 lightBackColor |

Placeholders that stay, and why:
- cdef00 func_8017C690, cdef01 func_8017C6AC and cdef02 func_8017C700 set six words that nothing reads, and
  nothing calls them; those words (`D_`) and the unread second vectors beside spawnScale and spawnTurn keep
  their names too.
- cdef01 func_8017D178 (a burst on the unit) has no caller. cdef02 func_8017D54C and cdef03 func_8017E4C4 are
  empty; cdef04 func_8017C168 does nothing and has no caller.
- cdef05 func_8017CAE4 with its handler func_8017ECB0 (kind + 6) has no caller; func_8017CE34 with func_80180114
  (kind + 9) and func_8017CF2C with func_801804E4 (kind + 10) belong to enemySkillKinds[28] and [29], which no enemy
  skill has.
- cdef11 func_8017C200, func_8017C500 (no caller) and func_8017D700 (the handler of kind + 5, never started) are
  empty.
- D_800D2D30, a common in main's .sbss: cdef08 (Break) and cdef09 (Flame, Valkyrie) point it at a move of a local
  entry, and no main code reaches it. Its role is open.
- Named although nothing calls them, as copies of a named function: cdef07 Btl_SpawnGather and Btl_FxAwaken, cdef10
  Btl_SpawnMotes and Btl_SpawnSwell, cdef11 Btl_EffectAwakenCopy.
- Named although nothing calls them, for what they do or as a copy: Btl_SpawnScatter (cdef00, cdef01),
  Btl_SpawnGlow and Btl_SpawnSpray in cdef00, Btl_SetSpawnTurn in cdef00-02, Btl_FxCirclingOrbs, Btl_FxSkyBeam,
  and cdef02's Btl_StepPhazerZapp (cdef03's step).
- Flag 0x40, set by the Prism Ray and the Bazooka's blast, has no reader and stays a number.

Main calls these functions by name where it uses the address for one overlay only (`config/symbols.main.txt`, the
block after "Battle overlays"). At eight addresses other overlays have another function that main (or its tables of
enemy skills and Guardians) also starts there, so main keeps the address and a comment names the overlay's function:

| address | main's use |
|---|---|
| 0x8017C000 | cdef04 Btl_FxLockOn (btl_party), cdef12 Btl_FxRainbow (btl_spellcmd), cdef05 Btl_FxEnemyAttack (enemySkillKinds) |
| 0x8017C07C | cdef09 Btl_FxFlash (btl_spellcmd), cdef05 Btl_FxEnemyAilment (enemySkillKinds) |
| 0x8017C2B4 | cdef06 Btl_FxPotionBerry (btl_itemcmd), cdef05 Btl_FxEnemyBolt (enemySkillKinds) |
| 0x8017C65C | cdef06 Btl_FxBulletClip (btl_itemcmd), cdgd15 Btl_EffectRays |
| 0x8017CBF4 | cdef10 Btl_FxHiHeal (btl_spellcmd), cdgd01 Btl_EffectShots |
| 0x8017CF28 | cdef08 Btl_FxDispell (btl_spellcmd), cdgd08 Btl_EffectSurge |
| 0x8017CFC8 | cdef02 Btl_FxMeteorDiveStart (btl_fastdrawcmd), cdgd11 Btl_EffectFreeze, cdgd20 Btl_EffectGather |
| 0x8017D368 | cdef07 Btl_FxRage (btl_spellcmd), cdgd17 Btl_EffectShotTrail |

The cdgd functions are entries of btl_upperstart's table of Guardian effects, btlOverlayEffectFns.

## 5. BIN\CDGD.BIN: modules cdgd00-cdgd20 (part 1)

- **Load:** Btl_LoadFile, state 6, reads entry summonPlace (0x2D000 bytes at 0x2D000 * n) to 0x801A3000.
  Btl_PartySummon (btl_party) copies its first 0x2000 bytes, the overlay, to 0x8017C000. The rest of the entry
  stays at 0x801A5000 as data. That part has no code markers (no `jr $ra` in any of the 21 entries) and is
  not part of the module.
- **Layout:** each overlay is rodata from 0, one C unit from 0x1C or 0x20, and .data from 0x13E8-0x1E28,
  padded to 0x2000.
- **Entry points:** see section 4. The guardian overlays share the 0x8017C000 calling convention with CDEF,
  and 14 of the 21 hold one or more of the addresses main calls.
- **Libraries:** none.
- **Shared code:** the 0x64-, 0x84- and 0x88-byte functions recur in cdgd06/09/11/14/20, cdgd10/13/17 and
  cdgd03/07.
- **Progress:** 2 of 292 functions in C (the empty functions).

### What cdgd00-cdgd20 serve, and their names (naming round 130, 2026-12-22)

All names are invented (R7). **Which Guardian an entry serves is strong evidence:** Btl_PartySummon loads entry
`summonPlace` (= action % RUNE_COUNT), btl_itemcmd's guardianCmds[n] is the entry's command, guardianFileNames[n] its
model file, and main's name tables give the rune and the Guardian. An action of RUNE_COUNT and up is Cecilia's Force
"High Guardian": the overlay's flag `highGuardian` picks its second attack (cdgd07 keeps the opposite,
`plainGuardian`). **What an effect is called rests on behaviour only**; main has no text for any of them.

The pattern is that of section 4, with these additions:

| form | meaning |
|---|---|
| `Btl_Run<Guardian>Cmd` | the command, the entry function: guardianCmds[n] |
| `Btl_Cam<Moment>[High]` | the camera the command sets at a moment: Enter (step 0), Grown (the model has its full size), Charge, Attack, Hit; High is the High Guardian's own |
| `Btl_Spawn<Name>`, `Btl_Effect<Name>` | the starter and the handler of `FXKIND_<NAME>`, which is FXKIND_OVERLAY (1500) + its index in btl_upperstart's btlOverlayEffectFns |
| `guardianAnims`, `guardianSounds` | the animation per step and the sound with its cue frames per animation, for both forms |

**The shared templates.** One name per template in every overlay; the copies differ in constants (count, model, colour,
frames) and in what they start:

| template | overlays | what it does |
|---|---|---|
| Btl_EffectShards | 00, 01, 02, 03, 05, 06, 10, 13 | models that fly apart from one point, spinning, and shrink to nothing |
| Btl_EffectWhirl | 00, 01, 02, 03, 05, 09, 17, 18, 19, 20 | models on the ground that turn, widen and light up, then fade |
| Btl_EffectBarrage | 00, 05, 07, 09, 10, 11, 15, 17, 19, 20 | no picture of its own: starts another effect at random places, further out each time |
| Btl_EffectBlast | 05, 06, 08, 12, 15, 16 | one model that grows from nothing and lights up, then fades |
| Btl_EffectPuffs | 02, 05, 14, 16, 18 | sprites that appear around a point one after the other and play once |
| Btl_EffectGather | 13, 15, 18, 20 | sprites that come together at a point, shrinking (cdef06 Btl_EffectGather) |
| Btl_EffectFall | 00, 06, 11, 13, 16 | models or sprites that come down over the field one after the other |
| Btl_EffectShots | 01, 02, 03, 09, 14, 17, 19 | models or sprites that go to the target one after the other |
| Btl_EffectShotTrail | 14, 17, 19 | the copy a shot leaves behind, which fades |
| Btl_EffectRays | 10, 15 | models that stretch along their way (no caller in either) |
| Btl_EffectPillar | 10, 15 | a tall column that narrows until it is gone |
| Btl_EffectPortal | 07, 12 | a ring of models that opens, stays and closes, turning |
| Btl_EffectThrow | 12, 14 | one thing thrown at the target |

**Per overlay** (addresses less 0x80100000, + n: the kind less FXKIND_OVERLAY):

**cdgd00** (`src/cdgd00/btl_guardian_earth.c`): Gurdijeff, the Earth Rune. Its attack: bursts and whirls at
random places around it, further out each time (Btl_SpawnBarrage); as the High Guardian also models that fall
and break into shards.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunGurdijeffCmd |
| The camera | 7C370 Btl_CamEnter, 7C428 Btl_CamAttack |
| The effects | 7C468 Btl_SpawnFall, 7C580 Btl_EffectFall (+0), 7C938 Btl_SpawnShards, 7CA00 Btl_EffectShards (+1), 7CE18 Btl_SpawnBarrage, 7CEC4 Btl_SpawnBurst, 7CFB4 Btl_EffectBarrage (+57), 7D140 Btl_SpawnWhirl, 7D1EC Btl_EffectWhirl (+58) |
| .data | 7D5B0 guardianAnims, 7D5D0 guardianSounds, 7D600 highGuardian, 7D604 lightColor |

**cdgd01** (`src/cdgd01/btl_guardian_water.c`): Stoldark, the Water Rune. Its attack: sprites that fly at
every enemy and break into shards; as the High Guardian it spins forward through the field between jets of
sprites and breaks shards off every enemy.

| group | functions |
|---|---|
| The command | 7C020 Btl_RunStoldarkCmd |
| The camera | 7C838 Btl_CamEnter, 7C8BC Btl_CamGrown, 7C8FC Btl_CamAttack, 7C958 Btl_CamEnterHigh, 7C9DC Btl_CamGrownHigh, 7CA1C Btl_CamAttackHigh |
| The effects | 7CA80 Btl_SpawnShots, 7CBF4 Btl_EffectShots (+2), 7CEBC Btl_SpawnShards, 7CFA4 Btl_EffectShards (+3), 7D3BC Btl_SpawnJets, 7D4A4 Btl_EffectJets (+59), 7D6C0 Btl_SpawnWhirl, 7D788 Btl_EffectWhirl (+60) |
| .data | 7DB40 guardianAnims, 7DB68 guardianSounds, 7DB98 highGuardian, 7DB9C lightColor, 7DBAC cmdFrames |

**cdgd02** (`src/cdgd02/btl_guardian_fire.c`): Moa Gault, the Fire Rune. Its attack: three volleys of sprites
at the first enemy; as the High Guardian it rises, dives and shoots all the way, up to a whirl at the enemy.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunMoaGaultCmd |
| The camera | 7C610 Btl_CamEnter, 7C660 Btl_CamEnterHigh, 7C6A4 Btl_CamGrown, 7C730 Btl_CamGrownHigh, 7C7B8 Btl_CamAttack, 7C820 Btl_CamFollow, 7C854 Btl_CamHitHigh |
| The effects | 7C880 Btl_SpawnShots, 7CA50 Btl_EffectShots (+4), 7CD60 Btl_SpawnShards, 7CE48 Btl_EffectShards (+5), 7D260 Btl_SpawnPuffs, 7D34C Btl_EffectPuffs (+6), 7D5D4 Btl_SpawnWhirl, 7D69C Btl_EffectWhirl (+61) |
| .data | 7DA94 guardianAnims, 7DAB4 guardianSounds, 7DAE8 bobBaseY, 7DAF4 highGuardian, 7DAF8 lightColor |

**cdgd03** (`src/cdgd03/btl_guardian_wind.c`): Fengalon, the Wind Rune. Its attack: models that fly from it at
every enemy; as the High Guardian it flies back and then over the field, and models rise under every enemy,
with a whirl at the first.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunFengalonCmd |
| The camera | 7C708 Btl_CamEnter, 7C794 Btl_CamGrown, 7C7F8 Btl_CamAttack, 7C860 Btl_CamEnterHigh, 7C8A8 Btl_CamGrownHigh, 7C910 Btl_CamAttackHigh |
| The effects | 7C97C Btl_SpawnShots, 7CC58 Btl_EffectShots (+7), 7D018 Btl_SpawnShards, 7D100 Btl_EffectShards (+8), 7D518 Btl_SpawnWhirl, 7D630 Btl_EffectWhirl (+62) |
| .data | 7DA30 guardianAnims, 7DA50 guardianSounds, 7DA80 highGuardian, 7DA84 lightColor |

**cdgd04** (`src/cdgd04/btl_guardian_thunder.c`): Nua Shakks, the Thunder Rune. Its attack: a bolt on itself,
then arcs to every enemy; as the High Guardian it flies forward and a bolt strikes every enemy.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunNuaShakksCmd |
| The camera | 7C6AC Btl_CamEnter, 7C70C Btl_CamGrown, 7C780 Btl_CamAttack, 7C7E8 Btl_CamEnterHigh, 7C830 Btl_CamGrownHigh, 7C8B0 Btl_CamChargeHigh, 7C930 Btl_CamAttackHigh |
| The effects | 7C974 Btl_SpawnCharge, 7CA30 Btl_EffectCharge (+23), 7CC28 Btl_SpawnArc, 7CD4C Btl_EffectArc (+24), 7D0A8 Btl_SpawnBolt, 7D180 Btl_EffectBolt (+25) |
| .data | 7D3E8 guardianAnims, 7D408 guardianSounds, 7D438 highGuardian, 7D43C arcsStarted |

**cdgd05** (`src/cdgd05/btl_guardian_summit.c`): Denogenos, the Summit Rune. Its attack: models that come out
of the ground around the enemies with whirls; as the High Guardian a blast ends it.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunDenogenosCmd |
| The camera | 7C3BC Btl_CamEnter, 7C444 Btl_CamGrown, 7C480 Btl_CamAttack, 7C4E4 Btl_CamHit |
| The effects | 7C528 Btl_SpawnBarrage, 7C620 Btl_EffectBarrage (+50), 7C79C Btl_SpawnEmerge, 7C818 Btl_EffectEmerge (+51), 7CA98 Btl_SpawnShards, 7CB20 Btl_EffectShards (+52), 7CF24 Btl_SpawnPuffs, 7CFEC Btl_EffectPuffs (+53), 7D280 Btl_SpawnWhirl, 7D32C Btl_EffectWhirl (+63), 7D6EC Btl_SpawnBlast, 7D78C Btl_EffectBlast (+64) |
| .data | 7DB2C guardianAnims, 7DB4C guardianSounds, 7DB7C highGuardian |

**cdgd06** (`src/cdgd06/btl_guardian_flash.c`): Stare Roe, the Flash Rune. Its attack: sixteen models that
fall on the first enemy and break into shards; as the High Guardian one that falls straight on it, with a
blast.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunStareRoeCmd |
| The camera | 7C428 Btl_CamEnter, 7C4B0 Btl_CamGrown, 7C4F0 Btl_CamCharge, 7C558 Btl_CamAttack |
| The effects | 7C5A4 Btl_SpawnFall, 7C7D8 Btl_EffectFall (+9), 7CAD8 Btl_SpawnShards, 7CB9C Btl_EffectShards (+10), 7D028 Btl_SpawnBlast, 7D0B4 Btl_EffectBlast (+11) |
| .data | 7D448 guardianAnims, 7D468 guardianSounds, 7D498 highGuardian, 7D49C lightColor |

**cdgd07** (`src/cdgd07/btl_guardian_death.c`): Ge Ramtos, the Death Rune. Its attack: a circle of ten sprites
around it; as the High Guardian a portal over the enemies, with bursts around it.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunGeRamtosCmd |
| The camera | 7C578 Btl_CamEnterHigh, 7C5BC Btl_CamGrownHigh, 7C620 Btl_CamAttackHigh, 7C680 Btl_CamEnter, 7C6C4 Btl_CamGrown |
| The effects | 7C728 Btl_SpawnBarrage, 7C82C Btl_EffectBarrage (+54), 7C978 Btl_SpawnBurst, 7CA78 Btl_SpawnPortal, 7CB88 Btl_EffectPortal (+65), 7CE9C Btl_SpawnSpriteCircle, 7CF34 Btl_EffectSpriteCircle (+66) |
| .data | 7D218 guardianAnims, 7D238 guardianSounds, 7D268 plainGuardian, 7D27C cueFrames |

**cdgd08** (`src/cdgd08/btl_guardian_triton.c`): Lucadia, the Triton Rune. It comes in with a ripple. Its
attack: a blast at the first enemy; as the High Guardian a surge from behind it over the field.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunLucadiaCmd |
| The camera | 7C3EC Btl_CamEnter, 7C448 Btl_CamAbove, 7C474 Btl_CamBelow, 7C4D4 Btl_CamAttack, 7C544 Btl_CamAttackHigh |
| The effects | 7C598 Btl_SpawnRipple, 7C644 Btl_EffectRipple (+12), 7C9DC Btl_SpawnBlast, 7CAD0 Btl_EffectBlast (+13), 7CE7C Btl_SpawnSurge, 7CF28 Btl_EffectSurge (+14) |
| .data | 7D2BC guardianAnims, 7D2DC guardianSounds, 7D30C highGuardian |

**cdgd09** (`src/cdgd09/btl_guardian_saint.c`): Ione Paua, the Saint Rune. Its attack: twelve shots at every
enemy; as the High Guardian whirls in all colours around the first.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunIonePauaCmd |
| The camera | 7C4AC Btl_CamEnter, 7C534 Btl_CamGrown, 7C598 Btl_CamAttack |
| The effects | 7C600 Btl_SpawnBarrage, 7C6F8 Btl_EffectBarrage (+55), 7C844 Btl_SpawnWhirl, 7C8FC Btl_EffectWhirl (+56), 7CD24 Btl_SpawnShots, 7CF0C Btl_EffectShots (+67) |
| .data | 7D254 guardianAnims, 7D274 guardianSounds, 7D2A4 whirlColors, 7D2C4 highGuardian, 7D2C8 lightColor |

**cdgd10** (`src/cdgd10/btl_guardian_heavens.c`): Solus Emsu, the Heavens Rune. Its attack: rays that fan out
around it (Btl_SpawnHalo); as the High Guardian also pillars of light around the first enemy.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunSolusEmsuCmd |
| The camera | 7C4A4 Btl_CamEnter, 7C528 Btl_CamGrown, 7C598 Btl_CamAttack, 7C604 Btl_CamAttackHigh |
| The effects | 7C66C Btl_SpawnRays, 7C79C Btl_EffectRays (+32), 7CB98 Btl_SpawnShards, 7CC2C Btl_EffectShards (+33), 7D044 Btl_SpawnHalo, 7D16C Btl_EffectHalo (+34), 7D554 Btl_SpawnBarrage, 7D64C Btl_EffectBarrage (+68), 7D798 Btl_SpawnPillar, 7D7E4 Btl_EffectPillar (+69) |
| .data | 7DA38 guardianAnims, 7DA58 guardianSounds, 7DA88 pillarColors, 7DAA8 highGuardian, 7DAAC attackStarted, 7DAB0 lightColor |

**cdgd11** (`src/cdgd11/btl_guardian_ice.c`): Aru Sulato, the Ice Rune. Its attack: models that fall all over
the field and burst on every enemy; as the High Guardian a freezing beam at every enemy.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunAruSulatoCmd |
| The camera | 7C4A4 Btl_CamEnter, 7C52C Btl_CamGrown, 7C590 Btl_CamAttack, 7C5CC Btl_CamAttackHigh |
| The effects | 7C62C Btl_SpawnFall, 7C780 Btl_EffectFall (+15), 7CBF8 Btl_SpawnFreeze, 7CD2C Btl_SpawnFreezeModel, 7CE30 Btl_FxFreezeBurst, 7CEA0 Btl_SpawnBurst, 7CFC8 Btl_EffectFreeze (+16), 7D490 Btl_EffectFreezeModel (+17), 7D7B0 Btl_SpawnBarrage, 7D8A8 Btl_EffectBarrage (+70) |
| .data | 7DAC8 guardianAnims, 7DAE8 guardianSounds, 7DB18 highGuardian, 7DB1C lightColor |

**cdgd12** (`src/cdgd12/btl_guardian_chrono.c`): Dan Dairam, the Chrono Rune. Its attack: a portal at the
enemies that draws sprites in; as the High Guardian it throws something at them that ends in a blast.

| group | functions |
|---|---|
| The command | 7C020 Btl_RunDanDairamCmd |
| The camera | 7C47C Btl_CamEnter, 7C514 Btl_CamAttackHigh, 7C57C Btl_CamEnterHigh, 7C604 Btl_CamAttack |
| The effects | 7C668 Btl_SpawnThrow, 7C79C Btl_EffectThrow (+26), 7CA14 Btl_SpawnBlast, 7CA9C Btl_EffectBlast (+27), 7CE30 Btl_SpawnPortal, 7CF40 Btl_EffectPortal (+28), 7D270 Btl_SpawnSwirl, 7D3BC Btl_EffectSwirl (+29) |
| .data | 7D6BC guardianAnims, 7D6DC guardianSounds, 7D70C highGuardian |

**cdgd13** (`src/cdgd13/btl_guardian_star.c`): Rigdobrite, the Star Rune. Its attack: twenty models that fall
on the field and break into shards; as the High Guardian sprites gather at it and a beam shoots over the
enemies.

| group | functions |
|---|---|
| The command | 7C020 Btl_RunRigdobriteCmd |
| The camera | 7C538 Btl_CamEnter, 7C5BC Btl_CamGrown, 7C628 Btl_CamAttackHigh, 7C68C Btl_CamAttack, 7C6F0 Btl_CamLeave |
| The effects | 7C72C Btl_SpawnBeam, 7C844 Btl_FxBeamHit, 7C8B4 Btl_EffectBeam (+18), 7CD24 Btl_SpawnFall, 7CE84 Btl_SpawnBurst, 7CF70 Btl_EffectFall (+19), 7D34C Btl_SpawnShards, 7D444 Btl_EffectShards (+20), 7D880 Btl_SpawnGather, 7D9A0 Btl_EffectGather (+71) |
| .data | 7DE28 guardianAnims, 7DE50 guardianSounds, 7DE80 highGuardian, 7DE84 lightColor |

**cdgd14** (`src/cdgd14/btl_guardian_sword.c`): Equitess, the Sword Rune. Its attack: it throws a model at
every enemy, which ends in puffs; as the High Guardian eight shots at every enemy, with a trail.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunEquitessCmd |
| The camera | 7C4F0 Btl_CamEnter, 7C578 Btl_CamGrown, 7C5DC Btl_CamAttack |
| The effects | 7C63C Btl_SpawnThrow, 7C79C Btl_EffectThrow (+43), 7CAB8 Btl_SpawnPuffs, 7CB80 Btl_EffectPuffs (+44), 7CE14 Btl_SpawnShots, 7CFF0 Btl_EffectShots (+72), 7D354 Btl_SpawnShotTrail, 7D444 Btl_EffectShotTrail (+73) |
| .data | 7D6BC guardianAnims, 7D6DC guardianSounds, 7D70C highGuardian, 7D710 lightColor |

**cdgd15** (`src/cdgd15/btl_guardian_castle.c`): Zeldukes, the Castle Rune. Its effect, for the party: sprites
gather at it and pillars of light come down around it; as the High Guardian a blast ends it.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunZeldukesCmd |
| The camera | 7C39C Btl_CamEnter, 7C424 Btl_CamGrown, 7C490 Btl_CamAttack |
| The effects | 7C4FC Btl_SpawnRays, 7C65C Btl_EffectRays (+45), 7CA80 Btl_SpawnBlast, 7CB10 Btl_EffectBlast (+46), 7CEBC Btl_SpawnBarrage, 7CF58 Btl_EffectBarrage (+47), 7D0C0 Btl_SpawnPillar, 7D114 Btl_EffectPillar (+48), 7D360 Btl_SpawnGather, 7D46C Btl_EffectGather (+49) |
| .data | 7D894 guardianAnims, 7D8B4 guardianSounds, 7D8E4 pillarColors, 7D904 highGuardian |

**cdgd16** (`src/cdgd16/btl_guardian_life.c`): Odoryuk, the Life Rune. Its effect, for the party: puffs, then
sprites that drift down all over the field; as the High Guardian the drifting sprites and a blast.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunOdoryukCmd |
| The camera | 7C430 Btl_CamEnterHigh, 7C478 Btl_CamGrownHigh, 7C4F8 Btl_CamCharge, 7C534 Btl_CamAttack, 7C578 Btl_CamEnter, 7C5F4 Btl_CamGrown, 7C68C Btl_CamAttackHigh, 7C6F8 Btl_CamBlastHigh |
| The effects | 7C758 Btl_SpawnPuffs, 7C838 Btl_EffectPuffs (+30), 7CAEC Btl_SpawnBlast, 7CB94 Btl_EffectBlast (+31), 7CF28 Btl_SpawnFall, 7D044 Btl_EffectFall (+74) |
| .data | 7D420 guardianAnims, 7D440 guardianSounds, 7D470 highGuardian |

**cdgd17** (`src/cdgd17/btl_guardian_hades.c`): Duras Drum, the Hades Rune. Its attack: eight shots at every
enemy, with a trail; as the High Guardian whirls in all colours around the first, and a big one to end it.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunDurasDrumCmd |
| The camera | 7C4A0 Btl_CamEnter, 7C524 Btl_CamGrown, 7C594 Btl_CamAttack |
| The effects | 7C604 Btl_SpawnBarrage, 7C6FC Btl_EffectBarrage (+41), 7C854 Btl_SpawnWhirl, 7C90C Btl_SpawnBigWhirl, 7C9C0 Btl_EffectWhirl (+42), 7CDE8 Btl_SpawnShots, 7CFC4 Btl_EffectShots (+75), 7D278 Btl_SpawnShotTrail, 7D368 Btl_EffectShotTrail (+76) |
| .data | 7D5E0 guardianAnims, 7D600 guardianSounds, 7D630 whirlColors, 7D650 highGuardian |

**cdgd18** (`src/cdgd18/btl_guardian_love.c`): Raftina, the Love Rune. Its effect, for the party: rings that
rise around it; as the High Guardian sprites gather at it, then puffs and whirls come out.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunRaftinaCmd |
| The camera | 7C49C Btl_CamEnter, 7C52C Btl_CamGrown, 7C568 Btl_CamAttack, 7C5C8 Btl_CamAttackHigh |
| The effects | 7C628 Btl_SpawnRiseRing, 7C760 Btl_EffectRiseRing (+35), 7CBB4 Btl_SpawnGather, 7CCC0 Btl_EffectGather (+36), 7D0E8 Btl_SpawnPuffs, 7D1E0 Btl_EffectPuffs (+37), 7D480 Btl_SpawnWhirl, 7D52C Btl_EffectWhirl (+77) |
| .data | 7D8EC guardianAnims, 7D90C guardianSounds, 7D93C highGuardian |

**cdgd19** (`src/cdgd19/btl_guardian_courage.c`): Justine, the Courage Rune. It dashes forward and leaves
copies of itself behind. Its attack: eight shots at every enemy, with a trail; as the High Guardian whirls in
all colours around the first, and a big one to end it.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunJustineCmd |
| The camera | 7C514 Btl_CamEnter, 7C594 Btl_CamCharge, 7C608 Btl_CamAttackHigh |
| The effects | 7C678 Btl_SpawnBarrage, 7C770 Btl_EffectBarrage (+38), 7C8C8 Btl_SpawnWhirl, 7C980 Btl_SpawnBigWhirl, 7CA30 Btl_EffectWhirl (+39), 7CE58 Btl_SpawnDash, 7CEE8 Btl_EffectDash (+40), 7D0EC Btl_SpawnShots, 7D2C8 Btl_EffectShots (+78), 7D57C Btl_SpawnShotTrail, 7D66C Btl_EffectShotTrail (+79) |
| .data | 7D8E4 guardianAnims, 7D904 guardianSounds, 7D934 whirlColors, 7D954 highGuardian |

**cdgd20** (`src/cdgd20/btl_guardian_hope.c`): Zephyr, the Hope Rune. Its attack: sprites gather at it, then
bursts around the first enemy under a red light, and a whirl to end it; as the High Guardian a crack in the
air instead of the gathering.

| group | functions |
|---|---|
| The command | 7C01C Btl_RunZephyrCmd |
| The camera | 7C4BC Btl_CamEnter, 7C544 Btl_CamGrown, 7C5A8 Btl_CamCharge, 7C610 Btl_CamAttack, 7C674 Btl_CamChargeHigh, 7C6DC Btl_CamAttackHigh |
| The effects | 7C744 Btl_SpawnBarrage, 7C874 Btl_SpawnBurst, 7C960 Btl_EffectBarrage (+21), 7CB20 Btl_SpawnCrack, 7CBDC Btl_EffectCrack (+22), 7CE9C Btl_SpawnGather, 7CFC8 Btl_EffectGather (+80), 7D3CC Btl_SpawnWhirl, 7D49C Btl_EffectWhirl (+81) |
| .data | 7D894 guardianAnims, 7D8B4 guardianSounds, 7D8E4 highGuardian, 7D8E8 lightColor |

Placeholders that stay, and names without a caller:
- cdgd12 func_8017C504 and func_8017C50C are empty and nothing calls them.
- Named although nothing calls them, by their place in the sequence of cameras or as a copy of a named function:
  Btl_CamGrownHigh in cdgd01, Btl_CamGrown in cdgd10, cdgd13, cdgd15 and cdgd18, Btl_SpawnRays in cdgd10 and cdgd15
  (so their handlers never run), Btl_FxBeamHit in cdgd13.
- What is left as `D_` in the .data is read by nothing: the padding behind the flags, the words on either side of
  cdgd02's bobBaseY, six bytes behind cdgd07's plainGuardian, and in every entry the stale tail up to 0x2000.

What the naming showed:
- cdgd10's and cdgd13's Btl_CamGrown took a btlUnit_t and read its hp, maxHp and mp as a place; it is the model
  (btlObj_t, view.trans), as in every other camera. The bytes are the same.
- The placeholder struct on cdgd20's 8017D8E8 is the VECTOR lightColor of the other overlays.
- Some starters take the Guardian's view.trans (whole units) to 1/256 units (`<< 8`), others add their offsets to it as
  if it already were: there only the constants count. Retail does this; nothing in the bytes says whether it was meant.
- Btl_EffectShots, Btl_EffectSurge, Btl_EffectFreeze, Btl_EffectRays, Btl_EffectShotTrail and Btl_EffectGather start at
  the five addresses main also calls for a cdef overlay (section 4), so main's tables keep func_8017xxxx there.

### Part 6 (2026-11-29): what closed, and why

cdef/cdgd under the rules: 479 -> 501 of 655 (cdef 260 -> 275, cdgd 219 -> 226).

- **The guardian loop wall** (cdgd09 Btl_RunIonePauaCmd): retail's second copy of group is cse2's copy
  of the group address recomputed from the index inside the inner loop, spelled
  `&ctx->unk_64[k].unk_1C[group->unk_C[j]]` with `k = ctx->unk_54[i]` (as main's func_8008225C).
  The same spelling closed cdgd03, 04, 11, 14, 17 and 19. Where k is also the animation row of
  the sound cue (cdgd09, 17, 19, 14, 04, 03) one local is needed (RULE-EXCEPTION: R30); cdgd11
  needs two. The camera setups of those overlays take (ctx, obj).
- **One local for two meanings** (the permuter's lead): cdef06 Btl_EffectGather keeps the scatter
  offset of step 1 and the live count of step 2 in one saved register (R30), and so do its
  twins cdef07 Btl_EffectGather and cdef10 Btl_EffectGather.
- **Declaration order:** a `move = &entry->unk_4` pointer declared before the flags pointer
  fixes the prologue schedule of the entry steps (cdef03 Btl_StepGuiltyBlade; cdef01 Btl_StepBazookaBlast
  down to 34 words).
- **Jump tables decide case labels:** cdgd19 Btl_RunJustineCmd's case 4 enters after the step-3
  block, which only the gate shows (fdiff compares the function, not its table).
- **The spawner** (cdef00 Btl_SpawnEffects and its twin cdef01 Btl_SpawnEffects; cdef02
  Btl_SpawnEffects and cdef03 Btl_SpawnEffects add the objects' scale): the record loop and the
  model loop share one counter (BUG, R36).
- **Others:** cdef00 Btl_EffectScatter (MIN/MAX in the form a < b ? a : b; `( flags & 0x20 ) != 0`)
  and its twins cdef01 Btl_EffectScatter, cdef02 Btl_EffectScatter; cdef06 Btl_EffectSparkle (twin cdef10
  Btl_EffectSparkle), Btl_EffectBulletClip (implicit int: retail keeps $v0 live at the exit, so a
  delay slot stays empty); cdef05 Btl_EffectMissile.

### Part 6 (2026-11-29): unused stack areas (group B) in cdef/cdgd

Offsets are retail's (`sp+`); "tested" means the parked draft is byte-exact once an unused local
of the named type is declared first (compiled in the real unit, then removed again).

- **Blocked only by group B (13; 10 retested 2026-11-29, cdgd01 Btl_EffectJets and cdef00 Btl_FxPrismRayMuzzle from the earlier lanes' notes, cdef01 Btl_EffectGlow by its twin):**
  - 0x40 = one `UnkEffectEntry_80087A74`, at sp+0x10 (frame 0x68, no other locals): cdgd00
    Btl_EffectBarrage, cdgd05 Btl_EffectBarrage, cdgd07 Btl_EffectBarrage, cdgd09 Btl_EffectBarrage, cdgd10
    Btl_EffectBarrage, cdgd15 Btl_EffectBarrage, cdgd17 Btl_EffectBarrage, cdgd19 Btl_EffectBarrage; at sp+0x20,
    above the outgoing arguments (frame 0x68): cdef08 Btl_LeaveRingTrail. Siblings with a real
    `UnkEffectEntry_80087A74 entry` at sp+0x10 in a 0x68 frame: cdef08 Btl_FxBreak, cdef09
    Btl_FxFlash (spawners).
  - 16 bytes = one `VECTOR`, directly below model (sp+0x28, model sp+0x38): cdef00 Btl_EffectGlow
    and its byte twin cdef01 Btl_EffectGlow. Sibling: cdef00 Btl_EffectScatter keeps a VECTOR it
    writes and never reads directly below its model (sp+0x18, model sp+0x28).
  - 0x50 below model and obj (sp+0x10, model sp+0x60): cdgd01 Btl_EffectJets (tested by an
    earlier lane). No matched overlay function has model at sp+0x60.
  - 0x20 above entry's VECTOR (sp+0x30): cdef00 Btl_FxPrismRayMuzzle (the draft's note: code exact).
- **Group B and something else:** cdgd19 Btl_EffectDash (shared shrink tail), cdgd06
  Btl_EffectBlast and its twins cdgd12 Btl_EffectBlast, cdgd16 Btl_EffectBlast (loop pointer), cdgd20
  Btl_EffectBarrage (R25: &pos to func_80079FA8), cdef06 Btl_EffectRevive and twins cdef07 Btl_EffectRevive,
  cdef10 Btl_EffectRevive (unused VECTOR at sp+0x20 below pos; registers and frame still open;
  cdef06 Btl_EffectGather has its never-read center VECTOR at the same offset).
- **Not yet drafted, same layouts (candidates):**
  - VECTOR below model (sp+0x20, model sp+0x30, frame 0x78): cdgd13 Btl_EffectGather, cdgd15
    Btl_EffectGather, cdgd18 Btl_EffectGather, cdgd20 Btl_EffectGather, cdef05 Btl_EffectFireBreath; matched
    siblings with a real `VECTOR pos` at sp+0x20 and model at sp+0x30 in a 0x78 frame: cdgd13
    Btl_EffectShards, cdgd00 Btl_EffectShards, cdgd01 Btl_EffectShards, cdgd02 Btl_EffectShards and 8 more.
    Also VECTOR below model at sp+0x28 (model sp+0x38): cdef02 Btl_EffectGlow, cdef03
    Btl_EffectGlow (larger siblings of cdef00 Btl_EffectGlow).
  - 0x40 at sp+0x10, model sp+0x50: cdgd18 Btl_EffectRiseRing, cdef07 Btl_EffectSpread, cdef10
    Btl_EffectSpread; matched sibling cdef06 Btl_EffectBulletClip has a real `UnkEffectEntry_80087A74 burst`
    at sp+0x10 and model at sp+0x50 (frame 0x98).
  - 0x40 at sp+0x20 above the outgoing arguments, model sp+0x60: cdef06 Btl_EffectHeal (twins
    cdef07 Btl_EffectHeal, cdef10 Btl_EffectHeal), cdef09 Btl_EffectValkyrie, Btl_EffectConfusion,
    Btl_EffectSilence, Btl_EffectFlash, Btl_EffectBlast, cdef04 Btl_EffectMystic, cdef10 Btl_EffectCoil;
    cdef09 Btl_EffectBlastRise has 0x40 at sp+0x28 (model sp+0x90).
  - 0x50 at sp+0x10, model sp+0x60 (the 0x50 family, about 30): cdgd09 Btl_EffectWhirl (twins
    cdgd17 Btl_EffectWhirl, cdgd19 Btl_EffectWhirl), cdgd02 Btl_EffectWhirl (twin cdgd20
    Btl_EffectWhirl), cdgd03 Btl_EffectWhirl, cdgd00 Btl_EffectWhirl, cdgd01 Btl_EffectWhirl, cdgd05
    Btl_EffectWhirl, Btl_EffectBlast, Btl_EffectEmerge, cdgd07 Btl_EffectSpriteCircle, cdgd08 Btl_EffectRipple,
    Btl_EffectBlast, Btl_EffectSurge, cdgd12 Btl_EffectThrow, Btl_EffectSwirl, cdgd14 Btl_EffectThrow,
    Btl_EffectShotTrail, cdgd15 Btl_EffectBlast, cdgd16 Btl_EffectFall, cdgd17 Btl_EffectShotTrail, cdgd18
    Btl_EffectWhirl, cdgd19 Btl_EffectShotTrail, cdef02 Btl_EffectHealBladeRing, Btl_EffectDivideShot, cdef05
    Btl_EffectBlast, func_80180114, func_801804E4, cdef07 Btl_EffectAirScreen. No sibling with a real
    0x50-byte local there.
  - 0x50 above the outgoing arguments, model sp+0x70 (frame 0xB0): cdgd00 Btl_EffectFall, cdgd01
    Btl_EffectShots, cdgd02 Btl_EffectShots, cdgd03 Btl_EffectShots, cdgd06 Btl_EffectFall, cdgd09
    Btl_EffectShots, cdgd11 Btl_EffectFall, cdgd13 Btl_EffectFall, cdgd14 Btl_EffectShots, cdgd17
    Btl_EffectShots (twin cdgd19 Btl_EffectShots), cdef07 Btl_EffectHide, cdef07 Btl_EffectField (twin
    cdef10 Btl_EffectField; frame 0xC0), cdef03 Btl_EffectVoid (frame 0xC8).
  - 0x80 at sp+0x10, model sp+0x90 (two entries' worth): cdgd07 Btl_EffectPortal, cdgd12
    Btl_EffectPortal. 0x44 below model sp+0x60: cdef07 Btl_EffectAura, cdef10 Btl_EffectAura.
- **No-op stores:** cdef01 Btl_FxBazooka (drafted, otherwise exact) and cdgd01 Btl_RunStoldarkCmd
  (not drafted; retail loads the model's turn vx and vz and stores them back unchanged beside
  vy += 0x80, in step 1). A scan of every open cdef/cdgd function for a load stored back
  unchanged finds only these two.

### Part 7 (2026-11-30): what closed, and why

cdef/cdgd under the rules: 519 -> 528 of 655 (cdef 280 -> 287, cdgd 239 -> 241).

- **Twin porter:** the dry run (`-n -a -m 'cdef*' -m 'cdgd*'`) finds no group with a C and an asm
  member; the 11 all-asm groups are the parked walls and the deferred group B families.
- **The record's end test in each step** (cdef00 Btl_EffectSpray, cdef03 Btl_EffectSpray): the old
  rec / i register swap closes when `rec->unk_0 = 0; D_800D3034--;` is written in each step's
  branch instead of once after the if / else; cross-jumping merges the copies, and the extra
  references give rec retail's register. This is the plain C behind the permuter's
  `do { } while ( 0 )` states of part 6.
- **One local for scale and the shrink step** (RULE-EXCEPTION R30): cdef08 Btl_EffectFreezeModel (the
  permuter's only exact state) and cdef09 Btl_EffectSilenceHit (with move used in step 2 as in step 1).
- **One index local in a cue** (R30): cdgd20 Btl_RunZephyrCmd's 123 cue loads the group's index and
  then the unit's slot into one local `n`; the 140 cue keeps the plain expression. Its flag
  highGuardian is now declared (u8; R2 compares globals within one program only).
- **An assignment inside an expression:** cdef01 Btl_StepWildBunch sets `d = i * 10` inside the
  first offset's product, which is where retail computes it (after the first rsin returns).
- **Store order from chained assignments:** cdgd03 Btl_SpawnShots (the spawner of cdgd01 Btl_SpawnShots'
  template) writes `unk_0 = unk_4 = n` and `D_8012D3F0[id].unk_0` before `.unk_4`.
- **B2 (relative reading), new:** cdef04 Btl_EffectMystic and its twin-in-all-but-constants cdef10
  Btl_EffectCoil (turn 0xC0, kind rec->unk_6) have the unused 0x40 at sp+0x20, directly below model
  and above the outgoing arguments: cdef06 Btl_EffectBulletClip's burst holds the same slot among its
  locals (its sp+0x10). The same layout and sibling hold for cdef06 Btl_EffectHeal (twins cdef07
  Btl_EffectHeal, cdef10 Btl_EffectHeal) and cdef09 Btl_EffectSilence, parked with drafts.
- **Parked with drafts (reason in each banner):** cdef06 Btl_EffectHeal (17 words: the step-2
  loop's strength reduction base), cdef09 Btl_EffectSilence (22 words: angle / move against entry
  registers; the permuter is exact only with a `do { } while ( 0 )` around a step body).
- **Tried, still open:**
  - the flags-0x01000000 spawn family (cdef00 C7DC/C8AC, cdef01 C7F8/C8C8, cdef02 CAAC, cdef03
    CB70): a pos pointer local with pos++ / ++pos / pos += 1, the record field read back,
    target set before the test, the else first, unit reused; the permuter (default, temps)
    finds no honest state;
  - cdef01 Btl_StepBazookaBlast (permuter best 90 of 190, a dead copy of i), cdgd18 Btl_EffectRiseRing (move
    set after the step's tests: worse), cdef03 Btl_StepCosmicNova (live = 1 before the call, or not
    set), cdef09 Btl_FxSpark;
  - cdef02 Btl_StepPhazerZapp is a layout matter, not code: its rodata initialiser must end AC.c's
    .rodata with retail's pad word before jtbl_8017C038, which `subalign: 4` cannot give
    (request below).
- **Requests (tools and config, not this lane's):**
  - `tools/permute setup` finds no body when the definition's parameters wrap onto a second
    line (`grep` on one line); every overlay handler is written that way. Workaround used: a
    scratch copy with the header joined, passed as `[src.c]`.
  - The permuter crashes on cdgd20 Btl_RunZephyrCmd ("No field unk_C in struct None" in its type
    map, also "struct deref of non-struct s32"); its single-pass families exit at once.
  - cdef02 Btl_StepPhazerZapp: the section alignment of a C object's .rodata with a jump table (8),
    or a pad after the last object of a unit's .rodata, as aspsx may emit.

### Part 8 (2026-11-30): what closed, and why

cdef/cdgd under the rules: 527 -> 548 of 655 (cdef 286 -> 303, cdgd 241 -> 245). 20 are first
drafts of functions no lane had drafted (a callee-multiset comparison against the matched C
functions, a scratch script, found their siblings); cdef11 Btl_EffectBanish finished an unfinished
draft.

- **The "aim along the step" handler** (models that stretch toward where their move went this
  frame): save the move's place, step it (func_8006C250), put the model at the old place
  (func_8006CF9C), then swap the new place into unk_1C so func_8006CFF4 measures the step, and
  swap it back. Two VECTOR locals (prev, next) declared first; the length is
  `SquareRoot0( dy * dy + dxz * dxz ) << 12 / 100` with its own local (dist), which puts the
  call before the model's shrink as retail has it. Closed: cdef05 Btl_EffectBeam (and its byte
  twin Btl_EffectCrimsonStorm, by hand: twinport refuses a same-unit twin whose source calls an
  undeclared function), Btl_EffectNegativeRainbow (with a delay), cdef01 Btl_EffectSkyBeam, Btl_EffectPhaser (the
  length is called for and dropped), cdef08 Btl_EffectFreeze, cdef11 Btl_EffectSaint, cdef12
  Btl_EffectRainbow, Btl_EffectDarkness, cdgd10 Btl_EffectRays, cdgd11 Btl_EffectFreeze, cdgd13
  Btl_EffectBeam, cdgd15 Btl_EffectRays.
- **The camera call at the end of each step** (cdef12 Btl_EffectDarkness/C854, cdef11 Btl_EffectSaint,
  cdef05 Btl_EffectBreath, cdef08 Btl_EffectPrison): writing `func_80079FA8( ctx, ... )` in each case
  (and in step 2 as the else of the "nothing left" test) instead of once after the switch gives
  the record pointer the extra references that win it retail's register over the live count;
  cross-jumping merges the copies again. The permuter's only exact states for CE3C moved that
  call into the default case: the clue, not the source.
- **Where move is set** decides the loop's strength-reduced pointer: at the loop top (before the
  in-use test) when retail walks &entry->unk_4 from the start, inside the test when retail
  computes it in a delay slot there; frames and places read through entry->unk_4 when retail
  walks &entry->unk_4.unk_4 (cdef09 Btl_EffectSpark).
- **Declaration order:** cdef02 Btl_StepTrickster (entry step) is exact with move declared first, as
  its sibling Btl_StepSonicBuster has it; with move last only the prologue's schedule differs.
- **Statement order the scheduler keeps:** cdgd15 Btl_EffectRays writes the model's width before
  its flag 0x8; cdgd10 Btl_EffectRays counts live after the call; cdef08 Btl_EffectBreak sets vz
  before vy = 0 and unk_0 before unk_4 = 0; cdef09 Btl_FxValkyrie stores the record's unk_C and
  unk_10 before its units.
- **Local tables from the unit's first rodata:** cdef09 Btl_FxValkyrie's three s16[8] tables are
  D_8017C000-D_8017C020 (their INCLUDE_RODATA lines are gone; GCC emits the initialisers in the
  same place). D_80180C90 (cdef01) is one CVECTOR (config/symbols.cdef01.txt now sizes it).
- **Also new C:** cdef05 Btl_EffectBreath (as Btl_EffectFireBreath), cdef08 Btl_EffectRiseRing (a ring that
  widens, turns and sinks), Btl_EffectBreak (models thrown along a func_800A1B10 arc).
- **setVector, and one local for step and count:** cdef11 Btl_EffectBanish sets the circle with
  `setVector( &entry->unk_4.unk_1C, angle, angle, rec->unk_6 )` (retail reloads vy for the call
  and stores vz in its delay slot, which the three plain stores do not give), counts live after
  func_8006CF9C (the permuter's lead), and keeps the angle step of step 1 and the live count of
  step 2 in one local n (RULE-EXCEPTION R30, as cdef06 Btl_EffectGather). The same sharing does not
  move cdef08 Btl_EffectSleep, Btl_EffectDispell or cdef06 Btl_EffectHeal.
- **Tried, still open:**
  - cdef03 Btl_StepTrumpCard: retail keeps live in $s6 and spills unit; that needs live to cross a
    call, which `live = 1` at the start of each case gives (scheduling then sinks it, as
    retail shows), but then live, not unit, is spilled. Move declared first changes nothing.
    Permuter (decl, default, 15 min): best 1060.
  - cdef09 Btl_EffectFlashRing: `return 0` in each case gives retail's per-case exits; the register
    wall (a1/a2/a3) stays. Permuter (default, temps, 10 min): best 350.
  - cdef09 Btl_RunValkyrieSpell: first draft parked (register allocation, 0x28 bytes short).
  - cdef08 Btl_EffectDispell (the angle step in the for header: 53 words; frame 8 bytes too big),
    Btl_EffectSleep, cdef01 Btl_StepWildBunch (i * 10 written inline four times is not CSEd across
    the rounding branches: worse).
  - cdef02 Btl_StepPhazerZapp: unchanged. GNU as without `-no-pad-sections` would pad AC.o's
    .rodata to its jump table's 8, which is retail's layout, but that flag is global and no
    evidence yet says aspsx pads; left as a request.
- **Not attempted (large, or group B):** the F084 family (cdef00 FAF4, cdef01 F084, cdef02
  F7E0, cdef03 80FC0: one dispatcher with spilled mode and two jump tables), cdef00 ED20, cdef05
  F220, 8087C (pixel fades through StoreImage), cdef08 C6F4 (40-case switch), D1D8, cdef09 E194,
  FAEC; cdef12 Btl_EffectLuckyShot and cdgd10 Btl_EffectHalo have unused 0x40 / 0x20 first locals
  (group B, no sibling with a real local there yet).

### Part 9 (2026-11-30): what closed, and why

cdef/cdgd under the rules: 548 -> 554 of 655 (cdef 303 -> 309, cdgd 245).

- **Twin porter:** a same-unit twin whose source calls a function with no declaration in sight
  (the R25 exception of func_8006C6A0) now ports with the call left unprototyped; a callee the
  target's own unit defines in C needs nothing when defined first, and otherwise gets its
  prototype from that definition (cdef05 Btl_FxEnemyBlast is s32 where its twin's Btl_FxEnemyMagic is
  void). Test: cdef05 Btl_EffectCrimsonStorm reverted to asm and ported from Btl_EffectBeam gives the hand
  port byte for byte. The dry run finds no further C/asm twin group in cdef/cdgd.
- **Template copies with other constants** (the CDSTG part 9 lead): a scratch scan of every
  cdef/cdgd and main function, opcodes and registers with all immediates masked (also opcodes
  alone), finds no group with an asm overlay member and a C member.
- **cdef05 Btl_EffectInvert** (CLUT fade to the complement and back): invertCluts is one
  u16[4][256] (rows 0..2 saved, row 3 the work row; retail addresses row 3 as base + 0x600), so
  the two splat labels are one object (config/symbols.cdef05.txt). Retail keeps &area in one
  register from the struct copy on (as main's Btl_LoadImages does with its copies of fieldImageArea0):
  a pointer to the copy. Step 1 clears its row count before the step's stores.
- **cdef09, group B under B2** (the unused 0x40 above the outgoing arguments is cdef06
  Btl_EffectBulletClip's burst slot, first among the locals): func_8018074C (same template as cdef08
  Btl_EffectDispell: entry set first, the angle step in the for header, live counted after the
  place call), func_8017E9F0 (move set first in each body, used for every field),
  func_8017DD28 (its colour MATRIX and CVECTOR are local initialisers: the unit's rodata
  D_8017C030/D_8017C050, INCLUDE_RODATA lines gone), func_8017D4D8 (the scatter offset as its
  own local `ofs`, the length with its own `dist`), func_8017EDA8 (step 1 also works through
  move, set after func_800A17F0: that alone gives move retail's register in both steps; with
  &entry->unk_4 written out in step 1, rec / i / move came out renumbered).
- **Parked with drafts (reason in each banner):** cdef05 Btl_EffectEmLaser (260 words: the entry
  loop's strength-reduced pointer; moving move into each path as in the cdef09 handlers does
  not help), cdef09 Btl_EffectFlame (step 1's head: retail reloads unk_4 around the step
  store, as if the step were a stack variable), cdef08 Btl_EffectDispell (53 words now; retail
  reduces move to its own register and copies it).
- **Tried, still open:** cdef09 Btl_FxSpark (the late load of the end's vz is not a constant
  association; retail loads it after storing vx).
- **Permuter:** its type map crashes on the unnamed `typedef struct { ... }` types ("No field
  unk_C in struct None"); naming each anonymous struct in a scratch base.c (`typedef struct
  _anonN {`) lets the searches run. Request for tools/permute: do that in `setup`.
- **Not attempted:** the F084 family (cdef00 FAF4, cdef01 F084, cdef02 F7E0, cdef03 80FC0),
  cdef00 ED20, cdef08 C6F4, D1D8. cdef09 Btl_EffectVortex looked at only: four steps with a
  camera call per step; 0x30 unread bytes at sp+0x20 (no type or sibling: group B without a
  sibling), and step 3 adds jitter to a VECTOR at sp+0x50 that is never initialised or read
  (an original bug, R36, once the rest is written).

### Part 10 (2026-12-01): what closed, and why

cdef/cdgd under the rules: 554 -> 566 of 655 (cdef 309 -> 320, cdgd 245 -> 246).

- **The loop pointer is whatever the calls take.** GCC strength-reduces the entry loop from the
  address the source spells most: writing the place call as `func_800A1918( &entry->unk_4, ... )`
  (fields still through `move`) makes `&entry->unk_4` the loop pointer with `move` a copy, as
  retail has it. Closed: cdgd18 Btl_EffectRiseRing; cdef06 Btl_EffectHeal (also `move` set after the
  radius step and `live++` after the call) and its byte twins cdef07 Btl_EffectHeal and cdef10
  Btl_EffectHeal (twinport); cdef01 Btl_EffectModels (`func_8006CF9C( &entry->unk_4, ... )`).
  Conversely cdef09 Btl_EffectSilence needed `move` in step 1 too, which drops entry's references
  below the angle's and move's.
- **The mode dispatchers** (cdef00 Btl_EffectModels, cdef01 Btl_EffectModels, cdef02 Btl_EffectModels,
  cdef03 Btl_EffectModels): one source shape, with each overlay's entry steps. The record word unk_10
  picks the mode; every switch lists labels up to the module's last mode (cdef01/02 have an empty
  `case 8`), which is why the tables are 9 (13, 6) words long and why GCC hoists `mode * 4` out of
  step 2's loop. The colour steps are plain `if ( c < 0x80 ) c += 8; else-if ( c ) c -= 8;`;
  cdef03 sets the matrix per branch, and `if ( !live ) ... else if ( flags & 0x800 )` gives
  retail's shared Btl_StepLineRing tail.
- **cdef02's units:** Btl_StepPhazerZapp and its kinds initialiser (with the pad word) end AC.c's
  .rodata; Btl_EffectModels's jump tables start 34A0.c's (renamed from 3280.c, text cut at 0x34A0),
  8-aligned at 0x8017C038, as GCC aligns them within the object. That was the evidence of the
  pad word; the boundary moved in config/cdef02.yaml. Btl_StepPhazerZapp itself stays parked (its C
  initialiser has no pad word).
- **Cross-jumped tails show where a statement sits.** cdef00 Btl_StepTwinOrbs (the swing entry
  step of mode 1): retail merges the tails of the i == 0 / else arms, which only happens when the
  vy update is in both arms (after vx, before vz for the dx/dz arms; with the Btl_GetUnitHeight call
  for the unit arms); `move` set before the two size calls fixes the switch index's register.
- **Locals for values the switch carries:** cdef08 Btl_RunAnalyzeSpell keeps group and slot in a1/a2
  until step 34's message call (locals, not re-reads), the square's bounds in two stack arrays
  `x[2]`, `y[2]` and walks the lines with `lines++`; a `part = &D_800D2C44[i]` pointer (main's
  idiom for parts) gives the base-first add. cdef11 Btl_EffectAwakenCopy (byte twin of main's
  func_800A4EB4, which main can now port): one local holds the ground height -0x1400 and then
  0 once landed (RULE-EXCEPTION R30: retail keeps both in $s3); `live = 0` before the timer test
  gives retail's `slt` on the loop entry.
- **Drafts closer:** cdef09 Btl_EffectFlashRing (56 words: a radius pointer and a return per step;
  left: the pointer's register, so the two call tails cross-jump here), cdef08 Btl_EffectSleep
  (registers and frame only: step 2's tests through entry->unk_4 and the place call on
  &entry->unk_4 give retail's loop pointer; left: one dead-pseudo frame slot more than retail and
  a register rotation; the permuter's exact states all add fake code).
- **Tried, still open:** cdef09 Btl_FxSpark (the vz / vx interleave: statement orders, a dx /
  dz pair, the forms of the sum; the permuter's best state reads C.vz into a temporary first),
  cdef08 Btl_EffectDispell (the permuter's best state computes &entry->unk_4 before func_800A17F0
  and copies it after: a clue for retail's reduced move register, no plain form found), the
  flags-0x01000000 spawners (cdef00 C7DC / C8AC etc.: a pos pointer, the if inverted, target
  from pos; CSE always folds the copy that retail keeps), cdef09 Btl_EffectFlame.
- **Group B without a sibling (deferred):** cdef00 Btl_FxPrismRayMuzzle (0x20 above entry: no sibling
  declares a second local after entry); Btl_EffectGlow in cdef00/01/02/03 (no
  member of the family reads the VECTOR at sp+0x28); cdgd11 Btl_EffectBarrage (0x58 unread bytes);
  the 0x50 family and cdgd19 Btl_EffectDash.
- **R25 scan (header round 13):** `<rand.h>` in cdef06 and cdgd18, prototypes for cdgd01's
  Btl_SpawnShots / CEBC / D3BC / D6C0 and cdgd06's Btl_CamAttack; the only implicit declarations
  left are the decision-A calls of func_8006C6A0.

### Part 11 (2026-12-01): what closed, and why

cdef/cdgd under the rules: 566 -> 567 of 655 (cdef 320 -> 321, cdgd 246).

- **cdef08 Btl_RunPrisonSpell** (undrafted until now): the command driver of 7762C's func_8008BC8C
  for one group (start Btl_FxPrison, Btl_FxPrisonHit on the unlisted targets, func_80081C1C on
  the listed pairs, then a scale from unk_1D2 and unk_104). Three levers:
  - the target's slot as its own statement (`slot = ctx->unk_64[group].unk_C[j];`) puts the
    slot load before the unit->unk_128 reload, as retail has it;
  - `j++, n++` with D_80104458[n] in steps 0 and 1 (main's template) gives retail's order of
    the counter's increment and the end test;
  - step 2 starts n at 0 and never moves it (BUG, R36: with n++ retail's index from a register
    holding 0 is lost), so every target asks about the first listed pair.
- **A constant moves across a product.** GCC 2.7 folds `a * 48 * b` to `a * (b * 48)`; retail's
  `(a * 48)` first comes from `a * ( ( 48 - lv ) * 48 )` (also `a * ( 48 * ( 48 - lv ) )`;
  `48 * a * b` and `b * ( a * 48 )` give the other operand order; measured on small probes).
- **cdef04 Btl_EffectLockOn** (undrafted until now): byte-exact, parked. Retail passes the model
  id to func_800A17F0 as the full lw word; 8CCB8.h declares `s16 arg2, u8 arg3`, which narrows
  the load to lh. With `s32 arg2, s32 arg3` in 8CCB8.h and 8CCB8.c every gate stays green (main's
  callers pass u8 and 0 / 1 only; the body stores sh / sb either way): header request. Its
  record id and the entries' model id share one local (RULE-EXCEPTION R30: retail keeps both in
  $a2), and step 3's flag is an if / else around the call (cross-jumped), not `!( x & 1 )`.
- **Spawners (cdef00 C7DC / C8AC and copies):** retail's `$v0 = $a1` copy survives CSE only
  when unit is assigned in the then arm before pos is used, and target needs an assignment in
  each arm. `pos = (VECTOR *)unit; unit = NULL; ...; target = unit;` / `else target = unit;` is
  byte-exact (all six would close), but the dead store reads as steering: not taken, noted in
  the drafts.
- **cdef05 Btl_EffectEmLaser:** `move` set before the object's unk_2C stores gives retail's step-1
  loop pointer (&entry->unk_4.unk_2C.vz, the last address of the body); left: a $s0/$s1
  swap in both steps (retail keeps move in $s0; in step 1 combine folds it into the call's $a0
  here) and the prologue's ofs schedule. The initialiser form is a .rodata copy (no).
- **cdef03 Btl_StepTrumpCard:** `live = 1` at the start of case 1 (before its calls; the scheduler
  sinks it, as retail shows) and after the calls in cases 2-4 makes live cross calls, so unit
  is spilled at sp+0x20 as in retail (frame 0x50); left: model / steps / live in $s6 / $s7 /
  $fp against retail's $s7 / $fp / $s6, and case 1's tail cross-jumps into cases 2-4's here.
  live = 1 at the start of every case spills unit again into $fp.
- **Tried, still open:** cdef09 Btl_EffectFlashRing (two radius pointers, one per step, give retail's
  per-step pointer registers in principle, but the switch value's copy then moves to $a1;
  permuter (default, 15 min): only fake states), cdef09 Btl_FxSpark (statement orders of vy
  / vx / vz change nothing: the sched1 order decides; retail's to.vz reuses from.vx's $v0;
  permuter (default, 20 min) best 220, reading to.vz into a temporary first), cdef08
  Btl_EffectSleep (the fourth dead slot is the switch index's sign extension, which the matched
  siblings E06C / DA18 also have; retail has three), cdef08 Btl_EffectDispell (spelling the place
  calls on &entry->unk_4 changes nothing), cdef09 Btl_EffectFlame (statement orders of step 1's
  head; retail rematerialises unk_4 for the loop test), cdef03 Btl_StepCosmicNova (live set before
  or after func_8006FC2C: same colouring), cdef01 Btl_StepBazookaBlast (unchanged).
- **Tool note:** `make diff F=<func>` checks the name in every module that has it, one line
  per module; a script that takes the first line can report another module's function (this
  lane's first C270 / D1D8 readings). Scratch scripts here call `build/tools/fdiff -m <module>`.

### Part 12 (2026-12-02): what closed, and why

cdef/cdgd under the rules: 568 -> 569 of 655 (cdef 322 -> 323, cdgd 246).

- **A constant moves across a product, again** (cdef01 Btl_StepWildBunch, MATCH-PENDING by review
  until now): the offsets are `rsin( angle ) * 10 * i / 4096`. GCC 2.7 folds that to
  `rsin( angle ) * ( i * 10 )`, computes i * 10 after the first rsin and keeps it for all four
  offsets, which is retail's order; the embedded `d = i * 10` and the local are gone.
  `( i * 10 )` written out four times is not CSEd (52 words off).
- **cdef09 Btl_EffectFlame, down to step 1's head (2 words):**
  - step 3: retail walks `&entry->unk_4.unk_8`; that comes out when step 3 reads its fields
    through `entry->unk_4`, with `move` (set before the timer test) only for func_8006C250 and
    after the place call, and the place call takes `&entry->unk_4` (part 10's lever);
  - the empty last delay slot is the implicit int (s32, R36), as cdef06 Btl_EffectBulletClip;
  - left: retail increments unk_0 before loading unk_4 for the step and loads unk_4 again for
    the loop test. GCC 2.7's CSE drops every struct-field entry on a struct store
    (`nonscalar` in note_mem_written), so the reload means a struct store between the division
    and the loop test (case 2, with none, reuses its load); with the increment there the
    scheduler keeps it after the division. All 24 orders of the head's four statements tried.
- **A scan for implicit int:** every parked draft compiled with `void` -> `s32`: no other one
  improves.
- **Clues, not adopted (steering):**
  - cdef08 Btl_EffectSleep: the permuter's only exact state (frame included) adds a never-read
    `live = 0;` in case 1. Plain variants (live = 0 once before the switch; live shared with
    step or with angle, R30): worse. Matched sibling E06C keeps all four dead pseudos, so the
    missing slot is not the switch index's;
  - the flags-0x01000000 spawners: retail's `$v0` copy is CSE's class leader (make_regs_eqv):
    pos leads only if it outlives unit or unit is killed, both of which need a dead store
    (lane 11's `unit = NULL`, or `pos = NULL` after `target = unit` in the else, also exact).
    Without one, unit leads (pos or target at the top, pos as the parameter, the test
    inverted, a ?: target, a pos++ walk: all 3 words off);
  - cdef01 Btl_StepBazookaBlast: by global alloc's priority (log2(refs) * refs / live length) this
    build ranks unit 0.34 over rec 0.30 and the loop-1 pointer 0.82 over i 0.78; retail needs
    both the other way. The permuter (decl 900 s, control 600 s) reaches 75 only with
    `i++; i--;`.
- **Tried, still open:** cdef09 Btl_FxSpark (from / to pointer locals, indexed entries,
  to.vy from from.vy), Btl_EffectFlashRing (steps 2 and 3 as one static inline helper: 9 words
  longer, 2.7 does not fold the inlined flag), cdef08 Btl_EffectDispell (the 8 frame bytes are one
  dead-pseudo slot, as in E45C). cdef01 Btl_EffectArchSmash (never drafted) is the 0x50 family
  (model at sp+0x78, 0x50 unread below it).
- **Tools (scratch, /tmp/lane-ovl-12):** `f.py` compiles one unit with a variant in place of
  an INCLUDE_ASM (cpp | cc1 | maspsx | as | dmpsx, about 1 s) and compares the function with
  retail, relocated fields masked; `var.py` runs a list of textual variants through it;
  `dump.sh` writes cc1's per-pass RTL dumps (`-dl -dg`: "Register N used X times across Y
  insns" gives global alloc's priorities); `drafts.py` scores every parked draft.

## 6. BIN\CDSTG.BIN: modules cdstg000-cdstg127 (this lane)

### Load and run

1. Fld_SeekMap (fld_load) seeks to entry `gameState.map`, at 0x91000 * n in file id 16.
2. Fld_ReadMap reads the 0x91000 bytes to block -4 + 0x15000 (0x80164000).
3. Fld_MoveMap moves them down to block -4, so the entry sits at 0x8014F000-0x801E0000.
4. Fld_LoadMapData (fld_script) reads the 18-word descriptor at 0x8014F040 into `fldMap` (0x8012D108; the
   descriptor from 0x8012D130 on), and keeps 0x8014F000 in `fldMap.exec` when byte 2 of the first record
   is set.
5. Fld_RunMapProgram (fld_program, argc 0), Fld_CallMapProgram (fld_program, argc > 0: the script command and the
   rectangles of the map that start an effect) and Fld_UpdateActors (fld_actorstate) then run the program with
   BIOS `Exec( fldMap.exec, argc, argv )`. Fld_UpdateActors does so for an actor in state ACTS_PROGRAM
   (0x40) or higher, with argc 0x40 - state; the states below go through main's own table actorStateFns.

### Layout of an entry

| range | contents |
|---|---|
| 0x0-0x40 | A `struct EXEC` (libapi.h): pc0, gp0 0, t_addr 0x8014F040, t_size, s_addr 0x801FFFF0, and "Sony" at +0x3C. Module: a `bin` subsegment. |
| 0x40-text | .rodata: the map descriptor main reads, followed by the map data (scripts, tables). Mostly unreferenced by the program's code, because main reads it through the descriptor. |
| text | The map's own C (one unit, two in cdstg050), then the common unit (below), then NONE2.OBJ. |
| pc0 + 0x10 | .data (the $gp base points here, but no map program has a $gp-relative access, and the header's gp0 is 0: every access is `lui`/`lw`). In order: the map unit's data, whose first word is the pointer `mainIface` (cdstg000's name in all programs), initialised to 0x80011420; the common unit's table (0x30 bytes); then zeros to the end of the program. 0x80011420 is WILDARMS.EXE's interface table (self-pointer words, rsin, rcos, rand, gameState, ...; some slots filled in at run time by Fld_RunMapProgram): `mapIface_t` in `include/cdstg/cdstg.h`. The program calls main only through this table: for example `jalr` through +0xC for rand. It has no direct `jal` into main. The map unit's data also holds the handler table main dispatches through. |
| 0x40 + t_size - 0x15000 | **Not part of the program** (t_size bounds it). In all entries together it holds 3918 `jr $ra` words: code fragments. Most likely they are stale buffer contents, as in CDEF, but this is **not verified**. |
| 0x15000-0x91000 | Map data (block -5 at 0x80164000). Not code: 15 `jr $ra` words in 16M words. |

Entry 25 has no header (no pc0/t_addr) and no code markers. It is not a module.

### Module layout

Each module is cut out of the archive by `make blobs` into `build/blobs/CDSTG_<nnn>.BIN`, which holds the
0x40 + t_size bytes, and is gated on that blob. The modules are generated by a two-pass script, in the
same way as part 1's overlays (a one-unit split first, then the rodata breaks):

- `[0x0, bin, header]`, then a code segment at 0x8014F040 with its own `gp_value`;
- `[0x40, .rodata, <unit>]`, `[ts, c, <unit>]`, `[pc0 - 0x254, c, <common>]`;
- `[pc0 - 8, asm, psyq/none2]`, `[pc0 + 0x10, data]`, then the common unit's `.data` (its table) and
  `[table + 0x30, data]` for the zeros after it.
- The common unit is not a subsegment of its own per program any more: every program links the one
  file `src/cdstg000/map_common.c` (`{ type: c, name: map_common, dir: ../cdstg000 }`, and the same for its
  `.data`), see "Shared code".

### The text start

There is no symbol or header field for where .rodata ends and .text begins. The lowest of the first
prologue and the lowest `jal` target is a function start. From there the scan goes back:

1. over a scheduled prologue: a `lui` of the $gp base's high half, at most 6 words up;
2. then over each leaf function. A leaf is recognised by a `jr $ra` two words before the current start.
   Its start is found by walking back over valid GCC instructions, up to the previous `jr $ra` or the
   first word that cannot be R3000 GCC output. Loads and stores from base `$zero` and ALU writes to `$ra`
   count as invalid. The start is then moved forward to the first instruction that reads only `$zero`,
   `$a0-$a3`, `$sp` or `$gp`.

Every first instruction found this way is a prologue (48 programs), a `lui` (77) or a `move`/`li` from
`$zero` (2), and the words before it are data (the map scripts end in `...2F` bytes). In 3 programs (5, 67,
120) the words just before the text are a jump table (pointers into the text). The text ends exactly at
pc0 - 8 in all 127. Confidence: high for the end, good for the start. A wrong start would show up as a function
made of data at the start of the unit, and the gate would still pass.

### Entry points main calls

| function | what it is | evidence |
|---|---|---|
| `__SN_ENTRY_POINT` | pc0, the entry stub: `lui/addiu $gp; j main` | NONE2.OBJ signature label |
| `main` | the dispatcher: 0xB0 bytes in 72 programs, 0xE0 in 12, 0x98 in 1, 0x20 in 42 (no handlers; among them the 19 programs without map code). See "Shared code" | NONE2's `j main`, and the `jal __main` GCC puts at the start of main |

With argc > 0, main calls the first function of entry argc - 1 of the handler table with argc. With argc 0
it calls the second function of the entry that the record at interface table +0x24 selects (main's
Fld_RunMapProgram stores the record it runs the program for there, a `progRec_t`). With argc < 0 (the 12
programs with the 0xE0 main) it calls the second function of entry -argc - 1 with the actor. The handler
table is `mapHandlers` in every program: `mapHandler_t` entries of 8 bytes, {start, step}.

Main's own code never calls an address inside a map program, so nothing was added to
`config/symbols.main.txt`; its only handle is the header address in `fldMap.exec`. The scripts of the map
do: opcode 24 (`Fld_ScrCallCode`) calls the function at the address in the script, and its result goes to
`scriptResult`. That is how the functions outside `mapHandlers` are reached.

### Libraries

- **NONE2.OBJ** is in all 127 programs: `__main` (an empty function, 8 bytes) and `__SN_ENTRY_POINT`
  (0x10 bytes; stup0-stup2 are labels inside it).
  - The signature set has it in every version from 2.6 to 3.6.1, with identical bytes; the 3.7 set has no
    NONE2.
  - It is the PsyQ no-startup object: unlike 2MBYTE.OBJ, it does not clear bss or set up the stack.
  - It is listed as ORIGINAL-ASM in `config/original_asm.cdstg<nnn>.txt`.
- **Name clash with main:** main's `main`, `__main` and `__SN_ENTRY_POINT` are left out of
  `build/symbols.main_ext.txt` (Makefile). Without that, the linker took main's addresses for the
  programs' own symbols.
- **Rejected hits:** the signature set also reports GsSetProjection, __builtin_vec_new/delete,
  SsSetNoiseOff, CdSync and others in 42 programs, and SsUtVibrateOn in all of them. These hits are false:
  0x20-byte wrappers (prologue, a masked `jal`, epilogue) that land on `main`, and 0x10-byte `jr $ra; nop`
  pairs that straddle a function end.

### Shared code

- **The common unit:** the last 0x24C bytes before NONE2 are the same five functions, of 0x28, 0x28, 0x3C,
  0x168 and 0x58 bytes, in all 127 programs (bytes equal with relocations masked), and the 0x30-byte
  table `restLuckSteps` is the last datum before the zeros in all 127. In 83 programs it follows main
  directly, in the others more map code comes in between. It is one source file that every map
  program links last, and it is now one file in the tree as well, after the model of main's shared
  units: `src/cdstg000/map_common.c` (header `include/cdstg000/map_common.h`), built by every program for
  itself; each `config/symbols.cdstg<nnn>.txt` gives cdstg000's names (`Map_GetLeaderDir` ..
  `Map_CureParty`, `restLuckSteps`, and the map unit's `mainIface`) their addresses in that program.
  All five functions and the table are C and matched under the rules in all 127 programs.
- **main** is in each program's map unit, not in a shared file: in 44 programs more map code
  follows it inside the unit, and it comes in four forms (twin finder, `make twins`):
  - 0xB0, 72 programs: argc > 0 runs the start handler of entry argc - 1, argc 0 the step handler
    of the entry the record `mainIface->unk_24` names (its unk_4, by absolute value), with the
    record, argv and the table's unk_14;
  - 0xE0, 12 programs: also argc < 0, the step handler of entry -argc - 1 with -argc and argv;
  - 0x98, cdstg055 only: the step handler gets only the record;
  - 0x20, 42 programs: no handlers, only GCC's `__main` call (19 of them have no other code).

  The step slot is called with different arguments in different programs, and with two
  different argument lists in one program (cdstg005), so the handler entry `mapHandler_t`
  (`include/cdstg/cdstg.h`) declares it without a prototype (RULE-EXCEPTION R25). All 127 mains are
  C and matched under the rules.
- **Map code in more than one program:**
  - 7, 39, 72, 75, 82, 85, 90, 93, 94, 97, 99, 101, 103 and 110-115: 19 programs with no map code at
    all, only a 0x20-byte main;
  - 6/116, 10/26, 21/22 and 34/52: identical map code.

  105 of the 127 map units are distinct. Inside them, function classes recur in more than one
  program, at different places in otherwise different units: copies per program (copy-paste, or
  the same snippet in more than one map's source), not one shared file. Classes now in C, in every
  member (one copy per program, the same source):

  | size | programs | what it does |
  |---|---|---|
  | 0x5C | 38 | `Map_FindActor`: the first actor whose definition has a given kind (unk_4->unk_A), else the actor count |
  | 0x6C | 25 | `Map_PushTouchedActor`: the actor the party leader touched: timer -1, flag 0x40000000, the player's direction |
  | 0x80 | 18 | `Map_HealParty`: per party character: unk_4 from unk_6 (unless flag 0x40), unk_8 from unk_A |
  | 0xB8 | 12 + 7 | `Map_ProjectActors` / `Map_FlattenActors`: script variables 0..3: actor flags for n actors from a kind, animation flag 2 set / cleared |
  | 0x50 | 12 | `Map_IsAnimDone`: 1 when a record's animation has played its entry to the end, or is stopped |
  | 0x28 | 10 | `Map_SetFootprintSound`: the player record's unk_E0 |
  | 0x48 / 0x4C | 9 + 2 + 2 | `Map_SetFlag`, `Map_ClearFlag`, `Map_TestFlag`: set, clear and test flag n of the flag words gameFlags (interface +0x40) |
  | 0x8C | 7 | `Map_TakeActorItem`: flag 0x1E0 if the leader touches an actor, then an actor definition's unk_C to -1 |
  | 0x54 | 5 | unless main's flags 0xE0000004: the record off once its animation is done |

  The twin finder lists the rest (`make twins A="-m 'cdstg*'"`). Lane 2 added the free-record
  setter (0x48 x14) in C, the other two record setters and the palette fade as parked drafts
  (see part 2), and about 100 smaller functions, many of them per-program variants (actor-kind
  loops, party and flag setters, area tests).
- **With the other modules:** nothing shared except the empty functions and 0x20-byte wrappers (the
  0x20 main has the masked bytes of a `void f( void ) { g(); }` wrapper).

### What the map programs serve, and their names (naming rounds 131 and 132, 2026-12-22)

All names here are invented (R7). They stand in the block "Functions and data of the program with
invented names" of each `config/symbols.cdstg<nnn>.txt`, because the addresses differ per program. A
function (or its table) that several programs have a copy of has the same name in all of them; small
differences between the copies (a kind, a colour, a count) are in the doc at each copy.

**The pattern.** The prefix is `Map_`.

- `Map_Start<Effect>( s32 n )`: the first function of an entry of `mapHandlers` (`mapHandler_t.start`).
  It takes one or more free records of `mapRecs`, puts n in `id` and sets up the effect and its primitives.
- `Map_Step<Effect>( progRec_t *rec, mapOts_t *arg, s32 buf )`: the second (`.step`), once a frame per
  record; it also draws. An `id` below 0 means the effect was turned off: the step ends it. A step without
  a start of its own is that of the records another effect makes (`Map_StepSpark`).
- `Map_Actor<Behaviour>( s32 n, fldActor_t *actor )`: the behaviour of an actor in state ACTS_PROGRAM + n
  (the step slot, with argc < 0; the 12 programs with the 0xE0 main).
- `Map_<VerbNoun>`: what the scripts of the map call (opcode 24, CallCode; `Map_Is*`, `Map_Get*` and
  `Map_Test*` give the script a result), and helpers.
- The generic start templates (take a free record, with or without an animation) are named after the
  effect whose entry they stand in, not after the template.
- Data: `mainIface`, `mapHandlers`, `mapRecs`, `mapRecAnims` in every program that has them; further
  lowerCamel, the same name in every copy (`layerSpots`, `keptEncounters`, `greyClut`, `floaterPlaces`,
  `rightName`, `fieldSprites`).
- Types and macros of all programs are in `include/cdstg/cdstg.h`.
- `progRec_t`, by a count over the effects (naming round 132): `y` is the y of a place or a scroll in 43 of the 50
  effects that use it. No other field has one use in a clear majority, so they are `workA` .. `workH`, in the
  order of their offsets: `workA` is the x that goes with `y` in 31 of 58 effects, `workB` a frame count or a delay
  in 37 of 64, `workC` / `workD` a step or a second place. The docs of an effect's start and step say what it keeps
  in which field. GCC 2.7.2 takes no anonymous unions, so views with names per effect are not possible without
  changing every access.
- The primitives, tables and state of an effect are named after it (`skyQuads`, `skyQuadPoints`), the same in
  every copy; its records are types in the header of the unit (`zoomLine_t`, `targetLine_t`, `route_t`,
  `fountainPoint_t`).
- `fldAnim_t.flags`: 0x400 draws the animation behind the whole map (`Map_PutActorsBehindMap`), 0x200 before the
  whole map but behind the windows (`Fld_RunAnim`).

**The evidence.** The names of effects rest on what the code does, and on nothing else: no text names them.
Stronger are the names of functions the scripts call, by the script around the call or by the data they
write: `Map_PushTouchedActor` runs when a tool was used on an actor (flag 0x1E7) and script variable 13 is
3, `TOOL_P_GLOVE`; `Map_IsNameRight` follows the name entry; `Map_TeachForce` sets the bit of a Force
command in `gameState.forces`; `Map_RestParty`, `Map_HealParty` and `Map_CureParty` write the HP, MP, luck
and states of the party.

**The effects** (programs by map number):

| effect | programs | which | what it does |
|---|---|---|---|
| `KnockBack` | 11 | 037, 038, 041, 051, 053, 057, 061, 067, 119, 120, 126 | knocks the leader back |
| `SparkSource` | 9 | 051, 068, 081, 086, 088, 089, 091, 096, 108 | every few frames a spark (Map_StepSpark) near its place |
| `ColourBackdrop` | 7 | 040, 049, 058, 065, 084, 098, 109 | a quad behind the map with waves of colour in its corners |
| `TintFlicker` | 7 | 027, 029, 068, 086, 098, 109, 117 | the map's tint flickers (mapTint) |
| `ScrollScreen` | 6 | 017, 046, 059, 073, 079, 125 | a screen-sized sprite whose texture scrolls with the player |
| `WaveStrips` | 6 | 035, 036, 047, 049, 059, 118 | the screen in 120 strips that wave, each with a texture window |
| `AmbientSound` | 5 | 027, 029, 055, 079, 117 | a looping sound of the map that runs now and then |
| `Drifters` | 5 | 005, 027, 029, 076, 117 | 8 particles drifting over the screen against the player's step |
| `Fallers` | 5 | 035, 048, 092, 118, 124 | particles falling from the top of the screen |
| `GreyMap` | 5 | 002, 020, 036, 064, 123 | fades the map's colour tables to grey, and back when it ends |
| `PlaceRisers` | 5 | 027, 029, 048, 117, 124 | up to 4 animations rising and drifting off from the place script variable 26 names |
| `RedFlicker` | 5 | 005, 068, 081, 086, 108 | the map's tint flickers, in its green and blue parts only (the red stays) |
| `ScreenRisers` | 5 | 027, 029, 048, 117, 124 | up to 8 rising from random places on the screen |
| `ActorGlide` | 4 | 018, 077, 087, 088 | an actor moves in one direction at its own speed |
| `ActorPulse` | 4 | 030, 031, 032, 033 | an actor's grey pulses |
| `DiagonalFallers` | 4 | 038, 077, 079, 102 | 12 or 24 particles drifting down and sideways |
| `Floaters` | 4 | 074, 078, 100, 127 | 6 at fixed places moving up by one a frame, wrapping |
| `GroupRisers` | 4 | 027, 029, 041, 117 | three at a time rising from a random place |
| `LayerBackdrop` | 4 | 074, 078, 100, 127 | four sprites that keep their place on the layer |
| `LeaderAnim` | 4 | 053, 057, 067, 120 | one animation at the leader, once |
| `TiledBackdrop` | 4 | 041, 087, 098, 109 | four sprites behind the map in the map's tint |
| `ActorRisers` | 3 | 027, 029, 117 | up to 8 rising from an actor |
| `ActorSparks` | 3 | 084, 096, 106 | actors used as sparks: each flies out and grows (Map_StepActorSpark, Map_TakeActorSlot) |
| `Band` | 3 | 080, 098, 109 | a tiled band at a fixed height that sways |
| `ColumnScroll` | 3 | 064, 076, 123 | ten columns of tiles that run past, speeding up and slowing down (Map_RunColumnScroll, Map_StopColumnScroll) |
| `DriftField` | 3 | 041, 044, 122 | 15 or 20 particles moving left across the screen, wrapping |
| `Flakes` | 3 | 083, 098, 109 | 48 or 54 triangles that turn in 3D while they fall (GTE) |
| `LeaderLight` | 3 | 038, 047, 070 | two 96 x 96 quads round the leader |
| `LightBeams` | 3 | 018, 037, 119 | three pairs of quads, each lit from another corner |
| `PlaceFall` | 3 | 027, 029, 117 | three steps of one thing at the places of a list: waits (1), falls from 240 above its place (2), stays there (3) |
| `RepeatSound` | 3 | 048, 089, 124 | a sound every 30 or 60 frames |
| `ScreenShade` | 3 | 027, 029, 117 | a dark quad fades in over the screen |
| `ScrollBackdrop` | 3 | 074, 078, 127 | a sprite behind the map whose texture scrolls down |
| `TiledScroll` | 3 | 044, 089, 122 | a screen-sized sprite of a small tile (texture window) that scrolls with the player |
| `TopShade` | 3 | 002, 020, 036 | the top of the screen darkens in 64 frames |
| `TwinGrids` | 3 | 073, 084, 125 | two 8 x 8 grids of textured quads in 3D (GTE) |
| `ActorBounce` | 2 | 061, 126 | an actor bounces off to one side |
| `ActorSlide` | 2 | 098, 109 | an actor moves off by a fixed step for 16 frames |
| `ActorWalkOff` | 2 | 061, 126 | an actor walks off to the right |
| `AnimRing` | 2 | 043, 121 | 8 circling a point, the ring growing and shrinking |
| `BottomShade` | 2 | 064, 123 | the bottom of the screen is darkened |
| `Caption` | 2 | 077, 104 | a small sprite that fades in (and out) at a fixed place |
| `CentreAnim` | 2 | 073, 125 | one animation in the middle of the screen |
| `CentreSlide` | 2 | 073, 125 | one animation that slides to the middle of the screen |
| `Circlers` | 2 | 035, 118 | 8 circling random points of the screen |
| `FlashSource` | 2 | 068, 086 | every 4th frame a short animation somewhere on the screen (Map_StepOneShot) |
| `Hoppers` | 2 | 035, 118 | up to 12 small ones that circle a point, hop and make sounds |
| `InwardSpark` | 2 | 048, 124 | a spark that falls in towards a point above the middle of the screen |
| `LeaderBlink` | 2 | 067, 120 | the leader blinks |
| `Lightning` | 2 | 081, 108 | flashes of the map's tint at random times |
| `Orbiters` | 2 | 003, 019 | two circle the leader and fly off, leaving a trail |
| `OutwardSpark` | 2 | 048, 124 | a spark that flies out from it |
| `PartyWalkOff` | 2 | 061, 126 | the party walks off to the right |
| `RandomSound` | 2 | 014, 089 | a sound of the map now and then (RandomSoundB: a second one) |
| `Risers` | 2 | 092, 107 | particles rising from the bottom of the screen |
| `ScreenFrame` | 2 | 045, 050 | a wide sprite with two narrow ones at the sides, over the screen |
| `ScreenTexture` | 2 | 016, 045 | a dark texture (subtracted) over the whole screen |
| `SparkBurst` | 2 | 073, 125 | sparks that fly in to the middle of the screen from a ring about it (Map_StepBurstSpark) |
| `SpriteField` | 2 | 003, 020 | 15 sprites at the places of a table, moving with the player |
| `SwayRisers` | 2 | 000, 002 | 8 rising with a sideways swing |
| `TintTimeline` | 2 | 038, 047 | a fixed timeline of tints |
| `TumblingQuads` | 2 | 005, 102 | 32 coloured quads that turn in 3D while they fly (GTE) |
| `Twinkles` | 2 | 003, 019 | two that play again and again at random spots by a place |
| `TwoLayerScroll` | 2 | 018, 106 | two tiled sprites scrolling at two speeds |
| `ActorAnim` | 1 | 088 | one animation at an actor, once |
| `ActorBob` | 1 | 080 | 10 actors bob up and down on the wave of Band |
| `ActorCircles` | 1 | 084 | 4 actors go round in small circles |
| `ActorSpots8` | 1 | 000 | an actor moves to one of 8 spots at random (ActorSpots4, ActorSpots10) |
| `ActorStack` | 1 | 106 | keeps one actor on top of another |
| `ActorSwap` | 1 | 049 | two actors change places in a half circle |
| `BandShade` | 1 | 076 | the band between the bars of Letterbox darkens towards the bottom |
| `Blast` | 1 | 083 | a blast at a place the script gives, and two that rise from it (Map_StepBlastRiser, Map_StepBlastRiserFast) |
| `CornerShade` | 1 | 066 | a purple shade over the screen, brighter in two corners (subtracted) |
| `Dawn` | 1 | 014 | the map goes from dark blue to its full colours |
| `DoubleScroll` | 1 | 060 | two textures behind the map, scrolling at two speeds |
| `FadingBackdrop` | 1 | 106 | a picture behind the map that fades out when the script asks |
| `FadingTrio` | 1 | 104 | 3 that come up out of the dark, draw together and fade again |
| `FallWatch` | 1 | 066 | no picture: an actor that falls goes to its state 8, once |
| `FlashTimeline` | 1 | 083 | 7 flashes with a sound at fixed times |
| `FlierSource` | 1 | 104 | sends off fliers (Map_StepFlier) |
| `FlightSky` | 1 | 000 | the sky while the player flies: six textured quads in 3D (GTE) |
| `FloatLayers` | 1 | 062 | two sets of large sprites float past, behind and before the map |
| `FloatScreen` | 1 | 046 | a texture and four large sprites float past behind the map |
| `Fountain` | 1 | 107 | a fountain of 64 particles |
| `Horizon` | 1 | 038 | what lies behind the pass: bands, a row of quads and a ground in 3D (GTE) |
| `LastSeenAnim` | 1 | 046 | what the actor of Map_ActorRoute leaves on the screen where it was last seen |
| `LeftCover` | 1 | 077 | a black cover that comes in from the left with the script's scroll |
| `Letterbox` | 1 | 076 | black bars at the top and the bottom of the screen |
| `LineWave` | 1 | 080 | the screen as 240 lines, the even and the odd ones waving apart |
| `LoneOrbiter` | 1 | 019 | one orbiter that flies along lines (Path) or rises (Rise), leaving a trail |
| `LoneRiser` | 1 | 083 | one that rises from below the screen |
| `MiddleFallers` | 1 | 076 | 28 that fall through the middle of the screen |
| `MiddleShade` | 1 | 105 | the middle of the screen darkens, as much as script variable 0 says |
| `MirrorBackdrop` | 1 | 096 | a picture behind the map and its mirror image, with a colour cycle |
| `MirrorScroll` | 1 | 053 | a texture behind the map, mirrored about the middle, that scrolls with the player |
| `Orbiters8` | 1 | 003 | 8 round the middle of the screen that fly off (Map_StepOrbiters) |
| `OvalBurst` | 1 | 005 | a burst of 22 that spreads twice as wide as high |
| `Passers` | 1 | 000 | 2 that pass over the screen of the world map, hidden while the player flies |
| `PlaceBurst` | 1 | 076 | a burst of 24 at a place the script gives |
| `PlaceTimeline` | 1 | 083 | 6 animations at fixed times and places of the map |
| `QuadRow` | 1 | 106 | a row of 11 quads into the depth (GTE) |
| `ReadyGo` | 1 | 005 | two words before a game starts, moved in three ways (Map_StepReadyGoSpin, Slide, Rise) |
| `RisingStrips` | 1 | 083 | two rows of 24 two-pixel strips that wave and rise |
| `RisingTower` | 1 | 092 | a tower of ten parts that rises out of the ground |
| `RowAnims` | 1 | 080 | 5 animations in a row that play again and again, with a sound |
| `RushBand` | 1 | 076 | a mirrored band that rushes to the left |
| `RushPoints` | 1 | 076 | 128 points that rush towards the eye (GTE) |
| `ScreenBurst` | 1 | 041 | a burst of 8 out from above the middle of the screen |
| `ScreenGlow` | 1 | 076 | the band between the bars goes to white, or comes back from it |
| `ScrollFallers` | 1 | 077 | 4 that fall past while the script scrolls the map |
| `Sinkers` | 1 | 041 | 3 that sink down the screen, one after the other, leaving short animations (Map_SpawnOneShot) |
| `SparkRing` | 1 | 000 | sparks on a circle (Map_StepRingSpark) |
| `SplashingActor` | 1 | 092 | an actor moves in one direction, with a splash where it goes under |
| `Spray` | 1 | 076 | 128 points that spray out from the middle and grow |
| `StillBackdrop` | 1 | 051 | a picture that stands still behind the map |
| `Streaks` | 1 | 089 | every 12 frames three that fly right (Map_StepStreak) |
| `TargetLines` | 1 | 049 | 30 lines that shoot from random points to one target |
| `TileGrid` | 1 | 001 | a 5 x 6 grid of semi-transparent quads that scrolls with the player |
| `TintSway` | 1 | 024 | the map's red and green sway between two tints |
| `TintWave` | 1 | 076 | the map's tint swings |
| `TripleScroll` | 1 | 095 | three textures that scroll down at three speeds, under a quad with waves of colour |
| `WorldDrifters` | 1 | 000 | 3 drifting slowly over the world map, their grey following the zoom |
| `ZoomLines` | 1 | 018 | 64 lines and dots that fly towards the eye (GTE) |

**The functions** the scripts call, helpers and behaviours of actors:

| function | programs | which | what it does |
|---|---|---|---|
| `Map_FindActor` | 38 | 000, 005, 018, 030, 031, 032, 033, 037, 038, 040, 041, 044, 046, 049, 050, 051, 058, 061, 062, 063, 065, 066, 077, 080, 083, 084, 087, 088, 089, 091, 092, 096, 098, 106, 109, 119, 122, 126 | The first actor of the map whose definition has the given kind, or the number of actors |
| `Map_PushTouchedActor` | 25 | 002, 004, 009, 011, 012, 014, 023, 027, 029, 030, 031, 032, 033, 036, 037, 040, 047, 050, 054, 061, 067, 117, 119, 120, 126 | script, when the P-Glove (TOOL_P_GLOVE) hits an actor: the actor the leader touches is pushed off (ACTF_PUSHED) the way the player faces |
| `Map_HealParty` | 18 | 002, 013, 014, 015, 016, 020, 021, 022, 023, 028, 036, 043, 050, 059, 063, 079, 105, 121 | script: gives every character of the party its HP (unless it has Disease) and MP back |
| `Map_ReleaseActors` | 14 | 004, 013, 016, 030, 031, 032, 033, 034, 037, 051, 052, 064, 119, 123 | script: lets go (held 0) of the actors of a few kinds (Map_ReleaseActors35, Map_ReleaseActors40: by the kind, in 009) |
| `Map_IsAnimDone` | 12 | 003, 019, 041, 053, 057, 067, 080, 083, 088, 089, 092, 120 | 1 once a record's animation has played to the end, or is stopped |
| `Map_ProjectActors` | 12 | 037, 040, 044, 046, 050, 058, 062, 063, 065, 066, 119, 122 | script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 \| variable 2, and lets the GTE project them (animation flag 2) |
| `Map_SetFootprintSound` | 11 | 002, 008, 010, 012, 013, 014, 018, 026, 035, 063, 118 | script: the footprints of the map sound with a sound of the map |
| `Map_GetJumpState` | 10 | 005, 037, 041, 045, 053, 055, 062, 066, 071, 119 | script: the player's jump, 0 while there is none |
| `Map_SetFlag` | 9 | 037, 038, 041, 049, 051, 061, 066, 119, 126 | Sets flag n of the game (gameFlags) |
| `Map_FlattenActors` | 7 | 037, 050, 058, 062, 065, 066, 119 | script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 \| variable 2, and draws them flat again (animation flag 2 off; see Map_ProjectActors) |
| `Map_SetHurtSound` | 7 | 038, 042, 048, 058, 065, 069, 124 | script: a hurting floor sounds with a sound of the map |
| `Map_TakeActorItem` | 7 | 037, 038, 041, 051, 061, 119, 126 | script: sets flag 0x1E0 while the leader touches an actor, and takes the item from the definition of the first actor of kind script variable 1 |
| `Map_PlaceRudyOffMap` | 6 | 015, 023, 030, 031, 032, 033 | script: puts Rudy on a map, but outside of it |
| `Map_SetStepSound` | 6 | 000, 012, 046, 063, 067, 120 | script: the leader's steps sound with a sound of the map (Map_ResetStepSound: as usual again) |
| `Map_TeachForce` | 6 | 012, 014, 016, 056, 062, 066 | script: a character learns its third or fourth Force command |
| `Map_PlaceCecilia` | 5 | 020, 027, 028, 029, 117 | script: puts Cecilia at a place on a map |
| `Map_ResetActorsFacing` | 5 | 006, 027, 029, 116, 117 | script: the actors of a few kinds show their facing afresh (facing -1); Map_ResetActorsFacing5E, Map_ResetActorsFacing8B by the kind |
| `Map_SetPartyLayer` | 5 | 037, 067, 071, 119, 120 | script: puts the party on the layer of the spot it stands on (layerSpots) |
| `Map_ToggleActorsHeld` | 5 | 002, 020, 036, 068, 086 | script: lets the actors stand still, or move again (RUNF_ACTORS_HELD) |
| `Map_HurtParty` | 4 | 053, 057, 067, 120 | script: every character of the party loses 42 or 92 HP, down to 1 at the least |
| `Map_IsLeaderShown` | 4 | 044, 067, 120, 122 | 1 while the party leader is on the screen and does not fall, else 0 |
| `Map_CureCecilia` | 3 | 027, 029, 117 | script: clears every state of Cecilia (character 2) |
| `Map_FaceActorsDown` | 3 | 027, 029, 117 | script: the actors of kind 0x8B show their facing down |
| `Map_GetPlayerDir` | 3 | 002, 013, 060 | script: the direction the player faces |
| `Map_GrowActors` | 3 | 027, 029, 117 | script: lets every actor of kind script variable 18 grow, each at its own random speed (scaleSpeedX, 1..256) |
| `Map_IsActorGrown` | 3 | 027, 029, 117 | script: 1 once the first actor of kind script variable 18 has grown to full scale (0x1000, where it is held); its own scale (BODYF_SCALED) then goes off |
| `Map_IsNameRight` | 3 | 036, 051, 057 | script, after the name entry: 1 when the name in script variable 0 is rightName (Map_IsNameRightVar9: variable 9) |
| `Map_PlaceCeciliaAtActor` | 3 | 027, 029, 117 | script: puts Cecilia (character 2) on map 29, where the actor of kind 0x8B stands, facing down |
| `Map_PutActorsAtPlace` | 3 | 027, 029, 117 | script: puts the actors of kind script variable 18 at the place script variable 26 names (Map_PutActorsAtPlaceUp6, Up12: 6 or 12 higher, on layer 0) |
| `Map_PutActorsBehindMap` | 3 | 040, 061, 126 | the actors of 12 kinds are drawn behind the whole map from now on (animation flag 0x400); no caller |
| `Map_RestCecilia` | 3 | 027, 029, 117 | script: Map_RestParty for Cecilia (character 2) alone: her HP (unless she has Disease) and MP full, and her luck one step up or down by chance |
| `Map_SetWideTouchA6` | 3 | 027, 029, 117 | script: some kinds of actors start their scripts on touch, in a wider extent (Map_SetWideTouchAB: other kinds) |
| `Map_StopEncounters` | 3 | 011, 034, 052 | script: no more random encounters in the map's first three rectangles |
| `Map_ClearFlag` | 2 | 049, 066 | Clears flag n of the game (gameFlags) |
| `Map_DrainParty` | 2 | 021, 022 | script: takes 9999 HP and MP from every character of the party, but leaves it 1 of each; Rudy (character 0) keeps his MP |
| `Map_GetLeaderArea` | 2 | 037, 119 | script: which part of the map the leader is in, 0..3 (Map_GetLeaderSpot: which of three spots, 1..3) |
| `Map_IsActorAnimDone` | 2 | 005, 046 | 1 once an actor's animation has played to the end, or is stopped |
| `Map_IsLeaderNorth` | 2 | 037, 119 | script: 1 while the party is above z 0x29D of the map, else 0 |
| `Map_IsLeaderStanding` | 2 | 036, 050 | 1 while the party leader is on the screen and neither falls nor drops, else 0 |
| `Map_MoveActorsDown` | 2 | 048, 124 | script: moves every actor of kind script variable 18 down by 64 (z) |
| `Map_PlaceJack` | 2 | 016, 036 | script: puts Jack at a place on a map |
| `Map_PlaceParty` | 2 | 040, 063 | script: puts the three characters at places of their own on this map (charMaps, places) |
| `Map_PlaceRudy` | 2 | 002, 016 | script: puts Rudy at a place on a map |
| `Map_PutActorsOnLayer0` | 2 | 058, 065 | script: puts the actors of kind 0x6E on layer 0 (Map_PutActorsOnLayer1: 1) |
| `Map_RestoreEncounters` | 2 | 067, 120 | script: gives the map's first 31 rectangles their kept encounters back (Map_SaveEncounters), or none while script variable 0 is 0 |
| `Map_RestoreMapCluts` | 2 | 002, 020 | script: loads the map's colour tables as they were (after Map_StepGreyMap) |
| `Map_RunColumnScroll` | 2 | 064, 123 | script: sets the running Map_StartColumnScroll effect off (workF 1: it speeds up, runs and slows down again) |
| `Map_SaveEncounters` | 2 | 067, 120 | script: keeps the encounters of the map's first 31 rectangles, for Map_RestoreEncounters |
| `Map_SetActorsOnTouch` | 2 | 006, 116 | script: the actors of 18 kinds start their scripts on touch, from any side (flags 0x10008) |
| `Map_SetFade` | 2 | 081, 108 | main's Gfx_SetFade once more; no caller |
| `Map_SetPushSound` | 2 | 045, 051 | script: a pushing floor sounds with a sound of the map (Map_ClearPushSound: with none) |
| `Map_TestFlag` | 2 | 049, 066 | Flag n of the game (gameFlags): -1 if set, else 0 |
| `Map_ClearActorDir` | 1 | 040 | script: the first actor of kind script variable 18 gets no direction and no facing (-1) |
| `Map_DropFlakeAtActor` | 1 | 083 | script: starts one flake of Flakes at an actor |
| `Map_EnterBestTime` | 1 | 005 | script of the race: enters the time in "Best 5 Runners!!" (with Map_InitRunnerNames, Map_CopyRunnerName) |
| `Map_GatherParty` | 1 | 049 | script: the party gathers at the leader |
| `Map_GetChickenRun` | 1 | 005 | script of the Ultimate Chicken: how the run stands (with Map_StartChickenBrake, Map_GetChickenStop, Map_IsKnockDone, Map_GetChickenColumn) |
| `Map_GetTargetRing` | 1 | 005 | script of a prize game: how far the actor is from the target, in rings |
| `Map_HealCecilia` | 1 | 028 | script: Map_HealParty for Cecilia alone |
| `Map_IsInEarthGolem` | 1 | 000 | script: 1 while the player rides the Earth Golem |
| `Map_IsLeaderAtSpot` | 1 | 066 | script: 1 while the leader is inside one small rectangle |
| `Map_KeepLeaderPlace` | 1 | 004 | script: keeps the leader's place (Map_RestoreLeaderPlace puts the leader back there) |
| `Map_MovePartyToMap20` | 1 | 019 | script: Rudy and Jack are on map 20 from now on, if they were on map 3 |
| `Map_PlaceChosenParty` | 1 | 040 | script: puts the characters that script variables 22..24 choose at places of their own |
| `Map_PlaceUnflaggedParty` | 1 | 049 | script: puts each character whose flag is clear at a place of its own |
| `Map_SaveActor6EPlace` | 1 | 046 | script: keeps the place of an actor (Map_SaveActor62Place; Map_RestoreActor6EPlace puts it back) |
| `Map_SetActorExtents` | 1 | 014 | script: every actor of kind 0x2F and up gets an extent of 16 x 16 about a point 4 above its feet |
| `Map_SetRect7Encounters1` | 1 | 069 | script: rectangle 7 of the map gets encounter set 1 (Map_SetRect7Encounters2: set 2) |
| `Map_StopColumnScroll` | 1 | 076 | script: lets the running Map_StartColumnScroll effect slow down to a stop (workF 1) |
| `Map_TeachAllForces` | 1 | 004 | gives the three characters all four Force commands; no caller |
| `Map_TeachSummonForce` | 1 | 040 | script: gives the three characters their second Force command |
| `Map_TouchActor5C` | 1 | 047 | script: makes the leader touch the actor of kind 0x5C |
| `Map_TurnActorDown` | 1 | 040 | script: turns the first actor of kind script variable 18 to face down |
| `Map_ActorCrumblingFloor` | 5 | 036, 044, 067, 120, 122 | a floor that shakes 32 frames after the leader steps on it, and falls |
| `Map_ActorFloorTrap` | 2 | 036, 050 | a trap: the leader on it for 30 frames sets off its animation, which knocks the leader back |
| `Map_ActorLungeDown` | 2 | 036, 050 | waits for the leader in front of it, strikes and draws back (Map_ActorLungeLeft, Map_ActorLungeRight) |
| `Map_ActorWalkRect` | 2 | 067, 120 | walks round a rectangle |
| `Map_ActorMirrorLeader` | 1 | 062 | the leader's mirror image: makes the leader's steps the other way round (with Map_ClipActorStep, Map_ReadGroundKinds) |
| `Map_ActorMole` | 1 | 005 | a mole of "Lucky Mole Catching" (with Map_PutMoleOnTile) |
| `Map_ActorRoute` | 1 | 046 | walks one of eight routes, swaying |
| `Map_ActorSway` | 1 | 053 | sways left and right about its place |

**The places.** Map n is entry n of the archive. The place is `placeNames[n]` of main (the name the field
and the save screens show for `gameState.map`), which is strong evidence, except for three second copies
whose name does not fit. Maps 74-109 and 127 have an empty name: their place comes from the scripts (which
maps link to them and where they go, and what is said there), which is weaker. "Functions" counts those of
the map unit, without main and the common unit, "left" those that are still `func_`.

| map | place | evidence | effects | functions | left |
|---|---|---|---|---|---|
| 0 | Filgaia | `placeNames`; the world map (worldMode) | 9 | 21 | 0 |
| 1 | Elw World | `placeNames`; the world map of the Elws | 1 | 2 | 0 |
| 2 | Surf Village | `placeNames` | 3 | 14 | 1 |
| 3 | Curan Abbey | `placeNames` | 5 | 13 | 0 |
| 4 | Adlehyde | `placeNames` | - | 5 | 0 |
| 5 | Adlehyde | `placeNames` | 9 | 29 | 0 |
| 6 | Adlehyde Castle | `placeNames` | - | 3 | 0 |
| 7 | Milama Village | `placeNames` | - | 0 | 0 |
| 8 | Baskar Village | `placeNames` | - | 1 | 0 |
| 9 | Port Timney | `placeNames` | - | 3 | 0 |
| 10 | Timney Harbor | `placeNames` | - | 1 | 0 |
| 11 | Saint Centour | `placeNames` | - | 2 | 0 |
| 12 | Ship Graveyard | `placeNames` | - | 5 | 0 |
| 13 | Rosetta Town | `placeNames` | - | 4 | 0 |
| 14 | Court Seim | `placeNames` | 3 | 11 | 0 |
| 15 | Tarjon Village | `placeNames` | - | 2 | 0 |
| 16 | Vassim's Lab | `placeNames` | 1 | 7 | 0 |
| 17 | Ancient Arena | `placeNames` | 1 | 2 | 0 |
| 18 | Elw Pyramid | `placeNames` | 4 | 14 | 0 |
| 19 | Sealed Library | `placeNames` | 6 | 13 | 0 |
| 20 | Curan Abbey | `placeNames` | 3 | 10 | 0 |
| 21 | Isolated Guild | `placeNames` | - | 2 | 0 |
| 22 | Isolated Guild | `placeNames` | - | 2 | 0 |
| 23 | Adlehyde | `placeNames` | - | 3 | 0 |
| 24 | Forest Mound | `placeNames` | 1 | 2 | 0 |
| 26 | Graveyard Docks | `placeNames` | - | 1 | 0 |
| 27 | Adlehyde | `placeNames` | 12 | 33 | 0 |
| 28 | Adlehyde Castle | `placeNames` | - | 3 | 0 |
| 29 | Adlehyde | `placeNames` | 12 | 33 | 0 |
| 30 | Adlehyde | `placeNames` | 1 | 6 | 0 |
| 31 | Adlehyde | `placeNames` | 1 | 6 | 0 |
| 32 | Adlehyde | `placeNames` | 1 | 6 | 0 |
| 33 | Adlehyde | `placeNames` | 1 | 6 | 0 |
| 34 | Sacred Shrine | `placeNames` | - | 2 | 0 |
| 35 | Berry Cave | `placeNames` | 5 | 9 | 0 |
| 36 | Memory Temple | `placeNames` | 6 | 17 | 1 |
| 37 | Lolithia's Tomb | `placeNames` | 2 | 17 | 1 |
| 38 | Mountain Pass | `placeNames` | 5 | 14 | 0 |
| 39 | Secret Passage | `placeNames` | - | 0 | 0 |
| 40 | Guardian Shrine | `placeNames` | 1 | 11 | 0 |
| 41 | Mount Zenom | `placeNames` | 7 | 20 | 0 |
| 42 | Maze of Death | `placeNames` | - | 1 | 0 |
| 43 | Sweet Candy | `placeNames` | 1 | 3 | 0 |
| 44 | Cage Tower | `placeNames` | 3 | 9 | 0 |
| 45 | Sand River | `placeNames` | 2 | 7 | 0 |
| 46 | Pleasing Garden | `placeNames` | 4 | 15 | 0 |
| 47 | Ghost Ship | `placeNames` | 3 | 8 | 0 |
| 48 | Volcannon Trap | `placeNames` | 6 | 16 | 0 |
| 49 | Tripillar | `placeNames` | 4 | 15 | 0 |
| 50 | Giant's Cradle | `placeNames` | 5 | 12 | 0 |
| 51 | Epitaph Sea | `placeNames` | 4 | 14 | 0 |
| 52 | Sacred Shrine | `placeNames` | - | 2 | 0 |
| 53 | Photosphere | `placeNames` | 6 | 10 | 0 |
| 54 | Dragon Shrine | `placeNames` | - | 1 | 0 |
| 55 | Wandering Isle | `placeNames` | 1 | 3 | 0 |
| 56 | Dead Sanctuary | `placeNames` | - | 1 | 0 |
| 57 | Demon's Lab | `placeNames` | 2 | 7 | 0 |
| 58 | Gate Generator | `placeNames` | 1 | 8 | 0 |
| 59 | Forest Prison | `placeNames` | 2 | 5 | 0 |
| 60 | De Le Metalica | `placeNames` | 1 | 3 | 0 |
| 61 | Gemini's Corpse | `placeNames` | 4 | 13 | 0 |
| 62 | Heaven Corridor | `placeNames` | 2 | 10 | 0 |
| 63 | Pandemonium | `placeNames` | - | 7 | 0 |
| 64 | Arctica Castle | `placeNames` | 4 | 8 | 0 |
| 65 | Gate Generator | `placeNames` | 1 | 8 | 0 |
| 66 | Ka Dingel | `placeNames` | 2 | 13 | 0 |
| 67 | Malduke | `placeNames` | 5 | 17 | 0 |
| 68 | Gate Generator | `placeNames` | 6 | 11 | 0 |
| 69 | Malduke | `placeNames` | - | 3 | 0 |
| 70 | The Abyss | `placeNames` | 1 | 2 | 0 |
| 71 | Malduke | `placeNames` | - | 2 | 0 |
| 72 | Malduke | `placeNames` | - | 0 | 0 |
| 73 | Malduke | `placeNames` | 6 | 11 | 0 |
| 74 | the demons' talk after the Guardian Shrine | from 40, to 79 and 81; the texts | 3 | 6 | 0 |
| 75 | an event after Lolithia's Tomb | from 37 and 119, to and from the world map | - | 0 | 0 |
| 76 | an event with a cocoon | no links; the texts | 12 | 27 | 0 |
| 77 | an event after Adlehyde Castle | from 6 and 116, to 28 | 5 | 11 | 0 |
| 78 | another talk of the demons | from 9, 11 and 41, to 79 and 81 | 3 | 6 | 0 |
| 79 | the place of the seal | from 74, 78 and 127, to 14; the texts | 3 | 7 | 0 |
| 80 | an event after the Ghost Ship | from 47, to 26 | 4 | 10 | 0 |
| 81 | the fallen Photosphere | from 74, 78 and 127, to 23 and 99; the texts | 4 | 8 | 0 |
| 82 | an event before the Photosphere | from the world map and 100, to 53 | - | 0 | 0 |
| 83 | the sky over Adlehyde | from 27, 29, 56, 57 and 117, to 27 and 58 | 8 | 18 | 0 |
| 84 | near Adlehyde | from 68 and 86, to 108; the texts | 5 | 11 | 0 |
| 85 | an event before the Dragon Shrine | from the world map, to 54; the texts | - | 0 | 0 |
| 86 | the Gate Generator | from 58 and 65, to 84; shares its effects with map 68 | 6 | 11 | 0 |
| 87 | an event at Court Seim | to and from 14 | 2 | 5 | 0 |
| 88 | an event after the Forest Mound | from 24, to 28 | 4 | 9 | 0 |
| 89 | aboard Bartholomew's ship | to and from 28; the texts | 7 | 15 | 0 |
| 90 | an event before the world map | from 105, to the world map | - | 0 | 0 |
| 91 | an event with a narration | to and from 106 | 2 | 4 | 0 |
| 92 | an event after Arctica Castle | from 64 and 123; the texts | 5 | 11 | 0 |
| 93 | an event before Ka Dingel | to and from the world map and 66 | - | 0 | 0 |
| 94 | no place known | no links | - | 0 | 0 |
| 95 | an event between Ka Dingel and Malduke | from 66, 67 and 120, to 66, 67 and 96 | 1 | 2 | 0 |
| 96 | an event after map 95 | from 95, to 107 | 7 | 13 | 0 |
| 97 | the epilogue, part 2 | from 107, to 101 | - | 0 | 0 |
| 98 | a dream at Vassim's Lab | to and from 16; the texts | 6 | 14 | 0 |
| 99 | aboard Bartholomew's ship | from 81 and 108, to 28; the texts | - | 0 | 0 |
| 100 | the demons' talk after the Volcannon Trap | from 48 and 124, to 82 | 2 | 4 | 0 |
| 101 | the epilogue, part 3 | from 97, to 102 | - | 0 | 0 |
| 102 | the epilogue, part 4 | from 101, to 103 | 2 | 6 | 0 |
| 103 | the epilogue, part 5 | from 102, to 104 | - | 0 | 0 |
| 104 | the epilogue, the last part | from 103, no links on | 4 | 7 | 0 |
| 105 | the ruins under Adlehyde Castle | from 28 and 30..33, to the world map and 90; the texts | 1 | 3 | 0 |
| 106 | Pandemonium | from 63 and 91, to 91 and 123 | 6 | 13 | 0 |
| 107 | the epilogue, part 1 | from 96, to 97 | 2 | 5 | 0 |
| 108 | the fallen Photosphere | from 84, to 23 and 99; a second copy of map 81 | 4 | 8 | 0 |
| 109 | an event at Vassim's Lab | to 16; shares its effects with map 98 | 6 | 14 | 0 |
| 110 | Forgotten Ruins | `placeNames` | - | 0 | 0 |
| 111 | Illusion Temple | `placeNames` | - | 0 | 0 |
| 112 | Deserted Island | `placeNames` | - | 0 | 0 |
| 113 | Ancient Altar | `placeNames` | - | 0 | 0 |
| 114 | Snow Ravine | `placeNames` | - | 0 | 0 |
| 115 | Photosphere | `placeNames` | - | 0 | 0 |
| 116 | Adlehyde Castle | `placeNames`; a second copy of map 6 (the same functions) | - | 3 | 0 |
| 117 | Adlehyde | `placeNames`; a second copy of map 29 (the same functions) | 12 | 33 | 0 |
| 118 | Berry Cave | `placeNames`; a second copy of map 35 | 5 | 9 | 0 |
| 119 | Lolithia's Tomb | `placeNames`; a second copy of map 37 | 2 | 17 | 1 |
| 120 | Malduke | a second copy of map 67: the same functions, and the scripts' links go to 69, 71, 72, 73, 95 and 125. `placeNames` says "Mountain Pass" | 5 | 17 | 0 |
| 121 | Sweet Candy | `placeNames`; a second copy of map 43 | 1 | 3 | 0 |
| 122 | Cage Tower | `placeNames`; a second copy of map 44 | 3 | 9 | 0 |
| 123 | Arctica Castle | a second copy of map 64, by its functions. `placeNames` says "Sand River" | 4 | 8 | 0 |
| 124 | Volcannon Trap | `placeNames`; a second copy of map 48 | 6 | 16 | 0 |
| 125 | Malduke | a second copy of map 73, by its functions. `placeNames` says "Wandering Isle" | 6 | 11 | 0 |
| 126 | Gemini's Corpse | `placeNames`; a second copy of map 61 | 4 | 13 | 0 |
| 127 | another talk of the demons | to 79 and 81; a second copy of map 78 | 3 | 6 | 0 |

**What is left.** Four of the 993 functions of the map units keep `func_`, because nothing shows a role: two empty
ones (002 `func_8015E090`, 036 `func_8015C1C8`) and two without a caller that only return 0 (037 `func_8015E25C`, 119
`func_8015BA30`). All the data the C uses has a name. Every program still has some 23 `INCLUDE_RODATA` blocks
(the descriptor at 0x8014F040, the scripts and the tables it points at); `reports/mapdata.md` describes them and
`tools/dk make maps` lists them. Reading the scripts showed that variables 20 to 48 of the script block are the current
map's own work variables, with another use in every map: they are the arrays `scriptBlock_t.mapVars` and `mapVars30`
(lane 147).

**Proposed lanes:**

| lane | programs | data |
|---|---|---|
| the map data, by script | all 127: the descriptor and what it points at, after `fldMap_t` (the same blocks in every program) | about 3600 blocks |

File names of the units (`map_common.c`, one per map) are a round of their own, for all modules at once.

### Part 2: data, flags and what blocks the rest

- **Compile flags:** the CDSTG modules build with -G0 (the per-module `GSIZE`). Evidence: no map
  program has a $gp-relative access, the exec headers have gp0 0, and cdstg001's 8-byte handler
  table is in .data and reached with lui/addiu (-G8 puts it in .sdata, and the link fails).
- **Handler tables:** in C (`mapHandler_t <table>[n]`, the map unit's .data subsegment) in the 73 programs
  with the 0xB0 or 0x98 main (and, since part 3, the 12 with the 0xE0 main), with a prototype for every
  handler: start `( s32 n )`, step with the arguments its body reads of main's (record, argv, the table's
  unk_14). Ten handlers sit in both slots and keep the start form. (Part 2 left the 12 programs with the 0xE0
  main in asm; part 3 converted them, see below.)
- **The 32 records of a map:** the map descriptor (rodata at 0x8014F040) points at a table of 32
  0x20-byte records in the map unit's data: main's `progRec_t` (progRecs), declared as
  such per program. The map programs use the 0x18 bytes past unk_4 as their own: over all update
  handlers of the 127 programs the accesses are words at +8, +C, +10 and halfwords at +14..+1E,
  with no conflict. Part 3 gave the type these members (header grant), and the 33 drafts that
  waited for them are C.
- **0xE0 programs:** their handler tables are C too (part 3): the table is plain data, each
  handler declared as its body reads its arguments; the (-argc, argv) call goes through the
  unprototyped update slot that already carries the R25 exception.
- **Memory past the program:** some programs use addresses past t_size (cdstg076's SVECTOR table
  rushPoints, for example): their bss. The modules do not model it yet; C declares such data
  `extern` and the linker resolves it from the undefined-symbols list.
- **scriptBlock** (interface +0x44) is read at +0x58, +0x5C, +0x60 and +0x68 by several maps; part 3
  made them members of `scriptBlock_t` (header grant).

### Part 4: primitives, record tables, the cluster of 027/029/117

- **Primitive tables are libgpu types.** The map programs keep their GPU primitives per buffer
  in their data (most past the image, see below): `SPRT [2][4]` and `DR_MODE [2]` (cdstg074, 078,
  100, 127), `SPRT [2]` (074, 078, 127, 073, 125), `POLY_G4 [2]` (027, 029, 117). The builders use
  the libgpu macros (`setUV0`, `setWH`, `setXY0`, `setXY4`, `setRGB0..3`, `getClut`, `getTPage`,
  `addPrim`). Two forms recur and are not libgpu's:
  - the tag is written as a whole word (`p->tag = 4 << 24`), then `setcode` with the combined
    code (0x65 = sprite with shading off, 0x3A = semi-transparent POLY_G4): RULE-EXCEPTION R31 at
    each site, as in main's 9EC7C;
  - a DR_MODE is built in place (tag word 2 << 24, `_get_mode`, no texture window). libgpu.h has
    only the function SetDrawMode (its macro came with library 4.6), and retail evaluates the
    primitive's address afresh at each of the three stores, which only a macro argument gives:
    `setStgDrawMode` in `include/cdstg/cdstg.h` (invented name).
- **argv is main's frame struct.** The step handlers read two ordering tables from what main
  passes as argv: +0 (entry 511, cdstg074) and +0xC (entry 1, cdstg027). `mapOts_t`
  (cdstg.h) models just that; main's own type for it is still open (AGENTS.md deferred list).
  Handlers that use it are declared `( rec, mapOts_t *arg, s32 buf )`: the third argument
  (interface +0x14) is the buffer index.
- **Record and place tables in C.** cdstg074, 078, 100 and 127 now have their whole map unit
  .data in C (`mainIface`, the 6-entry place table `mapPlace_t` of cdstg.h, the handler
  table): one `.data` subsegment per program from the pointer on. In 027/029/117 the place
  tables (`s16` index, `s32 [6]` x / y / flag) are typed in the unit header; their .data is still
  asm.
- **Memory past the image (task 3, not done):** the record, animation and primitive tables of
  most programs lie in the zero tail of the image and past `t_size` (bss: the header's b_addr /
  b_size are 0, and NONE2 does not clear it). They stay `extern` in the unit headers, resolved
  from the asm labels or the undefined-symbols list. Modelling them as NOLOAD needs, per
  program, the end of .data (after the common table), a `bss_size` covering the highest address
  used, and the zero tail up to `t_size` as an `exe_padding`-style bin segment, as in main.
- **The 0x268 / 0x244 classes (027/029/117)** closed in plain C: no wall was left once the
  step handler's structure (unk_4 < 0 first, then the delay, then the drift, then the
  animation-end test through an `entry` local) was right. Their whole cluster (20 classes)
  is C except four functions:
  - Map_StepPlaceFall (0x144) and Map_StartGroupRisers (0x1D8): exact only with members of scriptBlock
    that game_state.h does not have (header request below); parked with a draft;
  - Map_StartTintFlicker (0xD4): retail stores the fade's unk_8, reads it back and stores it again
    (`sh; lhu; sh` through two copies of the pointer): the no-op-store pattern of the deferred
    list (Snd_PlayMusic, Fld_ScrTimer), a third case; not drafted;
  - cdstg117's two own functions.
- **Unused computations (R36).** cdstg074's 0x26C update computes `rec->y / 16 % 256` and
  never uses it; retail keeps the division's rounding step. The sibling update of the same
  program makes that value its sprite's v0, so the dead copy is a copy-paste leftover: an R36
  local, in its 4 programs.
- **Parked walls:** cdstg035/118 Map_StepHoppers (tile lookup: retail loads the
  four view fields first and keeps mainIface in a register; permuter without an honest
  state); cdstg073/125 Map_StartCentreSlide and Map_StepCentreSlide (exact with scriptBlock +0x50/+0x54 as
  s32, header request); cdstg035 Map_StartWaveStrips / Map_StepWaveStrips (a 120-polygon wave with a
  texture window built from a local RECT pair by a formula that is not libgpu's `_get_tw`: not
  attempted yet).
- **Header requests (game_state.h, `scriptBlock_t`):** +0x50 and +0x54 as two s32 (cdstg073,
  084, 095, 125 read them as words); `s32 unk_78[6]` (+0x78..+0x8F, indexed by the place,
  cdstg027/029/117's Map_StepPlaceFall writes 1); a word at +0x9C (027/029/117's Map_StartGroupRisers
  reads the place index from it). The rest of `unk_6C` is read by single programs at +0x90
  (cdstg005), +0xB8..+0xC0 (cdstg046).

### Part 5: the twin porter, texture windows, the pairs

- **Twin porter** (`tools/src/twinport.c`, `make twinport A="SRC:FUNC [DST:FUNC]..."` or
  `A="-a -m 'cdstg*'"`): copies a function that is C and matched under the rules into the units
  of its asm twins (masked retail bytes, as `make twins`). It pairs both functions' relocations,
  renames the function, callees and data to the target program's symbols (by address when the
  addends differ), and also the names in the copied comments (the target's twin of a source
  function); it replaces outdated placeholder prototypes in the target header, adds missing
  prototypes / externs (in address order, in the block of the datum's section) or the shared
  header, the SDK headers the body needs (`<inline_c.h>`), and drops a target INCLUDE_RODATA that
  the C now makes (moving the map-data block before the code, see below). A target is kept only
  if its module builds, the function is exact, the module's gate passes and the rule checker has
  no new [match] finding; otherwise the unit and header are restored. `-n` dry run, `-T` self-test
  of the restore path. Part 5 ported 71 functions with it.
- **Texture windows.** The programs build their DR_TWINs in place with their own window word:
  `0xE2000000 | y >> 3 << 15 | x >> 3 << 10 | (32 - h / 8) << 5 | (32 - w / 8)`, not libgpu's
  `_get_tw` (masks and complements; the 3.5 headers have no macro). `setStgTexWindow` in
  `cdstg.h` (invented name), from a local `RECT tw[]` the C initialises (cdstg035, 044, 073, 098).
- **Map data before the code.** A C function with a literal (such a RECT table) puts it in
  .rodata where the compiler meets it; retail has it after the map data. Such a unit has its
  INCLUDE_RODATA block (the map data) after the #includes instead of at its end (cdstg035, 044,
  073, 098 and the twins).
- **Types:** `mapOts_t` is main's array of ordering tables (decision F), `u_long *ot[5]`
  (table 4 is used by cdstg035; guess: main's object may be larger). The interface table's layer
  records are `unk_1C[2]`: cdstg067's spot finder indexes them by `body.layer / 2`. The party's
  spot lists are `layerSpot_t` (x, z, layer; -1 ends). Actor behaviours (main's
  Fld_UpdateActors runs the program with argc < 0 and the actor as argv) are
  `( s32 n, UnkActor_8003ADE8 *actor )` (cdstg044, 067, 120, 122).
- **Programs done or nearly:** 098 / 109 / 087 (flakes through inline_c, sprites, fade, band),
  068 / 086, 081 / 108, 061 / 126, 067 / 120, 030..033, 044 / 122, 064 / 123, 058 / 065 / 084, and
  cdstg125's twins of cdstg073 (the header lane's members).
- **R30 exceptions** (one counter for two loops, both in one register in retail): cdstg073
  Map_StartTwinGrids (i, rows) and cdstg035 Map_StartWaveStrips (count, strips), and their twins.
- **Parked with drafts** (`#ifdef NON_MATCHING`, the reason in each banner):
  cdstg098 Map_StepColourBackdrop (registers of x, y, buf), cdstg067 Map_SetPartyLayer (the permuter closes it
  only with a second copy of the interface pointer), cdstg073 Map_StepTwinGrids (a 0x18-byte frame of
  which only an SVECTOR is used: an unused stack area, deferred list), cdstg035 Map_StepWaveStrips
  (strength reduction of the strip's lower line), cdstg044 Map_StartTiledScroll (rec / i swap a0 and
  a1), cdstg037's four (registers, strength reduction).
- **Deferred, not drafted:** cdstg098 Map_StartTintFlicker and its twin cdstg109 Map_StartTintFlicker are a
  fourth case of the no-op store (`sh; lhu; sh` of the fade's unk_8, as Map_StartTintFlicker). cdstg117's
  two own functions: Map_StartGroupRisers is a twin of 027's (still parked by the header
  lane) and Map_StartTintFlicker one of Map_StartTintFlicker (no-op store).
- **Not modelled (task 3):** no function needed the bss past the image modelled to match; data
  there stays `extern` (resolved from the undefined-symbols list).

### Part 6: twin groups, small singles, the 076 work area

- **Twin porter:** the dry run (`-n -a`) at the start found no new port-now group. This part
  ported 13 functions with it (084's slot allocator family to 096/106, 106's scroller to 018,
  027's place init to 029/117, 036's word test to 051/057, 038's drift update to 079/102), and
  five by hand where one constant or table differs (106's spawner in 096/106 with scale 0, the
  sprite-pair init 106 -> 018, the drift init 038 -> 079 / 102).
- **Forms that closed walls** (each an A/B in the real unit, all plain C):
  - a strength-reduced s16 copy (027 Map_StartGroupRisers): the delay is `count * 16 + 1`, not a
    second counter;
  - random offsets as `base + ( rand() % m - k )` (096's sparks), `( rsin( 0x600 ) << 2 ) *
    ( rand() % 4 + 1 )` (038's drift init);
  - per-branch divisions that cross-jumping merges (`dy = rec->y / 16` in both arms,
    106 Map_StepTwoLayerScroll);
  - a local for a value read after byte stores (`bright` before setRGB0) and for the fade
    (`fade = rec->workA`), separate loop counters where retail keeps two registers;
  - actor loops as `n = unk_28; actor = unk_2C; for ( ...; actor++ )` (040, 047), with the
    leader as the only local (000 Map_StepActorSpots8).
- **Bugs kept (R36):** 106 Map_StartTwoLayerScroll sets each sprite's v0 from a local `row` that nothing
  writes (retail reads a saved register; the texture windows say `j` was meant). 000
  Map_StartSparkRing looks up an actor and drops the result.
- **R31 exception, new kind:** 096 Map_StepMirrorBackdrop ors the colour table's x into the clut word
  unmasked (`483 << 6 | x >> 4`); libgpu's getClut masks with 0x3F (3.5 and 4.4 alike).
- **Data typed:** the 076 work area `effectWork_t` (effectWork points at effectWorkArea): the
  black tiles, the 128 points at +0x3B20, the shaded band and its draw mode; the rest of it
  (+0x40..+0x3B20, +0x3F20..+0x4160, past +0x41C0) is used by the 13 functions still in asm
  and stays unk. cdstg000's spot tables (`s16 [n][2]`), 106's quad row (SVECTOR / MATRIX /
  POLY_FT4 [2][11], the same shape as 098's flakes), and the primitive tables of 084, 096,
  106, 018, 038, 076 as libgpu types.
- **Parked with drafts** (reason in each banner): cdstg084 Map_StepColourBackdrop (the same wall as
  098's Map_StepColourBackdrop: x / y / buf registers), cdstg106 Map_StepQuadRow (ot / shape registers;
  the permuter cannot parse the GTE macros), cdstg000 Map_IsInEarthGolem (register choice of a
  0x44 test; permuter: no honest state), cdstg038 Map_StepLeaderLight (load order of the layer and
  screen-offset records), cdstg005 Map_InitRunnerNames (retail's copy loop is not rotated).
- **Not touched (deferred):** group B, cdstg073 Map_StepTwinGrids / cdstg125 Map_StepTwinGrids (an
  unused 0x18-byte frame); the no-op stores, cdstg027 Map_StartTintFlicker, cdstg029 Map_StartTintFlicker,
  cdstg117 Map_StartTintFlicker, cdstg098 Map_StartTintFlicker, cdstg109 Map_StartTintFlicker.

### Part 7: tools, the last twin groups, the "no-op stores"

- **Tools.** `tools/permute setup` now wraps every asm statement of the preprocessed base in
  `PERM_IGNORE` (with a `PERM_PRETEND` of its operands), so GTE functions (`<inline_c.h>`) can be
  permuted; setup checks that the base, as the permuter prints it back, compiles to the plain
  source's code. `twinport` takes a prototype from the source definition when no header has one
  (the cdef/cdgd handlers defined before their table).
- **Twin groups.** Every group with an asm member and no C member was looked at. Ported or
  written in both programs: 021/022, 051/088, 002/020 (three), 043/121 (two), 102/005 (four),
  003/019 (two), 064/123 (two), 058/049/065, 020/003. The remaining groups are the parked walls
  below and the B2 pair 073/125.
- **The no-op stores were not no-op stores.** cdstg027 `Map_StartTintFlicker`, 029, 117, 098
  `Map_StartTintFlicker`, 109: `fade->unk_6 = fade->unk_8 = n == 9 ? 240 : 160;`. GCC 2.7 itself reloads
  and stores back the inner member of a chained assignment whose value is a conditional. No macro
  (`setVector` does not apply: the fade has no vector fields), no `volatile`. Main's
  `Snd_PlayMusic` / `Fld_ScrTimer` may be the same form (not checked: main is not this lane's).
- **Parked walls closed.** cdstg084 `Map_StepColourBackdrop` and cdstg098 `Map_StepColourBackdrop` (+
  cdstg109): the three colour-phase updates come *before* the two addPrims (058/049/065's twin showed it);
  the register difference of the old drafts followed from the order.
- **Forms that closed functions** (each an A/B in the real unit, plain C):
  - one interface or layer pointer local where retail never reloads it (020, 057, 053's
    `Map_StartLeaderAnim`); an actor body pointer local (053's `Map_ActorSway`);
  - an identical statement written in both arms of an if/else, merged by cross-jumping:
    014's `Map_StepDawn` (the closing `unk_1C[0]->unk_0 |= 3`), 080's line wave (the call and its
    scaling), 080's band (`+ 172` in each arm);
  - `count * 10 + 20` instead of a delay counter (003's `Map_StartTwinkles`: GCC's strength
    reduction gives retail's separate register);
  - a default store before the test (`workH = 0; if ( rise ) workH = 1;`), `turn = 0` before
    the flags test (024);
  - statement order for loads the scheduler cannot move (002's `Map_StepTopShade`, 040's phases
    between the colours and the corners).
- **Exceptions.** RULE-EXCEPTION R30 in cdstg066 `Map_StartCornerShade` (the triangle loop counts in the
  record loop's register, as in cdstg073). cdstg003/019's handler in both slots is now typed as
  the step handler it is, with a cast in the start slot of the table.
- **New walls, parked with drafts:**
  - *andi 0xFE* (cdstg017 `Map_StepScrollScreen`, cdstg060 `Map_StepDoubleScroll`; cdstg079 `Map_StepScrollScreen`
    is the same, not drafted): retail masks the texture offset with `andi 0xFE`; GCC narrows the
    mask to the byte store and keeps -2 in a register. An int temporary for the mask is exact in
    017 but not in 060, so it is not the source.
  - *constant association* (cdstg091 `Map_StepSparkSource`, cdstg003 `Map_StartOrbiters`): retail adds
    `(r * 24 / 4096 - 160)` as one term; GCC's folder moves the constant out. An `(s16)` cast on
    the term closes 003's, but changes nothing else: a steering cast, not counted.
  - cdstg020 `Map_StepSpriteField` (37 words, registers; the permuter's best states add junk).
- **B2 (relative reading).** cdstg073 / cdstg125 `Map_StepTwinGrids`: 16 unused bytes
  at sp+8 (a VECTOR's size) in a leaf; the template has no other member, and 073's init has a
  `RECT tw[3]` (0x18 bytes), so no sibling has a real local in that slot. Not applied.
- **Later in part 7.** cdstg051/088's spark spawner closed with `x - ( 32 - rand() % 64 )` (the
  same constant-association shape; the subtraction keeps the constant with the base). The same
  spelling does not close 091's or 003's. Two more R30 exceptions of the "generic local" kind
  (the team reuses a dead local): cdstg077 `Map_StartLeftCover` (the tile loop in the re-entry
  count's register) and cdstg088 `Map_StartActorGlide` (the speed in the actor index's local; the
  permuter found it). cdstg077 and 080 are all C now (the drift, band, line-wave and mover
  templates of 038, 098, 087).
- **Map code all C since part 7:** 002, 014, 016, 021, 022, 024, 027, 029, 040, 043, 051, 055,
  057, 058, 064, 065, 066, 077, 080, 087, 088, 098, 102, 105, 109, 117, 121, 123.

### Part 8 (stopped early): the 083/084/079 families, unsigned texel offsets

From the merge commit (the lane was stopped before writing this section):
- **andi 0xFE closed** (cdstg017 `Map_StepScrollScreen`, 060 `Map_StepDoubleScroll`, 079 `Map_StepScrollScreen`): the
  texel offsets are unsigned (`u_long u, v`); `u & 0xFE` then stays an `andi` on the word.
- **R31, new kind:** retail stores a primitive's length alone (`sb`) with `setSemiTrans`.
- 083's animation records, flakes and strips, 084's two-grid init, 095's three-layer scroll, 050's
  three-sprite fade and 053's quad scroller in C; 001's grid init (R30, generic i / j).
- Parked: 083 `Map_StartRisingStrips` (R25: a second parameter main never passes; a hoisted CLUT
  constant), 084 `Map_StepTwinGrids` and 001 `Map_StepTileGrid` (16 unused bytes, B2 without a sibling).

### Part 9: the opcode-similarity sweep, constant association, argv as the actor

- **Finding twins that are not twins.** `make twins` masks relocations but not immediates, so
  functions from one template with other constants (clut, tpage, counts, entries) were never
  grouped. Comparing the opcode sequences of every asm function with every C function (difflib
  ratio, registers and immediates ignored) found ~40 such pairs at 0.8..1.0; most ported by
  hand with the constants changed (the 045, 046, 049, 059, 089, 092, 104, 107 inits and
  updates, 036's and 047's copies of 050's / 044's / 059's / 038's functions, 019's of 003's).
- **The constant-association wall is a spelling.** GCC 2.7's folder moves a constant from one
  operand of `+` to the other: `(P - K) + Q` becomes `P + (Q - K)`, `(P - K) - Q` becomes
  `P - (Q + K)`. So retail's `div + (x - 8)` comes from `div - 8 + x`, `A - B + (c - 160)` from
  `A - B - 160 + c`, `a - (s * 16 + 4)` from `a - 4 - s * 16`, `(x - 64) + r` from
  `x - ( 64 - r )` (cdstg051's spark spawner). Closed with it: 003 `Map_StartOrbiters`,
  `Map_StepOrbiters`, 091 `Map_StepSparkSource`, 041 `Map_StepTiledBackdrop`, 107 `Map_StepFountain`. 020
  `Map_StepSpriteField` and its twin 003 `Map_StepSpriteField` lose their steering locals and keep one
  register choice (kind's load), still parked.
- **argv is the actor.** 050's `Map_ActorFloorTrap` (and 036's copy) keep the argument
  and the actor in two registers (a copy at the start): `( s32 n, char **argv )` with
  `actor = (UnkActor_8003ADE8 *)argv;` after the leader's load gives it. The other behaviours
  keep the typed parameter.
- **The map data as an object.** A unit whose C emits jump tables needs them right after the map
  data, 4-aligned; GCC aligns `.rdata` jump tables to 8 in the same section, so the map data is
  its own `rodata` subsegment (`mapdata`, cdstg050). Literals of C functions still follow the
  map data in the unit's .rodata (the INCLUDE_RODATA block moved up front), and a string after a
  literal gets its own symbol (cdstg036 `D_8015BA08`, "Emiko").
- **Forms:** declaration order decides a register pair where nothing else does (045's quad
  init); a record pointer loop (`rec = D; ...; rec++`) instead of `D[i]` (046's turn-off loop);
  locals for values read before stores that may alias (036's `time`, 041's colour); statement
  order of stores the scheduler keeps (041, 092, 089).
- **R30 / R36:** 092 `Map_StartSplashingActor` keeps the speed in the actor's register as 077 (R30); 092
  `Map_StepSplashingActor` looks an actor up and drops the result (R36, as 000's `Map_StartSparkRing`).
- **Types and data:** 107's particles `fountainPoint_t`; 076's work area member
  `rushBands` (four textured quads); 041's, 046's, 089's, 092's, 107's record and animation
  tables, primitives and draw modes declared (in .data or past the image, by address).
- **Parked / left:** 059 `Map_StepWaveStrips` (the wave update: 035's strength-reduction wall; those of
  047, 036 and 118 are the same family); 076
  `Map_StepRushBand` (four quads, not drafted); 000 `Map_StepWorldDrifters` (grey from `viewZoom` with
  `srl`: retail shifts it unsigned, main declares it `s32`; constants in saved registers).
- **Blocked on main's headers (done in header lane 13):** 046 `Map_SaveActor62Place`, `Map_SaveActor6EPlace`,
  `Map_RestoreActor6EPlace` read and write `scriptBlock` +0xBC / +0xC0 as words (now `mapVars30[17]`, `[18]` of
  `scriptBlock_t`); 041 `Map_StepSinkers` passes an animation's +0x26..+0x2D by value to
  `Map_SpawnOneShot` (`lhu` of all four, packed into a0 / a1): now the `SVECTOR` `unk_26` of
  `unkActorAnim_t`. All four are C and matched.

### Part 10: the near pairs, register choices from locals, undrafted singles

- **Near pairs (template tool):** 019 `Map_StepOrbiters` / `Map_StartOrbiters` (003's handlers with
  states 0-2 and the animation start written out), 044 `Map_StartTiledScroll` + 122's twin, 041
  `Map_SpawnOneShot`, 076 `Map_StartColumnScroll`, 037 / 119 `Map_GetLeaderArea` (an else-if chain). 083
  `Map_StartRisingStrips` stays parked: the loop pass hoists the CLUT constant (`-dL` shows the movable
  budget running out one constant later than retail); a flat 48-strip index and a strip pointer
  were tried.
- **All-asm template groups:** 038 / 047 `Map_StartTintTimeline` (the record pointer reset after the
  scan, the free slot as `rec[slot]`), `Map_StepTintTimeline` (the fade timeline); 038 `Map_StepLeaderLight`
  with 047 / 070 (the quads' corners as locals `x0, x1, y0, y1`); 037 / 119's three and 067 /
  071 / 120's spot finder (below).
- **Forms that closed register walls** (each an A/B in the real unit, plain C):
  - a loop counter of its own for a separate loop (044's running test `j`): retail keeps it in
    another register than the take loop's `i`;
  - an index set twice in the loop body (`quad = k * 2; ...; quad++;`, 037 `Map_StartLightBeams`):
    GCC recomputes the second address from it, as retail does, instead of strength-reducing
    `k * 2 + 1`;
  - the interface local taken *after* the reads through `mainIface` (037 `Map_SetPartyLayer`, 067
    `Map_SetPartyLayer` and twins): retail copies the loaded pointer into a register of its own. This
    closes the old 067 wall (part 6 had only a permuter copy);
  - corner locals where retail reads every operand before the first store (018
    `Map_StepLightBeams`'s eight, 038's four); `setXY4` on the array element instead of a pointer
    local (037 `Map_StepLightBeams`);
  - the OT entry's address up front (`ot = &arg->unk_0[3][1]`), `col++; col %= w;` instead of
    `col = ( col + 1 ) % w` (062 `Map_ReadGroundKinds`), a store moved last to pick the strength-reduced
    base (049 `Map_StartActorSwap`), declaration order for a rec / i pair (005 `Map_StartReadyGo`).
- **Undrafted singles written:** 005 `Map_PutMoleOnTile`, `Map_StartReadyGo`; 018 all eight (the streak
  records `zoomLine_t` / `zoomDot_t`, the lines and tiles, the GTE update
  `Map_StepZoomLines`); 019 all; 049 `Map_StartActorSwap`; 062 `Map_StartFloatLayers`, `Map_StepFloatLayers`,
  `Map_ReadGroundKinds`, `Map_ActorMirrorLeader`; 076 `Map_StepColumnScroll`, `Map_StartSpray`, `Map_StepSpray`,
  `Map_StartScreenGlow`, `Map_StepScreenGlow` (the work area typed further: sprites, texture windows, the
  point quads, moves, scales, the turn and its matrix, the tiles); 104 `Map_StepFlierSource`,
  `Map_StepFlier`, `Map_StepFadingTrio`.
- **Bugs kept (R36 / BUG):** 062 `Map_ReadGroundKinds` and `Map_ClipActorStep` wrap the row by the layer's
  width and the column by its height before their loops wrap them the other way; 104
  `Map_StartFadingTrio` uses `rsin` for both offsets. 076 `Map_StepSpray` hands the work area's VECTOR
  turn to `RotMatrix` (declared with an SVECTOR) as is.
- **Parked with drafts:** 041 `Map_StepSinkers` (exact through an SVECTOR cast of the animation's
  +0x26..+0x2D; header request), 104 `Map_StartFadingTrio` (fold: `( rsin * 48 ) * count` becomes
  `rsin * ( count * 48 )`, which loop strength-reduces; only a temporary keeps it), 005
  `Map_GetTargetRing` (registers; with the actor index in the distance's local and dz in the ring's,
  3 words), 062 `Map_ClipActorStep` (registers, 14 words: ddx and its absolute value swap). 020 / 003
  `Map_StepSpriteField`: `s16 kind` gives retail's register but adds the extension; a
  RECT pointer and other orders: no.
- **Not attempted (largest / GTE heavy):** 000 `Map_StartFlightSky`, `Map_StepFlightSky`; 005
  `Map_EnterBestTime`, `Map_StartOvalBurst`, `Map_ActorMole`, `Map_StepReadyGoSpin`, `Map_StepReadyGoSlide`,
  `Map_StepReadyGoRise`; 038 `Map_StartHorizon`, `Map_StepHorizon`; 046 `Map_StartFloatScreen`, `Map_StepFloatScreen`,
  `Map_ActorRoute`; 049 `Map_StepWaveStrips`, `Map_ResetTargetLine`, `Map_StepTargetLines`, `Map_StepActorSwap`; 076
  `Map_StepRushBand`, `Map_StepRushPoints`; the wave family (059, 047, 036, 035 / 118).

### Part 11: goto loops, constants in variables, the map data as its own object

- **Closed (9):** 005 `Map_InitRunnerNames`, `Map_StartOvalBurst`, `Map_ActorMole`; 046 `Map_StartFloatScreen`,
  `Map_StepFloatScreen` (cdstg062's sprite-set init and update with a screen sprite); 049
  `Map_ResetTargetLine`, `Map_StepTargetLines` (the line record `targetLine_t`, as cdstg018's streaks),
  `Map_StepActorSwap` (two actors' half turn); 000 `Map_StepWorldDrifters`.
- **Forms that closed functions** (each an A/B in the real unit, plain C):
  - *a goto loop* (005 `Map_InitRunnerNames`): retail tests at the top of the copy loop and jumps back
    at its end; GCC 2.7 rotates a while and a for ( ;; ) / break, a label it leaves alone;
  - *a value advanced with a counter is the counter times a constant* (005 `Map_StartOvalBurst`):
    retail's angle register that grows by 0xBA per record taken is `count * 0xBA` (GCC's
    strength reduction), not a variable of its own;
  - *a constant in a callee-saved register is a variable* (000 `Map_StepWorldDrifters`): retail keeps 184
    and -184 in s2 / s3 across rand() calls; one local `edge = 184` used as `edge` and `-edge`
    gives it, two constants do not;
  - *store before reload* (049 `Map_ResetTargetLine`): the zero stores before the divisions make GCC
    reload the step count from memory as retail does (the scheduler moves them after);
  - statement order inside a switch case where retail reads the definition before the stores
    (005 `Map_ActorMole`, case 12); `s32` for a modulo result (049 `Map_StepTargetLines`).
- **The map data as an object of its own** (005, as cdstg050): the first jump table in C
  (`Map_ActorMole`) follows the map data 4-aligned, which GCC's `.align 3` for it does not give in
  the same section, so `config/cdstg005.yaml` splits `[0x40, rodata, mapdata]` from
  `[0xDFBC, .rodata, DFF4]` and the unit's INCLUDE_RODATA list is gone. In cdstg000 the
  INCLUDE_RODATA list moved to the top of the unit, so that `Map_StartFlightSky`'s RECT initializer
  (D_8015D024, the last rodata before the text) can follow it once that function is C.
- **cdstg.h:** the interface's `unk_64` (main's viewZoom) is `u32 *`: the map programs shift it
  with `srl` (000 `Map_StepWorldDrifters`); main keeps its own `s32` declaration. No other map C reads it.
- **Prototypes:** the step handlers 046 `Map_StepFloatScreen`, 049 `Map_StepWaveStrips` /
  `Map_StepTargetLines`, 005 `Map_StepReadyGoSlide`, 076 `Map_StepRushBand` take `( rec, mapOts_t *arg,
  s32 buf )`; 005 `Map_ActorMole` is a behaviour `( s32 n, UnkActor_8003ADE8 *actor )`; 005
  `Map_EnterBestTime` is `s32 ( void )`.
- **New drafts (parked):**
  - 005 `Map_EnterBestTime` (the time and the best-times table): byte-exact only with a cast-pun
    `*(s32 *)mainIface->unk_44 = ...` for script variable 0 (R4, not adopted). Retail reloads
    mainIface after that store only, which GCC 2.7's CSE does after a store not into a struct
    (MEM_IN_STRUCT_P); member spellings keep the pointer and are 109 words off. Open: the
    original's spelling of that one store. The shift loop is exact with `*( unk_130 + i )`.
  - 005 `Map_StepReadyGoSlide` (two quads sliding in and fading; scheduling of the fade and the y
    corners) and its sibling `Map_StepReadyGoRise` (not drafted, the same template).
  - 000 `Map_StartFlightSky` (203 words; the quads' z = -16 lives in s0 from the quad loop to a band's
    point in retail, GCC hoists it).
  - 049 `Map_StepWaveStrips` (the wave family's induction wall: GCC reduces i * 2, retail i * 2 + 2;
    a second counter, a local, ( i + 1 ) * 2: no).
  - 076 `Map_StepRushBand` (four quads; retail sets every x before any y; ~100 words).
- **Improved drafts:** 104 `Map_StartFadingTrio` is 7 words off with `count * 48 * rsin( 0x400 )`
  (retail's grouping after GCC's reassociation); left is where the count's increment lands
  relative to the first rsin call. 106 `Map_StepQuadRow`: the shape pointer set inside the loop is
  hoisted after i as in retail, but the register order still differs (not adopted, 68 words).
- **New drafts (parked):**
  - 000 `Map_StepFlightSky` (the bands and textured quads through the GTE): exact except the frame:
    16 unused bytes at sp+8 (a VECTOR's size) beside the used SVECTOR at sp+0, the same as
    cdstg001 `Map_StepTileGrid` and the grid updates of 073 / 125 (B2 without a sibling, deferred).
    The band points go through a pointer (`p = skyBandPoints; ... p += 2;`): retail reads the first
    field by register and the others by address, which is what GCC makes of a pointer known to
    hold a constant address; the texture u as one expression per pair; the second ordering table
    in the same `ot`;
  - 038 `Map_StartHorizon` (init of the quads, bands and texture windows): the texture coordinates
    are chained assignments (retail stores the pairs v2 = v3, u0 = u2, u1 = u3, v0 = v1), the
    unit's INCLUDE_RODATA list moved to the top so the local `RECT tw[3]` initializer can follow
    it (D_801573E4 stays last until the function is C). Left are registers: retail hoists the
    clut 0x7A0A and the -48 of the row loop into the buffer loop (here loop.c finds -48 not
    desirable) and spills the row's base, which shifts the whole allocation (frame 0x48 / 0x40).
- **Tried without result:** 000 `Map_IsInEarthGolem` (the full chain gives the record in a0, the
  result register still differs), 005 `Map_GetTargetRing` (exact only with the permuter's
  `ring = 0x48; ring -= z`), 035 `Map_StepHoppers` (a 20-minute permuter run: best state a
  `do { } while ( 0 )` around the view load, junk).
- **Tools** (`/tmp/lane-cdstg-11/`, not committed): `fc.py` compiles one or many variants of a
  function in one container run (cpp | cc1 | maspsx | as | dmpsx) and compares them with the
  function's `.s` (relocated fields masked) in about a second; `perm_decls.py` and
  `perm_lines.py` try every order of a declaration block or of given statements after an
  anchor.

### Part 12: per-use offsets, globals drawn from, the wave family's induction variables

- **Closed (5):** 104 `Map_StartFadingTrio`; 076 `Map_StepRushPoints` (the GTE points); 005 `Map_StepReadyGoSpin`
  (the turning quad), `Map_StepReadyGoSlide`, `Map_StepReadyGoRise` (the sliding and rising quads).
- **Forms that closed functions** (each an A/B in the real unit, plain C):
  - *the entry as `count + 1`, `count++` at the end of the block* (104 `Map_StartFadingTrio`): retail
    increments the count after the first `rsin` call; a statement before the line, or `++count`
    in the expression, puts it before (or into the call's delay slot). With `( count + 1 )` in the
    uses CSE keeps the sum, and the increment at the end becomes the add retail has;
  - *a global set first and drawn from* (005 `Map_StepReadyGoSlide`, as `Map_StepReadyGoRise`):
    `readyX0 = 320 - rec->workC * 104 / 16;` before the quad's address, then `setXY4` from
    `readyX0`. The old draft's local `x` with the store after `addPrim` scheduled differently;
  - *generic locals shared by states* (005 `Map_StepReadyGoSpin`): the corner offsets of state 0 and the
    place of state 2 live in the same saved registers, which state 2 (no calls) would not use, so
    they are the same `x`, `y` (`RULE-EXCEPTION: R30`); the colour read once into `c`;
  - *the primitive's address as a pointer local after the point's last field* (076
    `Map_StepRushPoints`), and for the second loop's `rushDrawn[i]`.
- **The wave family (`Map_StepWaveStrips` of 035, 049 and 059) to 10
  words:** the strip's upper line as a local `y = i * 2` set just before the odd test (one use, so loop.c
  does not reduce it, and it is computed afresh as retail does) and the lower line as `( i + 1 ) * 2` (one
  reduced induction variable from 2, by `2 * step`). Left: retail's v2 is `rec->workG / 2 + ( i + 1 )` with
  `i + 1` computed afresh; spelled so, loop.c combines that `i + 1` with the two inside the lower lines and
  finds the three worth reducing (`-dL`: two are not, 124 vs 187); without the grouping GCC adds `i`, then
  1. 047, 036 and 118 have no drafts yet (the same body with other constants).
- **Improved, still parked:**
  - 005 `Map_GetTargetRing`: exact with `m = 0x48; m -= actor->z;` and `n * n` written as
    `( 0x250 - x ) * ( 0x250 - x )`, plus `n`, `m` reused for the index/distance and dz/ring
    (`/tmp/lane-cdstg-12/d310/g1.c`); not adopted (the 0x48 form is register steering);
  - `Map_StepHoppers` of 035 (and 118): `x = anim->unk_26.vx + 160 + view->unk_C`
    gives retail's association (`vx + ( C + 160 )`); left are the loads of the view's four fields
    (retail loads all four before the first division and reuses the view's register for the
    layer), 39 words; statement orders do not change the schedule;
  - 062 `Map_ClipActorStep`: `abs()` (abs.h) gives retail's registers for ddx / adx (copy, then
    negate) but negates in place; the ternary keeps GCC's CSE swap (`adx = minus; ddx = adx`,
    cse.c's copy swap when adx is used later than ddx). Open.
- **Tried without result:** 000 `Map_IsInEarthGolem` (`r = 0` first moves the record to a0, but the
  result lands in v1: unk_12 must be allocated after a value already in v0); 083 `Map_StartRisingStrips`
  (loop.c's movable budget: retail stops one constant earlier; all statement orders of the strip
  store); 020 / 003 (setXYWH, all four corner forms: the kind's load stays late unless x1 is
  `div + w - 128 + x`, which then adds in another order); 076 `Map_StepRushBand` (statement orders).
- **Header request (not applied, `include/main` is not this lane's):** 046 `Map_ActorRoute` (the
  behaviour of argv's actor, not drafted) reads and clears `mainIface->unk_44->unk_B8` as a word
  (`lw`/`sw` at +0xB8 of `scriptBlock_t`, inside `unk_A0[0x1C]`): a member `s32 unk_B8` at +0xB8.
- **Tools** (`/tmp/lane-cdstg-12/`, not committed): `fc.py` now also prints a sequence diff
  (`-d`, relocations masked on both sides) and runs any number of variants from a script file;
  `dump.sh` compiles one variant with cc1 dumps (`-dl -dg`, `-dL`, `-dS`) and cuts out the
  function; `putdraft.py` replaces a parked draft and its note.

### Part 13: drafts for the undrafted, the wave family's giv count, why some walls stay

- **Closed:** none; 1729 of 1755 as before. New drafts and ports, all parked:
  - 046 `Map_ActorRoute` (the route walker, an actor behaviour `( s32 n, UnkActor_8003ADE8 *actor )`):
    the eight routes `route_t routes[8]` (start x, z, speed, three legs `{ length,
    entry, dx, dz }`) and the walker's state (`routeFrames`..`routeStartZ`, `routeLeg`) typed in
    the unit header. Proved with an uncommitted copy of `game_state.h` that has `s32 unk_B8`: then
    2 places off. Retail loads `mainIface` at the top, before the state test, and uses that copy
    only for the first `rsin` (only a single-use local gives it; the permuter's best state is that
    local), and the registers of `rand() % 8` and the route's start differ in state 0. The draft
    reaches +0xB8 through a cast until the header has the member (drafts are not checked).
  - 038 `Map_StepHorizon` (the GTE update of 038's bands and quads): 3 words and the frame off. The
    four quads read each corner through a pointer (`p = &horizonCorners[i][j]`; retail forms the
    address per corner), which took it from 120 to 3 words. Left: retail loads the layer into the
    interface pointer's register (a2, here v0; the `-dg` dump shows no preference that would give
    it). The frame has 16 unread bytes at sp+8 beside the SVECTOR at sp+0, as 000 `Map_StepFlightSky`,
    001 `Map_StepTileGrid` and 073 / 125's grid updates: a fifth case of the same layout, still
    without a B2 sibling (the draft holds it with an unused VECTOR).
  - Ports of byte twins (same wall, same draft): 118 `Map_StepHoppers` (035's, 39
    words), 118 `Map_StepWaveStrips` (035's wave), 047 `Map_StepWaveStrips` (059's wave). 036
    `Map_StepWaveStrips` is not a byte twin of any wave (266 lines differ) and stays undrafted.
- **The wave family (035, 049, 059 and now 047, 118), measured with `-dL`:** retail reduces one
  giv `i * 2 + 2` (s3) and leaves `i * 2` (y, a user variable, non-replaceable) and the v line's
  `i + 1` unreduced. `( i + 1 ) * 2` expands as an inner `i + 1` giv plus the `* 2` giv, so two
  lower lines give two inner `i + 1` givs; with the v line's grouped `( i + 1 )` that is three
  identical givs, which `combine_givs` joins and finds worth reducing (lifetime 3, benefit 4: 372
  against the loop's 187 insns); two alone are not (124). `i * 2 + 2` has no inner `i + 1`, but
  CSE rewrites it to `y + 2`, which is not a giv (y is non-replaceable), so nothing is reduced.
  Locals `y0 = i * 2; y1 = ( i + 1 ) * 2;` make the v line's `i + 1` come out as retail's, but
  then y1 is a non-replaceable giv and not reduced (-4588). A second counter `next += step * 2`
  gives the v line but moves the counter's set-up and the colour stores (21 words). So the source
  must give the lower line a direct `mult 2 add 2` giv in each arm without an `i + 1` temporary
  and without CSE seeing `y`; no spelling found.
- **005 `Map_EnterBestTime` and decision K:** K does not cover it. K is about a word copy of two
  halfwords or a vector; here the store of script variable 0 is a scalar store. What it needs is a
  store GCC 2.7 does not mark MEM_IN_STRUCT_P: an INDIRECT_REF at offset 0 through an `s32 *`
  (`p[0]`, `*p`; `p[1]` is a PLUS_EXPR and in-struct, which is why variables 1, 2 and 9 do not
  reload the pointer). Every member spelling (ARRAY_REF, COMPONENT_REF, a union array) is
  in-struct. The interface table has no `s32 *` to the script variables, so the original
  probably had one (a pointer member or a local); not adopted, still parked.
- **Tried without result:** 062 `Map_ClipActorStep` (the absolute value as `adx = ddx; if ( ... )`,
  in place, `ABS()`, without a `ddx` variable: always the same CSE copy swap or worse); 020
  `Map_StepSpriteField` (the kind's load at every statement position: retail's kind is live while
  `unk_10` still is, which no position gives); 035 / 118 tile lookup (locals for the four view
  fields compile identically; the order is the scheduler's and the registers follow anim's t0);
  005 `Map_GetTargetRing` (`-z + 0x48` is 2 words off, the steering form 0); 106 `Map_StepQuadRow`
  (shape before the call, no shape local).
- **Header request (repeated):** `scriptBlock_t.unk_B8` (`s32` at +0xB8, in `unk_A0[0x1C]` now) for
  046 `Map_ActorRoute`.
- **Tools** (`/tmp/lane-cdstg-13/`, not committed): lane 12's `fc.py`, `dump.sh`, `perm_lines.py`,
  `perm_decls.py` (now ranked by the sequence diff), `mvdecl.py` (one declaration at every
  position), `symmap.py` (data names between byte twins, for porting drafts).

### Progress (`make progress`)

All 127 modules: 1729 of 1755 functions in C under the rules (before lane 1: 2; after lane 1: 911; after
part 2: 1089; after part 3: 1129; after part 4: 1244; after part 5: 1370; after part 6: 1455; after part 7:
1557; after part 8: 1582; after part 9: 1660; after part 10: 1711; after part 11: 1724; after part 12: 1729;
after part 13: 1729). Map code all C since part 9: 045, 089, 091, 092, 107 (and 050's unit B988); since part
10: 018, 019, 037, 044, 067, 071, 119, 120, 122. Programs whose map code is all C: 074, 078, 100, 127, 048,
124 (and the 19 without map code), and since part 5 030, 031, 032, 033, 061, 068, 081, 086, 108, 126, and
since part 6 004, 069 and 096, and since part 7 the 28 listed there. The 254 NONE2 functions are excluded as
ORIGINAL-ASM. The per-module numbers in the appendix are those of the split (before the C).

## 7. Data files (not modules)

| file | evidence |
|---|---|
| SY0.BIN, SY1.BIN | **Zero** `jr $ra` and zero prologues. A resource table (pointers 0x80164100, ...), which Sys_GetResource hands out as resources 0-99. |
| PC0.BIN, PC1.BIN | **Zero** `jr $ra` and prologues (1-2 `sw $ra` words, random). Table at 0x8013F100, resources 600-899. |
| UT0.BIN, UT1.BIN, UT2.BIN | **Zero** `jr $ra` and prologues. Table at 0x801A8100. |
| OP0.BIN | **Zero** `jr $ra` and prologues. No pointer table: raw 16-bit pixel words. Read by OPENING.EXE. |
| CH_H/R/S/T/Z.BIN | LZSS. Unpacked (header sizes 0x2EC40-0x2FAD4, under the 0x30000 slot) they have **zero** `jr $ra` and prologues. Unpacked into resources 100-199. |
| CDFLR.BIN | 0 `jr $ra` and 0 prologues in 15.9 MB. Pointer table at 0x80183100 per entry. Battle floors. |
| CDPL00.BIN, CDPL01.BIN | **Zero** code markers. Pointer table at 0x801A3100. Party battle data. |
| CDEN.BIN | 3 `jr $ra` in 123 MB, all three the same 12-word data record (repeated at 0x4000 strides in entry 224). The prologue count is below the random rate. Pointer table at 0x801D0100. Enemy data. |
| CDGD.BIN after 0x2000 | No `jr $ra` in any of the 21 entries. |
| CDSTG.BIN 0x15000 and on, and entry 25 | See section 6. |

**Remaining risk:** resources inside these files that are compressed (other than CH_*) were not unpacked,
so code hidden in them is not excluded. Main transfers control only to 0x8014F000 (Exec), 0x8017C000 and
0x801B0000. No `jal` target, function-pointer word (`.word func_...`) or `%hi`/`%lo` function address in
main points into any of the data blocks above.

## 8. Open points

1. ~~0x8017C654~~: solved, it is cdef06's empty Btl_FxSheriffWhop (section 4).
2. **CDSTG between t_size and 0x15000:** code fragments. Stale buffer contents is the likely reading, but
   it is not verified.
3. **CDSTG .data:** partly attributed: the common unit's table restLuckSteps is C in all 127 programs (2026-11-28); the map units' handler tables are still asm. Otherwise not attributed to the units. It holds the map unit's handler table and the common
   unit's tables (for example cdstg000's 0x8015F6DC, signed bytes read by the 0x168-byte function).
4. **CDSTG bss:** the headers have b_addr/b_size 0, and whether the programs use memory past t_size was not
   checked.
5. **NONE2.OBJ version:** the 3.7 signature set lacks the object. The bytes are identical in 2.6-3.6.1, so
   the version is not determined.
6. **cdstg050** has two map units, from a single const item after the jump tables (rodata 0x8015A978, user
   Map_StartScreenFrame). That is a low-confidence boundary.
7. ~~The common CDSTG unit~~: done (2026-11-28), one shared file `src/cdstg000/map_common.c`.

## Appendix: CDSTG modules

Offsets are into the blob (= vram - 0x8014F000). "text" runs from the first function to the end of
NONE2.OBJ. "units" lists the C units by text offset (the last one is the common unit). Functions counts
the C functions under the rules / the total without ORIGINAL-ASM.

| entry | module | program bytes | rodata | text | functions (C/total) | units | $gp |
|---|---|---|---|---|---|---|---|
| 0 | cdstg000 | 0x10840 | 0x40-0xE03C | 0xE03C-0x10634 | 0/27 | E03C 103D0 | 0x8015F634 |
| 1 | cdstg001 | 0x5840 | 0x40-0x4C98 | 0x4C98-0x55E8 | 0/8 | 4C98 5384 | 0x801545E8 |
| 2 | cdstg002 | 0xF840 | 0x40-0xE844 | 0xE844-0xF594 | 1/20 | E844 F330 | 0x8015E594 |
| 3 | cdstg003 | 0xE040 | 0x40-0xCBAC | 0xCBAC-0xDF50 | 0/19 | CBAC DCEC | 0x8015CF50 |
| 4 | cdstg004 | 0x10040 | 0x40-0xF450 | 0xF450-0xF878 | 0/11 | F450 F614 | 0x8015E878 |
| 5 | cdstg005 | 0x11840 | 0x40-0xDFF4 | 0xDFF4-0x110D4 | 0/35 | DFF4 10E70 | 0x801600D4 |
| 6 | cdstg006 | 0xF040 | 0x40-0xE9C8 | 0xE9C8-0xEE94 | 0/9 | E9C8 EC30 | 0x8015DE94 |
| 7 | cdstg007 | 0xA840 | 0x40-0xA26C | 0xA26C-0xA4F0 | 0/6 | A26C A28C | 0x801594F0 |
| 8 | cdstg008 | 0x9840 | 0x40-0x9570 | 0x9570-0x9808 | 0/7 | 9570 95A4 | 0x80158808 |
| 9 | cdstg009 | 0xA840 | 0x40-0x9CF8 | 0x9CF8-0xA0D8 | 0/9 | 9CF8 9E74 | 0x801590D8 |
| 10 | cdstg010 | 0x6040 | 0x40-0x5AB4 | 0x5AB4-0x5D50 | 0/7 | 5AB4 5AEC | 0x80154D50 |
| 11 | cdstg011 | 0xD040 | 0x40-0xC9DC | 0xC9DC-0xCD0C | 0/8 | C9DC CAA8 | 0x8015BD0C |
| 12 | cdstg012 | 0xC040 | 0x40-0xB918 | 0xB918-0xBC74 | 0/11 | B918 BA10 | 0x8015AC74 |
| 13 | cdstg013 | 0xC840 | 0x40-0xBC58 | 0xBC58-0xC010 | 0/10 | BC58 BDAC | 0x8015B010 |
| 14 | cdstg014 | 0xD040 | 0x40-0xC528 | 0xC528-0xCD58 | 0/17 | C528 CAF4 | 0x8015BD58 |
| 15 | cdstg015 | 0x7840 | 0x40-0x73DC | 0x73DC-0x7720 | 0/8 | 73DC 74BC | 0x80156720 |
| 16 | cdstg016 | 0xB840 | 0x40-0xAC48 | 0xAC48-0xB288 | 0/13 | AC48 B024 | 0x8015A288 |
| 17 | cdstg017 | 0xD840 | 0x40-0xCB3C | 0xCB3C-0xD0EC | 0/8 | CB3C CE88 | 0x8015C0EC |
| 18 | cdstg018 | 0x7040 | 0x40-0x4C34 | 0x4C34-0x6804 | 0/20 | 4C34 65A0 | 0x80155804 |
| 19 | cdstg019 | 0xF040 | 0x40-0xD62C | 0xD62C-0xE8B8 | 0/19 | D62C E654 | 0x8015D8B8 |
| 20 | cdstg020 | 0xE040 | 0x40-0xD04C | 0xD04C-0xDEA8 | 0/16 | D04C DC44 | 0x8015CEA8 |
| 21 | cdstg021 | 0x6040 | 0x40-0x5728 | 0x5728-0x5AC8 | 0/8 | 5728 5864 | 0x80154AC8 |
| 22 | cdstg022 | 0x6040 | 0x40-0x589C | 0x589C-0x5C3C | 0/8 | 589C 59D8 | 0x80154C3C |
| 23 | cdstg023 | 0x7840 | 0x40-0x729C | 0x729C-0x764C | 0/9 | 729C 73E8 | 0x8015664C |
| 24 | cdstg024 | 0x9840 | 0x40-0x8E58 | 0x8E58-0x9364 | 0/8 | 8E58 9100 | 0x80158364 |
| 26 | cdstg026 | 0x9840 | 0x40-0x8F34 | 0x8F34-0x91D0 | 0/7 | 8F34 8F6C | 0x801581D0 |
| 27 | cdstg027 | 0x11840 | 0x40-0xE8D8 | 0xE8D8-0x11470 | 0/39 | E8D8 1120C | 0x80160470 |
| 28 | cdstg028 | 0xD040 | 0x40-0xC840 | 0xC840-0xCBC4 | 0/9 | C840 C960 | 0x8015BBC4 |
| 29 | cdstg029 | 0x12840 | 0x40-0xF508 | 0xF508-0x120A0 | 0/39 | F508 11E3C | 0x801610A0 |
| 30 | cdstg030 | 0xF040 | 0x40-0xE420 | 0xE420-0xEA70 | 0/12 | E420 E80C | 0x8015DA70 |
| 31 | cdstg031 | 0xE040 | 0x40-0xD5E8 | 0xD5E8-0xDC38 | 0/12 | D5E8 D9D4 | 0x8015CC38 |
| 32 | cdstg032 | 0xF040 | 0x40-0xE554 | 0xE554-0xEBA4 | 0/12 | E554 E940 | 0x8015DBA4 |
| 33 | cdstg033 | 0xF840 | 0x40-0xED7C | 0xED7C-0xF3CC | 0/12 | ED7C F168 | 0x8015E3CC |
| 34 | cdstg034 | 0xC840 | 0x40-0xC1F8 | 0xC1F8-0xC55C | 0/8 | C1F8 C2F8 | 0x8015B55C |
| 35 | cdstg035 | 0xD040 | 0x40-0xB5AC | 0xB5AC-0xCEFC | 0/15 | B5AC CC98 | 0x8015BEFC |
| 36 | cdstg036 | 0xF040 | 0x40-0xCA10 | 0xCA10-0xE7C8 | 1/23 | CA10 E564 | 0x8015D7C8 |
| 37 | cdstg037 | 0xF840 | 0x40-0xE93C | 0xE93C-0xF5AC | 0/23 | E93C F348 | 0x8015E5AC |
| 38 | cdstg038 | 0xA840 | 0x40-0x83FC | 0x83FC-0xA214 | 0/20 | 83FC 9FB0 | 0x80159214 |
| 39 | cdstg039 | 0x9840 | 0x40-0x94EC | 0x94EC-0x9770 | 0/6 | 94EC 950C | 0x80158770 |
| 40 | cdstg040 | 0xF840 | 0x40-0xEB6C | 0xEB6C-0xF784 | 0/17 | EB6C F520 | 0x8015E784 |
| 41 | cdstg041 | 0xA840 | 0x40-0x9290 | 0x9290-0xA794 | 0/26 | 9290 A530 | 0x80159794 |
| 42 | cdstg042 | 0xB040 | 0x40-0xA65C | 0xA65C-0xA8F8 | 0/7 | A65C A694 | 0x801598F8 |
| 43 | cdstg043 | 0xC040 | 0x40-0xB820 | 0xB820-0xBDB0 | 0/9 | B820 BB4C | 0x8015ADB0 |
| 44 | cdstg044 | 0xC040 | 0x40-0xAB64 | 0xAB64-0xB9CC | 0/15 | AB64 B768 | 0x8015A9CC |
| 45 | cdstg045 | 0x8840 | 0x40-0x7CF0 | 0x7CF0-0x8640 | 0/13 | 7CF0 83DC | 0x80157640 |
| 46 | cdstg046 | 0xB840 | 0x40-0x9B60 | 0x9B60-0xB494 | 0/21 | 9B60 B230 | 0x8015A494 |
| 47 | cdstg047 | 0xC040 | 0x40-0xA89C | 0xA89C-0xBAC4 | 0/14 | A89C B860 | 0x8015AAC4 |
| 48 | cdstg048 | 0xB040 | 0x40-0x99C8 | 0x99C8-0xABD4 | 0/22 | 99C8 A970 | 0x80159BD4 |
| 49 | cdstg049 | 0xD840 | 0x40-0xB2F8 | 0xB2F8-0xD0F0 | 0/21 | B2F8 CE8C | 0x8015C0F0 |
| 50 | cdstg050 | 0xD840 | 0x40-0xB988 | 0xB988-0xD294 | 0/18 | B988 C988 D030 | 0x8015C294 |
| 51 | cdstg051 | 0xE040 | 0x40-0xCCB8 | 0xCCB8-0xD900 | 0/20 | CCB8 D69C | 0x8015C900 |
| 52 | cdstg052 | 0xC040 | 0x40-0xB658 | 0xB658-0xB9BC | 0/8 | B658 B758 | 0x8015A9BC |
| 53 | cdstg053 | 0xB840 | 0x40-0xAA5C | 0xAA5C-0xB3B0 | 0/16 | AA5C B14C | 0x8015A3B0 |
| 54 | cdstg054 | 0xB840 | 0x40-0xAF4C | 0xAF4C-0xB23C | 0/7 | AF4C AFD8 | 0x8015A23C |
| 55 | cdstg055 | 0x8040 | 0x40-0x76AC | 0x76AC-0x7B64 | 0/9 | 76AC 7900 | 0x80156B64 |
| 56 | cdstg056 | 0xC840 | 0x40-0xC008 | 0xC008-0xC2B4 | 0/7 | C008 C050 | 0x8015B2B4 |
| 57 | cdstg057 | 0xB840 | 0x40-0xACD4 | 0xACD4-0xB330 | 0/13 | ACD4 B0CC | 0x8015A330 |
| 58 | cdstg058 | 0xA840 | 0x40-0x9718 | 0x9718-0xA0E4 | 0/14 | 9718 9E80 | 0x801590E4 |
| 59 | cdstg059 | 0x7040 | 0x40-0x5AA4 | 0x5AA4-0x68BC | 0/11 | 5AA4 6658 | 0x801558BC |
| 60 | cdstg060 | 0xC040 | 0x40-0xB560 | 0xB560-0xBC84 | 0/9 | B560 BA20 | 0x8015AC84 |
| 61 | cdstg061 | 0xB840 | 0x40-0xA6A0 | 0xA6A0-0xB154 | 0/19 | A6A0 AEF0 | 0x8015A154 |
| 62 | cdstg062 | 0xB040 | 0x40-0x9510 | 0x9510-0xA8A8 | 0/16 | 9510 A644 | 0x801598A8 |
| 63 | cdstg063 | 0xE040 | 0x40-0xD43C | 0xD43C-0xD930 | 0/13 | D43C D6CC | 0x8015C930 |
| 64 | cdstg064 | 0xC040 | 0x40-0xAE40 | 0xAE40-0xBD9C | 0/14 | AE40 BB38 | 0x8015AD9C |
| 65 | cdstg065 | 0xB840 | 0x40-0xA800 | 0xA800-0xB1CC | 0/14 | A800 AF68 | 0x8015A1CC |
| 66 | cdstg066 | 0xB840 | 0x40-0xAAD0 | 0xAAD0-0xB438 | 0/19 | AAD0 B1D4 | 0x8015A438 |
| 67 | cdstg067 | 0x11840 | 0x40-0x1058C | 0x1058C-0x1138C | 0/23 | 1058C 11128 | 0x8016038C |
| 68 | cdstg068 | 0x5840 | 0x40-0x49C0 | 0x49C0-0x54FC | 0/17 | 49C0 5298 | 0x801544FC |
| 69 | cdstg069 | 0xF040 | 0x40-0xE790 | 0xE790-0xEA74 | 0/9 | E790 E810 | 0x8015DA74 |
| 70 | cdstg070 | 0xE040 | 0x40-0xD6A0 | 0xD6A0-0xDC6C | 0/8 | D6A0 DA08 | 0x8015CC6C |
| 71 | cdstg071 | 0xF040 | 0x40-0xE4E4 | 0xE4E4-0xE8C4 | 0/8 | E4E4 E660 | 0x8015D8C4 |
| 72 | cdstg072 | 0xE840 | 0x40-0xDF14 | 0xDF14-0xE198 | 0/6 | DF14 DF34 | 0x8015D198 |
| 73 | cdstg073 | 0x10840 | 0x40-0xF068 | 0xF068-0x10528 | 0/17 | F068 102C4 | 0x8015F528 |
| 74 | cdstg074 | 0x7840 | 0x40-0x6974 | 0x6974-0x7468 | 0/12 | 6974 7204 | 0x80156468 |
| 75 | cdstg075 | 0x4040 | 0x40-0x3A00 | 0x3A00-0x3C84 | 0/6 | 3A00 3A20 | 0x80152C84 |
| 76 | cdstg076 | 0x7840 | 0x40-0x4C58 | 0x4C58-0x7600 | 0/33 | 4C58 739C | 0x80156600 |
| 77 | cdstg077 | 0x5040 | 0x40-0x3C94 | 0x3C94-0x4B78 | 0/17 | 3C94 4914 | 0x80153B78 |
| 78 | cdstg078 | 0xB840 | 0x40-0xA748 | 0xA748-0xB23C | 0/12 | A748 AFD8 | 0x8015A23C |
| 79 | cdstg079 | 0x7040 | 0x40-0x5CC4 | 0x5CC4-0x6838 | 0/13 | 5CC4 65D4 | 0x80155838 |
| 80 | cdstg080 | 0x6040 | 0x40-0x50C4 | 0x50C4-0x5FEC | 0/16 | 50C4 5D88 | 0x80154FEC |
| 81 | cdstg081 | 0x7840 | 0x40-0x65F4 | 0x65F4-0x70BC | 0/14 | 65F4 6E58 | 0x801560BC |
| 82 | cdstg082 | 0x7040 | 0x40-0x67E8 | 0x67E8-0x6A6C | 0/6 | 67E8 6808 | 0x80155A6C |
| 83 | cdstg083 | 0x6040 | 0x40-0x3B24 | 0x3B24-0x56E0 | 0/24 | 3B24 547C | 0x801546E0 |
| 84 | cdstg084 | 0x7840 | 0x40-0x5E84 | 0x5E84-0x779C | 0/17 | 5E84 7538 | 0x8015679C |
| 85 | cdstg085 | 0x5040 | 0x40-0x4868 | 0x4868-0x4AEC | 0/6 | 4868 4888 | 0x80153AEC |
| 86 | cdstg086 | 0xA040 | 0x40-0x8FAC | 0x8FAC-0x9AE8 | 0/17 | 8FAC 9884 | 0x80158AE8 |
| 87 | cdstg087 | 0x8040 | 0x40-0x755C | 0x755C-0x7CFC | 0/11 | 755C 7A98 | 0x80156CFC |
| 88 | cdstg088 | 0x5040 | 0x40-0x3F18 | 0x3F18-0x49DC | 0/15 | 3F18 4778 | 0x801539DC |
| 89 | cdstg089 | 0x7040 | 0x40-0x5F98 | 0x5F98-0x6EA0 | 0/21 | 5F98 6C3C | 0x80155EA0 |
| 90 | cdstg090 | 0x6040 | 0x40-0x5778 | 0x5778-0x59FC | 0/6 | 5778 5798 | 0x801549FC |
| 91 | cdstg091 | 0x6040 | 0x40-0x5200 | 0x5200-0x5870 | 0/10 | 5200 560C | 0x80154870 |
| 92 | cdstg092 | 0x5040 | 0x40-0x3D48 | 0x3D48-0x4D48 | 0/17 | 3D48 4AE4 | 0x80153D48 |
| 93 | cdstg093 | 0xA040 | 0x40-0x9A2C | 0x9A2C-0x9CB0 | 0/6 | 9A2C 9A4C | 0x80158CB0 |
| 94 | cdstg094 | 0x7840 | 0x40-0x6F68 | 0x6F68-0x71EC | 0/6 | 6F68 6F88 | 0x801561EC |
| 95 | cdstg095 | 0x8840 | 0x40-0x7650 | 0x7650-0x8254 | 0/8 | 7650 7FF0 | 0x80157254 |
| 96 | cdstg096 | 0x9040 | 0x40-0x79A4 | 0x79A4-0x8954 | 0/19 | 79A4 86F0 | 0x80157954 |
| 97 | cdstg097 | 0x6840 | 0x40-0x620C | 0x620C-0x6490 | 0/6 | 620C 622C | 0x80155490 |
| 98 | cdstg098 | 0xA840 | 0x40-0x8C5C | 0x8C5C-0xA614 | 0/20 | 8C5C A3B0 | 0x80159614 |
| 99 | cdstg099 | 0x6840 | 0x40-0x638C | 0x638C-0x6610 | 0/6 | 638C 63AC | 0x80155610 |
| 100 | cdstg100 | 0xA040 | 0x40-0x9354 | 0x9354-0x9BE4 | 0/10 | 9354 9980 | 0x80158BE4 |
| 101 | cdstg101 | 0x7840 | 0x40-0x6E00 | 0x6E00-0x7084 | 0/6 | 6E00 6E20 | 0x80156084 |
| 102 | cdstg102 | 0x9040 | 0x40-0x77F8 | 0x77F8-0x89E0 | 0/12 | 77F8 877C | 0x801579E0 |
| 103 | cdstg103 | 0x7040 | 0x40-0x6BFC | 0x6BFC-0x6E80 | 0/6 | 6BFC 6C1C | 0x80155E80 |
| 104 | cdstg104 | 0x8040 | 0x40-0x6D84 | 0x6D84-0x7AA4 | 0/13 | 6D84 7840 | 0x80156AA4 |
| 105 | cdstg105 | 0xB040 | 0x40-0xA4FC | 0xA4FC-0xAB78 | 0/9 | A4FC A914 | 0x80159B78 |
| 106 | cdstg106 | 0xB840 | 0x40-0x98B4 | 0x98B4-0xB084 | 0/19 | 98B4 AE20 | 0x8015A084 |
| 107 | cdstg107 | 0x8040 | 0x40-0x706C | 0x706C-0x7C44 | 0/11 | 706C 79E0 | 0x80156C44 |
| 108 | cdstg108 | 0x6840 | 0x40-0x5B7C | 0x5B7C-0x6644 | 0/14 | 5B7C 63E0 | 0x80155644 |
| 109 | cdstg109 | 0x9040 | 0x40-0x7060 | 0x7060-0x8A18 | 0/20 | 7060 87B4 | 0x80157A18 |
| 110 | cdstg110 | 0x9040 | 0x40-0x893C | 0x893C-0x8BC0 | 0/6 | 893C 895C | 0x80157BC0 |
| 111 | cdstg111 | 0xA840 | 0x40-0x9D94 | 0x9D94-0xA018 | 0/6 | 9D94 9DB4 | 0x80159018 |
| 112 | cdstg112 | 0xA040 | 0x40-0x9AC4 | 0x9AC4-0x9D48 | 0/6 | 9AC4 9AE4 | 0x80158D48 |
| 113 | cdstg113 | 0xA040 | 0x40-0x9AD4 | 0x9AD4-0x9D58 | 0/6 | 9AD4 9AF4 | 0x80158D58 |
| 114 | cdstg114 | 0xA040 | 0x40-0x9AEC | 0x9AEC-0x9D70 | 0/6 | 9AEC 9B0C | 0x80158D70 |
| 115 | cdstg115 | 0xA040 | 0x40-0x9A74 | 0x9A74-0x9CF8 | 0/6 | 9A74 9A94 | 0x80158CF8 |
| 116 | cdstg116 | 0xD040 | 0x40-0xC4E8 | 0xC4E8-0xC9B4 | 0/9 | C4E8 C750 | 0x8015B9B4 |
| 117 | cdstg117 | 0xF840 | 0x40-0xC72C | 0xC72C-0xF2C4 | 0/39 | C72C F060 | 0x8015E2C4 |
| 118 | cdstg118 | 0x9840 | 0x40-0x76AC | 0x76AC-0x8FFC | 0/15 | 76AC 8D98 | 0x80157FFC |
| 119 | cdstg119 | 0xD040 | 0x40-0xC110 | 0xC110-0xCD80 | 0/23 | C110 CB1C | 0x8015BD80 |
| 120 | cdstg120 | 0x9840 | 0x40-0x88FC | 0x88FC-0x96FC | 0/23 | 88FC 9498 | 0x801586FC |
| 121 | cdstg121 | 0x9040 | 0x40-0x8848 | 0x8848-0x8DD8 | 0/9 | 8848 8B74 | 0x80157DD8 |
| 122 | cdstg122 | 0xB040 | 0x40-0x9E20 | 0x9E20-0xAC88 | 0/15 | 9E20 AA24 | 0x80159C88 |
| 123 | cdstg123 | 0xD840 | 0x40-0xC158 | 0xC158-0xD0B4 | 0/14 | C158 CE50 | 0x8015C0B4 |
| 124 | cdstg124 | 0xD040 | 0x40-0xBBC8 | 0xBBC8-0xCDD4 | 0/22 | BBC8 CB70 | 0x8015BDD4 |
| 125 | cdstg125 | 0x9040 | 0x40-0x73D8 | 0x73D8-0x8898 | 0/17 | 73D8 8634 | 0x80157898 |
| 126 | cdstg126 | 0x9040 | 0x40-0x7E74 | 0x7E74-0x8928 | 0/19 | 7E74 86C4 | 0x80157928 |
| 127 | cdstg127 | 0xA840 | 0x40-0x96A0 | 0x96A0-0xA194 | 0/12 | 96A0 9F30 | 0x80159194 |
