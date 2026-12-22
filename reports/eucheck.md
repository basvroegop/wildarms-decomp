# EU cross-check (`make eucheck`)

A second answer key: our C compiled with the EU release's compiler, compared with the EU code (SCES-00321).
Lane `eu-crosscheck`, 2026-12-02. Tool: `tools/src/eucheck.c`; full per-function output: `tools/dk make -j12 eucheck`.

## The EU compiler is Cygnus GCC 2.7.2-970404, not 2.8.1

The EU code is the same source built with **`cygnus-2.7.2-970404 SN32.3.7.0004 (SonyPSX)`**: decompals' `gcc-2.7.2-cdk`
(old-gcc 0.17), `-O2 -G8` for main/boot/opening and `-G0` for the overlays (as US), maspsx `--aspsx-version=2.60` (as US).
Measured over main's 1475 C functions (exact against their EU counterpart):

| compiler | exact |  | aspsx (with cdk) | exact |  | -G (cdk, main) | exact |
|---|---|---|---|---|---|---|---|
| 2.7.2-cdk | **1233** | | **2.60** | **1233** | | **8** | **1232** |
| 2.7.2-psx (US) | 552 | | 2.70 / 2.77 / 2.79 | 1207 | | 4 | 1199 |
| 2.8.1-psx | 278 | | 2.81 / 2.86 | 1188 | | 0 | 768 |
| 2.8.0-psx | 278 | | | | | | |
| 2.8.1 (plain) | 195 | | | | | | |
| 2.95.2-psx / 2.91.66-psx | 152 / 136 | | | | | | |

The earlier 2.8.1 reading came from frames alone. cdk has 2.8.1's frame behaviour (no 8-byte phantom slot, for example
`Fld_IsTileAnimRunning` has no frame; a declared unused `RECT` keeps its slot, as in `func_80065010` with 72). Its code is otherwise
2.7.2's. Under cdk, 2218 of 2239 C functions with a compared EU counterpart get EU's frame exactly. cdk also shares the
stack slots of disjoint blocks: `Gfx_RunFades` has 416 bytes in US and 48 in EU, and ours@cdk gives 48.

**What was rebuilt for EU:**
- main, boot (`SCES_003.21`), opening, ut0, cdef00-12 and cdgd00-20 were recompiled (38 modules).
- 19 CDSTG map programs only changed their data. Every function has the US code (relocations masked), so they were
  relinked, not recompiled.
- The other 108 CDSTG programs are byte-identical to US.

The CDSTG modules therefore have no second answer key.

## Method

1. **Blobs:** `build/blobs-eu/` is cut from `extracted-eu/` like the US blobs. The archives have the US layout: the same
   strides, overlay sizes and CDSTG EXEC headers. `tools/dk` mounts `WILDARMS_EU` (default
   `../wildarms-regions/eu/extracted`) read-only at `/work/extracted-eu`, which is in `.gitignore`.
2. **Counterparts**, per module:
   - **Candidate starts in EU:** jal targets, every `addiu sp,sp,-N`, and the first non-zero word after `jr ra` plus its
     delay slot.
   - **Score:** every US function is scored against every span of 1-6 segments on masked opcodes (opcode, funct, rt or
     COP2 command; no registers, no immediates). The score is difflib's ratio 2·LCS/(n+m), computed with a bit-parallel
     LCS.
   - **Chain:** the best 8 spans per function are kept. Ties go to the one nearest the expected address, and an equal
     frame gives a small bonus. A monotone chain that maximises the summed ratio picks one span per function, since the
     link order is the same. A second pass searches the EU gap between placed neighbours for runs still without a
     counterpart (families of identical functions).
   - **Threshold:** a ratio of at least 0.60.
3. **Objects**, made by `make eucheck`, which compiles only the modules whose EU image differs:
   - `build/eu/<m>/` is every C unit compiled with cdk;
   - `build/eu-nm/<m>/` and `build/us-nm/<m>/` are the drafts (`-DNON_MATCHING`, `INCLUDE_ASM` defined empty), compiled
     with cdk and with 2.7.2.
   - dmpsx runs on all of them.
4. **Comparison**, with relocated fields masked by the object's relocations. Each function gets one result:

   | result | meaning |
   |---|---|
   | exact | same bytes |
   | slots | equal once nops go and the `jr ra` delay slot moves in front. This occurred once; it only guards against assembler placement. |
   | frame | only sp offsets differ |
   | `Nw` | N words outside the LCS |

   The frames are compared as retail against ours, US@2.7.2 and EU@cdk. A stack shortfall (ours smaller than retail)
   gets one of these classes:

   | class | meaning |
   |---|---|
   | source | the same shortfall under both compilers |
   | artefact | gone under cdk |
   | mixed | another amount |
   | eu-only | a shortfall only under cdk |

   An open function without a draft is classed on retail's **gap** instead. The gap counts the stack bytes between the
   outgoing-argument area and the saved registers that no sp-relative load or store touches and no address-taken object
   covers. The classes are then:
   - source: EU has the same gap, within 8 bytes;
   - artefact: EU's gap is under 8;
   - mixed: anything else.

   The gap is -1 (unknown) when sp is copied into a register.

**Commands:**
- `tools/dk make -j12 eucheck`: about 40 s after a build.
- `M="main cdef08"`: only these modules.
- `F="func_x"` with `V=1`: a listing, ours@cdk next to EU.
- `A=-a`: every game function, asm included.
- `EUCHECK_DEBUG=<func>`: the counterpart options.
- `EU_CC_VER`, `EU_CC1`, `EU_ASPSX`: measure another toolchain. Wipe `build/eu*` first.

**Image:** `docker/Dockerfile` installs `/opt/cc/2.7.2-cdk`. Until the image is rebuilt, the Makefile fetches the
compiler into `build/cc/`.

## Per-module numbers (recompiled modules)

| module | game funcs | EU counterpart (≥0.9) | EU = US bytes | C | C exact under cdk | C not exact | C without counterpart | drafts | drafts exact | drafts frame-only |
|---|---|---|---|---|---|---|---|---|---|---|
| main | 1641 | 1632 (1339) | 565 | 1475 | 1233 (84%) | 233 | 9 | 126 | 9 | 7 |
| boot | 72 | 71 (60) | 28 | 67 | 57 (85%) | 9 | 1 | 5 | 0 | 0 |
| opening | 111 | 110 (89) | 39 | 104 | 95 (91%) | 8 | 1 | 7 | 0 | 1 |
| ut0 | 47 | 46 (14) | 4 | 39 | 29 (74%) | 9 | 1 | 2 | 0 | 0 |
| cdef00-12 | 363 | 360 (289) | 70 | 323 | 278 (86%) | 42 | 3 | 16 | 0 | 1 |
| cdgd00-20 | 292 | 292 (290) | 106 | 246 | 229 (93%) | 17 | 0 | 4 | 0 | 0 |

Two notes on these numbers:
- boot and opening repeat main's shared units.
- ut0 matches least on opcodes (14 at a ratio of 0.9 or more), so its EU code changed most.

**Stack shortfalls of the compiled C and drafts:** 25 source, 13 artefact, 5 mixed, and 22 eu-only. The eu-only cases
are matched functions where cdk wants more room than our source gives. They are in list (a).

## What the lists mean

**(a) Matched under the rules, not exact under cdk: 303 functions** (316 counted per module). This is not a verdict on the
US match: the US bytes stay the proof. It does mean that our spelling differs from the original somewhere that 2.7.2-psx
cannot see.

The sampled cases fall into three kinds:
- **Folded conditions:** cdk folds conditions that 2.7.2 keeps, so retail EU shows the original's two tests.
  - `func_80063F48`: `pan < 0 || pan > 0`.
  - `func_8007BD34`: `D != 0 && D == 1`.

  Both are in the "EU = US bytes" group. cdk compiled the original to the US bytes but compiles ours differently, so these
  spellings are certainly not the original's. They are fakematch candidates.
- **Sub-object pointers that 2.7.2 propagates away and cdk keeps in a register:**
  - `func_80033518`: EU has `s2 = &pl->unk_E0` and writes `+2`/`+4` through it. The frame is 40 against ours 32.
  - `func_80034104`: `&rec->unk_C`.
  - `func_80027A94`: a different base for an array of records.

  These point to pointer locals, inline helpers or a nested struct in the original (helper recovery), and to layout
  hints (`unk_E0` as a struct of s16, s16 and s32). Most of the frame-differs group and the eu-only shortfalls look like
  this.
- **Single scheduling or register differences** (1-2 words, 37 functions). Weak evidence, but cheap to try: in
  `Fld_ShowTileFrame` cdk computes the index before the base.

The 22 entries with a ratio under 0.80 (`?`) may have the wrong counterpart, or EU changed the code (ut0 especially).

**(b) Open functions with a stack shortfall or unread stack: 136.**
- **Source: 82.** The room is in the source as a declared local: the same shortfall or gap under cdk, which drops the
  phantom slots.
  - The overlay families in AGENTS.md "Uitgestelde besluiten" ("Ongebruikte stackgebieden zonder zuster") are source.
    These are the 0x50 under model (for example cdgd09 `Btl_EffectWhirl`: 80/80 bytes) and the 0x80 entries (cdgd07
    `Btl_EffectPortal`, cdgd12 `Btl_EffectPortal`: 128/128).
  - The 0x50 above the outgoing arguments (cdgd00 `Btl_EffectFall`: 84/84) is source too.
  - So are main's `func_8008457C`, whose whole 0x440-byte frame is unread in both, and `func_80083078`.
  - So are the draft shortfalls of `Fld_Resume`, `80024F48`, `800255C0`, `8002F42C`, `80047E08`, `8005529C`
    (ratio 0.67), `8005B5F8`, `8005C2A0`, `8005F278`, `80061490`, `800623DC`, `80067D60`, `8006BCCC`, `80076908`,
    `8007790C`, `8007E640`, `80092E0C`, `800942A8`, opening `8002F42C`, cdef00 `8017CC70`, cdef06 `8017D4F0`, cdgd01
    `8017D4A4`, cdgd06 `8017D0B4`, cdgd19 `8017CEE8` and cdgd20 `8017C960`.

  For all of these, a missing declared local in the draft is the right fix. That is decision B2, but proven without a
  sister function.
- **Artefact: 26.** The room is a 2.7.2 artefact of the spelling. No unused local should be added; a different spelling
  is needed (B: "expressievormen").
  - Drafts: `func_8002B368`, `8003DD70`, `800542C0`, `80057704`, `80063804` (also boot and opening), `8006C37C`,
    `8007DB28`, `80089688`, `8008C438`, ut0 `801B5A48`, cdef09 `8017CBCC`.
  - asm: for example `Fld_StepMapChange`, `80031E64`, `800329B8`, `80047114`, `80057FF0`.
- **Mixed: 28.** Part of the room survives under cdk and part goes. Example: the 0x50-family twin cdgd07 `Btl_EffectSpriteCircle`,
  with a gap of 104 in US and 80 in EU. Read these as "declared object of the EU size, plus 2.7.2 artefacts".
  - The frame-classed mixed cases are `80026A40`, `80030058`, `80066330`, `80067B5C` and `80089A50`.
  - Of these, `func_80067B5C` and `80026A40` need *more* room under cdk.

**(c) Exact under cdk, not exact under 2.7.2:** main drafts `func_800365D8` (9 words differ from US), `func_80074DA8`
(20 words) and `func_800A52C4` (frame only, ours 152 against 144). EU confirms these sources. What is left in US is a pure
2.7.2 register, scheduling or frame wall, so these three are candidates for the permuter or a spelling search, not for
reconstruction. In `func_800A52C4` the 8 bytes too many under 2.7.2 are a phantom slot of the spelling.

**B2 check.** Of the 44 functions with an `R36: declared, unused` label (the matched B2 functions and the B2 drafts),
42 get EU's frame exactly under cdk, and 21 are exact.
- **The rest of the 42:** only code differs, not the frame. Either it is a sub-object pointer as in (a), or the
  scheduling family of cdgd07/09/10/15/17/19 (5 words).
- **Two exceptions:** `func_8007B744` (EU 56, ours@cdk 48) and the draft `func_800784E4` (EU 224, ours 216). cdk wants
  8 bytes more there, so something else is missing as well.

The accepted B2 locals are therefore confirmed by EU, because cdk keeps exactly that room.

## Uncertain

- **Counterparts:** 15 C functions have none: small callback installers, `Gfx_SetFade`, and families in
  `func_8008DC4C`. 22 entries in (a) have a ratio under 0.80. Look at the listing (`V=1`) before acting on one.
- **The gap heuristic:** an object reaches up to the next touched offset, so room *above* an address-taken object is
  missed. Where sp is copied into a register the gap is unknown (-1).
- **aspsx:** 2.60 is best, but 2.61-2.69 behave the same in maspsx.
- **CDSTG has no EU key:** relinked or identical. JP (an earlier build) is not used.
- **The Dockerfile change needs an image rebuild** (`docker build -t wildarms-tools docker`). The lane did not rebuild the
  shared image.

### (a) list: 303 functions (316 lines before folding the boot/opening copies of shared units)

Entry: function (without `func_`) differing words/words; `fr EU/ours` where the frames differ; `?` ratio under 0.80.

**EU = US bytes (cdk reproduces the US bytes from the original, not from ours): 4.**

- main: 80063F48 6w/45, 80064DA8 11w/78, 8007BD34 3w/17, 80092928 7w/58

**frame differs (EU against ours@cdk): 21.**

- main: 80033518 17w/45 fr 40/32, 80033600 59w/132 fr 40/32, 8003EFF0 27w/51 fr 40/32, 80040030 33w/77 fr 40/32, 800409CC 56w/89 fr 32/24, 8006210C 26w/59 fr 32/40, 800677E8 30w/56 fr 40/32, 80079E64 49w/85 fr 40/32, 80079FF8 52w/88 fr 40/32, 8007AE9C 39w/64 fr 24/32, 8007B4A8 39w/90 fr 80/72, 8007B744 75w/112 fr 56/48, 8007C55C 26w/54 fr 48/40, 8007CBD8 43w/80 fr 40/32, 80080364 22w/66 fr 32/40, 80084DD4 102w/219 fr 80/72, 80087DE8 27w/61 fr 40/32, 800A3060 30w/74 fr 240/232
- cdef02: 8017EF64 58w/145 fr 72/64
- cdef03: 801801C8 99w/190 fr 64/56, 80180708 52w/100 fr 56/48

**same frame, 1-2 words: 37.**

- main: 80023188 2w/24, 80025130 2w/54, 80026B9C 2w/79, 800272C4 1w/222, 8002B7E8 2w/240, 8002BBAC 2w/182, 8002F200 1w/22, 800349A4 1w/243, 80038DF4 2w/962, 800428A8 2w/15, 800437C0 2w/413, 80045E74 2w/60, 80047F00 1w/18?, 80047F74 2w/24?, 80051DFC 2w/18, 80051E78 2w/18, 8005708C 2w/52, 8005992C 2w/67, 8005D658 1w/232, 8006062C 1w/340, 80062804 1w/44, 8006F100 2w/148, 80072E98 1w/116, 8007D184 2w/13, 8007E160 1w/42, 80081634 1w/107, 8009EED4 1w/9, 8009EEF8 1w/9, 8009F76C 2w/181, 800A7910 2w/7, 800A7D28 1w/161, 800A9D50 2w/19, 800AC2B0 1w/424
- cdef09: 8017D4D8 2w/515
- ut0: 801B2830 1w/196?, 801BB6D8 2w/210, 801BD84C 2w/171

**same frame, 3-8 words: 71.**

- main: 800227EC 8w/37, 80022EE0 7w/53?, 800256E8 3w/118, 8002BE88 3w/155, 8002DCFC 8w/669, 8002EBBC 4w/35, 80030568 4w/231, 80033134 3w/114, 80033E4C 6w/83, 8003B270 4w/51, 8003B964 6w/92, 8003BC4C 3w/429, 800428E0 6w/291, 80045FB0 7w/15?, 80046178 7w/25, 80046908 7w/190, 80047048 3w/19, 800493C4 3w/43, 80049984 4w/26, 8004AA24 6w/28, 8004BFCC 3w/57?, 8004C150 3w/126, 800502E0 7w/28?, 80050C78 7w/19, 80052128 7w/19, 8005403C 3w/48, 800540F4 5w/116, 800689A4 6w/141, 8006A6E0 8w/14, 8006C054 6w/34, 8006C6A0 3w/70, 8006F804 8w/32?, 800716DC 8w/17?, 800749F4 7w/162, 800804C4 8w/34, 80080F94 5w/56, 800906C8 7w/82, 80093E68 7w/284, 80095904 8w/35, 80097844 7w/162, 80097AC8 3w/26, 80097CA0 6w/19, 80097FDC 6w/13, 80098D48 8w/38, 8009AF2C 7w/384, 8009BD6C 5w/58, 8009D840 8w/18?, 8009D960 6w/16, 8009DFF8 8w/18?, 8009E164 6w/16, 8009E754 7w/49, 8009FC98 7w/57, 800A1A50 3w/48, 800AAB04 5w/489, 800AB91C 3w/27?, 800AB988 8w/18?, 800AB9D0 8w/17?
- boot: 80019F38 7w/26?
- cdef01: 8017FE20 4w/115
- cdef06: 8017C328 6w/81
- cdef07: 8017DD20 5w/255
- cdef09: 8017C528 3w/111
- cdef10: 8017D984 5w/255
- cdgd07: 8017C82C 5w/85
- cdgd09: 8017C6F8 5w/85
- cdgd10: 8017D64C 5w/85
- cdgd11: 8017D490 6w/197
- cdgd15: 8017CF58 5w/92
- cdgd17: 8017C6FC 5w/88
- cdgd19: 8017C770 5w/88
- ut0: 801B2740 3w/55

**same frame, 9-30 words: 101.**

- main: 80022684 25w/92, 80022D28 11w/56, 80023030 14w/72, 80025208 20w/143, 80026EF0 10w/239, 8002D518 27w/357, 8003126C 9w/52, 800313FC 10w/664, 80033808 14w/43, 800338E8 28w/133, 80033BEC 15w/42, 80034104 16w/36, 800345E4 20w/63, 8003B7B4 15w/33, 8003C3A4 25w/202, 8003F4B8 29w/75, 8003FA70 13w/86, 80040910 14w/48, 80040C64 13w/80, 80042D68 12w/177, 80043668 14w/87, 8004600C 17w/19, 80046BFC 27w/60, 80046EE0 30w/72?, 800478AC 10w/31, 800487F0 18w/116, 8004BD4C 15w/123?, 8004D000 9w/92, 8004D968 30w/101, 8004E418 15w/317, 8004EAF0 29w/109?, 8004FCD8 25w/196, 800518B8 16w/85, 800565FC 20w/133, 80056B0C 24w/49, 80057394 12w/36, 800574CC 23w/140, 8005BC28 9w/96, 800653E0 26w/57, 800657C8 30w/121, 8006A718 27w/223, 80072D1C 20w/97, 80074360 21w/161, 80075704 12w/384, 8007B138 23w/178, 8007B5FC 18w/33, 8007BCB8 10w/31, 8007C368 25w/106, 8007E340 10w/136, 8007E554 10w/61, 80082ED0 17w/114, 80083580 26w/190, 80084A88 19w/209, 80087ED0 21w/95, 800880A4 18w/105, 80088EF4 12w/125, 800891F4 13w/53, 800892C4 13w/53, 8008FA74 13w/57, 80090A9C 16w/72, 800950E4 11w/52, 80098B30 17w/31, 8009A784 14w/90, 8009B500 15w/222, 8009EA30 14w/33, 800A05C8 11w/44, 800A0674 9w/69, 800A1C6C 23w/174, 800A43C8 19w/243, 800AC9D4 29w/464, 800AD978 19w/59, 800ADF9C 10w/121, 800AE180 16w/263
- boot: 80019BC0 18w/58
- cdef00: 8017E1FC 10w/182, 8017E4E0 11w/155, 8017EA28 15w/89, 8017ED20 15w/489
- cdef01: 8017E0E8 10w/182, 8017E6D0 10w/79, 8017ECC4 19w/202
- cdef02: 8017E9D0 20w/251, 8017EDCC 10w/100, 8017F198 12w/57
- cdef03: 8017F7D8 12w/63, 8017FF10 9w/53
- cdef05: 8017ECB0 23w/138, 8017EEDC 13w/205
- cdef06: 8017DA38 12w/253
- cdef09: 8018074C 14w/237
- cdef10: 8017E69C 12w/253
- cdef11: 8017D394 25w/215
- cdgd00: 8017CE18 21w/42
- cdgd01: 8017CA80 19w/93, 8017D3BC 20w/58, 8017D6C0 28w/49
- cdgd05: 8017C620 23w/97
- cdgd07: 8017CE9C 23w/38
- opening: 80143408 18w/58
- ut0: 801B20A0 10w/89, 801B9660 13w/149

**same frame, over 30 words: 69.**

- main: 8002298C 35w/112?, 80022BB8 64w/87?, 8002775C 78w/194, 80027A94 42w/53, 8002A0EC 53w/234, 8002A83C 88w/318, 8002EC48 68w/186, 800333DC 31w/81, 800374A0 133w/1188, 80039E78 35w/94, 8003A290 73w/309, 8003D060 70w/798, 8003E4C0 58w/168, 80040B5C 40w/73?, 800419D8 35w/69?, 80046CE8 35w/81, 8004AB98 68w/997, 8004C454 47w/109, 8004CAEC 40w/71, 8004D174 83w/269, 80050464 137w/458, 80051A20 42w/86, 80053358 40w/162, 80054AA8 50w/141, 80054CD8 102w/306, 80055A04 44w/96, 80058610 44w/135, 80059A3C 129w/458, 80069CE0 234w/562, 8006D420 45w/196, 800711E0 67w/315, 80078280 40w/151, 8007B678 36w/54, 8007B8E4 51w/97, 8007BA54 72w/153, 8007C188 38w/123, 8007C8B0 71w/134, 8007CAB8 42w/76, 8007CD08 71w/136, 8008A320 31w/208, 80090C0C 538w/1816, 80092A38 47w/249, 8009C654 51w/238, 800A4EB4 47w/259, 800AB3B0 126w/337, 800AD114 61w/235
- boot: 80019DF0 50w/102
- cdef00: 8017E758 40w/157, 8017F7A0 31w/105
- cdef01: 8017EAA8 34w/136
- cdef02: 8017F4A0 66w/159
- cdef03: 8017F558 42w/158, 8017F8D4 39w/190, 8017FC78 90w/171, 8017FFE8 31w/108, 8018053C 53w/99, 8018088C 31w/61, 80180974 37w/147
- cdef05: 8017D4C0 33w/173
- cdef09: 8017E9F0 125w/234, 8017F53C 37w/164
- cdef11: 8017CA8C 48w/257
- cdgd02: 8017C01C 59w/377
- cdgd04: 8017D180 33w/155
- cdgd06: 8017C01C 37w/251
- cdgd18: 8017C01C 52w/279
- ut0: 801B5144 70w/288, 801B6BCC 44w/175, 801B9C80 55w/114

### (b) list: 136 functions

`by`: frame = a compiled draft (ours against retail, both compilers); gap = no draft, the unread stack bytes of US and EU retail.

| class | module | function | kind | by | US frame | ours@2.7.2 | US gap | EU frame | ours@cdk | EU gap | ratio |
|---|---|---|---|---|---|---|---|---|---|---|---|
| source | main | Fld_Resume | draft | frame | 40 | 32 | 16 | 32 | 24 | 8 | 0.97 |
| source | main | Sys_ExecOpening | draft | frame | 192 | 88 | 0 | 192 | 88 | 0 | 0.99 |
| source | main | Sys_InitMouse | draft | frame | 48 | 40 | 12 | 48 | 40 | 12 | 0.90 |
| source | main | Fld_StepTileAnims | draft | frame | 72 | 64 | 16 | 56 | 48 | 8 | 0.96 |
| source | main | func_80047E08 | draft | frame | 64 | 32 | 32 | 64 | 32 | 32 | 0.88 |
| source | main | func_8005529C | draft | frame | 40 | 24 | 16 | 40 | 24 | 16 | 0.67 |
| source | main | func_8005B5F8 | draft | frame | 96 | 88 | 32 | 80 | 72 | 8 | 0.96 |
| source | main | func_8005C2A0 | draft | frame | 120 | 112 | 45 | 88 | 80 | 13 | 0.95 |
| source | main | func_8005F278 | draft | frame | 88 | 80 | 16 | 80 | 72 | 8 | 0.91 |
| source | main | func_80061490 | draft | frame | 88 | 80 | 16 | 80 | 72 | 8 | 0.91 |
| source | main | func_800623DC | draft | frame | 80 | 72 | 8 | 80 | 72 | 8 | 0.95 |
| source | main | func_80067D60 | draft | frame | 48 | 40 | 8 | 48 | 40 | 8 | 0.90 |
| source | main | func_8006BCCC | draft | frame | 40 | 24 | 16 | 40 | 24 | 16 | 1.00 |
| source | main | func_80076908 | draft | frame | 104 | 96 | 28 | 80 | 72 | 8 | 0.96 |
| source | main | func_8007790C | draft | frame | 104 | 72 | 0 | 104 | 72 | 0 | 0.94 |
| source | main | func_8007E640 | draft | frame | 48 | 40 | 16 | 40 | 32 | 8 | 0.90 |
| source | main | func_80083078 | asm | gap | 104 | - | 64 | 104 | - | 64 | 0.99 |
| source | main | func_8008457C | asm | gap | 1120 | - | 1088 | 1120 | - | 1088 | 1.00 |
| source | main | func_80087484 | asm | gap | 1120 | - | 1088 | 1120 | - | 1088 | 0.96 |
| source | main | func_80092E0C | draft | frame | 128 | 120 | 60 | 72 | 64 | 8 | 0.97 |
| source | main | func_800942A8 | draft | frame | 80 | 72 | 32 | 64 | 56 | 8 | 0.90 |
| source | main | func_80095BF4 | asm | gap | 88 | - | 20 | 88 | - | 20 | 0.92 |
| source | main | func_80099BF4 | asm | gap | 88 | - | 12 | 80 | - | 8 | 0.93 |
| source | main | func_800A4AA8 | asm | gap | 160 | - | 80 | 128 | - | 80 | 0.97 |
| source | main | func_800A5730 | asm | gap | 168 | - | 84 | 144 | - | 84 | 0.95 |
| source | main | func_800A9FBC | asm | gap | 72 | - | 8 | 72 | - | 4 | 0.89 |
| source | opening | Fld_StepTileAnims | draft | frame | 72 | 64 | 16 | 56 | 48 | 8 | 0.96 |
| source | cdef00 | Btl_FxPrismRayMuzzle | draft | frame | 144 | 112 | 80 | 144 | 112 | 80 | 0.92 |
| source | cdef01 | Btl_EffectArchSmash | asm | gap | 224 | - | 77 | 168 | - | 77 | 0.96 |
| source | cdef02 | Btl_EffectHealBladeRing | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.93 |
| source | cdef02 | Btl_EffectDivideShot | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.93 |
| source | cdef03 | Btl_EffectVoid | asm | gap | 200 | - | 84 | 160 | - | 84 | 0.94 |
| source | cdef05 | Btl_EffectBlast | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdef05 | func_80180114 | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdef05 | func_801804E4 | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdef06 | Btl_EffectRevive | draft | frame | 176 | 168 | -1 | 152 | 144 | -1 | 0.95 |
| source | cdef07 | Btl_EffectAura | asm | gap | 176 | - | 68 | 160 | - | 68 | 0.93 |
| source | cdef07 | Btl_EffectHide | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.88 |
| source | cdef07 | Btl_EffectField | asm | gap | 192 | - | 84 | 160 | - | 84 | 0.94 |
| source | cdef07 | Btl_EffectAirScreen | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.95 |
| source | cdef09 | Btl_EffectVortex | asm | gap | 200 | - | 52 | 160 | - | 52 | 0.97 |
| source | cdef10 | Btl_EffectAura | asm | gap | 192 | - | 68 | 160 | - | 68 | 0.93 |
| source | cdef10 | Btl_EffectField | asm | gap | 192 | - | 84 | 160 | - | 84 | 0.94 |
| source | cdef12 | Btl_EffectLuckyShot | asm | gap | 160 | - | 74 | 152 | - | 74 | 0.98 |
| source | cdgd00 | Btl_RunGurdijeffCmd | asm | gap | 96 | - | 28 | 96 | - | 28 | 0.94 |
| source | cdgd00 | Btl_EffectFall | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.94 |
| source | cdgd00 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| source | cdgd01 | Btl_EffectJets | draft | frame | 160 | 80 | 104 | 136 | 56 | 80 | 0.96 |
| source | cdgd01 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| source | cdgd02 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| source | cdgd03 | Btl_EffectShots | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.93 |
| source | cdgd03 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| source | cdgd05 | Btl_EffectEmerge | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.97 |
| source | cdgd05 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| source | cdgd05 | Btl_EffectBlast | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd06 | Btl_EffectFall | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.93 |
| source | cdgd06 | Btl_EffectBlast | draft | frame | 152 | 72 | 80 | 128 | 48 | 80 | 0.95 |
| source | cdgd07 | Btl_EffectPortal | asm | gap | 216 | - | 128 | 184 | - | 128 | 0.96 |
| source | cdgd08 | Btl_EffectRipple | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd08 | Btl_EffectBlast | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd08 | Btl_EffectSurge | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd09 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.95 |
| source | cdgd09 | Btl_EffectShots | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.88 |
| source | cdgd10 | Btl_EffectHalo | asm | gap | 128 | - | 36 | 104 | - | 36 | 0.93 |
| source | cdgd12 | Btl_EffectBlast | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd12 | Btl_EffectPortal | asm | gap | 216 | - | 128 | 184 | - | 128 | 0.96 |
| source | cdgd13 | Btl_EffectFall | asm | gap | 176 | - | 80 | 152 | - | 80 | 0.94 |
| source | cdgd14 | Btl_EffectThrow | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.97 |
| source | cdgd14 | Btl_EffectShots | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.89 |
| source | cdgd14 | Btl_EffectShotTrail | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.97 |
| source | cdgd15 | Btl_EffectBlast | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd16 | Btl_EffectBlast | asm | gap | 152 | - | 80 | 128 | - | 80 | 0.95 |
| source | cdgd17 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.95 |
| source | cdgd17 | Btl_EffectShots | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.91 |
| source | cdgd17 | Btl_EffectShotTrail | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.97 |
| source | cdgd18 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| source | cdgd19 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.95 |
| source | cdgd19 | Btl_EffectDash | draft | frame | 152 | 72 | 80 | 128 | 48 | 80 | 0.96 |
| source | cdgd19 | Btl_EffectShots | asm | gap | 176 | - | 84 | 152 | - | 84 | 0.91 |
| source | cdgd19 | Btl_EffectShotTrail | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.97 |
| source | cdgd20 | Btl_EffectBarrage | draft | frame | 136 | 72 | 80 | 128 | 64 | 72 | 0.90 |
| source | cdgd20 | Btl_EffectWhirl | asm | gap | 160 | - | 80 | 136 | - | 80 | 0.96 |
| mixed | main | func_80026A40 | draft | frame | 16 | 8 | 0 | 24 | 8 | 0 | 0.91 |
| mixed | main | Fld_RunAnim | asm | gap | 440 | - | 214 | 328 | - | 116 | 0.94 |
| mixed | main | func_80030058 | draft | frame | 144 | 128 | 48 | 96 | 88 | 4 | 0.94 |
| mixed | main | func_8005A3EC | asm | gap | 152 | - | 68 | 88 | - | 8 | 0.96 |
| mixed | main | func_8005CBB8 | asm | gap | 104 | - | 32 | 88 | - | 12 | 0.93 |
| mixed | main | func_8005E17C | asm | gap | 112 | - | 40 | 80 | - | 8 | 0.93 |
| mixed | main | func_80065B20 | asm | gap | 136 | - | 24 | 112 | - | 12 | 0.91 |
| mixed | main | func_80066330 | draft | frame | 72 | 56 | 8 | 64 | 56 | 4 | 0.85 |
| mixed | main | func_80067B5C | draft | frame | 48 | 40 | 8 | 56 | 40 | 8 | 0.89 |
| mixed | main | func_80069604 | asm | gap | 256 | - | 102 | 248 | - | 94 | 0.97 |
| mixed | main | func_80076B88 | asm | gap | 144 | - | 68 | 104 | - | 36 | 0.96 |
| mixed | main | func_80089A50 | draft | frame | 80 | 64 | 20 | 64 | 56 | 4 | 0.96 |
| mixed | main | func_80093834 | asm | gap | 120 | - | 48 | 80 | - | 8 | 0.93 |
| mixed | main | func_8009488C | asm | gap | 120 | - | 32 | 88 | - | 8 | 0.93 |
| mixed | main | func_80096504 | asm | gap | 88 | - | 16 | 80 | - | 8 | 0.94 |
| mixed | main | func_8009A078 | asm | gap | 104 | - | 28 | 96 | - | 20 | 0.87 |
| mixed | main | func_800A4794 | asm | gap | 160 | - | 88 | 136 | - | 64 | 0.96 |
| mixed | cdef01 | Btl_EffectGlow | asm | gap | 136 | - | 37 | 104 | - | 13 | 0.82 |
| mixed | cdef02 | Btl_EffectGlow | asm | gap | 144 | - | 41 | 112 | - | 17 | 0.92 |
| mixed | cdef03 | Btl_EffectGlow | asm | gap | 144 | - | 41 | 112 | - | 17 | 0.92 |
| mixed | cdgd01 | Btl_EffectShots | asm | gap | 176 | - | 108 | 152 | - | 84 | 0.92 |
| mixed | cdgd02 | Btl_EffectShots | asm | gap | 176 | - | 104 | 152 | - | 80 | 0.93 |
| mixed | cdgd07 | Btl_EffectSpriteCircle | asm | gap | 160 | - | 104 | 128 | - | 80 | 0.96 |
| mixed | cdgd11 | Btl_EffectFall | asm | gap | 176 | - | 108 | 152 | - | 84 | 0.95 |
| mixed | cdgd11 | Btl_EffectBarrage | asm | gap | 144 | - | 92 | 120 | - | 68 | 0.96 |
| mixed | cdgd12 | Btl_EffectThrow | asm | gap | 168 | - | 112 | 136 | - | 80 | 0.96 |
| mixed | cdgd12 | Btl_EffectSwirl | asm | gap | 160 | - | 104 | 128 | - | 80 | 0.96 |
| mixed | cdgd16 | Btl_EffectFall | asm | gap | 160 | - | 104 | 136 | - | 80 | 0.98 |
| artefact | main | Fld_StepMapChange | asm | gap | 32 | - | 8 | 24 | - | 0 | 0.96 |
| artefact | main | func_8002B368 | draft | frame | 48 | 40 | 16 | 32 | 32 | 0 | 0.88 |
| artefact | main | func_8003DD70 | draft | frame | 80 | 72 | 16 | 64 | 64 | 0 | 0.92 |
| artefact | main | func_800542C0 | draft | frame | 88 | 80 | 14 | 72 | 72 | 2 | 0.95 |
| artefact | main | func_80057704 | draft | frame | 48 | 40 | 8 | 48 | 48 | 0 | 0.91 |
| artefact | main | func_80063804 | draft | frame | 112 | 104 | 68 | 56 | 56 | 4 | 0.84 |
| artefact | main | func_8006AC30 | asm | gap | 256 | - | 159 | 104 | - | 7 | 0.95 |
| artefact | main | func_8006B530 | asm | gap | 160 | - | 64 | 88 | - | 4 | 0.94 |
| artefact | main | func_8006C37C | draft | frame | 24 | 0 | 24 | 0 | 0 | 0 | 0.96 |
| artefact | main | func_800735B4 | asm | gap | 72 | - | 9 | 72 | - | 1 | 0.93 |
| artefact | main | func_80074F0C | asm | gap | 72 | - | 16 | 56 | - | 0 | 0.98 |
| artefact | main | func_8007DB28 | draft | frame | 32 | 24 | -1 | 24 | 24 | -1 | 0.92 |
| artefact | main | func_80089688 | draft | frame | 64 | 56 | 8 | 56 | 56 | 0 | 0.96 |
| artefact | main | func_8008C438 | draft | frame | 104 | 96 | 36 | 64 | 64 | 0 | 0.93 |
| artefact | main | func_800A8224 | asm | gap | 48 | - | 24 | 24 | - | 0 | 0.90 |
| artefact | main | func_800A8D44 | asm | gap | 128 | - | 28 | 80 | - | 4 | 0.88 |
| artefact | main | Menu_DrawSaver | asm | gap | 48 | - | 10 | 40 | - | 2 | 0.99 |
| artefact | boot | func_80063804 | draft | frame | 112 | 104 | 68 | 56 | 56 | 4 | 0.84 |
| artefact | opening | func_80063804 | draft | frame | 112 | 104 | 68 | 56 | 56 | 4 | 0.84 |
| artefact | ut0 | func_801B0AD4 | asm | gap | 216 | - | 92 | 120 | - | 4 | 0.85 |
| artefact | ut0 | func_801B2B50 | asm | gap | 224 | - | 192 | 48 | - | 0 | 0.78 |
| artefact | ut0 | func_801B5A48 | draft | frame | 96 | 88 | 12 | 80 | 80 | 4 | 0.82 |
| artefact | ut0 | func_801B6F28 | asm | gap | 40 | - | 8 | 40 | - | 0 | 0.79 |
| artefact | ut0 | func_801B9E5C | asm | gap | 128 | - | 24 | 104 | - | 4 | 0.89 |
| artefact | ut0 | func_801BBA8C | asm | gap | 56 | - | 20 | 40 | - | 4 | 0.91 |
| artefact | cdef09 | Btl_RunValkyrieSpell | draft | frame | 96 | 80 | -1 | 80 | 80 | -1 | 0.93 |

### (c) list: 3 functions

- main func_800365D8 draft US@2.7.2 9w of 329 words, frame US 80 ours 80
- main func_80074DA8 draft US@2.7.2 20w of 89 words, frame US 48 ours 48
- main func_800A52C4 draft US@2.7.2 frame of 283 words, frame US 144 ours 152
