// 0.h -- what cdef04's 0.c defines (BIN\CDEF.BIN entry 4; placeholder unit name, R7)

#ifndef CDEF04_0_H
#define CDEF04_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

extern s16                  D_8017CA40[6];  // the start offsets of func_8017C270's entries, x
extern s16                  D_8017CA4C[6];  // y
extern s16                  D_8017CA58[6];  // their scales, x
extern s16                  D_8017CA64[6];  // y
extern s16                  D_8017CA70[6];  // the scale steps of step 2, x
extern s16                  D_8017CA7C[6];  // y

s32  func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDEF04_0_H */
