// btl_guardian_triton.h -- what cdgd08's btl_guardian_triton.c defines: the attack of Lucadia, the
// Guardian of the Triton Rune (BIN\CDGD.BIN entry 8). Names invented (R7), the file's too

#ifndef CDGD08_BTL_GUARDIAN_TRITON_H
#define CDGD08_BTL_GUARDIAN_TRITON_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_RIPPLE           ( FXKIND_OVERLAY + 12 )  // Btl_EffectRipple
#define FXKIND_BLAST            ( FXKIND_OVERLAY + 13 )  // Btl_EffectBlast
#define FXKIND_SURGE            ( FXKIND_OVERLAY + 14 )  // Btl_EffectSurge

// .data (still assembly: asm/cdgd08/data/12BC.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunLucadiaCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunLucadiaCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamAbove( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamBelow( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnRipple( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, VECTOR *pos );
s32  Btl_SpawnBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnSurge( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, VECTOR *pos );

#endif /* CDGD08_BTL_GUARDIAN_TRITON_H */
