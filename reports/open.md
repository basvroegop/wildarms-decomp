# The open functions

The functions whose C does not count as matched: 37 stand in the source as `INCLUDE_ASM` with their C under `#ifdef
NON_MATCHING`, and boot's `main` is C that fails a rule (`MATCH-PENDING`). **All 38 have complete C, and for all of them
`make equiv` finds no difference with retail's code.** What that is worth, and what it cannot show, stands below the
table. State of 2026-12-22 (lane 142, which matched 28 of the 66 that were open).

- **Bytes:** the size in retail.
- **US off:** words that differ under GCC 2.7.2, by position as `make diff` counts them, and in brackets what is left
  once the two are aligned. 0: byte-exact, but a rule or a review holds it back.
- **EU off:** words that differ (aligned) from the EU release under its own compiler (`make why`). 0: exact; "frame":
  only stack offsets differ; "-": the EU program is the same as the US one, or was only relinked, so there is no
  second answer. Large numbers beside a small US number mean that the EU source changed.
- **The wall:** why the bytes do not match, in a few words; the notes above each draft have the details.
- **Behaviour:** the verdict of `make equiv` and the number of finished runs.
- **Coverage:** retail's instructions and branch sides that those runs went through ("all": every one of both). What
  the others leave out is listed after the table.

| Module | Function | File | Bytes | US off | EU off | The wall | Behaviour, runs | Coverage |
|---|---|---|---|---|---|---|---|---|
| main | `Btl_CalcDamage` | `btl_turn.c` | 1140 | 58 (58) | 34 | registers: value, kind and unit rotate (value is unset on one path; 1300 forms tried) | equal, 830 | 283/284, 48/50 |
| main | `Btl_MonsterReact` | `btl_monster.c` | 844 | 2 (2) | 2 | 2 words: a constant -1 in $v0, retail $a2; exact in both when it goes through the parameter `obj` (R30, the user's decision) | equal, 842 | all |
| main | `Btl_UseItem` | `game_item.c` | 220 | 8 (8) | frame | frame only: 0x20 unread bytes of no known type | equal, 753 | all |
| main | `Fld_DrawLayer` | `fld_layer.c` | 2972 | 17 (16) | 16 | registers: 16 words | equal, 1011 | 743/743, 81/82 |
| main | `Fld_EffectPGlove` | `fld_effect.c` | 1104 | 0 | 0 | none: byte-exact, but only with a flag that means nothing (R17) | equal, 892 | all |
| main | `Fld_MoveLeader` | `fld_player.c` | 2468 | 46 (46) | 43 | registers: pl and x swapped (priorities 0.228 and 0.237) | equal, 1428 | all |
| main | `Game_TestFlag` | `fld_expr.c` | 68 | 0 | 1 | none: byte-exact, but only with two locals that steer the compiler (R17) | equal, 753 | all |
| main | `Menu_MoveCursor` | `menu_main.c` | 1208 | 18 (17) | 17 | registers: scroll and step swapped in the page keys (180 forms tried) | equal, 911 | 292/293, 89/90 |
| main | `Menu_OptionPageUpdate` | `menu_optionpage.c` | 2300 | 7 (5) | 193 | the first test: sel's sign extension split over the branch; exact when that is written out by hand (R17) | equal, 1500 | all |
| main | `Spell_Heal` | `game_spell.c` | 872 | 23 (22) | 25 | registers: slot and first swapped; the loop's one off (1400 forms tried) | equal, 1500 | 218/218, 49/50 |
| main | `Sys_ExecOpening` | `sys_res.c` | 488 | 6 (6) | frame | frame only: 0x68 unread bytes of no known type | equal, 751 | 96/120, 11/14 |
| main | `Sys_InitMeter` | `sys_meter.c` | 388 | 0 | 1 | none: byte-exact, but only with address arithmetic (R4) | equal, 751 | all |
| boot | `main` | `boot_main.c` | 3016 | 0 | 391 | none: byte-exact, but it needs the unread locals `rect` and `tile` (R17) | equal, 1500 | 745/752, 61/66 |
| opening | `main` | `title_main.c` | 6156 | 1451 (449) | 324 | registers, all through the function; a first draft | equal, 1444 | 1507/1537, 212/224 |
| cdef03 | `Btl_StepCosmicNova` | `btl_fx_fastdraw2.c` | 812 | 159 (74) | 45 | schedule: `live = 1` sinks past a call, which moves the registers | equal, 774 | all |
| cdef08 | `Btl_EffectDispell` | `btl_fx_dispell.c` | 800 | 58 (57) | 22 | registers: the loop register of `&entry->move` and live belong before entry and i; US frame 8 bytes too large | equal, 760 | all |
| cdef09 | `Btl_EffectFlame` | `btl_fx_foe2.c` | 2140 | 478 (144) | 108 | step 1's head: retail loads the count again after the division, in a block of its own | equal, 949 | all |
| cdef09 | `Btl_EffectFlashRing` | `btl_fx_foe2.c` | 608 | 60 (20) | 5 | registers: step 2's line and radius pointer | equal, 763 | all |
| cdgd00 | `Btl_RunGurdijeffCmd` | `btl_guardian_earth.c` | 852 | 47 (47) | 47 | frame: 0x18 unread bytes of no known type; ctx and obj swapped | equal, 1035 | all |
| cdstg000 | `Map_StepFlightSky` | `map_000_filgaia.c` | 2276 | 0 | - | none: byte-exact, but with 16 unread bytes of no proven type (the user's decision) | equal, 774 | all |
| cdstg001 | `Map_StepTileGrid` | `map_001_elw_world.c` | 916 | 0 | - | none: byte-exact, but with 16 unread bytes of no proven type (the user's decision) | equal, 764 | all |
| cdstg003 | `Map_StepSpriteField` | `map_003_curan_abbey.c` | 664 | 137 (36) | - | registers: evaluation order of x1 puts kind in the wrong one | equal, 757 | all |
| cdstg005 | `Map_EnterBestTime` | `map_005_adlehyde.c` | 564 | 0 | - | none: byte-exact, but only with a cast (R4) | equal, 756 | 141/141, 11/12 |
| cdstg005 | `Map_GetTargetRing` | `map_005_adlehyde.c` | 176 | 0 | - | none: byte-exact, but `ring` first holds the distance in z (R30, the user's decision) | equal, 776 | all |
| cdstg020 | `Map_StepSpriteField` | `map_020_curan_abbey.c` | 664 | 137 (36) | - | byte twin of cdstg003's: the same wall | equal, 758 | all |
| cdstg035 | `Map_StepWaveStrips` | `map_035_berry_cave.c` | 1240 | 10 (10) | - | loop: `i + 1` in v2 is combined with the lines' and reduced | equal, 846 | all |
| cdstg036 | `Map_StepWaveStrips` | `map_036_memory_temple.c` | 1196 | 34 (34) | - | loop: as cdstg035's; and rec and odd swapped | equal, 1500 | 299/299, 23/24 |
| cdstg038 | `Map_StepHorizon` | `map_038_mountain_pass.c` | 2376 | 0 | - | none: byte-exact, but with 16 unread bytes of no proven type, and a scroll line computed for nothing (the user's decision) | equal, 756 | all |
| cdstg046 | `Map_ActorRoute` | `map_046_pleasing_garden.c` | 1988 | 462 (156) | - | registers in state 0, and an early load of mainIface | equal, 847 | 488/491, 64/67 |
| cdstg047 | `Map_StepWaveStrips` | `map_047_ghost_ship.c` | 1244 | 10 (10) | - | loop: as cdstg035's | equal, 901 | all |
| cdstg049 | `Map_StepWaveStrips` | `map_049_tripillar.c` | 1288 | 10 (10) | - | loop: as cdstg035's | equal, 1328 | all |
| cdstg059 | `Map_StepWaveStrips` | `map_059_forest_prison.c` | 1244 | 10 (10) | - | loop: as cdstg035's | equal, 901 | all |
| cdstg073 | `Map_StepTwinGrids` | `map_073_malduke.c` | 1568 | 0 | - | none: byte-exact, but with 16 unread bytes of no proven type, and a scroll line computed for nothing (the user's decision) | equal, 754 | all |
| cdstg076 | `Map_StepRushBand` | `map_076.c` | 428 | 59 (50) | - | registers: retail loads the layers' pointer after the address of the effect's record (1350 forms tried) | equal, 754 | all |
| cdstg084 | `Map_StepTwinGrids` | `map_084.c` | 1524 | 0 | - | none: byte-exact, but with 16 unread bytes of no proven type, and a scroll line computed for nothing (the user's decision) | equal, 754 | all |
| cdstg106 | `Map_StepQuadRow` | `map_106_pandemonium.c` | 1348 | 3 (3) | - | 3 words: addPrim's mask hoisted, retail rebuilds it in the loop; exact with any unused division in the loop | equal, 754 | all |
| cdstg118 | `Map_StepWaveStrips` | `map_118_berry_cave.c` | 1240 | 10 (10) | - | loop: as cdstg035's | equal, 846 | all |
| cdstg125 | `Map_StepTwinGrids` | `map_125_malduke.c` | 1568 | 0 | - | none: byte-exact, but with 16 unread bytes of no proven type, and a scroll line computed for nothing (the user's decision) | equal, 754 | all |

To see one: `tools/dk make equiv F=<function> M=<module> V=1`; its bytes: `tools/dk make why F=<function> M=<module>`.

## What was never run

Together the runs reach 99.5% of retail's instructions and 98.2% of the branch sides. The checks that the assembler
puts behind a division (a zero divisor, 0x80000000 / -1) are not counted.

- **Cannot happen:** a `rand()` below 0 (`Map_ActorRoute`); the last test of a switch whose other values are already
  gone (`Btl_CalcDamage`, `Menu_MoveCursor`, `Map_ActorRoute`); a loop that always has a round (`Spell_Heal`); a test
  that repeats an earlier one (`Fld_DrawLayer`, `Map_EnterBestTime`, `Map_StepWaveStrips` of cdstg036); the copy loop
  for an unaligned destination, which is on the stack (`Sys_ExecOpening`, and opening's `main`).
- **Can happen, and was not reached:** in opening's `main` part of the "PUSH START BUTTON" tiles, 30 instructions in
  all; in boot's `main` a few late states of the logo (its bytes are retail's).

## Where retail itself reads what was never set

A port has to choose something here: the C does what the PlayStation did only as long as the garbage is the same.
`make equiv` compares these paths with one and the same made-up number in everything that is not set.

- **`Menu_OptionPageUpdate`** (labelled BUG): on the page "Screen" with the cursor on the first entry (the screen's
  offset) `pos` is never set, and the clamps below go through it all the same. In retail the register still holds the
  window that `Menu_RunMainMenu` is updating, so `pos` is `win`, and its panel's `rect.x` and `rect.y` are clamped to
  0..223 and 8..167. A native build would follow a wild pointer: `pos` has to be set there.
- **`Btl_CalcDamage`:** the damage has no value for a command that is none of the switch's cases (noted above the
  draft). No such command is known.
- **`Fld_MoveLeader`:** `hit` is not set for a diagonal direction (its test can then succeed, but does nothing), and
  `dx`/`dz` are not set when `moveTarget` gets a target during `Fld_StepLeader`.
- **Counts larger than a local array** (all three are matched now): `Btl_EffectRevive` (more than 16 entries),
  `Btl_EffectEmLaser` (more than 2 of a kind) and `Btl_RunValkyrieSpell` (more than 4 targets) would read past their
  arrays. The game's own starters make 16 and 4 entries.

## What `make equiv` does

`tools/src/equiv.c` runs two pieces of machine code from the same state in an interpreter of the PlayStation's
processor: retail's function, read from the module's own blob, and ours, compiled from the draft and linked to the
same addresses. It then compares everything the outside world can see.

- **The state is made up.** Every register argument and every word of memory gets a value at its first use, the same
  on both sides: small numbers, the constants of the function and the numbers next to them, single bits, negative and
  random ones. Initialised data starts as in retail, and in some runs with other numbers. What is used as an address
  becomes a pointer to a block of its own; what is used as an index is kept small. Both are learned while running.
- **Callees are not run.** A call is an event: which function, with which arguments, and what memory looks like at
  that moment. It returns made-up values, and fills in what it is given to fill in, the same on both sides. Which
  arguments a callee takes, and what it reads and writes, comes from its code in retail. In a quarter of the runs a
  callee also changes globals that it may change.
- **What is compared:** the order of the calls, their arguments and the locals these point at, every write to memory
  as it stands at a call that can see it and at the end, the commands and inputs of the GTE, the writes to hardware
  registers, and the return value when the function has one. An undefined value on our side where retail has a defined
  one counts as a difference.
- **The search for paths.** For each branch that went only one way the tool works back through the calculation to an
  input that turns it, and tries that. Comparisons kept in a register, jump tables and one more round of a loop get
  the same treatment.
- **The verdict:** `equal`, `DIFFERS` (with the run, the instruction on both sides and the inputs that led there), or
  `untested` (no run finished). A "perhaps" is a difference that need not be one: an argument that an unknown callee
  may not take, or something past what the tool knows. The seed is fixed: the same code gives the same report.

Options (`A="..."`): `-c` also the matched functions, `-M n` n mutants of each, `-S n` one in n functions, `-n` runs,
`-L` what was learned, `-r n` the trace of run n. All drafts take about 40 seconds with 8 processes.

## How far it can be trusted

- **Matched functions must come out equal.** One in four over all modules, 829 functions: 829 equal, none different,
  none untested; 99.5% of the instructions and 97.9% of the branch sides. The false alarms met on the way were faults
  of the tool, and are repaired.
- **Changed functions must be caught.** In 483 other matched functions four instructions each were changed: another
  constant or offset, a branch turned around, a store or a move left out, another callee, signed for unsigned, `+` for
  `-`, a shift by one more. 1822 of the 1920 changes were caught (94.9%), 29 of them only as a "perhaps". Of the 98
  others, 35 only change the sign of a load or comparison. Those looked at by hand (about 25) mostly change nothing: a
  value that is overwritten or never negative, an argument that the callee does not take, the unused fourth word of a
  `VECTOR`. The real misses are of three kinds: a limit that only matters at one exact value (9998 for 9999), a loop's
  end that needs a full table, two strings that must be equal.
- **28 functions whose drafts it had called `equal`** became byte-exact matches in lane 142.
- It found one real difference: opening's `main` compared `runFlags` as a signed number, retail as an unsigned one.
  That is repaired.

It is a test, not a proof. **It cannot see:**

- a path that no run took: read the coverage with the verdict;
- a difference that needs one exact value which no branch asks for (a rounding, a clamp by one);
- time: how long something takes, how often a register is polled, what an interrupt changes halfway. Values read from
  the hardware are made up;
- what a callee does with a wrong argument that its code seems not to use, and the arguments of callees reached
  through a pointer, beyond what both sides set (those are the "perhaps");
- pointers that overlap: each made-up pointer has its own block, except where the function itself derives one from
  another;
- the GTE's results: each command gives made-up numbers that depend only on its inputs, so its overflow and its
  rounding are not played out;
- what a native compiler makes of the same C. The test shows that the C means what retail does *on the PlayStation*,
  with its 32-bit pointers, `int` arithmetic that wraps, and callees declared without a prototype.

## Where a match is nearest

What lane 142 left, after matching 28. The notes above each draft say what was tried.

**Byte-exact, and waiting for a decision** (no more tries needed):

1. **Six step functions of one template** (`Map_StepFlightSky`, `Map_StepTileGrid`, `Map_StepHorizon`,
   `Map_StepTwinGrids` in three programs). All have 16 unread bytes after their `SVECTOR v`. Left open on 2026-12-17
   because no sister uses a local there. New since then: everything else in them is exact now, and the start handlers of
   the same units (`Map_StartFlightSky`, `Map_StartHorizon`, matched) declare `RECT tw[3]` and never use `tw[0]`, so an
   `SVECTOR v[3]` of which only `v[0]` is used would fit the author. In the last four also a scroll line of the layer is
   computed and not used; in `Map_StepFlightSky` the same line is used. There is no EU key: the programs are the same.
2. **`Map_GetTargetRing`:** `ring = 0x48; ring -= actor->body.z;`, so that `ring` holds the distance in z before it
   holds the ring. **`Btl_MonsterReact`:** exact in US and EU when the -1 goes through the parameter `obj`.
3. **The frames** (`Btl_UseItem`, `Sys_ExecOpening`, `Btl_RunGurdijeffCmd`): stack bytes that nothing reads, of a size
   that is no known type. EU has the same bytes, so the locals were there.

**Open, in the order of what a try could give:**

1. **`Map_StepWaveStrips`:** one spelling closes five programs (cdstg035, 047, 049, 059, 118) and most of cdstg036.
   About 3000 forms tried; `( i | 1 )` for `i + 1` is one word off, so the question is why the compiler does not combine
   that index with the lines'.
2. **`Btl_EffectDispell`:** the loop is right since lane 142, four registers rotate. `Btl_EffectRevive` and
   `Btl_EffectEmLaser` had the same wall and are matched. **`Btl_EffectFlame`:** all but the head of step 1.
   **`Btl_EffectFlashRing`:** 5 words in EU.
3. **`Map_StepQuadRow`** (3 words): one more insn that the loop pass counts and that leaves no code.
4. **`Fld_DrawLayer`** (`x` is one or two references short), **`Fld_MoveLeader`**, **`Menu_MoveCursor`**,
   **`Spell_Heal`**, **`Btl_CalcDamage`:** a few variables swapped by the compiler's priorities, the same in US and EU,
   so the source counts a variable more or less often than the draft does.
5. **`Btl_StepCosmicNova`, `Map_ActorRoute`, opening's `main`:** the wall is known, or the draft is still a first one;
   lane 142 did not work on the last two.

What closed the 28 is in `AGENTS.md`, "Bekende spellingen (lane 142)".
