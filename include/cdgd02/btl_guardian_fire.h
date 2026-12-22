// btl_guardian_fire.h -- what cdgd02's btl_guardian_fire.c defines: the attack of Moa Gault, the
// Guardian of the Fire Rune (BIN\CDGD.BIN entry 2). Names invented (R7), the file's too

#ifndef CDGD02_BTL_GUARDIAN_FIRE_H
#define CDGD02_BTL_GUARDIAN_FIRE_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_SHOTS            ( FXKIND_OVERLAY + 4 )   // Btl_EffectShots
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 5 )   // Btl_EffectShards
#define FXKIND_PUFFS            ( FXKIND_OVERLAY + 6 )   // Btl_EffectPuffs
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 61 )  // Btl_EffectWhirl

// .data (still assembly: asm/cdgd02/data/1A94.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunMoaGaultCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern s32     bobBaseY;                    // the Guardian's height as its bob starts
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunMoaGaultCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamHitHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamFollow( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj, s32 arg2 );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj, s32 arg2 );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );
s32  Btl_SpawnPuffs( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 times, s32 count, s32 kind0,
                     s32 kind1 );

#endif /* CDGD02_BTL_GUARDIAN_FIRE_H */
