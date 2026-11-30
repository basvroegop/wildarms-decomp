// 0.h -- what cdef05's 0.c defines (BIN\CDEF.BIN entry 5; placeholder unit name, R7)

#ifndef CDEF05_0_H
#define CDEF05_0_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef05/data/5464.data.s)
extern u8                   D_80181464[7];  // the delays of func_8017D1E8's pairs
extern u8                   D_8018146C[7];  // their kinds
extern CVECTOR              D_801814AC;     // the light colour of func_8017DB18
extern u16                  D_801814B0[4][256]; // func_8018087C's CLUT rows: 0..2 saved, 3 the work row

void func_8017D448( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C07C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C234( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DB18( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8017C0FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C198( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );

#endif /* CDEF05_0_H */
