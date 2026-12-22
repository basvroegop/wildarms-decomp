// btl_guardian_love.h -- what cdgd18's btl_guardian_love.c defines: the effect of Raftina, the
// Guardian of the Love Rune (BIN\CDGD.BIN entry 18). Names invented (R7), the file's too

#ifndef CDGD18_BTL_GUARDIAN_LOVE_H
#define CDGD18_BTL_GUARDIAN_LOVE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_RISE_RING        ( FXKIND_OVERLAY + 35 )  // Btl_EffectRiseRing
#define FXKIND_GATHER           ( FXKIND_OVERLAY + 36 )  // Btl_EffectGather
#define FXKIND_PUFFS            ( FXKIND_OVERLAY + 37 )  // Btl_EffectPuffs
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 77 )  // Btl_EffectWhirl

// .data (still assembly: asm/cdgd18/data/18EC.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunRaftinaCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunRaftinaCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamGrown( btlCtx_t *ctx );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnRiseRing( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                        VECTOR *pos );
s32  Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                      VECTOR *pos );
s32  Btl_SpawnPuffs( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );

#endif /* CDGD18_BTL_GUARDIAN_LOVE_H */
