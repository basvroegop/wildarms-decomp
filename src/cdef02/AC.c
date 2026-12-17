// AC.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/AC.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C0AC

The spawner: starts D_80180B7C.unk_5 effect records of kind unk_18, each of unk_4 entries
(unk_6, unk_7) moving from unit's place to target's (plus their offsets and, with flags
0x10000000 / 0x20000000, unk_14 / unk_16 times their heights), or with flags 0x01000000 from
*unk_1C to *unk_20; flags 0x02000000 scatter the end, 0x40000000 stagger the frames left (unk_8
+ unk_9 * i + a random part); each record's timer is unk_B (times the entry count with flag
0x80000000), its D_8012D3F0 record gets unit, target, flags, unk_C and unk_10, and flags
0x04000000 / 0x08000000 set its models' turn (D_80180B34) and scale (D_80180B24), and 0x08000000
its objects' scale (x and y): cdef00's func_8017C0AC with the objects. Returns 0 if
a record could not be started, else 1
================
*/
s32 func_8017C0AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkEffect_800877E8      *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80180B7C.unk_4; i++ ) {
        entries[i].unk_0 = D_80180B7C.unk_6;
        entries[i].unk_1 = D_80180B7C.unk_7;
        if ( !( D_80180B7C.unk_0 & 0x1000000 ) ) {
            entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            if ( D_80180B7C.unk_0 & 0x10000000 ) {
                entries[i].unk_4.unk_C.vy += func_80071AF4( unit ) * D_80180B7C.unk_14;
            }
            if ( D_80180B7C.unk_0 & 0x20000000 ) {
                entries[i].unk_4.unk_1C.vy += func_80071AF4( target ) * D_80180B7C.unk_16;
            }
        } else {
            entries[i].unk_4.unk_C = *D_80180B7C.unk_1C;
            entries[i].unk_4.unk_1C = *D_80180B7C.unk_20;
            entries[i].unk_4.unk_2C = *D_80180B7C.unk_1C;
        }
        if ( D_80180B7C.unk_0 & 0x2000000 ) {
            entries[i].unk_4.unk_1C.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].unk_4.unk_1C.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80180B7C.unk_0 & 0x40000000 ) {
            entries[i].unk_4.unk_4 = D_80180B7C.unk_8 + D_80180B7C.unk_9 * i +
                                 rand() % ( D_80180B7C.unk_9 >> 2 );
        } else {
            entries[i].unk_4.unk_4 = D_80180B7C.unk_9;
        }
        entries[i].unk_4.unk_0 = D_80180B7C.unk_8;
        entries[i].unk_4.unk_8 = D_80180B7C.unk_A;
    }
    for ( j = 0; j < D_80180B7C.unk_5; j++ ) {
        id = func_800A1C6C( ctx, D_80180B7C.unk_18, D_80180B7C.unk_4, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            if ( D_80180B7C.unk_0 & 0x80000000 ) {
                effect->unk_6 = D_80180B7C.unk_B * i;
            } else {
                effect->unk_6 = D_80180B7C.unk_B;
            }
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            D_8012D3F0[id].unk_8 = D_80180B7C.unk_0;
            D_8012D3F0[id].unk_C = D_80180B7C.unk_C;
            D_8012D3F0[id].unk_10 = D_80180B7C.unk_10;
            entry = effect->unk_8;
            if ( D_80180B7C.unk_0 & 0xC000000 ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->unk_4; j++, entry++ ) {
                    if ( func_800A1778( entry, &model, &obj ) ) {
                        if ( D_80180B7C.unk_0 & 0x4000000 ) {
                            model->unk_4.unk_4.vx = D_80180B34.vx;
                            model->unk_4.unk_4.vy = D_80180B34.vy;
                            model->unk_4.unk_4.vz = D_80180B34.vz;
                        }
                        if ( D_80180B7C.unk_0 & 0x8000000 ) {
                            model->unk_4.unk_1C.vx = D_80180B24.vx;
                            model->unk_4.unk_1C.vy = D_80180B24.vy;
                            model->unk_4.unk_1C.vz = D_80180B24.vz;
                        }
                    } else if ( D_80180B7C.unk_0 & 0x8000000 ) {
                        obj->unk_50.unk_20.vx = D_80180B24.vx;
                        obj->unk_50.unk_20.vy = D_80180B24.vy;
                    }
                }
            }
        } else {
            return 0;
        }
    }
    return 1;
}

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

/*
================
func_8017CA10

Spawns effect 0x3E8 on unit
================
*/
void func_8017CA10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 flags )
{
    D_80180B7C.unk_0 = flags | 1;
    D_80180B7C.unk_18 = 0x3E8;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x50;
    D_80180B7C.unk_C = arg2;
    D_80180B7C.unk_4 = 0x10;
    D_80180B7C.unk_5 = 0x10;
    D_80180B7C.unk_9 = 0;
    D_80180B7C.unk_8 = 0;
    D_80180B7C.unk_10 = 0;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, unit, unit );
}

/*
================
func_8017CAAC

Spawns effect 0x3E9 on who: a unit, or with flags 0x01000000 two VECTORs (from, to); cdef00's
func_8017C8AC is the same shape
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017CAAC( UnkCtx_80071C48 *ctx, void *who, s32 arg2, s32 arg3, s32 flags )
{
    UnkUnit_80071C48 *target;
    VECTOR           *pos;

    if ( flags & 0x1000000 ) {
        pos = who;
        who = NULL;
        D_80180B7C.unk_1C = &pos[0];
        D_80180B7C.unk_20 = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180B7C.unk_0 = flags;
    D_80180B7C.unk_18 = 0x3E9;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x5F;
    D_80180B7C.unk_4 = 1;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_C = arg2;
    D_80180B7C.unk_9 = 0x20;
    D_80180B7C.unk_8 = 0x20;
    D_80180B7C.unk_10 = arg3;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, target, target );
}

/*
================
func_8017CB80

Spawns effect 0x3EA from pos[0] to pos[1]
================
*/
void func_8017CB80( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags )
{
    D_80180B7C.unk_18 = 0x3EA;
    D_80180B7C.unk_6 = 4;
    D_80180B7C.unk_7 = kind;
    D_80180B7C.unk_4 = arg3;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_1C = pos;
    D_80180B7C.unk_20 = pos + 1;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    D_80180B7C.unk_0 = flags | 0x1000001;
    D_80180B7C.unk_9 = arg4;
    D_80180B7C.unk_8 = arg4;
    D_80180B7C.unk_10 = arg5;
    func_8017C0AC( ctx, NULL, NULL );
}

/*
================
func_8017CC44

Command callback: sound 0x1F, effect 0x3EE on target (one entry of kind 0x61 at its place plus
its offset; the record keeps target), func_8002DC34 (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA),
D_80180B20 set to (0x20, 0x20, 0x20), the context's colours moved (func_80088728,
func_80088870), and the view turned to that place (func_80079FDC, func_80079FA8)
================
*/
void func_8017CC44( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    func_800641E0( 0x1F );
    entry.unk_0 = 2;
    entry.unk_1 = 0x61;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x3EE, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
    func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
    func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
    func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
    func_80079FDC( ctx );
    func_80079FA8( ctx, entry.unk_4.unk_C );
}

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

/*
================
func_8017CE6C

Command callback: light vectors D_80180B24 (0x2000, 0x2000, 0x2000), then spawns effect 0x3EB
from unit's place to the place of its command's target
================
*/
s32 func_8017CE6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR from;
    VECTOR to;

    from = func_80071A8C( unit )->unk_2C;
    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &to );
    func_8017C680( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80180B7C.unk_0 = 0x9020003;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x62;
    D_80180B7C.unk_4 = 3;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 8;
    D_80180B7C.unk_8 = 8;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_10 = 2;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    D_80180B7C.unk_1C = &from;
    D_80180B7C.unk_20 = &to;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017CFC8

Command callback: light 0 at (0x1000, 0, 0), then effects 0x3E9 and 0x3E8 on unit
================
*/
s32 func_8017CFC8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, unit, 0, 0, 0x44006 );
    func_8017CA10( ctx, unit, 5, 8 );
    return 0;
}

/*
================
func_8017D040

Command callback: light 0 at (0x1000, 0, 0), effects 0x3E9 and 0x3E8 on target
================
*/
s32 func_8017D040( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, target, 0, 0, 4 );
    func_800A2194( ctx, target, 0x10, 1, 5, 0x50, 0x51 );
    func_8017CA10( ctx, target, 5, 0 );
    func_800A1C3C( ctx, target, unit );
    return 0;
}

/*
================
func_8017D104

Command callback: light vectors D_80180B24 (0x2000, 0x2000, 0x2000), spawns effect 0x3EB from
unit to target, func_800A1C3C, sound 0x1F
================
*/
void func_8017D104( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C680( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80180B7C.unk_0 = 0xC000001;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x63;
    D_80180B7C.unk_4 = 5;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 0x20;
    D_80180B7C.unk_8 = 0x20;
    D_80180B7C.unk_C = 0x14;
    D_80180B7C.unk_10 = 4;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, unit, target );
    func_800A1C3C( ctx, target, unit );
    func_800641E0( 0x1F );
}

/*
================
func_8017D214

Command callback: spawns effect 0x3EB from the spawn record
================
*/
s32 func_8017D214( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    D_80180B7C.unk_0 = 0xC003;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x5A;
    D_80180B7C.unk_4 = 1;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 0x20;
    D_80180B7C.unk_8 = 0x20;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_10 = 5;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    D_80180B7C.unk_1C = NULL;
    D_80180B7C.unk_20 = NULL;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017D2C8

Command callback: effect 0x3EC from unit to target (8 entries of kind 0x4F at target's place on
the ground, 4 frames left; the effect's timer 2), then effect 0x3E8 on target
================
*/
s32 func_8017D2C8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 4;
    }
    id = func_800A1C6C( ctx, 0x3EC, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 2;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    func_8017CA10( ctx, target, 7, 0x30 );
    return 0;
}

/*
================
func_8017D408

Command callback: light 0 at (0x1000, 0, 0), effect 0x3E9 on target, then effect 0x3ED on it: 8
entries of kind 0x4F at its place plus its offset, on the ground, 0x100 frames left; the
effect's timer 3
================
*/
s32 func_8017D408( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, target, 0, 0, 0x4006 );
    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 0x100;
    }
    id = func_800A1C6C( ctx, 0x3ED, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 3;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

void func_8017D54C(void) {
}

/*
================
func_8017D554

Spawns effect 0x3EB from the spawn record
================
*/
s32 func_8017D554( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    D_80180B7C.unk_0 = 0x400C003;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x45;
    D_80180B7C.unk_4 = 2;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 0x10;
    D_80180B7C.unk_8 = 0x10;
    D_80180B7C.unk_10 = 7;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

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

/*
================
func_8017D674

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 6 or 1 (by mode) further on to the start point unk_1C.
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
        kx = ky = kz = 6;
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

/*
================
func_8017D7F0

Effect handler. Step 1, after the record's delay: the record moves on, and each entry with an
object turns on its model (func_80078A7C, flags 0x1, 0x4, 0x20, the colour of the record's
D_8012D3F0 word unk_C, scale 0x600), scatters its move around its place (func_8017D674, mode
bit 0x20 of the D_8012D3F0 flags unk_8) and, with flag 0x10, makes the start its end and the
end its start, each height the lower or (flag 0x8) the higher of the two, or with flag 0x8 alone
swaps start and end; then 20 frames for the move and the record's timer. Step 2: each entry
steps and places its move and turns its model; once the timer is out the models are dropped.
The record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017D7F0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  pos;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            break;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        // R36: copied and never read, as retail (a dead store to the stack)
        pos = rec->unk_8[0].unk_4.unk_2C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x4;
                model->unk_1 |= 0x20;
                model->unk_2 = D_8012D3F0[rec - D_800D2CDC].unk_C;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x600;
                func_8017D674( entry, entry->unk_4.unk_2C,
                               ( D_8012D3F0[rec - D_800D2CDC].unk_8 & 0x20 ) != 0 );
                if ( D_8012D3F0[rec - D_800D2CDC].unk_8 & 0x10 ) {
                    entry->unk_4.unk_2C = entry->unk_4.unk_C;
                    entry->unk_4.unk_C = entry->unk_4.unk_1C;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_8 & 0x8 ) {
                        entry->unk_4.unk_C.vy = MIN( entry->unk_4.unk_2C.vy, entry->unk_4.unk_1C.vy );
                        entry->unk_4.unk_1C.vy = MAX( entry->unk_4.unk_2C.vy, entry->unk_4.unk_1C.vy );
                    } else {
                        entry->unk_4.unk_C.vy = MAX( entry->unk_4.unk_2C.vy, entry->unk_4.unk_1C.vy );
                        entry->unk_4.unk_1C.vy = MIN( entry->unk_4.unk_2C.vy, entry->unk_4.unk_1C.vy );
                    }
                } else if ( D_8012D3F0[rec - D_800D2CDC].unk_8 & 0x8 ) {
                    entry->unk_4.unk_2C = entry->unk_4.unk_C;
                    entry->unk_4.unk_C = entry->unk_4.unk_1C;
                    entry->unk_4.unk_1C = entry->unk_4.unk_2C;
                }
                entry->unk_4.unk_0 = 20;
                entry->unk_4.unk_4 = 20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                rec->unk_6 = 20;
            }
        }
        break;
    case 2:
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_4.vz += 0x100;
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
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
        break;
    }
}

/*
================
func_8017DCDC

Effect handler, cdef01's func_8017DBC8 with the light steered by flags. Step 1, after the
record's delay: with flag 0x4 colours the unit's object (func_800890F8, D_80180AFC, D_80180B1C);
each entry with an object shows its model (func_80078A7C, flag 0x1 sets its bit 0x1) and the
last moves the record on; with flag 0x2 the first entry steers the light D_80180B20 (flag
0x20000 grey 0x20, else each of r, g, b up by 8 below 0x80 with flags 0x4000, 0x8000, 0x10000,
or down by 8 to 0), sets the colour matrix and looks at its place. Step 2: each entry places its
model and steers the light the same way (not with 0x20000); once D_800D3034 is down to 1 the
models are dropped, the record ends and (without flag 0x40000) the colours go back
================
*/
void func_8017DCDC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 16 bytes below model (make eucheck: source): a VECTOR, as in
    // cdef01's func_8017DBC8. R36: declared, unused
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     live;
    s32                     n = rec - D_800D2CDC;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    s32                     flags = D_8012D3F0[n].unk_8;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;

    move = NULL;
    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            break;
        }
        entry = rec->unk_8;
        if ( flags & 0x4 ) {
            func_800890F8( func_80071AAC( unit ), D_80180AFC, D_80180B1C );
        }
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                move = &entry->unk_4;
                if ( flags & 0x1 ) {
                    model->unk_1 |= 0x1;
                }
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
                if ( ( flags & 0x2 ) && i == 0 ) {
                    if ( !( flags & 0x20000 ) ) {
                        if ( flags & 0x4000 ) {
                            if ( D_80180B20.r < 0x80 ) {
                                D_80180B20.r += 8;
                            }
                        } else {
                            if ( D_80180B20.r ) {
                                D_80180B20.r -= 8;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80180B20.g < 0x80 ) {
                                D_80180B20.g += 8;
                            }
                        } else {
                            if ( D_80180B20.g ) {
                                D_80180B20.g -= 8;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80180B20.b < 0x80 ) {
                                D_80180B20.b += 8;
                            }
                        } else {
                            if ( D_80180B20.b ) {
                                D_80180B20.b -= 8;
                            }
                        }
                    } else {
                        D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
                    }
                    func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                    func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                    func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                    func_80079FDC( ctx );
                    func_80079FA8( ctx, move->unk_2C );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    case 2:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006CF9C( move, &model->unk_4 );
                if ( D_800D3034 == 1 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
                if ( ( flags & 0x2 ) && i == 0 ) {
                    if ( !( flags & 0x20000 ) ) {
                        if ( flags & 0x4000 ) {
                            if ( D_80180B20.r < 0x80 ) {
                                D_80180B20.r += 8;
                            }
                        } else {
                            if ( D_80180B20.r ) {
                                D_80180B20.r -= 8;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80180B20.g < 0x80 ) {
                                D_80180B20.g += 8;
                            }
                        } else {
                            if ( D_80180B20.g ) {
                                D_80180B20.g -= 8;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80180B20.b < 0x80 ) {
                                D_80180B20.b += 8;
                            }
                        } else {
                            if ( D_80180B20.b ) {
                                D_80180B20.b -= 8;
                            }
                        }
                    }
                    func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                    func_80079FA8( ctx, move->unk_2C );
                }
            }
        }
        if ( D_800D3034 == 1 ) {
            D_800D3034--;
            rec->unk_0 = 0;
            if ( !( flags & 0x40000 ) ) {
                if ( ( flags & 0x2 ) && move != NULL ) {
                    func_800889E8( ctx, 0x20, 6 );
                    func_80079FE4( ctx, 0x20 );
                    func_800887AC( ctx, 0x20 );
                }
            }
            if ( flags & 0x4 ) {
                func_80089394( func_80071AAC( unit ) );
            }
        }
        break;
    }
}

/*
================
func_8017E32C

Sets the entry's move to start at its place and end moved by the record's D_8012D3F0 flags
(unk_10), per axis x, y, z in bits 8-11, 4-7 and 0-3: a distance in units of 0x40, negative
with the top bit; bits 0x4000, 0x2000, 0x1000 take a random part of up to twice that off, and
bits 0x40000, 0x20000, 0x10000 move the start along. Its frames left are its frames plus i, and
the last entry moves the record on. Returns 1
================
*/
s32 func_8017E32C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry,
                   s32 i )
{
    s32 flags = D_8012D3F0[rec - D_800D2CDC].unk_10;
    s32 nx;
    s32 ny;
    s32 nz;
    s32 d;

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
        entry->unk_4.unk_1C.vy += d << 8;
        if ( flags & 0x20000 ) {
            entry->unk_4.unk_C.vy = entry->unk_4.unk_1C.vy;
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
    entry->unk_4.unk_4 = entry->unk_4.unk_0 + i;
    if ( i == rec->unk_4 - 1 ) {
        rec->unk_0++;
    }
    return 1;
}

/*
================
func_8017E5C8

Effect handler: waits out the record's timer, then shows the obj of each entry in use (0) and
sets its move (func_8017E32C). After that it counts each entry's frames down: once they are
below the move's frames it steps the move (func_8017C910), showing the obj (1) on the first of
them, until the frames or the obj run out. Every twelfth frame, sound 0x1B while an obj of
kind 0x50, 0x51, 0x5E or 0x66 is shown; the record ends when no entry is left, and takes one
from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017E5C8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     loud;

    loud = 0;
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
                live += func_8017E32C( ctx, rec, entry, i );
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    } else {
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_4 != 0 ) {
                    move->unk_4--;
                }
                if ( move->unk_4 < move->unk_0 ) {
                    if ( move->unk_4 == move->unk_0 - 1 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                    }
                    func_8017C910( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( obj->unk_0 ) {
                        if ( obj->unk_50.unk_18 == 0x50 || obj->unk_50.unk_18 == 0x51
                          || obj->unk_50.unk_18 == 0x66 || obj->unk_50.unk_18 == 0x5E ) {
                            loud++;
                        }
                        if ( move->unk_4 <= 0 || !obj->unk_50.unk_16 ) {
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
        if ( live ) {
            D_80180B5C++;
            if ( loud && D_80180B5C % 12 == 0 ) {
                func_800641E0( 0x1B );
            }
        } else {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

/*
================
func_8017E8B8

Entry step: at step 1 makes the entry an 8-frame move starting i * 8 + 8 frames on, raised by
i * 0x3200, scaled by 0x200, and the last entry moves the record on; at step 2 drops the
entry. Then places the model, turned 0x800. Returns 1 while the entry lives (nothing for other
steps)
================
*/
s32 func_8017E8B8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        move->unk_0 = 8;
        move->unk_4 = i * 8 + 8;
        move->unk_C.vy += -i * 0x3200;
        move->unk_1C.vy += -i * 0x3200;
        func_8006D090( move, 0x200 );
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    func_8017C74C( entry, model, 0, 0x800, 0 );
    return live;
}

/*
================
func_8017E9D0

Entry step: at step 1 makes the entry a 16-frame move (i + 16 left) from unit's place (plus its
func_80071AA4 offset) to target's place (plus its offset) at target's height; the first entry's
model gets bit 0x10, and the last entry sets bit 0x80 of the record's flags and moves the record
on. Steps 2-4 chain 16-frame moves from where the last one ended: to target's place, shifted by
its func_80071AE8 width (step 2; after the last entry the light vectors (func_8017C680) and
func_8017CB80 kind 0x14 at the move's start), then to unit's place shifted by twice unit's
width in z (step 3), then to unit's func_80071AA4 point (step 4); the last entry moves the
record on. Step 5 drops the entry. Then places the model, turned 0x800. Returns 1 while the
entry lives (nothing for other steps)
================
*/
s32 func_8017E9D0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 n = rec - D_800D2CDC;
    s32 *flags = &D_8012D3F0[n].unk_8;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        move->unk_0 = 16;
        move->unk_4 = i + 16;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        move->unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &move->unk_C, func_80071AA4( unit ) );
        func_8006CEF4( &move->unk_1C, func_80071A94( target ) );
        move->unk_1C.vy -= func_80071AF4( target );
        if ( i == 0 ) {
            model->unk_1 |= 0x10;
        }
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 1;
        move->unk_0 = 16;
        move->unk_4 = 16;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( target )->unk_2C;
        move->unk_1C.vx += func_80071AE8( target );
        move->unk_1C.vz -= func_80071AE8( target );
        if ( i == rec->unk_4 - 1 ) {
            func_8017C680( 0x800, 0x800, 0, 0, 0, 0 );
            func_8017CB80( ctx, &move->unk_C, 0x14, 1, 0xC, 0x90, 0x08000000 );
            rec->unk_0++;
        }
        break;
    case 3:
        live = 1;
        move->unk_0 = 16;
        move->unk_4 = 16;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( unit )->unk_2C;
        move->unk_1C.vz += func_80071AE8( unit ) * 2;
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    case 4:
        live = 1;
        move->unk_0 = 16;
        move->unk_4 = 16;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &move->unk_1C, func_80071AA4( unit ) );
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    case 5:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    func_8017C74C( entry, model, 0, 0, 0x800 );
    return live;
}

/*
================
func_8017EDCC

Entry step: at steps 2 and 3 moves the entry and lifts it along a sine of its frames left by
the target's height; at step 4 by the unit's height, on a sine of twice the rate; at step 5 by
the unit's height. Each entry's model darkens by 32 per entry from 0xF0
================
*/
void func_8017EDCC( UnkEffect_800877E8 *rec, s32 i, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 rise = func_80071AF4( D_8012D3F0[n].unk_0 );
    s32 fall = func_80071AF4( target );

    switch ( rec->unk_0 - 1 ) {
    case 1:
    case 2:
        func_8017C910( move );
        move->unk_2C.vy -= rsin( move->unk_4 << 7 ) * fall / 4096;
        break;
    case 3:
        func_8017C910( move );
        move->unk_2C.vy -= rsin( ( move->unk_4 << 8 ) % 0x800 ) * rise / 4096;
        break;
    case 4:
        func_8017C910( move );
        move->unk_2C.vy -= rsin( move->unk_4 << 7 ) * rise / 4096;
        break;
    }
    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = -0x10 - i * 32;
    model->unk_1 |= 0x8;
}

/*
================
func_8017EF64

Entry step: at step 1 places the entry at target's place on the ground, still, for 16 frames
that start 8 frames per entry later (16 + i * 8 left), and the last entry sets bit 0x80 of the
record's flags and moves the record on; at step 2 drops the entry, runs func_8017CB80 (kinds
0x66 and 0x5E) at that place plus target's offset, and after the last entry light 0 red
(func_8017C608) and func_8017CAAC on target. Returns 1 while the entry lives (nothing for
other steps)
================
*/
s32 func_8017EF64( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        entry->unk_4.unk_0 = 0x10;
        entry->unk_4.unk_4 = i * 8 + 0x10;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        entry->unk_4.unk_C.vy = 0;
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        entry->unk_4.unk_2C = entry->unk_4.unk_C;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071A94( target ) );
        func_8017CB80( ctx, &entry->unk_4.unk_C, 0x66, 0x10, 0x20, 0x7717, 0 );
        func_8017CB80( ctx, &entry->unk_4.unk_C, 0x5E, 0x10, 0x20, 0x7717, 0 );
        if ( i == rec->unk_4 - 1 ) {
            func_8017C608( 0x1000, 0, 0 );
            func_8017CAAC( ctx, target, 0, 0, 0x4006 );
        }
        break;
    }
    return live;
}

/*
================
func_8017F198

The two func_80071AF4 calls are kept for nothing: their results are never used
================
*/
void func_8017F198( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;

    func_80071AF4( unit );
    func_80071AF4( target );
    if ( rec->unk_0 - 1 == 1 ) {
        model->unk_4.unk_1C.vy = 0x1000;
        model->unk_4.unk_1C.vx += 0x500;
        model->unk_4.unk_1C.vz += 0x500;
    }
    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4 * 15;
    model->unk_1 |= 8;
}

/*
================
func_8017F280

Entry step: at step 1 places the entry at its target's place plus its offset, standing, as a
12-frame move that starts 12 frames per entry later, white, with model kinds[k] (k the
record's D_8012D3F0 word unk_C), and the last entry sets bit 0x80 of the record's flags and
moves the record on; at step 2 drops the entry. Returns 1 while the entry lives (nothing for
other steps)
================
*/
s32 func_8017F280( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 kinds[8] = { 0, 6, 5, 4, 7, 2, 3, 1 };
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 k = D_8012D3F0[n].unk_C;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        entry->unk_4.unk_0 = 0xC;
        entry->unk_4.unk_4 = i * 0xC + 0xC;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071A94( target ) );
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        model->unk_2 = kinds[k];
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0x2C;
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
    return live;
}

/*
================
func_8017F4A0

Entry step: at step 1 places the entry at the unit's place plus its offset (func_80071AA4),
moving 0x64 up over 24 frames, turned half a turn and black, and the last entry sets bit 0x80
of the record's flags and moves the record on; at step 2 the entry moves back down over 48
frames, and the last one shows func_800A1BB0's kind 4, 0x49 at its place, runs
func_8017D2C8 and moves the record on; at step 3 drops the entry. Returns 1 while the entry
lives (nothing for other steps, and for step 2)
================
*/
s32 func_8017F4A0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;      // BUG: not set at step 2; retail returns whatever $fp holds

    switch ( rec->unk_0 ) {
    case 1:
        entry->unk_4.unk_0 = 0x18;
        entry->unk_4.unk_4 = 0x18;
        entry->unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071AA4( unit ) );
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        entry->unk_4.unk_1C.vy -= 0x6400;
        func_8017C74C( entry, model, 0x800, 0, 0 );
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
        model->unk_1 |= 0x8;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        entry->unk_4.unk_0 = 0x30;
        entry->unk_4.unk_4 = 0x30;
        entry->unk_4.unk_C = entry->unk_4.unk_1C;
        if ( i == rec->unk_4 - 1 ) {
            func_800A1BB0( ctx, 4, 0x49, entry->unk_4.unk_2C, 0x2D );
            func_8017D2C8( ctx, unit, target );
            rec->unk_0++;
        }
        break;
    case 3:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

/*
================
func_8017F718
================
*/
void func_8017F718( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    switch ( rec->unk_0 - 1 ) {
    case 1:
        model->unk_4.unk_4.vz += 0x100;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80 - move->unk_4 * 5;
        model->unk_1 |= 8;
        func_8017C910( move );
        break;
    case 2:
        model->unk_4.unk_4.vx += 0x80;
        model->unk_4.unk_4.vy = rsin( model->unk_4.unk_4.vx ) / 8;
        break;
    }
}

/*
================
func_8017F7E0

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0, 2, 4, 5, 7; step 2 with flag 0x80: modes 4, 5, 7), func_8017C910 as the plain
step, the light D_80180B20, no flag 0x1000, flag 0x400 showing the record's unk_C, and flag 0x2
alone returning the colours
================
*/
void func_8017F7E0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_80180BA0++;
    flags = D_8012D3F0[rec - D_800D2CDC].unk_8;
    mode = D_8012D3F0[rec - D_800D2CDC].unk_10;
    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 ) {
            rec->unk_6--;
            return;
        }
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) || !func_800A1778( entry, &model, &obj ) ) {
                continue;
            }
            func_80078A7C( entry->unk_2, entry->unk_1 );
            move = &entry->unk_4;
            switch ( mode ) {
            case 0:
                func_8017C74C( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
                break;
            case 2:
                live += func_8017E8B8( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017E9D0( ctx, rec, i, entry, model );
                break;
            case 5:
                live += func_8017F4A0( ctx, rec, i, entry, model );
                break;
            case 7:
                live += func_8017EF64( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180B20.r < 0x80 ) {
                            D_80180B20.r += 8;
                        }
                    } else {
                        if ( D_80180B20.r ) {
                            D_80180B20.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180B20.g < 0x80 ) {
                            D_80180B20.g += 8;
                        }
                    } else {
                        if ( D_80180B20.g ) {
                            D_80180B20.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180B20.b < 0x80 ) {
                            D_80180B20.b += 8;
                        }
                    } else {
                        if ( D_80180B20.b ) {
                            D_80180B20.b -= 8;
                        }
                    }
                } else {
                    D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
                }
                func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                func_80079FDC( ctx );
                func_80079FA8( ctx, move->unk_2C );
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        } else if ( flags & 0x800 ) {
            func_80079158( 0 );
        }
    } else {
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) || !func_800A1778( entry, &model, &obj ) ) {
                continue;
            }
            move = &entry->unk_4;
            if ( move->unk_4 ) {
                move->unk_4--;
            }
            if ( move->unk_4 >= move->unk_0 ) {
                live++;
                continue;
            }
            if ( flags & 0x1 ) {
                model->unk_1 |= 0x1;
            }
            if ( flags & 0x80 ) {
                switch ( mode ) {
                case 0:
                    break;
                case 4:
                    func_8017EDCC( rec, i, entry, model );
                    break;
                case 5:
                    func_8017F718( rec, i, entry, model );
                    break;
                case 7:
                    func_8017F198( rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            } else {
                func_8017C910( move );
            }
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            if ( flags & 0x200 ) {
                func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C, 0x7D00 );
            }
            if ( ( flags & 0x400 ) && move->unk_4 == 3 ) {
                func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C, 0x7D00 );
            }
            if ( move->unk_4 > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case 0:
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    break;
                case 2:
                    live += func_8017E8B8( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017E9D0( ctx, rec, i, entry, model );
                    break;
                case 5:
                    live += func_8017F4A0( ctx, rec, i, entry, model );
                    break;
                case 7:
                    live += func_8017EF64( ctx, rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180B20.r < 0x80 ) {
                            D_80180B20.r += 8;
                        }
                    } else {
                        if ( D_80180B20.r ) {
                            D_80180B20.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180B20.g < 0x80 ) {
                            D_80180B20.g += 8;
                        }
                    } else {
                        if ( D_80180B20.g ) {
                            D_80180B20.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180B20.b < 0x80 ) {
                            D_80180B20.b += 8;
                        }
                    } else {
                        if ( D_80180B20.b ) {
                            D_80180B20.b -= 8;
                        }
                    }
                }
                func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                func_80079FA8( ctx, move->unk_2C );
            }
        }
        if ( !live ) {
            if ( flags & 0x800 ) {
                func_80079158( 2 );
            }
            if ( flags & 0x2 ) {
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
                func_800887AC( ctx, 0x20 );
            }
            rec->unk_0 = 0;
            D_800D3034--;
        } else if ( flags & 0x800 ) {
            func_80079158( 1 );
        }
    }
}


/*
================
func_801800EC

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4) on a circle around its place, angle i * 0x1000 / n
(unk_4.unk_1C.vy) at radius 0x37 (unk_1C.vz), facing out, at scale (0x2000, 0), colour slot the
record's unk_6 and grey unk_4.unk_4. Steps 2 and 3: each entry turns by -0x80 on its circle and
its model grows by 0x80 in height; its lit colours move by unk_4.unk_4. In step 2 a red of 0x80
turns the fade around; in step 3 a model whose red is 0 goes. When nothing is left step 2 moves
on to step 3, and step 3 ends the record and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_801800EC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vx = 0;
                entry->unk_4.unk_1C.vz = 0x37;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vx = 0x2000;
                model->unk_2 = rec->unk_6;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4;
                model->unk_1 |= 0x1 | 0x4;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                entry->unk_4.unk_1C.vy -= 0x80;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy += 0x80;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += entry->unk_4.unk_4;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] += entry->unk_4.unk_4;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] += entry->unk_4.unk_4;
                }
                model->unk_1 |= 0x8;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_6C[0] == 0x80 ) {
                        entry->unk_4.unk_4 = -entry->unk_4.unk_4;
                    } else {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( model->unk_6C[0] == 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

/*
================
func_80180484

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4) on a circle around its place, angle i * 0x1000 / n
(unk_4.unk_1C.vy) at radius 0 (unk_1C.vz), facing out, flat (scale x and y 0), colour slot the
record's unk_6; the record target's model plays (func_8006DCEC, 1). Steps 2 and 3: each entry
turns by 0xAA on its circle while the radius grows by 4, its model rises with the radius
(<< 7) and widens by unk_4.unk_4; in step 2 a width of 0x2000 turns the widening around, in
step 3 a model whose width is gone goes. When nothing is left step 2 moves on to step 3, and
step 3 stops the target's model (func_8006DCEC, 0), ends the record and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_80180484( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vx = 0;
                entry->unk_4.unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vx = 0;
                model->unk_2 = rec->unk_6;
                model->unk_1 |= 0x1 | 0x4;
            }
        }
        func_8006DCEC( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), 1 );
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                entry->unk_4.unk_1C.vy += 0xAA;
                entry->unk_4.unk_1C.vz += 4;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = entry->unk_4.unk_1C.vz << 7;
                model->unk_4.unk_1C.vx += entry->unk_4.unk_4;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_4.unk_1C.vx >= 0x2000 ) {
                        entry->unk_4.unk_4 = -entry->unk_4.unk_4;
                    } else {
                        live++;
                    }
                } else if ( model->unk_4.unk_1C.vx <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                func_8006DCEC( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), 0 );
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

/*
================
func_8018082C

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x20), placed, white, for 64
frames, and runs func_8006DCA0 on the record target's func_80071C04 id. Step 2: each model,
coloured (0x8), spins by 0x10 a frame and fades by two a frame until its frames run out, then
is dropped; the record ends when no entry is left, and takes one from D_800D3034 (as cdgd20's
func_8017CBDC)
================
*/
void func_8018082C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_6C[0] = 0x80;
                model->unk_6C[1] = 0x80;
                model->unk_6C[2] = 0x80;
                entry->unk_4.unk_4 = 0x40;
                func_8006DCA0( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), -1, 1 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vz += 0x10;
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    model->unk_1 |= 0x8;
                    model->unk_6C[0] -= 2;
                    model->unk_6C[1] -= 2;
                    model->unk_6C[2] -= 2;
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}
