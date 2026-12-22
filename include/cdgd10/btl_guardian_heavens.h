// btl_guardian_heavens.h -- what cdgd10's btl_guardian_heavens.c defines: the attack of Solus Emsu,
// the Guardian of the Heavens Rune (BIN\CDGD.BIN entry 10). Names invented (R7), the file's too

#ifndef CDGD10_BTL_GUARDIAN_HEAVENS_H
#define CDGD10_BTL_GUARDIAN_HEAVENS_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_RAYS             ( FXKIND_OVERLAY + 32 )  // Btl_EffectRays
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 33 )  // Btl_EffectShards
#define FXKIND_HALO             ( FXKIND_OVERLAY + 34 )  // Btl_EffectHalo
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 68 )  // Btl_EffectBarrage
#define FXKIND_PILLAR           ( FXKIND_OVERLAY + 69 )  // Btl_EffectPillar

// .data (still assembly: asm/cdgd10/data/1A38.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunSolusEmsuCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern CVECTOR pillarColors[8];             // the colours of Btl_EffectPillar, picked at random
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern u8      attackStarted;               // the attack is on its way
extern s32     lightColor[3];               // the light's colour (r, g, b), which grows during the
                                            // attack

/* ===== The command ===== */

s32  Btl_RunSolusEmsuCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnHalo( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos );
s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_SpawnPillar( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD10_BTL_GUARDIAN_HEAVENS_H */
