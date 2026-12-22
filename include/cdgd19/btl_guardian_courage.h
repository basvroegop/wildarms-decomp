// btl_guardian_courage.h -- what cdgd19's btl_guardian_courage.c defines: the attack of Justine,
// the Guardian of the Courage Rune (BIN\CDGD.BIN entry 19). Names invented (R7), the file's too

#ifndef CDGD19_BTL_GUARDIAN_COURAGE_H
#define CDGD19_BTL_GUARDIAN_COURAGE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 38 )  // Btl_EffectBarrage
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 39 )  // Btl_EffectWhirl
#define FXKIND_DASH             ( FXKIND_OVERLAY + 40 )  // Btl_EffectDash
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 78 )  // Btl_EffectShots
#define FXKIND_SHOT_TRAIL       ( FXKIND_OVERLAY + 79 )  // Btl_EffectShotTrail

// .data (still assembly)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunJustineCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern CVECTOR whirlColors[8];              // the colours of Btl_EffectWhirl (0 or 1 per channel)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunJustineCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnDash( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBigWhirl( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnShotTrail( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest );

#endif /* CDGD19_BTL_GUARDIAN_COURAGE_H */
