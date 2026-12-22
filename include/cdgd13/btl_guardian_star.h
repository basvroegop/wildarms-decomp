// btl_guardian_star.h -- what cdgd13's btl_guardian_star.c defines: the attack of Rigdobrite, the
// Guardian of the Star Rune (BIN\CDGD.BIN entry 13). Names invented (R7), the file's too

#ifndef CDGD13_BTL_GUARDIAN_STAR_H
#define CDGD13_BTL_GUARDIAN_STAR_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// its effect kinds (btlOverlayEffectFns)
#define FXKIND_BEAM             ( FXKIND_OVERLAY + 18 )  // Btl_EffectBeam
#define FXKIND_FALL             ( FXKIND_OVERLAY + 19 )  // Btl_EffectFall
#define FXKIND_SHARDS           ( FXKIND_OVERLAY + 20 )  // Btl_EffectShards
#define FXKIND_GATHER           ( FXKIND_OVERLAY + 71 )  // Btl_EffectGather

// .data (still assembly: asm/cdgd13/data/1E28.data.s)
extern s32     guardianAnims[2][5];         // per highGuardian the animations of
                                            // Btl_RunRigdobriteCmd's steps; -1 ends a row
extern s32     guardianSounds[3][4];        // per animation a sound id (-1 none), then up to 3 cue
                                            // frames (-1 ends)
extern u8      highGuardian;                // the command is Cecilia's Force High Guardian (action
                                            // RUNE_COUNT and up), not Summon Guardian
extern VECTOR  lightColor;                  // guess: the light's colour (r, g, b in vx..vz), which
                                            // grows during the attack

/* ===== The command ===== */

s32  Btl_RunRigdobriteCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The camera ===== */

void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamLeave( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj );
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj );

/* ===== The effects ===== */

s32  Btl_SpawnFall( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *target, VECTOR *pos );
void Btl_FxBeamHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_SpawnBurst( btlCtx_t *ctx, VECTOR *pos );
void Btl_SpawnShards( btlCtx_t *ctx, VECTOR *pos, s32 delay );

#endif /* CDGD13_BTL_GUARDIAN_STAR_H */
