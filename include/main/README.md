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
header the units of one subsystem share. A unit header has the name of its unit (`menu_party.h` for
`menu_party.c`); a unit that is split gives each new file its own header. The unit names are invented
(R7): prefix of the subsystem, then the topic. `reports/units.md` has the plan of the files (section
11) and the old names, which were file offsets (section 12). `menu_text.c`, `menu_panel.c`, `menu_sprite.c`,
`menu_window.c` and `menu_prim.c`, one file until lane 140, have one header between them: the subsystem header
`menu_window.h`, with a section per file.

Globals with a clear role have invented lowerCamel names without prefix (R7; `gameState`,
`fldView`, `mainMenuWindows`), given in `config/symbols.main.txt` ("Game globals with invented
names") so that the asm, the overlays and the boot/opening stand-ins use them too. The others
keep their `D_` placeholder until their role is clear.

## The headers

| header | holds | owner |
|---|---|---|
| `main.h` | the umbrella: includes the subsystem headers, then the unit headers in link order | shared-headers lane |
| `menu_window.h` | panels, windows (`menuPanel_t`, `menuWindow_t`, `menuWindowHandler_t`), window descriptors, menu icons and sprites (the menus `MENU_*`), the text box (`menuTextBox_t`, `TEXTBOX_*`), menu_prim's primitive pools; the empty panel list `noPanels`, the window list and stack, `mainMenuWindows`; the prototypes of the five files | menu_text, menu_panel, menu_sprite, menu_window, menu_prim (the window system); shared types: shared-headers lane |
| `game_state.h` | the step macros `STEP_UP`/`STEP_DOWN` (gfx_fade, fld_player, menu_sprite), the game state `gameState` (`gameState_t`, the party `gameParty_t`, the characters `gameChar_t` with `CHAR_*` and the equipment slots `EQUIP_*`, the inventory and skill lists (`armSlot_t`, `fastDrawSlot_t`), the Force records `forceRecord_t`, the per-character places `fldPlace_t` and the vehicles `gameVehicle_t`), the party list `partyList`, the settings `gameSettings` (`gameSettings_t`, named by the option pages; `SOUND_*`, `MVS_*`), the GTE view `view_t`, the field layers `fldLayer_t` with their tiles, grids and borders (`fldTile_t`, `fldLayerGrid_t`, `fldBorder_t`, the `LAYERF_*` flags), the view and screen constants (`FLD_*`, `SCREEN_*`), the actors' bodies and animations (`fldBody_t`, `fldAnim_t`), the player `fldPlayer_t`, the script and map block `fldMap` (`fldMap_t`, its loop records `scriptLoop_t`) with the map record types it points at (rectangles, areas, actor definitions, sounds) and the inline accessor `Fld_GetRect`, the current rectangle `currentRect`, the map's colour `mapTint`, the records of its program `progRecs` and the table the map programs reach main through, `mapIface` (`mapIface_t`, `MAPREQ_*`), the mouse and controller block `padBlock` (`MOUSEF_*`), the screen (`drawAreas`, `viewMotion`, the window on the field `viewClip` with `VIEWCLIP_*`), the script variables `scriptBlock`, the menu state (`menuState`, `menuState_t`, and the icon rings `menuRing_t`), the item list and the menu globals the menu units share | open (bss commons); shared-headers lane |
| `game_tables.h` | the const game tables 0x80011A90-0x8001E50C, named from their strings: the items (`itemNames`, `itemHelp`, `itemDefs`: `itemDef_t`, `itemName_t`), ARMs (`armNames`, `armDefs`: `armDef_t`, `armAttackUps`, `armUpgradeCosts`), Fast Draws (`fastDrawDefs`: `fastDrawDef_t`), spells (`spellNames`, `spellHelp`, `spellDefs`: `spellDef_t`), Guardians (`guardianDefs`: `guardianDef_t`), enemies (`monsterNames`, `enemySkillNames`, `enemySkillDefs`: `enemySkillDef_t`), the files an action needs (`actionFiles_t`: `enemySkillFiles`, `summonFiles`), the level tables (`charLevels`: `charLevel_t`), character, class, tool, Force, Auto Battle and place names, the option labels and the menu entries (`menuEntry_t`); the constants `ELEM_*`, `ITEM_*`, `RUNE_COUNT`, `SPELL_*`, `FASTDRAW_*`; the fonts in the zero table 0x8001F110-0x80020910 | open (unattributed rodata); shared-headers lane |
| `btl_local.h` | the battle context (`btlCtx_t`), camera and light (`btlCam_t`, `btlLight_t`, `btlMove_t`), group, unit, command (`btlCmd_t`, `btlSkillCmd_t`) and effect types (`btlEffect_t`, `btlEffectArg_t`), the handler type of the enemies' and Guardians' hits (`skillFn_t`), the models and draw records (`btlObj_t`, `btlModel_t`, the TMD primitives `tmdHeader_t`, `tmdF3_t` .. `tmdTNF3_t`, `btlLineSet_t`, `btlAnimObj_t`), the spawn record (`btlSpawn_t`), the number records, `Btl_SetState`, the battle constants (`BTL_*`, `CAM*`, `LIGHT*`, `GROUP_PARTY`, the unit and battle states `UST_*`/`BST_*`, the unit handlers `UNITH_*`, `OBJF_`/`LSF_`/`MDLF_`/`AOF_`/`SPAWNF_`), the shared battle objects (`btlCtx`, `btlObjs`, `btlEffectArgs`, ...), the battle overlay prototypes | the battle units together; shared-headers lane |
| `mouse.h` | the PsyQ 3.0 mouse library (`MOUSE.OBJ`), which no SDK header declares: `InitMouse`, `RangeMouse`, `SenseMouse`, `SetMouse`, `MouseRead` and its record `mouseRead_t` (an R6 exception) | shared-headers lane |
| `sys_main.h` | the main loop: `runFlags` (`RUNF_*`), the map change (`mapChange`, `MAPCHGF_*`), the start (`startState`, `startChoice` with `START_*`), the boot settings (`bootSettings_t`), the frame timing `frameTimer` and its rate test `VSYNC_EVERY`, the OTs, the parameters of the text | sys_main |
| `gfx_screen.h` | the screen: `frameEnvs` (`frameEnv_t`), `displayState` (`displayState_t`), `vsyncMode`, the clear colour, the field view's size (`viewW`/`viewH`) and cull bounds (`cull*`), the GTE screen offset and `projDist` | gfx_screen |
| `fld_load.h` | the loaders of the common files, the leader's look and the map's block; the sizes of the block's parts (`MAPDATA_SIZE` .. `MAPBLOCK_SIZE`) | fld_load |
| `btl_anim.h` | the battle's state handlers `btlStateHandlers`, the model script's part commands and their sizes (`poseCmdSizes`, `poseAtCmdSizes`), the animated sprites | btl_anim |
| `btl_draw.h` | the battle's drawing: the meshes, models, TMDs and line sets, `fieldInBack` | btl_draw |
| `btl_camera.h` | the battle's camera and light: the handler types and tables (`btlCamFn_t`, `camEyeHandlers`, `camAtHandlers`, `btlLightFn_t`, `lightHandlers`), the places (`summonEyes`, `summonAt`, `camFixedEye`, `camFixedPlaces`, `camPresets`), the rings of lines | btl_camera |
| `btl_shot.h` | the camera's shots (`Btl_Shot*`, `Btl_Pick*Shot`, `camShotChances`, `camShotStep`, the turn lists) | btl_shot |
| `sys_init.h` | the system start-up and shut-down (`Sys_Init`, `Sys_Quit`, `Sys_Reset`), the BIOS reset vector `biosReset` | sys_init |
| `cd_file.h` | the file layer (`Cd_*`): the PCsim name tables (`hostNameTable_t`, `hostFile_t`), the CD positions (`fileLocs` and the per-group views `exeLocs`, `sysLocs`, ...) and file-id lists (`fileIds`, ...); the start-up flags `SYSF_*`, the file ids (`FILE_*`, `EXE_*`, `SYS_*`, `BIN_*`, the order of boot's file list) | cd_file |
| `snd_driver.h` | the sound driver (`Snd_*`): the XA and music track records (`sndXa_t`, `sndTrack_t`), the VAB, sequence and voice tables, the request bits `SND_*`, `TRACKF_*`, `SNDF_*` (its sound records `sndSfx_t` are in `game_state.h`) | snd_driver |
| `sys_print.h`, `sys_lz.h` | the printer (`Sys_VSprintf`, `Sys_Print`; the number buffer, `fontPage_t`); the LZSS images and stream (`Sys_Lz*`) | the unit |
| `gfx_vram.h` | the VRAM transfer queue (`Gfx_QueueVram`, `vramQueue*`, `VRAMQ_*`), the animated tiles (`tileAnim_t`, `tileAnims`, `TILEANIM_*`) and the animated colours (`clutAnim_t`, `clutAnims`, `CLUTF_*`) | gfx_vram |
| `sys_res.h` | resuming the field (`Fld_ReloadMap`, `Fld_Resume`), `Sys_ExecOpening`, `Menu_EnterOverlayScreen`, the resources (`Sys_GetResource`, `Sys_GetDevBuffer`) and their fixed buffers (`syBuffer` .. `utBuffer`, `lastResource`, `mapImagesEnd`) | sys_res |
| `sys_pad.h` | the controllers (`Sys_ReadPads` with `PAD_IN`, `padActionMasks`, `padActions`, `padHeld`, `padReleased`) and the mouse (`mouseCursor`: `mouseCursor_t`) | sys_pad |
| `fld_layerinit.h` | the view (`Gfx_*View*`), the layers' colours, rectangles and set-up (`Fld_SetBgColour`, `Fld_FindRect`, `Fld_EnterRect`, `Fld_LoadLayers`, `Fld_InitLayers`; `scrollBounds`, `fldLayerCount`, `bgR`/`bgG`/`bgB`) | fld_layerinit |
| `fld_layer.h` | drawing the layers (`Fld_DrawLayer`, `Fld_UpdateLayers`, `Fld_AddLayers`), the view's motion; the two records at `fldLayers` (their type is in `game_state.h`), the layers' primitive pools, counts, grids and points, `fldView`; the field's windows `fldWindows` (`fldWindow_t`); the five-point polyline `lineF5_t` and its `setLineF5` | fld_layer |
| `fld_anim.h` | the quad lists `quadLists` (`quadList_t`, `quadPair_t`) and the animations `Fld_InitAnim`/`Fld_RunAnim` (`animRes_t`), `iconCorners`, the rope `grappleRope`/`ropeLines` | fld_anim |
| `gfx_fade.h` | the fades (`Gfx_*Fade*`, `screenFade`: `screenFade_t`), the draw areas (`drawAreaPrims`, `screenAreaPrims`), the place name (`Fld_DrawPlaceName`, `placeName*`) | gfx_fade |
| `fld_leaderanim.h` | the leader's animation (`Fld_PickLeaderAnim`), its tables by state and direction (`standAnims`/`standFlags` ..), the step and floor sounds (`stepSound`, `pushFloorSound`, `hurtSound`) | fld_leaderanim |
| `fld_actor.h` | the actors of a map (`fldActor_t`, `ACTS_*`, `ACTF_*`, `fldActors`, `actorCount`; the definitions `actorDef_t`, kinds, areas and the body flags `BODYF_*` are in `game_state.h`): step and facing, setting up, finding, the placed areas, the script's calls | fld_actor |
| `fld_actorstate.h` | the actors' state handlers (`actorStateFns`, by `ACTS_*`), starting a bounce or a fall, updating and drawing the actors, `actorShadow`, `actorView` | fld_actorstate |
| `fld_effect.h` | the field effects: the kinds `FLDFX_*`, the records `fldEffects` (`fldEffect_t`) and their handlers `effectKinds` (`fldEffectKind_t`, `Fld_Start*`/`Fld_Effect*`), spawning and running them (`Fld_SpawnEffect`, `Fld_RunEffects`), the tables of the footprints, the Hanpan and the Grapple, `Fld_BreakActor` | fld_effect |
| `fld_ground.h` | the ground under a place (`Fld_GetQuarterAttr`, `quarterAttrs`, `Fld_ReadTileAhead`, `groundAhead`, `Fld_FindSlope`, `Fld_BlockStep`) | fld_ground |
| `fld_contact.h` | the field's bodies against the leader and the actors (`Fld_StopAtLeader`, `Fld_MoveAgainstActors`, `Fld_TouchActors`, `Fld_FindActorAt`; `pushFrames`), the world map's zoom near its places (`Fld_*ViewZoom`, `viewZoomTarget`) | fld_contact |
| `menu_list.h` | filling and sorting the list the item, skill and equipment windows show (`Menu_Fill*List`, `Menu_SortItems`; the list itself, `menuListIds`, .., is in `game_state.h`), the text colours (`Menu_*Colour`), `Game_GetCharLook` | menu_list |
| `game_item.h` | the item list, equipment, stats, levels and steps (`Game_CountItem`, `Game_Equip`, `Game_CalcStats`, `Game_AddExp`, `Fld_CountSteps`; `conditionSteps`, `stateWalk*`), the item handler table `itemUseFns` (`itemUseFn_t`) and its handlers `Game_Use*`, `Btl_UseItem` | game_item |
| `game_spell.h` | the spell handler table `spellFns` (`spellFn_t`) and its handlers `Spell_*`, casting (`Game_CastSpell`, `Btl_CastSpell`, `Game_IsSpellUsable`, `Game_PaySpell`), `Btl_AddHp` | game_spell |
| `fld_tool.h` | the player's tools (`Fld_StartTool`, `Fld_RunTool`, `Fld_ResetTools`), their counters (`gloveTime`, `tearDropCount`, .., `grappleState`), `radarOffsetX`/`Z` | fld_tool |
| `fld_script.h` | the view size and the map's start (`Fld_SetViewSize`, `Fld_LoadMapData`, `Fld_StartMap`; `keepPartyPlace`, `encounterDelay`), the areas (`currentArea`, `nextArea`, `areaGlow`, `Fld_UpdateArea`), the field script: the command table `scriptCmds` (`scriptCmd_t`, the results `SCR_NEXT`/`SCR_YIELD` and the opcodes it tests, `SCR_*`), the commands `Fld_Scr*`, starting and running a script (`Fld_Start*Script`, `Fld_RunScript`) | fld_script |
| `fld_expr.h` | the script's expressions: the operator table `exprOps` (`exprOp_t`), the operators and variables `Fld_Expr*`, `Fld_ScrEval`, map offsets (`Fld_MapPtr`), the flags (`Game_SetFlag`, `Game_ClearFlag`, `Game_TestFlag`; `gameFlags` is in `game_save.h`), `Game_ChangeItem` | fld_expr |
| `menu_main.h` | the main menu (`Menu_RunMainMenu`, the window numbers `MAINWIN_*`) and the window helpers the menu units share: the cursor (`Menu_MoveCursor`, its results `CURSOR_*`, its sounds `CURSND_*`), the panels, `Menu_WinSetup`, `Menu_WinDrawPanels`; its data and sbss | menu_main |
| `menu_party.h` | the party menu (`Menu_RunPartyMenu`, `partyMenuChars`) and the main menu's party window (`partyWin*`) | menu_party |
| `menu_item.h`, `menu_skill.h`, `menu_equip.h`, `menu_status.h` | the main menu's windows, each with its panels, rects and handler table: Item (`itemWin*`) and the item menu (`itemMenuWin*`); Skill (`skillWin*`); Equip (`equipWin*`), the equipment list (`equipListWin*`); Status (`statusWin*`), Auto Battle (`autoBattleWin*`), Options (`optionsWin*`, the entries `OPTION_*`). The list they show (`menuListIds`, ..) is in `game_state.h` | the unit |
| `menu_tools.h` | the Tools windows of the party menu (`toolsWin*`) | menu_tools |
| `fld_encounter.h` | the random encounters (`fldEncounter`: `fldEncounter_t`, `ENCF_*`, `encountersOn`) and the wipe that opens a battle (`wipeMode`); the map's encounter tables are in `game_state.h` | fld_encounter |
| `menu_optionpage.h` | the option pages (`Menu_OptionPage*`, `optionPage*`, `MAINWIN_OPTION_PAGE`), the letters of the debug list of maps (`mapLetters`) | menu_optionpage |
| `sys_meter.h` | the debug meter (`meterBar_t`, `meterBars`, `meterPrims`, ..) and keys (`Sys_DebugKeys`, `viewTurnSteps`), the player's mode characters (`Fld_DrawModeChars`) | sys_meter |
| `btl_main.h` | the battle's frame: the battle file (`btlFile_t`, `btlFileGroup_t`, `btlFileSlot_t`), the file tables (`fieldFiles` ..), the image areas (`btlImageArea_t`), the fields (`btlFieldDef_t`, `fieldDefs`), `eventEncounters`, the number counts (`btlNumCount_t`), the block drawers, `btlEffectsLeft`; the commons it defines (`btlEncounter`, `btlLinesUsed`, `camShotKind`, `actionFiles`, `effectOverlay`, `btlHoldFrames`, `actingObjId`, ..) | btl_main |
| `btl_util.h` | chances and draws (`Btl_Chance`, `Btl_PickWeighted`, `Btl_Vary`), the steps of a move (`Btl_StepMove`, `Btl_RunMove`) | btl_util |
| `btl_model.h` | the frame rate (`btlFrameSteps`), angles, textures, views and moves, the units' poses and animations, free objects, the menu's callbacks, the encounter and the backdrop | btl_model |
| `btl_turn.h` | surprise, running, the turn order and the commands, HP, MP, states and abilities, hits and damage, with their chance tables | btl_turn |
| `btl_status.h` | the party's status window, the scale of the light and of a unit, the files of an action (`Btl_LoadActionFiles`, `AFILES_*`, `actionFileLists`), shaking, the animated sprites' set-up | btl_status |
| `btl_target.h` | the accessors of a unit (`Btl_GetUnit*`), picking and counting targets (`COUNT_*`), the setters of the party's commands, the queries | btl_target |
| `btl_state.h` | the data of the battle state handlers (`Btl_State*`, by `BTL_STATE_*`) | btl_state |
| `btl_effect.h` | the battle effects (`btlEffectFns`, `Btl_StartEffect`, `Btl_RunEffects`), the tints and lights of the field, the light and the models | btl_effect |
| `btl_armcmd.h`, `btl_fastdrawcmd.h`, `btl_spellcmd.h` | the commands of the ARMs (`armCmds`; their aim: `armMuzzles`, `muzzlePos`, `aimPitch`, `armFireFrames`), of the Fast Draws (`fastDrawCmds`) and of the spells (`spellCmds`, `btlReflects`), each with its drivers; the record of the first two, `btlSkillCmd_t`, is in `btl_local.h` | the unit |
| `btl_armhit.h`, `btl_fastdrawhit.h`, `btl_enemyhit.h`, `btl_guardianhit.h` | the hits of the ARMs (`armFns`, `armFn_t`; the accessors of `armDefs`), the Fast Draws (`fastDrawFns`, `fastDrawFn_t`; the accessors of `fastDrawDefs`; `trumpCardLevel`, `slashRaveHits`), the enemies' skills (`enemySkillFns`) and the Guardians (`guardianFns`), each with its driver; the handler type of the last two, `skillFn_t`, is in `btl_local.h` | the unit |
| `btl_upperstart.h` | the effects from kind 100: their tables (`btlUpperEffectFns`, `btlOverlayEffectFns`, the overlays' `cdefNNEffectFns`; `btlEffectFn_t`), helpers, runner (`Btl_RunUpperEffects`) and starters | btl_upperstart |
| `btl_uppereffect.h` | the handlers of the effects from kind 100 (`Btl_Effect*`) | btl_uppereffect |
| `menu_screen.h` | the menu screens (`MSCREEN_*`, `Menu_EnterScreen`), their stack (`screenStack`, `screenDepth`, `screenArgs`), the panels and rects of the load, save and editor screens (`saveSlot`, `saveCard`, `SAVEMODE_*`), main's view of UT0.OVR's menu functions | menu_screen |
| `btl_unit.h` | the battle's messages and numbers (`BTLNUM_*`), the battle menu's picks, a unit's stats, elements, state timers and Force gauge (`GAUGE_*`), the hits taken (`HITF_*`), `Btl_ForEachUnit` (`UNITS_*`); its data (`btlMessageKinds`, `confusedSpots`, `boostStates`, `timedStates`, `forceGain`, `secondCmdMember`, `nextHitByGroup`, `btlMessageText`, ...) | btl_unit |
| `btl_enemycmd.h` | the commands of the monsters' skills: the kinds `enemySkillKinds` (`enemySkillKind_t`, `ESKF_*`), the commands `enemySkillCmds`, their driver `Btl_RunEnemySkill` | btl_enemycmd |
| `btl_itemcmd.h` | the commands of the items and the Guardians: `itemCmds`, `guardianCmds`, `Btl_ItemCmd*`, `Btl_RunItemCmd`, `Btl_RunGuardianCmd` | btl_itemcmd |
| `btl_stateeffect.h` | the effects of a unit's states (`Btl_*StateEffect*`) | btl_stateeffect |
| `btl_menu.h` | the battle menu: its two rings (`battleMenuIcons`, `battleMenuSprites`, `battleMenuRing`, `MENUCLOSE_*`), its windows (`battleMenuWindows`, the window numbers `BTLWIN_*`), `savedParty` | btl_menu |
| `btl_monsterwin.h` | the monsters' window of the battle menu (`btlMonsterWin*`, `monsterWin*`) | btl_monsterwin |
| `btl_partywin.h`, `btl_memberwin.h` | the battle menu's member windows: the party window (btl_partywin); the unit formation, status, item and skill windows and the item checks (btl_memberwin); their panels, rect lists, handler tables, `formationOld`/`formationNew`/`formationCursors`, `statusGaugePolys`, `dualCastPicked`, `skillTargetBits` | the unit |
| `btl_forcewin.h` | the Force window of the battle menu (`Btl_ForceWin*`, its rect list and handler table) | btl_forcewin |
| `btl_tmd.h` | the TMD converter (`Btl_TmdConv*`, `Btl_ConvertTmd`; `tmdConv_t`, `btlMeshHeader_t`) | btl_tmd |
| `btl_ai.h` | the monsters' AI (`monsterAiFns`, `monsterAiFn_t`, `Btl_Ai*`, `Btl_RunMonsterAi`, `aiSkillRates`, `aiRunRates`) | btl_ai |
| `btl_auto.h` | the Auto Battle's lists, helpers and turn (`Btl_ListAuto*`, `Btl_FindAuto*`, `Btl_AutoHealBerry*`, `Btl_AutoTurn`, `Btl_PickAutoCmd`; `autoArmOrder`, `autoFastDrawOrder`, `autoSpellOrder`) | btl_auto |
| `btl_auto_rudy.h`, `btl_auto_jack.h` | Rudy's and Jack's Auto Battle (`Btl_Rudy*`, `Btl_Jack*`, by `autoBattleNames`) and their tables (`rudy*`/`jack*` `DefendPcts`, `HealPcts`, `BalancedMasks`, `HealOrder`) | the unit |
| `fld_program.h` | the map programs (`Fld_*MapProgram`, `Fld_DoMapRequests`) | fld_program |
| `fld_party.h` | the party and a new game (`Game_InitNewGame`, `Game_FindInParty`, `Fld_SetLeader` with `leaderId`, `Fld_SetMap`; `charStarts`, `charStart_t`; `returnArea`, `forcedEnemySkill`) | fld_party |
| `fld_player.h` | the player on the field: `Fld_Init`, momentum, the player's steps (`Fld_Step*`, `Fld_Start*`, `Fld_End*`, the tints), the walk, `Fld_RunPlayer`, `Fld_Frame`; its data (`vehicleBoarded`, `dirPadBits`, `pushX`/`pushZ`, `dashMaxSpeed`, `momentum`, `windowsOn`, `fldRunning`, `toolRequest`, `liftShadow`, `stripSpeeds`/`stripOffsets`, ...) | fld_player |
| `btl_party.h` | the party's unit handlers (`Btl_Party*`, by `UNITH_*`), their table `partyHandlers` and dispatcher `Btl_RunPartyHandler`, the Force start sequences `forceStartKinds`, the Guardian's model `guardianModel` (`btlModelTex_t`), `savedBattleView` and its `.sbss` | btl_party |
| `btl_monster.h` | the monsters' unit handlers (`Btl_Monster*`), their table `monsterHandlers` and dispatcher `Btl_RunMonsterHandler`, the rays of a beaten monster (`beatenRays`) | btl_monster |
| `btl_auto_cecilia.h` | Cecilia's Auto Battle (`Btl_Cecilia*`, by `autoBattleNames`) and its tables (`ceciliaDefendPcts`, `ceciliaHealPcts`, `ceciliaBalancedKinds`, `ceciliaHealOrder`) | btl_auto_cecilia |
| `game_save.h` | the save data put back in place (`Game_RestoreSave`, `Game_GetSavedMap`, `saveBlock`, `workBuffer`, `savedMap`), the flags `gameFlags` | game_save |
| `menu_name.h` | the name entry screen (`Menu_*NameEntry*`, `name*`, `NAME_*`, `NAMEBTN_*`) | menu_name |
| `menu_shop.h` | the shops' screens: their shared panels and state (`shop*`), buying and selling (`SHOPTEXT_*`, `BUYFIT_*`, `buyStats`), the ARMs' stats (`Game_GetArm*`) and upgrade (`ARMTEXT_*`), the Magic Guild (`GUILDTEXT_*`, `GUILD_*`), the ammunition (`RELOADTEXT_*`) | menu_shop |
| `menu_controller.h` | the button configuration (`Menu_*Controller*`, `controller*`, `CTRLROW_*`, `CTRLTEXT_*`), `screenPanelRect` | menu_controller |
| `menu_map.h` | the Magic Map, a menu screen (`Menu_*MagicMap*`, `mapDots`, `MAPDOT_LEADER`) | menu_map |
| `menu_saver.h` | the screen saver, a menu screen (`Menu_*Saver*`, `saverWork_t`, `saverIcon_t`) | menu_saver |
| `menu_runners.h` | "Best 5 Runners!!", a menu screen (`Menu_*BestRunners*`, `bestRunners_t`) | menu_runners |

## Units other programs link as well

`sys_init`, `cd_file`, `gfx_vram`, `snd_driver`, `sys_lz` and `sys_print` are also linked into SCUS_946.08 and
OPENING.EXE (`reports/units.md`, section 9). Their source and their headers are the same in every program: the
headers here are those programs' declarations of these files too, and the objects they reach keep main's names
there (`config/symbols.boot.txt`, `symbols.opening.txt`). A change to such a header or file has to keep all
three byte gates green.

A lane that owns a unit edits that unit's header. Changes to a subsystem header (a shared type, a
shared object, a fold) go through the shared-headers lane or the orchestrator, so that two lanes
never declare the same object.
