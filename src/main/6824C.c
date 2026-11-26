// 6824C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80078E6C);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079158);

/*
================
func_80079324

Stops the moves of ctx->unk_7024 in mask (bit i: move i)
================
*/
void func_80079324( UnkCtx_80071C48 *ctx, s32 mask )
{
    if ( mask & 1 ) {
        ctx->unk_7108 = 0;
    }
    if ( mask & 2 ) {
        ctx->unk_710A = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079348);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079778);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079824);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_800798F4);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_800799D0);

/*
================
func_80079AA8

func_80079AD0 at 8/4096 of the way, with pos's own height
================
*/
void func_80079AA8( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 frames )
{
    func_80079AD0( ctx, pos, frames, 0, 8 );
}

/*
================
func_80079AD0

Runs move 0 of ctx->unk_7024 (handler 4) over frames, from where it is to scale/4096 of where
it is plus pos; at height -50 plus where it is unless keepHeight is 0
================
*/
void func_80079AD0( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 frames, s32 keepHeight,
                    s32 scale )
{
    UnkVec_8006C250 to;
    UnkVec_8006C250 add;
    s32             y;

    to = ctx->unk_7048.unk_2C;
    add = *pos;
    y = -50;
    if ( keepHeight == 0 ) {
        y = add.unk_4;
    }
    to.unk_0 = ( to.unk_0 + add.unk_0 ) * scale / 4096;
    to.unk_4 = ( to.unk_4 + y ) * scale / 4096;
    to.unk_8 = ( to.unk_8 + add.unk_8 ) * scale / 4096;
    func_8006CF68( &ctx->unk_7048, &to );
    ctx->unk_7048.unk_0 = frames;
    ctx->unk_7048.unk_4 = frames;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_80079BE8

Makes move 1 of ctx->unk_7024 follow unit (handler 5)
================
*/
void func_80079BE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    // MATCH-PENDING: the cast stands for a mistyped member; unk_7114 is UnkCam_8007A728's
    // unk_EC[1], a unit pointer, still a flat s32 in btl_local.h (header request)
    ctx->unk_7114 = (s32)unit;
    ctx->unk_710A = 5;
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079BF8);

/*
================
func_80079DE0

Runs move 1 of ctx->unk_7024 (handler 4) over frames to pos; with direct 0 through
func_8006CF68, else pos as it is
================
*/
void func_80079DE0( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *pos, s32 frames, s32 direct )
{
    if ( direct == 0 ) {
        // BUG: passes the address of the parameter pos, not pos
        func_8006CF68( &ctx->unk_7084, &pos );
    } else {
        ctx->unk_7084.unk_1C = *pos;
    }
    ctx->unk_7084.unk_0 = frames;
    ctx->unk_7084.unk_4 = frames;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079E64);

/*
================
func_80079FA8

Puts the move of ctx->unk_6EE4 at pos
================
*/
void func_80079FA8( UnkCtx_80071C48 *ctx, UnkVec_8006C250 pos )
{
    ctx->unk_6EF8.unk_2C = pos;
}

/*
================
func_80079FDC

Stops the move of ctx->unk_6EE4
================
*/
void func_80079FDC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_701C = 0;
}

/*
================
func_80079FE4

Runs the move of ctx->unk_6EE4 with handler 1 over frames
================
*/
void func_80079FE4( UnkCtx_80071C48 *ctx, s32 frames )
{
    ctx->unk_701C = 1;
    ctx->unk_6EF8.unk_0 = frames;
    ctx->unk_6EF8.unk_4 = frames;
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079FF8);

/*
================
func_8007A148

Runs the move of ctx->unk_6EE4 from from to to over frames (handler 2)
================
*/
void func_8007A148( UnkCtx_80071C48 *ctx, UnkVec_8006C250 *from, UnkVec_8006C250 *to,
                    s32 frames )
{
    ctx->unk_6EF8.unk_C = *from;
    ctx->unk_6EF8.unk_1C = *to;
    ctx->unk_6EF8.unk_0 = frames;
    ctx->unk_6EF8.unk_4 = frames;
    ctx->unk_6EF8.unk_8 = 0;
    ctx->unk_701C = 2;
}

/*
================
func_8007A1A0

Handler 0 of move 0: ends it
================
*/
s32 func_8007A1A0( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    cam->unk_0 &= ~1;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    return 0;
}

/*
================
func_8007A1CC

Handler 1 of move 0: from where it is back to cam->unk_4 in 16 frames
================
*/
s32 func_8007A1CC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        func_8006CF68( &cam->unk_24[idx], &cam->unk_4[idx] );
        cam->unk_24[idx].unk_0 = 16;
        cam->unk_24[idx].unk_4 = 16;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else if ( func_8006C250( &cam->unk_24[idx] ) == 0 ) {
        cam->unk_E4[idx] = 0;
    }
    return 0;
}

#ifdef NON_MATCHING
// NON_MATCHING: same calls, CFG and stores; schedule wall at the end. Retail computes
// &cam->unk_E4[idx] and the return value before the stores to unk_0/unk_4 of the move; here they
// follow them. Tried: chained assignments of the zeros and of the vector copies, the handler swap
// ahead of the zeros (worse).
/*
================
func_8007A294

Handlers 2 and 3 of move 0: puts it at cam->unk_4 (handler 3 at D_8012D760 when
D_80134268.unk_1 is 2 or more)
================
*/
s32 func_8007A294( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    func_8006CF68( move, &cam->unk_4[idx] );
    if ( cam->unk_E4[idx] == 3 && D_80134268.unk_1 >= 2 ) {
        func_8006CF68( move, &D_8012D760[idx] );
    }
    cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_1C;
    cam->unk_24[idx].unk_2C = cam->unk_24[idx].unk_C;
    cam->unk_24[idx].unk_0 = 0;
    cam->unk_24[idx].unk_4 = 0;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    cam->unk_E4[idx] = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007A294);
#endif

/*
================
func_8007A3AC

Handler 4 of move 0: starts from where it is, then steps it (func_8006C37C when unk_8 is set)
================
*/
s32 func_8007A3AC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    s32 running;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        if ( cam->unk_24[idx].unk_8 != 0 ) {
            running = func_8006C37C( &cam->unk_24[idx] );
        } else {
            running = func_8006C250( &cam->unk_24[idx] );
        }
        if ( running == 0 ) {
            cam->unk_E4[idx] = 0;
        }
    }
    return 0;
}

/*
================
func_8007A484

Handler 5 of move 0: circles unk_C, radius unk_1C.unk_0 at angle unk_1C.unk_4, both stepped
(by unk_4 and unk_8) for unk_0 frames
================
*/
s32 func_8007A484( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        cam->unk_24[idx].unk_2C.unk_0 = cam->unk_24[idx].unk_C.unk_0;
        cam->unk_24[idx].unk_2C.unk_8 = cam->unk_24[idx].unk_C.unk_8;
        cam->unk_24[idx].unk_2C.unk_0 +=
        ( move->unk_1C.unk_0 * rsin( move->unk_1C.unk_4 ) / 4096 ) << 8;
        cam->unk_24[idx].unk_2C.unk_8 +=
        ( move->unk_1C.unk_0 * rcos( move->unk_1C.unk_4 ) / 4096 ) << 8;
        move->unk_1C.unk_4 += move->unk_8;
        move->unk_1C.unk_0 += move->unk_4;
        if ( move->unk_0 > 0 && --move->unk_0 == 0 ) {
            cam->unk_E4[idx] = 0;
        }
    }
    return 0;
}

/*
================
func_8007A5B8

Handler 6 of move 0: circles unk_C like handler 5, the radius growing by unk_1C.unk_8, and
falls until unk_2C.unk_4 is -0x7D000
================
*/
s32 func_8007A5B8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    }
    cam->unk_24[idx].unk_2C.unk_0 = cam->unk_24[idx].unk_C.unk_0;
    cam->unk_24[idx].unk_2C.unk_8 = cam->unk_24[idx].unk_C.unk_8;
    cam->unk_24[idx].unk_2C.unk_0 +=
        ( move->unk_1C.unk_0 * rsin( move->unk_1C.unk_4 ) / 4096 ) << 8;
    cam->unk_24[idx].unk_2C.unk_8 +=
        ( move->unk_1C.unk_0 * rcos( move->unk_1C.unk_4 ) / 4096 ) << 8;
    move->unk_1C.unk_4 += move->unk_8;
    move->unk_1C.unk_0 += cam->unk_24[idx].unk_1C.unk_8;
    cam->unk_24[idx].unk_2C.unk_4 -= 0x5D00;
    if ( cam->unk_24[idx].unk_2C.unk_4 < -0x7D000 ) {
        cam->unk_24[idx].unk_2C.unk_4 = -0x7D000;
        cam->unk_E4[idx] = 0;
    }
    return 0;
}

/*
================
func_8007A6F4

The last handler of move 0: does nothing
================
*/
s32 func_8007A6F4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    }
    return 0;
}

/*
================
func_8007A728

Runs the handler of move 0 of cam (ctx->unk_7024); with D_80134268.unk_1 set, states from 12 on
but 16 take handler 3
================
*/
void func_8007A728( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam )
{
    cam->unk_0 |= 1;
    if ( D_80134268.unk_1 != 0 && ctx->unk_2 >= 12 && ctx->unk_2 != 16 ) {
        cam->unk_E4[0] = 3;
        cam->unk_0 &= ~1;
    }
    D_800C9324[cam->unk_E4[0]]( ctx, cam, 0 );
}

/*
================
func_8007A7B8

Handler 0 of move 1: ends it
================
*/
s32 func_8007A7B8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    cam->unk_0 &= ~2;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    return 0;
}

/*
================
func_8007A7E4

Handler 1 of move 1: from where it is back to cam->unk_4 in 16 frames
================
*/
s32 func_8007A7E4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        func_8006CF68( &cam->unk_24[idx], &cam->unk_4[idx] );
        cam->unk_24[idx].unk_0 = 16;
        cam->unk_24[idx].unk_4 = 16;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else if ( func_8006C250( &cam->unk_24[idx] ) == 0 ) {
        cam->unk_E4[idx] = 0;
    }
    return 0;
}

#ifdef NON_MATCHING
// NON_MATCHING: the twin of func_8007A294, with the same schedule wall.
/*
================
func_8007A8AC

Handlers 2 and 3 of move 1: puts it at cam->unk_4 (handler 3 at D_8012D760 when
D_80134268.unk_1 is 2 or more)
================
*/
s32 func_8007A8AC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    func_8006CF68( move, &cam->unk_4[idx] );
    if ( cam->unk_E4[idx] == 3 && D_80134268.unk_1 >= 2 ) {
        func_8006CF68( move, &D_8012D760[idx] );
    }
    cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_1C;
    cam->unk_24[idx].unk_2C = cam->unk_24[idx].unk_C;
    cam->unk_24[idx].unk_0 = 0;
    cam->unk_24[idx].unk_4 = 0;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    cam->unk_E4[idx] = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007A8AC);
#endif

/*
================
func_8007A9C4

Handler 4 of move 1: starts from where it is, then steps it (func_8006C37C when unk_8 is set)
================
*/
s32 func_8007A9C4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    s32 running;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        if ( cam->unk_24[idx].unk_8 != 0 ) {
            running = func_8006C37C( &cam->unk_24[idx] );
        } else {
            running = func_8006C250( &cam->unk_24[idx] );
        }
        if ( running == 0 ) {
            cam->unk_E4[idx] = 0;
        }
    }
    return 0;
}

/*
================
func_8007AA9C

Handler 5 of move 1: puts it halfway between unk_1C and unk_2C of the move of the unit it
follows, the latter plus the unit's unk_168
================
*/
s32 func_8007AA9C( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkUnit_80071C48    *unit;
    UnkMove_8006C250    move;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        unit = cam->unk_EC[idx];
        move = unit->unk_194;
        func_8006CEF4( &move.unk_2C, &unit->unk_168 );
        cam->unk_24[idx].unk_2C.unk_0 = ( move.unk_2C.unk_0 + move.unk_1C.unk_0 ) / 2;
        cam->unk_24[idx].unk_2C.unk_8 = ( move.unk_2C.unk_8 + move.unk_1C.unk_8 ) / 2;
    }
    return 0;
}

/*
================
func_8007ABA8

Handler 6 of move 1: takes the move of the unit it follows, plus the unit's unk_178
================
*/
s32 func_8007ABA8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkUnit_80071C48 *unit;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        unit = cam->unk_EC[idx];
        cam->unk_24[idx] = unit->unk_194;
        func_8006CEF4( &cam->unk_24[idx].unk_2C, &unit->unk_178 );
    }
    return 0;
}

/*
================
func_8007AC70
================
*/
s32 func_8007AC70( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    }
    cam->unk_E8[idx] = cam->unk_E4[idx];
    return 0;
}

/*
================
func_8007ACB0

Runs the handler of move 1 of cam (ctx->unk_7024); with D_80134268.unk_1 set, states from 12 on
but 16 take handler 3
================
*/
void func_8007ACB0( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam )
{
    cam->unk_0 |= 2;
    if ( D_80134268.unk_1 != 0 && ctx->unk_2 >= 12 && ctx->unk_2 != 16 ) {
        cam->unk_E4[1] = 3;
        cam->unk_0 &= ~2;
    }
    D_800C9340[cam->unk_E4[1]]( ctx, cam, 1 );
}

/*
================
func_8007AD40

Handler 0 of the move of ctx->unk_6EE4: ends it
================
*/
s32 func_8007AD40( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    obj->unk_0 &= ~1;
    obj->unk_13A = obj->unk_138;
    return 0;
}

/*
================
func_8007AD60

Handler 1: from where it is back to obj->unk_4, in 32 frames unless they are set
================
*/
s32 func_8007AD60( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_14.unk_C = obj->unk_14.unk_2C;
        func_8006CF68( &obj->unk_14, &obj->unk_4 );
        if ( obj->unk_14.unk_4 == 0 ) {
            obj->unk_14.unk_0 = 32;
            obj->unk_14.unk_4 = 32;
        }
        obj->unk_13A = obj->unk_138;
    } else if ( func_8006C250( &obj->unk_14 ) == 0 ) {
        obj->unk_138 = 0;
    }
    return 0;
}

/*
================
func_8007AE00

Handler 2: starts from where it is, then steps it (func_8006C37C when unk_8 is set)
================
*/
s32 func_8007AE00( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    s32 running;

    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_14.unk_C = obj->unk_14.unk_2C;
        obj->unk_13A = obj->unk_138;
    } else {
        if ( obj->unk_14.unk_8 != 0 ) {
            running = func_8006C37C( &obj->unk_14 );
        } else {
            running = func_8006C250( &obj->unk_14 );
        }
        if ( running == 0 ) {
            obj->unk_138 = 0;
        }
    }
    return 0;
}

/*
================
func_8007AE9C

Handler 3: circles unk_C like func_8007A484, the radius fixed
================
*/
s32 func_8007AE9C( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    UnkMove_8006C250 *move;

    move = &obj->unk_14;
    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_13A = obj->unk_138;
    } else {
        move->unk_2C.unk_0 = move->unk_C.unk_0;
        move->unk_2C.unk_4 = move->unk_C.unk_4;
        move->unk_2C.unk_8 = move->unk_C.unk_8;
        move->unk_2C.unk_0 += ( move->unk_1C.unk_0 * rsin( move->unk_1C.unk_4 ) / 4096 ) << 8;
        move->unk_2C.unk_8 += ( move->unk_1C.unk_0 * rcos( move->unk_1C.unk_4 ) / 4096 ) << 8;
        move->unk_1C.unk_4 += move->unk_8;
        if ( move->unk_0 > 0 && --move->unk_0 == 0 ) {
            obj->unk_138 = 0;
        }
    }
    return 0;
}

/*
================
func_8007AF90
================
*/
s32 func_8007AF90( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_13A = obj->unk_138;
    }
    return 0;
}

/*
================
func_8007AFBC

Runs the handler of obj (ctx->unk_6EE4)
================
*/
void func_8007AFBC( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    obj->unk_0 |= 1;
    D_800C935C[obj->unk_138]( ctx, obj );
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B000);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E880);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E894);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E8A8);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B138);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E8BC);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B400);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B4A8);

/*
================
func_8007B5FC

Kind 3: move 1 of ctx->unk_7024 to the origin, move 0 high above to the side of unit, both in
16 frames
================
*/
void func_8007B5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    if ( again == 0 ) {
        ctx->unk_7084.unk_1C.unk_0 = 0;
        ctx->unk_7084.unk_1C.unk_4 = 0;
        ctx->unk_7084.unk_1C.unk_8 = 0;
        ctx->unk_7084.unk_0 = 16;
        ctx->unk_7084.unk_4 = 16;
        ctx->unk_7084.unk_8 = 0;
        ctx->unk_710A = 4;
        ctx->unk_7048.unk_1C.unk_0 = unit->unk_4 ? -0x5000 : 0x5000;
        ctx->unk_7048.unk_1C.unk_8 = unit->unk_4 ? -0x3C00 : 0x3C00;
        ctx->unk_7048.unk_1C.unk_4 = -0x7D000;
        ctx->unk_7048.unk_0 = 16;
        ctx->unk_7048.unk_4 = 16;
        ctx->unk_7048.unk_8 = 0;
        ctx->unk_7108 = 4;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B678);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B744);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B8E4);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007BA54);

/*
================
func_8007BCB8

Runs move 1 of ctx->unk_7024 (handler 4) over frames to where unit is, plus its unk_168
================
*/
void func_8007BCB8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 frames )
{
    ctx->unk_7084.unk_1C = unit->unk_194.unk_2C;
    func_8006CEF4( &ctx->unk_7084.unk_1C, &unit->unk_168 );
    ctx->unk_7084.unk_0 = frames;
    ctx->unk_7084.unk_4 = frames;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8007BD28

Nonzero while a move of ctx->unk_7024 runs
================
*/
inline s32 func_8007BD28( UnkCtx_80071C48 *ctx )
{
    return ctx->unk_7024 & 3;
}

/*
================
func_8007BD34
================
*/
s32 func_8007BD34( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 )
{
    s32 result;

    result = 0;
    if ( D_800D2E74 != 0 && D_800D2E74 == 1 ) {
        result = arg1 < arg2 * 3 / 4;
    }
    return result;
}

/*
================
func_8007BD78

Kind 0: move 1 of ctx->unk_7024 follows unit, move 0 goes to it; the next call stops move 1
================
*/
s32 func_8007BD78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 0 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_80079BE8( ctx, unit );
        func_80079AA8( ctx, &unit->unk_194.unk_1C, 32 );
        break;
    case 1:
        func_80079324( ctx, 2 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BE14

Kind 1: move 1 of ctx->unk_7024 goes to target; once both moves are done, stops them
================
*/
s32 func_8007BE14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( D_800D2E74 != 1 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_8007BCB8( ctx, target, 8 );
        break;
    case 1:
        if ( !( ctx->unk_7024 & 3 ) ) {
            D_800D2FDC = 2;
            func_80079324( ctx, 3 );
        }
        break;
    case 2:         // done
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BEAC

Kind 2: func_8007B4A8 once; the next call stops move 1
================
*/
s32 func_8007BEAC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 2 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_8007B4A8( ctx, unit, 1 );
        break;
    case 1:
        func_80079324( ctx, 2 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BF20

Kind 4: move 1 of ctx->unk_7024 follows unit, move 0 goes 6/4096 of the way to it; the next call
stops move 1
================
*/
s32 func_8007BF20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 4 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_80079BE8( ctx, unit );
        func_80079AD0( ctx, &unit->unk_194.unk_1C, 16, 0, 6 );
        break;
    case 1:
        func_80079324( ctx, 2 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BFCC

Kind 5: move 1 of ctx->unk_7024 follows unit, then func_8007B744; the next call stops both
================
*/
s32 func_8007BFCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 5 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_80079BE8( ctx, unit );
        func_8007B744( ctx, unit, 1 );
        break;
    case 1:
        func_80079324( ctx, 3 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007C06C

Kind 7: func_8007B8E4 on unit, then on target
================
*/
s32 func_8007C06C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( D_800D2E74 != 7 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_8007B8E4( ctx, unit, 1 );
        break;
    case 1:
        D_800D2FDC = 2;
        func_8007B8E4( ctx, target, 2 );
        break;
    case 2:         // done
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E8CC);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C0F0);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C188);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C368);

/*
================
func_8007C504

With kind 11, stops both moves of ctx->unk_7024 once
================
*/
s32 func_8007C504( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 11 ) {
        return 0;
    }
    if ( D_800D2FDC == 0 ) {
        D_800D2FDC = 1;
        func_80079324( ctx, 3 );
    }
    // R36: falls off its end, like retail (implicit int)
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C55C);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E8E8);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C624);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E918);

INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E930);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C8B0);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007CAB8);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007CBD8);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007CD08);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007CF18);

/*
================
func_8007D11C
================
*/
void func_8007D11C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_8007CF18( ctx, unit, unit, 0 );
}

#ifdef NON_MATCHING
// NON_MATCHING: register wall: retail keeps kind in $v0 and moves kind + 1 into $a3; here GCC
// builds kind in $a3. Tried: kind++ before the call, 1 + kind, kind = 1 / 2 by an if (CFG changes).
/*
================
func_8007D140
================
*/
void func_8007D140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    s32 kind;

    kind = ( unit->unk_100 & 0x404 ) != 0;
    if ( target->unk_8->unk_88 & 0x8000 ) {
        kind += 2;
    }
    func_8007CF18( ctx, unit, target, 1 + kind );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007D140);
#endif

/*
================
func_8007D184
================
*/
void func_8007D184( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8007CF18( ctx, unit, target, ( target->unk_8->unk_88 >> 15 ) + 5 );
}

/*
================
func_8007D1B8
================
*/
void func_8007D1B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkCmd_8008EE10 *cmd;
    UnkVec_8006C250 pos;

    cmd = unit->unk_128;
    if ( cmd->unk_4 == -3 ) {
        func_8007D11C( ctx, &ctx->unk_25E8->unk_1C[0] );
    } else if ( cmd->unk_6 == -1 ) {
        func_8006FC2C( ctx, unit, cmd->unk_4, -1, &pos );
        func_8007C8B0( ctx, pos, 0 );
    } else {
        func_8007D11C( ctx, &ctx->unk_64[cmd->unk_4].unk_1C[cmd->unk_6] );
    }
}

/*
================
func_8007D288
================
*/
void func_8007D288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkCmd_8008EE10 *cmd;
    UnkVec_8006C250 pos;

    cmd = unit->unk_128;
    func_8006FC2C( ctx, unit, cmd->unk_4, cmd->unk_6, &pos );
    func_8007CD08( ctx, pos, 0 );
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007D2EC);

/*
================
func_8007D3AC
================
*/
s32 func_8007D3AC( UnkCtx_80071C48 *ctx )
{
    s32 result;

    result = 0;
    if ( D_800D2E74 == 12 ) {
        result = func_8007BD28( ctx ) == 0;
    }
    return result;
}

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007D3D8);

/*
================
func_8007D564
================
*/
void func_8007D564( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 == 0 ) {
        if ( unit->unk_128->unk_1 == 16 ) {
            func_80079BF8( ctx, unit, 64 );
        }
    } else {
        func_8007D1B8( ctx, unit );
    }
}

/*
================
func_8007D5B8
================
*/
void func_8007D5B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 == 0 ) {
        if ( unit->unk_128->unk_1 == 28 ) {
            func_80079BF8( ctx, unit, 64 );
        }
    } else {
        func_8007D288( ctx, unit );
    }
}
