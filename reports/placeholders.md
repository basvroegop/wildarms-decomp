# The placeholder names that are left

What `tools/dk build/tools/rulecheck` (without `-q`) still reports as R7, "placeholder name", after the
naming rounds 108-133 (lane 133, 2026-12-22), with the reason each name stays. A placeholder does not
block a match. It is better than a confident name without evidence: name one only when something new says
what it is, and then remove its row here.

| module | reports | names |
|---|---|---|
| main (WILDARMS.EXE) | 105 | 93, of which 13 are a false positive (`FXKIND_CDEFnn`) |
| ut0 (UT0.OVR) | 6 | 6 |
| boot (SCUS_946.08) | 1 | 1 |
| opening (OPENING.EXE) | 3 | 3 |
| cdef00-12 | 47 | 43, `FXKIND_CDEF05` included |
| cdgd00-20 | 2 | 2 |
| cdstg000-127 | 47 | 14 |

**`FXKIND_CDEF00` .. `FXKIND_CDEF12` are no placeholders.** The checker's pattern for `D_` names finds
`D_CDEF00` in them. Its pattern is not loosened for it.

## Functions

| reason | functions |
|---|---|
| Empty, no caller | main `func_80032964`, `func_80068394`, `func_8006C04C`, `func_8007E92C`, `func_8005523C`, `func_800885C0`, `func_8009D950`, `func_8009D958`, `func_8009E154`, `func_8009E15C`, `func_800A2C54`; ut0 `func_801B5A40`, `func_801B9E54`; opening `func_8014596C`; cdef02 `func_8017D54C`; cdef11 `func_8017C200`, `func_8017C500`; cdgd12 `func_8017C504`, `func_8017C50C`; cdstg002 `func_8015E090`; cdstg036 `func_8015C1C8` |
| Empty, but called or in a table: the place is known, the job is not | main `func_8005C054` (the Skill window, with a character and a row), `func_80066BB4` (the main loop, with ot[4]), `func_80076104` (command 9 of the model script), `func_800995D0`, `func_800995D8` (the start of a battle and btl_state, one with arguments); cdef03 `func_8017E4C4` (the handler of `FXKIND_CDEF03` + 0); cdef11 `func_8017D700` (of `FXKIND_CDEF11` + 5) |
| Only returns a constant or its arguments, no caller | main `func_8008A668`; cdstg037 `func_8015E25C`; cdstg119 `func_8015BA30`; cdef04 `func_8017C168` (a command callback that does nothing) |
| No caller: what it does is in its doc, what it is for nothing says | main `func_80030ED8`, `func_80047C88`, `func_8004D5E0`, `func_800799D0`, `func_8007E064`, `func_8007F42C`, `func_80085288`, `func_8008775C`, `func_8008E1CC`, `func_8009EED4`, `func_800A34B0`; cdef01 `func_8017D178`; cdef05 `func_8017CAE4` with its handler `func_8017ECB0` |
| No caller, and what it sets is never read | cdef00 `func_8017C690`, cdef01 `func_8017C6AC`, cdef02 `func_8017C700` |
| Sets what nothing reads | main `func_80022980` (the page "Screen" passes 1) |
| Belongs to an action without a name | main `func_8008DD28`, `func_800A32A4`, `func_800A5AC4` (spell 0x50, which has no name in `spellNames`); cdef05 `func_8017CE34` with `func_80180114`, `func_8017CF2C` with `func_801804E4` (kinds 28 and 29 of `enemySkillKinds`, which no skill has) |
| Returns a field whose meaning is open | main `func_8009D8B4` (`armDef_t.unk_8`; its one caller drops the result) |
| One address, another function in each overlay | main's `func_8017C000`, `func_8017C07C`, `func_8017C2B4`, `func_8017C65C`, `func_8017CBF4`, `func_8017CF28`, `func_8017CFC8`, `func_8017D368`: `btl_local.h` lists the functions at each. In the overlays themselves they have names |

## Globals

| reason | globals |
|---|---|
| Set, never read | main `D_800D2EFC`, `D_800D2A6C` (0x80176000), `D_800D2EAC`, `D_800D2EC0` (-1 by the Skill window of a battle); `D_800D29F8`, `D_800D29FC`, `D_800D2A00`, `D_800D2A04`, `D_800D2A08`, `D_800D2A0C`, `D_800D2A14` (the wipe into a battle); opening `D_80176A24`; ut0 `D_801BF3F8`; cdef08 and cdef09 `D_800D2D30` (a place of the effect; an address on the stack that is gone when it could be read) |
| Set, never read: the second vector beside a spawn's scale and turn, and the words of the functions without a caller | cdef00 `D_801804D8`, `D_801804E8`, `D_801804F0`, `D_801804F4`, `D_801804F8`, `D_801804FC`, `D_80180500`, `D_80180504`; cdef01 `D_80180C9C`, `D_80180CAC`, `D_80180CB4`, `D_80180CB8`, `D_80180CBC`, `D_80180CC0`, `D_80180CC4`, `D_80180CC8`; cdef02 `D_80180B2C`, `D_80180B3C`, `D_80180B44`, `D_80180B48`, `D_80180B4C`, `D_80180B50`, `D_80180B54`, `D_80180B58`; cdef03 `D_8018237C` |
| Cleared only | main `D_800D2CAA`, `D_800D2EE0` (the start of a battle), `D_800D2CF4`, `D_800D2CF8`, `D_800D2D2C`, `D_800D2D54`, `D_800D2D7C` (entering one), `D_800D2CC4` (the Trickster); boot `D_80034860`; ut0 `D_801BF3FC`, `D_801BF400`, `D_801BF404` |
| Set once to a value, never read | main `D_800D2D40` (0x40) |
| Counts, and only it reads itself | main `D_800D2AB8` (up, each frame of a beaten monster); opening `D_801769BC` (down from 255 on the title) |
| Cleared, and tested for a value that nothing sets | main `D_800D2D5C` (4, in btl_anim) |
| Of a function without a caller | main `D_800C9468` (the four states of `func_8007F42C`) |
| A string whose data is still assembly, or whose user is: it becomes a literal again | main `D_800D2854` ("%8s"), `D_800D2858` ("%4d"), `D_800D2718` ("", `Menu_OptionPageUpdate`) |

## Members

| reason | members |
|---|---|
| Set, never read | main `fldBorder_t.unk_2` (5), `btlObjAnim_t.unk_10` (a second pointer into the animation file), `btlLight_t.unk_13C`, `btlGroup_t.unk_77C`, `btlGroups_t.unk_2594`, `btlCtx_t.unk_A`, `padBlock_t.unk_18`, `fldMap_t.unk_48` (the map block's 15th part) |
| Copied, never read | main `mapRect_t.unk_F` into `fldLayer_t.unk_50` |
| Only cleared, but tested | main `fldLift_t.unk_6`: set, it would take other poses and 55 frames for a lift |
| Drawn, but nothing fills it | main `mouseCursor_t.unk_19C`: a primitive of 0xC bytes |
| Read for nothing | main `armDef_t.unk_8` (81, 1 or 7) |
| A script variable: `scriptBlock.unk_N` is number N / 4 | cdstg `unk_50`, `unk_54`, `unk_58`, `unk_5C`, `unk_60`, `unk_68`, `unk_78`, `unk_9C`, `unk_BC`, `unk_C0`. The scripts of each map use them their own way, so one name would be wrong for the next map: the functions that read one say what it holds there |

## What the checker does not report

- Members and globals that no C function uses: the gaps in the structs (`unk_XX` arrays, R27), and
  `D_800D2550` with its copies in boot and opening (`D_80034794`, `D_801767C8`), a zero word without a user.
- The labels of data that is still assembly (the `INCLUDE_RODATA` blocks, the `.data` of the map programs
  and of UT0.OVR), and the names inside the libraries.
- The unit names: all are invented (`prefix_topic.c`; `reports/units.md`, sections 11 and 12).
