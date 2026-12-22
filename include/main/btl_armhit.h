// btl_armhit.h -- what btl_armhit.c defines: the hits of Rudy's ARMs and the accessors of
// armDefs

#ifndef MAIN_BTL_ARMHIT_H
#define MAIN_BTL_ARMHIT_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

// An ARM's skill handler (armFns, by ARM id: armNames; invented name, R7): the ARM id, its list
// slot i, the target's group and slot and n shots.
// RULE-EXCEPTION: R25, no parameter list: Btl_FireArm calls the ARM handlers with six arguments,
// Game_UseArm with two (id, target)
typedef s32 (*armFn_t)();

// this unit's .data (still asm)
extern s8               armLuckBonus[8];        // added to an ARM's chance, by Rudy's luck
                                                // (STAT_LUCK, "WORST" .. "BEST": -20 .. 20)
extern armFn_t          armFns[8];              // by ARM id (Btl_FireArm)

//
// btl_armhit.c
//
/* The accessors of armDefs */
armDef_t *Btl_GetArmDef( s32 id );
s32 Game_IsArmUsable( s32 id );
s32 Game_GetArmTarget( s32 id );
u8 func_8009D8B4( s32 id );

/* The hits */
// RULE-EXCEPTION: R25, Btl_GetArmBulletsLeft (u16) has no declaration: btl_unit's
// Btl_CanAffordSkill returns its result without masking it, as an undeclared (int) call
u16  Btl_UseArmBullet( btlCtx_t *ctx );            // returns the count left
void func_8009D950( void );                         // empty
void func_8009D958( void );                         // empty
s32  Btl_ArmChance( btlCtx_t *ctx, s32 range, s32 chance );
s32  Btl_RollArmShot( btlCtx_t *ctx, btlUnit_t *target, s32 i );   // -1: a miss
// armFns handlers (Btl_FireArm)
s32  Btl_ArmHit( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  Btl_ArmHitRocket( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  Game_UseArm( void );                           // no value (falls off the end)
s32  Btl_FireArm( btlCtx_t *ctx, s32 slot, s32 n );

#endif /* MAIN_BTL_ARMHIT_H */
