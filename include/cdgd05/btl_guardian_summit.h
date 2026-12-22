// btl_guardian_summit.h -- what cdgd05's btl_guardian_summit.c defines: the attack of Denogenos,
// the Guardian of the Summit Rune (BIN\CDGD.BIN entry 5). Names invented (R7), the file's too

#ifndef CDGD05_BTL_GUARDIAN_SUMMIT_H
#define CDGD05_BTL_GUARDIAN_SUMMIT_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BARRAGE          ( FXKIND_OVERLAY + 50 )  // Btl_EffectBarrage
#define FXKIND_EMERGE           ( FXKIND_OVERLAY + 51 )  // Btl_EffectEmerge
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 52 )  // Btl_EffectShards
#define FXKIND_PUFFS            ( FXKIND_OVERLAY + 53 )  // Btl_EffectPuffs
#define FXKIND_WHIRL            ( FXKIND_OVERLAY + 63 )  // Btl_EffectWhirl
#define FXKIND_BLAST            ( FXKIND_OVERLAY + 64 )  // Btl_EffectBlast

// .data (still assembly: asm/cdgd05/data/1B2C.data.s)
extern s32     guardianAnims[2][4];         // per highGuardian the animations of
                                            // Btl_RunDenogenosCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian

/* ===== The command ===== */

s32  Btl_RunDenogenosCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamHit( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnEmerge( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z );
s32  Btl_SpawnBlast( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_SpawnPuffs( btlCtx_t *ctx, s32 x, s32 y, s32 z );

#endif /* CDGD05_BTL_GUARDIAN_SUMMIT_H */
