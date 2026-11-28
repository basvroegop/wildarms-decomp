// 1C.h -- what cdgd20's 1C.c defines (BIN\CDGD.BIN entry 20; placeholder unit name, R7)

#ifndef CDGD20_1C_H
#define CDGD20_1C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdgd20/data/1894.data.s)
// a colour in 1/4096 steps; one object of more than 8 bytes: func_8017C960 keeps its address in a
// register, which GCC does only outside -G8 small data (its extent past unk_8 is open)
typedef struct {
    s32 unk_0;                  /* red: func_8017C960 raises it to 0x1000 */
    s32 unk_4;                  /* green */
    s32 unk_8;                  /* blue */
} UnkColour_8017D8E8;

extern UnkColour_8017D8E8   D_8017D8E8;

void func_8017C4BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017C544( UnkCtx_80071C48 *ctx );
void func_8017C610( UnkCtx_80071C48 *ctx );
void func_8017C5A8( UnkCtx_80071C48 *ctx );
void func_8017C674( UnkCtx_80071C48 *ctx );
void func_8017C6DC( UnkCtx_80071C48 *ctx );

#endif /* CDGD20_1C_H */
