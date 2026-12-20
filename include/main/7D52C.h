// 7D52C.h -- what 7D52C.c defines: the battle command handlers

#ifndef MAIN_7D52C_H
#define MAIN_7D52C_H

#include "common.h"
#include "main/btl_local.h"

typedef struct {
    btlActFn_t          unk_0;
    btlActFn_t          unk_4;
    btlSlotFn_t         unk_8;
    s32                 unk_C;          /* flags */
} UnkEntry_800C9A64;

extern UnkEntry_800C9A64 D_800C9A64[];
extern s32 (*D_800C9C74[])( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );

//
// 7D52C.c
//
s32 func_8008E14C( UnkObj_8008E14C *obj, btlUnit_t *unit );
s32 func_8008E1CC( UnkObj_8008E14C *obj, btlUnit_t *unit );
s32 func_8008E25C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   btlActFn_t act, btlActFn_t actAll, btlSlotFn_t slotFn,
                   s32 flags );
s32 func_8008EE10( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32 func_8008EE90( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32 func_8008EEBC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32 func_8008EF38( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F070( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F1A8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F2E0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F418( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F550( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F688( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F7D4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );
s32 func_8008F924( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   s32 all );

#endif /* MAIN_7D52C_H */
