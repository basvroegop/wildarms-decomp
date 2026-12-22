// btl_guardian_hope.h -- what cdgd20's btl_guardian_hope.c defines: the attack of Zephyr, the
// Guardian of the Hope Rune (BIN\CDGD.BIN entry 20). Names invented (R7), the file's too

#ifndef CDGD20_BTL_GUARDIAN_HOPE_H
#define CDGD20_BTL_GUARDIAN_HOPE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 21 )  // Btl_EffectBarrage
#define FXKIND_CRACK            ( FXKIND_OVERLAY + 22 )  // Btl_EffectCrack
#define FXKIND_GATHER           ( FXKIND_OVERLAY + 80 )  // Btl_EffectGather
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 81 )  // Btl_EffectWhirl

// .data (still assembly: asm/cdgd20/data/1894.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of Btl_RunZephyrCmd's
                                            // steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz); its
                                            // red grows during the barrage

/* ===== The command ===== */

s32  Btl_RunZephyrCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamChargeHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnCrack( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnGather( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDGD20_BTL_GUARDIAN_HOPE_H */
