// btl_guardian_wind.h -- what cdgd03's btl_guardian_wind.c defines: the attack of Fengalon, the
// Guardian of the Wind Rune (BIN\CDGD.BIN entry 3). Names invented (R7), the file's too

#ifndef CDGD03_BTL_GUARDIAN_WIND_H
#define CDGD03_BTL_GUARDIAN_WIND_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 7 )   // Btl_EffectShots
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 8 )   // Btl_EffectShards
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 62 )  // Btl_EffectWhirl

// .data (still assembly: asm/cdgd03/data/1A30.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunFengalonCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunFengalonCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD03_BTL_GUARDIAN_WIND_H */
