// btl_fx_arm2.h -- what cdef01's btl_fx_arm2.c defines: the effects of the ARMs Bazooka, Phaser,
// Wild Bunch and Arch Smash (ARMs 4-7) (BIN\CDEF.BIN entry 1). Names invented (R7), the file's too

#ifndef CDEF01_BTL_FX_ARM2_H
#define CDEF01_BTL_FX_ARM2_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show (Btl_EffectScatter: a < b ? a : b; cdef03's
// btl_fx_fastdraw2.h has the other form)
#define MIN( a, b )             ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MAX( a, b )             ( ( a ) > ( b ) ? ( a ) : ( b ) )

// the effect kinds of cdef01EffectFns
#define FXKIND_SCATTER          ( FXKIND_CDEF01 + 0 )     // Btl_EffectScatter
#define FXKIND_GLOW             ( FXKIND_CDEF01 + 1 )     // Btl_EffectGlow
#define FXKIND_SPRAY            ( FXKIND_CDEF01 + 2 )     // Btl_EffectSpray
#define FXKIND_MODELS           ( FXKIND_CDEF01 + 3 )     // Btl_EffectModels
#define FXKIND_SKY_BEAM         ( FXKIND_CDEF01 + 4 )     // Btl_EffectSkyBeam
#define FXKIND_PHASER           ( FXKIND_CDEF01 + 5 )     // Btl_EffectPhaser
#define FXKIND_ARCH_SMASH       ( FXKIND_CDEF01 + 6 )     // Btl_EffectArchSmash

// the modes of Btl_EffectModels (spawn.arg2), after the skill
#define MODELS_PLAIN            0
#define MODELS_BAZOOKA          1       // the shell, also of "Arch Smash"
#define MODELS_BAZOOKA_BLAST    2       // the pillar where it lands
#define MODELS_WILD_BUNCH       3

// the flags of the shared effects (FXF_*, btl_local.h) that only this overlay has
#define SPRAYF_FROM_UNIT        0x40000 // a spray starts at the unit
#define SPRAYF_RESTART          0x80000 // its sprites start over

// .data (still assembly: asm/cdef01/data/4C68.data.s)
extern MATRIX      objColorMatrix;           // the light of the unit that glows (Btl_EffectGlow)
extern CVECTOR     archSmashBackColor;       // the back colour of the target of "Arch Smash"
extern CVECTOR     objBackColor;             // its back colour
extern CVECTOR     lightBackColor;           // the light that goes along (FXF_LIGHT)
extern SVECTOR     spawnScale;               // the models' scale (SPAWNF_SCALE)
extern SVECTOR     D_80180C9C;               // set, not read
extern SVECTOR     spawnTurn;                // their turn (SPAWNF_TURN)
extern SVECTOR     D_80180CAC;               // set, not read
extern s32         D_80180CB4;               // set, not read
extern s32         D_80180CB8;               // set, not read
extern s32         D_80180CBC;               // set, not read
extern s32         D_80180CC0;               // set, not read
extern s32         D_80180CC4;               // set, not read
extern s32         D_80180CC8;               // set, not read
extern btlSpawn_t  spawn;                    // what Btl_SpawnEffects starts
extern s32         modelsFrames;             // frames Btl_EffectModels ran; not read
extern s32         sprayRestarts;            // restarts of the spray so far

/* ===== The spawner and its settings ===== */

s32  Btl_SpawnEffects( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_SetObjColorMatrix( s32 r, s32 g, s32 b );
void Btl_SetSpawnScale( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void Btl_SetSpawnTurn( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C6AC( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void Btl_PlaceMove( btlMove_t *move );

/* ===== The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) ===== */

void Btl_SpawnScatter( btlCtx_t *ctx, void *who, s32 clutRow, s32 flags );
void Btl_SpawnGlow( btlCtx_t *ctx, void *who, s32 flags, s32 arg, s32 step );
s32  Btl_SpawnSpray( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos, s32 gfxId, s32 count, s32 frames,
                     s32 spread, s32 flags );

/* ===== The ARMs' effects ===== */

void Btl_FxBazooka( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBazookaBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxShotHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxWildBunchStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxWildBunchSpray( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxSkyBeam( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D178( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== Turning models and scattering moves ===== */

void Btl_TurnAlongMove( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz );
void Btl_TurnAlongMoveNeg( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz );
void Btl_ScatterMove( btlEffectEntry_t *entry, VECTOR pos, s32 mode );

/* ===== The shared effects' handlers ===== */

void Btl_EffectScatter( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectGlow( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_SetSprayMove( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry, s32 i );
void Btl_EffectSpray( btlCtx_t *ctx, btlEffect_t *rec );

/* ===== The steps of the models (FXKIND_MODELS) ===== */

s32  Btl_StepBazooka( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                      btlModel_t *model );
s32  Btl_StepBazookaBlast( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                           btlModel_t *model );
void Btl_MoveBazookaBlast( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                           btlModel_t *model );
s32  Btl_StepWildBunch( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model );
void Btl_MoveStretchIn( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );

/* ===== The models' handler ===== */

void Btl_EffectModels( btlCtx_t *ctx, btlEffect_t *rec );

/* ===== The effects of their own kind: the sky beam, "Phaser", "Arch Smash" ===== */

void Btl_EffectSkyBeam( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_FxPhaser( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_EffectPhaser( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_FxArchSmashBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_EffectArchSmash( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF01_BTL_FX_ARM2_H */
