// AC.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/AC.h"

#include <abs.h>

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017C0AC);

/*
================
func_8017C608

Sets the colour matrix D_80180AFC: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C608( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_80180AFC.m[0][0] = D_80180AFC.m[1][1] = D_80180AFC.m[2][2] = ONE;
        D_80180AFC.m[1][0] = D_80180AFC.m[2][0] = 0;
    } else {
        D_80180AFC.m[1][1] = D_80180AFC.m[2][2] = 0;
        D_80180AFC.m[0][0] = r;
        D_80180AFC.m[1][0] = g;
        D_80180AFC.m[2][0] = b;
    }
}

/*
================
func_8017C680
================
*/
void func_8017C680( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B24.vx = arg0;
    D_80180B24.vy = arg1;
    D_80180B24.vz = arg2;
    D_80180B2C.vx = arg3;
    D_80180B2C.vy = arg4;
    D_80180B2C.vz = arg5;
}

/*
================
func_8017C6C0
================
*/
void func_8017C6C0( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B34.vx = arg0;
    D_80180B34.vy = arg1;
    D_80180B34.vz = arg2;
    D_80180B3C.vx = arg3;
    D_80180B3C.vy = arg4;
    D_80180B3C.vz = arg5;
}

/*
================
func_8017C700
================
*/
void func_8017C700( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B44 = arg0 << 8;
    D_80180B48 = arg1 << 8;
    D_80180B4C = arg2 << 8;
    D_80180B50 = arg3;
    D_80180B54 = arg4;
    D_80180B58 = arg5;
}

/*
================
func_8017C74C

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017C74C( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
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
func_8017C910

Places a move between its start unk_1C and its end unk_C, by the frames left: what
func_8006C250 (55710) does, without the step
================
*/
void func_8017C910( UnkMove_8006C250 *move )
{
    move->unk_2C.vx = move->unk_1C.vx + ( move->unk_C.vx - move->unk_1C.vx ) * move->unk_4 / move->unk_0;
    move->unk_2C.vy = move->unk_1C.vy + ( move->unk_C.vy - move->unk_1C.vy ) * move->unk_4 / move->unk_0;
    move->unk_2C.vz = move->unk_1C.vz + ( move->unk_C.vz - move->unk_1C.vz ) * move->unk_4 / move->unk_0;
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CA10);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CAAC);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CB80);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CC44);

/*
================
func_8017CDE4

Command callback
================
*/
void func_8017CDE4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 3, 0x10, 0x66, 0x66 );
    func_800889E8( ctx, 0x20, 6 );
    func_80079FE4( ctx, 0x20 );
    func_800887AC( ctx, 0x20 );
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CE6C);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CFC8);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D040);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D104);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D214);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D2C8);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D408);

void func_8017D54C(void) {
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D554);

/*
================
func_8017D5FC

Command callback
================
*/
s32 func_8017D5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2194( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    func_800A2470( ctx, target, 0, 2, 0xA );
    return 0;
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D674);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D7F0);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017DCDC);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E32C);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E5C8);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E8B8);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E9D0);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017EDCC);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017EF64);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017F198);
