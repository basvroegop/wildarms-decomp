// btl_auto_jack.h -- what btl_auto_jack.c defines: Jack's Auto Battle

#ifndef MAIN_BTL_AUTO_JACK_H
#define MAIN_BTL_AUTO_JACK_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data, in order (invented names, R7)
extern s16  jackDefendPcts[6];      // as rudyDefendPcts, for Jack (Btl_JackAutoDefend)
extern s16  jackHealPcts[5][3];     // as rudyHealPcts, for Jack (Btl_JackAutoRecover)
extern u8   jackBalancedMasks[];    // as rudyBalancedMasks (Btl_JackBalanced)

// this unit's .sdata: the order in which Jack looks after the party (character ids; as
// btl_auto_cecilia's ceciliaHealOrder)
extern s16  jackHealOrder[4];

//
// btl_auto_jack.c (the function names are invented, R7)
//

s32  Btl_JackAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s16  Btl_CheckFastDrawTarget( btlCtx_t *ctx, btlUnit_t *unit, s16 id );
s32  Btl_JackAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_JackDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_JackAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_BTL_AUTO_JACK_H */
