// 1C.h -- what cdgd05's 1C.c defines (BIN\CDGD.BIN entry 5; placeholder unit name, R7)

#ifndef CDGD05_1C_H
#define CDGD05_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly)
extern u8                   D_8017DB7C;     // a flag func_8017C01C sets; its object's extent
                                            // is open

void func_8017C444( UnkCtx_80071C48 *ctx );
void func_8017C4E4( UnkCtx_80071C48 *ctx );
void func_8017C480( UnkCtx_80071C48 *ctx );
void func_8017C3BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017C79C( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CA98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );
s32  func_8017D6EC( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017D280( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_8017CF24( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z );

#endif /* CDGD05_1C_H */
