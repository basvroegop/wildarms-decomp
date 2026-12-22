// btl_guardian_life.h -- what cdgd16's btl_guardian_life.c defines: the effect of Odoryuk, the
// Guardian of the Life Rune (BIN\CDGD.BIN entry 16). Names invented (R7), the file's too

#ifndef CDGD16_BTL_GUARDIAN_LIFE_H
#define CDGD16_BTL_GUARDIAN_LIFE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_PUFFS            ( FXKIND_OVERLAY + 30 )  // Btl_EffectPuffs
#define FXKIND_BLAST            ( FXKIND_OVERLAY + 31 )  // Btl_EffectBlast
#define FXKIND_FALL             ( FXKIND_OVERLAY + 74 )  // Btl_EffectFall

// .data (still assembly: asm/cdgd16/data/1420.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunOdoryukCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunOdoryukCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamBlastHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnPuffs( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBlast( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnFall( btlCtx_t *ctx );

#endif /* CDGD16_BTL_GUARDIAN_LIFE_H */
