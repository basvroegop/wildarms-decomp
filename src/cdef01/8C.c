// 8C.c -- BIN\CDEF.BIN entry 1, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef01/8C.h"

#include <abs.h>

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017C08C);

/*
================
func_8017C5B4

Sets the colour matrix D_80180C68: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C5B4( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_80180C68.m[0][0] = D_80180C68.m[1][1] = D_80180C68.m[2][2] = ONE;
        D_80180C68.m[1][0] = D_80180C68.m[2][0] = 0;
    } else {
        D_80180C68.m[1][1] = D_80180C68.m[2][2] = 0;
        D_80180C68.m[0][0] = r;
        D_80180C68.m[1][0] = g;
        D_80180C68.m[2][0] = b;
    }
}

/*
================
func_8017C62C
================
*/
void func_8017C62C( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180C94.vx = arg0;
    D_80180C94.vy = arg1;
    D_80180C94.vz = arg2;
    D_80180C9C.vx = arg3;
    D_80180C9C.vy = arg4;
    D_80180C9C.vz = arg5;
}

/*
================
func_8017C66C
================
*/
void func_8017C66C( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180CA4.vx = arg0;
    D_80180CA4.vy = arg1;
    D_80180CA4.vz = arg2;
    D_80180CAC.vx = arg3;
    D_80180CAC.vy = arg4;
    D_80180CAC.vz = arg5;
}

/*
================
func_8017C6AC
================
*/
void func_8017C6AC( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180CB4 = arg0 << 8;
    D_80180CB8 = arg1 << 8;
    D_80180CBC = arg2 << 8;
    D_80180CC0 = arg3;
    D_80180CC4 = arg4;
    D_80180CC8 = arg5;
}

/*
================
func_8017C6F8

Places a move between its start unk_1C and its end unk_C, by the frames left: what
func_8006C250 (55710) does, without the step
================
*/
void func_8017C6F8( UnkMove_8006C250 *move )
{
    move->unk_2C.vx = move->unk_1C.vx + ( move->unk_C.vx - move->unk_1C.vx ) * move->unk_4 / move->unk_0;
    move->unk_2C.vy = move->unk_1C.vy + ( move->unk_C.vy - move->unk_1C.vy ) * move->unk_4 / move->unk_0;
    move->unk_2C.vz = move->unk_1C.vz + ( move->unk_C.vz - move->unk_1C.vz ) * move->unk_4 / move->unk_0;
}

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017C7F8);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017C8C8);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017C99C);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017CA5C);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017CC50);

/*
================
func_8017CDC0
================
*/
void func_8017CDC0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
}

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017CE20);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017CEB0);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017CFD0);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017D05C);

/*
================
func_8017D178

Command callback
================
*/
void func_8017D178( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, unit, 0x10, 1, 5, 0x50, 0x50 );
}

/*
================
func_8017D1D8

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017D1D8( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
{
    UnkMove_8006C250 *move;
    s32 yaw;
    s32 pitch;

    move = &entry->unk_4;
    yaw = ratan2( move->unk_C.vx / 256 - move->unk_1C.vx / 256,
                  move->unk_C.vz / 256 - move->unk_1C.vz / 256 ) + 0x800;
    pitch = ratan2( move->unk_1C.vy / 256 - move->unk_C.vy / 256,
                    ABS( move->unk_1C.vz / 256 - move->unk_C.vz / 256 ) ) + 0x800;
    model->unk_4.unk_4.vx = ( pitch + rx + 0x1000 ) % 0x1000;
    model->unk_4.unk_4.vy = ( yaw + ry + 0x1000 ) % 0x1000;
    model->unk_4.unk_4.vz = ( rz + 0x1000 ) % 0x1000;
}

/*
================
func_8017D39C

func_8017D1D8 with the pitch the other way
================
*/
void func_8017D39C( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
{
    UnkMove_8006C250 *move;
    s32 yaw;
    s32 pitch;

    move = &entry->unk_4;
    yaw = ratan2( move->unk_C.vx / 256 - move->unk_1C.vx / 256,
                  move->unk_C.vz / 256 - move->unk_1C.vz / 256 ) + 0x800;
    pitch = ratan2( move->unk_C.vy / 256 - move->unk_1C.vy / 256,
                    ABS( move->unk_1C.vz / 256 - move->unk_C.vz / 256 ) ) + 0x800;
    model->unk_4.unk_4.vx = ( pitch + rx + 0x1000 ) % 0x1000;
    model->unk_4.unk_4.vy = ( yaw + ry + 0x1000 ) % 0x1000;
    model->unk_4.unk_4.vz = ( rz + 0x1000 ) % 0x1000;
}

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017D560);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017D6DC);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017DBC8);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017E0E8);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017E3CC);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017E6D0);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017E80C);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017EAA8);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017ECC4);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017EFF4);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017F084);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017F90C);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017FE20);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017FFEC);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_80180490);

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_80180698);
