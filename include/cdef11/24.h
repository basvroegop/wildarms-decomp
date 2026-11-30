// 24.h -- what cdef11's 24.c defines (BIN\CDEF.BIN entry 11; placeholder unit name, R7)

#ifndef CDEF11_24_H
#define CDEF11_24_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef11/data/1708.data.s)
extern CVECTOR              D_8017D720;     // the light colour of func_8017C508
extern s32                  D_8017D728;     // the rise step of func_8017D394

void func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDEF11_24_H */
