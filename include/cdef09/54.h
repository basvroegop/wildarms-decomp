// 54.h -- what cdef09's 54.c defines (BIN\CDEF.BIN entry 9; placeholder unit name, R7)

#ifndef CDEF09_54_H
#define CDEF09_54_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern s32                  D_80180B3C[8];  // the groups func_8017CBCC picked
extern s32                  D_80180B5C[8];  // and their slots
extern CVECTOR              D_80180B7C;     // the light colour of func_8018074C
extern VECTOR               D_80180B80;     // where func_801804EC turns the view to
extern s32                  D_80180BB0[2];  // the ring's inner and outer radius (func_801803AC)

void func_8017C878( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D468( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C6E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C1BC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF09_54_H */
