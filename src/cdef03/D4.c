// D4.c -- BIN\CDEF.BIN entry 3, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef03/D4.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C0D4

The spawner: starts D_80182458.unk_5 effect records of kind unk_18, each of unk_4 entries
(unk_6, unk_7) moving from unit's place to target's (plus their offsets and, with flags
0x10000000 / 0x20000000, unk_14 / unk_16 times their heights), or with flags 0x01000000 from
*unk_1C to *unk_20; flags 0x02000000 scatter the end, 0x40000000 stagger the frames left (unk_8
+ unk_9 * i + a random part); each record's timer is unk_B (times the entry count with flag
0x80000000), its D_8012D3F0 record gets unit, target, flags, unk_C and unk_10, and flags
0x04000000 / 0x08000000 set its models' turn (D_80182384) and scale (D_80182374), and 0x08000000
its objects' scale (x and y): cdef00's func_8017C0D4 with the objects. Returns 0 if
a record could not be started, else 1
================
*/
s32 func_8017C0D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkEffect_800877E8      *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80182458.unk_4; i++ ) {
        entries[i].unk_0 = D_80182458.unk_6;
        entries[i].unk_1 = D_80182458.unk_7;
        if ( !( D_80182458.unk_0 & 0x1000000 ) ) {
            entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            if ( D_80182458.unk_0 & 0x10000000 ) {
                entries[i].unk_4.unk_C.vy += func_80071AF4( unit ) * D_80182458.unk_14;
            }
            if ( D_80182458.unk_0 & 0x20000000 ) {
                entries[i].unk_4.unk_1C.vy += func_80071AF4( target ) * D_80182458.unk_16;
            }
        } else {
            entries[i].unk_4.unk_C = *D_80182458.unk_1C;
            entries[i].unk_4.unk_1C = *D_80182458.unk_20;
            entries[i].unk_4.unk_2C = *D_80182458.unk_1C;
        }
        if ( D_80182458.unk_0 & 0x2000000 ) {
            entries[i].unk_4.unk_1C.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].unk_4.unk_1C.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80182458.unk_0 & 0x40000000 ) {
            entries[i].unk_4.unk_4 = D_80182458.unk_8 + D_80182458.unk_9 * i +
                                 rand() % ( D_80182458.unk_9 >> 2 );
        } else {
            entries[i].unk_4.unk_4 = D_80182458.unk_9;
        }
        entries[i].unk_4.unk_0 = D_80182458.unk_8;
        entries[i].unk_4.unk_8 = D_80182458.unk_A;
    }
    for ( j = 0; j < D_80182458.unk_5; j++ ) {
        id = func_800A1C6C( ctx, D_80182458.unk_18, D_80182458.unk_4, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            if ( D_80182458.unk_0 & 0x80000000 ) {
                effect->unk_6 = D_80182458.unk_B * i;
            } else {
                effect->unk_6 = D_80182458.unk_B;
            }
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            D_8012D3F0[id].unk_8 = D_80182458.unk_0;
            D_8012D3F0[id].unk_C = D_80182458.unk_C;
            D_8012D3F0[id].unk_10 = D_80182458.unk_10;
            entry = effect->unk_8;
            if ( D_80182458.unk_0 & 0xC000000 ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->unk_4; j++, entry++ ) {
                    if ( func_800A1778( entry, &model, &obj ) ) {
                        if ( D_80182458.unk_0 & 0x4000000 ) {
                            model->unk_4.unk_4.vx = D_80182384.vx;
                            model->unk_4.unk_4.vy = D_80182384.vy;
                            model->unk_4.unk_4.vz = D_80182384.vz;
                        }
                        if ( D_80182458.unk_0 & 0x8000000 ) {
                            model->unk_4.unk_1C.vx = D_80182374.vx;
                            model->unk_4.unk_1C.vy = D_80182374.vy;
                            model->unk_4.unk_1C.vz = D_80182374.vz;
                        }
                    } else if ( D_80182458.unk_0 & 0x8000000 ) {
                        obj->unk_50.unk_20.vx = D_80182374.vx;
                        obj->unk_50.unk_20.vy = D_80182374.vy;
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

/*
================
func_8017CB70

Spawns effect 0x515 on who: a unit, or with flags 0x01000000 two VECTORs (from, to); cdef02's
func_8017CAAC is the same function
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017CB70( UnkCtx_80071C48 *ctx, void *who, s32 arg2, s32 arg3, s32 flags )
{
    UnkUnit_80071C48 *target;
    VECTOR           *pos;

    if ( flags & 0x1000000 ) {
        pos = who;
        who = NULL;
        D_80182458.unk_1C = &pos[0];
        D_80182458.unk_20 = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80182458.unk_0 = flags;
    D_80182458.unk_18 = 0x515;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x5F;
    D_80182458.unk_4 = 1;
    D_80182458.unk_5 = 1;
    D_80182458.unk_C = arg2;
    D_80182458.unk_9 = 0x20;
    D_80182458.unk_8 = 0x20;
    D_80182458.unk_10 = arg3;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, target, target );
}

/*
================
func_8017CC44

Spawns effect 0x516 from pos[0] to pos[1]
================
*/
void func_8017CC44( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags )
{
    D_80182458.unk_18 = 0x516;
    D_80182458.unk_6 = 4;
    D_80182458.unk_5 = 1;
    D_80182458.unk_7 = kind;
    D_80182458.unk_4 = arg3;
    D_80182458.unk_C = 0x200;
    D_80182458.unk_1C = pos;
    D_80182458.unk_20 = pos + 1;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    D_80182458.unk_0 = flags | 0x1000001;
    D_80182458.unk_9 = arg4;
    D_80182458.unk_8 = arg4;
    D_80182458.unk_10 = arg5;
    func_8017C0D4( ctx, NULL, NULL );
}

/*
================
func_8017CD0C

Command callback: light 0 at (0x800, 0x800, 0x800), effect 0x515 on target, then spawns effect
0x517 from unit to target. It also works out both places (each plus its offset) but never uses
them: the spawn record's flags do not ask for positions
================
*/
s32 func_8017CD0C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR to;
    VECTOR from;

    to = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &to, func_80071A94( target ) );
    from = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &from, func_80071A94( unit ) );
    func_8017C630( 0x800, 0x800, 0x800 );
    func_8017CB70( ctx, target, 0, 0, 4 );
    D_80182458.unk_0 = 0x4020003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x50;
    D_80182458.unk_4 = 8;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x10;
    D_80182458.unk_8 = 0x10;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 1;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017CE8C

Runs func_8017CC44 at target's place plus its offset (pos[0]; pos[1] is unit's): kind 0x74,
1, 0x20, its arg5 8 plus the depth from target to unit in steps of 64 units (0 to 7), flags
0x1000
================
*/
s32 func_8017CE8C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];
    s32 n;

    pos[0] = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( target ) );
    pos[1] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[1], func_80071A94( unit ) );
    n = MAX( MIN( ( pos[0].vz / 256 - pos[1].vz / 256 + 0x40 ) / 64, 7 ), 0 );
    func_8017CC44( ctx, pos, 0x74, 1, 0x20, n + 8, 0x1000 );
    return 0;
}

/*
================
func_8017D024

Command callback: light vectors D_80182374 (0x2000, 0x2000, 0x2000), then spawns effect 0x517
from unit's place plus its offset to (0, -0xFA00, 0)
================
*/
s32 func_8017D024( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR from;
    VECTOR to;

    from = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &from, func_80071A94( unit ) );
    to.vx = 0;
    to.vy = -0xFA00;
    to.vz = 0;
    func_8017C6A8( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80182458.unk_0 = 0x9000001;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x5A;
    D_80182458.unk_4 = 1;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x10;
    D_80182458.unk_8 = 0x10;
    D_80182458.unk_C = 0x3D;
    D_80182458.unk_10 = 2;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    D_80182458.unk_1C = &from;
    D_80182458.unk_20 = &to;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D18C

Command callback: effects of kinds 0x6C and 0x59 from a fixed place (pos[0]); pos[1], their
"to", is never set
================
*/
void func_8017D18C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    pos[0].vx = 0;
    pos[0].vy = -0x3200;
    pos[0].vz = -0xFA00;
    func_8017CC44( ctx, pos, 0x6C, 0x10, 0x20, 0x7717, 0 );
    func_8017CC44( ctx, pos, 0x59, 0x10, 0x20, 0x7717, 0 );
}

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

/*
================
func_8017D24C

Command callback: func_8017D21C, then func_800A1C3C
================
*/
void func_8017D24C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017D21C( ctx, unit, target );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017D29C

Command callback: func_8002DC34 (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA), light vectors D_80182374
(0x800, 0x800, 0x800), then spawns effect 0x517 from unit to target
================
*/
s32 func_8017D29C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    func_8017C6A8( 0x800, 0x800, 0x800, 0, 0, 0 );
    D_80182458.unk_0 = 0x8000001;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x5E;
    D_80182458.unk_4 = 0xC;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x10;
    D_80182458.unk_8 = 0x10;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 4;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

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

/*
================
func_8017D44C

Command callback: func_8017D3C4, then func_800A1C3C
================
*/
void func_8017D44C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017D3C4( ctx, unit, target );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017D49C

Command callback: light vectors D_80182374 (0x2000, 0x2000, 0x2000), then spawns effect 0x517
from unit to target, of kind 0x5B when target has state bit 3, else 0x3D
================
*/
s32 func_8017D49C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C6A8( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80182458.unk_0 = 0x8040001;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x5A;
    D_80182458.unk_4 = 1;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x10;
    D_80182458.unk_8 = 0x10;
    if ( func_800705D0( target->unk_1D, 3 ) ) {
        D_80182458.unk_C = 0x5B;
    } else {
        D_80182458.unk_C = 0x3D;
    }
    D_80182458.unk_10 = 5;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D5A8

Command callback: twice, the pair of effects of kinds k and k + 1 at unit's place plus its
offset (pos[0]; pos[1], their "to", is never set), k picked by the highest bit set in
unit->unk_F0
================
*/
void func_8017D5A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];
    s32 kind;
    s32 i;

    if ( unit->unk_F0 & 0x80 ) {
        kind = 0x35;
    } else if ( unit->unk_F0 & 0x40 ) {
        kind = 0x30;
    } else if ( unit->unk_F0 & 0x20 ) {
        kind = 0x26;
    } else if ( unit->unk_F0 & 0x10 ) {
        kind = 0x23;
    } else if ( unit->unk_F0 & 0x8 ) {
        kind = 0x29;
    } else if ( unit->unk_F0 & 0x4 ) {
        kind = 0x2C;
    } else if ( unit->unk_F0 & 0x2 ) {
        kind = 0x38;
    } else {
        kind = 0x32;
    }
    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( unit ) );
    for ( i = 0; i < 2; i++ ) {
        func_8017CC44( ctx, pos, kind, 0x10, 0x20, 0x7212, 0 );
        func_8017CC44( ctx, pos, kind + 1, 0x10, 0x20, 0x7212, 0 );
    }
}

/*
================
func_8017D6F0

Command callback: sound 0x1F, func_8002DC34 (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA), light
vectors D_80182374 (0, 0, 0), then spawns effect 0x517 from unit to target, its unk_C the
lowest bit set in unit->unk_F0 (8 when none is)
================
*/
s32 func_8017D6F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    s32 bit;

    for ( bit = 0; bit < 8; bit++ ) {
        if ( ( unit->unk_F0 >> bit ) & 1 ) {
            break;
        }
    }
    func_800641E0( 0x1F );
    func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    func_8017C6A8( 0, 0, 0, 0, 0, 0 );
    D_80182458.unk_0 = 0x800C003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x61;
    D_80182458.unk_4 = 1;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x10;
    D_80182458.unk_8 = 0x10;
    D_80182458.unk_C = bit;
    D_80182458.unk_10 = 6;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D850

Command callback: runs the callback of the highest bit set in unit->unk_F0
================
*/
void func_8017D850( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( unit->unk_F0 & 0x80 ) {
        func_8017D924( ctx, unit, target );
    } else if ( unit->unk_F0 & 0x40 ) {
        func_8017DA54( ctx, unit, target );
    } else if ( unit->unk_F0 & 0x20 ) {
        func_8017DBF0( ctx, unit, target );
    } else if ( unit->unk_F0 & 0x10 ) {
        func_8017DC6C( ctx, unit, target );
    } else if ( unit->unk_F0 & 0x8 ) {
        func_8017DD94( ctx, unit, target );
    } else if ( unit->unk_F0 & 0x4 ) {
        func_8017DEBC( ctx, unit, target );
    } else if ( unit->unk_F0 & 0x2 ) {
        func_8017DF38( ctx, unit, target );
    } else {
        func_8017DFB4( ctx, unit, target );
    }
}

/*
================
func_8017D924

Command callback: light vectors D_80182374 (0x1000, 0x1000, 0x1000), spawns effect 0x517 from unit to target,
then func_800A2194 and func_800A1C3C on target
================
*/
void func_8017D924( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C6A8( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80182458.unk_0 = 0x800C003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x5E;
    D_80182458.unk_4 = 8;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0xA0;
    D_80182458.unk_8 = 0xA0;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 0xA;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    func_800A2194( ctx, target, 0x10, 1, 8, 0xA, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017DA54

Starts effect 0x518 from unit on target: one entry of kind 0x5F at target's place plus its
offset, for 16 frames; the record keeps both units and target's func_80071B0C value
================
*/
s32 func_8017DA54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5F;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_4 = 0x10;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x518, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 256;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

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

/*
================
func_8017DC6C

Command callback: light vectors D_80182374 (0, 0, 0), spawns effect 0x517 from unit to target,
then func_800A2194 and func_800A1C3C on target
================
*/
void func_8017DC6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C6A8( 0, 0, 0, 0, 0, 0 );
    D_80182458.unk_0 = 0x800C003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x47;
    D_80182458.unk_4 = 1;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x40;
    D_80182458.unk_8 = 0x40;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 0xB;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    func_800A2194( ctx, target, 0x10, 1, 8, 0x67, 0x67 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017DD94

Command callback: light vectors D_80182374 (0x1000, 0x2000, 0x1000), spawns effect 0x517 from unit to target,
then func_800A2194 and func_800A1C3C on target
================
*/
void func_8017DD94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C6A8( 0x1000, 0x2000, 0x1000, 0, 0, 0 );
    D_80182458.unk_0 = 0x800C003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x5D;
    D_80182458.unk_4 = 2;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x10;
    D_80182458.unk_8 = 0x10;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 0xC;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    func_800A2194( ctx, target, 0x10, 1, 8, 0x6D, 0x6D );
    func_800A1C3C( ctx, target, unit );
}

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

/*
================
func_8017E034

Command callback: light vectors D_80182374 (0x1000, 0x1000, 0x1000), then spawns effect 0x517
from unit to target
================
*/
void func_8017E034( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C6A8( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80182458.unk_0 = 0x800C003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x62;
    D_80182458.unk_4 = 0xA;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x40;
    D_80182458.unk_8 = 0x40;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 7;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
}

/*
================
func_8017E128

Starts effect 0x519 from unit on target three times, once from each place of D_801823AC:
eight entries of kind 0x4F there, for 0x100 frames; each record keeps both units, timer 3
================
*/
s32 func_8017E128( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 8; j++ ) {
            entries[j].unk_0 = 2;
            entries[j].unk_1 = 0x4F;
            entries[j].unk_4.unk_C = D_801823AC[i];
            entries[j].unk_4.unk_4 = 0x100;
        }
        id = func_800A1C6C( ctx, 0x519, 8, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = 3;
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017E264

Spawns two effect 0x516 pairs, twice, at unit's place plus its offset, of the kinds
D_801823DC and D_801823E4 give for D_800D28D8, with colour scale (func_8017C6A8). arg2 is not
read
================
*/
void func_8017E264( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 scale )
{
    VECTOR pos[2];
    s32 i;

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( unit ) );
    func_8017C6A8( scale, scale, 0, 0, 0, 0 );
    for ( i = 0; i < 2; i++ ) {
        func_8017CC44( ctx, pos, D_801823DC[D_800D28D8], 0x10, arg3, 0x7212, 0x08000000 );
        func_8017CC44( ctx, pos, D_801823E4[D_800D28D8], 0x10, arg3, 0x7212, 0x08000000 );
    }
}

/*
================
func_8017E390

Command callback: func_8017E264 on unit, 16 frames at colour scale 0x1000
================
*/
s32 func_8017E390( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   s32 arg3 )
{
    func_8017E264( ctx, unit, arg3, 0x10, 0x1000 );
    return 0;
}

/*
================
func_8017E3BC

Command callback: func_8002DC34 (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA), then spawns effect 0x517
from unit to target
================
*/
s32 func_8017E3BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    D_80182458.unk_0 = 0x400C003;
    D_80182458.unk_18 = 0x517;
    D_80182458.unk_6 = 2;
    D_80182458.unk_7 = 0x61;
    D_80182458.unk_4 = 2;
    D_80182458.unk_5 = 1;
    D_80182458.unk_9 = 0x40;
    D_80182458.unk_8 = 0x40;
    D_80182458.unk_C = 0;
    D_80182458.unk_10 = 9;
    D_80182458.unk_B = 0;
    D_80182458.unk_14 = 0;
    D_80182458.unk_16 = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

void func_8017E4C4(void) {
}

/*
================
func_8017E4CC

Effect handler, cdef02's func_8017DCDC with steps of 0x10. Step 1, after the record's delay:
with flag 0x4 colours the unit's object (func_800890F8, D_8018234C, D_8018236C); each entry with
an object shows its model (func_80078A7C, flag 0x1 sets its bit 0x1) and the last moves the
record on; with flag 0x2 the first entry steers the light D_80182370 (each of r, g, b up by 0x10
below 0x80 with flags 0x4000, 0x8000, 0x10000, or down by 0x10 to 0; flag 0x20000 sets grey
0x20 with a dark screen and colour matrix 0x800), and looks at its place. Step 2: each entry
places its model and steers the light the same way (not with 0x20000); once D_800D3034 is down
to 1 the models are dropped, the record ends and the colours go back
================
*/
void func_8017E4CC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            func_800890F8( func_80071AAC( unit ), D_8018234C, D_8018236C );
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
                            if ( D_80182370.r < 0x80 ) {
                                D_80182370.r += 0x10;
                            }
                        } else {
                            if ( D_80182370.r ) {
                                D_80182370.r -= 0x10;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80182370.g < 0x80 ) {
                                D_80182370.g += 0x10;
                            }
                        } else {
                            if ( D_80182370.g ) {
                                D_80182370.g -= 0x10;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80182370.b < 0x80 ) {
                                D_80182370.b += 0x10;
                            }
                        } else {
                            if ( D_80182370.b ) {
                                D_80182370.b -= 0x10;
                            }
                        }
                        func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                    } else {
                        D_80182370.r = D_80182370.g = D_80182370.b = 0x20;
                        func_80088728( ctx, 0, 0, 0, 0x10, 0 );
                        func_80088870( ctx, 0x800, 0x800, 0x800, 0, 0, 2 );
                    }
                    func_80088870( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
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
                            if ( D_80182370.r < 0x80 ) {
                                D_80182370.r += 0x10;
                            }
                        } else {
                            if ( D_80182370.r ) {
                                D_80182370.r -= 0x10;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80182370.g < 0x80 ) {
                                D_80182370.g += 0x10;
                            }
                        } else {
                            if ( D_80182370.g ) {
                                D_80182370.g -= 0x10;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80182370.b < 0x80 ) {
                                D_80182370.b += 0x10;
                            }
                        } else {
                            if ( D_80182370.b ) {
                                D_80182370.b -= 0x10;
                            }
                        }
                    }
                    func_80088870( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
                    func_80079FA8( ctx, move->unk_2C );
                }
            }
        }
        if ( D_800D3034 == 1 ) {
            D_800D3034--;
            rec->unk_0 = 0;
            if ( ( flags & 0x2 ) && move != NULL ) {
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
                func_800887AC( ctx, 0x20 );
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
func_8017EB3C

Sets the entry's move to start at its place and end moved by the record's D_8012D3F0 flags
(unk_10), per axis x, y, z in bits 8-11, 4-7 and 0-3: a distance in units of 0x40, negative
with the top bit; bits 0x4000, 0x2000, 0x1000 take a random part of up to twice that off, and
bits 0x40000, 0x20000, 0x10000 move the start along. Its frames left are its frames plus i, and
the last entry moves the record on. Returns 1
================
*/
s32 func_8017EB3C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry,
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
func_8017EDD8

Effect handler for objs. Step 1: waits out the record's delay unk_6, then shows each obj entry
and adds what func_8017EB3C returns for it; the record ends when that is 0. Then: each obj
counts down its frames; once inside its move it is shown again on the first frame, pushed by
the record's D_8012D3F0 word unk_C (when the flags word has bit 0x1000), moved (func_8017CA70)
and placed, and dropped when its frames or its animation run out. While entries are left the
counter D_801823EC runs, and every 12th count plays sound 0x1B if an obj shows animation 0x50,
0x51, 0x6C, 0x59 or 0x90; else the record ends and takes one from D_800D3034. R36: an
implicit-int definition that falls off its end, as retail does (the branch past the sound test
leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 func_8017EDD8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     sound;
    s32                     n;

    sound = 0;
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
                live += func_8017EB3C( ctx, rec, entry, i );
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
                    n = rec - D_800D2CDC;
                    if ( D_8012D3F0[n].unk_8 & 0x1000 ) {
                        obj->unk_50.unk_20.vx += D_8012D3F0[n].unk_C;
                        obj->unk_50.unk_20.vy += D_8012D3F0[n].unk_C;
                    }
                    func_8017CA70( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( obj->unk_0 ) {
                        if ( obj->unk_50.unk_18 == 0x50 || obj->unk_50.unk_18 == 0x51 ||
                             obj->unk_50.unk_18 == 0x6C || obj->unk_50.unk_18 == 0x59 ||
                             obj->unk_50.unk_18 == 0x90 ) {
                            sound++;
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
            D_801823EC++;
            if ( sound && D_801823EC % 12 == 0 ) {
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
func_8017F158

Entry step: at step 1 (64 frames) starts the entry still at target's place (plus its offset),
its model in colour slot 2 for the first entry, else 6 (flags 0x4, 0x20), and the last entry
sets bit 0x80 of the record's flags and moves the record on; steps 2-4 (16 frames each) run
func_8017E264 on target with kinds 0, 1, 2 (step 2 first clears flag bit 0x1 and model bit
0x1 and sets the colour scale 0x2000) and func_800A1C3C from the unit, which also ends the
entry at step 2 or 3 when D_800D28D8 allows no more steps (0 more at kind 0, 1 at 4, else 2);
step 5 drops the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017F158( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32                     n = rec - D_800D2CDC;
    UnkMove_8006C250        *move = &entry->unk_4;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48        *target = D_8012D3F0[n].unk_4;
    s32                     *flags = &D_8012D3F0[n].unk_8;
    s32                     steps;
    s32                     live;

    switch ( D_800D28D8 ) {
    case 0:
        steps = 2;
        break;
    case 1:
    case 2:
    case 3:
        steps = 0;
        break;
    case 4:
        steps = 1;
        break;
    }
    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        move->unk_0 = 64;
        move->unk_4 = 64;
        move->unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &move->unk_C, func_80071A94( target ) );
        move->unk_1C = move->unk_C;
        move->unk_2C = move->unk_C;
        if ( i == 0 ) {
            model->unk_2 = 2;
        } else {
            model->unk_2 = 6;
        }
        model->unk_1 |= 0x24;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        *flags &= ~0x1;
        model->unk_1 &= ~0x1;
        func_8017C6A8( 0x2000, 0x2000, 0, 0, 0, 0 );
        move->unk_0 = 16;
        move->unk_4 = 16;
        func_8017E264( ctx, target, 0, move->unk_4, 0x2000 );
        if ( steps <= 0 ) {
            func_800A1C3C( ctx, target, unit );
            entry->unk_0 &= ~0x1;
            model->unk_0 = 0;
        }
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        live = 1;
        break;
    case 3:
        move->unk_0 = 16;
        move->unk_4 = 16;
        func_8017E264( ctx, target, 1, move->unk_4, 0x2000 );
        if ( steps < 2 ) {
            func_800A1C3C( ctx, target, unit );
            entry->unk_0 &= ~0x1;
            model->unk_0 = 0;
        }
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        live = 1;
        break;
    case 4:
        move->unk_0 = 16;
        move->unk_4 = 16;
        func_8017E264( ctx, target, 2, move->unk_4, 0x2000 );
        func_800A1C3C( ctx, target, unit );
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        live = 1;
        break;
    case 5:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

/*
================
func_8017F4F8
================
*/
void func_8017F4F8( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    if ( rec->unk_0 - 1 == 1 ) {
        if ( arg1 == 0 ) {
            model->unk_4.unk_4.vz += 0x64;
        } else {
            model->unk_4.unk_4.vz -= 0x64;
        }
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = move->unk_4 * 2;
        model->unk_1 |= 8;
    }
}

/*
================
func_8017F558

Entry step: at step 1 places the entry still at target's place plus its offset for 32 frames,
the model turned by i * 0x200 in colour slot 2 (flags 0x4, 0x10), and the last entry runs
func_8006DCEC on target's func_80071C04 id (1), sets bit 0x80 of the record's flags and moves
the record on; at step 2 drops the entry, and the last one runs func_8006DCEC again (0).
Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017F558( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        entry->unk_4.unk_0 = 0x20;
        entry->unk_4.unk_4 = 0x20;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071A94( target ) );
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        entry->unk_4.unk_2C = entry->unk_4.unk_C;
        model->unk_4.unk_4.vz = i << 9;
        model->unk_2 = 2;
        model->unk_1 |= 0x14;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            func_8006DCEC( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), 1 );
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        live = 0;
        if ( i == rec->unk_4 - 1 ) {
            func_8006DCEC( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), 0 );
        }
        break;
    }
    return live;
}

/*
================
func_8017F7D8
================
*/
void func_8017F7D8( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    s32 r;

    if ( rec->unk_0 - 1 == 1 ) {
        model->unk_4.unk_1C.vy += 0x300;
        r = model->unk_4.unk_1C.vy / 200;
        entry->unk_4.unk_2C.vx = entry->unk_4.unk_C.vx
                               + ( rcos( model->unk_4.unk_4.vz + 0x400 ) * r / 4096 << 8 );
        entry->unk_4.unk_2C.vy = entry->unk_4.unk_C.vy
                               + ( rsin( model->unk_4.unk_4.vz + 0x400 ) * r / 4096 << 8 );
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4 * 2;
        model->unk_1 |= 8;
    }
}

/*
================
func_8017F8D4

Entry step: at step 1 (12 frames) turns the model (func_8017C8AC), and the last entry sets bit
0x80 of the record's flags and moves the record on; at step 2 (16 frames) the last entry shows
func_800A1BB0's kind 0, 0x49 at its place and moves the record on; at step 3 (12 frames) the
entry starts from its end toward the place func_8006FC2C gives for unit's command (at height
0), turns the model, and the last sets bit 0x200 and moves the record on; at step 4 (8 frames)
the entry starts from its end, and the last moves its start to that place, spawns kinds 0x6C
and 0x59 there (func_8017CC44) and moves the record on; then (and at step 5) drops the entry.
Returns 1 while the entry lives
================
*/
s32 func_8017F8D4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32                     n = rec - D_800D2CDC;
    UnkMove_8006C250        *move = &entry->unk_4;
    s32                     *flags = &D_8012D3F0[n].unk_8;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    VECTOR                  *pos;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        move->unk_0 = 12;
        move->unk_4 = 12;
        func_8017C8AC( entry, model, 0, 0, 0 );
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        move->unk_0 = 16;
        move->unk_4 = 16;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            func_800A1BB0( ctx, 0, 0x49, move->unk_2C, 0x7D00 );
            rec->unk_0++;
        }
        break;
    case 3:
        move->unk_0 = 12;
        move->unk_4 = 12;
        move->unk_C = move->unk_1C;
        func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &move->unk_1C );
        move->unk_1C.vy = 0;
        func_8017C8AC( entry, model, 0, 0, 0 );
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x200;
            rec->unk_0++;
        }
        break;
    case 4:
        move->unk_0 = 8;
        move->unk_4 = 8;
        move->unk_C = move->unk_1C;
        pos = &move->unk_C;
        if ( i == rec->unk_4 - 1 ) {
            func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, pos );
            func_8017CC44( ctx, pos, 0x6C, 0x10, 0x20, 0x7717, 0 );
            func_8017CC44( ctx, pos, 0x59, 0x10, 0x20, 0x7717, 0 );
            rec->unk_0++;
        }
    case 5:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

/*
================
func_8017FBC8
================
*/
void func_8017FBC8( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    switch ( rec->unk_0 - 1 ) {
    case 1:
    case 3:
    case 4:
        model->unk_4.unk_4.vz += 0x100;
        func_8017CA70( move );
        break;
    case 2:
        model->unk_4.unk_4.vx -= 0x80;
        model->unk_4.unk_4.vy = rsin( model->unk_4.unk_4.vx ) / 8;
        break;
    }
}

/*
================
func_8017FC78

Entry step: at step 1 places the entry on a sphere around target (its place plus its offset,
radius four times its func_80071AE8 value; turn D_801823F0[i] and pitch D_80182408[i]),
moving in to the centre over 3 frames after i * 3 + 3, the model turned half a turn, white, in
colour slot 6 (flags 0x4, 0x8, 0x10), and the last entry sets bit 0x80 of the record's flags
and moves the record on; at step 2 the last entry clears the bit and moves the record on; at
step 3 drops the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017FC78( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 r = func_80071AE8( target ) * 4;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        entry->unk_4.unk_0 = 3;
        entry->unk_4.unk_4 = i * 3 + 3;
        entry->unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_1C, func_80071A94( target ) );
        entry->unk_4.unk_C.vx = entry->unk_4.unk_1C.vx + rsin( D_801823F0[i] + 0x400 ) * r / 4096;
        entry->unk_4.unk_C.vz = entry->unk_4.unk_1C.vz + rcos( D_801823F0[i] + 0x400 ) * r / 4096;
        entry->unk_4.unk_C.vy = entry->unk_4.unk_1C.vy - rsin( D_80182408[i] ) * r / 4096;
        func_8017C6E8( entry, model, 0, 0x800, 0 );
        model->unk_2 = 6;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0x1C;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags &= ~0x80;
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
func_8017FF10
================
*/
void func_8017FF10( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 arg2,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    UnkMove_8006C250 *move = &entry->unk_4;

    if ( rec->unk_0 - 1 == 1 ) {
        if ( move->unk_4 == move->unk_0 - 1 && ( arg2 & 3 ) ) {
            func_800A1C3C( ctx, target, unit );
        }
        if ( move->unk_4 != 0 ) {
            model->unk_4.unk_1C.vz += 0x2A55;
        }
        func_8017CA70( move );
    }
}

/*
================
func_8017FFE8

Entry step: at step 1 places the entry at its target's place plus its offset as a 12-frame
move that starts 3 frames per entry later, white, with model D_80182420[k] (k the record's
D_8012D3F0 word unk_C), and the last entry sets bit 0x80 of the record's flags and moves the
record on; at step 2 drops the entry. Returns 1 while the entry lives (nothing for other
steps)
================
*/
s32 func_8017FFE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 k = D_8012D3F0[n].unk_C;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        entry->unk_4.unk_0 = 0xC;
        entry->unk_4.unk_4 = i * 3 + 0xC;
        entry->unk_4.unk_2C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_2C, func_80071A94( target ) );
        model->unk_2 = D_80182420[k];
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
func_80180194
================
*/
void func_80180194( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    if ( rec->unk_0 - 1 == 1 ) {
        model->unk_4.unk_1C.vx += 0x155;
        model->unk_4.unk_1C.vy += 0x155;
    }
}

/*
================
func_801801C8

Entry step: at step 1 places the entry at a random point of a circle around target's place
(radius twice its func_80071AE8 value, on the ground, rec->unk_4 points), rising by twice its
height over 16 frames after i * 4 + 16, the model white in colour slot 0 (flags 0x4, 0x8), and
the last entry sets bit 0x80 of the record's flags and moves the record on; at step 2 drops
the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_801801C8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 r = func_80071AE8( target ) * 2;
    s32 step;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        step = 0x1000 / rec->unk_4;
        entry->unk_4.unk_0 = 0x10;
        entry->unk_4.unk_4 = i * 4 + 0x10;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        live = 1;
        entry->unk_4.unk_C.vx += rsin( step * ( rand() % rec->unk_4 ) ) * r / 4096;
        entry->unk_4.unk_C.vz += rcos( step * ( rand() % rec->unk_4 ) ) * r / 4096;
        entry->unk_4.unk_C.vy = 0;
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        entry->unk_4.unk_1C.vy -= func_80071AF4( target ) * 2;
        model->unk_2 = 0;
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
        break;
    }
    return live;
}

/*
================
func_801804B8
================
*/
void func_801804B8( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    if ( rec->unk_0 - 1 == 1 ) {
        if ( move->unk_4 == 4 ) {
            func_800641E0( 6 );
        }
        func_8017C6E8( entry, model, 0, 0, 0 );
        func_8017CA70( move );
    }
}

/*
================
func_8018053C

Entry step: at step 1 places the model at its target's place on the ground, white, as a
64-frame move, and the last entry plays sound 0x23, sets bit 0x80 of the record's D_8012D3F0
word and moves the record on; at step 2 drops the entry. Returns 1 while the entry lives
(nothing for other steps)
================
*/
s32 func_8018053C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;

    func_80071AE8( target );
    switch ( rec->unk_0 ) {
    case 1:
        entry->unk_4.unk_0 = 0x40;
        entry->unk_4.unk_4 = 0x40;
        entry->unk_4.unk_2C = func_80071A8C( target )->unk_2C;
        entry->unk_4.unk_2C.vy = 0;
        model->unk_2 = 1;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0xC;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            func_800641E0( 0x23 );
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
func_801806BC
================
*/
void func_801806BC( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    if ( rec->unk_0 - 1 == 1 ) {
        model->unk_4.unk_1C.vx += 0x80;
        model->unk_4.unk_1C.vy += 0x80;
        model->unk_4.unk_1C.vz += 0x80;
        model->unk_4.unk_4.vy += 0xAA;
    }
}

/*
================
func_80180708

Entry step: at step 1 places the model at its target's place on the ground, white, upright
and turned 0x800, as a 16-frame move, and the last entry sets bit 0x80 of the record's
D_8012D3F0 word and moves the record on; at step 2 drops the entry. Returns 1 while the entry
lives (nothing for other steps)
================
*/
s32 func_80180708( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;

    func_80071AE8( target );
    switch ( rec->unk_0 ) {
    case 1:
        entry->unk_4.unk_0 = 0x10;
        entry->unk_4.unk_4 = 0x10;
        entry->unk_4.unk_2C = func_80071A8C( target )->unk_2C;
        entry->unk_4.unk_2C.vy = 0;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_2 = 0;
        model->unk_4.unk_4.vx = 0x800;
        model->unk_4.unk_4.vy = 0;
        model->unk_4.unk_4.vz = 0;
        model->unk_1 |= 0xC;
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
        break;
    }
    return live;
}

/*
================
func_8018088C

At step 2, sound 0x25 when the move has 1 or 4 frames left; entry 0 turns its model to a
random yaw and keeps it in the record's D_8012D3F0 word unk_C, the others turn 0x400 past it
================
*/
void func_8018088C( UnkEffect_800877E8 *rec, s32 i, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    s32 *yaw = &D_8012D3F0[rec - D_800D2CDC].unk_C;

    if ( rec->unk_0 - 1 == 1 ) {
        if ( entry->unk_4.unk_4 == 1 || entry->unk_4.unk_4 == 4 ) {
            func_800641E0( 0x25 );
        }
        if ( i == 0 ) {
            model->unk_4.unk_4.vy = *yaw = rand() % 0x1000;
        } else {
            model->unk_4.unk_4.vy = *yaw + 0x400;
        }
    }
}

/*
================
func_80180974

Entry step: at step 1 starts the entry as a 16-frame move from its place (func_8017C8AC, no
turn), and the last entry sets bit 0x80 of the record's flags and moves the record on; at step
2 puts the entry back at its start and drops it, and the last one plays sound 0x1F, starts two
func_8017CC44 bursts at it (kinds 0x3D, or 0x86 and 0x90 with sound 9 when target has state 3)
and runs func_800A1C3C on target. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_80180974( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    VECTOR *pos;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        entry->unk_4.unk_0 = 0x10;
        entry->unk_4.unk_4 = 0x10;
        func_8017C8AC( entry, model, 0, 0, 0 );
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        entry->unk_4.unk_C = entry->unk_4.unk_1C;
        pos = &entry->unk_4.unk_C;
        if ( i == rec->unk_4 - 1 ) {
            func_800641E0( 0x1F );
            if ( !func_800705D0( target->unk_1D, 3 ) ) {
                func_8017CC44( ctx, pos, 0x3D, 6, 0x20, 0x7222, 0 );
                func_8017CC44( ctx, pos, 0x3D, 4, 0x20, 0x7222, 0 );
            } else {
                func_8017CC44( ctx, pos, 0x86, 6, 0x20, 0x7222, 0 );
                func_8017CC44( ctx, pos, 0x90, 4, 0x20, 0x7222, 0 );
                func_800641E0( 9 );
            }
            func_800A1C3C( ctx, target, unit );
        }
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

/*
================
func_80180BC4
================
*/
void func_80180BC4( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    if ( rec->unk_0 - 1 == 1 ) {
        model->unk_4.unk_4.vz += 0x100;
        func_8017CA70( &entry->unk_4 );
    }
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180C04);
#ifdef NON_MATCHING
/*
================
func_80180C04

Entry step: at step 1 starts the entry at unit's place, moving over i + 16 frames toward the
place func_8006FC2C gives for unit's command, with z i * 0x1400 at the start and that much
further at the end; the model at scale 0x2000 turned by i * 64 + 0x800 (func_8017C6E8), grey
i * 8, in colour slot 7 (flags 0x4, 0x8), and the last entry sets bit 0x80 of the record's
flags and moves the record on; at step 2 the last entry runs func_800A1C3C from the unit on
every unit of every group, moves its end to the command's place and spawns kinds 0x50 and 0x51
there (func_8017CC44); then drops the entry. Returns 1 while the entry lives (nothing for other
steps)
NON_MATCHING: first draft, register allocation (159 words, same calls and CFG; built 4 bytes
short). Retail holds ctx $s5, rec $s2, i $s1, entry $s4, the flags pointer $s3, unit $s6 and
live $s7 (set to 1 right after func_8006FC2C, so it lives across the calls); this build sinks
live = 1 and colours the rest differently. Tried: the orders of the initialisers
Lane 67: a target local for the hit unit (lane 57), case 2's locals in its own block, live = 1
first in case 1: all byte-identical to this draft
Lane 104: unit before flags gives EU's prologue (EU 78 -> 45 words, US unchanged). The wall is
sched1: combine leaves live = 1 right after func_8006FC2C, and sched1 sinks it past the
func_8017C6E8 call to the bne (live crosses calls, so nothing ties it); retail keeps it there.
Every placement of live = 1 gives the same bytes. Only a loop note after it holds it (permuter:
every state under 935 is a do { } while ( 0 ); one right after live = 1 gives US 30, EU worse).
Best pointer: a one-pass loop around "move->unk_1C = move->unk_C; move->unk_1C.vz += ..." (with
or without the unk_C.vz store) gives every register in US and EU (6 / 7 words left: live = 1
rises above func_8006FC2C, the 0x2000 store sits before the arguments). A static inline helper or
a plain block there changes nothing; a do-while macro is the only C that gives that loop note,
and nothing else in the overlays shows such a macro: open, not a fakematch to take
================
*/
s32 func_80180C04( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250        *move = &entry->unk_4;
    s32                     n = rec - D_800D2CDC;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    s32                     *flags = &D_8012D3F0[n].unk_8;
    UnkGroup_80071C48       *group;
    VECTOR                  *pos;
    s32                     live;
    s32                     j;
    s32                     k;

    switch ( rec->unk_0 ) {
    case 1:
        move->unk_4 = move->unk_0 = i + 16;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &move->unk_1C );
        live = 1;
        move->unk_C.vz = i * 0x1400;
        move->unk_1C = move->unk_C;
        move->unk_1C.vz += i * 0x1400;
        model->unk_4.unk_1C.vx = 0x2000;
        func_8017C6E8( entry, model, ( i << 6 ) + 0x800, 0, 0 );
        model->unk_2 = 7;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = i * 8;
        model->unk_1 |= 0xC;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        if ( i == rec->unk_4 - 1 ) {
            for ( k = 0; k < ctx->unk_50.unk_0; k++ ) {
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[k]];
                for ( j = 0; j < group->unk_A; j++ ) {
                    func_800A1C3C( ctx, &group->unk_1C[group->unk_C[j]], unit );
                }
            }
            pos = &move->unk_1C;
            func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, pos );
            func_8017CC44( ctx, pos, 0x50, 0x10, 0x20, 0x7525, 0 );
            func_8017CC44( ctx, pos, 0x51, 0x10, 0x20, 0x7525, 0 );
        }
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}
#endif

/*
================
func_80180F30
================
*/
void func_80180F30( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    u8 c;
    s32 scale;

    if ( rec->unk_0 - 1 == 1 ) {
        if ( 0x80 - move->unk_4 * 8 >= 0 ) {
            c = 0x80 - move->unk_4 * 8;
        } else {
            c = 0;
        }
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = c;
        model->unk_1 |= 0xC;
        scale = ( 0x10 - move->unk_4 ) << 10;
        if ( scale < 0 ) {
            scale = 0;
        }
        model->unk_4.unk_1C.vy = scale;
        func_8017CA70( move );
    }
}

/*
================
func_80180FC0

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0-2, 4-7, 9-12), func_8017CA70 as the plain step and the light D_80182370; in
step 1 flag 0x20000 also turns the colour matrix down (0x800 instead of 0x2000), flag 0x40000
shows the record's unk_C every third frame, flag 0x400 shows it, and flag 0x2 alone returns the
colours
================
*/
void func_80180FC0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_8018247C++;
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
                func_8017C6E8( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
                break;
            case 1:
                live += func_8017F558( ctx, rec, i, entry, model );
                break;
            case 2:
                live += func_8017F8D4( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017FC78( ctx, rec, i, entry, model );
                break;
            case 5:
                live += func_80180974( ctx, rec, i, entry, model );
                break;
            case 6:
                live += func_8017FFE8( ctx, rec, i, entry, model );
                break;
            case 7:
                live += func_80180C04( ctx, rec, i, entry, model );
                break;
            case 9:
                live += func_8017F158( ctx, rec, i, entry, model );
                break;
            case 10:
                live += func_801801C8( ctx, rec, i, entry, model );
                break;
            case 11:
                live += func_8018053C( ctx, rec, i, entry, model );
                break;
            case 12:
                live += func_80180708( ctx, rec, i, entry, model );
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80182370.r < 0x80 ) {
                            D_80182370.r += 8;
                        }
                    } else {
                        if ( D_80182370.r ) {
                            D_80182370.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80182370.g < 0x80 ) {
                            D_80182370.g += 8;
                        }
                    } else {
                        if ( D_80182370.g ) {
                            D_80182370.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80182370.b < 0x80 ) {
                            D_80182370.b += 8;
                        }
                    } else {
                        if ( D_80182370.b ) {
                            D_80182370.b -= 8;
                        }
                    }
                    func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                    func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                } else {
                    D_80182370.r = D_80182370.g = D_80182370.b = 0x20;
                    func_80088728( ctx, 0, 0, 0, 0x10, 0 );
                    func_80088870( ctx, 0x800, 0x800, 0x800, 0, 0, 2 );
                }
                func_80088870( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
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
                case 1:
                    func_8017F7D8( rec, i, entry, model );
                    break;
                case 2:
                    func_8017FBC8( rec, i, entry, model );
                    break;
                case 4:
                    func_8017FF10( ctx, rec, i, entry, model );
                    break;
                case 5:
                    func_80180BC4( rec, i, entry, model );
                    break;
                case 6:
                    func_80180194( rec, i, entry, model );
                    break;
                case 7:
                    func_80180F30( rec, i, entry, model );
                    break;
                case 9:
                    func_8017F4F8( rec, i, entry, model );
                    break;
                case 10:
                    func_801804B8( rec, i, entry, model );
                    break;
                case 11:
                    func_801806BC( rec, i, entry, model );
                    break;
                case 12:
                    func_8018088C( rec, i, entry, model );
                    break;
                }
            } else {
                func_8017CA70( move );
            }
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            if ( flags & ( 0x200 | 0x40000 ) ) {
                if ( ( flags & 0x200 ) || !( move->unk_4 % 3 ) ) {
                    func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C,
                                   0x7D00 );
                }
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
                case 1:
                    live += func_8017F558( ctx, rec, i, entry, model );
                    break;
                case 2:
                    live += func_8017F8D4( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017FC78( ctx, rec, i, entry, model );
                    break;
                case 5:
                    live += func_80180974( ctx, rec, i, entry, model );
                    break;
                case 6:
                    live += func_8017FFE8( ctx, rec, i, entry, model );
                    break;
                case 7:
                    live += func_80180C04( ctx, rec, i, entry, model );
                    break;
                case 9:
                    live += func_8017F158( ctx, rec, i, entry, model );
                    break;
                case 10:
                    live += func_801801C8( ctx, rec, i, entry, model );
                    break;
                case 11:
                    live += func_8018053C( ctx, rec, i, entry, model );
                    break;
                case 12:
                    live += func_80180708( ctx, rec, i, entry, model );
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80182370.r < 0x80 ) {
                            D_80182370.r += 8;
                        }
                    } else {
                        if ( D_80182370.r ) {
                            D_80182370.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80182370.g < 0x80 ) {
                            D_80182370.g += 8;
                        }
                    } else {
                        if ( D_80182370.g ) {
                            D_80182370.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80182370.b < 0x80 ) {
                            D_80182370.b += 8;
                        }
                    } else {
                        if ( D_80182370.b ) {
                            D_80182370.b -= 8;
                        }
                    }
                }
                func_80088870( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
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
func_80181BB8

Effect handler. Step 1: at 16 frames left shows each entry's model (0x1) at a scale of the
record's D_8012D3F0 word unk_C / 60, a quarter of it as the shrink step, and runs
func_8006DCA0 on the record target's func_80071C04 id; counts the frames down, and when they
run out moves the record on with 4 more. Step 2: each model shrinks by its step while its
frames last, then is dropped; when no entry is left, runs func_8017DB58 on the record's units,
ends the record and takes one from D_800D3034 (cdgd11's func_8017D490)
================
*/
void func_80181BB8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;
    // RULE-EXCEPTION: R30, scale also holds the shrink step in step 2; a second local for it
    // moves the registers of step 1 (tested)
    s32                     scale;
    s32                     n = rec - D_800D2CDC;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48        *target = D_8012D3F0[n].unk_4;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 == 16 ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    scale = ( D_8012D3F0[rec - D_800D2CDC].unk_C << 12 ) / 60;
                    entry->unk_4.unk_8 = scale / 4;
                    model->unk_4.unk_1C.vx = scale;
                    model->unk_4.unk_1C.vy = scale;
                    model->unk_4.unk_1C.vz = scale;
                    func_8006DCA0( ctx, func_80071C04( target ), -1, 1 );
                }
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                } else {
                    rec->unk_0++;
                    entry->unk_4.unk_4 = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                scale = entry->unk_4.unk_8;
                model->unk_4.unk_1C.vx -= scale;
                model->unk_4.unk_1C.vy -= scale;
                model->unk_4.unk_1C.vz -= scale;
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            func_8017DB58( ctx, unit, target );
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_80181EE4

Effect handler. Step 1: the record moves on and each entry's model shows (func_80078A7C, flags
0x1, 0x4, 0x8, model 8, colour 0x80) on a circle around its place: angle i * 0x1000 / n
(unk_1C.vy) at radius 0, func_800A1918, turned 0x400 - angle, with no width or height scale.
Steps 2 and 3: each model turns on by 0xAA and out by 4 a frame, its height scale is the radius
times 0x80 and its width grows by the move's unk_4; at step 2 an entry reaching 0x2000 turns its
growth round, at step 3 one reaching 0 goes. When none counts as left, step 2 hits each unit of
the groups in ctx->unk_50.unk_4 (func_800A1C3C), runs func_8017CC44 kinds 0x50 and 0x51 at the place
func_8006FC2C gives for the unit's command target and moves on to 3; step 3 ends the record
and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_80181EE4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    UnkEffectEntry_80087A74 burst;
    // R36: declared, unused; cdef07 func_8017D59C uses it at sp+0x60
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkUnit_80071C48        *unit = D_8012D3F0[rec - D_800D2CDC].unk_0;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    UnkGroup_80071C48       *group;
    s32                     i;
    s32                     j;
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
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vx = 0;
                move->unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -move->unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = 0;
                model->unk_2 = 8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                model->unk_1 |= 0xC;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vy += 0xAA;
                move->unk_1C.vz += 4;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -move->unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = move->unk_1C.vz << 7;
                model->unk_4.unk_1C.vx += move->unk_4;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_4.unk_1C.vx >= 0x2000 ) {
                        move->unk_4 = -move->unk_4;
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
                for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                    group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[i]];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        func_800A1C3C( ctx, &group->unk_1C[group->unk_C[j]], unit );
                    }
                }
                func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &move->unk_C );
                func_8017CC44( ctx, &move->unk_C, 0x50, 0x10, 0x20, 0x7717, 0 );
                func_8017CC44( ctx, &move->unk_C, 0x51, 0x10, 0x20, 0x7717, 0 );
                rec->unk_0 = 3;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}
