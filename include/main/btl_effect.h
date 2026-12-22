// btl_effect.h -- what btl_effect.c defines: the battle effects, the light and colour moves, the
// tints and lights of the models

#ifndef MAIN_BTL_EFFECT_H
#define MAIN_BTL_EFFECT_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the effect handlers by kind (Btl_RunEffects; kinds 6 and 7 none)
extern void (*btlEffectFns[8])( btlCtx_t *ctx, btlEffect_t *rec );

// this unit's .sdata
extern CVECTOR objLightColor;           // of Btl_SetObjAbsorbLight, Btl_SetObjPlainLight

// a CLUT entry: a 15-bit colour, and a CLUT row with its VRAM rect (Btl_UpdateObjTints)
typedef union {
    u16 raw;
    struct {
        u16 r : 5;
        u16 g : 5;
        u16 b : 5;
        u16 stp : 1;
    } c;
} clutColour_t;

typedef struct {
    RECT                rect;
    clutColour_t        clut[256];
} clutRow_t;

//
// btl_effect.c
//
s32  Btl_StartEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
void Btl_MoveEffectEntries( btlCtx_t *ctx, btlEffect_t *rec, s32 flag ); // ctx unused
void Btl_EffectMove( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectMoveFromUnit( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSpin( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectTrail( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_Sway( s32 n );
void Btl_EffectRise( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectCircle( btlCtx_t *ctx, btlEffect_t *rec );                 // ctx unused
s32  Btl_EmitEffects( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *src,
                      s32 n );
s32  Btl_RunEffects( btlCtx_t *ctx );            // falls off its end
s32  Btl_StartUnitEffect( btlCtx_t *ctx, btlUnit_t *unit );                  // falls off its end
void Btl_SetFieldColor( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative );
void Btl_ReturnFieldColor( btlCtx_t *ctx, s32 frames );
void Btl_StepFieldColor( btlCtx_t *ctx );
void Btl_SetLightColor( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                        s32 kind );
void Btl_ReturnLightColor( btlCtx_t *ctx, s32 frames, s32 kinds );
void Btl_StepLightColor( btlCtx_t *ctx );
void Btl_SetObjTint( btlCtx_t *ctx, s32 id, s32 mode, s32 n );          // ctx unused
void Btl_UpdateObjTints( btlCtx_t *ctx );          // guess: ctx unused; Btl_Draw passes it
void Btl_ResetObjColors( btlObj_t *obj );
void Btl_SetObjLight( btlObj_t *obj, MATRIX colours, CVECTOR colour );
void Btl_SetObjAbsorbLight( btlObj_t *obj );
void Btl_SetObjPlainLight( btlObj_t *obj );
void Btl_ClearObjLight( btlObj_t *obj );

#endif /* MAIN_BTL_EFFECT_H */
