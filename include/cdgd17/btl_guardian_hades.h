// btl_guardian_hades.h -- what cdgd17's btl_guardian_hades.c defines: the attack of Duras Drum, the
// Guardian of the Hades Rune (BIN\CDGD.BIN entry 17). Names invented (R7), the file's too

#ifndef CDGD17_BTL_GUARDIAN_HADES_H
#define CDGD17_BTL_GUARDIAN_HADES_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 41 )  // Btl_EffectBarrage
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 42 )  // Btl_EffectWhirl
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 75 )  // Btl_EffectShots
#define FXKIND_SHOT_TRAIL       ( FXKIND_OVERLAY + 76 )  // Btl_EffectShotTrail

// .data (still assembly)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunDurasDrumCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern CVECTOR whirlColors[8];              // the colours of Btl_EffectWhirl (0 or 1 per channel)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunDurasDrumCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnBigWhirl( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnShotTrail( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest );

#endif /* CDGD17_BTL_GUARDIAN_HADES_H */
