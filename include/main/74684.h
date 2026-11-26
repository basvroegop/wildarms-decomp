// 74684.h -- what 74684.c defines

#ifndef MAIN_74684_H
#define MAIN_74684_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data: the handler tables of func_800852A4 (712B4's handlers) and func_80087778
// (this unit's), indexed by the unit's unk_18E
extern s32 (*D_800C957C[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
extern s32 (*D_800C95D4[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

// the 64 rays of func_80086620 (this unit's .bss, still asm)
typedef struct {
    s16 unk_0;                  /* inner end; the ray is drawn from unk_0 to unk_2 */
    s16 unk_2;                  /* outer end, shrinks by 24 a frame */
    s16 unk_4;                  /* angle, turns by 16 a frame */
    s16 unk_6;                  /* frames before the ray starts */
} UnkRay_80086620;

extern UnkRay_80086620 D_800DCAC8[64];
extern UnkPair_800890F8 D_800D287C;     // .sdata (defined in 74684.c)
extern u8   D_800D2AB8;             // .sbss (tentative definition in 74684.c); frames of func_80086880

// read only by this unit's C so far (owners open)
extern s32  D_8010E14C;             // counted by func_80086880 (next to 62670's D_8010E148)

//
// 74684.c
//
s32  func_800852A4( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80085314( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085B98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085324( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008560C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80085C4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80086620( UnkPartData_80078DB0 *line, s32 n, UnkObj_8008E14C *obj );
s32  func_80086880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80086408( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008775C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_80087778( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800877E8( UnkCtx_80071C48 *ctx, s16 kind, s16 n, UnkEffectEntry_80087A74 *entries );
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag );   // ctx unused
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087ED0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
s32  func_80088044( s32 n );
void func_800880A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );

#endif /* MAIN_74684_H */
