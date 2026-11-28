// 70.c -- BIN\CDEF.BIN entry 0, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef00/70.h"

#include <abs.h>
#include <rand.h>

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017C070);

/*
================
func_8017C598

Sets the colour matrix D_801804A8: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C598( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_801804A8.m[0][0] = D_801804A8.m[1][1] = D_801804A8.m[2][2] = ONE;
        D_801804A8.m[1][0] = D_801804A8.m[2][0] = 0;
    } else {
        D_801804A8.m[1][1] = D_801804A8.m[2][2] = 0;
        D_801804A8.m[0][0] = r;
        D_801804A8.m[1][0] = g;
        D_801804A8.m[2][0] = b;
    }
}

/*
================
func_8017C610
================
*/
void func_8017C610( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_801804D0.vx = arg0;
    D_801804D0.vy = arg1;
    D_801804D0.vz = arg2;
    D_801804D8.vx = arg3;
    D_801804D8.vy = arg4;
    D_801804D8.vz = arg5;
}

/*
================
func_8017C650
================
*/
void func_8017C650( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_801804E0.vx = arg0;
    D_801804E0.vy = arg1;
    D_801804E0.vz = arg2;
    D_801804E8.vx = arg3;
    D_801804E8.vy = arg4;
    D_801804E8.vz = arg5;
}

/*
================
func_8017C690
================
*/
void func_8017C690( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_801804F0 = arg0 << 8;
    D_801804F4 = arg1 << 8;
    D_801804F8 = arg2 << 8;
    D_801804FC = arg3;
    D_80180500 = arg4;
    D_80180504 = arg5;
}

/*
================
func_8017C6DC

Places a move between its start unk_1C and its end unk_C, by the frames left: what
func_8006C250 (55710) does, without the step
================
*/
void func_8017C6DC( UnkMove_8006C250 *move )
{
    move->unk_2C.vx = move->unk_1C.vx + ( move->unk_C.vx - move->unk_1C.vx ) * move->unk_4 / move->unk_0;
    move->unk_2C.vy = move->unk_1C.vy + ( move->unk_C.vy - move->unk_1C.vy ) * move->unk_4 / move->unk_0;
    move->unk_2C.vz = move->unk_1C.vz + ( move->unk_C.vz - move->unk_1C.vz ) * move->unk_4 / move->unk_0;
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017C7DC);
#ifdef NON_MATCHING
/*
================
func_8017C7DC

Spawns effect 0x384 on who: a unit, or with flags 0x01000000 two VECTORs (from, to)
NON_MATCHING: retail copies the pointer to $v0 and steps it there; this
spelling stores $a1 and computes the second pointer apart
================
*/
void func_8017C7DC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 flags )
{
    UnkUnit_80071C48 *target;

    if ( flags & 0x1000000 ) {
        D_80180548.unk_1C = (VECTOR *)unit;
        D_80180548.unk_20 = (VECTOR *)unit + 1;
        target = NULL;
    } else {
        target = unit;
    }
    D_80180548.unk_0 = flags | 1;
    D_80180548.unk_18 = 0x384;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x50;
    D_80180548.unk_C = arg2;
    D_80180548.unk_4 = 0x10;
    D_80180548.unk_5 = 0x10;
    D_80180548.unk_9 = 0;
    D_80180548.unk_8 = 0;
    D_80180548.unk_10 = 0;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    func_8017C070( ctx, target, target );
}
#endif

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017C8AC);
#ifdef NON_MATCHING
/*
================
func_8017C8AC

Spawns effect 0x385 on who, as func_8017C7DC
NON_MATCHING: as func_8017C7DC
================
*/
void func_8017C8AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 flags, s32 arg3, s32 arg4 )
{
    UnkUnit_80071C48 *target;

    if ( flags & 0x1000000 ) {
        D_80180548.unk_1C = (VECTOR *)unit;
        D_80180548.unk_20 = (VECTOR *)unit + 1;
        target = NULL;
    } else {
        target = unit;
    }
    D_80180548.unk_18 = 0x385;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x5F;
    D_80180548.unk_4 = 1;
    D_80180548.unk_5 = 1;
    D_80180548.unk_0 = flags;
    D_80180548.unk_9 = 0x20;
    D_80180548.unk_8 = 0x20;
    D_80180548.unk_C = arg3;
    D_80180548.unk_10 = arg4;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    func_8017C070( ctx, target, target );
}
#endif

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017C980);
#ifdef NON_MATCHING
/*
================
func_8017C980

Spawns effect 0x386 from pos[0] to pos[1]
NON_MATCHING: the store of unk_1C is scheduled before that of unk_18
================
*/
void func_8017C980( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, VECTOR *pos, s32 arg3, s32 arg4,
                    s32 arg5, s32 arg6, s32 flags )
{
    D_80180548.unk_18 = 0x386;
    D_80180548.unk_20 = pos + 1;
    D_80180548.unk_1C = pos;
    D_80180548.unk_0 = flags | 0x1000001;
    D_80180548.unk_4 = arg4;
    D_80180548.unk_6 = 0;
    D_80180548.unk_7 = arg3;
    D_80180548.unk_5 = 1;
    D_80180548.unk_9 = arg5;
    D_80180548.unk_8 = arg5;
    D_80180548.unk_C = 0;
    D_80180548.unk_10 = arg6;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    func_8017C070( ctx, unit, unit );
}
#endif

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017CA40);

/*
================
func_8017CC10
================
*/
void func_8017CC10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017CC70);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017CD4C);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017CF30);

/*
================
func_8017D110

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x1000), then spawns effect 0x387
from unit to target
================
*/
void func_8017D110( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C610( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180548.unk_0 = 0xC000201;
    D_80180548.unk_18 = 0x387;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x66;
    D_80180548.unk_4 = 2;
    D_80180548.unk_5 = 1;
    D_80180548.unk_9 = 0x10;
    D_80180548.unk_8 = 0x10;
    D_80180548.unk_C = 0x5E;
    D_80180548.unk_10 = 1;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    func_8017C070( ctx, unit, target );
}

/*
================
func_8017D204

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x1000), then spawns effect 0x387
on unit
================
*/
void func_8017D204( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C610( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180548.unk_0 = 0xC000201;
    D_80180548.unk_18 = 0x387;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x66;
    D_80180548.unk_4 = 2;
    D_80180548.unk_5 = 1;
    D_80180548.unk_9 = 0x20;
    D_80180548.unk_8 = 0x20;
    D_80180548.unk_C = 0x5E;
    D_80180548.unk_10 = 2;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    func_8017C070( ctx, unit, unit );
}

/*
================
func_8017D2EC

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017D2EC( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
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
func_8017D4B0

func_8017D2EC with the pitch the other way
================
*/
void func_8017D4B0( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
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

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017D674);
#ifdef NON_MATCHING
/*
================
func_8017D674

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 4 or 1 (by mode) further on to the start point unk_1C.
NON_MATCHING: register wall; retail shifts the random magnitude into $v0, this spelling keeps it
in $v1 (12 words; a static inline helper gives the same)
================
*/
void func_8017D674( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 mode )
{
    s32 kx;
    s32 ky;
    s32 kz;
    s32 r;
    s32 d;

    switch ( mode ) {
    case 0:
        kx = 4;
        ky = 4;
        kz = 4;
        break;
    case 1:
        kx = 1;
        ky = 4;
        kz = 1;
        break;
    }

    r = rand();
    d = r & 0x1F;
    d <<= 8;
    if ( !( r & 0x20 ) ) {
        d = -d;
    }
    entry->unk_4.unk_C.vx = entry->unk_4.unk_2C.vx = pos.vx + d * mode;
    entry->unk_4.unk_1C.vx = entry->unk_4.unk_2C.vx + d * kx;

    r = rand();
    d = r & 0x1F;
    d <<= 8;
    if ( !( r & 0x20 ) ) {
        d = -d;
    }
    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy = pos.vy + d * mode;
    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy + d * ky;

    r = rand();
    d = r & 0x1F;
    d <<= 8;
    if ( !( r & 0x20 ) ) {
        d = -d;
    }
    entry->unk_4.unk_C.vz = entry->unk_4.unk_2C.vz = pos.vz + d * mode;
    entry->unk_4.unk_1C.vz = entry->unk_4.unk_2C.vz + d * kz;
}
#endif

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017D7F0);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017DCDC);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017E1FC);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017E4E0);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017E758);

/*
================
func_8017E9D8
================
*/
void func_8017E9D8( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    if ( rec->unk_0 - 1 == 1 ) {
        func_8017C6DC( move );
        model->unk_4.unk_4.vz += 0x100;
    }
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017EA28);

/*
================
func_8017EB90

Entry step: at step 2 moves the entry, places its model, sways it along the sine of its frames
left (by the record's D_8012D3F0 word unk_C, scaled from D_80180508 and D_80180520), turns it
0x100 and on even frames shows func_800A1BB0's kind 0, 0x7F at its place
================
*/
void func_8017EB90( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 n = D_8012D3F0[rec - D_800D2CDC].unk_C;

    if ( rec->unk_0 - 1 == 1 ) {
        func_8017C6DC( move );
        func_8017D4B0( entry, model, 0, 0, 0 );
        move->unk_2C.vx += rsin( move->unk_4 << 7 ) * D_80180508[n] / 4096 << 8;
        move->unk_2C.vy -= rsin( move->unk_4 << 7 ) * D_80180520[n] / 4096 << 8;
        model->unk_4.unk_4.vz += 0x100;
        if ( !( move->unk_4 & 1 ) ) {
            func_800A1BB0( ctx, 0, 0x7F, move->unk_2C, 0x7D00 );
        }
    }
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017ED20);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017F4D8);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017F7A0);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017F940);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017FAF4);
