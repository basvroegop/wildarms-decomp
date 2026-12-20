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

extern s32                  D_8017D894[2][4];   // the animations of func_8017C01C's steps, per
                                                // D_8017D8E4; -1 ends a row
extern s32                  D_8017D8B4[3][4];   // per loaded animation: a sound id (-1 none),
                                                // then up to 3 cue frames (-1 ends)
extern u8                   D_8017D8E4;     // a flag func_8017C01C sets
extern UnkColour_8017D8E8   D_8017D8E8;

s32  func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
void func_8017C4BC( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C544( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C610( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C5A8( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C674( btlCtx_t *ctx, UnkObj_8008E14C *obj );
void func_8017C6DC( btlCtx_t *ctx, UnkObj_8008E14C *obj );
s32  func_8017CB20( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos );
s32  func_8017CE9C( btlCtx_t *ctx, VECTOR *pos );
s32  func_8017C744( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDGD20_1C_H */
