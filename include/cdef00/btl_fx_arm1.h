// btl_fx_arm1.h -- what cdef00's btl_fx_arm1.c defines: the effects of the ARMs Hand Cann., Prism
// Ray, Rocket L. and Twin Orbs (ARMs 0-3) (BIN\CDEF.BIN entry 0). Names invented (R7), the file's
// too

#ifndef CDEF00_BTL_FX_ARM1_H
#define CDEF00_BTL_FX_ARM1_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show (Btl_EffectScatter: a < b ? a : b; cdef03's
// btl_fx_fastdraw2.h has the other form)
#define MIN( a, b )             ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MAX( a, b )             ( ( a ) > ( b ) ? ( a ) : ( b ) )

// the effect kinds of cdef00EffectFns
#define FXKIND_SCATTER          ( FXKIND_CDEF00 + 0 )     // Btl_EffectScatter
#define FXKIND_GLOW             ( FXKIND_CDEF00 + 1 )     // Btl_EffectGlow
#define FXKIND_SPRAY            ( FXKIND_CDEF00 + 2 )     // Btl_EffectSpray
#define FXKIND_MODELS           ( FXKIND_CDEF00 + 3 )     // Btl_EffectModels

// the modes of Btl_EffectModels (spawn.arg2), after the skill
#define MODELS_PLAIN            0
#define MODELS_TWIN_ORBS        1
#define MODELS_CIRCLING_ORBS    2
#define MODELS_PRISM_RAY        3
#define MODELS_ROCKET           4
#define MODELS_HAND_CANNON      5

// a flag of the shared effects (FXF_*, btl_local.h) that only cdef00 and cdef01 have
#define SPRAYF_FROM_UNIT        0x40000 // a spray starts at the unit

// .data (still assembly: asm/cdef00/data/44A8.data.s)
extern MATRIX      objColorMatrix;           // the light of the unit that glows (Btl_EffectGlow)
extern CVECTOR     objBackColor;             // its back colour
extern CVECTOR     lightBackColor;           // the light that goes along (FXF_LIGHT)
extern SVECTOR     spawnScale;               // the models' scale (SPAWNF_SCALE)
extern SVECTOR     D_801804D8;               // set, not read
extern SVECTOR     spawnTurn;                // their turn (SPAWNF_TURN)
extern SVECTOR     D_801804E8;               // set, not read
extern s32         D_801804F0;               // set, not read
extern s32         D_801804F4;               // set, not read
extern s32         D_801804F8;               // set, not read
extern s32         D_801804FC;               // set, not read
extern s32         D_80180500;               // set, not read
extern s32         D_80180504;               // set, not read
extern s32         rocketSwaysX[6];          // how far each rocket sways out, x
extern s32         rocketSwaysY[6];          // y
extern btlSpawn_t  spawn;                    // what Btl_SpawnEffects starts
extern s32         modelsFrames;             // frames Btl_EffectModels ran; not read

/* ===== The spawner and its settings ===== */

s32  Btl_SpawnEffects( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_SetObjColorMatrix( s32 r, s32 g, s32 b );
void Btl_SetSpawnScale( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void Btl_SetSpawnTurn( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C690( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void Btl_PlaceMove( btlMove_t *move );

/* ===== The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) ===== */

void Btl_SpawnScatter( btlCtx_t *ctx, void *who, s32 clutRow, s32 flags );
void Btl_SpawnGlow( btlCtx_t *ctx, void *who, s32 flags, s32 arg, s32 step );
s32  Btl_SpawnSpray( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos, s32 gfxId, s32 count, s32 frames,
                     s32 spread, s32 flags );

/* ===== The ARMs' effects ===== */

void Btl_FxHandCannon( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxShotHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPrismRayMuzzle( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_FxPrismRay( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxRocketLauncher( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 shot );
void Btl_FxTwinOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxCirclingOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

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

s32  Btl_StepPrismRay( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                       btlModel_t *model );
void Btl_MovePrismRay( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepRocket( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                     btlModel_t *model );
void Btl_MoveRocket( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                     btlModel_t *model );
s32  Btl_StepTwinOrbs( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                       btlModel_t *model );
void Btl_MoveTwinOrbs( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepCirclingOrbs( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                           btlModel_t *model );
void Btl_MoveCirclingOrbs( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );

/* ===== The models' handler ===== */

void Btl_EffectModels( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF00_BTL_FX_ARM1_H */
