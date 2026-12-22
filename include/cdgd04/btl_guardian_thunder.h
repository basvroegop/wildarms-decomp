// btl_guardian_thunder.h -- what cdgd04's btl_guardian_thunder.c defines: the attack of Nua Shakks,
// the Guardian of the Thunder Rune (BIN\CDGD.BIN entry 4). Names invented (R7), the file's too

#ifndef CDGD04_BTL_GUARDIAN_THUNDER_H
#define CDGD04_BTL_GUARDIAN_THUNDER_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_CHARGE           ( FXKIND_OVERLAY + 23 )  // Btl_EffectCharge
#define FXKIND_ARC              ( FXKIND_OVERLAY + 24 )  // Btl_EffectArc
#define FXKIND_BOLT             ( FXKIND_OVERLAY + 25 )  // Btl_EffectBolt

// .data (still assembly)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunNuaShakksCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern u8      arcsStarted;                 // the arcs are on their way

/* ===== The command ===== */

s32  Btl_RunNuaShakksCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamChargeHigh( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnCharge( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                      VECTOR *pos, s32 dy, s32 dz );
void Btl_SpawnArc( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos );
s32  Btl_SpawnBolt( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDGD04_BTL_GUARDIAN_THUNDER_H */
