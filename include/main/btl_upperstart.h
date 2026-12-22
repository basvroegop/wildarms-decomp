// btl_upperstart.h -- what btl_upperstart.c defines: the battle effects from kind 100, their runner
// and starters

#ifndef MAIN_BTL_UPPERSTART_H
#define MAIN_BTL_UPPERSTART_H

#include "common.h"
#include "main/btl_local.h"

// an effect handler of the kinds from 100 (Btl_RunUpperEffects), as btl_effect's btlEffectFns
// below 100 (invented name, R7)
typedef void (*btlEffectFn_t)( btlCtx_t *ctx, btlEffect_t *rec );

// this unit's .data (still asm)
extern s32              elementBurstFrames[8];  // the model frame by element bit
                                                // (Btl_StartElementBurst)
extern btlEffectFn_t    btlUpperEffectFns[11];  // kinds 100..110, btl_uppereffect's
extern btlEffectFn_t    btlOverlayEffectFns[82];  // kinds 1500.., the Guardians' (cdgd00..20):
                                                  // each header names its overlay's kinds

// the battle overlays' effect handler tables, one per hundred kinds from 200 (Btl_RunUpperEffects):
// each at a fixed address in the overlay that holds those kinds (config/symbols.main.txt)
extern btlEffectFn_t cdef06EffectFns[100];
extern btlEffectFn_t cdef04EffectFns[100];
extern btlEffectFn_t cdef07EffectFns[100];
extern btlEffectFn_t cdef08EffectFns[100];
extern btlEffectFn_t cdef10EffectFns[100];
extern btlEffectFn_t cdef11EffectFns[100];
extern btlEffectFn_t cdef05EffectFns[100];
extern btlEffectFn_t cdef00EffectFns[100];
extern btlEffectFn_t cdef02EffectFns[100];
extern btlEffectFn_t cdef09EffectFns[100];
extern btlEffectFn_t cdef12EffectFns[100];
extern btlEffectFn_t cdef03EffectFns[100];
extern btlEffectFn_t cdef01EffectFns[100];

//
// btl_upperstart.c
//
/* Effects from kind 100: entries, helpers and the runner */
s32  Btl_GetEntryObj( btlEffectEntry_t *entry, btlModel_t **model,
                      btlAnimObj_t **obj );         // 1: the entry is a model, 0: an obj
void Btl_StartEntryAnim( btlEffectEntry_t *entry, btlAnimObj_t *obj, s32 arg2, s32 arg3 );
void Btl_FreeEffectObjs( btlEffect_t *effect );
btlMove_t *Btl_CircleMoveXZ( btlMove_t *move, s32 angle, s32 r );
btlMove_t *Btl_CircleMoveXY( btlMove_t *move, s32 angle, s32 r );
s32  Btl_AngleToPoint( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  Btl_Bezier( s32 p0, s32 p1, s32 p2, s32 t );
// arg2 is no u8: the callers pass it untruncated (lh of an s16 in Btl_EffectSpiral and
// Btl_EffectRing, lbu + 1 in the battle overlays), where a u8 parameter gives an andi/lbu. guess:
// s32; an s16 gives the same bytes at every call and in the body, which stores it as a byte
void Btl_StartPlainEffect( btlCtx_t *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time );
void Btl_FlinchTargetBy( btlCtx_t *ctx, btlUnit_t *target, btlUnit_t *unit );
s32  Btl_StartUpperEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
s32  Btl_RunUpperEffects( btlCtx_t *ctx );          // no value (falls off the end)

/* Effects from kind 100: their starters */
s32  Btl_StartBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                     s32 arg5, s32 arg6 );
s32  Btl_StartFadingBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                           s32 arg5 );
s32  Btl_StartModelBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n );
s32  Btl_StartScatteredBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                              s32 arg5, s32 arg6 );
void Btl_StartRudyFinish( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartJackFinish( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartCeciliaFinish( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartRunFailedMark( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartRing( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3 );
void Btl_StartCastRing( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartAbsorbableCastRing( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2C54( void );                         // empty
s32  Btl_StartSpiral( btlCtx_t *ctx, btlUnit_t *unit, s32 id );    // id: not read
                                                    // (Btl_PartyUseItem passes the command's entry)
void Btl_StartHitBurst( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartElementBurst( btlCtx_t *ctx, btlUnit_t *unit, u8 bits );
void Btl_StartCriticalBurst( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartEnterEffect( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartAbsorbEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartReflectEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartAwakenEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A32A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartDummyDollEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_800A34B0( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartFadeOut( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* MAIN_BTL_UPPERSTART_H */
