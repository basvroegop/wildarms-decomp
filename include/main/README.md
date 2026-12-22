# include/main: the headers of the game module (WILDARMS.EXE)

Every object, type and prototype of `src/main/` is declared once, in the header of its owner
(R1, R2). The units include only `main/main.h`, an umbrella that includes everything below.

## Where a declaration goes

- **A prototype** goes in the header of the unit that *defines* the function, in its `// unit.c`
  group (R3, R25), even if only other units call it. Functions of the battle overlay, which is not
  split yet, are in `btl_local.h`.
- **An `extern`** goes in the header of the unit whose data, sdata, sbss or bss range holds the
  address (AGENTS.md, "Data-annotatie"). A `.sbss` common that several units define tentatively
  goes where its subsystem is.
- **An address inside an object is a member**, never its own `extern` (R2). Fold it into the
  object's type.
- **Objects with an open owner** (the `rest_sbss`/`rest_bss` commons, the unattributed rodata):
  - shared by several units: in the subsystem header (`game_state.h`, `game_tables.h`,
    `btl_local.h`, `menu_window.h`);
  - read by one C unit so far: in that unit's header, under "read only by this unit's C so far
    (owners open)".

  When a second unit needs such an object, or when its owner is found, move the declaration. Do
  not declare it again.
- **A type** goes with the object that owns it: a type only one unit uses goes in that unit's
  header (or at the top of the unit, R1), and a shared type goes in the subsystem header.
- **SDK functions and types** come from the PsyQ headers (`<rand.h>`, `<libgpu.h>`, ...), never
  from here (R6).

## Names

The subsystem headers use the project's `prefix_topic.h` form (AGENTS.md, naming table):
`menu_` and `btl_` are the subsystem prefixes of their functions (`Menu_`, `Btl_`), and `game_`
is used for the whole-game state and data. `btl_local.h` follows Quake III's `g_local.h`: the
header the units of one subsystem share. Unit headers take the unit's placeholder name
(`48D0C.h` for `48D0C.c`), so a unit and its header are renamed together once the unit gets
its `prefix_topic.c` name.

Globals with a clear role have invented lowerCamel names without prefix (R7; `gameState`,
`fldView`, `mainMenuWindows`), given in `config/symbols.main.txt` ("Game globals with invented
names") so that the asm, the overlays and the boot/opening stand-ins use them too. The others
keep their `D_` placeholder until their role is clear.

## The headers

| header | holds | owner |
|---|---|---|
| `main.h` | the umbrella: includes the subsystem headers, then the unit headers in link order | shared-headers lane |
| `menu_window.h` | panels, windows (`menuPanel_t`, `menuWindow_t`, `menuWindowHandler_t`), window descriptors, menu icons and sprites (the menus `MENU_*`), the text box (`menuTextBox_t`, `TEXTBOX_*`), 41554's primitive pools; the empty panel list `noPanels`, the window list and stack, `mainMenuWindows`; all 41554 prototypes | 41554 (the window system); shared types: shared-headers lane |
| `game_state.h` | the step macros `STEP_UP`/`STEP_DOWN` (13CAC, 41554), the game state `gameState` (`gameState_t`, the party `gameParty_t`, the characters `gameChar_t` with `CHAR_*` and the equipment slots `EQUIP_*`, the inventory and skill lists (`armSlot_t`, `fastDrawSlot_t`), the Force records `forceRecord_t`, the per-character places `fldPlace_t` and the vehicles `gameVehicle_t`), the party list `D_80134BD8`, the settings `gameSettings` (`gameSettings_t`, named by the option pages; `SOUND_*`, `MVS_*`), the GTE view `view_t`, the field layers `fldLayer_t` with their tiles, grids and borders (`fldTile_t`, `fldLayerGrid_t`, `fldBorder_t`, the `LAYERF_*` flags), the view and screen constants (`FLD_*`, `SCREEN_*`), the actors' bodies and animations (`fldBody_t`, `fldAnim_t`), the player `fldPlayer_t`, the script and map block `fldMap` (`fldMap_t`, its loop records `scriptLoop_t`) with the map record types it points at (rectangles, areas, actor definitions, sounds) and the inline accessor `Fld_GetRect`, the current rectangle `currentRect`, the map's colour `mapTint`, the records of its program `progRecs` and the table the map programs reach main through, `mapIface` (`mapIface_t`, `MAPREQ_*`), the mouse and controller block `padBlock` (`MOUSEF_*`), the screen (`drawAreas`, `viewMotion`, the window on the field `viewClip` with `VIEWCLIP_*`), the script variables `scriptBlock`, the menu state (`menuState`, `menuState_t`, and the icon rings `menuRing_t`), the item list and the menu globals the menu units share | open (bss commons); shared-headers lane |
| `game_tables.h` | the const game tables 0x80011A90-0x8001E50C, named from their strings: the items (`itemNames`, `itemHelp`, `itemDefs`: `itemDef_t`, `itemName_t`), ARMs (`armNames`, `armDefs`: `armDef_t`, `armAttackUps`, `armUpgradeCosts`), Fast Draws (`fastDrawDefs`: `fastDrawDef_t`), spells (`spellNames`, `spellHelp`, `spellDefs`: `spellDef_t`), Guardians (`guardianDefs`: `guardianDef_t`), enemies (`monsterNames`, `enemySkillNames`, `enemySkillDefs`: `enemySkillDef_t`), the files an action needs (`actionFiles_t`: `enemySkillFiles`, `summonFiles`), the level tables (`charLevels`: `charLevel_t`), character, class, tool, Force, Auto Battle and place names, the option labels and the menu entries (`menuEntry_t`); the constants `ELEM_*`, `ITEM_*`, `RUNE_COUNT`, `SPELL_*`, `FASTDRAW_*`; the fonts in the zero table 0x8001F110-0x80020910 | open (unattributed rodata); shared-headers lane |
| `btl_local.h` | the battle context (`btlCtx_t`), camera and light (`btlCam_t`, `btlLight_t`, `btlMove_t`), group, unit, command and effect types, the models and draw records (`btlObj_t`, `btlModel_t`, the TMD primitives `tmdHeader_t`, `tmdF3_t` .. `tmdTNF3_t`, `btlLineSet_t`, `btlAnimObj_t`), the spawn record (`btlSpawn_t`), the number records, `Btl_SetState`, the battle constants (`BTL_*`, `CAM*`, `LIGHT*`, `GROUP_PARTY`, the unit and battle states `UST_*`/`BST_*`, the unit handlers `UNITH_*`, `OBJF_`/`LSF_`/`MDLF_`/`AOF_`/`SPAWNF_`), the shared battle objects (`btlCtx`, `btlObjs`, ...), the battle overlay prototypes | the battle units together; shared-headers lane |
| `mouse.h` | the PsyQ 3.0 mouse library (`MOUSE.OBJ`), which no SDK header declares: `InitMouse`, `RangeMouse`, `SenseMouse`, `SetMouse`, `MouseRead` and its record `mouseRead_t` (an R6 exception) | shared-headers lane |
| `10770.h` | the main loop: `runFlags` (`RUNF_*`), the map change (`mapChange`, `MAPCHGF_*`), the start (`startState`, `startChoice` with `START_*`), the boot settings (`bootSettings_t`), the frame timing `frameTimer` and its rate test `VSYNC_EVERY`, the OTs, the parameters of the text | 10770 |
| `11D28.h` | the screen: `frameEnvs` (`frameEnv_t`), `displayState` (`displayState_t`), `vsyncMode`, the clear colour, the field view's size (`viewW`/`viewH`) and cull bounds (`cull*`), the menu screens' stack `screenStack`, the GTE screen offset and `projDist` | 11D28 |
| `12B34.h` | the loaders of the common files, the leader's look and the map's block; the sizes of the block's parts (`MAPDATA_SIZE` .. `MAPBLOCK_SIZE`) | 12B34 |
| `6491C.h` | the battle's drawing: `btlStateHandlers`, the model script's sizes (`poseCmdSizes`, `poseAtCmdSizes`), `fieldInBack`, the line count `btlLinesUsed` | 6491C |
| `6824C.h` | the battle's camera and light: the handler types and tables (`btlCamFn_t`, `camEyeHandlers`, `camAtHandlers`, `btlLightFn_t`, `lightHandlers`), the places (`summonEyes`, `summonAt`, `camFixedEye`, `camFixedPlaces`, `camPresets`), the shots (`camShotChances`, `camShotKind`, `camShotStep`, the turn lists) | 6824C |
| `11BCC.h` | the system start-up and shut-down (`Sys_Init`, `Sys_Quit`, `Sys_Reset`), the BIOS reset vector `biosReset` | 11BCC |
| `123A8.h` | the file layer (`Cd_*`): the PCsim name tables (`hostNameTable_t`, `hostFile_t`), the CD positions (`fileLocs` and the per-group views `exeLocs`, `sysLocs`, ...) and file-id lists (`fileIds`, ...); the start-up flags `SYSF_*`, the file ids (`FILE_*`, `EXE_*`, `SYS_*`, `BIN_*`, the order of boot's file list) | 123A8 |
| `51BE4.h` | the sound driver (`Snd_*`): the XA and music track records (`sndXa_t`, `sndTrack_t`), the VAB, sequence and voice tables, the request bits `SND_*`, `TRACKF_*`, `SNDF_*` (its sound records `sndSfx_t` are in `game_state.h`) | 51BE4 |
| `53710.h`, `53D38.h` | the printer (`Sys_VSprintf`, `Sys_Print`; the number buffer, `fontPage_t`); the LZSS images and stream (`Sys_Lz*`) | the unit |
| `1E30C.h` | the VRAM transfer queue (`Gfx_QueueVram`, `vramQueue*`, `VRAMQ_*`), the animated tiles (`tileAnim_t`, `tileAnims`, `TILEANIM_*`) and the animated colours (`clutAnim_t`, `clutAnims`, `CLUTF_*`) | 1E30C |
| `13CAC.h` | the field's frame around the layers: its prototypes by banner (resuming the field, `Sys_ExecOpening`, the resources `Sys_GetResource`; the controllers `Sys_ReadPads` with `PAD_IN`, `padActionMasks`, `padActions`, the mouse `mouseCursor` (`mouseCursor_t`); the view `Gfx_*View*`; the layers `Fld_*Layer*`; the quad lists `quadLists` (`quadList_t`, `quadPair_t`) and the animations `Fld_InitAnim`/`Fld_RunAnim` (`animRes_t`), the rope `grappleRope`/`ropeLines`; the fades `Gfx_*Fade*` with `screenFade` (`screenFade_t`); the draw areas; the place name), the five-point polyline `lineF5_t` and its `setLineF5`, the two records at `fldLayers` (their type is in `game_state.h`), the draw areas `drawAreaPrims`, the field's windows `fldWindows` (`fldWindow_t`) | 13CAC |
| `281D4.h` | the actors of a map (`fldActor_t`, `ACTS_*`, `ACTF_*`; the definitions `actorDef_t`, kinds, areas and the body flags `BODYF_*` are in `game_state.h`), the leader's animation tables, the step and floor sounds | 281D4 |
| `2D704.h` | the field effects: the kinds `FLDFX_*`, the records `fldEffects` (`fldEffect_t`) and their handlers `effectKinds` (`fldEffectKind_t`, `Fld_Start*`/`Fld_Effect*`), spawning and running them (`Fld_SpawnEffect`, `Fld_RunEffects`), the tables of the footprints, the Hanpan and the Grapple, `Fld_BreakActor`; the ground under a place (`Fld_GetQuarterAttr`, `quarterAttrs`, `Fld_ReadTileAhead`, `Fld_FindSlope`, `Fld_BlockStep`) | 2D704 |
| `33EE8.h` | the character, item and spell helpers; the item and spell handler tables (`itemUseFns`: `itemUseFn_t`, `spellFns`: `spellFn_t`) and their prototypes (`Game_Use*`, `Spell_*`); the field script: the command table `scriptCmds` (`scriptCmd_t`, the results `SCR_NEXT`/`SCR_YIELD` and the opcodes it tests, `SCR_*`), the operator table `exprOps` (`exprOp_t`), `scriptResult`, the flags `gameFlags`, and the commands `Fld_Scr*` and operators `Fld_Expr*` | 33EE8 |
| `472B0.h` | the main menu (`Menu_RunMainMenu`, the window numbers `MAINWIN_*`) and the window helpers the menu units share: the cursor (`Menu_MoveCursor`, its results `CURSOR_*`, its sounds `CURSND_*`), the panels, `Menu_WinSetup`, `Menu_WinDrawPanels`; its data and sbss | 472B0 |
| `48D0C.h` | the party menu (`Menu_RunPartyMenu`, `partyMenuChars`) and the main menu's party window (`partyWin*`) | 48D0C |
| `4A38C.h`, `4C9D8.h`, `4E220.h` | the main menu's windows, each with its panels, rects and handler table: Item (`itemWin*`), the item menu (`itemMenuWin*`), Skill (`skillWin*`); Equip (`equipWin*`), the equipment list (`equipListWin*`); Status (`statusWin*`, `debugFlags`), Auto Battle (`autoBattleWin*`), Options (`optionsWin*`, the entries `OPTION_*`). The list they show (`menuListIds`, ..) is in `game_state.h` | the unit |
| `515FC.h` | the Tools windows of the party menu (`toolsWin*`) | 515FC |
| `546B4.h` | the random encounters (`fldEncounter`: `fldEncounter_t`, `ENCF_*`, `encountersOn`) and the wipe that opens a battle (`wipeMode`); the map's encounter tables are in `game_state.h` | 546B4 |
| `4F968.h` | the option pages (`Menu_OptionPage*`, `optionPage*`, `MAINWIN_OPTION_PAGE`), the letters of the debug list of maps (`mapLetters`) | 4F968 |
| `55710.h` | the battle's frame: the battle file (`btlFile_t`, `btlFileGroup_t`, `btlFileSlot_t`), the file tables (`fieldFiles` ..), the image areas (`btlImageArea_t`), the fields (`btlFieldDef_t`, `fieldDefs`), `eventEncounters`, the number counts (`btlNumCount_t`), the debug meter (`meterBar_t`, `meterBars`, ...), `btlEffectsLeft` | 55710 |
| `5BA18.h` | the battle's unit helpers: moves, poses, the encounter, turn order and commands, HP/MP and states, hits, the status window, accessors, targeting, command setters, the files of an action (`Btl_LoadActionFiles`, `AFILES_*`, `actionFileLists`) | 5BA18 |
| `62670.h` | the data of the battle state handlers (`Btl_State*`, by `BTL_STATE_*`) | 62670 |
| `7762C.h` | the battle effects (`btlEffectFns`), the command tables `armCmds`, `fastDrawCmds`, `spellCmds` (`btlSkillCmd_t`), `btlReflects`, the ARMs' aim (`armMuzzles`, `muzzlePos`, `aimPitch`, `armFireFrames`) | 7762C |
| `8CCB8.h` | the hit tables `armFns`, `fastDrawFns`, `enemySkillFns`, `guardianFns` (`armFn_t`, `fastDrawFn_t`, `skillFn_t`), the effects from kind 100 (`btlUpperEffectFns`, `btlEffectFn_t`), the menu screens (`MSCREEN_*`, `Menu_EnterScreen`) | 8CCB8 |
| `6C9EC.h` | the battle's messages and numbers (`BTLNUM_*`), the battle menu's picks, a unit's stats, elements, state timers and Force gauge (`GAUGE_*`), the hits taken (`HITF_*`), `Btl_ForEachUnit` (`UNITS_*`); its data (`btlMessageKinds`, `confusedSpots`, `boostStates`, `timedStates`, `forceGain`, `secondCmdMember`, `nextHitByGroup`, `btlMessageText`, ...) | 6C9EC |
| `7D52C.h` | the commands of the monsters' skills: the kinds `enemySkillKinds` (`enemySkillKind_t`, `ESKF_*`), the commands `enemySkillCmds`, their driver `Btl_RunEnemySkill`; the commands of the items "Heal Berry" to "Sheriff Whop" (`Btl_ItemCmd*`) | 7D52C |
| `7EDCC.h` | the item and Guardian commands (`itemCmds`, `guardianCmds`), the effects of a unit's states, the battle menu: its two rings (`battleMenuIcons`, `battleMenuSprites`, `battleMenuRing`, `MENUCLOSE_*`), its windows (`battleMenuWindows`, the window numbers `BTLWIN_*`), the monsters' window (`btlMonsterWin*`, `monsterWin*`), `savedParty` | 7EDCC |
| `827E4.h`, `83188.h` | the battle menu's member windows: the party window (827E4); the unit formation, status, item and skill windows and the item checks (83188); their panels, rect lists, handler tables, `formationOld`/`formationNew`/`formationCursors`, `statusGaugePolys`, `dualCastPicked`, `skillTargetBits` | the unit |
| `858BC.h` | the Force window (`Btl_ForceWin*`), the TMD converter (`Btl_TmdConv*`; `tmdConv_t`, `btlMeshHeader_t`), the monsters' AI (`monsterAiFns`, `monsterAiFn_t`, `Btl_Ai*`, `aiSkillRates`, `aiRunRates`), the Auto Battle lists and helpers (`Btl_ListAuto*`, `Btl_FindAuto*`, `Btl_AutoHealBerry*`; `autoArmOrder`, `autoFastDrawOrder`, `autoSpellOrder`), Rudy's and Jack's plans (`Btl_Rudy*`, `Btl_Jack*`; `rudy*`/`jack*` tables) | 858BC |
| `1EE88.h`, `1EEF4.h` | the party on the field: the map programs (`Fld_*MapProgram`, `Fld_DoMapRequests`), the party and a new game (`Game_InitNewGame`, `Game_FindInParty`, `Fld_SetMap`; `charStarts`, `charStart_t`), momentum, the player's steps (`Fld_Step*`, `Fld_Start*`, `Fld_End*`, the tints), the walk, `Fld_RunPlayer`, `Fld_Frame`; its data (`vehicleBoarded`, `dirPadBits`, `pushX`/`pushZ`, `dashMaxSpeed`, `momentum`, `liftShadow`, `stripSpeeds`/`stripOffsets`, ...) | the unit |
| `712B4.h` | the party's unit handlers (`Btl_Party*`, by `UNITH_*`), the Force start sequences `forceStartKinds`, the Guardian's model `guardianModel` (`btlModelTex_t`), `savedBattleView`, the files of the action `actionFiles` and its `.sbss` | 712B4 |
| `74684.h` | the handler tables `partyHandlers` and `monsterHandlers`, their dispatchers, the monsters' unit handlers (`Btl_Monster*`), the rays of a beaten monster (`beatenRays`) | 74684 |
| `8ACEC.h` | the rest of Jack's Auto Battle (`Btl_JackSurvival`, `Btl_JackReserve`, `Btl_JackAutoTurn`, `Btl_JackAutoCmd`) | 8ACEC |
| `8B14C.h` | Cecilia's Auto Battle (`Btl_Cecilia*`, by `autoBattleNames`) and its tables (`ceciliaDefendPcts`, `ceciliaHealPcts`, `ceciliaBalancedKinds`, `ceciliaHealOrder`), the ARM accessors (`Btl_GetArmDef`, `Game_IsArmUsable`, `Game_GetArmTarget`) | 8B14C |
| `966F8.h` | the save data put back in place (`Game_RestoreSave`, `saveBlock`, `workBuffer`), the name entry screen (`Menu_*NameEntry*`, `name*`, `NAME_*`, `NAMEBTN_*`) | 966F8 |
| `97C70.h` | the shops' screens: their shared panels and state (`shop*`), buying and selling (`SHOPTEXT_*`, `BUYFIT_*`, `buyStats`), the ARMs' stats (`Game_GetArm*`) and upgrade (`ARMTEXT_*`), the Magic Guild (`GUILDTEXT_*`, `GUILD_*`), the ammunition (`RELOADTEXT_*`) | 97C70 |
| `9E058.h` | the button configuration (`Menu_*Controller*`, `controller*`, `CTRLROW_*`, `CTRLTEXT_*`), `Menu_DrawMagicMap`, `screenPanelRect` | 9E058 |
| `9EC7C.h` | three menu screens: the Magic Map (`Menu_*MagicMap*`, `mapDots`), the screen saver (`Menu_*Saver*`, `saverWork_t`, `saverIcon_t`), "Best 5 Runners!!" (`Menu_*BestRunners*`, `bestRunners_t`) | 9EC7C |

## Units other programs link as well

`11BCC`, `123A8`, `1E30C`, `51BE4`, `53D38` and `53710` are also linked into SCUS_946.08 and OPENING.EXE
(`reports/units.md`, section 9). Their source and their headers are the same in every program: the
headers here are those programs' declarations of these files too, and the objects they reach keep
main's names there (`config/symbols.boot.txt`, `symbols.opening.txt`). A change to such a header or
file has to keep all three byte gates green.

A lane that owns a unit edits that unit's header. Changes to a subsystem header (a shared type, a
shared object, a fold) go through the shared-headers lane or the orchestrator, so that two lanes
never declare the same object.
