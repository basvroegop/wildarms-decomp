# Translation units of the game code (WILDARMS.EXE)

The game text (0x80021390-0x800B0654, 1648 functions) is split into **89 units**, one C file each
(`src/main/<prefix>_<topic>.c`; invented names, R7). Until lane 134 (2026-12-22) a unit was called after its file
offset: section 12 has the old names, which sections 8 and 10 still use, and section 11 the file plan, done since lane 140.
Six of the units are also linked into SCUS_946.08 and OPENING.EXE (section 9). Each unit's rodata is a paired `.rodata`
subsegment; its .data, .sdata, .sbss and .bss are named subsegments where they could be attributed.
The byte gate is green after `rm -rf build asm && make split && make check`.

## 1. What the compiler does (GCC 2.7.2 `-O2 -G8`, measured)

These facts drive the boundary rules below. Each was checked by compiling small probe files with the
project's cc1 (not kept; they are a few lines each: two functions with switches and string literals, a local
array initialiser, initialised and uninitialised statics, top-level `__asm__`).

1. **Function bodies are deferred.** cc1 parses the whole file before it outputs any function: strings,
   local aggregate initialisers, const and initialised data and top-level `__asm__` come out at parse
   time, in source order; then every function body is output in source order, and a function's jump
   tables go to `.rdata` while it is output. So a unit's .rodata is
   **[strings + const data, in source order][jump tables, in function order]**.
2. **Jump tables are `.align 3`.** In the retail rodata every odd-length jump table that is followed by
   another one in the same unit has a zero pad word (16 cases), and every jump table of a function has
   the same address residue mod 8. Unit sections themselves are only 4-aligned in the link, so all jump
   tables of one unit share one residue mod 8, and a residue change between adjacent tables without a pad
   word is a unit boundary.
3. **`-G8`:** strings of 8 bytes or less and initialised data of 8 bytes or less go to .sdata, in source
   order with the rest of the unit's small data. File-scope statics without an initialiser are emitted at the
   end of the unit (`.lcomm`), tentative definitions become commons (`.comm`).
4. **$gp is a per-declaration choice.** A small global is reached through `$gp` only where the unit's
   declaration gives its size; another unit with an incomplete declaration (array, struct of unknown
   size) loads it with `lui`/`%lo`. One unit has one declaration, so a symbol that one function loads via
   `$gp` and another loads with a plain (non-indexed) absolute load/store sits in two different units. No
   function in the binary does both for the same symbol, which supports the rule.

## 2. Evidence and how the boundaries were placed

- **R, rodata breaks (proof of existence).** Walking the game rodata in address order: any non-jump-table
  item after a jump table starts a new unit (`J→S`, `J→D`), and so does a jump-table residue change
  (`jtbl residue a→b`). 28 such breaks. Only strings, jump tables and const data referenced from text count
  as anchors; the three unattributed blocks (section 4) are excluded.
- **G, $gp/absolute conflicts (proof of existence, one-declaration assumption).** 117 small symbols are loaded
  or stored both via `$gp` and via a plain absolute access (indexed `lui/addu/lw` and address-of `addiu` are
  excluded). Each gives "no unit holds a `$gp` user and an absolute user". Five boundaries rest on these alone
  (`fld_load`, `sys_res`, `menu_main`, `menu_controller`, `menu_saver`); others are narrowed by them.
- **Must-link.** A string shared by two functions (GCC merges equal literals only within a unit), and a
  rodata or sdata anchor of a later function that sits before one of an earlier function, put those
  functions in one unit. 13 such spans; none conflicts with a G constraint.
- **Minimal cut set.** Each R window and each G pair is an interval that needs a cut; the minimum set of
  cuts that stabs them all, avoiding the must-link spans, has 33 cuts. Fewer units is not possible with
  this evidence; more units are likely (section 5).
- **Position inside the feasible range** (soft evidence, so lower confidence): the cut was placed where the
  fewest calls with all callers in the two neighbouring units, and the fewest data symbols used only by those
  units, cross it, and where the .sdata, .data, .sbss and .bss orders (owner = unit of the first user) need
  the fewest exceptions. Two were placed by hand: `gfx_screen` starts at `Gfx_SetClearColour` (its only
  callers are in `gfx_screen`, and `sys_main`'s data order ends with `func_80022920`'s datum), and `sys_print`
  starts at `func_80064330` (the pointer to its unit's string "0123456789ABCDEF" in .sdata is used only by
  `func_80064330` and `func_800643BC`).

**Confidence.** *Existence:* high for an R break, medium for a G-only boundary. *Position:* high when the
feasible range is at most 3 functions, medium up to 15 functions or with a clear score minimum, low
otherwise. A low position means the functions inside the stated range may belong to the neighbour; they
have no rodata, so moving them later is a pure `INCLUDE_ASM` move with no rodata change.

## 3. Units

Ranges are VRAM, end exclusive. "start feasible X..Y" is the range of functions where this unit can start
(the chosen start is the text range's first address).

| unit | text | rodata | .data | .sdata | .sbss | .bss | funcs | start-boundary evidence | confidence |
|---|---|---|---|---|---|---|---|---|---|
| `sys_main.c` | 80021390-800227EC | 80011498-800114E4 | 800C75AC-800C7650 | 800D2540-800D2580 | - | - | 15 | module start (first game function after the rodata/text split) | high |
| `sys_init.c` | 800227EC-80022948 | - | 800C7650-800C7654 | - | - | - | 4 | boot and opening end their own code with func_800227EC-func_80022920 and the .data word biosReset (section 9); compiled at -G0 | existence high, position high |
| `gfx_screen.c` | 80022948-80022FC8 | - | - | - | - | - | 7 | $gp/abs conflict on runFlags, frameStep, vsyncMode, viewW; start feasible 800227EC..8002298C (7 positions), chosen by hand; end: section 9 | existence high, position medium |
| `cd_file.c` | 80022FC8-80023754 | 800114E4-800114F4 | - | 800D2580-800D25AC | - | - | 13 | boot and opening hold func_80022FC8-func_800236A0 as one file (section 9); rodata 800114E4 J→S | existence high, position high |
| `fld_load.c` | 80023754-800248CC | - | - | - | - | - | 14 | $gp/abs conflict on stgFileIds, sysFileIds; start feasible 80023314..80023754 (8 positions) | existence medium, position medium |
| `sys_res.c` | 800248CC-80025504 | 800114F4-80011570 | - | 800D25AC-800D25E0 | - | - | 8 | $gp/abs conflict on mapImagesEnd, leaderId; start feasible 800248B8..80025208 (8 positions) | existence medium, position medium |
| `sys_pad.c` | 80025504-80026674 | - | 800C7654-800C7714 | 800D25E0-800D25E8 | - | - | 10 | group boundary, split in lane 135 (section 11) | existence: a choice (section 11) |
| `fld_layer.c` | 80026674-8002B510 | - | - | - | - | - | 29 | group boundary, split in lane 135; joined with the layers' set-up again in lane 142 (section 11) | existence: a choice (section 11) |
| `fld_anim.c` | 8002B510-8002DAC4 | - | 800C7714-800C7724 | - | 800D29C8-800D29D8 | - | 10 | group boundary, split in lane 135 (section 11) | existence: a choice (section 11) |
| `gfx_fade.c` | 8002DAC4-8002EF2C | - | - | - | - | - | 9 | group boundary, split in lane 135 (section 11); end: section 9 | existence: a choice (section 11) |
| `gfx_vram.c` | 8002EF2C-8002FAA8 | - | - | 800D25E8-800D25EC | - | - | 17 | opening holds func_8002EF2C-Gfx_StepClutAnims as one file (section 9) | existence high, position high |
| `fld_program.c` | 8002FAA8-8002FF34 | - | - | - | - | - | 4 | the end of `gfx_vram`'s file (section 9) | existence high, position high |
| `fld_player.c` | 8002FF34-80038DF4 | 80011570-800115AC | 800C7724-800C772C | 800D25EC-800D2600 | - | - | 77 | group boundary, split from `fld_program` in lane 135, joined with the party's functions again in lane 142 (section 11); a proven boundary (rodata 80011570 J→D; $gp/abs conflict on windowsOn, scrollBounds) lies somewhere in 8002DAC4..80030A14 | existence high, position low |
| `fld_leaderanim.c` | 80038DF4-80039C84 | 800115AC-800115C0 | 800C772C-800C7D60 | 800D2600-800D261C | - | - | 1 | rodata 800115AC jtbl residue 0→4; $gp/abs conflict on vehicleBoarded, footprintStepCount, stepSound, footprintStepSound +1; start feasible 80038D70..80038DF4 (2 positions) | existence high, position high |
| `fld_actor.c` | 80039C84-8003B964 | - | 800C7D60-800C7DB8 | - | - | - | 28 | group boundary, split in lane 135 (section 11) | existence: a choice (section 11) |
| `fld_actorstate.c` | 8003B964-8003E324 | - | 800C7DB8-800C7DE4 | - | - | - | 17 | group boundary, split in lane 135 (section 11) | existence: a choice (section 11) |
| `fld_effect.c` | 8003E324-80042D68 | 800115C0-800115E8 | 800C7DE4-800C7F64 | 800D261C-800D2620 | - | - | 36 | rodata 800115C0 jtbl residue 4→0; $gp/abs conflict on actorCount; start feasible 8003E2AC..8003E754 (6 positions) | existence high, position medium |
| `fld_ground.c` | 80042D68-80044B08 | 800115E8-800115FC | 800C7F64-800C7F6C | - | - | - | 8 | group boundary, split in lane 135 (section 11) | existence: a choice (section 11) |
| `fld_contact.c` | 80044B08-800458BC | - | - | 800D2620-800D2628 | - | - | 7 | the start of the old `33EE8`: a proven boundary (rodata 800115FC jtbl residue 0→4; $gp/abs conflict on tearDropCount, radarRunning, grappleIndex, hanpanIndex, all `fld_tool`'s) lies somewhere in 80044360..8004A9F8 (114 positions) | existence high, position low |
| `menu_list.c` | 800458BC-80046058 | - | - | - | - | - | 12 | group boundary, split in lane 136 (section 11) | existence: a choice (section 11) |
| `game_item.c` | 80046058-80047EE4 | - | 800C7F6C-800C839C | 800D2628-800D2630 | - | - | 31 | group boundary, split in lane 136 (section 11) | existence: a choice (section 11) |
| `game_spell.c` | 80047EE4-8004A9F8 | - | 800C839C-800C8554 | - | - | - | 61 | group boundary, split in lane 136 (section 11) | existence: a choice (section 11) |
| `fld_tool.c` | 8004A9F8-8004BB0C | 800115FC-8001162C | 800C8554-800C85A4 | - | - | - | 4 | group boundary, split in lane 136 (section 11); the last start the proven boundary above allows | existence: a choice (section 11) |
| `fld_script.c` | 8004BB0C-80050BD4 | 8001162C-8001169C | 800C85A4-800C8680 | 800D2630-800D2644 | - | - | 60 | group boundary, split in lane 136 (section 11) | existence: a choice (section 11) |
| `fld_expr.c` | 80050BD4-80052174 | - | 800C8680-800C872C | - | - | - | 41 | group boundary, split in lane 136 (section 11) | existence: a choice (section 11) |
| `menu_text.c` | 80052174-80054A9C | 8001169C-80011774 | - | 800D2644-800D2658 | - | - | 18 | the start of the old `41554`: rodata 8001169C J→S; start feasible 8004ECB0..80052814 (73 positions) | existence high, position medium |
| `menu_panel.c` | 80054A9C-80055944 | - | 800C872C-800C87F0 | 800D2658-800D265C | - | 800D30B0-800D5F30 | 20 | split in lane 140; EU starts a new object here (section 11: `panelPrimCount` descends, `panelPrims` follows commons) | existence high, position medium |
| `menu_sprite.c` | 80055944-80056500 | - | - | 800D265C-800D2660 | - | - | 12 | split in lane 140; EU starts a new object here (section 11: `spriteX` descends) | existence high, position medium |
| `menu_window.c` | 80056500-80056C38 | - | - | 800D2660-800D2664 | - | - | 10 | split in lane 140; EU starts a new object here (section 11: `windowStack` descends) | existence high, position medium |
| `menu_prim.c` | 80056C38-80057ED0 | - | - | 800D2664-800D267C | 800D29D8-800D29E0 | 800D5F30-800DC548 | 19 | split in lane 140; EU starts a new object here (section 11: the statics `drawOt`, `textSprtPool` follow commons); by the bytes from behind `Menu_WindowCovers` (80056B0C) up to `Menu_BeginFrame` (8005708C) | existence high, position medium |
| `menu_main.c` | 80057ED0-8005992C | 80011774-800117B8 | 800C87F0-800C8928 | - | - | 800DC548-800DC8D8 | 13 | $gp/abs conflict on windowCount, windowStackDepth; start feasible 80056BE0..80058A98 (34 positions) | existence medium, position low |
| `menu_party.c` | 8005992C-8005AFAC | - | 800C892C-800C8960 | 800D267C-800D2698 | 800D29E0-800D29E4 | 800DC8D8-800DC908 | 7 | rodata 800117B8 jtbl residue 4→0 (now `menu_skill`'s first table); start feasible 8005992C..8005B0E0 (11 positions); end: section 10 | existence high, position medium |
| `menu_item.c` | 8005AFAC-8005BF74 | 800117B8-800117F8 | 800C8960-800C8990 | 800D2698-800D269C | - | - | 12 | own copy of `menu_party`'s "%2d" (section 10); start at the first window after `menu_party`'s handler table and dispatcher | existence high, position medium |
| `menu_skill.c` | 8005BF74-8005D5F8 | 800117F8-80011838 | 800C8990-800C89B8 | 800D269C-800D26B8 | - | 800DC908-800DC938 | 9 | group boundary, split in lane 140 (section 11); EU leaves a gap in front of `skillWinEntries` | existence: a choice (section 11) |
| `menu_equip.c` | 8005D5F8-8005EE40 | 80011838-80011878 | 800C89B8-800C8A08 | 800D26B8-800D26D4 | - | 800DC938-800DC998 | 11 | position decided by the user, 2026-12-12 (section 10; AGENTS.md, section 6, point 3) | existence high, position medium |
| `menu_status.c` | 8005EE40-80060588 | 80011878-800118D8 | 800C8A08-800C8AE8 | 800D26D4-800D26F4 | - | 800DC998-800DC9F8 | 15 | own copies of `menu_skill`'s "%2d", "%4d/%4d", "%3d", "%2d%%" (section 10); feasible range one position under window integrity | existence high, position high |
| `menu_optionpage.c` | 80060588-8006210C | 800118D8-800119CC | 800C8AE8-800C8B14 | 800D26F4-800D2728 | - | - | 7 | rodata 800118D8 J→S; start feasible 800602F8..8006062C (5 positions) | existence high, position medium |
| `menu_tools.c` | 8006210C-80062804 | - | 800C8B14-800C8B2C | - | - | - | 5 | rodata 800119CC jtbl residue 0→4 (now `snd_driver`'s); start moved to Menu_ToolsWinOpen (2026-11-26, section 8): its .data handler table toolsWinHandlers lists Menu_ToolsWinOpen and Menu_ToolsWinClose | existence high, position high |
| `snd_driver.c` | 80062804-80064330 | 800119CC-800119F4 | - | 800D2728-800D2738 | - | - | 32 | boot and opening hold func_80062804-func_80064200 as one file (section 9) | existence high, position high |
| `sys_print.c` | 80064330-80064958 | 800119F4-80011A90 | - | 800D2738-800D273C | - | 800DC9F8-800DCA08 | 5 | rodata 800119F4 J→S; start feasible 800637F4..8006440C (14 positions), chosen by hand; boot and opening hold func_80064330-func_800647A0 as one file (section 9) | existence high, position high |
| `sys_lz.c` | 80064958-800652D4 | - | - | 800D273C-800D2740 | - | - | 5 | boot and opening hold func_80064958-func_80065010 as one file, linked before `sys_print`'s (section 9) | existence high, position high |
| `fld_encounter.c` | 800652D4-80066330 | - | - | - | 800D29E4-800D2A28 | 800DCA08-800DCA28 | 10 | the end of `sys_lz`'s file (section 9) | existence high, position high |
| `sys_meter.c` | 80066330-80066DC8 | - | 800C8B2C-800C8B7C | 800D2740-800D2748 | - | - | 7 | the start of the old `55710`: a proven boundary (rodata 80011A90 J→D, end of `sys_print` J-phase, start of the table block; $gp/abs conflict on btlLoadState) lies somewhere in 80066330..8006760C (15 positions) | existence high, position medium |
| `btl_main.c` | 80066DC8-8006C04C | 8001E50C-8001E6C0 | 800C8B7C-800C8E04 | 800D2748-800D2854 | 800D2A28-800D2A50 | 800DCA28-800DCA88 | 47 | group boundary, split in lane 137 (section 11) | existence: a choice (section 11) |
| `btl_util.c` | 8006C04C-8006C638 | - | - | - | - | - | 11 | group boundary, split in lane 137 (section 11); the first start the proven boundary below allows | existence: a choice (section 11) |
| `btl_model.c` | 8006C638-8006E1AC | 8001E6C0-8001E740 | 800C8E04-800C8E18 | - | - | - | 41 | the start of the old `5BA18`: rodata 8001E6C0 J→D; $gp/abs conflict on btlCtx; start feasible 8006C04C..8006C638 (12 positions) | existence high, position medium |
| `btl_turn.c` | 8006E1AC-80070FEC | 8001E740-8001E768 | 800C8E18-800C8F98 | - | - | - | 40 | group boundary, split in lane 137 (section 11) | existence: a choice (section 11) |
| `btl_status.c` | 80070FEC-8007197C | - | 800C8F98-800C8FC4 | 800D2854-800D2868 | 800D2A50-800D2A58 | - | 12 | group boundary, split in lane 137 (section 11) | existence: a choice (section 11) |
| `btl_target.c` | 8007197C-80073150 | 8001E768-8001E7D4 | - | - | - | - | 41 | group boundary, split in lane 137 (section 11) | existence: a choice (section 11) |
| `btl_state.c` | 80073150-8007553C | 8001E7D4-8001E858 | 800C8FC4-800C8FD0 | - | 800D2A58-800D2A80 | 800DCA88-800DCA98 | 22 | rodata 8001E7D4 J→D; $gp/abs conflict on autoBattleFlags; start feasible 8007240C..80073290 (21 positions); lane 137 moved it one function back, to `btlStateHandlers` 0 (section 11) | existence high, position low |
| `btl_anim.c` | 8007553C-80076908 | 8001E858-8001E880 | 800C8FD0-800C9064 | - | - | - | 8 | the start of the old `6491C`: rodata 8001E858 jtbl residue 4→0; start feasible 80075358..80075704 (4 positions) | existence high, position medium |
| `btl_draw.c` | 80076908-80078E6C | - | 800C9064-800C9174 | - | - | - | 19 | group boundary, split in lane 137 (section 11) | existence: a choice (section 11) |
| `btl_camera.c` | 80078E6C-8007B138 | - | 800C9174-800C936C | - | 800D2A80-800D2A90 | - | 42 | the start of the old `6824C`: a proven boundary (rodata 8001E880 J→D, now `btl_shot`'s first table) lies somewhere in 80075D00..8007B138 (67 positions) | existence high, position low |
| `btl_shot.c` | 8007B138-8007D60C | 8001E880-8001E990 | 800C936C-800C9420 | - | - | - | 38 | group boundary, split in lane 137 (section 11); the last start the proven boundary above allows | existence: a choice (section 11) |
| `btl_unit.c` | 8007D60C-80081ED4 | 8001E990-8001EADC | 800C9420-800C9558 | 800D2868-800D2878 | 800D2A90-800D2A9C | 800DCA98-800DCAC8 | 74 | rodata 8001E990 J→D; start feasible 8007D11C..8007D660 (12 positions) | existence high, position medium |
| `btl_party.c` | 80081ED4-80085314 | 8001EADC-8001EC08 | 800C9558-800C95D4 | 800D2878-800D287C | 800D2A9C-800D2AB0 | - | 25 | rodata 8001EADC J→D; start feasible 800819B4..8008225C (12 positions) | existence high, position medium |
| `btl_monster.c` | 80085314-800877E8 | 8001EC08-8001ECCC | 800C95D4-800C9614 | 800D287C-800D2880 | 800D2AB0-800D2AD0 | 800DCAC8-800DCCC8 | 17 | rodata 8001EC08 J→D; start feasible 80085138..8008560C (7 positions); lane 137 moved it one function on, behind the party's dispatcher (section 11) | existence high, position medium |
| `btl_effect.c` | 800877E8-800893A8 | 8001ECCC-8001ED0C | 800C9614-800C962C | 800D2880-800D2884 | - | - | 26 | the start of the old `7762C`: rodata 8001ECCC J→D; start moved to Btl_StartEffect (was func_800877E8) (2026-11-26, section 8): btl_monster's handler table monsterHandlers ends at func_800876C4, and Btl_StartEffect (was func_800877E8) on is the effect system this unit's btlEffectFns (was D_800C9614) dispatches; bss from tricksterSlots (now `btl_fastdrawcmd`'s), used only here | existence high, position high |
| `btl_armcmd.c` | 800893A8-8008A738 | 8001ED0C-8001ED24 | 800C962C-800C970C | 800D2884-800D2894 | - | - | 8 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_fastdrawcmd.c` | 8008A738-8008BC58 | 8001ED24-8001EDA4 | 800C970C-800C98AC | 800D2894-800D289C | 800D2AD0-800D2AD8 | 800DCCC8-800DCCE8 | 6 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_spellcmd.c` | 8008BC58-8008E14C | 8001EDA4-8001EDB8 | 800C98AC-800C9A64 | - | 800D2AD8-800D2AE8 | - | 66 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_enemycmd.c` | 8008E14C-8008EF38 | 8001EDB8-8001EE28 | 800C9A64-800C9FCC | - | - | - | 6 | rodata 8001EDB8 jtbl residue 4→0; start feasible 8008CC7C..8008E25C (64 positions) | existence high, position low |
| `btl_itemcmd.c` | 8008EF38-8008FE78 | - | 800C9FCC-800CA2F4 | - | - | - | 16 | group boundary, split in lane 138 (section 11); the end of the old `7D52C` and the start of the old `7EDCC` | existence: a choice (section 11) |
| `btl_stateeffect.c` | 8008FE78-80090540 | - | - | - | - | - | 4 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_menu.c` | 80090540-80092928 | 8001EE28-8001EE64 | 800CA2F4-800CA458 | - | 800D2AE8-800D2AF0 | 800DCCE8-800DD2E8 | 8 | a proven boundary (rodata 8001EE28 J→D) lies somewhere in 8008EE10..80090810 (29 positions); three cuts of lane 138 lie in it, this one is the last (the old `7EDCC` started at 8008F9EC; section 11) | existence high, position low |
| `btl_monsterwin.c` | 80092928-80093404 | - | 800CA458-800CA470 | 800D289C-800D28A0 | 800D2AF0-800D2B08 | - | 5 | split in lane 140; EU starts a new object here (section 11: `monsterWinCount`, a static, follows the common `battleMenuRing`); also the first start of the range below | existence high, position high |
| `btl_partywin.c` | 80093404-80093DA8 | - | 800CA470-800CA488 | 800D28A0-800D28A8 | - | - | 5 | rodata 8001EE64 jtbl residue 0→4 (now `btl_memberwin`'s first table) proves a boundary in 80092928..80093E68 (13 positions); since lane 140 `btl_monsterwin`'s start may be that one, and this one is by subject | existence: a choice (section 11) |
| `btl_memberwin.c` | 80093DA8-8009648C | 8001EE64-8001EF24 | 800CA488-800CA518 | 800D28A8-800D28C0 | 800D2B08-800D2B20 | 800DD2E8-800DD430 | 26 | own copies of `btl_partywin`'s "%8s" and "%4d" (section 10); feasible range one position under window integrity | existence high, position high |
| `btl_forcewin.c` | 8009648C-80096C44 | 8001EF24-8001EF54 | 800CA518-800CA530 | - | - | - | 5 | rodata 8001EF24 J→D; start at func_8009648C, the open handler its table D_800CA518 lists (section 10) | existence high, position high |
| `btl_tmd.c` | 80096C44-80097814 | - | - | - | - | - | 10 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_ai.c` | 80097814-800987B8 | - | 800CA530-800CA558 | - | - | 800DD430-800DD454 | 18 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_auto.c` | 800987B8-80099810 | - | 800CA558-800CA5F8 | - | - | - | 21 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_auto_rudy.c` | 80099810-8009A8E8 | 8001EF54-8001EF68 | 800CA5F8-800CA628 | 800D28C0-800D28C8 | - | - | 9 | group boundary, split in lane 138 (section 11) | existence: a choice (section 11) |
| `btl_auto_jack.c` | 8009A8E8-8009BD6C | 8001EF68-8001EF94 | 800CA628-800CA658 | 800D28C8-800D28D0 | - | - | 10 | rodata 8001EF68 jtbl residue 4→0; start feasible 8009A8E8..8009BA8C (9 positions); lane 138 moved it from 8009B90C to the first of them, the start of Jack's functions (section 11) | existence high, position medium |
| `btl_auto_cecilia.c` | 8009BD6C-8009D824 | 8001EF94-8001EFC0 | 800CA658-800CA688 | 800D28D0-800D28D8 | - | - | 12 | rodata 8001EF94 jtbl residue 0→4; start feasible 8009BD6C..8009CE78 (9 positions) | existence high, position medium |
| `btl_armhit.c` | 8009D824-8009DFD8 | - | 800CA688-800CA6B0 | - | - | - | 14 | group boundary, split in lane 139 (section 11); the end of the old `8B14C` and the start of the old `8CCB8` | existence: a choice (section 11) |
| `btl_fastdrawhit.c` | 8009DFD8-8009EEB8 | - | 800CA6B0-800CA704 | 800D28D8-800D28DC | - | - | 24 | group boundary, split in lane 139 (section 11) | existence: a choice (section 11) |
| `btl_enemyhit.c` | 8009EEB8-800A0D2C | - | 800CA704-800CAA84 | - | - | - | 46 | group boundary, split in lane 139 (section 11) | existence: a choice (section 11) |
| `btl_guardianhit.c` | 800A0D2C-800A1778 | - | 800CAA84-800CAAD8 | - | - | - | 8 | group boundary, split in lane 139 (section 11) | existence: a choice (section 11) |
| `btl_upperstart.c` | 800A1778-800A3620 | - | 800CAAD8-800CAC6C | - | - | - | 35 | group boundary, split in lane 139 (section 11) | existence: a choice (section 11) |
| `btl_uppereffect.c` | 800A3620-800A6510 | - | - | - | 800D2B20-800D2B28 | - | 12 | group boundary, split in lane 139 (section 11) | existence: a choice (section 11) |
| `menu_screen.c` | 800A6510-800A7318 | 8001EFC0-8001F0A8 | 800CAC6C-800CAC84 | 800D28DC-800D2930 | 800D2B28-800D2B30 | 800DD454-800DD468 | 7 | a proven boundary (rodata 8001EFC0 J→D) lies somewhere in 8009D824..800A67B0 (137 positions); all seven cuts of lane 139 lie in it, this one is the last and fits it best (`.sbss` alignment, section 11) | existence high, position low |
| `game_save.c` | 800A7318-800A792C | - | - | - | - | - | 4 | the start of the old `966F8`: rodata 8001F0A8 J→S (now `menu_name`'s) proves a boundary in 800A72C0..800A7D28 (8 positions); EU starts an object at `saveBlock`'s 8-aligned address, which allows it (section 11) | existence medium, position medium |
| `menu_name.c` | 800A792C-800A8890 | 8001F0A8-8001F0F0 | 800CAC84-800CAD08 | 800D2930-800D2954 | 800D2B30-800D2B50 | 800DD468-800DD4C8 | 6 | split in lane 140; EU starts a new object here (section 11: `namePage`, a static, follows the common `saveBlock`); inside the range above | existence high, position high |
| `menu_shop.c` | 800A8890-800AEC78 | 8001F0F0-8001F0FC | 800CAD08-800CAD14 | 800D2954-800D29B4 | 800D2B50-800D2B80 | 800DD4C8-800DD5D0 | 36 | rodata 8001F0F0 J→S; start feasible 800A8890..800A8D44 (3 positions) | existence high, position high |
| `menu_controller.c` | 800AEC78-800AF580 | - | 800CAD14-800CADF0 | 800D29B4-800D29BC | 800D2B80-800D2B88 | 800DD5D0-800DD600 | 5 | $gp/abs conflict on screenPanelRect, D_800D29B6, D_800D29B8, D_800D29BA; start feasible 800AE788..800AEFD8 (7 positions) | existence medium, position medium |
| `menu_map.c` | 800AF580-800AF9F4 | - | - | - | - | - | 4 | $gp/abs conflict on screenPanelRect, D_800D29B6, D_800D29B8, D_800D29BA; start feasible 800AF0CC..800AF89C (4 positions); lane 140 moved it to 800AF580, the start of the Magic Map (section 11) | existence medium, position medium |
| `menu_saver.c` | 800AF9F4-800B02A0 | - | - | - | - | - | 5 | group boundary, split in lane 140 (section 11) | existence: a choice (section 11) |
| `menu_runners.c` | 800B02A0-800B0654 | 8001F0FC-8001F110 | - | 800D29BC-800D29C0 | 800D2B88-800D2B98 | - | 4 | split in lane 140; EU starts a new object here (section 11: `bestRunners`, a static, follows the common `saverWork`) | existence high, position high |

Totals: 1648 functions. (At the first split: 1628 `INCLUDE_ASM`, 2 C functions in `fld_layer.c`, 18 empty
`void f(void) {}` stubs; `reports/progress.txt` has the current state.)

## 4. Regions not attributed to a unit

| region | range | why it is not split or not attributed |
|---|---|---|
| rodata lead | 80011420-80011498 | Ten small tables before `main`'s strings; nine start with a word that holds its own address, followed by function and data pointers (`rsin`, `rcos`, `rand`, `RotMatrix`, `LoadImage`...). Code writes to them (`func_8002FD50`, `Fld_ScrCallCode` (was `func_8004ECF8`)), so they are not ordinary GCC rodata. Either `sys_main.c`'s first const data or a separate object linked first; kept as its own `rodata` subsegment. |
| rodata tables | 80011A90-8001E50C | 0x4A7C bytes of const game tables (item, spell, monster, place names and descriptions, stat tables) referenced from all over the program, between the J-phase of `sys_print` and the S-phase of `btl_main`. 64 blocks start with a self-address word, like the lead tables; that is a plausible object boundary per block (data-only objects), but not proven, so it stays one `rodata` subsegment. It could also be the head of `btl_main`'s S-phase. |
| rodata tail | 8001F110-80020910 | A 0x1800-byte all-zero table indexed as 16-byte cells by `func_80054A38` (unit `menu_text`), after the last unit's strings. Could be the last unit's data or a separate object; own `rodata` subsegment. |
| `rest_sbss` | 800D2B98-800D30B0 | PsyQ .sbss (first referenced 800D2B98) and the .sbss commons, where game and library commons are interleaved in linker order. |
| `rest_bss` | 800DD600-80134C30 | PsyQ .bss and all .bss commons (same reason). The game's own bss data (most of its globals) lives here; its owners are the units that define the matching tentative definitions, which the binary does not show. |

## 5. Units that probably contain more units

**The files were split after the plan of section 11** (lanes 135 to 140): where a paragraph below still
suggests file names, section 11 replaces them. The groups themselves are the reasoning behind that plan.

No evidence splits these further, so each is reported as one unit:
`btl_unit.c` (74). A unit without strings, const data, jump tables or a `$gp` conflict
is invisible to these methods. Signals that could split them later: a function that becomes C and whose
declarations then prove a `$gp`/absolute split, static-function call clusters, and the self-address
word hypothesis for data.

**`fld_contact` .. `fld_expr`, the old `33EE8` by subsystem (lane 114, 2026-12-20; one file until lane 136 split it by
these groups).** Its 216 functions fall into groups that follow one another in the text, each with its data in the same
order in `.data`:

| file | group | text | what | data |
|---|---|---|---|---|
| fld_contact | field contact | 80044B08-800458BC | bodies against the leader and the actors, the world map's zoom towards places, the actor the leader touches | .sdata 800D2620, 800D2624 |
| menu_list | menu lists | 800458BC-80046058 | the list the item, skill and equipment windows show, its text colours | - |
| game_item | items | 80046058-80047114 | the item list, equipment, stats, levels and experience, walking steps | .data 800C7F6C (the level step table); .sdata 800D2628-800D262C |
| game_item | item use | 80047114-80047EE4 | the handlers of the item table, by item id | .data 800C7F9C (the item table) |
| game_spell | spells | 80047EE4-8004A9F8 | the handlers of the spell table, by spell id, and casting | .data 800C839C (the spell table) |
| fld_tool | tools | 8004A9F8-8004BB0C | the player's tools (Bombs .. Wand, by `toolNames` id) | .data 800C8554-800C85A0 (the Radar's offsets); the `$gp` counters tearDropCount .. hanpanIndex |
| fld_script | map start | 8004BB0C-8004BFCC | the view size, loading the map data, starting the map, the script's text box | .data 800C85A4 (the text box rects) |
| fld_script | script commands | 8004BFCC-80050BD4 | the commands of the field script (with the map's areas and party placement between them), starting scripts, the per-frame interpreter | .data 800C85DC (the command table); .sdata 800D2630-800D2640 |
| fld_expr | expressions | 80050BD4-80052174 | map offsets, the expression evaluator and its operators, the script's variables, the flag bits | .data 800C8680 (the operator table) |

None of the cuts is proven (section 11). The start of the expressions, 0x80050BD4, is the strongest: their operator table
is the last `.data` object. The tools' counters are the `$gp`/absolute conflict in section 3: `fld_tool` reaches them
through `$gp`, fld_effect absolutely.

**`btl_model` .. `btl_target`, the old `5BA18` by subsystem (lane 115, 2026-12-21; one file until lane 137 split it by
these groups).** Its 135 functions are the battle's unit helpers, in groups that follow one another in the text:

| file | group | text | what | data |
|---|---|---|---|---|
| btl_model | frame rate, angles, textures | 8006C638-8006CE70 | VSync mode and frame step, angles, TMD/mesh textures, empty OT entries | .data 800C8E04 (`btlFrameSteps`) |
| btl_model | view and moves | 8006CE70-8006D258 | `view_t` reset, `btlMove_t` set, scale, length, turned offsets | - |
| btl_model | models, poses, animations | 8006D258-8006DDBC | model flags, placing the party, low-HP and state poses and tints, free model records, `Btl_PlayAnim`, `DR_MODE`s | - |
| btl_model | menu callbacks, encounter | 8006DDBC-8006E1AC | the battle menu's clear/cancel callbacks, the encounter and backdrop (`btlEncounter`, `btlBackdropId`) | - |
| btl_turn | surprise, running, turn order, commands | 8006E1AC-80070088 | `Btl_RollSurprise`, `Btl_TryRun`, `Btl_BuildOrder`, `Btl_StartCmd`, the monsters' commands, removal, standing tests, move targets, Fast Draw mastery | .data 800C8E18-800C8F58 (surprise ranks, `orderSpeedDiffs`, `orderSwapChances`, the "Randomizer" rows) |
| btl_turn | HP/MP, states, abilities | 80070088-800706E0 | load/save HP and MP, clearing states, the accessory and monster abilities, the bit helpers | - |
| btl_turn | hits | 800706E0-80070FEC | parry, the flash, `Btl_CanTakeCmd`, critical hits, `Btl_CalcDamage` (asm, the register wall) | .data 800C8F58, 800C8F84 |
| btl_status | scale, light, status window | 80070FEC-80071740 | unit scale, the light's colour, the party's status window and its panels | .data 800C8F98 (`statusSlotX`); .sdata 800D2854 (its formats); .sbss 800D2A50 |
| btl_status | skill lists, shaking, sprites | 80071740-8007197C | the skill list entries, screen shake, animated sprites | .data 800C8FAC |
| btl_target | unit accessors | 8007197C-80071C48 | position, offset, home, aim, model, group, slot, weaknesses | - |
| btl_target | targeting | 80071C48-80072A6C | picking units by HP, level, weakness, openness; group means and counts | - |
| btl_target | command setters | 80072A6C-80072C58 | the party's commands (attack, defend, skill, item, Guardian, Force) | - |
| btl_target | queries | 80072C58-80073150 | instant units, lowest HP, the strongest hit, state values, Auto Battle | - |
| btl_state | first state | 80073150-80073290 | `Btl_StateStart` (`btlStateHandlers` 0) | - |

None of the cuts between them is proven (section 11). `Btl_StateStart` is `btlStateHandlers` 0; section 3 gives the
start of `btl_state` as feasible from 0x8007240C, so it opens that file with the other 20 handlers.

**`btl_state` (lane 115).** One file: the battle's states `btlStateHandlers` 0..20 (`BTL_STATE_*`,
`Btl_StateStart` .. `Btl_StateEventEnd`, 80073150-800754FC) and `Btl_StateWaitButtons`
(800754FC, not in the table).

**`btl_effect` .. `btl_spellcmd`, the old `7762C` by subsystem (lane 115, 2026-12-21; one file until lane 138 split it
by these groups).** Its 106 functions:

| group | text | what | data |
|---|---|---|---|
| effects | 800877E8-80088728 | `Btl_StartEffect`, the effect kinds of `btlEffectFns` (move, trail, rise, circle, spin), `Btl_RunEffects` | .data 800C9614 (`btlEffectFns`) |
| field and light colours | 80088728-80088B88 | `fieldColor` and the light's colour matrix and back colour, moved over frames | - |
| model tints and lights | 80088B88-800893A8 | CLUT tints by state (`Btl_SetObjTint`), own lights for a model | .sdata 800D2880 |
| ARM commands | 800893A8-8008A738 | aiming, the drivers of `armCmds` (by `armNames` id: shot, rocket, orbs, bazooka, Wild Bunch), `Btl_RunArmCmd` | .data 800C962C-800C966C, 800C966C (`armCmds`); .sdata 800D2884-800D2894 |
| Fast Draw commands | 8008A738-8008BC58 | the drivers of `fastDrawCmds` (by `fastDrawNames` kind), `Btl_RunFastDrawCmd` | .data 800C970C-800C976C, 800C976C (`fastDrawCmds`); .sdata 800D2894; .sbss 800D2AD0-800D2AD8; .bss 800DCCC8 |
| spell drivers | 8008BC58-8008D3C8 | `btlReflects`, `Btl_RunAttackSpell`, `Btl_RunStateSpell`, `Btl_RunDrainSpell`, `Btl_RunSupportSpell` | .sbss 800D2AD8-800D2AE4 |
| spell commands | 8008D3C8-8008E11C | `spellCmds` (by `spellNames` id): `Btl_SpellCmd*`, `Btl_RunSpellCmd` | .data 800C98AC (`spellCmds`) |
| animation test | 8008E11C-8008E14C | `Btl_IsAnimAt` | - |

The first three groups are `btl_effect`, the ARM commands `btl_armcmd`, the Fast Draw commands `btl_fastdrawcmd`, the
last three `btl_spellcmd` (section 11). The data follows the text group by group, so the boundaries hold, but no byte
evidence proves them.

**The hits, the effects from kind 100 and the menu screens (lane 116, 2026-12-21; one file, `8CCB8`, until lane
139 split it).** Its 142 functions are the hits behind the battle's commands, the effects from kind 100 and the
menu screen stack (banners in the `.c` files `btl_armhit` .. `menu_screen`):

| group | text | what | data |
|---|---|---|---|
| ARMs | 8009D8D8-8009DFD8 | Rudy's guns: `armDefs`, bullets, chance and damage, `armFns` (by `armNames` id: shot, rocket), `Game_UseArm`, `Btl_FireArm` | .data 800CA688 (`armLuckBonus`), 800CA690 (`armFns`) |
| Fast Draws | 8009DFD8-8009EEB8 | Jack's techniques: `fastDrawDefs`, class, chance, damage, the hits of `fastDrawFns` (by `fastDrawNames` kind: Psycho Crack .. Slash Rave, `trumpCardLevel`), `Game_UseFastDraw`, `Btl_UseFastDraw` | .data 800CA6B0 (`fastDrawLuckBonus`), 800CA6B8 (`trumpCardPowers`), 800CA6C4 (`fastDrawFns`); .sdata 800D28D8 (`trumpCardLevel`), 800D28DA (`slashRaveHits`) |
| enemy skills | 8009EEB8-800A0D2C | the monsters' skills: `enemySkillDefs`, `enemySkillFns` (214, by `enemySkillNames` id: `Btl_Skill*`), `Btl_UseEnemySkill` | .data 800CA704 (`pickpocketItems`), 800CA714 (`gasCloudStates`), 800CA724 (`shriekStates`), 800CA72C (`enemySkillFns`) |
| Guardians | 800A0D2C-800A1778 | `guardianDefs`, `guardianFns` (by rune: attack, Death, Castle, Life, Love), `Btl_SummonGuardian` | .data 800CAA84 (`guardianFns`) |
| effects from kind 100: entries, helpers, runner | 800A1778-800A2194 | effect entries' objects and animations, angles, the Bézier step, `Btl_StartUpperEffect`, `Btl_RunUpperEffects` | .data 800CAAF8 (`btlUpperEffectFns`), 800CAB24 (`btlOverlayEffectFns`) |
| effects from kind 100: starters | 800A2194-800A3620 | bursts, rings, spirals, element bursts, the absorb, reflect, Awaken and Dummy Doll effects, the fade-out | .data 800CAAD8 (`elementBurstFrames`) |
| effects from kind 100: handlers | 800A3620-800A6510 | `btlUpperEffectFns` 0..10 (kinds 100..110: `Btl_Effect*`) | .sbss 800D2B20 (`effectLightColor`, a static) |
| menu screens | 800A6510-800A7318 | the screen images, `Menu_InitScreens`, the screen stack (`Menu_EnterScreen`, `Menu_LeaveScreen`, `Menu_ScreenInput`, `Menu_DrawScreen`; `MSCREEN_*`) | rodata 8001EFC0; .data 800CAC6C (panel rects); .sdata 800D28DC-800D2924 (rects); .sbss 800D2B28 (`screenReenter`); .bss 800DD454 (`screenArgs`); commons `screenDepth`, `screenStack` |

The groups are the files `btl_armhit` (with the ARM accessors before it), `btl_fastdrawhit`, `btl_enemyhit`,
`btl_guardianhit`, `btl_upperstart` (two groups), `btl_uppereffect` and `menu_screen` (section 11). Their tables follow
one another in `.data` in the order of the text. `menu_screen` starts at `Menu_GetScreenImage` (800A6510), which only
`Menu_EnterScreen` calls; its data was the old file's last in every section (`.rodata`, `.data`, the `.sdata` rects,
`screenReenter`). The drivers behind `armCmds` (btl_armcmd), `fastDrawCmds` (btl_fastdrawcmd) and `spellCmds`
(btl_spellcmd) call these hits, so the ARM and Fast Draw files may also have been one with theirs: open.

**`btl_party` and `btl_monster`: the unit handlers (lane 117, 2026-12-22; their boundary moved in lane 137).** A battle unit's
step function runs entry `btlUnit_t.handler` (`UNITH_*`) of a handler table: `partyHandlers` for the
party (btl_party's `Btl_Party*`), `monsterHandlers` for the monsters (btl_monster's `Btl_Monster*`), the same
step at the same index in both. Banners in `btl_party.c` and `btl_monster.c`:

| unit | group | text | what | data |
|---|---|---|---|---|
| btl_party | helpers | 80081ED4-800820D4 | `Btl_AbsorbsSpell` (UST_SUCTION, ABIL_ABSORB_MAGIC), `Btl_PosAround`, `Btl_SetDown` | - |
| btl_party | a command | 800820D4-80082ED0 | `UNITH_IDLE` .. `UNITH_RETURN`: idle, start (retarget), aim with the Force's start sequence, the plain attack, the way back | .data 800C9558 (`forceStartKinds`); .sbss 800D2A9C-800D2AAC (`attackSound`, `forceStartKind`, `attackFrames`, `guardianFrame`) |
| btl_party | a hit taken | 80082ED0-80083B1C | `UNITH_TAKE_HIT` .. `UNITH_DOWN`: parry, critical hit and damage, the reaction (Dummy Doll), the number, "Counterattack!", a parried hit (Protector), HP 0 (Life Guard, ABIL_SACRIFICE) | - |
| btl_party | skills and items | 80083B1C-80084A88 | `Btl_SetRandomAttack`, `UNITH_SKILL` (`Btl_PartyStartSkill`: ARMs, Fast Draws, spells, MP, "Silenced!"), `UNITH_RUN_SKILL` (`Btl_RunSkillCmd`), `UNITH_USE_ITEM`, `UNITH_RUN_ITEM` | - |
| btl_party | the Guardians | 80084A88-80085138 | `UNITH_SUMMON` (the Guardian's model and the camera), `UNITH_GUARDIAN` | .data 800C9564 (`guardianModel`), 800C9570; .sdata 800D2878 (`savedBattleView`) |
| btl_party | Protector, the way back | 80085138-800852A4 | `UNITH_PROTECT` (Rudy takes the hit), `UNITH_GO_HOME`; `func_80085288` (empty, in no table) | - |
| btl_party | the party's dispatcher | 800852A4-80085314 | `Btl_RunPartyHandler` | .data 800C957C (`partyHandlers`, 22 entries) |
| btl_monster | a command | 80085314-80085C4C | idle, aim, the plain attack (by `func_800819B4`'s kind), the way back | - |
| btl_monster | a hit taken | 80085C4C-80086620 | take hit (UST_PRISON), the reaction (`Btl_MonsterReact`, asm: 2 words), the number, the counter, a parried hit | rodata 8001EC08 (jump tables); .sbss 800D2AB0 (written only) |
| btl_monster | beaten | 80086620-800871B4 | `Btl_StepBeatenRays`, `Btl_MonsterBeaten` (finishing effects by party slot, a boss's rays, exp, gella and drops) | .sdata 800D287C; .sbss 800D2AB8 (counted, never read); .bss 800DCAC8 (`beatenRays`) |
| btl_monster | skills, running away, restless | 800871B4-80087778 | `UNITH_SKILL`, `UNITH_RUN_SKILL`, `UNITH_RUN_AWAY` (CMD_RUN_AWAY), `UNITH_RESTLESS` (CMD_RESTLESS); `func_8008775C` (in no table) | - |
| btl_monster | the monsters' dispatcher | 80087778-800877E8 | `Btl_RunMonsterHandler` | .data 800C95D4 (`monsterHandlers`, 16 entries) |

The layout is symmetric: [party handlers .. `func_80085288`] [`Btl_RunPartyHandler`] [monster handlers
.. `func_8008775C`] [`Btl_RunMonsterHandler`], and the two tables follow btl_party's own data in `.data`
(800C9558-800C957C, then 800C957C, 800C95D4). That reads as two files that each end with their
dispatcher, and puts each table in the file whose handlers it lists. So lane 137 moved the `btl_party | btl_monster`
boundary from 0x800852A4 to 0x80085314, inside the feasible range of section 3 (80085138..8008560C), with
`partyHandlers` the last `.data` of btl_party. The bytes allow both places (section 11).

**`btl_auto_cecilia`: Cecilia's Auto Battle (lane 117).** Banners in `btl_auto_cecilia.c`:

| group | text | what | data |
|---|---|---|---|
| helpers | 8009BD6C-8009C654 | `Btl_CeciliaCast` (a spell for a member, if she can pay), `Btl_AutoDefendMember` (no caller), `Btl_CeciliaAutoDefend`, `Btl_CeciliaAutoRecover` (Revive, Restore, Heal; Revive Fruit, Medicine), `Btl_CeciliaPickSpell` | .data 800CA658 (`ceciliaDefendPcts`), 800CA664 (`ceciliaHealPcts`); .sdata 800D28D0 (`ceciliaHealOrder`) |
| the plans | 8009C654-8009D824 | one per `autoBattleNames` entry: `Btl_CeciliaAllOut`, `Btl_CeciliaBalanced` (asm, register wall), `Btl_CeciliaDefense`, `Btl_CeciliaSurvival`, `Btl_CeciliaReserve`; `Btl_CeciliaAutoTurn`, `Btl_CeciliaAutoCmd` (by `unit->chr->autoBattle`) | .data 800CA684 (`ceciliaBalancedKinds`); rodata 8001EF94 (jump table) |
| the ARM accessors (btl_armhit since lane 139) | 8009D824-8009D8D8 | `Btl_GetArmDef`, `Game_IsArmUsable`, `Game_GetArmTarget`, `func_8009D8B4` (`armDef_t.unk_8`, no use found) | - |

Rudy's and Jack's plans are btl_auto_rudy's and btl_auto_jack's (btl_auto's dispatchers pick them by party slot);
the help lines of "Defense" and "Survival" read swapped against what the two plans do (doc comments in
`btl_auto_cecilia.c`). The ARM accessors are the counterparts of btl_fastdrawhit's Fast Draw accessors
and stand right before the ARMs' hits, so lane 139 moved them to `btl_armhit`; section 3's window allowed it (the old
`8CCB8` could start from 0x8009D824). No byte evidence.

**`btl_unit`: a battle unit's bookkeeping (lane 118, 2026-12-22; no boundary moved).** Banners in
`btl_unit.c` and `btl_unit.h`:

| group | text | what | data |
|---|---|---|---|
| messages | 8007D60C-8007DAF4 | `Btl_PrintMessage`, `Btl_ShowMessage` (a `BTL_MSG_*` id built by its kind: names, items, skills, Force commands) | .data 800C9420 (`btlMessageKinds`); .bss 800DCA98 (`btlMessageText`); rodata (a jump table) |
| numbers | 8007DAF4-8007E088 | `Btl_CountNums`, `Btl_SetNumDigits` ("MISS!", digits), `Btl_ShowNum` (`BTLNUM_*`), `func_8007E064` (no caller) | .sdata 800D2868 (the "MISS!" initializer); rodata (the `left` initializer, a jump table) |
| the battle menu: targets, skills, items | 8007E088-8007E934 | `Btl_DrawTargetCursor`, `Btl_ListMonsters`, `Btl_IsSkillUsable`, `Btl_GetSkillTarget`, `Btl_CanAffordSkill`, `Btl_GetMpLeft`, `Btl_GetItemCountLeft`, `Btl_ListRunes`; `func_8007E92C` (empty) | - |
| the battle menu: the picks | 8007E934-8007F42C | `Btl_PickRun`/`Btl_PickFight` (the ring's escape and fight), `Btl_PickAttack` .. `Btl_PickGuardian` (`CMD_*` into `cmds[]`), `Btl_CountDefends`, the target picks, the turn order places, `Btl_FindReadyMember`; `Btl_SetCmdArg` (a command's `arg`) | - |
| stats | 8007F42C-8007FEF0 | `func_8007F42C` (no caller), `Btl_PickConfusedSpot`, `Btl_LoadMonsterStats`, `Btl_SetupStats`, `Btl_ApplyStateStats`, `Btl_RefreshUnits`, `Btl_ApplyTurnStates` (regeneration, poison) | .data 800C9468, 800C946C (`confusedSpots`), 800C94EC-800C9510 (`boostStates`, `boostStats`, `sonicVisionBoosts`) |
| states and elements | 8007FEF0-800804C4 | `Btl_ResistsState`, `Btl_LoadElements`, `Btl_ElementFactor`, `Btl_SetupElements`, `Btl_ApplyStateElements`, `Btl_AddPercent` | - |
| state timers | 800804C4-800808A8 | `Btl_StepUnitStates`/`Btl_StepUnitState`, `Btl_StepBattleStates`/`Btl_StepBattleState`, `Btl_StepAllStates`, `Btl_EndHide`, `Btl_WakeUp` | .data 800C9510-800C9544 (`timedStates`, `timedBattleStates`, `stateEndChances`) |
| the Force gauge | 800808A8-80080BD4 | `Btl_GainForce` (by `forceGains`), `Btl_UpdateGauge` (`GAUGE_*`), `Game_InitForces` | .sdata 800D2870 (`forceGain`), 800D2874 (`secondCmdMember`) |
| hits taken | 80080BD4-80081074 | `Btl_StartTakeHit`, `Btl_StartTakeHits` (`HITF_*`) and its six wrappers (`Btl_HitTargets`, `Btl_SpellHitTargets`, `Btl_FlinchTargets`, ...), `Btl_TakeDamage` | .sbss 800D2A90-800D2A9C (`nextHitByGroup`, `nextHitBySlot`) |
| every unit | 80081074-80081634 | `Btl_ForEachUnit` (`UNITS_*`) | rodata (two jump tables) |
| counters and spell costs | 80081634-800818B8 | `Btl_TryCounter`, `Btl_PaySpell` | .data 800C9544 (`counterLuckChances`) |
| the monsters' animations | 800818B8-80081C1C | `Btl_GetMonsterAnim`, `Btl_GetMonsterAnimFrames`, `Btl_GetMonsterMoveKind`, `Btl_GetMonsterCmdMoveKind`, `Btl_GetMonsterHitIndex` (an index into the frame list) | rodata (the `lists` initializer, a jump table) |
| spells | 80081C1C-80081ED4 | `Btl_TryReflect`, `Btl_GetSpellAmount`, `Btl_TryAbsorbMagic` | - |

The unit's `.data` follows its text group by group (the message kinds, then the stats' tables, the timers',
the counter's), which fits one file as well as several in that order. The groups fall into three themes: the
battle's messages and numbers with the battle menu's checks and picks (8007D60C- 8007F42C, the callers in
btl_menu, btl_partywin, btl_memberwin, btl_forcewin), a unit's stats, states, elements, timers and gauge
(8007F42C-80080BD4), and the hits, the steps over every unit and the monsters' animations (80080BD4-80081ED4,
the callers in btl_party, btl_monster, btl_armcmd .. btl_itemcmd). The spell group leads straight into
btl_party's helpers (`Btl_AbsorbsSpell` tests the same states as `Btl_TryAbsorbMagic`), so it could also open
btl_party's file. Suggested files: `btl_message.c` (messages and numbers), `btl_menu_cmd.c` (the two menu
groups), `btl_stats.c` (stats .. the Force gauge), `btl_unit.c` (hits taken .. spells). Not moved: no byte
evidence for a boundary inside the unit.

**`btl_partywin`, `btl_memberwin`, `btl_forcewin` .. `btl_auto_jack`: the battle menu's windows and the Auto Battle
(lane 119, 2026-12-22; `btl_forcewin` on were two files, `858BC` and `8ACEC`, until lane 138 cut them anew).** The
battle menu (btl_menu) builds `battleMenuWindows` from its descriptors; these units hold five of its windows. Banners in
the `.c` files:

| unit | group | text | what | data |
|---|---|---|---|---|
| btl_partywin | the party window | 80093404-80093DA8 | `battleMenuWindows[0]`: `Btl_PartyWin{Open,Close,Update,Draw}`, `Btl_PartyWindow`; picks the member whose Skill, Equip, Auto Battle or Status window opens (by `MENU_*`), or a member as a target (Btl_PickPartyTarget; Cecilia's Dual Cast opens her skill window again) | .data 800CA470 (`btlPartyWinRects`, `btlPartyWinHandlers`); .sdata 800D28A0-800D28A8 ("%8s", "%4d") |
| btl_memberwin | the unit formation window | 80093DA8-80094570 | `battleMenuWindows[9]` ("Unit: Change unit formation."): `Btl_FormationWin*`, `Btl_FormationWindow`; writes `gameState.formation` | .data 800CA488 (`btlFormationWinRects`, `btlFormationWinHandlers`); .sbss 800D2B08 (`formationLeft`, `formationLastStep`); .bss 800DD2E8-800DD340 (`btlFormationWinPanels`, `formationOld`, `formationNew`, `formationCursors`) |
| btl_memberwin | the status window | 80094570-800950C8 | `battleMenuWindows[7]`: `Btl_ShowMemberName`, `Btl_StatusWin{Setup,Open,Close,Update,Draw}`, `Btl_StatusWindow` (the gauge, levels, states, hp and mp; a pick swaps the turn order place) | .data 800CA4B0 (`btlStatusWinRects`, `btlStatusWinHandlers`); .sbss `statusOrderPlace`; .bss `btlStatusWinPanels`, `statusGaugePolys` |
| btl_memberwin | item checks | 800950C8-80095234 | `Menu_GetItemDef`, `Menu_CanUseItem` (in or out of battle; Cecilia's Mystic reads the item's hidden power), `Menu_GetItemTarget` | - |
| btl_memberwin | the item window | 80095234-80095A08 | `battleMenuWindows[1]`: `Btl_ItemWin*`, `Btl_ItemWindow`, `Menu_SetItemBright` (no caller); Bullet Clip opens Rudy's ARM list, Dist Dims has its own kind | .data 800CA4D8 (`btlItemWinRects`, `btlItemWinHandlers`) |
| btl_memberwin | the skill window | 80095A08-8009648C | `battleMenuWindows[3]` (ARMs, Fast Draws, spells): `Btl_SkillWin*`, `Btl_SkillWindow` | .data 800CA4F0 (`btlSkillWinRects`, `btlSkillWinHandlers`); .sdata 800D28BC (`dualCastPicked`); .sbss `skillTargetBits`; .bss `btlSkillWinPanels` |
| btl_forcewin | the Force window | 8009648C-80096C44 | `battleMenuWindows[10]`: `Btl_ForceWin*`, `Btl_ForceWindow` (by `forceNames`, `forceHelp`) | .data 800CA518 (`btlForceWinRects`, `btlForceWinHandlers`) |
| btl_tmd | the TMD converter | 80096C44-80097814 | `Btl_TmdConvBegin`, `Btl_TmdConvCount`, `Btl_TmdMoveTPage`, `Btl_TmdMoveClut`, `Btl_TmdConvF3`/`FT3`/`G3`/`GT3`, `Btl_TmdConvPrims`, `Btl_ConvertTmd` (no caller): a TMD into the battle's model records (`tmdConv_t`, `btlMeshHeader_t`, `tmdF3_t` ..) | .sbss 800D2F84 (`tmdConv`, rest_sbss) |
| btl_ai | the monsters' AI | 80097814-800987B8 | `Btl_CanPaySpell`, `Btl_PickMonsterSkill` (weighted by `skillRates`), `Btl_LoadMonsterAi`, `Btl_PartyOutlevels`, `Btl_TryMonsterSkill`, the ten handlers `Btl_Ai*` (`monsterAiFns`, by `btlMonster_t.ai`), `Btl_RunMonsterAi`, `Btl_TargetMonsterCmdSlot`, `Btl_TargetMonsterCmd` | .data 800CA530 (`monsterAiFns`); .bss 800DD430 (`aiSkillRates`, `aiRunRates`) |
| btl_auto | Auto Battle: the lists | 800987B8-80098F48 | `Btl_ListAutoArms`, `Btl_FindAutoArm`, `Btl_ListAutoFastDraws` (asm), `Btl_FindAutoFastDraw`, `Btl_ListAutoSpells`, `Btl_FindAutoSpell`, `Btl_GetRuneIndex`, `Btl_FindAutoItem` | .data 800CA558 (`autoArmOrder`), 800CA564 (`autoFastDrawOrder`), 800CA5A0 (`autoSpellOrder`), 800CA5E8 (no user) |
| btl_auto | Auto Battle: Forces, items and runes | 80098F48-800995D0 | `Btl_GetAutoForce`, `Btl_AutoUseItem`, the berries (`Btl_AutoHealBerry`, `...Defense`, `...Reserve`, `...ByPlan`), the healing runes' Guardians (`Btl_AutoLoveRune`, `Btl_AutoLifeRune`, `Btl_AutoHealRunes`) | - |
| btl_auto | Auto Battle: the turn | 800995D0-80099810 | `func_800995D0`, `func_800995D8` (empty), `Btl_AutoTurn`, `Btl_PickAutoCmd` (by party slot) | - |
| btl_auto_rudy | Rudy's Auto Battle | 80099810-8009A8E8 | `Btl_RudyAutoDefend`, `Btl_RudyAutoRecover`, one per plan (`Btl_RudyAllOut` .. `Btl_RudyReserve`), `Btl_RudyAutoTurn`, `Btl_RudyAutoCmd` | .data 800CA5F8 (`rudyDefendPcts`), 800CA604 (`rudyHealPcts`), 800CA624 (`rudyBalancedMasks`); .sdata 800D28C0 (`rudyHealOrder`) |
| btl_auto_jack | Jack's Auto Battle | 8009A8E8-8009BD6C | `Btl_JackAutoDefend`, `Btl_JackAutoRecover`, `Btl_CheckFastDrawTarget`, `Btl_JackAllOut`, `Btl_JackBalanced`, `Btl_JackDefense`, `Btl_JackSurvival`, `Btl_JackReserve`, `Btl_JackAutoTurn`, `Btl_JackAutoCmd` | .data 800CA628 (`jackDefendPcts`), 800CA634 (`jackHealPcts`), 800CA654 (`jackBalancedMasks`); .sdata 800D28C8 (`jackHealOrder`); rodata 8001EF68 (jump table) |

The switch jump tables are each unit's rodata (btl_memberwin 8001EE64-8001EF24, btl_forcewin
8001EF24-8001EF54, btl_auto_rudy 8001EF54-8001EF68, btl_auto_jack 8001EF68-8001EF94). The
three window units follow one pattern (handlers, then the rect list and
handler table in `.data`, then the dispatcher), as the field's windows do in
menu_main/menu_optionpage/menu_tools. btl_memberwin's item checks sit between two windows and read as part of
the item window's file. The old `858BC` held four themes: the Force window ends the menu windows, and the TMD
converter, the monsters' AI and the Auto Battle follow. Jack's plans ran on into `8ACEC` without a break in the
text, and Cecilia's (btl_auto_cecilia) follow in the same shape, so Rudy's, Jack's and Cecilia's plans could be
one file per character or one for the three; section 11 chose one per character. No byte evidence proves a
boundary between the themes.

**`fld_program`, `fld_player`: the party on the field (lane 120, 2026-12-22; one file, `1EEF4`, and the one
function of `1EE88` until lane 135 cut them anew).** The map programs main runs (`fld_program`); the party, the
player's frame with its chain of steps, the walk and the field's frame (`fld_player`). Banners:

| group | text | what | data |
|---|---|---|---|
| the map programs | 8002FAA8-8002FF34 | `Fld_ResetMapProgram`, `Fld_CallMapProgram` (script command, fld_layer's rectangles), `Fld_DoMapRequests` (`mapIface`'s requests: a sound, a knock-down, system flags, fld_leaderanim's step and push sounds), `Fld_RunMapProgram` (each progRecs record, from sys_main's frame) | - |
| the party, a new game, the map | 8002FF34-80030F18 | `Fld_IsDebugWalk`, `Fld_SetLeaderLayer`, `Fld_ViewDir`, `Sys_ResetSaver`, `Game_InitNewGame` (asm), `Game_FindInParty`, `Fld_SetLeader`, `Game_SetTool`, `Fld_SetMap` (`gameState.map`, `charMaps`); setting the player up, 80030A14: `Fld_Init`, `func_80030ED8` (no caller) | rodata `charStarts` (owner open); .sbss `leaderId`, `partySize`, `teleportPlace` |
| momentum | 80030F18-80031010 | the leader's speed per direction on ground with attribute 0x40000 and in the flying vehicle: `Fld_ClearMomentum` .. `Fld_AnyMomentum` | .bss `momentum` (owner open) |
| steps: script, turn, input | 80031010-8003203C | `Fld_StepLeaderScript` (`fldLeaderMove`), `Fld_FaceTarget`, `Fld_IsPlayerBusy`, `Fld_ShuffleDirPads`, `Fld_StepInput` (the pad, the vehicles, the lift), `Fld_StepTurn` | .data 800C7724 (`sectorDirs`); .sdata `vehicleBoarded`, `dirPadBits`; .sbss `turnFrame` |
| steps: the lift | 8003203C-80032964 | `Fld_IsLiftThrown`, `Fld_GrabActor`, `Fld_DropLift`, `Fld_StepLift` | .sdata `liftThrowDir`; .bss `liftShadow` |
| steps: the dash | 80032964-8003301C | `func_80032964` (empty), `Fld_StopDash`, `Fld_StepDash` | .sbss `dashMaxSpeed` |
| steps: knock-back, jump, bounce, fall, drop | 8003301C-80033E4C | `Fld_HurtParty`, `Fld_KnockBack`, `Fld_StepKnock`, `Fld_StartJump` .. `Fld_StepDrop` (Start/End/Step each; the script's `Fld_ScrAnimate` starts them for the party) | .sbss `dropTimer` |
| steps: mode, scale | 80033E4C-80034194 | `Fld_InitModeChar`, `Fld_SetMode`, `Fld_ClearMode`, `Fld_StepMode` (empty), `Fld_SetPartyScale`, `Fld_StepPartyScale` | - |
| steps: tints | 80034194-800345E4 | `Fld_ClearTint`, `Fld_SetTint`, `Fld_IsTintDone`, `Fld_StepTint` (also fld_actor's actors), the party's wrappers | - |
| steps: floors | 800345E4-80034898 | `Fld_StepDamageFloor`, `Fld_StepPushFloor` | .sdata `pushX`, `pushZ` |
| steps: spells, strips | 80034898-800356FC | `Fld_StopPlayerActs`; the spells Escape, Invisible and Curse (`spellFns`' handlers start them: `Fld_Start*`/`Fld_Step*`, `Fld_EndCurse`); `Fld_StartStrips`, `Fld_StepStrips` | .sbss `savedInvisibleTime`; .bss `stripSpeeds`, `stripOffsets` |
| the walk | 800356FC-800374A0 | `Fld_StepLeader`, `Fld_ScrollView`, `Fld_MoveLeader` (asm, register wall) | - |
| the player's frame | 800374A0-800387CC | `Fld_RunPlayer` (the chain), `Fld_PlayerFrame` (on the scratchpad stack) | .sbss `windowsOn`, `windowsDelay`, `toolRequest` |
| the field's frame | 800387CC-80038DF4 | `Fld_RunFrame` (`fldRunning`, the leader and its shadow `leaderShadow`), `Fld_Frame` | - |

The steps form the chain `Fld_RunPlayer` calls in this order, and each kind keeps its helpers
together (Start, End, Step; the Start functions are the script's `Fld_ScrAnimate` actions 0-8 and
the spell handlers of game_spell), so the unit reads as one file that grew in that order. Its `.sdata`
(800D25EC-800D2600) serves the input, the lift and the floors. `fld_program`'s `Fld_ResetMapProgram` is
called only by `Fld_CallMapProgram` and sys_main/sys_res, writes the lead block as the map program group
does, and is that file's first function. The cuts: section 11.

**`sys_meter` .. `btl_util`, `btl_anim`, `btl_draw`, `btl_camera`, `btl_shot`: the battle's frame, drawing and camera
(lane 121, 2026-12-22; three files, the old `55710`, `6491C` and `6824C`, until lane 137 split them by these groups).**
Banners in the `.c` files and their headers:

| unit | group | text | what | data |
|---|---|---|---|---|
| sys_meter | the debug meter and keys | 80066330-80066BBC | `Sys_InitMeter`, `Sys_HoldMeterPeak`, `Sys_DrawMeter` (main's frame meter), `Sys_ResetMeter`, `Sys_DebugKeys` (the debug view's turn); `func_80066BB4` (empty) | .data 800C8B2C (`meterBars`); .sdata `viewTurnSteps`; commons `meterHolds`, `meterPeaks`, `meterPrims`, `meterTextPrims` |
| sys_meter | the player's mode characters | 80066BBC-80066DC8 | `Fld_DrawModeChars` | common `modeCharPrims` |
| btl_main | the model block drawers | 80066DC8-8006760C | handwritten GTE, ORIGINAL-ASM, named by the primitive they build: `Btl_DrawBlockGT3`, `Btl_DrawBlockGT3Lit`, `func_80067074` (POLY_FT3, no caller), `Btl_DrawFieldBlock`, `Btl_DrawShadowBlock`, `Btl_DrawBlockG3`, `Btl_CastShadow` | - |
| btl_main | the battle's files | 8006760C-80067698 | `Btl_GetFile` (kinds 1-6: field, party, the encounter's two parts, effect overlay, Guardian) | .sdata `fieldFiles` .. `guardianFiles` |
| btl_main | start-up | 80067698-800678BC | `Btl_Init`; `Btl_InitLayerPrims`, `Btl_InitLayer` (unreachable, decision I) | - |
| btl_main | setting up a battle | 800678BC-80068C64 | `Btl_ResetScreen`, `Btl_InitCtx`, `Btl_InitField`, `Btl_StartFieldClutAnim`, `Btl_StopFieldClutAnim`, `Btl_InitAnimObjs`, `Btl_ResetCamera`, `Btl_InitLight`, `Btl_ClearEffects`, `Btl_BuildPartyList`, `Btl_InitParty`, `Btl_InitGroups`, `Btl_LoadCameraHome`, `Btl_ResetRecords`, `Btl_Reset` (`eventEncounters`), `Btl_CountRounds` (`gameState.rounds`/`escapes`/`battles`); `func_80068394` (empty) | .data 800C8B7C-800C8D34 (`btlCentreInit`, `btlShadowInit`, `btlColorMatrixInit`, `fieldDefs`, `eventEncounters`); .sdata `btlTmdColorInit`..`btlColorG3Init`, `btlTurnInit`, `btlLightColor`; .sbss `fieldClutAnim` |
| btl_main | entering, running and leaving a battle | 80068C64-8006933C | `Btl_Start`, `Btl_Enter`, `Btl_RestoreFieldQuads`, `Btl_Leave`, `Btl_Frame`, `Btl_Draw`, `Btl_ListEffects` | - |
| btl_main | reading the files | 8006933C-8006A590 | `Btl_StepRead`, `Btl_LoadFile` (`btlLoadState`), `Btl_LoadImages` | .data 800C8D34-800C8E04 (`effectFileNames`, `guardianFileNames`, the six image areas); .sbss `readState`, `imageStep`; .bss `imageAreas` |
| btl_main | the message and status boxes | 8006A590-8006AAB4 | `Btl_AddBoxes`, `Btl_OpenBoxes`, `Btl_CloseBoxes`, `Btl_DrawBoxes` (`btlBox_t`, `BOXF_*`) | commons `btlMsgBox`, `btlStatusBox` |
| btl_main | the numbers | 8006AAB4-8006BCCC | `Btl_SetNumSprite`, `Btl_StackNums`, `Btl_DrawNums` | .sbss `partyNumCount`, `otherNumCount`, `partyNums`, `otherNums`; .bss `numCounts`, `numOffsets` |
| btl_main | the debug camera | 8006BCCC-8006C04C | `Btl_PadCamera`, `Btl_PrintCamera` | - |
| btl_util | chances, moves and helpers | 8006C04C-8006C638 | `Btl_Chance`, `Btl_PickWeighted`, `Btl_Vary`, `Btl_StepMove`, `Btl_EaseMove`, `Btl_RunMove`, `Btl_SwapShorts`, `Btl_LowestBit`, `Btl_MulMovePos`, `Btl_DivMovePos`; `func_8006C04C` (empty) | - |
| btl_anim | the battle states | 8007553C-80075704 | `Btl_RunState` | .data 800C8FD0 (`btlStateHandlers`: btl_state's states, open point 12 in AGENTS.md) |
| btl_anim | the models' animation scripts | 80075704-800761D4 | `Btl_AnimateObj`, `Btl_PosePartAt` (command 10), `Btl_PosePart` (command 1), `Btl_ComposePart`; `func_80076104` (empty, command 9) | .data `poseCmdSizes`, `poseAtCmdSizes`; rodata 8001E858 (a jump table) |
| btl_anim | the animated sprites | 800761D4-80076908 | `Btl_StepQuadAnim` (asm), `Btl_DrawQuadAnim` | - |
| btl_draw | the meshes | 80076908-80077180 | `Btl_DrawMesh`, `Btl_DrawShadow`, `Btl_MarkGroundFaces` (asm), `Btl_DrawFieldMesh`; `Btl_AddLayer` (unreachable, decision I) | .data `fieldInBack` (to 800C9174) |
| btl_draw | the TMD models and the lines | 80077180-8007790C | `Btl_DrawTmd` (asm), `Btl_DrawLines` | - |
| btl_draw | the camera, the frame's animation, the draw passes | 8007790C-800789BC | `Btl_SetCamera`, `Btl_AnimateObjs`, `Btl_DrawObjs`, `Btl_DrawField`, `Btl_DrawAnimObjs`, `Btl_DrawModels` | - |
| btl_draw | the models and the line sets | 800789BC-80078E6C | `Btl_OpenModel`, `Btl_SetModel`, `Btl_SetModelFlags`, `Btl_DrawLineSets`, `Btl_FreeLineSets`, `Btl_NewLineSet` | common `btlLinesUsed` |
| btl_camera | the rings of lines | 80078E6C-80079324 | `Btl_ForceRings` (Jack's Force, btl_party), `Btl_StepLineRing` (an effect step of cdef00-03) | .sbss 800D2A80 (`ringFrame`, `ringInner`, `ringOuter`; `btl_camera_tail`) |
| btl_camera | placing the camera | 80079324-80079FA8 | `Btl_StopCamera`, `Btl_PlaceCamera` (asm), `Btl_CamSummon`, `Btl_CamFixedOnUnit`, `Btl_CamFixedShot` (kind 17), `Btl_CamEyeToward`/`By`, `Btl_CamFollowUnit`, `Btl_CamCloseIn`, `Btl_CamLookAt`, `Btl_CamOrbit`; `func_800799D0` (no caller) | .data 800C9174-800C9324 (`summonEyes`, `summonAt`, `camFixedEye`, `camFixedPlaces`); common `camPresets` |
| btl_camera | moving the light | 80079FA8-8007A1A0 | `Btl_PlaceLight`, `Btl_StopLight`, `Btl_ReturnLight`, `Btl_OrbitLight`, `Btl_MoveLight` | - |
| btl_camera | the handlers of the eye, the point looked at, the light | 8007A1A0-8007B000 | `Btl_CamEye*` and `Btl_RunCamEye` (`CAMH_*`), `Btl_CamAt*` and `Btl_RunCamAt`, `Btl_Light*` and `Btl_RunLight` (`LIGHTH_*`) | .data `camEyeHandlers`, `camAtHandlers`, `lightHandlers` |
| btl_camera | the shake | 8007B000-8007B138 | `Btl_ShakeCamera` | - |
| btl_shot | the shots and their follow-ups | 8007B138-8007C8B0 | one starter per kind of `camShotKind` (`Btl_ShotOverMove` 0, `Btl_ShotBesideUnit` 1, `Btl_ShotAboveUnit` 2, `Btl_ShotOverview` 3, `Btl_ShotSpiral` 4, `Btl_ShotCircle` 5, `Btl_ShotUnitAndTarget` 7, `Btl_ShotBesideUnitWide` 9, `Btl_ShotDropDown` 10, `Btl_ShotCircleHigh` 11, `Btl_StepShotTurns` 12), the drivers `Btl_ShotNearUnit`, `Btl_CamLookAtUnit`, the follow-ups `Btl_Shot*Next` (`Btl_ShotTurnDue`), `Btl_CamToCmdTarget` | .data `unitShotTurns`, `unitShotFollowTurns`, `targetShotTurns`; common `camShotStep` |
| btl_shot | shots on a place | 8007C8B0-8007CF18 | `Btl_CamDropToPos`, `Btl_CamHighCentre`, `Btl_CamWideCentre`, `Btl_CamDropToPosSide` | - |
| btl_shot | picking a shot | 8007CF18-8007D60C | `Btl_PickCamShot` (by `camShotChances`), `Btl_PickUnitShot`, `Btl_PickAttackShot`, `Btl_PickFastDrawShot`, `Btl_ShotCmdTarget`/`Side`, `Btl_StartShotTurns`, `Btl_ShotTurnsDone`, `Btl_PickMagicShot`, `Btl_SupportSpellShot`, `Btl_AttackSpellShot` (btl_spellcmd's spell drivers) | .data `camShotChances`; common `camShotKind` |

The old `55710` held three themes. Its head (the debug meter and keys, the mode characters) is main's and
the field's, not the battle's; section 3 allows a unit's start anywhere from 80066330 to
8006760C. The seven block drawers behind it are assembly: if they were a separate assembler
object (the usual PsyQ way), there is a cut at 8006760C too; top-level `asm` in a C file would keep them
inside, so the bytes do not decide it, and they stay at the start of btl_main. The small helpers at its end
(8006C04C-, `btl_util`) fall in the feasible start of btl_model (8006C04C..8006C638) and are used all over the
battle, so they could also open that file. btl_anim and btl_draw follow the `.data` in the order of their text:
the state handlers and the script's sizes, then the fields. btl_camera is the camera and the light, with the
two rings of lines first; btl_shot has the shots, with all of the rodata.

**The boundary `btl_draw | btl_camera` (no boundary moved).** The rings of lines that open btl_camera draw
through btl_draw's line sets (`Btl_NewLineSet`, `Btl_FreeLineSets`, `btlLines`), and btl_camera's `.sbss`
statics are theirs; the camera group starts at 80079324 with `Btl_StopCamera`, and btl_camera's `.data`
starts with the camera's (`summonEyes`). So the rings end btl_draw's line-set group or begin btl_camera's
file: rodata (8001E880, J→D) and data give no cut between 80078E6C and 80079324, and the bytes
fit both.

**`sys_res` .. `gfx_fade`, `fld_effect`, `fld_ground`: the field's frame around the layers, and the field effects (lane
122, 2026-12-22; two files, `13CAC` and `2D704`, until lane 135 split them by these groups).** Banners in the `.c` files
and their headers:

| unit | group | text | what | data |
|---|---|---|---|---|
| sys_res | resuming the field, another program, the resources | 800248CC-80025504 | `Fld_ReloadMap`, `Sys_LoadUtBin` (UT0/1/2.BIN), `Fld_Resume` (after a menu or a battle), `Sys_SeekStream` (no caller), `Sys_ExecOpening` (asm; runs OPENING.EXE for good), `Menu_EnterOverlayScreen` (loads UT0.OVR), `Sys_GetResource`, `Sys_GetDevBuffer` | .sdata 800D25AC-800D25E0 (the directory "UT0", the fixed buffers); commons `lastResource`, `mapImagesEnd`, `lastMapResource`, `lastMapResourceEntry`, `partySize` |
| sys_pad | the controllers and the mouse | 80025504-80026674 | `Sys_InitPads`, `Sys_StopPads`, `Sys_InitMouse`, `Sys_ReleasedButtons`, `Sys_PressedButtons` (with repeat), `Sys_PadHook` (an empty hook), `Sys_ReadPads` (the action bits), `Sys_GetPadActions`, `Sys_GetPadActionsCopy`, `Gfx_AddMouseCursor` | .data 800C7654-800C7714 (`padActionMasks`, `repeatActions`, `repeatCounts`); .sdata `resetHeld`; commons `padActions`, `padActionsCopy`; .bss `mouseCursor` |
| fld_layer | the view | 80026674-80026838 | `Gfx_ResetView` .. `Gfx_IsViewMoved` | - |
| fld_layer | the layers: colours, rectangles, set-up | 80026838-80027B58 | `Fld_ShowLayers`, `Fld_SetBgColour`, `Fld_ResetWindows`, `Fld_RedrawLayers`, `Fld_FindRect`, `Fld_EnterRect`, `Fld_SetupLayer`, `Fld_PlaceLayer`, `Fld_InitLayerPrims`, `Fld_LoadLayers`, `Fld_InitLayers`, `Fld_SetLayerBorder` | commons `scrollBounds`, `currentRect`, `fldLayerCount`, `bgR`/`bgG`/`bgB` |
| fld_layer | drawing the layer tiles | 80027B58-8002A0EC | `Fld_DrawLayer` (asm), `Fld_DrawLayerGlow`, `Fld_DrawWorldLayer` | - |
| fld_layer | the layer grid, the windows, the layers' frame | 8002A0EC-8002B368 | `Fld_ProjectLayer`, `Fld_RedrawWindows`, `Fld_PlaceWindowGrid`, `Fld_PlaceWindows`, `Fld_UpdateLayers`, `Fld_AddWindow`, `Fld_AddLayers` | commons `scrollBounds`, `fldLayerCount`, `layerTileSize`; `fldWindows` (owner open) |
| fld_layer | the view's motion | 8002B368-8002B510 | `Fld_StepViewMotion` (asm) | - |
| fld_anim | the quad lists and the animations | 8002B510-8002DAC4 | `Fld_InitQuadLists`, `Fld_ResetLayerCounts`, `Fld_ResetAnim`, `Fld_InitAnim`, `Fld_ClearQuadLists`, `Fld_PlaceQuad`, `Fld_PlaceLine`, `Fld_QueueItemIcon`, `Fld_RunAnim`, `Fld_AddQuadLists` | .data 800C7714 (`iconCorners`); .sbss 800D29C8 (`ropePending`, `ropeDepth`); common `grappleRope`; `quadLists`, `ropeLines`, `quadAreas` (owners open) |
| gfx_fade | the fades | 8002DAC4-8002E8C0 | `Gfx_InitFade`, `Gfx_StartFade`, `Gfx_SetFade`, `Gfx_IsFading`, `Gfx_RunFades` (also the colour fade `mapTint` and `viewClip`) | common `currentRect`; `screenFade` (owner open) |
| gfx_fade | the draw areas | 8002E8C0-8002EC48 | `Gfx_ClipToScreen`, `Gfx_AddDrawArea`, `Gfx_AddScreenArea` | - |
| gfx_fade | the place name | 8002EC48-8002EF2C | `Fld_DrawPlaceName` (`placeNames`, under the player) | common `placeNameRise`; `placeNameW`, `placeNameSprts`, `placeNameModes` |
| fld_effect | the effect records | 8003E324-8003E3BC | `Fld_ClearEffects`, `Fld_GetEffect` | - |
| fld_effect | the handlers by kind | 8003E3BC-800426A0 | a start and an update handler per kind of `effectKinds` (`FLDFX_*`), `Fld_Start*`/`Fld_Effect*`: an animation (1, 20), scattered (2, 6..11), the Bombs (3), the pieces (4; the P-Glove's 13, 21), the footprints (5; `Fld_SetFootprints`, `Fld_GetFootprints`), circling the leader (12), `Fld_PlaceAnim`, the Guitar (14), the Skates (15), the Hanpan (16), the Grapple (17), the Tear Drop (18), the Radar (19) | .data 800C7DE4-800C7F54 (`footprintAnims`/`Flips`/`DX`/`DZ`, `hanpanAnims`/`Flips`, `grappleAnims`/`Flips`, `effectKinds`); commons `footprintTime`, `footprintSide`, `bombCount`, `footprintCount`, `grappleReachX`, `grappleReachZ` |
| fld_effect | spawning and running the effects | 800426A0-800428E0 | `Fld_SpawnEffect`, `Fld_RunEffects`, `Fld_CountEffects`, `Fld_FreeEffects` | .sdata `effectFrames`; common `effectsMade`; `fldEffects` (owner open) |
| fld_effect | breaking an actor | 800428E0-80042D68 | `Fld_BreakActor` (a thrown actor lands; the script's command) | .data `shardDX`, `shardDY` |
| fld_ground | the ground: quarter tiles and tiles | 80042D68-80043E34 | `Fld_GetQuarterAttr`, `Fld_ReadTileAhead`, `Fld_GetActorTileWord`, `Fld_GetActorTile`, `Fld_LoadQuarterAttrs` | .data `vehicleAttrs`; .bss `quarterAttrs` |
| fld_ground | slopes, steps and the actors in the way | 80043E34-80044B08 | `Fld_FindSlope` (asm), `Fld_BlockStep`, `Fld_LeaderHitsActor` | - |

These six files hold the field's frame around the layers: everything the field's frame (fld_player's `Fld_Frame`,
sys_main's main loop) calls to set up, draw and finish a frame, with the controllers and the resources
in front. The head, `sys_res`, sits where section 3 allows the unit to start anywhere from 800248B8 to 80025208:
`Fld_Resume` calls fld_load's map reads, so its first functions could close fld_load's file instead. The effect kinds of fld_effect follow `effectKinds`' order (1-5, 12, 14-19;
the handlers of 13 and 21 follow the pieces of 4, which they share), with `Fld_PlaceAnim` between
12 and 14, so the handlers read as one file written kind by kind. The ground group (the quarter
tiles, the tile ahead, slopes and steps) is used by fld_player's steps and the actors, and is a
file of its own since lane 135 (`fld_ground`); no rodata, data or `$gp` evidence cuts it from the effects.

**`menu_main`, `menu_party`, `menu_item`, `menu_skill`, `menu_equip`, `menu_status`, `menu_tools`, `fld_encounter`: the
main menu's windows and the random encounters (lane 123, 2026-12-22; `menu_item` and `menu_skill` were one file until
lane 140).** Banners in the `.c` files and their headers. A window is an open, a close, an update and a draw handler, a list of panel
rectangles, a table of six handlers and a dispatcher; `mainMenuWindows` gives the numbers (`MAINWIN_*`):

| unit | group | text | what | data |
|---|---|---|---|---|
| menu_main | panels and the cursor | 80057ED0-800584F8 | `Menu_DrawPanels`, `Menu_PlacePanels`, `Menu_MoveCursor` (asm; `CURSOR_*`), `Menu_NextIndex`, `Menu_PrevIndex` | common `cursorSounds` (`CURSND_*`) |
| menu_main | the default window handlers | 800584F8-800585CC | `Menu_WinSetup`, `Menu_WinDrawPanels` | - |
| menu_main | the main menu | 800585CC-8005992C | `Menu_ClearState`, `Menu_InitMainMenu`, `Menu_UseItem`, `Menu_CastSpell`, `Menu_IsPlayerFree`, `Menu_RunMainMenu` | .data `mainMenuWindows`; commons `mainMenuRing`, `menuSound` |
| menu_party | the party menu | 8005992C-8005A164 | `Menu_ListPartyChars`, `Menu_RunPartyMenu` (the leader, and each character's tools) | .data 800C892C (`partyMenuOffsets`); commons `partyMenuChars`, `partyMenuRing`/`partyMenuRequest` |
| menu_party | the party window (0) | 8005A164-8005AFAC | `Menu_PartyWin*`, `Menu_PartyWindow` | .data `partyWinRects`, `partyWinHandlers`; .bss `partyWinPanels` |
| menu_item | the Item window (1) | 8005AFAC-8005BBC8 | `Menu_CanUseItemHere`, `Menu_GetItemBright`, `Menu_ItemWin*`, `Menu_ItemWindow` | .data `itemWinHandlers`; common `itemWinEntries` |
| menu_item | the item menu (2): "Use/Trade", "Arrange" | 8005BBC8-8005BF74 | `Menu_ItemMenuWin*`, `Menu_ItemMenuWindow` | .data `itemMenuWinHandlers` |
| menu_skill | the Skill window (3) | 8005BF74-8005D5F8 | `Menu_CanCastSpellHere`, `func_8005C054` (empty), `Menu_GetSkillWinChar`, `Menu_GetSkillBright`, `Menu_SkillWin*` (`Menu_SkillWinUpdate` asm), `Menu_SkillWindow` | .data `skillWinRects`, `skillWinHandlers`; .bss `skillWinPanels`; commons `skillWinEntries`, `skillHelpShown` |
| menu_equip | the Equip window (4) | 8005D5F8-8005DE0C | `Menu_EquipWin*`, `Menu_GetMemberBright`, `Menu_EquipWindow` | .data `equipWinRects`, `equipWinHandlers`; .bss `equipWinPanels` |
| menu_equip | the equipment list (5) | 8005DE0C-8005EE40 | `Menu_EquipListWin*`, `Menu_EquipListWindow` | .data `equipListWinRects`, `equipListWinHandlers`; .bss `equipListWinPanels` |
| menu_status | the Status window (7) | 8005EE40-8005FA78 | `Menu_StatusWin*`, `Menu_StatusWindow` | .data `statusWinRects`, `statusSprtX` .. `statusSprtV`, `statusWinHandlers`; .bss `statusWinPanels`; common `levelCap` |
| menu_status | the Auto Battle window (6) | 8005FA78-800600BC | `Menu_AutoBattleWin*`, `Menu_AutoBattleWindow` | .data `autoBattleWinHandlers` |
| menu_status | the Options window (8) | 800600BC-80060588 | `Menu_OptionsWin*`, `Menu_OptionsWindow` (`OPTION_*`) | .data `optionsWinHandlers`; common `optionCount` |
| menu_tools | the Tools windows (9-11) | 8006210C-80062804 | `Menu_ToolsWin*`, `Menu_ToolsWindow` (`toolNames`, `toolHelp`) | .data `toolsWinHandlers` |
| fld_encounter | the encounter | 800652D4-80065310, 800653D0-80065B20 | `Fld_ResetEncounter`, `Fld_IsEncounterPending`, `Fld_RunEncounter`, `Fld_RefreshEncounters`, `Fld_FindEncounters`, `Fld_SetEncounter`, `Fld_GetEncounterKind`, `Fld_StepEncounters` | rest_bss `fldEncounter`; commons `encountersOn`, `worldRegion`; the map's `fldMap.encounterTables`, `regions` |
| fld_encounter | the wipe from the field to a battle | 80065310-800653D0, 80065B20-80066330 | `Btl_StartWipe`, `Btl_DrawWipe` | .sbss 800D29E0-800D2A24 (`wipeMode`, the `wipe*` statics; `fld_encounter_tail`); .bss `wipeMatrix` |

The windows follow each other in `mainMenuWindows` order except that Status (7) comes before Auto
Battle (6); menu_optionpage's option pages (12) lie between menu_status and menu_tools. Each window
is self-contained, which fits one file per window (AGENTS.md), but only the string copies cut them.
`Menu_GetSkillWinChar` is shared by the main menu's and the battle's Skill window,
`Menu_GetMemberBright` by Equip and Auto Battle. The two themes of fld_encounter are
interleaved (`Btl_StartWipe` sits between the encounter's first two functions), so it is one file.

**`btl_enemycmd`, `btl_itemcmd`: the commands of the monsters' skills and of the healing items (lane 126, 2026-12-22;
one file, `7D52C`, until lane 138).**

| unit | group | text | what | data |
|---|---|---|---|---|
| btl_enemycmd | the monsters' skills | 8008E14C-8008EF38 | `Btl_RunEnemySkill` (the driver: by how the monster moves), its commands `Btl_EnemySkillCmdByKind` and `Btl_EnemySkillCmdNoEffect`, `Btl_RunEnemySkillCmd` (btl_monster's `Btl_MonsterRunSkill` calls it); `func_8008E1CC` has no caller | .data `enemySkillKinds` (33 kinds: the first byte of an `enemySkillNames` entry), `enemySkillCmds` (by enemy skill id, sharing `spellCmds`' handlers) |
| btl_itemcmd | the items' commands | 8008EF38-8008F9EC | `Btl_ItemCmdHealBerry` .. `Btl_ItemCmdFullRevive`, `Btl_ItemCmdCure`, `Btl_ItemCmdNectar`, `Btl_ItemCmdSheriffWhop` (run by `Btl_RunItemCmd`) | `itemCmds` (below) |

All the data of the old `7D52C` belongs to the first group; the second is one run with the first five functions of the
old `7EDCC` (see below), which is why both are `btl_itemcmd` now.

**`btl_itemcmd`, `btl_stateeffect`, `btl_menu`, `btl_monsterwin`: the battle menu and what stood before it (lane 124,
2026-12-22; one file, `7EDCC`, until lane 138; `btl_monsterwin` since lane 140).** Banners in the `.c` files:

| unit | group | text | what | data |
|---|---|---|---|---|
| btl_itemcmd | the items' and the Guardians' commands | 8008F9EC-8008FE78 | `Btl_ItemCmdBulletClip`, `Btl_ItemCmdGellaCoin`, `Btl_ItemCmdLuckyCard`, `Btl_ItemCmdNullify`, `Btl_ItemCmdNone`; `Btl_RunItemCmd`, `Btl_RunGuardianCmd` (btl_party's handlers call them) | .data 800C9FCC-800CA2F4 (`itemCmds`, by `itemNames` id; `guardianCmds`, by rune) |
| btl_stateeffect | the effects of a unit's states | 8008FE78-80090540 | `Btl_ShowStateEffect`, `Btl_EndStateEffect`, `Btl_UpdateStateEffects`, `Btl_RunStateEffects` (each frame, btl_main's `Btl_Draw`) | - |
| btl_menu | the skill's sound | 80090540-80090584 | `Btl_CueSkillSound` (the XA sound, held until the command starts) | common `battleMenuRing` (its sound) |
| btl_menu | the battle menu's rings | 80090584-80090A9C | `Btl_GetWindowX`, `Btl_ShowMenuIcon`, `Btl_ShowMenuRing`, `Btl_CloseMenu` (`MENUCLOSE_*`), `Btl_MoveRingCursor` | .data `battleMenuIcons`; .sbss `ringCol`, `ringRow`; .bss `battleMenuSpritePrims` |
| btl_menu | the battle menu | 80090A9C-80092928 | `Btl_InitMenu`, `Btl_RunMenu` | .data `battleMenuWindowDescs`; .bss `savedParty`; `battleMenuSprites`, `battleMenuWindows` (owners open); common `doubleAttackStep` |
| btl_monsterwin | the monsters' window (8) | 80092928-80093404 | `Btl_MonsterWin*`, `Btl_MonsterWindow` | .data `btlMonsterWinHandlers`; .sbss `monsterWinCount`, `monsterWinRows`, `monsterWinGroups`, `monsterWinSlots`; common `pickingTarget` |

The old `7EDCC` opened with the end of `7D52C`'s theme: `itemCmds` was in its `.data` but lists the nine item handlers of
the other (8008EF38-8008F9EC) ahead of its own five, while `armCmds`, `fastDrawCmds` and `spellCmds` lie with their
handlers. Section 3 lets the boundary lie anywhere from 8008EE10, so the items' handlers can all stand with their table
(`btl_itemcmd`); `btl_menu`'s `.sbss` starts with the ring's cursor.

**`menu_shop`: the shops' menu screens (lane 124, 2026-12-22; no boundary moved).** menu_screen's screen stack
opens, runs, draws and closes them (`MSCREEN_*`); the texts are the map programs' (the strings of
CDSTG.BIN, which the scripts put in `scriptBlock.texts`), so the text constants quote them. Banners in
the `.c` file, and by screen in its header:

| unit | group | text | what | data |
|---|---|---|---|---|
| menu_shop | the shops' panels | 800A8890-800A8950 | `Menu_AddShopPanels` | .sdata the `shop*Rect`s; .sbss `shopMode`, `shopCount`, `shopChoice`, ...; .bss `shopListWin`, `shop*Panel`: shared by all the screens |
| menu_shop | buying (`MSCREEN_SHOP_BUY`) | 800A8950-800AAB04 | `Menu_CalcBuyStats`, `Menu_DrawShopBuy`, `Menu_ShowShopText`, `Menu_OpenBuy*`, `Menu_ShopBuyInput` | .data `wornMarkFrames`; .sbss `buyFits`; .bss `buyStats` |
| menu_shop | selling (`MSCREEN_SHOP_SELL`) | 800AAB04-800AB91C | `Menu_*ShopSell*` | - |
| menu_shop | the ARMs' stats | 800AB91C-800ABA94 | `Game_GetArmAttack`, `Game_GetArmHit`, `Game_GetArmBullets`, `Game_UpdateArmBullets` | - |
| menu_shop | the ARM upgrade (`MSCREEN_ARM_UPGRADE`) | 800ABA94-800AC994 | `Menu_*ArmUpgrade*` | - |
| menu_shop | the Magic Guild (`MSCREEN_MAGIC_GUILD`) | 800AC994-800AE594 | `Game_KnowsSpell`, `Menu_*BindSpell*`, `Menu_*SpellList*`, `Menu_*MagicGuild*` | .sbss `crestOne`, `crestTwo`, `magicType`, `bindChoice`, `magicGuild`; table `bindSpells` |
| menu_shop | the ammunition (`MSCREEN_RELOAD`) | 800AE594-800AEC78 | `Menu_*Reload*`; `Menu_AddScreenPanel` | .sdata `reloadTextRect` |

The screens share the panels and the state, so this looks like one file. Only its last function,
`Menu_AddScreenPanel`, may open menu_controller: it adds `screenPanel` with menu_controller's `.sdata` placement
(`screenPanelRect`), and menu_controller draws in it.

**`menu_optionpage`: the option pages (lane 124, 2026-12-22; no boundary moved).** The window
`MAINWIN_OPTION_PAGE` of the main menu, opened by menu_status's options list and, for `OPTION_TELEPORT`, by
menu_skill's spell list. Two banners in the `.c` file and its header:

| unit | group | text | what | data |
|---|---|---|---|---|
| menu_optionpage | the list of maps | 80060588-8006062C | `Menu_GetMapLetter`, `Menu_GetMapNumber` (the kinds of `placeNames`' maps: worlds, towns, dungeons, ..; the debug page `OPTION_MAP`) | .data `mapLetters` |
| menu_optionpage | the option pages | 8006062C-8006210C | `Menu_OptionPage*` | .data `optionPageWinHandlers`; .sdata `optionPageCount`, `optionPageRows`, `optionPageCols`, `screenEntry`; tables `teleportPlaces`, `hiddenMaps` |

**`game_save`, `menu_name`: the save data and the name entry (lane 124, 2026-12-22; one file, `966F8`, until lane
140).** A banner in each `.c` file and its header:

| unit | group | text | what | data |
|---|---|---|---|---|
| game_save | the save data | 800A7318-800A792C | `Gfx_LoadImage`, `Gfx_StoreImage` (UT0.OVR's callers have no prototype), `Game_RestoreSave`, `Game_GetSavedMap` | commons `saveBlock`, `workBuffer`: the block UT0.OVR's `Card_Save` lays out as `saveData_t` |
| menu_name | the name entry (`MSCREEN_NAME`) | 800A792C-800A8890 | `Menu_AddNamePanels`, `Menu_*NameEntry*` | .data `nameButton*`; .sdata `name*Rect`; .sbss `nameKind`, `nameId`, `nameCursor`, ..; .bss `name*Panel`, `nameText`; tables `nameLetters`, `runnerNames` |

The two themes share nothing but the names they store, and all the old unit's own data is the name entry's. The EU
release starts a new object at the name entry (section 11), so lane 140 cut there. Whether the save functions are a
file of their own or the end of menu_screen stays open.

**`menu_controller`, `menu_map`: the button configuration and the Magic Map (lane 124, 2026-12-22; one file,
`9E058`, until lane 140).**

| unit | group | text | what | data |
|---|---|---|---|---|
| menu_controller | the button configuration (`MSCREEN_CONTROLLER`) | 800AEC78-800AF580 | `Menu_*Controller*`, `Menu_GetButtonNumber`; "Controller Config.", opened by the option "Controller" (menu_main) | .data `controllerActions`, `controllerDefaults`, `buttonGlyphs`, `controllerCursorRects`; .sdata `screenPanelRect`; .sbss `controllerCol`, `controllerRow`; .bss `controllerButtons`; table `controllerTexts` |
| menu_map | the Magic Map's drawing (`MSCREEN_MAGIC_MAP`) | 800AF580-800AF89C | `Menu_DrawMagicMap` | common `mapDots`; table `teleportPlaces` |

`Menu_DrawMagicMap` belongs with the map's other functions, the first three of the old `9EC7C` (its opening, which
sets up `mapDots`, its closing and its input, 800AF89C-800AF9F4), and uses none of menu_controller's own
data: the four are `menu_map` since lane 140, and 800AF580 is one of the four positions of section 3.
`Menu_AddScreenPanel`, menu_shop's last function, may open this unit (see menu_shop).

**`menu_map`, `menu_saver`, `menu_runners`: three menu screens (lane 126, 2026-12-22; one file, `9EC7C`, until lane
140).** The last three of menu_screen's screen stack:

| unit | group | text | what | data |
|---|---|---|---|---|
| menu_map | the Magic Map (`MSCREEN_MAGIC_MAP`) | 800AF89C-800AF9F4 | `Menu_OpenMagicMap`, `Menu_CloseMagicMap`, `Menu_MagicMapInput` (`Menu_DrawMagicMap`, above, draws it) | common `mapDots` |
| menu_saver | the screen saver (`MSCREEN_SAVER`; `main()` enters it at `saverDelay`, the option "Screen Svr") | 800AF9F4-800B02A0 | `Menu_*Saver`, `Menu_PlaceSaverIcon`: 48 item icons flying about | common `saverWork` (`saverWork_t`, in `workBuffer`) |
| menu_runners | "Best 5 Runners!!" (`MSCREEN_BEST_RUNNERS`; the times cdstg005 ranks) | 800B02A0-800B065C | `Menu_*BestRunners*` | .sbss `bestRunners` (`bestRunners_t`, in `workBuffer`); tables `runnersTitle`, `runnerNames` |

The three share nothing but `screenPanel` (the first and the last) and game_save's `workBuffer` (the last
two); the only `.sbss` of its own is the last screen's.

**`fld_leaderanim`, `fld_actor`, `fld_actorstate`: the actors of a map (lane 125, 2026-12-22; one file, `281D4`,
until lane 135 split it).** Eight banners in the `.c` files and their headers. An actor (`fldActors`, `actorCount` of them) has a definition by kind
(`actorDef_t`, with its flags `ACTF_*`), a body (`fldBody_t`, `BODYF_*`) that it shares with the
characters' places, and a state (`ACTS_*`, the handlers of `actorStateFns`; from 64 on the map
program's):

| unit | group | text | what | data |
|---|---|---|---|---|
| fld_leaderanim | the party leader's animation | 80038DF4-80039C84 | `Fld_PickLeaderAnim` | .data the pairs `standAnims`/`standFlags` .. `vehicle2Anims`/`vehicle2Flags`, `toolAnims`, `leaderAnimRes`; .sdata `leaderIdleTime`, `stepSound`, `footprintStepSound`, `stepCount`; commons `leaderClutShown`, `leaderCellShown` |
| fld_actor | an actor's step and facing, touching another | 80039C84-8003A290 | `Fld_MoveActor`, `Fld_FaceActor`, `Fld_FindHitActor`, `Fld_FindBreakable` | .data `faceAnims4` .. `faceFlips2` |
| fld_actor | setting the actors up, the vehicles, finding them | 8003A290-8003AEB4 | `Fld_SetupActor`, `Fld_PlaceActors`, `Fld_PlaceVehicle`, `Fld_FindActor`, .. | tables `vehicleDefs`, `vehicleKinds`; .bss `fldActors` |
| fld_actor | the actors of a placed area | 8003AEB4-8003B270 | `Fld_MoveActorsToArea`, `Fld_MarkActor*`, `Fld_MoveActorsBack` (fld_script's areas) | `leavingArea` (fld_script's) |
| fld_actor | the script's actors | 8003B270-8003B964 | animation, showing, placing, moves, tint, scale: what fld_script's `Fld_Scr*` commands call | - |
| fld_actorstate | starting a bounce or a fall | 8003B964-8003BB38 | `Fld_StartActorBounce` (a thrown actor, or the item out of a broken one), `Fld_StartActorFall` | .bss `actorShadow` |
| fld_actorstate | the actor states | 8003BB38-8003D060 | `Fld_Actor*`, `Fld_Direction8`, `Fld_PushActor`, `Fld_ResetActors` | .data `actorStateFns`; .bss `moveTarget` |
| fld_actorstate | the actors each frame | 8003D060-8003E324 | `Fld_UpdateActors`, `Fld_DrawActors` and their scratchpad wrappers | .bss `actorView` |

`Fld_PickLeaderAnim` works on the player record, as fld_player's `Fld_PlayerFrame` and `Fld_RunFrame` do, and
is the only user of the first 0x634 bytes of the `.data` and of all the `.sdata` it reaches through
`$gp`; it is a file of its own now (`fld_leaderanim`). The `.sdata` block starts 4-aligned after fld_player's,
so the boundary before it stays. `actorCount`, a common, is reached through `$gp` from both `fld_actor` (13 functions)
and `fld_actorstate` (3), which proves nothing either way: both files define it tentatively.

**`fld_load`: the files of the field (lane 125, 2026-12-22; no boundary moved).** Three banners in the `.c`
(R33). `func_800248B8` has empty stand-ins in boot and opening, which carry the new name too.

| unit | group | text | what | data |
|---|---|---|---|---|
| fld_load | the common files | 80023754-80024024 | `Sys_LoadSyBin` (SY0/SY1.BIN: the windows' images and sounds), `Sys_LoadSyImages`, `Sys_LoadPcBin` (PC0/PC1.BIN), `Sys_LoadPcImages` | `sysFileIds` |
| fld_load | the leader's look | 80024024-8002425C | `Sys_LoadChBin` (CH_R.BIN .. CH_H.BIN), `Fld_ClearLeaderImage`, `Fld_ResetLeaderImage` | `leaderClutShown`, `leaderCellShown` (fld_player's) |
| fld_load | the map's block | 8002425C-800248D0 | the block of `gameState.map` in CDSTG.BIN (data, images, sounds: `MAPDATA_SIZE`, `MAPIMAGES_SIZE`, `MAPSOUNDS_SIZE`): `Fld_SeekMap`, `Fld_ReadMap`, `Fld_MoveMap`, `Fld_LoadMapImages`; the images alone after a menu: `Fld_SeekMapImages`, `Fld_ReadMapImages`; `Fld_RequestReload` | `stgFileIds`, `fldMap.images` (`mapImages_t`), `mapImagesEnd`, `reloadMap` |

**`gfx_vram`: the VRAM queue and what runs through it (lane 125, 2026-12-22; no boundary moved).** Three
banners in the `.c` (R33). Shared with opening (all functions; it starts one colour animation, on the
title), whose symbols follow.

| unit | group | text | what | data |
|---|---|---|---|---|
| gfx_vram | the VRAM queue | 8002EF2C-8002F130 | `Gfx_ClearVramQueue`, `Gfx_QueueVram`, `Gfx_RunVramQueue` | `vramQueue*` |
| gfx_vram | the animated tiles, the cursor's pattern | 8002F130-8002F5D0 | the map's animated tiles, a tile copied over another (`Fld_CopyTile`, `Fld_ShowTileFrame`, `Fld_InitTileAnims`, `Fld_SetTileAnim`, `Fld_IsTileAnimRunning`, `Fld_StepTileAnims`); the moving pattern of the cursor's bar (`Menu_StepCursorPattern`, to the texture window of `menuCursorPrims_t`) | `fldMap.tileAnims`, `tileAnims` (`tileAnim_t`, `tileFrame_t`), `tileAnimStates` (`TILEANIM_*`), `tileAnimTimes`, `tileAnimFrames`, `cursorPatternStep` |
| gfx_vram | the animated colours | 8002F5D0-8002FA88 | colour tables whose colours step through frames, of the map (`Fld_StartClutAnims`), a battle field (btl_main) or the title: `Gfx_StartClutAnim`, `Gfx_StepClutAnims`, `Gfx_StopClutAnim`, `Gfx_EnableClutAnim`, ... | `clutAnims` (`clutAnim_t`, `colourAnim_t`, `CLUTF_*`) |

**`sys_main`: the program's frame (lane 125, 2026-12-22; no boundary moved).** Five banners in the `.c`
(R33). Boot's boot_main and opening's title_main are the same place in their programs (the `.data` before the shared
tail sys_init), with their own `main`.

| unit | group | text | what | data |
|---|---|---|---|---|
| sys_main | the frame callbacks | 80021390-80021644 | the VSync and DrawSync callbacks and the marks of the debug meter: `Sys_VSyncCallback`, `Sys_DrawSyncCallback`, `Sys_MarkWorkEnd` and their setters | .bss `frameTimer` (`frameTimer_t`); .sbss `vsyncMode`, `frameStep` (both `volatile`, see AGENTS.md) |
| sys_main | the view | 80021644-8002184C | `Gfx_SetView`, `Gfx_SetViewOwnScale` | .data `flightScale`, `flightViews`; `flightView`, `flightLevel`, `viewZoom` |
| sys_main | starting up | 8002184C-8002198C | `Sys_StartUp`, `Sys_LoadCommonFiles`, `Game_Init` | .sdata `bootSettings` (`bootSettings_t`), `lzRing`; `startState`, `startChoice` (`START_*`), `startChar`, `attractMode`, `showEnding`, `newGame` |
| sys_main | the map change | 8002198C-80021D48 | `Fld_StepMapChange` (the steps of `mapChange`), `Game_Restart` | `mapChange`, `mapChangeFlags` (`MAPCHGF_*`) |
| sys_main | the main loop | 80021D48-800227EC | `main`, `Sys_DrawDebugLine` | `runFlags` (`RUNF_*`), the ordering tables `bigOts`, `smallOts`, `rootOts` with `otMask`/`nextOtMask`, `debugPrims` |

**`gfx_screen`: the screen (lane 125, 2026-12-22; no boundary moved).** Three banners in the `.c` (R33).

| unit | group | text | what | data |
|---|---|---|---|---|
| gfx_screen | setting up the screen | 80022948-80022BB8 | `Gfx_SetClearColour`, `Gfx_InitScreen` (also the settings' defaults); `func_80022980` sets a byte nothing reads | commons `frameEnvs` (`frameEnv_t`), `displayState` (`displayState_t`, decision M), `D_800D2EFC` |
| gfx_screen | the cull bounds and the screen offset | 80022BB8-80022E0C | `Fld_SetCullBounds`, `Gfx_SetScreenOffset` | `cull*`, `viewW`/`viewH`, `projDist` |
| gfx_screen | the environments of a frame | 80022E0C-80022FC8 | `Gfx_UpdateDrawArea` (still assembly), `Gfx_PutEnvs` | `drawAreas` |

**`ut0` (UT0.OVR): the memory cards and the two editors (lane 133, 2026-12-22; no boundary moved).** Not
a part of WILDARMS.EXE, but the overlay of four of menu_screen's menu screens. Banners in the `.c` files (R33);
one header, `ut0.h`, by group. The `.data` (801BE23C-801BFA20) is one block, still assembly.

| unit | group | text | what | data |
|---|---|---|---|---|
| card_events | erasing, the events pending | 801B09AC-801B0AD4 | `Card_Erase`, `Card_ClearEvents`, `Card_PulseBright`, `Card_ForgetEvents` | `eraseTries`, `pulseFrame` |
| card_events | drawing the file screen | 801B0AD4-801B1DB4 | `Card_DrawFileScreen` (still assembly, with a draft) | `cardAskTitles`, `cardMessageRect`, `framePulse*`, `backdropPulse*` |
| card_events | opening the events | 801B1DB4-801B20A0 | `Card_OpenEvents`, `Card_CloseEvents` | `cardEvent`, `cardEventsOpen`, `swCard*`, `hwCard*` |
| card_files | the file screen (`MSCREEN_CARD_FILES`) | 801B20A0-801B260C, 801B2830-801B4738 | opening and closing it, its messages (`cardMessages`, `CARDMSG_*`), `Card_WatchCards`, `Card_FileScreenFrame` (`CARDSTATE_*`, `CARDMODE_*`, `CARDMENU_*`) | `cardDirs`, `cardMode`, `cardCursor`, `cardCursorRow`, `chosenCard`, `chosenFile`, `watchStep`, `undeleteFailed`; with the save screen `cardScreenState`, `cardStep`, `cardPick` |
| card_files | Shift-JIS titles | 801B260C-801B2830 | `Card_AsciiToSjis` (the SDK's kanji sample), `Card_TextToSjis` | `asciiTable`, `asciiKTable` |
| card_files | copying and deleting | 801B4738-801B55E0 | `Card_CopyFiles`, `Card_EraseFiles`, a step per frame | `fileOpStep`, `copy*`, `erased*`, `tmpFileName` |
| card_files | the state of a card | 801B55E0-801B599C | `Card_CheckCard`, `Card_GetEvent`, `Card_PollEvents`, `Card_WaitHwEvent` | `cardStatus`, `lastCardEvent`, `infoWaits` |
| card_files | the names of a new game | 801B599C-801B5A48 | `Card_CopyNames`; `func_801B5A40` is empty | `defaultSpellNames`, `defaultCharNames` |
| card_savescreen | the save screen (`MSCREEN_CARD_SAVE`) | 801B5A48-801B8794 | `Card_*SaveScreen*` (`SAVEMODE_*`), `Card_ShowSave`, `Card_PickFirstSave`, `Card_PutSjisNumber`; also the character a new game starts with | `cardSaves`, `startCharOrder` |
| card_save | saving and loading | 801B8794-801B98AC | `Card_Save`, `Card_Load` (`saveData_t`) | `saveHeader`, `saveName`, `savePath`, `demoSaveName` |
| card_save | drawing | 801B98AC-801B9E5C | `Menu_SetupEditorPrims` (the editors' primitives), `Card_DrawFrame` (the card screens' pulsing frame); `func_801B9E54` is empty | `editorPrims` |
| menu_editor | both editors | 801B9E5C-801BB41C, 801BBA8C-801BCEAC | `Menu_DrawEditor`, `Menu_EditorInput` (the tools `EDTOOL_*`, the colours and the swatches) | `editorTool`, `editorColour`, `editorMixing`, `editorPulse*`, `editorBackdrops` |
| menu_editor | the icon editor (`MSCREEN_ICON_EDITOR`) | 801BB41C-801BBA8C, 801BCEAC-801BD438 | `Menu_*IconEditor*` ("Icon", `iconEditorTexts`) | `editorPick`, `editorButtonHover` |
| menu_editor | the window editor (`MSCREEN_WINDOW_EDITOR`) | 801BD438-801BE23C | `Menu_*WindowEditor*` ("Window", `windowEditorTexts`) | `windowParts`, `windowPreset` |

The rodata breaks cut across the groups: card_events and card_files are both the file screen and the events, and
card_save's `Menu_SetupEditorPrims` belongs with the editors. The original may well have had one file for the
events and the files of a card, but nothing in the bytes says so.

**`title_main`, `movie_play` (OPENING.EXE): the title and the movies (lane 133, 2026-12-22; one file, `3B9C`, until
lane 140).** Five banners in the `.c` files and their headers (R33). Text 8014339C-80145C40; the stand-ins at its start take the place of
main functions that the shared units call. The images of OP0.BIN were expanded to name them.

| group | text | what | data |
|---|---|---|---|
| the stand-ins | 8014339C-801433DC | `Fld_GetArea` .. `Menu_LoadText`: main's names, empty | - |
| the screen and the volume | 801433DC-80143668 | `Snd_SetFadeVol`, `Gfx_InitDisplay`, `Gfx_CopyEnvs`, `Gfx_LoadFont` | `fontImage`, `frameEnvs`, `frameOts`, `printPrims`, `fadeVol` |
| the title | 80143668-80145498 | `Movie_Start`, `Title_*`, `main` (still assembly, with a draft; its step `OPSTEP_*` in `runFlags`) | `titleImage` ("WILD ARMS" in stone), `promptImage` ("PUSH START BUTTON", lit tile by tile: `promptTiles`), `demoImage` (the badge "DEMO"), `glowImage`, `vabHead`, `vabBody`; `debugCodes`; `*Setting` (pointers into `bootSettings`) |
| the movie player | 80145498-80145974 | `strSetDefDecEnv` .. `strSync`: the SDK sample's functions, with its names (`TUTO0.C`); `func_8014596C` is empty | `dec`, `Ring_Buff`, `vlcbuf0`/`1`, `imgbuf0`/`1`, `StrWidth`, `StrHeight`, `Rewind_Switch` |
| the movies | 80145974-80145C40 | `Movie_Open`, `Movie_DecodeNext`, `Movie_Close`, `Movie_StepFrame`, `Movie_SetDispEnv`, by id `MOVIE_OPENING` (WAOP), `MOVIE_DEMO` (WAPROMO), `MOVIE_ENDING` (WAEND) | `movieEnds`, `movieEnd` |

`title_main.c` runs up to `main`; `movie_play.c` is the player and the movies (80145498 on). The player's `StrWidth`
and `StrHeight` close the `.sdata`, and `Rewind_Switch` is the only `.sbss` static. The US bytes only allow the cut, but
the EU release proves it (section 11): the player's statics follow the title's commons in its `.sbss` and `.bss`.

**`boot_main` (SCUS_946.08): the logos and the start of the next program (lane 133, 2026-12-22; no boundary
moved).** Banners in the `.c` and its header (R33). Text 80019B90-8001AB7C.

| group | text | what | data |
|---|---|---|---|
| the stand-ins | 80019B90-80019BC0 | `Fld_GetArea` .. `Sys_GetResource`: main's names, empty | - |
| the screen | 80019BC0-80019DF0 | `Gfx_InitDisplay`, `Gfx_CopyEnvs`, `Gfx_LoadFont`: opening's three, at 640x480 | `fontImage`, `frameEnvs`, `frameOts` |
| the logos | 80019DF0-80019FB4 | `Boot_LoadLogos`, `Boot_Reset`, `Boot_CountFrame` (no caller) | `presentsImage` ("Sony Computer Entertainment America Presents"), `logoImage` (Media.Vision), `curveImage`, `logoAreas`; `presents*`, `logo*`, `curveSpeed` |
| the boot program | 80019FB4-8001AB7C | `main`: the logos, the file list, the start through LoadExec | `bootFiles` (`bootFile_t`, in the order of main's file ids), `bootDirs`, `bootExts`, `nextBootFile`, `nextFileLoc`, `nextProgram` |

## 6. Config and source layout

- `config/main.yaml`: 40 `c` subsegments (34 at the first split, six more in section 9); paired `.rodata`
  subsegments for the units with rodata plus the three unattributed `rodata` blocks; per-unit `data`, `sdata`, `sbss` and `bss`
  subsegments named after the unit, plus `rest_sbss`/`rest_bss`; `section_order` gained `.sbss`.
- **`migrate_rodata_to_functions: True`**, with `force_not_migration` on every non-jump-table rodata symbol
  of the units (47, `config/symbols.main.txt`). Jump tables (all 83) migrate into their function's `.s`, so
  they come out inside the deferred `INCLUDE_ASM` body, in function order; strings and const data are
  `INCLUDE_RODATA` at file scope, placed just before their first user. That is the order GCC uses (1.1),
  so a function can be turned into C one at a time: delete its `INCLUDE_ASM` (and the `INCLUDE_RODATA`
  of its own strings/consts) and GCC puts its literals and jump tables where the asm put them.
- `jtbl_80011A0C` got `size:0x84`: spimdisasm had absorbed the next word (the first self-address word of the
  table block, now `D_80011A90`) into the jump table.
- `include/labels.inc`: splat regenerates it on `make split`, and its default `jlabel` (local) now works,
  because every jump table sits in the same `.s` as its labels. The global `jlabel` workaround is gone.
- `src/main/*.c`: generated by splat, then given the R32 purpose line and `#include "main/main.h"`.
  `func_800267E4` and `Fld_IsTileAnimRunning` moved unchanged into the old `13CAC.c`
  (`fld_layer.c` and `gfx_vram.c` now).
- `.data`/`.sdata`/`.sbss`/`.bss` are attributed by name, still as asm. A unit that defines its data in
  C must switch that subsegment to the dot form (`.data`, ...).

## 7. Open

- Positions marked *low* (10 boundaries) and the units in section 5.
- Whether the lead and table blocks are data-only objects (self-address words), and who owns the tail table.
- The data attribution uses "the unit of the first user"; a global defined in one unit and first used by an
  earlier one is misattributed. 11 .sdata, 13 .data and 1 .bss symbols disagree with that rule in the
  chosen segmentation (they are inside another unit's range).
- Owners of the commons in `rest_sbss`/`rest_bss`, and the split between PsyQ statics and commons there.
- The unit names are invented (R7, section 11): none of the strings name a source file.

## 8. Boundaries moved after the first split (structural lane, 2026-11-26)

(History: the units under their old names; section 12 has the new ones.)

Unit names stay the placeholders of their original start offset (`7762C.c` now starts at file offset
0x76BC8), so the names in AGENTS.md and the lane reports still point at the same units. Weak
boundaries stay where they are and are only noted.

- **`74684 | 7762C` at 0x800877E8 (strong).** `74684`'s handler table `monsterHandlers` (dispatched by
  `func_80087778`) ends at `func_800876C4`. `Btl_StartEffect` (was `func_800877E8`) and the handlers after it
  (`Btl_MoveEffectEntries` (was `func_80087A74`)..`Btl_EffectRise` (was `func_800880A4`)) are the effect system that `7762C`'s table `btlEffectFns` (was `D_800C9614`) dispatches.
  Moved: the text 800877E8-8008824C (8 functions, 7 of them C), their prototypes (`74684.h` to
  `7762C.h`) and `<rand.h>`. bss: `tricksterSlots` (0x1C bytes) and `D_800DCCE4` are used only by `7762C`
  (`Btl_FastDrawTrickster` (was `func_8008B468`)); `74684`'s last object is the 64 x 8-byte ray array `beatenRays`, whose end
  `D_800DCCCA` (`&beatenRays[64].unk_2`) is only a loop bound of `func_80086880`. So `7762C`'s bss
  starts at 0x800DCCC8. No rodata, .data, .sdata or .sbss of the moved functions (their data all
  belongs to `7762C` or to shared battle objects).
- **`4F968 | 515FC` at 0x8006210C (strong).** `515FC`'s first .data object, the window handler table
  `toolsWinHandlers`, lists `Menu_ToolsWinOpen` and `Menu_ToolsWinClose`, which sat at the end of `4F968`. Moved: the two
  C functions and their prototypes (`4F968.h` to `515FC.h`); the extern of `D_8013420C`, which only
  `Menu_ToolsWinOpen` reads in C, went with them. They have no rodata or data of their own; `515FC`'s
  .data and .sdata already started at `toolsWinHandlers`/`vabCount`.
- **`281D4`'s .sdata from 0x800D2600 (strong).** The block 0x800D25EC-0x800D261C was one `1EEF4`
  subsegment. `func_80038DF4` (`281D4`) reaches `leaderIdleTime`..`footprintStepSound` through `$gp`, while `1EEF4`
  and `33EE8` reach them only absolutely; `1EEF4` reaches `vehicleBoarded`..`pushZ` through `$gp`, and
  `281D4` reaches `vehicleBoarded` absolutely. `hurtSound` (absolute users only) lies between `281D4`'s
  `footprintStepSound` and `2D704`'s `effectFrames`, so it is `281D4`'s too. Split as an asm `sdata` subsegment
  (`1EEF4` 800D25EC-800D2600, `281D4` 800D2600-800D261C); the text boundary is unchanged.
- **Weak, not moved:** `6491C | 6824C` (the line-set functions `Btl_OpenModel`-`Btl_NewLineSet` (were
  `func_800789BC`-`func_80078DB0`) just before `6824C` use the same pools; section 5, lane 121). The weak boundary inside `515FC` at 0x80062804 was moved in section 9, on
  the evidence of boot and opening.

## 9. Units shared with SCUS_946.08 and OPENING.EXE (structural lane, 2026-11-27)

**Evidence.** The full disassemblies of the three programs were compared function by function, with
relocated operands masked (`%hi`/`%lo`/`%gp_rel` symbols and `jal` targets replaced, branch targets made
relative). Every function of five ranges of main has an equal function in boot and/or opening, in the same
order, with nothing between them; the ranges start and end at the same functions in every program. Their
rodata (strings, jump tables), .sdata and .bss are word for word the same, pointers aside. Each range is one
source file, linked into each program that has it:

| file | functions | main | SCUS_946.08 | OPENING.EXE | its data |
|---|---|---|---|---|---|
| `sys_init.c` | func_800227EC-func_80022920 (4), the system start-up and shut-down | after `sys_main` | at 0x9F5C, after `boot_main` | at 0x6440, after `movie_play` | .data `biosReset` (the BIOS reset vector) |
| `cd_file.c` | func_80022FC8-func_800236A0 (13), the file layer | after `gfx_screen` | at file 0xBBE4 | at file 0x80C8 | "sim:\AF_E.CD"; .sdata 0x29 bytes |
| `gfx_vram.c` | func_8002EF2C-Gfx_StepClutAnims (17), the VRAM queue, animated tiles and colours | after `gfx_fade` | - | at 0x91D0 | .sdata `cursorPatternStep` |
| `snd_driver.c` | func_80062804-func_80064200 (32), the sound driver | after `menu_tools` | at 0xA0B8 | at 0x659C | a jump table; .sdata 0xE bytes |
| `sys_lz.c` | func_80064958-func_80065010 (5), the LZSS expander | after `sys_print` | at 0xC370 | at 0x8854 | .sdata `lzStreaming` |
| `sys_print.c` | func_80064330-func_800647A0 (5), the number and text printer | before `sys_lz` | at 0xCCEC, after `sys_lz` | at 0x9D4C, after `sys_lz` and `gfx_vram` | strings, a jump table, .sdata `hexDigits`, .bss 0x10 bytes |

**Boundaries this moved in main** (all text cuts; every data symbol was checked for its users and
whether they reach it through `$gp`; no symbol is reached through `$gp` from both sides of a cut):
- `gfx_screen | cd_file` at func_80022FC8. `gfx_screen` keeps Gfx_SetClearColour-Gfx_PutEnvs and has no rodata
  or .sdata left; the string, the .sdata and the file-id commons are `cd_file`'s.
- `gfx_fade | gfx_vram` at func_8002EF2C; `gfx_vram | fld_program` at func_8002FAA8, since opening's file
  ends with Gfx_StepClutAnims. `gfx_vram` takes the last .sdata word of the old `13CAC` and the commons
  `tileAnimCount`, `vramQueueCount`. **Open:** where func_8002FAA8 belongs. It is its own unit for now; it
  reaches `progRecs` through `$gp` and writes the lead block, as `fld_player`'s func_8002FB14 and
  func_8002FD50 do, so it may be `fld_player`'s first function (whose start has low confidence, section 3).
- `menu_tools | snd_driver` at func_80062804: the weak boundary of section 8. `menu_tools` keeps the Tools
  window and its .data; the jump table, all of the .sdata and the volume commons are `snd_driver`'s.
- `sys_print | sys_lz` at func_80064958 and `sys_lz | fld_encounter` at Fld_ResetEncounter. Boot and opening
  link `sys_lz` before `sys_print`, so they are two files; `fld_encounter` is the rest of the old `sys_print`
  range, with its .sbss (0x800D29E4) and the .bss from 0x800DCA08, used only by its functions.

**How a program builds a shared file.** The file stays main's unit (`src/main/<unit>.c`, its declarations
in `include/main/<unit>.h`, under its main name). Boot's and opening's configs point their `c`,
`.rodata` and `.sdata` subsegments at it (`dir: ../main`), so each program compiles it once, into
`build/<m>/src/main/<unit>.o`, and places its sections in its own link order. There are no copies.
- **Names:** one name per object in every program. `config/symbols.boot.txt` and `symbols.opening.txt` give
  main's placeholder names to the objects and functions the shared files define or reach, at the module's
  addresses (derived from the relocations of main's objects: the same instruction or data word in both
  programs). Functions of boot and opening that stand in for main functions the shared files call (empty stubs
  at the start of `boot_main.c` and `title_main.c`) carry those names: `Fld_GetArea` (was `func_8004CF6C`),
  `Fld_RequestReload`, `Fld_ReloadMap`, `Sys_GetResource`, and in opening also `func_80026980`,
  `func_800542C0`.
- **INCLUDE_ASM** in a shared file names main's asm (`asm/main/nonmatchings/<unit>`), in every program:
  the instructions are the same and so are the names.
- **R1/R2 per program:** a shared file includes `main/main.h`, as every main unit does. Each program sees
  one declaration of each object; the file defines its own data once in every program that links it, and
  each object outside it is defined once per program (in main by its owner unit; in boot and opening
  still by asm, `rest_sbss`/`rest_bss` and the units' asm data).
- **Not chosen:** a separate `src/common/` (the files' asm paths and headers are main's; moving them would
  take main units out of `src/main/` and change nothing in the output), and a per-program `.c` that
  `#include`s the shared file (one more file per program, a `.c` include, and the functions would belong
  to a wrapper in the tools).

**Per-program differences.** None in the code or data of the five files (the three byte gates check them
built from the same source). What differs is outside them:
- the link order (above) and which files a program has;
- the stubs that stand in for main's functions (empty functions, or two-instruction asm);
- the alignment of `.sbss`: all three programs start it 8-aligned; in opening that leaves 4 zero bytes
  after the last .sdata object (`sys_print`'s), now part of `exe_padding`.

**`sys_init`: the common tail of `sys_main`, `boot_main` and `title_main` (structure lane, 2026-11-29).**
Main's `sys_main`, boot's `boot_main` and opening's `title_main` end with the same four functions
(func_800227EC-func_80022920, the system start-up and shut-down) and the same last .data word, `0xBFC00000`
(`biosReset`, the BIOS reset that func_80022920 jumps to). Their first .data table (0x94 bytes) has the same
layout, but its pointers differ (main's `skillNameTables` points at three game tables, boot's at one .sbss
word three times, opening's at two), and so do the next 0x10 bytes (`flightScale`). Decision G3 (AGENTS.md):
the four functions and the word are one file, `sys_init.c`, linked after each program's own first file; the
tables stay in `sys_main`/`boot_main`/`title_main`.
- **-G0.** The word sits in .data in all three programs and func_80022920 reaches it with `lui`/`lw`; at
  -G8 cc1 puts a 4-byte initialised object in .sdata (measured: the link fails on the discarded
  `.sdata`). So the file was compiled at -G0 (the Makefile), like the overlays. None of its functions
  uses `$gp`, so the one object fits all three programs, which fits a file built once and linked into each.
- **Callees.** Boot's and opening's empty stand-ins for main's mouse set-up and shut-down
  (Sys_InitPads, Sys_StopPads in main's `sys_pad`) carry main's names, like the other stand-ins.
- **Gate.** All 165 gates are OK, so the boundary holds in all three programs.

## 10. 48D0C and 827E4 split by their literal copies (structural lane, 2026-12-03)

(History: the units under their old names; section 12 has the new ones.)

**Evidence.** GCC merges equal string literals within one file (the named interim arrays in our C
don't, so that is retail's own evidence). Retail has separate copies, so the users of two copies of
one string are in two files. The .sdata of the old `48D0C` holds four sets, in link order:

| .sdata | strings | user |
|---|---|---|
| 800D267C-800D2698 | "%8s" "%2d" "%4d/%4d" "%3d" "%7ld" | Menu_PartyWinDraw (window partyWinHandlers) |
| 800D2698 | "%2d" | Menu_ItemWinDraw (window itemWinHandlers) |
| 800D269C-800D26B8 | "%10s" "%3d" "%2d%%" "%3d/%d" | Menu_SkillWinDraw (window skillWinHandlers) |
| 800D26B8-800D26D4 | "%8s" "%2d" "%4d/%4d" "%3d" "%2d%%" | Menu_EquipListWinDraw (window equipListWinHandlers) |
| 800D26D4-800D26F4 | "%2d" "%4d/%4d" "%3d" "%2d%%" "%7ld" | Menu_StatusWinDraw (window statusWinHandlers) |

and the old `827E4` two: "%8s" "%4d" (func_80093834, window D_800CA470) | "%d" "%8s" "OK?"
(func_800942A8) "%4d" "/" (func_8009488C) and the word dualCastPicked. The EU release has the same
.sdata, byte for byte. Needed cuts: A3EC | B5F8, CBB8 | E17C and E17C | F278 in 48D0C (B5F8 and CBB8 share no
string; A3EC and CBB8 share "%3d", which the first cut separates), 93834 | 942A8 in 827E4.

**Position: window integrity.** Every window in these units is [helpers it alone calls] [open, release,
update, draw] [its rect list and handler table] [its dispatcher], and every handler table lists only
its own window's handlers. None of the needed cuts can fall inside a window without splitting a table
from the handlers it lists or from the dispatcher that reads it, so each cut falls between two windows:
- **`4A38C` at 0x8005AFAC**: after `48D0C`'s table partyWinHandlers and dispatcher func_8005AF50.
  func_8005AFAC is called only by Menu_ItemWinUpdate and Menu_GetItemBright (window itemWinHandlers), so it opens the
  new file; at 0x8005B028 it would be a helper of the other file. Medium.
- **`4E220` at 0x8005EE40**: the only window boundary between Menu_EquipListWinDraw and Menu_StatusWinDraw. High.
- **`83188` at 0x80093DA8**: the only window boundary between func_80093834 and func_800942A8. High.
- **`858BC` now starts at 0x8009648C**: `858BC`'s table D_800CA518 lists func_8009648C as its open
  handler (the same evidence as `4F968 | 515FC`, section 8), and its empty panel list btlForceWinPanels
  is used only by that window. High.

The rodata (jump tables, all 0x20 bytes and 8-aligned), the .data (rects and tables, multiples of 8),
the gp/absolute accesses (no conflicts) and the bss give no further cuts and no contradiction. The .bss
panels follow the files: partyWinPanels (`48D0C`), skillWinPanels/938/968 (`4A38C`), statusWinPanels (`4E220`), and
all of the old `827E4`'s .sbss/.bss is `83188`'s (`827E4`'s window uses the empty list at 0x800D2B08, a
zero-length object that ends up at the next file's first .sbss variable).

**Not cut (two-way): CBB8 | E17C.** Menu_SkillWinDraw (window skillWinHandlers) and Menu_EquipListWinDraw (window
equipListWinHandlers) share "%3d" and "%2d%%", so they are two files, but the window between them (equipWinHandlers:
Menu_EquipWinOpen..func_8005DDB0, mode 300, no strings, no file-local data or calls with either side;
its helper Menu_GetMemberBright is also called from `4E220`'s Menu_AutoBattleWinDraw) fits either. Both stay in
`4A38C` until there is evidence; while one of the two functions is asm (named arrays) the bytes don't
depend on it. The cut must be placed before the second of them becomes C: at 0x8005D5F8 or 0x8005DE0C.

**Rechecked (lane cut-4A38C, 2026-12-12): the bytes still fit both cuts.**
- .rodata: one jump table per update handler (C2A0, D658, DEA8), each 0x20 bytes and
  8-aligned. No fill at either cut.
- .data: rect lists and tables are multiples of 8, so there is no fill at 0x800C89B8 or at
  0x800C89E0.
- .bss: the window panels skillWinPanels/938/968 follow the windows in order, with no gap.
- .sdata: the window has no literals.
- $gp/absolute access: partySize goes through $gp in all three windows, and textSpacing,
  textColour, menuState, menuSound and menuListLen are absolute in all three. That is
  consistent with either cut.
- JP: the windows' code differs too much to find there (no masked-opcode hits).
- A semantic lean only, not byte evidence: the window between them (id 4 in 472B0's D_800C8868)
  is opened from 48D0C's party picker, like windows 3 (CBB8), 6 and 7. Window 5 (E17C) is opened
  only by window 4, through result 0x40005, and edits the slot that window 4 stores in
  menuState->equipSlot. That pairs the slot window with the picker, which favours 0x8005D5F8.

Both variants pass the US gate (165 OK), the [match] rules and `make drafts`, and with either
one Menu_EquipListWinDraw matches. The choice is left to the user.

**Not cut (no evidence):** the windows without strings (itemMenuWinHandlers after Menu_ItemWinDraw's window;
autoBattleWinHandlers and optionsWinHandlers after Menu_StatusWinDraw's; the 827E4 windows btlStatusWinHandlers, D_800CA4D8, btlSkillWinHandlers)
may be files of their own (AGENTS.md: probably one file per window), but nothing in the binary shows it.
The .sbss word wipeMode stays in `48D0C`'s subsegment; its only user is `546B4` (through $gp), so it
is probably `546B4`'s first .sbss variable (open).

## 11. File plan (lane 134, 2026-12-22)

**Decision of the user (2026-12-22):** the source files get real names, and the large ones are split. This section is
the plan and its outcome. The renaming (lane 134; section 12 has the conversion table) and the splitting (lanes 135 to
140) are both done: WILDARMS.EXE has 89 files of its own (91 until lane 142 joined two
pairs again), OPENING.EXE two. Four cuts were not in the plan; the layout of
the EU release shows them ("EU's object layout" below).
The plan replaces the file names section 5 suggests: the groups there are still the reasoning, the names and the cuts
here are the final ones.

**How it was made.**
- Every file is one contiguous range of the text, in binary order (R15), and starts where a group of section 5 starts.
  No group is cut in two, except where a proven boundary lies beside the group's edge.
- Every cut was checked against the retail bytes. A cut is **impossible** when a `.sdata`/`.sbss` symbol is reached
  through `$gp` from both sides (a file reaches only its own small data that way), or when a string or const of a later
  function comes before a jump table of an earlier one (section 1.1: one file emits its literals first, its jump tables
  after). None of the cuts below is impossible. That does not prove them: it only means the bytes allow them.
- File names are invented (R7). They are unique within the program: prefix of the subsystem, then the topic.

**Evidence column.** *Proven*: section 3 or 9 proves that a boundary exists; "position" is the confidence of its place.
*EU*: EU's object layout starts a new object here (see "EU's object layout" below).
*Group*: a group boundary of section 5, no byte evidence. *Reading*: only how the code reads. **Window**: one proven
boundary lies somewhere in that range of functions, and the bytes don't tell which of the cuts inside it is the real one:

| window | range | cuts of the plan inside it |
|---|---|---|
| A | 80044360-8004A9F8 | `fld_contact`, `menu_list`, `game_item`, `game_spell`, `fld_tool` (at its end) |
| B | 8004ECB0-80052814 | `fld_expr`, `menu_text` |
| C | 80066330-8006760C | `sys_meter`, `btl_main` |
| D | 8006C04C-8006C638 | `btl_util`, `btl_model` |
| E | 80075D00-8007B138 | `btl_draw`, `btl_camera`, `btl_shot` (at its end) |
| F | 8008EE10-80090810 | `btl_itemcmd`, `btl_stateeffect`, `btl_menu` |
| G | 8009D824-800A67B0 | `btl_armhit` .. `menu_screen` |

**Files of WILDARMS.EXE.** Ranges are VRAM, end exclusive; the lines are those of the present source, without the part
of the file above its first function. "Present file" gives the file that holds the range now and its old name.

| file | text | present file | funcs | lines | evidence for its start |
|---|---|---|---|---|---|
| `sys_main.c` | 80021390-800227EC | `sys_main` (10770) | 15 | 622 | proven (module start) |
| `sys_init.c` | 800227EC-80022948 | `sys_init` (11BCC) | 4 | 67 | proven (shared with boot and opening) |
| `gfx_screen.c` | 80022948-80022FC8 | `gfx_screen` (11D28) | 7 | 209 | proven, position medium |
| `cd_file.c` | 80022FC8-80023754 | `cd_file` (123A8) | 13 | 333 | proven (shared with boot and opening) |
| `fld_load.c` | 80023754-800248CC | `fld_load` (12B34) | 14 | 314 | unit boundary on `$gp` evidence, medium |
| `sys_res.c` | 800248CC-80025504 | done (from `fld_layer`, 13CAC) | 8 | 397 | unit boundary on `$gp` evidence, medium |
| `sys_pad.c` | 80025504-80026674 | done (from `fld_layer`, 13CAC) | 10 | 397 | group |
| `fld_layer.c` | 80026674-8002B510 | done (`fld_layer`, 13CAC) | 29 | 1870 | group (the view, the set-up, drawing, the grid, the view's motion); `fld_layerinit.c` (80026674-80027B58) was cut from it in lane 135 and joined again in lane 142 (EU) |
| `fld_anim.c` | 8002B510-8002DAC4 | done (from `fld_layer`, 13CAC) | 10 | 805 | group |
| `gfx_fade.c` | 8002DAC4-8002EF2C | done (from `fld_layer`, 13CAC) | 9 | 317 | group (the fades, the draw areas, the place name) |
| `gfx_vram.c` | 8002EF2C-8002FAA8 | `gfx_vram` (1E30C) | 17 | 457 | proven (shared with opening) |
| `fld_program.c` | 8002FAA8-8002FF34 | done (`fld_program`, 1EE88, and `fld_player`, 1EEF4) | 4 | 145 | proven (end of `gfx_vram`'s shared file); takes 1EEF4's first group |
| `fld_player.c` | 8002FF34-80038DF4 | done (`fld_player`, 1EEF4) | 77 | 3907 | group; `fld_party.c` (8002FF34-80030A14) was cut from it in lane 135 and joined again in lane 142 (EU) |
| `fld_leaderanim.c` | 80038DF4-80039C84 | done (from `fld_actor`, 281D4) | 1 | 352 | proven |
| `fld_actor.c` | 80039C84-8003B964 | done (`fld_actor`, 281D4) | 28 | 907 | group |
| `fld_actorstate.c` | 8003B964-8003E324 | done (from `fld_actor`, 281D4) | 17 | 1067 | group |
| `fld_effect.c` | 8003E324-80042D68 | done (`fld_effect`, 2D704) | 36 | 1861 | proven, position medium |
| `fld_ground.c` | 80042D68-80044B08 | done (from `fld_effect`, 2D704) | 8 | 652 | group |
| `fld_contact.c` | 80044B08-800458BC | done (from `fld_script`, 33EE8) | 7 | 486 | unit boundary, position low (window A) |
| `menu_list.c` | 800458BC-80046058 | done (from `fld_script`, 33EE8) | 12 | 289 | group (window A) |
| `game_item.c` | 80046058-80047EE4 | done (from `fld_script`, 33EE8) | 31 | 1054 | group (items and item use, two groups; window A) |
| `game_spell.c` | 80047EE4-8004A9F8 | done (from `fld_script`, 33EE8) | 61 | 1541 | group (window A) |
| `fld_tool.c` | 8004A9F8-8004BB0C | done (from `fld_script`, 33EE8) | 4 | 417 | group (window A) |
| `fld_script.c` | 8004BB0C-80050BD4 | done (`fld_script`, 33EE8) | 60 | 2525 | group |
| `fld_expr.c` | 80050BD4-80052174 | done (from `fld_script`, 33EE8) | 41 | 979 | group, the strongest of the unit (window B) |
| `menu_text.c` | 80052174-80054A9C | done (from `menu_window`, 41554) | 18 | 1092 | proven to exist, position medium (window B) |
| `menu_panel.c` | 80054A9C-80055944 | done (from `menu_window`, 41554) | 20 | 452 | EU (planned as a reading; its `.data` and `.sdata` follow this order) |
| `menu_sprite.c` | 80055944-80056500 | done (from `menu_window`, 41554) | 12 | 360 | EU (planned as a reading) |
| `menu_window.c` | 80056500-80056C38 | done (`menu_window`, 41554) | 10 | 251 | EU (planned as a reading) |
| `menu_prim.c` | 80056C38-80057ED0 | done (from `menu_window`, 41554) | 19 | 557 | EU; not in the plan of lane 134 |
| `menu_main.c` | 80057ED0-8005992C | `menu_main` (472B0) | 13 | 766 | unit boundary on `$gp` evidence, position low |
| `menu_party.c` | 8005992C-8005AFAC | `menu_party` (48D0C) | 7 | 489 | proven, position medium |
| `menu_item.c` | 8005AFAC-8005BF74 | done (from `menu_skill`, 4A38C) | 12 | 479 | proven (own copy of "%2d"), position medium |
| `menu_skill.c` | 8005BF74-8005D5F8 | done (`menu_skill`, 4A38C) | 9 | 611 | group; EU leaves a gap here, a weak sign for it |
| `menu_equip.c` | 8005D5F8-8005EE40 | `menu_equip` (4C9D8) | 11 | 510 | proven to exist, position decided by the user (AGENTS.md, §6 point 3) |
| `menu_status.c` | 8005EE40-80060588 | `menu_status` (4E220) | 15 | 602 | proven (own string copies) |
| `menu_optionpage.c` | 80060588-8006210C | `menu_optionpage` (4F968) | 7 | 652 | proven, position medium |
| `menu_tools.c` | 8006210C-80062804 | `menu_tools` (515FC) | 5 | 179 | proven |
| `snd_driver.c` | 80062804-80064330 | `snd_driver` (51BE4) | 32 | 941 | proven (shared with boot and opening) |
| `sys_print.c` | 80064330-80064958 | `sys_print` (53710) | 5 | 217 | proven (shared with boot and opening) |
| `sys_lz.c` | 80064958-800652D4 | `sys_lz` (53D38) | 5 | 316 | proven (shared with boot and opening) |
| `fld_encounter.c` | 800652D4-80066330 | `fld_encounter` (546B4) | 10 | 420 | proven |
| `sys_meter.c` | 80066330-80066DC8 | done (from `btl_main`, 55710) | 7 | 407 | unit boundary (window C) |
| `btl_main.c` | 80066DC8-8006C04C | done (`btl_main`, 55710) | 47 | 2135 | group (window C) |
| `btl_util.c` | 8006C04C-8006C638 | done (from `btl_main`, 55710) | 11 | 242 | group (window D) |
| `btl_model.c` | 8006C638-8006E1AC | done (from `btl_turn`, 5BA18) | 41 | 1015 | unit boundary, position medium (window D) |
| `btl_turn.c` | 8006E1AC-80070FEC | done (`btl_turn`, 5BA18) | 40 | 1380 | group |
| `btl_status.c` | 80070FEC-8007197C | done (from `btl_turn`, 5BA18) | 12 | 311 | group |
| `btl_target.c` | 8007197C-80073150 | done (from `btl_turn`, 5BA18) | 41 | 945 | group |
| `btl_state.c` | 80073150-8007553C | done (`btl_state`, 62670, and `btl_turn`, 5BA18) | 22 | 1076 | proven to exist, inside its window (`Btl_StateStart` is `btlStateHandlers` 0) |
| `btl_anim.c` | 8007553C-80076908 | done (from `btl_draw`, 6491C) | 8 | 480 | proven, position medium |
| `btl_draw.c` | 80076908-80078E6C | done (`btl_draw`, 6491C) | 19 | 1073 | group (window E) |
| `btl_camera.c` | 80078E6C-8007B138 | done (`btl_camera`, 6824C) | 42 | 1084 | unit boundary, position low (window E) |
| `btl_shot.c` | 8007B138-8007D60C | done (from `btl_camera`, 6824C) | 38 | 1092 | group (window E) |
| `btl_unit.c` | 8007D60C-80081ED4 | `btl_unit` (6C9EC) | 74 | 2484 | proven, position medium |
| `btl_party.c` | 80081ED4-80085314 | done (`btl_party`, 712B4, and `btl_monster`, 74684) | 25 | 1449 | proven, position medium |
| `btl_monster.c` | 80085314-800877E8 | done (`btl_monster`, 74684) | 17 | 1117 | proven to exist, inside its window (each file ends with its own dispatcher) |
| `btl_effect.c` | 800877E8-800893A8 | done (from `btl_spellcmd`, 7762C) | 26 | 917 | proven |
| `btl_armcmd.c` | 800893A8-8008A738 | done (from `btl_spellcmd`, 7762C) | 8 | 463 | group |
| `btl_fastdrawcmd.c` | 8008A738-8008BC58 | done (from `btl_spellcmd`, 7762C) | 6 | 565 | group |
| `btl_spellcmd.c` | 8008BC58-8008E14C | done (`btl_spellcmd`, 7762C) | 66 | 1343 | group (the drivers, the commands, `Btl_IsAnimAt`) |
| `btl_enemycmd.c` | 8008E14C-8008EF38 | done (`btl_enemycmd`, 7D52C) | 6 | 439 | proven to exist, position low |
| `btl_itemcmd.c` | 8008EF38-8008FE78 | done (from `btl_enemycmd`, 7D52C, and `btl_menu`, 7EDCC) | 16 | 479 | group (window F) |
| `btl_stateeffect.c` | 8008FE78-80090540 | done (from `btl_menu`, 7EDCC) | 4 | 157 | group (window F) |
| `btl_menu.c` | 80090540-80092928 | done (`btl_menu`, 7EDCC) | 8 | 794 | group (window F) |
| `btl_monsterwin.c` | 80092928-80093404 | done (from `btl_menu`, 7EDCC) | 5 | 282 | EU; not in the plan of lane 134 |
| `btl_partywin.c` | 80093404-80093DA8 | `btl_partywin` (827E4) | 5 | 252 | reading since lane 140: the proven boundary may be `btl_monsterwin`'s start |
| `btl_memberwin.c` | 80093DA8-8009648C | `btl_memberwin` (83188) | 26 | 1116 | proven (own string copies) |
| `btl_forcewin.c` | 8009648C-80096C44 | done (from `btl_auto`, 858BC) | 5 | 255 | proven |
| `btl_tmd.c` | 80096C44-80097814 | done (from `btl_auto`, 858BC) | 10 | 359 | group |
| `btl_ai.c` | 80097814-800987B8 | done (from `btl_auto`, 858BC) | 18 | 541 | group |
| `btl_auto.c` | 800987B8-80099810 | done (`btl_auto`, 858BC) | 21 | 635 | group (the lists, the helpers, the turn) |
| `btl_auto_rudy.c` | 80099810-8009A8E8 | done (from `btl_auto`, 858BC) | 9 | 521 | group |
| `btl_auto_jack.c` | 8009A8E8-8009BD6C | done (`btl_auto_jack`, 8ACEC, and `btl_auto`, 858BC) | 10 | 564 | proven to exist, at the start of its window (all of Jack's plans) |
| `btl_auto_cecilia.c` | 8009BD6C-8009D824 | done (`btl_auto_cecilia`, 8B14C) | 12 | 776 | proven, position medium |
| `btl_armhit.c` | 8009D824-8009DFD8 | done (from `btl_uppereffect`, 8CCB8, and `btl_auto_cecilia`, 8B14C) | 14 | 298 | group (window G; the ARM accessors open the ARMs' hits) |
| `btl_fastdrawhit.c` | 8009DFD8-8009EEB8 | done (from `btl_uppereffect`, 8CCB8) | 24 | 532 | group (window G) |
| `btl_enemyhit.c` | 8009EEB8-800A0D2C | done (from `btl_uppereffect`, 8CCB8) | 46 | 971 | group (window G) |
| `btl_guardianhit.c` | 800A0D2C-800A1778 | done (from `btl_uppereffect`, 8CCB8) | 8 | 274 | group (window G) |
| `btl_upperstart.c` | 800A1778-800A3620 | done (from `btl_uppereffect`, 8CCB8) | 35 | 923 | group (window G; entries, helpers, runner, starters) |
| `btl_uppereffect.c` | 800A3620-800A6510 | done (`btl_uppereffect`, 8CCB8) | 12 | 1280 | group (window G) |
| `menu_screen.c` | 800A6510-800A7318 | done (from `btl_uppereffect`, 8CCB8) | 7 | 425 | group (window G); of its cuts the best candidate for the proven one: the `.sbss` starts 8-aligned here (see "Done") |
| `game_save.c` | 800A7318-800A792C | done (from `menu_name`, 966F8) | 4 | 84 | unit boundary, position medium; not in the plan of lane 134 |
| `menu_name.c` | 800A792C-800A8890 | done (`menu_name`, 966F8) | 6 | 382 | EU |
| `menu_shop.c` | 800A8890-800AEC78 | `menu_shop` (97C70) | 36 | 2212 | proven |
| `menu_controller.c` | 800AEC78-800AF580 | done (`menu_controller`, 9E058) | 5 | 222 | unit boundary on `$gp` evidence, medium |
| `menu_map.c` | 800AF580-800AF9F4 | done (from `menu_controller`, 9E058, and `menu_saver`, 9EC7C) | 4 | 111 | unit boundary on `$gp` evidence, inside its window |
| `menu_saver.c` | 800AF9F4-800B02A0 | done (`menu_saver`, 9EC7C) | 5 | 218 | group |
| `menu_runners.c` | 800B02A0-800B065C | done (from `menu_saver`, 9EC7C) | 4 | 112 | EU; not in the plan of lane 134 |

**Large files that stay whole, because the bytes show one file:**
- `fld_player.c` (3570 lines): `Fld_Init` to `Fld_RunPlayer` (80030A14-800374A0+) reach the same `.sdata` words
  (800D25EC, 800D25FA, 800D25FC) through `$gp`. Only its last ±100 lines could be cut off, which gains nothing.
- `fld_script.c` (2530 lines): `Fld_ResetAreaMove` (8004BBC4) to `Fld_ScrOpenMenu` (8004EAF0) share 800D2630-800D2640
  through `$gp`. Its end stays at 80050BD4, the strongest boundary of the old `33EE8`.
- `btl_main.c` (2140 lines): the literals of `Btl_LoadFile`, `Btl_StackNums` and `Btl_PrintCamera` come before the jump
  tables of `Btl_GetFile` and later, so `Btl_GetFile` (8006760C) to `Btl_PrintCamera` (8006BE7C) are one file.
- `btl_unit.c` (2480 lines): a const of `Btl_GetMonsterAnimFrames` (800818DC) comes before the jump tables of
  `Btl_ShowMessage` and `Btl_ShowNum`.
- `menu_shop.c` (2210 lines): `$gp` statics are shared from 800A8D44 to 800AE974.
- `fld_effect.c` (1860 lines) and `game_spell.c` (1540 lines) are one group each: a table and its handlers.

**Small files that are kept, although they have few functions:** `fld_leaderanim.c` (one function of 350 lines with its
own `.data` tables of 0x634 bytes and its own `$gp` words), `btl_stateeffect.c`, `fld_program.c` and `menu_map.c` (each a
subject of its own between two files that are both about something else), and the files boot and opening link too
(`sys_init.c`, `sys_print.c`, `sys_lz.c`).

**Done.** What the split lanes found; "done" in the tables marks the same splits. A green gate shows that a cut is
possible, not that the original had it.

| old file | lane | new files (lines) | what the bytes said |
|---|---|---|---|
| `fld_actor` (281D4) | 135 | `fld_leaderanim` (376), `fld_actor` (917), `fld_actorstate` (1092) | Byte-exact at the first try. The common `actorCount` is reached through `$gp` from both `fld_actor` and `fld_actorstate`: both define it tentatively. Nothing else is shared as small data, no `static` crosses a cut. |
| `fld_effect` (2D704) | 135 | `fld_effect` (1891), `fld_ground` (676) | Byte-exact at the first try. No small data is shared: of the commons only `groundAhead` is `fld_ground`'s, reached through `$gp` there alone. The guards of `grappleRope` and `grappleStepZ` stay with `fld_effect`. |
| `fld_program` (1EE88), `fld_player` (1EEF4) | 135 | `fld_program` (167), `fld_party` (349), `fld_player` (3640) | Byte-exact at the first try. The commons divide well: `progRecs` and `currentRect` are `fld_program`'s alone, `startForce` `fld_party`'s; `leaderId`, `partySize` and `teleportPlace` are reached through `$gp` from both `fld_party` and `fld_player`, so both define them. No small data of `fld_player` is reached from the other two, not even absolutely. `Game_InitNewGame` (asm) also reaches `forcedEnemySkill` through `$gp`: its file must define that common once the function is C (it does since lane 138). **`fld_party` and `fld_player` joined again in lane 142 (`fld_player`, 3979): byte-exact; the three double definitions are gone.** |
| `fld_layer` (13CAC) | 135 | `sys_res` (440), `sys_pad` (413), `fld_layerinit` (673), `fld_layer` (1233), `fld_anim` (825), `gfx_fade` (340) | Byte-exact, once each `.sdata` word stood in the right file. The commons divide by file but for three: `scrollBounds` and `fldLayerCount` are reached through `$gp` from both `fld_layerinit` and `fld_layer`, `currentRect` from `fld_layerinit` and `gfx_fade`, so both define them. The two statics are `fld_anim`'s alone. The larger view of `scriptBlock` (decision R) is needed by `sys_res` only, for `Fld_Resume`. **`fld_layerinit` and `fld_layer` joined again in lane 142 (`fld_layer`, 1896): byte-exact; the two double definitions are gone.** |
| `fld_script` (33EE8) | 136 | `fld_contact` (499), `menu_list` (299), `game_item` (1080), `game_spell` (1553), `fld_tool` (437), `fld_script` (2576), `fld_expr` (1004) | Byte-exact at the first try, all six cuts. One small global crosses them: the common `partySize`, reached through `$gp` from `game_item`, `fld_script` and `fld_expr`, so all three define it. All thirteen tool counters are `fld_tool`'s alone, `levelCap` is `game_item`'s, the other commons `fld_script`'s; no part reaches absolutely what another reaches through `$gp`. The views follow their one user: `partyMenuRequest` (decision N) `fld_script`, `groundAhead` as an array (decision R) `game_item`. Nothing had to go to `game_tables.h`: no file but `game_item` uses `itemUseFn_t`, none but `game_spell` uses `spellFn_t` (which needs `btlUnit_t` besides). |
| `btl_draw` (6491C) | 137 | `btl_anim` (473), `btl_draw` (1118) | Byte-exact at the first try. No small global crosses the cut: the common `partySize` is `btl_anim`'s alone. The pointer view of `layerGlowCounts` (decision I) is needed by `btl_draw` only, for `Btl_AddLayer`. |
| `btl_camera` (6824C) | 137 | `btl_camera` (1101), `btl_shot` (1113) | Byte-exact at the first try. Neither part reaches a common through `$gp`; the three `static`s of the rings stay with `btl_camera`, their only user. `Btl_AngleTo`, undeclared on purpose (R25), has callers in both. |
| `btl_party` (712B4), `btl_monster` (74684) | 137 | `btl_party` (1493), `btl_monster` (1159) | Byte-exact at the first try: `Btl_RunPartyHandler` reaches no small data, so the bytes cannot tell its place. |
| `btl_turn` (5BA18), `btl_state` (62670) | 137 | `btl_model` (1027), `btl_turn` (1393), `btl_status` (322), `btl_target` (952), `btl_state` (1133) | Byte-exact at the first try, all five parts. One small global crosses the cuts: the common `partySize`, reached through `$gp` from every part, so all five define it. There is no `static`. `autoBattleFlags` keeps `btl_status` (absolute) and `btl_state` (`$gp`) apart: that is section 3's conflict, and it lies outside the new cuts. `btl_status` alone has small data of its own; `btl_target` has rodata but no data. |
| `btl_main` (55710) | 137 | `sys_meter` (351), `btl_main` (2264), `btl_util` (260) | Byte-exact at the first try. The commons divide completely: `meterHolds` and `meterPeaks` are `sys_meter`'s, all others `btl_main`'s. `btl_util` has no literal, no data and no small global. The literal "%d" of `Sys_DrawMeter` stands before `viewTurnSteps` in `.sdata`, so that definition follows the function. The handwritten drawers stay assembly at the head of `btl_main`. |
| `btl_enemycmd` (7D52C), `btl_menu` (7EDCC) | 138 | `btl_enemycmd` (445), `btl_itemcmd` (502), `btl_stateeffect` (168), `btl_menu` (1096) | Byte-exact at the first try. One small global crosses the cuts: the common `partySize`, reached through `$gp` from `btl_itemcmd`, `btl_stateeffect` and `btl_menu`, so those three define it; `btl_enemycmd` does not reach it and no longer defines it. `battleMenuRing` and the commons of the rings and the monsters' window are `btl_menu`'s alone. `btl_stateeffect` has no data and no rodata. |
| `btl_spellcmd` (7762C) | 138 | `btl_effect` (929), `btl_armcmd` (476), `btl_fastdrawcmd` (584), `btl_spellcmd` (1364) | Byte-exact, all three cuts. No small global crosses them and there is no `static`: each `.sdata`, `.sbss` and `.bss` variable has users in one part only. The command record `btlSkillCmd_t` and its two function types serve `armCmds` and `fastDrawCmds`, so they stand in `btl_local.h` now. |
| `btl_auto` (858BC), `btl_auto_jack` (8ACEC) | 138 | `btl_forcewin` (263), `btl_tmd` (370), `btl_ai` (545), `btl_auto` (646), `btl_auto_rudy` (534), `btl_auto_jack` (599) | Byte-exact at the first try, all cuts. No small global crosses them and there is no `static`: `tmdConv` is `btl_tmd`'s, `partySize` `btl_ai`'s, `rudyHealOrder` `btl_auto_rudy`'s. `jackHealOrder` is read absolutely by its own file (`Btl_JackAutoRecover`), as before. The `.data` definitions already stood in text order. `btl_auto` itself keeps `.data` only, `btl_tmd` no data at all. |
| `btl_auto_cecilia` (8B14C), `btl_uppereffect` (8CCB8) | 139 | `btl_auto_cecilia` (787), `btl_armhit` (320), `btl_fastdrawhit` (547), `btl_enemyhit` (982), `btl_guardianhit` (283), `btl_upperstart` (932), `btl_uppereffect` (1295), `menu_screen` (461) | Byte-exact at the first try, all seven cuts. One small global crosses them: the common `partySize`, reached through `$gp` from the four files of hits, so all four define it. Every `.data` table has users in one part only, no `static` and no literal is shared. `skillFn_t` (`btl_enemyhit`, `btl_guardianhit`) and `btlEffectArgs` with its type (`btl_upperstart`, `btl_uppereffect`, the overlays) stand in `btl_local.h` now. `effectLightColor` keeps `btlForceWinPanels`, the zero-length list at its address, in front of it. The unused word 800D2B24 now ends `btl_uppereffect`'s `.sbss`: asm (`btl_uppereffect_tail`), no static any more; see below. |
| `menu_controller` (9E058), `menu_saver` (9EC7C) | 140 | `menu_controller` (236), `menu_map` (120), `menu_saver` (232), `menu_runners` (123) | Byte-exact at the first try, both cuts of the plan and the one that EU shows (`menu_runners`). No word is shared through `$gp`: `screenPanelRect` keeps `menu_controller` (`$gp`) and `menu_map` (absolute) apart. `menu_map` is text only, `menu_saver` has only the common `saverWork`; the strings, the `.sdata` and the `.sbss` of the old `9EC7C` are all `menu_runners`'s. |
| `menu_skill` (4A38C) | 140 | `menu_item` (489), `menu_skill` (636) | Byte-exact at the first try. Two jump tables each. `itemWinEntries` is `menu_item`'s, the other commons `menu_skill`'s. "%2d" goes with `menu_item`, the other four strings with `menu_skill`; the only `.bss` is `skillWinPanels`. |
| `menu_window` (41554) | 140 | `menu_text` (1109), `menu_panel` (467), `menu_sprite` (373), `menu_window` (264), `menu_prim` (570) | Byte-exact at the first try, the three cuts of the plan and the one that EU shows (`menu_prim`). No word is shared through `$gp` and no `static` crosses a cut: `drawOt` and `drawPanel` and the primitive pools are `menu_prim`'s alone. All of the `.rodata` is `menu_text`'s, all of the `.data` `menu_panel`'s. `menu_window.h` stays the header of the five, with a section per file. |
| `btl_menu` (7EDCC) | 140 | `btl_menu` (811), `btl_monsterwin` (295) | A cut that EU shows; byte-exact at the first try. The `.sdata` is `btl_monsterwin`'s, the `.rodata` and `.bss` `btl_menu`'s; `.data` and `.sbss` divide in text order. No word is shared through `$gp`: only `btl_menu` reaches the common `partySize` that way. |
| `menu_name` (966F8) | 140 | `game_save` (95), `menu_name` (407) | A cut that EU shows; byte-exact at the first try. `game_save` has no data but the common `saveBlock`. The other objects it restores (`workBuffer`, `savedMap`, `gameFlags`) are reached absolutely; their `extern` is in `game_save.h`. |
| `title_main` (3B9C, OPENING.EXE) | 140 | `title_main` (1046), `movie_play` (328) | Byte-exact at the first try. The halves share no word, through `$gp` or otherwise. `movieEnds` stands at the player's subject but only `Movie_Start` reads it, so it stays with `title_main`. `StrWidth` and `StrHeight` close the `.sdata`; `Rewind_Switch` is all of the `.sbss`; the frame buffers (`vlcbuf0` ..) follow `tonedClut` in the `.bss`. |

**The gap at 800D2B24 and what it says of the cut `btl_uppereffect | menu_screen` (lane 139).** The old file's `.sbss`
held `effectLightColor` (800D2B20), 4 bytes nothing reads, and `screenReenter` (800D2B28).
- *US.* Objects start their `.sbss` 8-aligned, and most files here end theirs with 4 such bytes (800D29D4, 800D2A24,
  800D2A54, 800D2A7C, 800D2A8C, 800D2AAC, 800D2B1C, 800D2B2C). 800D2B24 is exactly the fill in front of an object that
  starts at 800D2B28, so the gap speaks for the cut. It is no proof: three such gaps lie inside a present file (800D2A34
  `btl_main`, 800D2AB4 `btl_monster`, 800D2B14 `btl_memberwin`).
- *EU.* The same order and the same gap: the colour at 800D2D58, 4 unread bytes, the flag at 800D2D60, 8-aligned, with
  `menu_screen`'s commons (`saveSlot`, `saveCard`, `screenDepth`) right behind it. Colour before flag is the order of one
  file and equally that of two files in link order: no evidence against the cut.

So of the seven cuts in window G this one is the best candidate for the proven boundary.

**EU's object layout: the rule, its test and what it shows (lanes 139 and 140).** EU's linker lays out `.sbss` and
`.bss` object by object, in link order, each object 8-aligned: first its statics, then the commons it is the first to
define, in an order that depends on their names (US's order of the same commons). US puts all commons together, in
`rest_sbss`/`rest_bss`. The layout is read by pairing EU's data accesses with US's in functions with the same sequence
of them. So a new object starts
- (a) where a static follows a common;
- (b) where the order of the commons goes back;
- (c) weaker: at an 8-aligned common of at most 4 bytes behind a gap that no unplaced common of US can fill.

A common belongs to the *first* file that defines it, whether or not that file uses it (`menuListShown` stands in
`menu_window`'s run, which does not use it).

*The test (lane 140).*
- **Alignment.** The rule forces 30 boundaries in EU's `.sbss`, and all lie at an 8-aligned address (one after
  correcting its pairing); of the 313 paired words only 158 do, so by chance that is about 1 in 10^9. In `.bss` 32 of
  34 do; the other two are errors of the pairing.
- **Known files.** No forced boundary lies inside a file that boot or opening proves to be one (`cd_file`, `gfx_vram`,
  `snd_driver`, `sys_print`, `sys_lz`). In every file with both kinds the statics come first.
- **Library objects**, whose boundaries are known: mouse|pad (8012F9B0), pad|patch (8012F9E0), libcd's cdread2|iso9660
  (801313A0) and libsnd's ss*|ut*/vm* (80134840) each start a new run at an 8-aligned address, ascending inside.
- **OPENING.EXE.** Its commons lie in the order of its files: title, movie, `snd_driver`, `cd_file`, `sys_lz`,
  `gfx_vram`, each run 8-aligned (80177188, 80177190, 80177198, 801771D8, 80177200): the known boundaries of the
  shared files.

The rule holds, with one limit: it finds only boundaries between files whose own data shows the step. Where a file has
no such data, or the names happen to ascend across the cut, EU says nothing.

*The four cuts it added* (lane 140; the plan did not have them). All four were byte-exact at the first try:

| cut | EU: the commons, then the static | remarks |
|---|---|---|
| `menu_window`, `menu_prim` 80056C38 | `menuListShown`, `windowStackDepth`; `drawOt` (800D2A78). `.bss`: `windowOrder`; `textSprtPool` (80120D88) | US allows any place from behind `Menu_WindowCovers` (80056B0C) to `Menu_BeginFrame` (8005708C); by subject the pools' set-up, `Menu_InitPrimPools` |
| `btl_menu`, `btl_monsterwin` 80092928 | `battleMenuRing` (800D2D0C); `monsterWinCount` (800D2D18) | also the first place section 3 allows for the boundary that `btl_partywin`'s jump table proves. So nothing proves `btl_partywin`'s start (80093404) any more: the two windows may have been one file |
| `game_save`, `menu_name` 800A792C | `saveBlock` (800D2D70); `namePage` (800D2D78). `.bss`: `menu_screen`'s commons; `nameLetterPanel` (8012F628) | open: whether `game_save` is a file or the end of `menu_screen` |
| `menu_saver`, `menu_runners` 800B02A0 | `saverWork` (800D2DB8); `bestRunners` (800D2DC0) | - |

*Cuts of the plan it confirms:* `menu_text | menu_panel`, `menu_panel | menu_sprite`, `menu_sprite | menu_window` (the
commons go back at each), `title_main | movie_play` (`Rewind_Switch`, 80177188, and `vlcbuf0`, 80184240, are statics
behind the title's commons), and of the earlier lanes `sys_res | sys_pad`, `sys_pad | fld_layer`, `fld_layer |
fld_anim`, `fld_anim | gfx_fade`, `fld_effect | fld_ground`, `fld_tool | fld_script`, `sys_meter | btl_main`,
`btl_armcmd | btl_fastdrawcmd`, `btl_fastdrawcmd | btl_spellcmd`. Weakly, by (c): `menu_item | menu_skill` (a gap of 4
bytes between `itemWinEntries`, 800D2AB0, and `skillWinEntries`, 800D2AB8).

*Cuts it contradicts.* In both, one ascending run without a gap holds the commons of the two files mixed. So they were
one file, or the first file also defined commons it does not use. The user chose the first reading (2026-12-22):
- `fld_party | fld_player` (cut in lane 135, joined again as `fld_player` in lane 142): `startForce` and `forcedEnemySkill`, which `fld_party` uses, stand among
  `fldRunning`, `dropTimer`, `dashMaxSpeed`, `toolRequest` (800D2978-800D29A4), which only the player's part uses.
- `fld_layerinit | fld_layer` (cut in lane 135, joined again as `fld_layer` in lane 142): `layerTileSize` (800D2941),
  which only the drawing uses, stands between `bgB` and `bgG` of the set-up; in `.bss` the run from `layerPoints` to `layerUpperStarts` mixes them too.

*It says nothing* of `menu_controller | menu_map` (one ascending run), `menu_map | menu_saver` (it has no data), the
cuts of the old `33EE8` before `fld_tool`, `fld_actor | fld_actorstate`, the cuts of the old `5BA18` and most of
window G.

*Further leads* (not followed):
- `menu_main | menu_party` probably lies later, behind `Menu_RunPartyMenu` (8005A164): `partyMenuChars` opens
  `menu_main`'s run, and `partyWinPanels` starts a new object.
- There is an object boundary among `fld_leaderanim`, `fld_actor` and `fld_actorstate`: the run that starts with
  `actorShadow` (8010F938) goes back behind `D_801202B0` (8010F918).
- Owners of commons and statics: `menu_screen` is the first to define `startChoice`, `startChar`, `saveSlot`,
  `saveCard`, `screenDepth`, `screenStack`; `menu_controller` `screenPanel`; `ropeLines` (800D3070, now in
  `rest_sbss`) is a `.bss` static of `fld_anim`; `btl_party`'s `.sbss` in US probably starts at 800D2A98, not
  800D2A9C.

**Open lead (lane 139).** `screenArgs` probably starts at 800DD458, not 800DD454: EU's starts 8-aligned (8012F3F0) and has
4 entries (0x10 bytes), so 800DD454 would be fill and the source would index `screenArgs[screenDepth - 1]`. The same for
`screenStack` (801136B0 instead of 801136AC). Not tried: it changes code inside functions.

**What may stop a planned split.** Every split has these in common: a data subsegment that is still asm (`data`, `sdata`,
`sbss`, `bss` in `config/main.yaml`) is cut by address there; one in C (`.data`, ...) needs its definitions moved to the
right file, in retail order. The guard macros above the `#include` lines (`*_AS_*`, `*_UNPROTOTYPED`) belong in the new
file that needs them, not in both. A global that both halves define tentatively now is a common of one of them; the other
gets the header's `extern`, and its accesses must stay `$gp` or absolute as in retail. The header splits with the file.
The byte gate decides. Per split:

| present file | what to watch |
|---|---|
| `fld_layer` (13CAC), done | The `.sdata` in C: 800D25AC-800D25DC is `sys_res`'s, 800D25E0 `sys_pad`'s. `.sbss` in C: `ropePending`, `ropeDepth` go to `fld_anim`, with the asm tail (now `fld_anim_tail`) behind them. `.rodata`: all of it is `sys_res`'s. Asm `.data`: `sys_pad` up to 800C7714, then `fld_anim`. |
| `fld_player` (1EEF4), `fld_program` (1EE88), done | The `.rodata`, `.data` and `.sdata` are all `fld_player`'s, so `fld_program` (and `fld_party`, until lane 142) are text only. Both reach some globals absolutely that `fld_player` reaches through `$gp`: check that no definition moves with them. |
| `fld_actor` (281D4), done | `fld_leaderanim` takes the `.rodata`, all of the `.sdata` and 0x634 bytes of the `.data`; the rest of the `.data` follows the text (800C7D60 `fld_actor`, 800C7DB8 `fld_actorstate`). |
| `fld_effect` (2D704), done | One jump table each (800115C0, 800115E8), both 8-aligned, no pad between them; `.data` from 800C7F64 is `fld_ground`'s. |
| `fld_script` (33EE8), done | Seven files. `.sdata` in C: 800D2620-24 `fld_contact`, 800D2628-2C `game_item`, 800D2630-40 `fld_script`. Jump tables: 800115FC `fld_tool`, the rest `fld_script` (from 8001162C). `.data` is asm and follows the text. The static inline `Fld_ActorDefFlagOff` stands in `fld_tool`'s range. `game_item` and `game_spell` share no handler type after all: each has its own. |
| `menu_window` (41554), done | `.sdata` in C, contiguous per file (800D2644, 800D2658, 800D265C, 800D2660, 800D2664). All of the `.data` is `menu_panel`'s, all of the `.sbss` `menu_prim`'s. `.bss`: 800D30B0-800D5F30 `menu_panel`, the rest `menu_prim`. The file has no header of its own: its prototypes stand in `menu_window.h`, which stays the header of all five. |
| `menu_skill` (4A38C), done | `.data` and `.sdata` in C, both contiguous. The string copies agree: "%2d" is `menu_item`'s, the other four `menu_skill`'s. |
| `btl_main` (55710), done | `.data` and `.sdata` in C: `sys_meter`'s part is the first 0x50 and 8 bytes. `btl_util` has no data. The guards `LAYER_GLOW_COUNTS_AS_POINTER` (`btl_main`) and `FUNC_800647A0_UNPROTOTYPED` (`sys_meter`: `Fld_DrawModeChars`) part company. |
| `btl_turn` (5BA18), `btl_state` (62670), done | `.sdata` and `.sbss` are `btl_status`'s only. The asm `.data` follows the text. `Btl_StateStart` has no data of its own; its table stands in `btl_anim`'s `.data` range (open point 12 in AGENTS.md). |
| `btl_draw` (6491C), done | The static inlines `Btl_DrawModelLayer` and `Btl_DrawModelPolys` stay with `btl_draw`. `.data` from 800C9064 is `btl_draw`'s. |
| `btl_camera` (6824C), done | `.sbss` in C (the `ring*` statics) stays with `btl_camera`, with the asm tail. All of the `.rodata` is `btl_shot`'s. |
| `btl_monster` (74684), done | `Btl_RunPartyHandler` and `partyHandlers` (800C957C-800C95D4) move to `btl_party`, behind its own `.data`. |
| `btl_spellcmd` (7762C), done | `.sdata` in C and contiguous (800D2880, 800D2884, 800D2894). `.sbss`: 800D2AD0-D7 `btl_fastdrawcmd`, 800D2AD8-DF `btl_spellcmd`. `.rodata`: two MATRIX initialisers of `btl_effect` (8001ECCC, 8001ECEC) end at `btl_armcmd`'s table, no pad. |
| `btl_enemycmd` (7D52C), `btl_menu` (7EDCC), done | `btl_itemcmd` is the tail of one and the head of the other: 7D52C's `.data` is all `btl_enemycmd`'s, 7EDCC's up to 800CA2F4 is `btl_itemcmd`'s. All other data is `btl_menu`'s. |
| `btl_auto` (858BC), `btl_auto_jack` (8ACEC), done | `.data` in C, in text order, for six files. `.sdata`: 800D28C0-C4 `btl_auto_rudy`, 800D28C8 `btl_auto_jack`. `.bss` 800DD430 is `btl_ai`'s. `FUNC_8007EA84_UNPROTOTYPED` goes to `btl_forcewin`. |
| `btl_auto_cecilia` (8B14C), `btl_uppereffect` (8CCB8), done | Seven files. The four ARM accessors move from 8B14C to `btl_armhit`; they have no data. `.sbss` in C: `effectLightColor` is `btl_uppereffect`'s, `screenReenter` `menu_screen`'s. The unused 4 bytes between them (decision U) then lie at the end of a file, where the rule is asm, not a static: take the label's reason along. `.sdata`: 800D28D8-DB `btl_fastdrawhit`, from 800D28DC `menu_screen`. All of the `.rodata` is `menu_screen`'s. |
| `menu_controller` (9E058), `menu_saver` (9EC7C), done | `menu_map` is text only (four functions, from both). `menu_controller` reaches 800D29B4-BA through `$gp`, the others absolutely. |

**The other programs.** All stay one to one, except OPENING.EXE's `title_main.c`: its movie player and movies (from
80145498) are `movie_play.c` since lane 140, a cut that EU proves. The battle overlays and the map programs stay one
file per program, plus `map_common.c`: up to 2560 lines (`btl_fx_fastdraw2.c`), and no boundary shows inside them.

**The split lanes, in order; all are done.** One worker each; a lane splits one present file at a time, and commits after each green
gate.

| lane | present files | new files | risk |
|---|---|---|---|
| field 1, done (lane 135) | `fld_layer` (13CAC); `fld_program` + `fld_player` (1EE88, 1EEF4) | `sys_res`, `sys_pad`, `fld_layerinit`, `fld_anim`, `gfx_fade`; `fld_party` (`fld_layerinit` and `fld_party` joined with their neighbours again in lane 142) | medium: 13CAC's small data in C |
| field 2, done (lane 135) | `fld_actor` (281D4); `fld_effect` (2D704) | `fld_leaderanim`, `fld_actorstate`; `fld_ground` | low |
| field 3, done (lane 136) | `fld_script` (33EE8) | `fld_contact`, `menu_list`, `game_item`, `game_spell`, `fld_tool`, `fld_expr` | medium: seven files, a large header |
| battle 1, done (lane 137) | `btl_main` (55710); `btl_turn` + `btl_state` (5BA18, 62670) | `sys_meter`, `btl_util`; `btl_model`, `btl_status`, `btl_target` | medium: 55710's data in C |
| battle 2, done (lane 137) | `btl_draw` (6491C); `btl_camera` (6824C); `btl_party` + `btl_monster` (712B4, 74684) | `btl_anim`; `btl_shot`; none (one function moves) | low |
| battle 3, done (lane 138) | `btl_spellcmd` (7762C); `btl_enemycmd` + `btl_menu` (7D52C, 7EDCC) | `btl_effect`, `btl_armcmd`, `btl_fastdrawcmd`; `btl_itemcmd`, `btl_stateeffect` | medium: `.sbss` and `.bss` runs |
| battle 4, done (lane 138) | `btl_auto` + `btl_auto_jack` (858BC, 8ACEC) | `btl_forcewin`, `btl_tmd`, `btl_ai`, `btl_auto_rudy` | medium: `.data` in C for six files |
| battle 5, done (lane 139) | `btl_auto_cecilia` + `btl_uppereffect` (8B14C, 8CCB8) | `btl_armhit`, `btl_fastdrawhit`, `btl_enemyhit`, `btl_guardianhit`, `btl_upperstart`, `menu_screen` | highest: `.sbss` in C with decision U's gap |
| menus, done (lane 140) | `menu_window` (41554); `menu_skill` (4A38C); `menu_controller` + `menu_saver` (9E058, 9EC7C) | `menu_text`, `menu_panel`, `menu_sprite`; `menu_item`; `menu_map` | medium: 41554's cuts are a reading, which EU's `.sbss` supports |
| system, done (lane 140) | OPENING.EXE's `title_main` (3B9C) | `movie_play` | low |
| EU's boundaries, done (lane 140) | `menu_window`; `btl_menu`; `menu_name`; `menu_saver` | `menu_prim`; `btl_monsterwin`; `game_save`; `menu_runners` | low |

## 12. Conversion table: the old and new unit names (lane 134, 2026-12-22)

Until this lane a unit was called after the file offset of its text (R7: a placeholder). The older notes in AGENTS.md,
`reports/overlays.md` and sections 8 and 10 here, the commit messages and the lane reports use those names. A header has
the name of its unit (`include/<module>/<unit>.h`), and so has the asm (`asm/<module>/nonmatchings/<unit>/`).

**Split since:** an old name below then stands for several files (section 11, "Done"). `281D4`: `fld_leaderanim`,
`fld_actor`, `fld_actorstate`. `2D704`: `fld_effect`, `fld_ground`. `1EE88` and `1EEF4`: `fld_program`,
`fld_player` (and `fld_party` in lanes 135 to 141). `13CAC`: `sys_res`, `sys_pad`, `fld_layer`
(and `fld_layerinit` in lanes 135 to 141), `fld_anim`, `gfx_fade`. `33EE8`:
`fld_contact`, `menu_list`, `game_item`, `game_spell`, `fld_tool`, `fld_script`, `fld_expr`. `55710`: `sys_meter`,
`btl_main`, `btl_util`. `5BA18`: `btl_model`, `btl_turn`, `btl_status`, `btl_target` and the first function of
`btl_state`. `6491C`: `btl_anim`, `btl_draw`. `6824C`: `btl_camera`, `btl_shot`. `74684`: `btl_monster` and the last
function of `btl_party`. `7762C`: `btl_effect`, `btl_armcmd`, `btl_fastdrawcmd`, `btl_spellcmd`. `7D52C`:
`btl_enemycmd` and the start of `btl_itemcmd`. `7EDCC`: the rest of `btl_itemcmd`, `btl_stateeffect`, `btl_menu`,
`btl_monsterwin`. `858BC`: `btl_forcewin`, `btl_tmd`, `btl_ai`, `btl_auto`, `btl_auto_rudy` and the first half of
`btl_auto_jack`; `8ACEC`: its second half. `41554`: `menu_text`, `menu_panel`, `menu_sprite`, `menu_window`,
`menu_prim`. `4A38C`: `menu_item`, `menu_skill`. `966F8`: `game_save`, `menu_name`. `9E058`: `menu_controller` and the
first function of `menu_map`. `9EC7C`: the rest of `menu_map`, `menu_saver`, `menu_runners`. OPENING.EXE's `3B9C`:
`title_main`, `movie_play`.

**WILDARMS.EXE** (`src/main/`). Three old names were not the offset the text starts at: 515FC (0x514EC), 7762C (0x76BC8)
and 858BC (0x8586C).

| old | new | old | new | old | new |
|---|---|---|---|---|---|
| `10770` | `sys_main` | `4A38C` | `menu_skill` | `712B4` | `btl_party` |
| `11BCC` | `sys_init` | `4C9D8` | `menu_equip` | `74684` | `btl_monster` |
| `11D28` | `gfx_screen` | `4E220` | `menu_status` | `7762C` | `btl_spellcmd` |
| `123A8` | `cd_file` | `4F968` | `menu_optionpage` | `7D52C` | `btl_enemycmd` |
| `12B34` | `fld_load` | `515FC` | `menu_tools` | `7EDCC` | `btl_menu` |
| `13CAC` | `fld_layer` | `51BE4` | `snd_driver` | `827E4` | `btl_partywin` |
| `1E30C` | `gfx_vram` | `53710` | `sys_print` | `83188` | `btl_memberwin` |
| `1EE88` | `fld_program` | `53D38` | `sys_lz` | `858BC` | `btl_auto` |
| `1EEF4` | `fld_player` | `546B4` | `fld_encounter` | `8ACEC` | `btl_auto_jack` |
| `281D4` | `fld_actor` | `55710` | `btl_main` | `8B14C` | `btl_auto_cecilia` |
| `2D704` | `fld_effect` | `5BA18` | `btl_turn` | `8CCB8` | `btl_uppereffect` |
| `33EE8` | `fld_script` | `62670` | `btl_state` | `966F8` | `menu_name` |
| `41554` | `menu_window` | `6491C` | `btl_draw` | `97C70` | `menu_shop` |
| `472B0` | `menu_main` | `6824C` | `btl_camera` | `9E058` | `menu_controller` |
| `48D0C` | `menu_party` | `6C9EC` | `btl_unit` | `9EC7C` | `menu_saver` |

**SCUS_946.08, OPENING.EXE and UT0.OVR** (`src/boot/`, `src/opening/`, `src/ut0/`; the units they share with WILDARMS.EXE
are the ones above)

| module | old | new |
|---|---|---|
| boot | `8F70` | `boot_main` |
| opening | `3B9C` | `title_main` |
| ut0 | `9AC` | `card_events` |
| ut0 | `20A0` | `card_files` |
| ut0 | `5A48` | `card_savescreen` |
| ut0 | `8794` | `card_save` |
| ut0 | `9E5C` | `menu_editor` |

**The battle overlays** (`src/cdef00/` .. `src/cdgd20/`): the skills an overlay serves (`btl_fx_*`; "ally" and "foe" are
the spells on the party and on the enemies) and the rune whose Guardian it summons (`btl_guardian_*`)

| module | old | new | module | old | new |
|---|---|---|---|---|---|
| cdef00 | `70` | `btl_fx_arm1` | cdgd04 | `1C` | `btl_guardian_thunder` |
| cdef01 | `8C` | `btl_fx_arm2` | cdgd05 | `1C` | `btl_guardian_summit` |
| cdef02 | `AC` | `btl_fx_fastdraw1` | cdgd06 | `1C` | `btl_guardian_flash` |
| cdef03 | `D4` | `btl_fx_fastdraw2` | cdgd07 | `1C` | `btl_guardian_death` |
| cdef04 | `0` | `btl_fx_force` | cdgd08 | `1C` | `btl_guardian_triton` |
| cdef05 | `0` | `btl_fx_enemy` | cdgd09 | `1C` | `btl_guardian_saint` |
| cdef06 | `0` | `btl_fx_item` | cdgd10 | `1C` | `btl_guardian_heavens` |
| cdef07 | `0` | `btl_fx_ally1` | cdgd11 | `1C` | `btl_guardian_ice` |
| cdef08 | `C4` | `btl_fx_foe1` | cdgd12 | `20` | `btl_guardian_chrono` |
| cdef08 | `30AC` | `btl_fx_dispell` | cdgd13 | `20` | `btl_guardian_star` |
| cdef09 | `54` | `btl_fx_foe2` | cdgd14 | `1C` | `btl_guardian_sword` |
| cdef10 | `0` | `btl_fx_ally2` | cdgd15 | `1C` | `btl_guardian_castle` |
| cdef11 | `24` | `btl_fx_foe3` | cdgd16 | `1C` | `btl_guardian_life` |
| cdef12 | `0` | `btl_fx_foe4` | cdgd17 | `1C` | `btl_guardian_hades` |
| cdgd00 | `1C` | `btl_guardian_earth` | cdgd18 | `1C` | `btl_guardian_love` |
| cdgd01 | `20` | `btl_guardian_water` | cdgd19 | `1C` | `btl_guardian_courage` |
| cdgd02 | `1C` | `btl_guardian_fire` | cdgd20 | `1C` | `btl_guardian_hope` |
| cdgd03 | `1C` | `btl_guardian_wind` |  |  |  |

**The map programs** (`src/cdstg000/` .. `src/cdstg127/`; there is no program 25): the map number and its place
(`reports/overlays.md`, section 6, "The places"); the number alone where the scripts give no place of its own. The unit
every program links last is `src/cdstg000/map_common.c`.

| module | old | new | module | old | new |
|---|---|---|---|---|---|
| cdstg000 | `E03C` | `map_000_filgaia` | cdstg064 | `AE40` | `map_064_arctica_castle` |
| cdstg000 | `103D0` | `map_common` | cdstg065 | `A800` | `map_065_gate_generator` |
| cdstg001 | `4C98` | `map_001_elw_world` | cdstg066 | `AAD0` | `map_066_ka_dingel` |
| cdstg002 | `E844` | `map_002_surf_village` | cdstg067 | `1058C` | `map_067_malduke` |
| cdstg003 | `CBAC` | `map_003_curan_abbey` | cdstg068 | `49C0` | `map_068_gate_generator` |
| cdstg004 | `F450` | `map_004_adlehyde` | cdstg069 | `E790` | `map_069_malduke` |
| cdstg005 | `DFF4` | `map_005_adlehyde` | cdstg070 | `D6A0` | `map_070_the_abyss` |
| cdstg006 | `E9C8` | `map_006_adlehyde_castle` | cdstg071 | `E4E4` | `map_071_malduke` |
| cdstg007 | `A26C` | `map_007_milama_village` | cdstg072 | `DF14` | `map_072_malduke` |
| cdstg008 | `9570` | `map_008_baskar_village` | cdstg073 | `F068` | `map_073_malduke` |
| cdstg009 | `9CF8` | `map_009_port_timney` | cdstg074 | `6974` | `map_074` |
| cdstg010 | `5AB4` | `map_010_timney_harbor` | cdstg075 | `3A00` | `map_075` |
| cdstg011 | `C9DC` | `map_011_saint_centour` | cdstg076 | `4C58` | `map_076` |
| cdstg012 | `B918` | `map_012_ship_graveyard` | cdstg077 | `3C94` | `map_077` |
| cdstg013 | `BC58` | `map_013_rosetta_town` | cdstg078 | `A748` | `map_078` |
| cdstg014 | `C528` | `map_014_court_seim` | cdstg079 | `5CC4` | `map_079_seal` |
| cdstg015 | `73DC` | `map_015_tarjon_village` | cdstg080 | `50C4` | `map_080` |
| cdstg016 | `AC48` | `map_016_vassims_lab` | cdstg081 | `65F4` | `map_081_fallen_photosphere` |
| cdstg017 | `CB3C` | `map_017_ancient_arena` | cdstg082 | `67E8` | `map_082` |
| cdstg018 | `4C34` | `map_018_elw_pyramid` | cdstg083 | `3B24` | `map_083_adlehyde_sky` |
| cdstg019 | `D62C` | `map_019_sealed_library` | cdstg084 | `5E84` | `map_084` |
| cdstg020 | `D04C` | `map_020_curan_abbey` | cdstg085 | `4868` | `map_085` |
| cdstg021 | `5728` | `map_021_isolated_guild` | cdstg086 | `8FAC` | `map_086_gate_generator` |
| cdstg022 | `589C` | `map_022_isolated_guild` | cdstg087 | `755C` | `map_087_court_seim` |
| cdstg023 | `729C` | `map_023_adlehyde` | cdstg088 | `3F18` | `map_088` |
| cdstg024 | `8E58` | `map_024_forest_mound` | cdstg089 | `5F98` | `map_089_bartholomews_ship` |
| cdstg026 | `8F34` | `map_026_graveyard_docks` | cdstg090 | `5778` | `map_090` |
| cdstg027 | `E8D8` | `map_027_adlehyde` | cdstg091 | `5200` | `map_091` |
| cdstg028 | `C840` | `map_028_adlehyde_castle` | cdstg092 | `3D48` | `map_092` |
| cdstg029 | `F508` | `map_029_adlehyde` | cdstg093 | `9A2C` | `map_093` |
| cdstg030 | `E420` | `map_030_adlehyde` | cdstg094 | `6F68` | `map_094` |
| cdstg031 | `D5E8` | `map_031_adlehyde` | cdstg095 | `7650` | `map_095` |
| cdstg032 | `E554` | `map_032_adlehyde` | cdstg096 | `79A4` | `map_096` |
| cdstg033 | `ED7C` | `map_033_adlehyde` | cdstg097 | `620C` | `map_097` |
| cdstg034 | `C1F8` | `map_034_sacred_shrine` | cdstg098 | `8C5C` | `map_098_vassims_lab` |
| cdstg035 | `B5AC` | `map_035_berry_cave` | cdstg099 | `638C` | `map_099_bartholomews_ship` |
| cdstg036 | `CA10` | `map_036_memory_temple` | cdstg100 | `9354` | `map_100` |
| cdstg037 | `E93C` | `map_037_lolithias_tomb` | cdstg101 | `6E00` | `map_101` |
| cdstg038 | `83FC` | `map_038_mountain_pass` | cdstg102 | `77F8` | `map_102` |
| cdstg039 | `94EC` | `map_039_secret_passage` | cdstg103 | `6BFC` | `map_103` |
| cdstg040 | `EB6C` | `map_040_guardian_shrine` | cdstg104 | `6D84` | `map_104` |
| cdstg041 | `9290` | `map_041_mount_zenom` | cdstg105 | `A4FC` | `map_105_adlehyde_ruins` |
| cdstg042 | `A65C` | `map_042_maze_of_death` | cdstg106 | `98B4` | `map_106_pandemonium` |
| cdstg043 | `B820` | `map_043_sweet_candy` | cdstg107 | `706C` | `map_107` |
| cdstg044 | `AB64` | `map_044_cage_tower` | cdstg108 | `5B7C` | `map_108_fallen_photosphere` |
| cdstg045 | `7CF0` | `map_045_sand_river` | cdstg109 | `7060` | `map_109_vassims_lab` |
| cdstg046 | `9B60` | `map_046_pleasing_garden` | cdstg110 | `893C` | `map_110_forgotten_ruins` |
| cdstg047 | `A89C` | `map_047_ghost_ship` | cdstg111 | `9D94` | `map_111_illusion_temple` |
| cdstg048 | `99C8` | `map_048_volcannon_trap` | cdstg112 | `9AC4` | `map_112_deserted_island` |
| cdstg049 | `B2F8` | `map_049_tripillar` | cdstg113 | `9AD4` | `map_113_ancient_altar` |
| cdstg050 | `B988` | `map_050_giants_cradle` | cdstg114 | `9AEC` | `map_114_snow_ravine` |
| cdstg050 | `C988` | `map_050_giants_cradle_main` | cdstg115 | `9A74` | `map_115_photosphere` |
| cdstg051 | `CCB8` | `map_051_epitaph_sea` | cdstg116 | `C4E8` | `map_116_adlehyde_castle` |
| cdstg052 | `B658` | `map_052_sacred_shrine` | cdstg117 | `C72C` | `map_117_adlehyde` |
| cdstg053 | `AA5C` | `map_053_photosphere` | cdstg118 | `76AC` | `map_118_berry_cave` |
| cdstg054 | `AF4C` | `map_054_dragon_shrine` | cdstg119 | `C110` | `map_119_lolithias_tomb` |
| cdstg055 | `76AC` | `map_055_wandering_isle` | cdstg120 | `88FC` | `map_120_malduke` |
| cdstg056 | `C008` | `map_056_dead_sanctuary` | cdstg121 | `8848` | `map_121_sweet_candy` |
| cdstg057 | `ACD4` | `map_057_demons_lab` | cdstg122 | `9E20` | `map_122_cage_tower` |
| cdstg058 | `9718` | `map_058_gate_generator` | cdstg123 | `C158` | `map_123_arctica_castle` |
| cdstg059 | `5AA4` | `map_059_forest_prison` | cdstg124 | `BBC8` | `map_124_volcannon_trap` |
| cdstg060 | `B560` | `map_060_de_le_metalica` | cdstg125 | `73D8` | `map_125_malduke` |
| cdstg061 | `A6A0` | `map_061_geminis_corpse` | cdstg126 | `7E74` | `map_126_geminis_corpse` |
| cdstg062 | `9510` | `map_062_heaven_corridor` | cdstg127 | `96A0` | `map_127` |
| cdstg063 | `D43C` | `map_063_pandemonium` |  |  |  |
