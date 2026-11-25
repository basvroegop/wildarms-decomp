// 7D52C.h -- what 7D52C.c defines: the battle command handlers

#ifndef MAIN_7D52C_H
#define MAIN_7D52C_H

#include "common.h"
#include "main/btl_local.h"

typedef void (*UnkActFn_8008E25C)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                                   UnkUnit_80071C48 *target );
typedef void (*UnkSlotFn_8008E25C)( UnkCtx_80071C48 *ctx, s16 group, s16 slot );

typedef struct {
    UnkActFn_8008E25C   unk_0;
    UnkActFn_8008E25C   unk_4;
    UnkSlotFn_8008E25C  unk_8;
    s32                 unk_C;          /* flags */
} UnkEntry_800C9A64;

extern UnkEntry_800C9A64 D_800C9A64[];
extern s32 (*D_800C9C74[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

//
// 7D52C.c
//
s32 func_8008E14C( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit );
s32 func_8008E1CC( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit );
s32 func_8008E25C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkActFn_8008E25C act, UnkActFn_8008E25C actAll, UnkSlotFn_8008E25C slotFn,
                   s32 flags );
s32 func_8008EE10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32 func_8008EE90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32 func_8008EEBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32 func_8008EF38( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F070( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F1A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F2E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F418( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F550( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F688( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F7D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F924( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   s32 all );

#endif /* MAIN_7D52C_H */
