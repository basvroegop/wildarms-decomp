// btl_fx_fastdraw2.h -- what cdef03's btl_fx_fastdraw2.c defines: the effects of the Fast Draws
// Soul Breaker, Guilty Blade, Magnum Fang, Shadow Bind, Phazer Zapp, Cosmic Nova, Void and Trump
// Card (fastDrawNames 8-15), and of the enemy skills "Guilty Blade!" and "Magnum Fang!"
// (BIN\CDEF.BIN entry 3). Names invented (R7); the unit name is a placeholder

#ifndef CDEF03_BTL_FX_FASTDRAW2_H
#define CDEF03_BTL_FX_FASTDRAW2_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show: MAX( MIN( x, 7 ), 0 ) evaluates x again after the
// first test, as only a macro does (Btl_FxSoulBreakerHit)
#define MIN( a, b )             ( ( a ) > ( b ) ? ( b ) : ( a ) )
#define MAX( a, b )             ( ( a ) < ( b ) ? ( b ) : ( a ) )

// the effect kinds of cdef03EffectFns
#define FXKIND_GLOW             ( FXKIND_CDEF03 + 1 )     // Btl_EffectGlow
#define FXKIND_SPRAY            ( FXKIND_CDEF03 + 2 )     // Btl_EffectSpray
#define FXKIND_MODELS           ( FXKIND_CDEF03 + 3 )     // Btl_EffectModels
#define FXKIND_PHAZER_WATER     ( FXKIND_CDEF03 + 4 )     // Btl_EffectPhazerWater
#define FXKIND_VOID             ( FXKIND_CDEF03 + 5 )     // Btl_EffectVoid
// + 0, the scatter in cdef00..02, is the empty func_8017E4C4 here

// the modes of Btl_EffectModels (spawn.arg2), after the skill
#define MODELS_PLAIN            0
#define MODELS_SOUL_BREAKER     1
#define MODELS_GUILTY_BLADE     2
#define MODELS_MAGNUM_FANG      4
#define MODELS_SHADOW_BIND      5
#define MODELS_PHAZER_ZAPP      6
#define MODELS_COSMIC_NOVA      7
#define MODELS_TRUMP_CARD       9
#define MODELS_PHAZER_EARTH     10      // "Phazer Zapp" with ELEM_EARTH
#define MODELS_PHAZER_WIND      11      // with ELEM_WIND
#define MODELS_PHAZER_THUNDER   12      // with ELEM_THUNDER

// the flags of the shared effects (FXF_*, btl_local.h) that only this overlay has
#define SPRAYF_GROW             0x1000  // a spray's sprites grow by arg a frame
#define MODELSF_SLOW_TRAIL      0x40000 // FXF_TRAIL on every third frame

// .data (still assembly: asm/cdef03/data/634C.data.s)
extern MATRIX      objColorMatrix;           // the light of the unit that glows (Btl_EffectGlow)
extern CVECTOR     objBackColor;             // its back colour
extern CVECTOR     lightBackColor;           // the light that goes along (FXF_LIGHT)
extern SVECTOR     spawnScale;               // the models' scale (SPAWNF_SCALE)
extern SVECTOR     D_8018237C;               // set, not read
extern SVECTOR     spawnTurn;                // their turn (SPAWNF_TURN)
extern VECTOR      voidPlaces[3];            // the centres of the rings of "Void"
extern u8          trumpCardSprays[8];       // the two sprays' animations by trumpCardLevel
extern u8          trumpCardSprays2[8];
extern s32         spraySoundFrames;         // frames Btl_EffectSpray ran
extern s16         magnumFangTurns[12];      // where the fangs come from: the turn
extern s16         magnumFangPitches[12];    // and the pitch
extern s32         phazerZappCluts[8];       // CLUT rows by element bit
extern btlSpawn_t  spawn;                    // what Btl_SpawnEffects starts
extern s32         modelsFrames;             // frames Btl_EffectModels ran; not read

/* ===== The spawner and its settings ===== */

s32  Btl_SpawnEffects( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_SetObjColorMatrix( s32 r, s32 g, s32 b );
void Btl_SetSpawnScale( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void Btl_TurnAlongMove( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz );
void Btl_TurnAlongMoveNeg( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz );
void Btl_PlaceMove( btlMove_t *move );

/* ===== The shared effects (FXKIND_GLOW, _SPRAY) ===== */

void Btl_SpawnGlow( btlCtx_t *ctx, void *who, s32 arg, s32 arg2, s32 flags );
void Btl_SpawnSpray( btlCtx_t *ctx, VECTOR *pos, s32 gfxId, s32 count, s32 frames, s32 spread,
                     s32 flags );

/* ===== The Fast Draws' effects ===== */

s32  Btl_FxSoulBreaker( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxSoulBreakerHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxGuiltyBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyGuiltyBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxGuiltyBladeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyGuiltyBladeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxMagnumFang( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxMagnumFangHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxEnemyMagnumFangHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxShadowBind( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== "Phazer Zapp" ===== */

void Btl_FxPhazerZappGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxPhazerZapp( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerZappHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerEarth( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxPhazerWater( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFreezeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerFire( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerWind( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerThunder( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerHoly( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerEvil( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPhazerPlain( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== "Cosmic Nova", "Void" and "Trump Card" ===== */

void Btl_FxCosmicNova( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxVoid( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_SpawnTrumpCardSprays( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 frames, s32 scale );
s32  Btl_FxTrumpCardGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 arg3 );
s32  Btl_FxTrumpCard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017E4C4( void );

/* ===== The shared effects' handlers ===== */

void Btl_EffectGlow( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_SetSprayMove( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry, s32 i );
s32  Btl_EffectSpray( btlCtx_t *ctx, btlEffect_t *rec );

/* ===== The steps of the models (FXKIND_MODELS) ===== */

s32  Btl_StepTrumpCard( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model );
void Btl_MoveTrumpCard( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepSoulBreaker( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model );
void Btl_MoveSoulBreaker( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepGuiltyBlade( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model );
void Btl_MoveGuiltyBlade( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepMagnumFang( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
void Btl_MoveMagnumFang( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
s32  Btl_StepPhazerZapp( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
void Btl_MovePhazerZapp( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepPhazerEarth( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model );
void Btl_MovePhazerEarth( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepPhazerWind( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
void Btl_MovePhazerWind( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepPhazerThunder( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                            btlModel_t *model );
void Btl_MovePhazerThunder( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepShadowBind( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
void Btl_MoveShadowBind( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepCosmicNova( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
void Btl_MoveStretchIn( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );

/* ===== The models' handler ===== */

void Btl_EffectModels( btlCtx_t *ctx, btlEffect_t *rec );

/* ===== The effects of their own kind: "Phazer Zapp" with water, "Void" ===== */

void Btl_EffectPhazerWater( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectVoid( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF03_BTL_FX_FASTDRAW2_H */
