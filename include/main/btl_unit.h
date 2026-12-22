// btl_unit.h -- what btl_unit.c defines: the battle's messages and numbers, the battle menu's
// picks, a unit's stats, elements, state timers and Force gauge, the hits it takes, the steps over
// every unit, the monsters' animation helpers (signatures from the call sites)

#ifndef MAIN_BTL_UNIT_H
#define MAIN_BTL_UNIT_H

#include "common.h"
#include "main/menu_window.h"
#include "main/btl_local.h"

// The kinds of a number record (btlNum_t.kind; invented names, R7): what Btl_ShowNum puts up and
// btl_main's Btl_DrawNums draws (kind 0 fades out, 4..6 stand at the unit, kind 5 in CLUT row 14,
// kind 6 in the font's)
#define BTLNUM_TURN             0       // the turn counter: a 64 x 16 word and ctx->rounds
#define BTLNUM_DAMAGE           4       // a unit's hitAmount, without its sign
#define BTLNUM_HEAL             5       // the same, for HP or MP won back
#define BTLNUM_MISS             6       // "MISS!" (the callers set hitAmount -1)

// What Btl_UpdateGauge does to a unit's Force gauge (btlUnit_t.gauge, forceLevel; invented
// names, R7)
#define GAUGE_LOAD              0       // from the party slot's gameState.forces record
#define GAUGE_CLEAR_FORCE       2       // no Force command in use (force, forceCost 0)
#define GAUGE_PAY               3       // takes the Force command's forceCost off
#define GAUGE_GAIN              4       // adds forceGain (Btl_GainForce): a new level shows
#define GAUGE_LEVEL             5       // forceLevel from the gauge, one per 25
#define GAUGE_RESET             99      // gauge 0 (the unit is down, Btl_TakeDamage)

// The flags of a hit taken (Btl_StartTakeHit, Btl_StartTakeHits; invented names, R7)
#define HITF_DAMAGE             0x1     // counts in hits and goes on to UNITH_DAMAGE; without it
                                        // the unit gets flag 0x8 and goes back to UNITH_IDLE
#define HITF_SPELL              0x2     // a spell: not taken under UST_SUCTION or ABIL_ABSORB_MAGIC
                                        // (Btl_TryAbsorbMagic takes it as MP)
#define HITF_BY_NEXT            0x4     // the hitter is nextHitByGroup, nextHitBySlot, not ctx's
#define HITF_FLINCH             0x8     // the unit's flag 0x100: the hit animation plays
                                        // (Btl_PartyReact, Btl_MonsterReact)

// The modes of Btl_ForEachUnit (invented names, R7): one step over the party (in partyList
// order), then over the units of the monster groups in use; some count
#define UNITS_RUN               0       // runs each unit's handler (UNITH_*)
#define UNITS_BUSY              1       // the sum of the handlers: 0 when all are idle
#define UNITS_CLEAR_CMDS        2       // Btl_ClearCmds
#define UNITS_CANCEL_FORCE      3       // Btl_CancelForce
#define UNITS_STEP_STATES       4       // the state timers (Btl_StepUnitStates)
#define UNITS_COUNT_HELPLESS    5       // the monsters asleep or under UST_NULLIFY (Btl_TryRun)
#define UNITS_STEP_PARTY        6       // the party's moves (running away); those still going
#define UNITS_COME_BACK         7       // after a failed escape: the party turns round, the
                                        // monsters come back in one after the other
#define UNITS_STEP_MONSTERS     8       // the monsters' moves of UNITS_COME_BACK; those still going
#define UNITS_TURN_ROUND        9       // the standing party turns round
#define UNITS_CLEAR_FLAGS       10      // every flag but 0x4000
#define UNITS_ANIM_FLAG         11      // clears the model's animation flag 0x8
#define UNITS_AUTO_CMDS         12      // a standing party unit on Auto Battle picks its command
                                        // (btl_auto's Btl_AutoTurn)
#define UNITS_MARK_DOWN         13      // flag 0x200 for a party unit that is not standing
#define UNITS_COUNT_BOSSES      14      // the monsters with MONF_BOSS

// this unit's .data (still asm; invented names, R7)
extern u8   btlMessageKinds[72];    // by message id: how Btl_ShowMessage builds it
// D_800C9468: func_8007F42C was compiled against a larger object (decision R in AGENTS.md);
// btl_unit.c defines D_800C9468_AS_ARRAY and declares it itself
#ifndef D_800C9468_AS_ARRAY
extern u8   D_800C9468[4];          // state bits 11..14 (func_8007F42C)
#endif
extern VECTOR confusedSpots[8];     // where a confused unit's attack goes (Btl_PickConfusedSpot)
extern s16  boostStates[5];         // the states that raise a stat (padded to 6 entries, like the
extern s16  boostStats[5];          // next two): UST_HYPER .. UST_PROTECT, the STAT_* each raises
extern s16  sonicVisionBoosts[5];   // (Btl_ApplyStateStats) and by how much more for Jack under
                                    // FORCE_SONIC_VISION, also without the state
extern s16  timedStates[];          // the unit states that time out, -1 ends (Btl_StepUnitStates)
extern s16  timedBattleStates[];    // the battle's, -1 ends (Btl_StepBattleStates)
extern s16  stateEndChances[10];    // a timed state's chance in 0x200 to end, by its counter
extern s32  counterLuckChances[5];  // a counter's chance in 100, by stats[STAT_LUCK]
                                    // (Btl_TryCounter)

// this unit's .sdata
extern s32  forceGain;              // what GAUGE_GAIN adds (Btl_GainForce sets it from forceGains)
extern u8   secondCmdMember;        // 1 + the party slot whose Force 4 ran its second command
                                    // (Btl_ForEachUnit), 0 for none: btl_state pays its Force

// .sbss this unit reaches through $gp (defined here): the hitter Btl_StartTakeHit gives a unit
// with HITF_BY_NEXT (Btl_FlinchTargetsBy sets them)
extern s32  nextHitByGroup;
extern s32  nextHitBySlot;

// this unit's .bss (still asm): the message text Btl_ShowMessage builds (the asm labels at +0xA
// and +0x11 are places in it)
extern char btlMessageText[0x30];

//
// btl_unit.c
//

/* ===== Messages ===== */
void Btl_PrintMessage( btlBox_t *box, s32 arg1 );
// RULE-EXCEPTION: R25, no parameter list: the callee reads six arguments (arg4 a word at 0x40,
// arg5 a halfword at 0x44 of its caller's frame); btl_state, btl_itemcmd and btl_fastdrawhit ..
// btl_guardianhit pass six, btl_party and btl_monster seven, and game_item's Game_UseSpellItem
// seven on one path and six on the other
void Btl_ShowMessage();

/* ===== Numbers ===== */
s32  Btl_CountNums( btlCtx_t *ctx );
void Btl_SetNumDigits( btlNum_t *num, btlObj_t *obj, s32 value );
void Btl_ShowNum( s32 kind, s32 group, s32 slot );
void func_8007E064( s32 kind );

/* ===== The battle menu: targets, skills, items ===== */
void Btl_DrawTargetCursor( u_long *ot, menuPanel_t *panel, s32 id, s32 arg3 );
void Btl_ListMonsters( u8 *groups, u8 *slots, btlCtx_t *ctx );
s32  Btl_IsSkillUsable( s32 id, s32 member );
s32  Btl_GetSkillTarget( s32 id, s32 member );
s32  Btl_CanAffordSkill( s32 index, s32 id, s32 member );
s32  Btl_GetMpLeft( s32 id );
s32  Btl_GetItemCountLeft( s32 slot );
void Btl_ListRunes( void );

/* ===== The battle menu: the picks ===== */
void Btl_CopyPartyList( void );
void Btl_PickRun( menuWindow_t *win );
void Btl_PickFight( menuWindow_t *win );
// btl_forcewin's Btl_ForceWinUpdate calls it without this prototype and with two arguments
// (decision A)
#ifndef FUNC_8007EA84_UNPROTOTYPED
void Btl_PickAttack( menuWindow_t *win, s32 slot, s32 which );
#endif
void Btl_PickDefend( menuWindow_t *win, s32 slot, s32 which );
// RULE-EXCEPTION: R25, no parameter list: the definition takes ( menuWindow_t *win, s32 slot,
// s32 id, s32 entry, s32 kind ); its only caller, btl_memberwin's Btl_SkillWinUpdate, passes five
// arguments three times and four once (retail stores no fifth argument before that call)
void Btl_PickSkill();
void Btl_SetCmdArg( menuWindow_t *win, s32 slot, s32 id, s32 which );
void Btl_PickItem( menuWindow_t *win, s32 slot, s32 id, s32 entry, s32 which, s32 group );
void Btl_PickGuardian( menuWindow_t *win, s32 slot, s32 id, s32 kind );
void Btl_CountDefends( btlCtx_t *ctx, s32 id );
void Btl_CountMemberDefends( menuWindow_t *win, s32 i );
void Btl_PickMonsterTarget( menuWindow_t *win, u8 *groups, u8 *slots, s32 slot, s32 arg4 );
void Btl_PickPartyTarget( menuWindow_t *win, s32 slot, s32 arg2 );
void Btl_SwapOrderPlace( s32 slot, s32 value );
s32  Btl_NextOrderPlace( s32 slot, s32 value, s32 dir );
s32  Btl_FindReadyMember( menuWindow_t *win, s32 slot, s32 dir );

/* ===== Stats ===== */
u8   func_8007F42C( btlUnit_t *unit, u8 flags );
void Btl_PickConfusedSpot( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move );
void Btl_LoadMonsterStats( btlUnit_t *unit );
void Btl_SetupStats( btlUnit_t *unit, s32 mode );
void Btl_ApplyStateStats( btlUnit_t *unit );
void Btl_RefreshUnits( s32 flag );  // Btl_SetupStats, Btl_SetupElements with flag on every unit
void Btl_ApplyTurnStates( void );

/* ===== States and elements ===== */
s32  Btl_ResistsState( btlUnit_t *unit, s32 mode );         // whether the unit is closed to mode
void Btl_LoadElements( btlUnit_t *unit );
s32  Btl_ElementFactor( btlUnit_t *unit );
s32  Btl_SetupElements( btlUnit_t *unit, s32 mode );
s32  Btl_ApplyStateElements( btlUnit_t *unit );
void Btl_AddPercent( s16 *value, s16 percent, s32 max );    // a stat or the HP of a character

/* ===== State timers ===== */
void Btl_StepUnitStates( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StepBattleStates( btlStates_t *state );
void Btl_StepUnitState( btlUnit_t *unit, s32 bit );
void Btl_StepBattleState( btlStates_t *state, s32 bit );
void Btl_StepAllStates( void );
void Btl_EndHide( btlUnit_t *unit, btlObj_t *obj );
void Btl_WakeUp( btlCtx_t *ctx, btlUnit_t *unit );

/* ===== The Force gauge ===== */
void Btl_GainForce( btlUnit_t *unit, s32 kind );
s32  Btl_UpdateGauge( btlUnit_t *unit, s32 kind );
void Game_InitForces( void );       // every party slot's gameState.forces from startForce

/* ===== Hits taken ===== */
s32  Btl_StartTakeHit( btlCtx_t *ctx, btlUnit_t *unit, s32 flags );    // no value (implicit int)
void Btl_StartTakeHits( btlCtx_t *ctx, s32 group, s32 slot, s32 flags );
void Btl_SpellHitTargets( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_SpellHitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_HitTargets( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_HitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_FlinchTargets( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_FlinchTargetsBy( btlCtx_t *ctx, s32 group, s32 slot, btlUnit_t *other );
s32  Btl_TakeDamage( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot );

/* ===== Every unit ===== */
s32  Btl_ForEachUnit( btlCtx_t *ctx, s32 mode );

/* ===== Counters and spell costs ===== */
s32  Btl_TryCounter( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_PaySpell( btlCtx_t *ctx, btlUnit_t *unit );

/* ===== The monsters' animations ===== */
s32  Btl_GetMonsterAnim( btlUnit_t *unit );
u8   *Btl_GetMonsterAnimFrames( btlUnit_t *unit );
s32  Btl_GetMonsterMoveKind( btlUnit_t *unit );
s32  Btl_GetMonsterCmdMoveKind( btlUnit_t *unit );
s32  Btl_GetMonsterHitIndex( btlUnit_t *unit );

/* ===== Spells: reflect, amount, absorb ===== */
s32  Btl_TryReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_GetSpellAmount( btlCtx_t *ctx, btlUnit_t *target, s32 flag );
s32  Btl_TryAbsorbMagic( btlCtx_t *ctx, btlUnit_t *unit );  // 1 when it acted

#endif /* MAIN_BTL_UNIT_H */
