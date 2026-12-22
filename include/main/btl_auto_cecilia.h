// btl_auto_cecilia.h -- what btl_auto_cecilia.c defines: Cecilia's Auto Battle and the ARM
// accessors

#ifndef MAIN_BTL_AUTO_CECILIA_H
#define MAIN_BTL_AUTO_CECILIA_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

// this unit's .data and .sdata (still asm data; invented names, R7). A plan is the character's
// autoBattle - 1: 0 "All Out", 1 "Balanced", 2 "Defense", 3 "Survival", 4 "Reserve"
// (autoBattleNames)
extern s16 ceciliaDefendPcts[6];    /* by plan: the HP percentage under which Cecilia defends when
                                       nothing can heal her (Btl_CeciliaAutoDefend); 0 never */
extern s16 ceciliaHealPcts[5][3];   /* by plan and party slot: the HP percentage under which
                                       Cecilia heals the member (Btl_CeciliaAutoRecover); 0 never */
extern u8  ceciliaBalancedKinds[4]; /* the spellDef_t.targets bits (TARGET_*) "Balanced" looks
                                       for, in turn (Btl_CeciliaBalanced) */
extern s16 ceciliaHealOrder[4];     /* the party slots in the order Cecilia looks after them:
                                       Rudy, Cecilia, Jack (Btl_CeciliaAutoRecover) */

//
// btl_auto_cecilia.c
//
s32 Btl_CeciliaCast( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 group,
                     s32 target, s32 id );
s32 Btl_AutoDefendMember( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 ward, s32 which );
s32 Btl_CeciliaAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32 Btl_CeciliaAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32 Btl_CeciliaPickSpell( btlCtx_t *ctx, s32 mask );
s32 Btl_CeciliaAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32 Btl_CeciliaBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32 Btl_CeciliaDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32 Btl_CeciliaSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32 Btl_CeciliaReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_CeciliaAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_CeciliaAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );
armDef_t *Btl_GetArmDef( s32 id );
s32 Game_IsArmUsable( s32 id );
s32 Game_GetArmTarget( s32 id );
u8 func_8009D8B4( s32 id );

#endif /* MAIN_BTL_AUTO_CECILIA_H */
