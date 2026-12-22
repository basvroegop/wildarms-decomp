// btl_guardian_castle.h -- what cdgd15's btl_guardian_castle.c defines: the effect of Zeldukes, the
// Guardian of the Castle Rune (BIN\CDGD.BIN entry 15). Names invented (R7), the file's too

#ifndef CDGD15_BTL_GUARDIAN_CASTLE_H
#define CDGD15_BTL_GUARDIAN_CASTLE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_RAYS             ( FXKIND_OVERLAY + 45 )  // Btl_EffectRays
#define FXKIND_BLAST            ( FXKIND_OVERLAY + 46 )  // Btl_EffectBlast
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 47 )  // Btl_EffectBarrage
#define FXKIND_PILLAR           ( FXKIND_OVERLAY + 48 )  // Btl_EffectPillar
#define FXKIND_GATHER           ( FXKIND_OVERLAY + 49 )  // Btl_EffectGather

// .data (still assembly; asm/cdgd15/data/1894.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunZeldukesCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern CVECTOR pillarColors[8];             // the colours of Btl_EffectPillar, picked at random
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunZeldukesCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamGrown( btlCtx_t *ctx );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                      VECTOR *pos );
void Btl_SpawnPillar( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBlast( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBarrage( btlCtx_t *ctx, VECTOR *pos );

#endif /* CDGD15_BTL_GUARDIAN_CASTLE_H */
