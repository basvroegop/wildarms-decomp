// C4.h -- what cdef08's C4.c defines (BIN\CDEF.BIN entry 8; placeholder unit name, R7)

#ifndef CDEF08_C4_H
#define CDEF08_C4_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef08/data/3974.data.s)
extern s32                  D_8017F994[16]; // frames to wait, one per frame line (func_8017C6F4)

s32  func_8017C0C4( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 time );
void func_8017D18C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C354( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFreezeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF08_C4_H */
