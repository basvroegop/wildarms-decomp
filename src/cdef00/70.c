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
spelling stores $a1 and computes the second pointer apart. Also tried: a VECTOR *pos local
with pos++, a static inline helper taking the pointer, a chained assignment, reusing unit for
NULL (loses the else). The same wall is in cdef01 func_8017C7F8/C8C8, cdef02 func_8017CAAC and
cdef03 func_8017CB70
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

Spawns effect 0x386 from pos[0] to pos[1]; returns the spawner's result (cdef01's
func_80180490 tests it, and retail leaves $v0 alone after the call)
NON_MATCHING: scheduling wall. Retail stores unk_18 before unk_1C; every order of the unk_0,
unk_18, unk_1C and unk_20 stores (1C before 20), pos++ and a chained assignment put unk_1C first.
cdef01's func_8017C99C is the same function (effect 0x57A)
================
*/
s32 func_8017C980( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, VECTOR *pos, s32 arg3, s32 arg4,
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
    return func_8017C070( ctx, unit, unit );
}
#endif

/*
================
func_8017CA40

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x2000), then spawns effect 0x387
from unit's place (plus its offset and D_800C962C) to target's place plus its offset
================
*/
void func_8017CA40( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( unit ) );
    pos[0].vx += D_800C962C.vx;
    pos[0].vy += D_800C962C.vy;
    pos[0].vz += D_800C962C.vz;
    pos[1] = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &pos[1], func_80071A94( target ) );
    func_8017C610( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180548.unk_0 = 0x9000201;
    D_80180548.unk_18 = 0x387;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x60;
    D_80180548.unk_4 = 1;
    D_80180548.unk_5 = 1;
    D_80180548.unk_9 = 0x10;
    D_80180548.unk_8 = 0x10;
    D_80180548.unk_C = 0x7F;
    D_80180548.unk_10 = 5;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    D_80180548.unk_1C = &pos[0];
    D_80180548.unk_20 = &pos[1];
    func_8017C070( ctx, unit, target );
}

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
#ifdef NON_MATCHING
/*
================
func_8017CC70

Shows func_800A1BB0's kind 4, 0x49 for 0x46 frames at unit's place plus its offset and
D_800C962C
NON_MATCHING: group B (unused stack). The code is exact; retail's frame is 0x90, this one 0x70:
0x20 bytes of locals above entry that nothing reads (entry's VECTOR sits at sp+0x30 in both)
================
*/
void func_8017CC70( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vx += D_800C962C.vx;
    entry.unk_4.unk_C.vy += D_800C962C.vy;
    entry.unk_4.unk_C.vz += D_800C962C.vz;
    func_800A1BB0( ctx, 4, 0x49, entry.unk_4.unk_C, 0x46 );
}
#endif

/*
================
func_8017CD4C

Command callback: white colour matrix, light vectors D_801804D0 (0x1000, 0x1000, 0x2000), then
spawns effect 0x387
from unit's place (plus its offset and D_800C962C) to target's place plus its offset
================
*/
void func_8017CD4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( unit ) );
    pos[0].vx += D_800C962C.vx;
    pos[0].vy += D_800C962C.vy;
    pos[0].vz += D_800C962C.vz;
    pos[1] = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &pos[1], func_80071A94( target ) );
    func_8017C598( 0, 0, 0 );
    func_8017C610( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180548.unk_0 = 0x4B000041;
    D_80180548.unk_18 = 0x387;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x56;
    D_80180548.unk_4 = 0xE;
    D_80180548.unk_5 = 1;
    D_80180548.unk_9 = 5;
    D_80180548.unk_8 = 9;
    D_80180548.unk_C = 0;
    D_80180548.unk_10 = 3;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    D_80180548.unk_1C = &pos[0];
    D_80180548.unk_20 = &pos[1];
    func_8017C070( ctx, unit, target );
}

/*
================
func_8017CF30

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x2000), then spawns effect 0x387
from unit's place (plus its offset and D_800C962C) to target's place plus its offset, its unk_C
arg3 and unk_B arg3 * 5
================
*/
void func_8017CF30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    s32 arg3 )
{
    VECTOR pos[2];

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( unit ) );
    pos[0].vx += D_800C962C.vx;
    pos[0].vy += D_800C962C.vy;
    pos[0].vz += D_800C962C.vz;
    pos[1] = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &pos[1], func_80071A94( target ) );
    func_8017C610( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180548.unk_0 = 0x9000001;
    D_80180548.unk_18 = 0x387;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x60;
    D_80180548.unk_4 = 1;
    D_80180548.unk_5 = 1;
    D_80180548.unk_9 = 0x10;
    D_80180548.unk_8 = 0x10;
    D_80180548.unk_C = arg3;
    D_80180548.unk_10 = 4;
    D_80180548.unk_B = arg3 * 5;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    D_80180548.unk_1C = &pos[0];
    D_80180548.unk_20 = &pos[1];
    func_8017C070( ctx, unit, target );
}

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

/*
================
func_8017D674

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 4 or 1 (by mode) further on to the start point unk_1C.
================
*/
void func_8017D674( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 mode )
{
    s32 kx;
    s32 ky;
    s32 kz;
    s32 r;
    s32 m;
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
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->unk_4.unk_C.vx = entry->unk_4.unk_2C.vx = pos.vx + d * mode;
    entry->unk_4.unk_1C.vx = entry->unk_4.unk_2C.vx + d * kx;

    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy = pos.vy + d * mode;
    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy + d * ky;

    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->unk_4.unk_C.vz = entry->unk_4.unk_2C.vz = pos.vz + d * mode;
    entry->unk_4.unk_1C.vz = entry->unk_4.unk_2C.vz + d * kz;
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017D7F0);

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017DCDC);

/*
================
func_8017E1FC

Sets the entry's move to start at its place (with bit 0x40000 of the record's D_8012D3F0 word
unk_8, at the unit's place) and end moved by the record's D_8012D3F0 flags (unk_10), as cdef02's
func_8017E32C; with bit 0x200000 a y distance below 0 moves the start along and the end twice
as far, and one above 0 moves the end the other way. Returns 1
================
*/
s32 func_8017E1FC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry,
                   s32 i )
{
    s32 n = rec - D_800D2CDC;
    s32 flags = D_8012D3F0[n].unk_10;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    s32 nx;
    s32 ny;
    s32 nz;
    s32 d;

    if ( D_8012D3F0[n].unk_8 & 0x40000 ) {
        entry->unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    }
    entry->unk_4.unk_1C = entry->unk_4.unk_C;
    if ( flags & 0xF00 ) {
        if ( flags & 0x800 ) {
            d = -( ( ( flags >> 8 ) & 7 ) << 6 );
        } else {
            nx = ( flags >> 8 ) & 7;
            d = nx << 6;
            if ( flags & 0x4000 ) {
                d -= rand() % ( nx << 7 );
            }
        }
        entry->unk_4.unk_1C.vx += d << 8;
        if ( flags & 0x40000 ) {
            entry->unk_4.unk_C.vx = entry->unk_4.unk_1C.vx;
        }
    }
    if ( flags & 0xF0 ) {
        if ( flags & 0x80 ) {
            d = -( ( ( flags >> 4 ) & 7 ) << 6 );
        } else {
            ny = ( flags >> 4 ) & 7;
            d = ny << 6;
            if ( flags & 0x2000 ) {
                d -= rand() % ( ny << 7 );
            }
        }
        if ( flags & 0x200000 ) {
            if ( d < 0 ) {
                entry->unk_4.unk_C.vy += d << 8;
                entry->unk_4.unk_1C.vy = entry->unk_4.unk_C.vy + ( d << 8 );
            } else {
                entry->unk_4.unk_1C.vy -= d << 8;
            }
        } else {
            entry->unk_4.unk_1C.vy += d << 8;
            if ( flags & 0x20000 ) {
                entry->unk_4.unk_C.vy = entry->unk_4.unk_1C.vy;
            }
        }
    }
    if ( flags & 0xF ) {
        if ( flags & 0x8 ) {
            d = -( ( flags & 7 ) << 6 );
        } else {
            nz = flags & 7;
            d = nz << 6;
            if ( flags & 0x1000 ) {
                d -= rand() % ( nz << 7 );
            }
        }
        entry->unk_4.unk_1C.vz += d << 8;
        if ( flags & 0x10000 ) {
            entry->unk_4.unk_C.vz = entry->unk_4.unk_1C.vz;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017E4E0);
#ifdef NON_MATCHING
/*
================
func_8017E4E0

Effect handler. Step 1, after the record's delay: shows each entry's object, its frames left
its count plus its index, and the last entry moves the record on. Step 2: each entry counts
down; once under its count it shows its object (and runs func_8017E1FC) on the first frame,
moves (func_8017C6DC) and places it, and drops it when its frames or the object's unk_66 run
out. The record ends when no entry is left, and takes one from D_800D3034
NON_MATCHING: register wall, the one of cdef03 func_8017EDD8. Same instructions and CFG; retail
keeps rec in $s2 and i in $s3, this build swaps them. Tried: declaration order, where live is
cleared, rec->unk_8[i] in step 1, a move pointer in step 1.
================
*/
void func_8017E4E0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 0 );
                entry->unk_4.unk_4 = entry->unk_4.unk_0 + i;
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
            }
        }
    } else {
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( entry->unk_4.unk_4 != 0 ) {
                    entry->unk_4.unk_4--;
                }
                if ( entry->unk_4.unk_4 < entry->unk_4.unk_0 ) {
                    if ( entry->unk_4.unk_4 == entry->unk_4.unk_0 - 1 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                        func_8017E1FC( ctx, rec, entry, i );
                    }
                    func_8017C6DC( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( obj->unk_0 ) {
                        if ( entry->unk_4.unk_4 <= 0 || !obj->unk_66 ) {
                            entry->unk_0 &= ~0x1;
                            obj->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    live++;
                }
            }
        }
    }
    if ( !live ) {
        rec->unk_0 = 0;
        D_800D3034--;
    }
}
#endif

/*
================
func_8017E758

Entry step: at step 1 places the model (func_8017D2EC, half a turn), white, in a random one of
eight colour slots (flags 0x4, 0x8), and the last entry sets bit 0x80 of the record's flags
and moves the record on; at step 2 drops the entry and shows func_800A1BB0's kind 0, 0x50 at
its place, every fourth entry runs func_800A1C3C on target, the first colours target's
func_80071AAC object (D_801804A8, D_801804C8) and the last drops that colour. Returns 1 while
the entry lives
================
*/
s32 func_8017E758( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        func_8017D2EC( entry, model, 0, 0x800, 0 );
        model->unk_2 = rand() % 8;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0xC;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        func_800A1BB0( ctx, 0, 0x50, entry->unk_4.unk_2C, 0x7D00 );
        if ( !( i & 3 ) ) {
            func_800A1C3C( ctx, target, unit );
        }
        if ( i == 0 ) {
            func_800890F8( func_80071AAC( target ), D_801804A8, D_801804C8 );
        } else if ( i == rec->unk_4 - 1 ) {
            func_80089394( func_80071AAC( target ) );
        }
        break;
    }
    return live;
}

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

/*
================
func_8017EA28

Entry step: at step 1 the last entry sets bit 0x80 of the record's flags and moves the record
on; at step 2 drops the entry, plays sound 9, runs func_800A1C3C on target from unit and
func_800A2194's hit on target, and the last entry moves the record on. Returns 1 while the
entry lives (nothing for other steps)
================
*/
s32 func_8017EA28( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    s32 *flags = &D_8012D3F0[n].unk_8;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        func_800641E0( 9 );
        func_800A1C3C( ctx, target, unit );
        func_800A2194( ctx, target, 0x10, 1, 5, 0x50, 0x50 );
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    }
    return live;
}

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

/*
================
func_8017F4D8

Entry step: sways the entry about its end unk_C by unit's height (func_80071AF4) along its
frames left: at step 2 x by the cosine (the other way for entries after the first), y against
the cosine and z against the sine; at step 3 only y, by the sine times 10; at step 9 x by the
sine (the other way after the first), y against the sine and z against the cosine
================
*/
void func_8017F4D8( UnkEffect_800877E8 *rec, s32 i, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 r = func_80071AF4( D_8012D3F0[rec - D_800D2CDC].unk_0 );

    switch ( rec->unk_0 - 1 ) {
    case 1:
        if ( i == 0 ) {
            move->unk_2C.vx = move->unk_C.vx + rcos( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vy = move->unk_C.vy - rcos( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vz = move->unk_C.vz - rsin( move->unk_4 << 7 ) * r / 4096;
        } else {
            move->unk_2C.vx = move->unk_C.vx - rcos( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vy = move->unk_C.vy - rcos( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vz = move->unk_C.vz - rsin( move->unk_4 << 7 ) * r / 4096;
        }
        break;
    case 2:
        move->unk_2C.vx = move->unk_C.vx;
        move->unk_2C.vy = move->unk_C.vy + ( rsin( move->unk_4 << 7 ) * 10 / 4096 << 8 );
        move->unk_2C.vz = move->unk_C.vz;
        break;
    case 8:
        if ( i == 0 ) {
            move->unk_2C.vx = move->unk_C.vx + rsin( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vy = move->unk_C.vy - rsin( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vz = move->unk_C.vz - rcos( move->unk_4 << 7 ) * r / 4096;
        } else {
            move->unk_2C.vx = move->unk_C.vx - rsin( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vy = move->unk_C.vy - rsin( move->unk_4 << 7 ) * r / 4096;
            move->unk_2C.vz = move->unk_C.vz - rcos( move->unk_4 << 7 ) * r / 4096;
        }
        break;
    }
}

/*
================
func_8017F7A0

Entry step: at step 1 places the entry at unit's place plus its func_80071AA4 offset as a
0x20-frame move, and the last entry sets bit 0x80 of the record's flags and moves the record
on; at step 2 drops the entry. Then, at any step, moves the entry's start to where it is and
turns its model (func_8017D2EC, 0x800, 0x800, 0). Returns 1 while the entry lives (nothing for
other steps)
================
*/
s32 func_8017F7A0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 n = rec - D_800D2CDC;
    s32 *flags = &D_8012D3F0[n].unk_8;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        move->unk_0 = 0x20;
        move->unk_4 = 0x20;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &move->unk_C, func_80071AA4( unit ) );
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    move->unk_1C = move->unk_2C;
    func_8017D2EC( entry, model, 0x800, 0x800, 0 );
    return live;
}

/*
================
func_8017F940

Entry step: at step 2 sways the entry about its end unk_C on a circle of radius unit's height
(func_80071AF4): x by the sine of its frames left (the other way for entries after the first),
y by the sine two frames on, z by the cosine. Then, at any step, moves the entry's start to
where it is and turns its model (func_8017D2EC, 0x800, 0x800, 0)
================
*/
void func_8017F940( UnkEffect_800877E8 *rec, s32 i, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 r = func_80071AF4( D_8012D3F0[rec - D_800D2CDC].unk_0 );

    if ( rec->unk_0 - 1 == 1 ) {
        if ( i == 0 ) {
            move->unk_2C.vx = move->unk_C.vx + rsin( move->unk_4 << 8 ) * r / 4096;
            move->unk_2C.vy = move->unk_C.vy + rsin( ( move->unk_4 + 2 ) << 8 ) * r / 4096;
            move->unk_2C.vz = move->unk_C.vz + rcos( move->unk_4 << 8 ) * r / 4096;
        } else {
            move->unk_2C.vx = move->unk_C.vx - rsin( move->unk_4 << 8 ) * r / 4096;
            move->unk_2C.vy = move->unk_C.vy + rsin( ( move->unk_4 + 2 ) << 8 ) * r / 4096;
            move->unk_2C.vz = move->unk_C.vz + rcos( move->unk_4 << 8 ) * r / 4096;
        }
    }
    move->unk_1C = move->unk_2C;
    func_8017D2EC( entry, model, 0x800, 0x800, 0 );
}

INCLUDE_ASM("asm/cdef00/nonmatchings/70", func_8017FAF4);
