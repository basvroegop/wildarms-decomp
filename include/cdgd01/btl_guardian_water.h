// btl_guardian_water.h -- what cdgd01's btl_guardian_water.c defines: the attack of Stoldark, the
// Guardian of the Water Rune (BIN\CDGD.BIN entry 1). Names invented (R7), the file's too

#ifndef CDGD01_BTL_GUARDIAN_WATER_H
#define CDGD01_BTL_GUARDIAN_WATER_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 2 )   // Btl_EffectShots
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 3 )   // Btl_EffectShards
#define FXKIND_JETS             ( FXKIND_OVERLAY + 59 )  // Btl_EffectJets
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 60 )  // Btl_EffectWhirl

// .data (still assembly: asm/cdgd01/data/1B40.data.s)
extern s32     guardianAnims[2][5];         // per highGuardian the animations of
                                            // Btl_RunStoldarkCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack
extern s32     cmdFrames;                   // frames since step 0 of Btl_RunStoldarkCmd

/* ===== The command ===== */

s32  Btl_RunStoldarkCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

// the command passes all of them obj (retail sets a1), which only Btl_CamEnter and
// Btl_CamEnterHigh read
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrownHigh( btlCtx_t *ctx );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );
s32  Btl_SpawnJets( btlCtx_t *ctx, VECTOR *pos, SVECTOR *rot );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );

#endif /* CDGD01_BTL_GUARDIAN_WATER_H */
