// btl_fastdrawhit.h -- what btl_fastdrawhit.c defines: the hits of Jack's Fast Draws

#ifndef MAIN_BTL_FASTDRAWHIT_H
#define MAIN_BTL_FASTDRAWHIT_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

// A Fast Draw's skill handler (fastDrawFns, by kind: fastDrawNames; invented name, R7): the kind,
// the list slot, the target's group and slot.
// RULE-EXCEPTION: R25, no parameter list: Btl_UseFastDraw calls the handlers with five arguments,
// Game_UseFastDraw with two (id, target)
typedef s32 (*fastDrawFn_t)();

// this unit's .data (still asm)
extern s8               fastDrawLuckBonus[8];   // added to a Fast Draw's chance, by Jack's luck, as
                                                // btl_armhit's armLuckBonus
extern s16              trumpCardPowers[6];     // the power of "Trump Card" by trumpCardLevel
                                                // (1000 for Jack's hp below a tenth)
extern fastDrawFn_t     fastDrawFns[16];        // by Fast Draw kind (Btl_UseFastDraw)

// this unit's .sdata
extern s16              trumpCardLevel;     // 0..4 by Jack's hp (Btl_SetTrumpCardLevel)
extern s16              slashRaveHits;      // the hits of "Slash Rave" (Btl_RollSlashRaveHit),
                                            // up to 10

//
// btl_fastdrawhit.c
//
fastDrawDef_t *Btl_GetFastDrawDef( s32 id );
s32  Game_IsFastDrawUsable( s32 id );   // flag 0x1 (RUNF_BATTLE) or 0x2 of the record
s32  Game_GetFastDrawTarget( s32 id );
s32  Btl_GetFastDrawClass( s32 id );    // the first byte of id's fastDrawDefs record
s32  Btl_GetFastDrawHitChance( s32 id );           // its hitChance
s32  Btl_CanPayFastDraw( s32 i );
s32  Btl_PayFastDraw( btlUnit_t *unit, s32 i );
void func_8009E154( void );                         // empty
void func_8009E15C( void );                         // empty
s32  Btl_FastDrawChance( btlCtx_t *ctx, s32 range, s32 chance );
s32  Btl_FastDrawDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
s32  Btl_FastDrawFullDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
void Btl_SetTrumpCardLevel( btlCtx_t *ctx, s32 arg1 );  // arg1: Btl_FastDrawTrickster passes 0,
                                                        // unread
s32  Btl_RollSlashRaveHit( btlCtx_t *ctx, s32 tries );
// fastDrawFns handlers (Btl_UseFastDraw)
s32  Btl_FastDrawHitPsychoCrack( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSonicBuster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitHealBlade( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitTrickster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitDivideShot( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSoulBreaker( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitShadowBind( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSlashRave( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Game_UseFastDraw( void );                      // no value (falls off the end)
s32  Btl_UseFastDraw( btlCtx_t *ctx );              // the last handler's result

#endif /* MAIN_BTL_FASTDRAWHIT_H */
