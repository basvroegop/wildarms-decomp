// 6C9EC.h -- what 6C9EC.c defines (signatures from the call sites)

#ifndef MAIN_6C9EC_H
#define MAIN_6C9EC_H

#include "common.h"
#include "main/menu_window.h"
#include "main/btl_local.h"

// this unit's .data (still asm)
extern u8   btlMessageKinds[72];         // the kind of each message id (Btl_ShowMessage's switch)
// D_800C9468: func_8007F42C was compiled against a larger object (decision R in AGENTS.md); 6C9EC.c
// defines D_800C9468_AS_ARRAY and declares it itself
#ifndef D_800C9468_AS_ARRAY
extern u8   D_800C9468[4];          // state bits 11..14 (func_8007F42C)
#endif
extern VECTOR confusedSpots[8];            // the targets Btl_PickConfusedSpot picks from
extern s16  boostStates[5];          // state bits (padded to 6 entries, like the next two) whose
extern s16  boostStats[5];          // values raise the unk_DE stat of this index (Btl_ApplyStateStats),
extern s16  sonicVisionBoosts[5];          // by this many more for character 1 with force 3
extern s16  timedStates[];           // state bits, -1 ends (Btl_StepUnitStates)
extern s16  timedBattleStates[];           // state bits, -1 ends (Btl_StepBattleStates)
extern s16  stateEndChances[10];         // chances in 0x200, by counter (Btl_StepBattleState)
extern s32  counterLuckChances[5];          // chances in 100, by a unit's stats[STAT_LUCK] (Btl_TryCounter)

// this unit's .sdata
extern s32  forceGain;             // set by Btl_GainForce for Btl_UpdateGauge
extern u8   secondCmdMember;             // 1-based unit of group 4, 0 for none

// .sbss this unit reaches through $gp (defined here): what Btl_StartTakeHit copies to a unit's
// hitByGroup, hitBySlot (Btl_FlinchTargetsBy sets them)
extern s32  nextHitByGroup;
extern s32  nextHitBySlot;

// this unit's .bss (still asm): the message text Btl_ShowMessage builds (the asm labels at +0xA
// and +0x11 are places in it)
extern char btlMessageText[0x30];

//
// 6C9EC.c
//
void Btl_PrintMessage( UnkStruct_80114CD0 *box, s32 arg1 );
// RULE-EXCEPTION: R25, no parameter list: the callee reads six arguments (arg4 a word at 0x40,
// arg5 a halfword at 0x44 of its caller's frame); 62670, 7EDCC and 8CCB8 pass six, 712B4 and
// 74684 seven, and 33EE8's Game_UseSpellItem seven on one path and six on the other
void Btl_ShowMessage();
s32  Btl_CountNums( btlCtx_t *ctx );
void Btl_SetNumDigits( btlNum_t *num, btlObj_t *obj, s32 value );
void Btl_ShowNum( s32 kind, s32 group, s32 slot );
void func_8007E064( s32 kind );
void Btl_DrawTargetCursor( u_long *ot, menuPanel_t *panel, s32 id, s32 arg3 );
void Btl_ListMonsters( u8 *arg0, u8 *arg1, btlCtx_t *ctx );
s32  Btl_IsSkillUsable( s32 id, s32 member );
s32  Btl_GetSkillTarget( s32 id, s32 member );
s32  Btl_CanAffordSkill( s32 index, s32 id, s32 member );
s32  Btl_GetMpLeft( s32 id );
s32  Btl_GetItemCountLeft( s32 slot );
void Btl_ListRunes( void );
void Btl_CopyPartyList( void );
void Btl_PickRun( menuWindow_t *win );
void Btl_PickFight( menuWindow_t *win );
// 858BC's func_80096504 calls it without this prototype and with two arguments (decision A)
#ifndef FUNC_8007EA84_UNPROTOTYPED
void Btl_PickAttack( menuWindow_t *win, s32 slot, s32 which );
#endif
void Btl_PickDefend( menuWindow_t *win, s32 slot, s32 which );
// RULE-EXCEPTION: R25, no parameter list: the definition takes ( menuWindow_t *win, s32 slot,
// s32 id, s32 target, s32 kind ); its only caller, 83188's func_80095BF4, passes five arguments
// three times and four once (retail stores no fifth argument before that call)
void Btl_PickSkill();
void func_8007EC70( menuWindow_t *win, s32 slot, s32 id, s32 which );
void Btl_PickItem( menuWindow_t *win, s32 slot, s32 id, s32 target, s32 which, s32 group );
void Btl_PickGuardian( menuWindow_t *win, s32 slot, s32 id, s32 kind );
void Btl_CountDefends( btlCtx_t *ctx, s32 id );
void Btl_CountMemberDefends( menuWindow_t *win, s32 i );
void Btl_PickMonsterTarget( menuWindow_t *win, u8 *groups, u8 *slots, s32 slot, s32 arg4 );
void Btl_PickPartyTarget( menuWindow_t *win, s32 slot, s32 arg2 );
void Btl_SwapOrderPlace( s32 slot, s32 arg1 );
s32  Btl_NextOrderPlace( s32 slot, s32 value, s32 dir );
s32  Btl_FindReadyMember( menuWindow_t *win, s32 slot, s32 dir );
u8   func_8007F42C( btlUnit_t *unit, u8 flags );
void Btl_PickConfusedSpot( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move );
void Btl_LoadMonsterStats( btlUnit_t *unit );
void Btl_SetupStats( btlUnit_t *unit, s32 mode );
void Btl_ApplyStateStats( btlUnit_t *unit );
void Btl_RefreshUnits( s32 flag );     // updates every unit of the party and the groups with flag
void Btl_ApplyTurnStates( void );
s32  Btl_ResistsState( btlUnit_t *unit, s32 mode );          // whether the unit is closed to mode
void Btl_LoadElements( btlUnit_t *unit );
s32  Btl_ElementFactor( btlUnit_t *unit );
s32  Btl_SetupElements( btlUnit_t *unit, s32 mode );
s32  Btl_ApplyStateElements( btlUnit_t *unit );
void Btl_AddPercent( s16 *value, s16 percent, s32 max );   // a battle unit's stats (Btl_ApplyStateStats)
void Btl_StepUnitStates( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StepBattleStates( btlStates_t *state );
void Btl_StepUnitState( btlUnit_t *unit, s32 bit );
void Btl_StepBattleState( btlStates_t *state, s32 bit );
void Btl_StepAllStates( void );
void Btl_EndHide( btlUnit_t *unit, btlObj_t *obj );
void Btl_WakeUp( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_GainForce( btlUnit_t *unit, s32 arg1 );
s32  Btl_UpdateGauge( btlUnit_t *unit, s32 kind );
void Game_InitForces( void );        // party slots' gameState.unk_414 from D_800D2CAC
s32  Btl_StartTakeHit( btlCtx_t *ctx, btlUnit_t *unit, s32 flags );                 // no value (implicit int)
void Btl_StartTakeHits( btlCtx_t *ctx, s32 group, s32 slot, s32 kind );
void Btl_SpellHitTargets( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_SpellHitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_HitTargets( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_HitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_FlinchTargets( btlCtx_t *ctx, s32 group, s32 slot );
void Btl_FlinchTargetsBy( btlCtx_t *ctx, s32 group, s32 slot, btlUnit_t *other );
                                // kind 12, with other's group and slot as the unit's hitByGroup/hitBySlot
s32  Btl_TakeDamage( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot );
s32  Btl_ForEachUnit( btlCtx_t *ctx, s32 arg1 );
void Btl_PaySpell( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_TryCounter( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_GetMonsterAnim( btlUnit_t *unit );
u8   *Btl_GetMonsterAnimFrames( btlUnit_t *unit );
s32  Btl_GetMonsterMoveKind( btlUnit_t *unit );
s32  Btl_GetMonsterCmdMoveKind( btlUnit_t *unit );
s32  func_80081BA0( btlUnit_t *unit );
s32  Btl_TryReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_GetSpellAmount( btlCtx_t *ctx, btlUnit_t *target, s32 flag );
s32  Btl_TryAbsorbMagic( btlCtx_t *ctx, btlUnit_t *unit );                 // 1 when it acted

#endif /* MAIN_6C9EC_H */
