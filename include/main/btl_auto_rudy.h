// btl_auto_rudy.h -- what btl_auto_rudy.c defines: Rudy's Auto Battle

#ifndef MAIN_BTL_AUTO_RUDY_H
#define MAIN_BTL_AUTO_RUDY_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data, in order (invented names, R7)
extern s16  rudyDefendPcts[6];      // per plan: the HP percentage at which Rudy defends, 0 never
                                    // (Btl_RudyAutoDefend; as btl_auto_cecilia's ceciliaDefendPcts)
extern s16  rudyHealPcts[5][3];     // per plan and character id: the HP percentage at which Rudy
                                    // heals that member, 0 never (Btl_RudyAutoRecover)
extern u8   rudyBalancedMasks[];    // the target bits Btl_RudyBalanced scans by; unsized: GCC
                                    // puts it in .data

// this unit's .sdata: the order in which Rudy looks after the party (character ids;
// Btl_RudyAutoRecover puts Jack and Cecilia in a random order; as btl_auto_cecilia's
// ceciliaHealOrder)
extern s16  rudyHealOrder[4];

//
// btl_auto_rudy.c (the function names are invented, R7)
//

s32  Btl_RudyAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudySurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_RudyAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RudyAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_BTL_AUTO_RUDY_H */
