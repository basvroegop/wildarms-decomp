// btl_fx_fastdraw1.h -- what cdef02's btl_fx_fastdraw1.c defines: the effects of the Fast Draws
// Psycho Crack, Sonic Buster, Meteor Dive, Trickster, Heal Blade, Divide Shot, Blast Charge and
// Slash Rave (fastDrawNames 0-7) (BIN\CDEF.BIN entry 2). Names invented (R7), the file's too

#ifndef CDEF02_BTL_FX_FASTDRAW1_H
#define CDEF02_BTL_FX_FASTDRAW1_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show (Btl_EffectScatter: a < b ? a : b; cdef03's
// btl_fx_fastdraw2.h has the other form)
#define MIN( a, b )             ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MAX( a, b )             ( ( a ) > ( b ) ? ( a ) : ( b ) )

// the effect kinds of cdef02EffectFns
#define FXKIND_SCATTER          ( FXKIND_CDEF02 + 0 )     // Btl_EffectScatter
#define FXKIND_GLOW             ( FXKIND_CDEF02 + 1 )     // Btl_EffectGlow
#define FXKIND_SPRAY            ( FXKIND_CDEF02 + 2 )     // Btl_EffectSpray
#define FXKIND_MODELS           ( FXKIND_CDEF02 + 3 )     // Btl_EffectModels
#define FXKIND_HEAL_BLADE_RING  ( FXKIND_CDEF02 + 4 )     // Btl_EffectHealBladeRing
#define FXKIND_DIVIDE_SHOT      ( FXKIND_CDEF02 + 5 )     // Btl_EffectDivideShot
#define FXKIND_PSYCHO_CRACK     ( FXKIND_CDEF02 + 6 )     // Btl_EffectPsychoCrack

// the modes of Btl_EffectModels (spawn.arg2), after the skill
#define MODELS_PLAIN            0
#define MODELS_SONIC_BUSTER     2
#define MODELS_TRICKSTER        4
#define MODELS_HEAL_BLADE       5
#define MODELS_BLAST_CHARGE     7

// the flags of the shared effects (FXF_*, btl_local.h) that only this overlay has
#define GLOWF_KEEP_LIGHT        0x40000 // the light does not go back after a glow

// .data (still assembly: asm/cdef02/data/4AFC.data.s)
extern MATRIX      objColorMatrix;           // the light of the unit that glows (Btl_EffectGlow)
extern CVECTOR     objBackColor;             // its back colour
extern CVECTOR     lightBackColor;           // the light that goes along (FXF_LIGHT)
extern SVECTOR     spawnScale;               // the models' scale (SPAWNF_SCALE)
extern SVECTOR     D_80180B2C;               // set, not read
extern SVECTOR     spawnTurn;                // their turn (SPAWNF_TURN)
extern SVECTOR     D_80180B3C;               // set, not read
extern s32         D_80180B44;               // set, not read
extern s32         D_80180B48;               // set, not read
extern s32         D_80180B4C;               // set, not read
extern s32         D_80180B50;               // set, not read
extern s32         D_80180B54;               // set, not read
extern s32         D_80180B58;               // set, not read
extern s32         spraySoundFrames;         // frames Btl_EffectSpray ran
extern btlSpawn_t  spawn;                    // what Btl_SpawnEffects starts
extern s32         modelsFrames;             // frames Btl_EffectModels ran; not read

/* ===== The spawner and its settings ===== */

s32  Btl_SpawnEffects( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_SetObjColorMatrix( s32 r, s32 g, s32 b );
void Btl_SetSpawnScale( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void Btl_SetSpawnTurn( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C700( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void Btl_TurnAlongMove( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz );
void Btl_PlaceMove( btlMove_t *move );

/* ===== The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) ===== */

void Btl_SpawnScatter( btlCtx_t *ctx, btlUnit_t *unit, s32 clutRow, s32 flags );
void Btl_SpawnGlow( btlCtx_t *ctx, void *who, s32 arg, s32 arg2, s32 flags );
void Btl_SpawnSpray( btlCtx_t *ctx, VECTOR *pos, s32 gfxId, s32 count, s32 frames, s32 spread,
                     s32 flags );

/* ===== The Fast Draws' effects ===== */

void Btl_FxPsychoCrack( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxFastDrawHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxSonicBuster( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxMeteorDiveStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxMeteorDiveHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxTrickster( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxHealBladeRing( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxDivideShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D54C( void );
s32  Btl_FxBlastCharge( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_FxSlashRave( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* ===== The shared effects' handlers ===== */

void Btl_ScatterMove( btlEffectEntry_t *entry, VECTOR pos, s32 mode );
void Btl_EffectScatter( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectGlow( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_SetSprayMove( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry, s32 i );
s32  Btl_EffectSpray( btlCtx_t *ctx, btlEffect_t *rec );

/* ===== The steps of the models (FXKIND_MODELS) ===== */

s32  Btl_StepSonicBuster( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model );
s32  Btl_StepTrickster( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model );
void Btl_MoveTrickster( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepBlastCharge( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model );
void Btl_MoveBlastCharge( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );
s32  Btl_StepPhazerZapp( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model );
s32  Btl_StepHealBlade( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model );
void Btl_MoveHealBlade( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model );

/* ===== The models' handler ===== */

void Btl_EffectModels( btlCtx_t *ctx, btlEffect_t *rec );

/* ===== The effects of their own kind: "Heal Blade", "Divide Shot", "Psycho Crack" ===== */

s32  Btl_EffectHealBladeRing( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectDivideShot( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectPsychoCrack( btlCtx_t *ctx, btlEffect_t *rec );

#endif /* CDEF02_BTL_FX_FASTDRAW1_H */
