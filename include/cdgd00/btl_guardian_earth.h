// btl_guardian_earth.h -- what cdgd00's btl_guardian_earth.c defines: the attack of Gurdijeff, the
// Guardian of the Earth Rune (BIN\CDGD.BIN entry 0). Names invented (R7), the file's too

#ifndef CDGD00_BTL_GUARDIAN_EARTH_H
#define CDGD00_BTL_GUARDIAN_EARTH_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_FALL             ( FXKIND_OVERLAY + 0 )   // Btl_EffectFall
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 1 )   // Btl_EffectShards
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 57 )  // Btl_EffectBarrage
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 58 )  // Btl_EffectWhirl

// .data (still assembly; asm/cdgd00/data/15B0.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunGurdijeffCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The camera ===== */

void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnBarrage( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnBurst( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnFall( btlCtx_t *ctx );
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay );

#endif /* CDGD00_BTL_GUARDIAN_EARTH_H */
