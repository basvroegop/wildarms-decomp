// D4.c -- BIN\CDEF.BIN entry 3, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef03/D4.h"

#include <abs.h>

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017C0D4);

/*
================
func_8017C630

Sets the colour matrix D_8018234C: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C630( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_8018234C.m[0][0] = D_8018234C.m[1][1] = D_8018234C.m[2][2] = ONE;
        D_8018234C.m[1][0] = D_8018234C.m[2][0] = 0;
    } else {
        D_8018234C.m[1][1] = D_8018234C.m[2][2] = 0;
        D_8018234C.m[0][0] = r;
        D_8018234C.m[1][0] = g;
        D_8018234C.m[2][0] = b;
    }
}

/*
================
func_8017C6A8
================
*/
void func_8017C6A8( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80182374.vx = arg0;
    D_80182374.vy = arg1;
    D_80182374.vz = arg2;
    D_8018237C.vx = arg3;
    D_8018237C.vy = arg4;
    D_8018237C.vz = arg5;
}

/*
================
func_8017C6E8

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017C6E8( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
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
func_8017C8AC

func_8017C6E8 with the pitch the other way
================
*/
void func_8017C8AC( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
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

/*
================
func_8017CA70

Places a move between its start unk_1C and its end unk_C, by the frames left: what
func_8006C250 (55710) does, without the step
================
*/
void func_8017CA70( UnkMove_8006C250 *move )
{
    move->unk_2C.vx = move->unk_1C.vx + ( move->unk_C.vx - move->unk_1C.vx ) * move->unk_4 / move->unk_0;
    move->unk_2C.vy = move->unk_1C.vy + ( move->unk_C.vy - move->unk_1C.vy ) * move->unk_4 / move->unk_0;
    move->unk_2C.vz = move->unk_1C.vz + ( move->unk_C.vz - move->unk_1C.vz ) * move->unk_4 / move->unk_0;
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017CB70);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017CC44);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017CD0C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017CE8C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D024);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D18C);

/*
================
func_8017D21C

Command callback
================
*/
void func_8017D21C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2470( ctx, target, 0, 2, 0xA );
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D24C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D29C);

/*
================
func_8017D3C4

Command callback
================
*/
void func_8017D3C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    func_800A2310( ctx, target, 0x10, 2, 0xA, 0x50 );
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D44C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D49C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D5A8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D6F0);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D850);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017D924);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017DA54);

/*
================
func_8017DB58

Command callback
================
*/
void func_8017DB58( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 3, 4, 0x6C, 0x6C );
    func_800A2470( ctx, target, 6, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017DBF0

Command callback
================
*/
void func_8017DBF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017DC6C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017DD94);

/*
================
func_8017DEBC

Command callback
================
*/
void func_8017DEBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 4, 8, 0x91, 0x91 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017DF38

Command callback
================
*/
void func_8017DF38( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 4, 8, 0x90, 0x90 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017DFB4

Command callback
================
*/
void func_8017DFB4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 4, 8, 0xA, 0x3C );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017E034);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017E128);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017E264);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017E390);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017E3BC);

void func_8017E4C4(void) {
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017E4CC);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017EB3C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017EDD8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017F158);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017F4F8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017F558);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017F7D8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017F8D4);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017FBC8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017FC78);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017FF10);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8017FFE8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180194);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_801801C8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_801804B8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8018053C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_801806BC);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180708);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_8018088C);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180974);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180BC4);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180C04);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180F30);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180FC0);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80181BB8);

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80181EE4);
