// 0.h -- what cdef12's 0.c defines (BIN\CDEF.BIN entry 12; placeholder unit name, R7)

#ifndef CDEF12_0_H
#define CDEF12_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef12/data/1CD0.data.s)
extern u8                   D_8017DCD0[7];  // the delays of func_8017C000's pairs
extern u8                   D_8017DCD8[7];  // their kinds
extern CVECTOR              D_8017DCF0;     // the light colour of func_8017C854

void func_8017C7EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C258( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C414( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDEF12_0_H */
