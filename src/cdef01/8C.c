// 8C.c -- BIN\CDEF.BIN entry 1, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef01/8C.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C08C

The spawner: starts D_80180CE8.unk_5 effect records of kind unk_18, each of unk_4 entries
(unk_6, unk_7) moving from unit's place to target's (plus their offsets and, with flags
0x10000000 / 0x20000000, unk_14 / unk_16 times their heights), or with flags 0x01000000 from
*unk_1C to *unk_20; flags 0x02000000 scatter the end, 0x40000000 stagger the frames left (unk_8
+ unk_9 * i + a random part); each record's timer is unk_B (times the entry count with flag
0x80000000), its D_8012D3F0 record gets unit, target, flags, unk_C and unk_10, and flags
0x04000000 / 0x08000000 set its models' turn (D_80180CA4) and scale (D_80180C94). Returns 0 if
a record could not be started, else 1
================
*/
s32 func_8017C08C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkEffect_800877E8      *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80180CE8.unk_4; i++ ) {
        entries[i].unk_0 = D_80180CE8.unk_6;
        entries[i].unk_1 = D_80180CE8.unk_7;
        if ( !( D_80180CE8.unk_0 & 0x1000000 ) ) {
            entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            if ( D_80180CE8.unk_0 & 0x10000000 ) {
                entries[i].unk_4.unk_C.vy += func_80071AF4( unit ) * D_80180CE8.unk_14;
            }
            if ( D_80180CE8.unk_0 & 0x20000000 ) {
                entries[i].unk_4.unk_1C.vy += func_80071AF4( target ) * D_80180CE8.unk_16;
            }
        } else {
            entries[i].unk_4.unk_C = *D_80180CE8.unk_1C;
            entries[i].unk_4.unk_1C = *D_80180CE8.unk_20;
            entries[i].unk_4.unk_2C = *D_80180CE8.unk_1C;
        }
        if ( D_80180CE8.unk_0 & 0x2000000 ) {
            entries[i].unk_4.unk_1C.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].unk_4.unk_1C.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80180CE8.unk_0 & 0x40000000 ) {
            entries[i].unk_4.unk_4 = D_80180CE8.unk_8 + D_80180CE8.unk_9 * i +
                                 rand() % ( D_80180CE8.unk_9 >> 2 );
        } else {
            entries[i].unk_4.unk_4 = D_80180CE8.unk_9;
        }
        entries[i].unk_4.unk_0 = D_80180CE8.unk_8;
        entries[i].unk_4.unk_8 = D_80180CE8.unk_A;
    }
    for ( j = 0; j < D_80180CE8.unk_5; j++ ) {
        id = func_800A1C6C( ctx, D_80180CE8.unk_18, D_80180CE8.unk_4, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            if ( D_80180CE8.unk_0 & 0x80000000 ) {
                effect->unk_6 = D_80180CE8.unk_B * i;
            } else {
                effect->unk_6 = D_80180CE8.unk_B;
            }
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            D_8012D3F0[id].unk_8 = D_80180CE8.unk_0;
            D_8012D3F0[id].unk_C = D_80180CE8.unk_C;
            D_8012D3F0[id].unk_10 = D_80180CE8.unk_10;
            entry = effect->unk_8;
            if ( D_80180CE8.unk_0 & 0xC000000 ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->unk_4; j++, entry++ ) {
                    if ( func_800A1778( entry, &model, &obj ) ) {
                        if ( D_80180CE8.unk_0 & 0x4000000 ) {
                            model->unk_4.unk_4.vx = D_80180CA4.vx;
                            model->unk_4.unk_4.vy = D_80180CA4.vy;
                            model->unk_4.unk_4.vz = D_80180CA4.vz;
                        }
                        if ( D_80180CE8.unk_0 & 0x8000000 ) {
                            model->unk_4.unk_1C.vx = D_80180C94.vx;
                            model->unk_4.unk_1C.vy = D_80180C94.vy;
                            model->unk_4.unk_1C.vz = D_80180C94.vz;
                        }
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
#ifdef NON_MATCHING
/*
================
func_8017C7F8

Spawns effect 0x578 on who: a unit, or with flags 0x01000000 two VECTORs (from, to); cdef00's
func_8017C7DC is the same function
NON_MATCHING: exact in US and in EU (cdk) as written (lane 103); parked on the user decision
about `who = NULL` read back through target (see cdef00 func_8017C7DC)
================
*/
void func_8017C7F8( UnkCtx_80071C48 *ctx, void *who, s32 arg2, s32 flags )
{
    UnkUnit_80071C48 *target;
    VECTOR           *pos;

    if ( flags & 0x1000000 ) {
        pos = who;
        who = NULL;
        D_80180CE8.unk_1C = &pos[0];
        D_80180CE8.unk_20 = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180CE8.unk_0 = flags | 1;
    D_80180CE8.unk_18 = 0x578;
    D_80180CE8.unk_6 = 2;
    D_80180CE8.unk_7 = 0x50;
    D_80180CE8.unk_C = arg2;
    D_80180CE8.unk_4 = 0x10;
    D_80180CE8.unk_5 = 0x10;
    D_80180CE8.unk_9 = 0;
    D_80180CE8.unk_8 = 0;
    D_80180CE8.unk_10 = 0;
    D_80180CE8.unk_B = 0;
    D_80180CE8.unk_14 = 0;
    D_80180CE8.unk_16 = 0;
    func_8017C08C( ctx, target, target );
}
#endif

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017C8C8);
#ifdef NON_MATCHING
/*
================
func_8017C8C8

Spawns effect 0x579 on who, as func_8017C7F8; cdef00's func_8017C8AC is the same function
NON_MATCHING: exact in US and in EU (cdk) as written (lane 103); parked on the user decision
about `who = NULL` read back through target (see cdef00 func_8017C7DC)
================
*/
void func_8017C8C8( UnkCtx_80071C48 *ctx, void *who, s32 flags, s32 arg3, s32 arg4 )
{
    UnkUnit_80071C48 *target;
    VECTOR           *pos;

    if ( flags & 0x1000000 ) {
        pos = who;
        who = NULL;
        D_80180CE8.unk_1C = &pos[0];
        D_80180CE8.unk_20 = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180CE8.unk_0 = flags;
    D_80180CE8.unk_18 = 0x579;
    D_80180CE8.unk_6 = 2;
    D_80180CE8.unk_7 = 0x5F;
    D_80180CE8.unk_4 = 1;
    D_80180CE8.unk_5 = 1;
    D_80180CE8.unk_9 = 0x20;
    D_80180CE8.unk_8 = 0x20;
    D_80180CE8.unk_C = arg3;
    D_80180CE8.unk_10 = arg4;
    D_80180CE8.unk_B = 0;
    D_80180CE8.unk_14 = 0;
    D_80180CE8.unk_16 = 0;
    func_8017C08C( ctx, target, target );
}
#endif

/*
================
func_8017C99C

Spawns effect 0x57A from pos[0] to pos[1]; cdef00's func_8017C980 is the same function
================
*/
s32 func_8017C99C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, VECTOR *pos, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 flags )
{
    D_80180CE8.unk_18 = 0x57A;
    D_80180CE8.unk_6 = 0;
    D_80180CE8.unk_7 = arg3;
    D_80180CE8.unk_5 = 1;
    D_80180CE8.unk_1C = pos;
    D_80180CE8.unk_20 = pos + 1;
    D_80180CE8.unk_C = 0;
    D_80180CE8.unk_B = 0;
    D_80180CE8.unk_14 = 0;
    D_80180CE8.unk_16 = 0;
    D_80180CE8.unk_0 = flags | 0x1000001;
    D_80180CE8.unk_4 = arg4;
    D_80180CE8.unk_9 = arg5;
    D_80180CE8.unk_8 = arg5;
    D_80180CE8.unk_10 = arg6;
    return func_8017C08C( ctx, unit, unit );
}

/*
================
func_8017CA5C

Command callback: light vectors D_80180C94 (0x1000, 0x1000, 0x2000), then effect 0x57B from
unit's place plus its offset (raised by 0x13600, 0x2800 further in z) to the ground at the
place func_8006FC2C gives for unit's command target; unk_C 0x50 for a kind-4 command, else
0x7A, and for other kinds a fade of the context's colour to black over 0x20 frames. The
offset is the SDK's applyVector: retail loads vx and stores it back with its zero added
================
*/
void func_8017CA5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &pos[0], func_80071A94( unit ) );
    applyVector( &pos[0], 0, -0x13600, 0x2800, += );
    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &pos[1] );
    pos[1].vy = 0;
    func_8017C62C( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180CE8.unk_0 = 0xD000201;
    D_80180CE8.unk_18 = 0x57B;
    D_80180CE8.unk_6 = 2;
    D_80180CE8.unk_7 = 0x60;
    D_80180CE8.unk_4 = 1;
    D_80180CE8.unk_5 = 1;
    D_80180CE8.unk_9 = 0x10;
    D_80180CE8.unk_8 = 0x10;
    D_80180CE8.unk_C = ( unit->unk_128->unk_1 == 4 ) ? 0x50 : 0x7A;
    D_80180CE8.unk_10 = 1;
    D_80180CE8.unk_B = 0;
    D_80180CE8.unk_14 = 0;
    D_80180CE8.unk_16 = 0;
    D_80180CE8.unk_1C = &pos[0];
    D_80180CE8.unk_20 = &pos[1];
    func_8017C08C( ctx, unit, target );
    if ( unit->unk_128->unk_1 != 4 ) {
        func_80088728( ctx, 0, 0, 0, 0x20, 0 );
    }
}

/*
================
func_8017CC50

Follow-up of a kind-4 command: at the place func_8006FC2C gives for unit's command target, on
the ground, effect 0x384 (func_8017C8C8, from that place to itself), then light vectors
D_80180C94 (0x1000, 0x1000, 0x1000) and effect 0x57B from unit to target
================
*/
void func_8017CC50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &pos[0] );
    pos[0].vy = 0;
    pos[1] = pos[0];
    func_8017C8C8( ctx, pos, 0x1000002, 0, 8 );
    func_8017C62C( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180CE8.unk_0 = 0xD000041;
    D_80180CE8.unk_18 = 0x57B;
    D_80180CE8.unk_6 = 2;
    D_80180CE8.unk_7 = 0x51;
    D_80180CE8.unk_4 = 1;
    D_80180CE8.unk_5 = 1;
    D_80180CE8.unk_9 = 0x10;
    D_80180CE8.unk_8 = 0x10;
    D_80180CE8.unk_C = 0x50;
    D_80180CE8.unk_10 = 2;
    D_80180CE8.unk_B = 0;
    D_80180CE8.unk_14 = 0;
    D_80180CE8.unk_16 = 0;
    D_80180CE8.unk_1C = &pos[0];
    D_80180CE8.unk_20 = &pos[1];
    func_8017C08C( ctx, unit, target );
}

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

/*
================
func_8017CE20

Command callback: func_8017C99C from unit's place (pos[0]); pos[1], its "to", is never set
================
*/
void func_8017CE20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8017C99C( ctx, unit, pos, 0x50, 0x10, 0x20, 0x20411B, 0x40000 );
}

/*
================
func_8017CEB0

Command callback: light 0 at (0x1000, 0, 0), effect 0x579 on target, light vectors D_80180C94
(0x4000, 0x1000, 0x1000), then spawns effect 0x57B from unit to target
================
*/
void func_8017CEB0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C5B4( 0x1000, 0, 0 );
    func_8017C8C8( ctx, target, 6, 0, 8 );
    func_8017C62C( 0x4000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180CE8.unk_0 = 0xC000001;
    D_80180CE8.unk_18 = 0x57B;
    D_80180CE8.unk_6 = 2;
    D_80180CE8.unk_7 = 0x4F;
    D_80180CE8.unk_4 = 0x10;
    D_80180CE8.unk_5 = 1;
    D_80180CE8.unk_9 = 0x40;
    D_80180CE8.unk_8 = 0x40;
    D_80180CE8.unk_C = 0;
    D_80180CE8.unk_10 = 3;
    D_80180CE8.unk_B = 0;
    D_80180CE8.unk_14 = 0;
    D_80180CE8.unk_16 = 0;
    func_8017C08C( ctx, unit, target );
}

/*
================
func_8017CFD0

Command callback: func_8017C99C from unit's place (pos[0]); pos[1], its "to", is never set
================
*/
void func_8017CFD0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR pos[2];

    pos[0] = func_80071A8C( unit )->unk_2C;
    func_8017C99C( ctx, unit, pos, 0x50, 0x10, 0x20, 0x5212, 0x40000 );
}

/*
================
func_8017D05C

Starts effect 0x57C from unit's place plus its offset to (0, -0xFA00, 0): two entries, the
first of kind 0x60, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017D05C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x60;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_1C.vx = 0;
        entries[i].unk_4.unk_1C.vy = -0xFA00;
        entries[i].unk_4.unk_1C.vz = 0;
    }
    id = func_800A1C6C( ctx, 0x57C, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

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

/*
================
func_8017D560

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 4 or 1 (by mode) further on to the start point unk_1C.
================
*/
void func_8017D560( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 mode )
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

/*
================
func_8017D6DC

Effect handler. Step 1, after the record's delay: the record moves on, and each entry with an
object turns on its model (func_80078A7C, flags 0x1, 0x4, 0x20, the colour of the record's
D_8012D3F0 word unk_C, scale 0x600), scatters its move around its place (func_8017D560, mode
bit 0x20 of the D_8012D3F0 flags unk_8) and, with flag 0x10, makes the start its end and the
end its start, each height the lower or (flag 0x8) the higher of the two, or with flag 0x8 alone
swaps start and end; then 20 frames for the move and the record's timer. Step 2: each entry
steps and places its move and turns its model; once the timer is out the models are dropped.
The record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017D6DC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                func_8017D560( entry, entry->unk_4.unk_2C,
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
func_8017DBC8

Effect handler. Step 1, after the record's delay: with flag 0x4 colours the unit's object
(func_800890F8, D_80180C68, D_80180C8C); each entry with an object turns on its model
(func_80078A7C, flag 0x1 sets its bit 0x1), the first sets the colour D_80180C90 to the
record's D_8012D3F0 word unk_10 in red, and the last moves the record on; with flag 0x2 the
screen fades from grey, the light goes to D_80180C90 and the camera looks at the last entry.
Step 2: each entry places its model; on the first the colour's nonzero parts below 0x80 grow by
unk_10; once D_800D3034 is down to 1 the models are dropped, the record ends and the colours
go back
cdef01 func_8017DBC8 is the same function
================
*/
void func_8017DBC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps 16 bytes below model (make eucheck: the frame matches EU's with it; the
    // rest of the US gap is 2.7.2's own); a VECTOR, as the place its sibling func_8017D6DC
    // copies. R36: declared, unused
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     live;
    s32                     n = rec - D_800D2CDC;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    s32                     flags = D_8012D3F0[n].unk_8;
    s32                     step = D_8012D3F0[n].unk_10;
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
            func_800890F8( func_80071AAC( unit ), D_80180C68, D_80180C8C );
        }
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                if ( flags & 0x1 ) {
                    model->unk_1 |= 0x1;
                }
                if ( i == 0 ) {
                    D_80180C90.r = step;
                    D_80180C90.g = 0;
                    D_80180C90.b = 0;
                }
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
            }
        }
        if ( ( flags & 0x2 ) && move != NULL ) {
            func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
            func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
            func_80088870( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
            func_80079FDC( ctx );
            func_80079FA8( ctx, move->unk_2C );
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
                if ( i == 0 ) {
                    if ( D_80180C90.r != 0 && D_80180C90.r < 0x80 ) {
                        D_80180C90.r += step;
                    }
                    if ( D_80180C90.g != 0 && D_80180C90.g < 0x80 ) {
                        D_80180C90.g += step;
                    }
                    if ( D_80180C90.b != 0 && D_80180C90.b < 0x80 ) {
                        D_80180C90.b += step;
                    }
                }
                if ( D_800D3034 == 1 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( ( flags & 0x2 ) && move != NULL ) {
            func_80088870( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
            func_80079FA8( ctx, move->unk_2C );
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
func_8017E0E8

Sets the entry's move to start at its place (with bit 0x40000 of the record's D_8012D3F0 word
unk_8, at the unit's place) and end moved by the record's D_8012D3F0 flags (unk_10), as cdef02's
func_8017E32C; with bit 0x200000 a y distance below 0 moves the start along and the end twice
as far, and one above 0 moves the end the other way. Returns 1
================
*/
s32 func_8017E0E8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry,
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

/*
================
func_8017E3CC

Effect handler: waits out the record's timer, then shows the obj of each entry in use (0)
after a delay of its frames plus i, and moves the record on with the last one. After that it
counts each entry's frames down: once they are below the move's frames it steps the move
(func_8017C6F8), showing the obj (1) and setting the move (func_8017E0E8) on the first of
them, until the frames or the obj run out. With bit 0x80000 of the record's D_8012D3F0 flags
an entry that runs out starts over, up to rec->unk_4 * 12 times in all (D_80180D10); the record
ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017E3CC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     flags = D_8012D3F0[rec - D_800D2CDC].unk_8;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        entry = rec->unk_8;
        live = 0;
        D_80180D10 = 0;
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
                if ( move->unk_4 != 0 ) {
                    move->unk_4--;
                }
                if ( move->unk_4 < move->unk_0 ) {
                    if ( move->unk_4 == move->unk_0 - 1 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                        func_8017E0E8( ctx, rec, entry, i );
                    }
                    func_8017C6F8( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( obj->unk_0 ) {
                        if ( move->unk_4 <= 0 || !obj->unk_50.unk_16 ) {
                            if ( ( flags & 0x80000 ) && rec->unk_4 * 12 >= D_80180D10 ) {
                                live++;
                                D_80180D10++;
                                move->unk_4 = move->unk_0;
                            } else {
                                entry->unk_0 &= ~0x1;
                                obj->unk_0 = 0;
                            }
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

/*
================
func_8017E6D0

Entry step: at step 1 places the model, and the last entry moves the record on; at step 2 runs
the follow-up callback (func_8017CC50 when the unit's command is of kind 4, else
func_80180490) and drops the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017E6D0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        live = 1;
        func_8017D39C( entry, model, 0, 0, 0 );
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    case 2:
        if ( unit->unk_128->unk_1 == 4 ) {
            func_8017CC50( ctx, unit, target );
        } else {
            func_80180490( ctx, unit, target );
        }
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017E80C);
#ifdef NON_MATCHING
/*
================
func_8017E80C

Entry step: at step 1 gives the entry 32 frames, colour slot 5 and model flags 0x4, 0x8, and
the last entry sets bit 0x80 of the record's flags and moves the record on; at step 3 (32
frames) the last entry runs func_800A1C3C from the unit on every unit of its target group and
spawns effects 0x51 and 0x50 (func_8017C99C) at the entry's start until one fails or 16 pairs
are out; steps 2 and 4 give 8 frames; step 5 drops the entry. Returns 1 while the entry lives
NON_MATCHING: exact in EU (cdk) as written (lane 103); US 15 words, register-only: retail gives
rec $s4 and unit $s5, this build the reverse (global alloc: unit 3428 over rec 3025; one
weighted reference less on unit, or two more on rec, would flip it). EU settled the counters: step
3's first loop has its own counter (EU keeps it apart from i), the second loop reuses i (EU
keeps it in i's register); unit is initialised before flags (EU computes the record base first).
Before lane 103: i counted both loops (34 words in US, R30 exception), see lanes 12 and 67
The US flip needs unit live through case 1's code (unit 70 -> 80 insns) or two more weighted
references on rec: case 1 with its break inside the if (falling into case 3, same semantics)
gives exactly the priorities, 1 word off in US and EU (case 1's branch then goes to case 3, not
to the end); the permuter's exact states are that form (it masks branch targets) or a
do { } while ( 0 ). Not flipped: group in the block, the two spawns as two ifs, a pos local
================
*/
s32 func_8017E80C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32                     n = rec - D_800D2CDC;
    UnkMove_8006C250        *move = &entry->unk_4;
    UnkUnit_80071C48        *unit = D_8012D3F0[n].unk_0;
    s32                     *flags = &D_8012D3F0[n].unk_8;
    UnkGroup_80071C48       *group;
    s32                     live;
    s32                     j;

    switch ( rec->unk_0 ) {
    case 1:
        move->unk_0 = 32;
        move->unk_4 = 32;
        model->unk_2 = 5;
        model->unk_1 |= 0xC;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 3:
        move->unk_0 = 32;
        move->unk_4 = 32;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            group = &ctx->unk_50.unk_14[unit->unk_128->unk_4];
            for ( j = 0; j < group->unk_A; j++ ) {
                func_800A1C3C( ctx, &group->unk_1C[group->unk_C[j]], unit );
            }
            for ( i = 0; i < 16; i++ ) {
                if ( !func_8017C99C( ctx, unit, &move->unk_C, 0x51, 0x10, 0x20, 0x257434, 0 ) ||
                     !func_8017C99C( ctx, unit, &move->unk_C, 0x50, 0x10, 0x20, 0x257434, 0 ) ) {
                    break;
                }
            }
            rec->unk_0++;
        }
        break;
    case 2:
    case 4:
        move->unk_0 = 8;
        move->unk_4 = 8;
        live = 1;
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
    return live;
}
#endif

/*
================
func_8017EAA8

Entry step: turns the model by 0x100 a frame and keeps the entry at its place, raised by the
model's height scale / 128 in whole units. Step 2 widens the model by 0x200, step 3 makes it
taller by 0x1000 (with a sound every sixth frame at step 4); at steps 2 and 3 the colour rises
by 4 to 0x80, at steps 4 and 5 it falls by 3 to 0
================
*/
void func_8017EAA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    switch ( rec->unk_0 - 1 ) {
    case 1:
        model->unk_4.unk_1C.vx += 0x200;
        model->unk_4.unk_1C.vz += 0x200;
        model->unk_4.unk_4.vy += 0x100;
        entry->unk_4.unk_2C.vy = entry->unk_4.unk_C.vy - ( ( model->unk_4.unk_1C.vy / 128 ) << 8 );
        break;
    case 2:
        model->unk_4.unk_1C.vy += 0x1000;
        model->unk_4.unk_4.vy += 0x100;
        entry->unk_4.unk_2C.vy = entry->unk_4.unk_C.vy - ( ( model->unk_4.unk_1C.vy / 128 ) << 8 );
        break;
    case 3:
        model->unk_4.unk_4.vy += 0x100;
        entry->unk_4.unk_2C.vy = entry->unk_4.unk_C.vy - ( ( model->unk_4.unk_1C.vy / 128 ) << 8 );
        if ( entry->unk_4.unk_4 % 6 == 0 ) {
            func_800641E0( 9 );
        }
        break;
    case 4:
        model->unk_4.unk_4.vy += 0x100;
        entry->unk_4.unk_2C.vy = entry->unk_4.unk_C.vy - ( ( model->unk_4.unk_1C.vy / 128 ) << 8 );
        break;
    }
    switch ( rec->unk_0 - 1 ) {
    case 1:
    case 2:
        if ( model->unk_6C[0] < 0x80 ) {
            model->unk_6C[0] += 4;
        }
        if ( model->unk_6C[1] < 0x80 ) {
            model->unk_6C[1] += 4;
        }
        if ( model->unk_6C[2] < 0x80 ) {
            model->unk_6C[2] += 4;
        }
        break;
    case 3:
    case 4:
        if ( model->unk_6C[0] != 0 ) {
            model->unk_6C[0] -= 3;
        }
        if ( model->unk_6C[1] != 0 ) {
            model->unk_6C[1] -= 3;
        }
        if ( model->unk_6C[2] != 0 ) {
            model->unk_6C[2] -= 3;
        }
        break;
    }
}

/*
================
func_8017ECC4

Entry step: at step 1 starts the entry at unit's place, moving toward unit's unk_158 over
i + 16 frames, both ends moved i * 10 further along the line from there to the place, the
model turned to face along it, white, in colour slot 5 (flags 0x4, 0x8), and the last entry
sets bit 0x80 of the record's flags and moves the record on; at step 2 drops the entry, and the
first one plays sound 9 and runs func_800A2194 and func_800A1C3C on target. Returns 1 while the
entry lives (nothing for other steps)
The offsets are rsin( angle ) * 10 * i: GCC 2.7 moves the constant across the product
(rsin( angle ) * ( i * 10 )) and computes i * 10 once, after the first rsin, as retail does
================
*/
s32 func_8017ECC4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 n = rec - D_800D2CDC;
    s32 *flags = &D_8012D3F0[n].unk_8;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 angle;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        move->unk_4 = move->unk_0 = i + 0x10;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CF68( move, &unit->unk_158 );
        live = 1;
        angle = ratan2( move->unk_C.vx / 256 - move->unk_1C.vx / 256,
                        move->unk_C.vz / 256 - move->unk_1C.vz / 256 );
        move->unk_C.vx += ( rsin( angle ) * 10 * i / 4096 ) << 8;
        move->unk_C.vz += ( rcos( angle ) * 10 * i / 4096 ) << 8;
        move->unk_1C = move->unk_C;
        move->unk_1C.vx += ( rsin( angle ) * 10 * i / 4096 ) << 8;
        move->unk_1C.vz += ( rcos( angle ) * 10 * i / 4096 ) << 8;
        model->unk_4.unk_4.vy = angle + 0x400;
        model->unk_2 = 5;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0xC;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        if ( i == 0 ) {
            func_800641E0( 9 );
            func_800A2194( ctx, target, 0x10, 1, 5, 0x50, 0x50 );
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
func_8017EFF4
================
*/
void func_8017EFF4( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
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
        func_8017C6F8( move );
    }
}

/*
================
func_8017F084

Effect handler that runs the entry steps by mode: the record's D_8012D3F0 word unk_10 picks the
entry step (0 a plain model, 1 func_8017E6D0, 2 func_8017E80C, 3 func_8017ECC4; 8 none), unk_8
holds the flags. Counts the frames in D_80180D0C. Step 1, after the record's delay: shows each
entry's model (func_80078A7C) and runs the mode's first step (mode 0 places the model, and the
last entry moves the record on). Step 2: each entry waits until its frames left drop below its
frame count, then (flag 0x1) shows its model, steps it (with flag 0x80 by modes 2 and 3, else
func_8017C6F8) and places it; flag 0x200 shows func_800A1BB0's kind 0, the record's unk_C at the
entry's place every frame, flag 0x400 kind 0, 0x50 on its third frame from the end; when its
frames run out the mode ends it (mode 0 drops it). In both steps, with flag 0x2 the first entry
steers the light D_80180C90 (flag 0x20000 grey 0x20 in step 1, else each of r, g, b up by 8 below
0x80 with flags 0x4000, 0x8000, 0x10000, or down by 8 to 0), sets the colour matrix and looks at
the entry's place; step 1 skips this with flag 0x1000. With nothing left the record ends and
takes one from D_800D3034 (after step 2, flag 0x800 runs func_80079158 2, and flags 0x2 without
0x2000 return the colours); otherwise flag 0x800 runs func_80079158 with the step (0 or 1)
================
*/
void func_8017F084( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_80180D0C++;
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
                func_8017D1D8( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
                break;
            case 1:
                live += func_8017E6D0( ctx, rec, i, entry, model );
                break;
            case 2:
                live += func_8017E80C( ctx, rec, i, entry, model );
                break;
            case 3:
                live += func_8017ECC4( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 && !( flags & 0x1000 ) ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180C90.r < 0x80 ) {
                            D_80180C90.r += 8;
                        }
                    } else {
                        if ( D_80180C90.r ) {
                            D_80180C90.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180C90.g < 0x80 ) {
                            D_80180C90.g += 8;
                        }
                    } else {
                        if ( D_80180C90.g ) {
                            D_80180C90.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180C90.b < 0x80 ) {
                            D_80180C90.b += 8;
                        }
                    } else {
                        if ( D_80180C90.b ) {
                            D_80180C90.b -= 8;
                        }
                    }
                } else {
                    D_80180C90.r = D_80180C90.g = D_80180C90.b = 0x20;
                }
                func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                func_80088870( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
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
                case 1:
                    break;
                case 2:
                    func_8017EAA8( ctx, rec, i, entry, model );
                    break;
                case 3:
                    func_8017EFF4( rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            } else {
                func_8017C6F8( move );
            }
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            if ( flags & 0x200 ) {
                func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C, 0x7D00 );
            }
            if ( ( flags & 0x400 ) && move->unk_4 == 3 ) {
                func_800A1BB0( ctx, 0, 0x50, move->unk_2C, 0x7D00 );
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
                    live += func_8017E6D0( ctx, rec, i, entry, model );
                    break;
                case 2:
                    live += func_8017E80C( ctx, rec, i, entry, model );
                    break;
                case 3:
                    live += func_8017ECC4( ctx, rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180C90.r < 0x80 ) {
                            D_80180C90.r += 8;
                        }
                    } else {
                        if ( D_80180C90.r ) {
                            D_80180C90.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180C90.g < 0x80 ) {
                            D_80180C90.g += 8;
                        }
                    } else {
                        if ( D_80180C90.g ) {
                            D_80180C90.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180C90.b < 0x80 ) {
                            D_80180C90.b += 8;
                        }
                    } else {
                        if ( D_80180C90.b ) {
                            D_80180C90.b -= 8;
                        }
                    }
                }
                func_80088870( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
                func_80079FA8( ctx, move->unk_2C );
            }
        }
        if ( !live ) {
            if ( flags & 0x800 ) {
                func_80079158( 2 );
            }
            if ( ( flags & 0x2002 ) == 0x2 ) {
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
func_8017F90C

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x4, unk_2 = 6) facing along its move (func_8006C6A0, pitched by func_8006C7B8),
flat (unk_1C.vy 0); an entry without one shows its object (kind unk_1, 1); both over 16 frames.
The light D_80180C90 starts at 0x20. Step 2: each model steps its move but stays at the place
before the step and stretches to the length of the step (from its start's height,
func_8006CFF4); each object steps and shows func_800A1BB0's kind 0, 0x69 at its place every
fourth frame; both go once their frames run out. When nothing is left, the screen fades
(func_8002DC34), the record ends, takes one from D_800D3034, is freed and the colours go back.
While the record runs the camera looks at the first entry's place
================
*/
void func_8017F90C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = 6;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    model->unk_4.unk_4.vy = func_8006C6A0( entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_C.vx,
                                                           entry->unk_4.unk_1C.vz,
                                                           entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vy = 0;
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        D_80180C90.r = D_80180C90.g = D_80180C90.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
        func_80079FDC( ctx );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    prev = move->unk_2C;
                    func_8006C250( move );
                    next = move->unk_2C;
                    move->unk_2C = prev;
                    func_8006CF9C( move, &model->unk_4 );
                    prev = move->unk_1C;
                    move->unk_1C = next;
                    dy = move->unk_C.vy - move->unk_2C.vy;
                    dxz = func_8006CFF4( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( move->unk_4 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( !( move->unk_4 & 3 ) ) {
                        func_800A1BB0( ctx, 0, 0x69, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            return;
        }
        break;
    default:
        return;
    }
    func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
}

/*
================
func_8017FE20

Starts effect 0x57D five times from unit to target, four frames apart: two entries from unit's
place (plus its offset and D_800C962C) to target's place plus its offset, the first of kind
0x7A, the second of kind 0x65
================
*/
s32 func_8017FE20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x7A;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x65;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vx += D_800C962C.vx;
        entries[i].unk_4.unk_C.vy += D_800C962C.vy;
        entries[i].unk_4.unk_C.vz += D_800C962C.vz;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    for ( i = 0; i < 5; i++ ) {
        id = func_800A1C6C( ctx, 0x57D, 2, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017FFEC

Effect handler. Step 1 waits out the record's timer unk_6, then moves on; each entry with a model
turns it on (func_80078A7C, flags 0x1 and 0x4, unk_2 = 6) facing along its move (func_8006C6A0;
pitched by func_8006C7B8 less a quarter) at scale 0x1000, 0x1000, 0, over 4 frames; an entry
without one shows its object (kind unk_1, 1) over 16. Step 2: each model steps its move but stays
at the place before the step and spins (unk_1C.vz += 0xAAA); once its frames are out it shrinks
by 0x200 a frame and goes at 0. Each object steps, shows func_800A1BB0's kind 0, 0x7A at its
place every fourth frame and runs func_800A1C3C on the record target from the unit when its
frames run out. When nothing is left the record ends, takes one from D_800D3034 and is freed
================
*/
void func_8017FFEC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    UnkUnit_80071C48        *unit;
    UnkUnit_80071C48        *target;
    s32                     i;
    s32                     live;

    unit = D_8012D3F0[rec - D_800D2CDC].unk_0;
    target = D_8012D3F0[rec - D_800D2CDC].unk_4;
    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            break;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = 6;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    model->unk_4.unk_4.vy = func_8006C6A0( entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_C.vx,
                                                           entry->unk_4.unk_1C.vz,
                                                           entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz ) - 0x400;
                    model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = 0x1000;
                    model->unk_4.unk_1C.vz = 0;
                    entry->unk_4.unk_0 = 4;
                    entry->unk_4.unk_4 = 4;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    prev = move->unk_2C;
                    func_8006C250( move );
                    next = move->unk_2C;
                    move->unk_2C = prev;
                    func_8006CF9C( move, &model->unk_4 );
                    prev = move->unk_1C;
                    move->unk_1C = next;
                    // the length of the step is not used here, as in retail (the handlers that
                    // stretch the model along it use it: func_8017F90C)
                    func_8006CFF4( move );
                    move->unk_1C = prev;
                    model->unk_4.unk_1C.vz += 0xAAA;
                    if ( move->unk_4 == 0 ) {
                        model->unk_4.unk_1C.vx -= 0x200;
                        model->unk_4.unk_1C.vy -= 0x200;
                    }
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( ( move->unk_4 & 3 ) == 1 ) {
                        func_800A1BB0( ctx, 0, 0x7A, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    } else {
                        func_800A1C3C( ctx, target, unit );
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}

/*
================
func_80180490

Command callback: effect 0x57E on the first unit of the first target group, 16 entries (flags
0x2, kind 0x45) at its place plus its offset with x and z cleared, entry i on i * 4 frames,
its record's timer 8; light 0 at (0, 0, 0x4000); then up to 16 times func_8017C99C from the
place func_8006FC2C gives for unit's command (at height 0) with kinds 0x70 and 0x66, until
one of them fails
================
*/
s32 func_80180490( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    VECTOR                  pos;
    UnkGroup_80071C48       *group;
    UnkUnit_80071C48        *who;
    UnkEffect_800877E8      *effect;
    s32                     i;
    s32                     id;

    group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
    who = &group->unk_1C[group->unk_C[0]];
    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C = func_80071A8C( who )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( who ) );
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = i * 4;
    }
    id = func_800A1C6C( ctx, 0x57E, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    func_8017C5B4( 0, 0, 0x4000 );
    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &pos );
    pos.vy = 0;
    for ( i = 0; i < 16; i++ ) {
        if ( !func_8017C99C( ctx, unit, &pos, 0x70, 0x10, 0x20, 0x257424, 0x80000 ) ) {
            break;
        }
        if ( !func_8017C99C( ctx, unit, &pos, 0x66, 0x10, 0x20, 0x257424, 0x80000 ) ) {
            break;
        }
    }
    return 0;
}

/*
================
func_80180698

Effect handler. Step 1: colours every unit of every target group (func_800890F8, D_80180C68,
D_80180C88); each entry with an object shows its model (func_80078A7C, flags 0x1 and 0x8) at
its place with no scale and colour (0, 0, 8), and starts its move's unk_0 at the record's
unk_6 with phase 0. Step 2: after the entry's frames left (move unk_4), each model turns and
grows; in phase 0 unk_0 and the model's nonzero colours grow by unk_6 until 0x80 (phase 1),
then shrink by it until the model is dropped. When none is left the record ends, takes one
from D_800D3034 and the units' colours go back (func_80089394)
================
*/
void func_80180698( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    UnkGroup_80071C48       *group;
    s32                     live;
    s32                     i;
    s32                     j;
    s32                     k;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
            k = ctx->unk_50.unk_4[i];
            group = &ctx->unk_50.unk_14[k];
            for ( j = 0; j < group->unk_A; j++ ) {
                func_800890F8( func_80071AAC( &group->unk_1C[group->unk_C[j]] ), D_80180C68,
                               D_80180C88 );
            }
        }
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0;
                model->unk_1 |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = 0;
                model->unk_6C[2] = 8;
                entry->unk_4.unk_0 = rec->unk_6;
                entry->unk_4.unk_8 = 0;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_4 != 0 ) {
                    move->unk_4--;
                    live++;
                } else {
                    model->unk_4.unk_4.vy += 0x40;
                    model->unk_4.unk_1C.vx += 0x2AA;
                    model->unk_4.unk_1C.vy += 0x200;
                    model->unk_4.unk_1C.vz += 0x2AA;
                    model->unk_1 |= 0x8;
                    if ( move->unk_8 == 0 ) {
                        move->unk_0 += rec->unk_6;
                        if ( model->unk_6C[0] != 0 ) {
                            model->unk_6C[0] += rec->unk_6;
                        }
                        if ( model->unk_6C[1] != 0 ) {
                            model->unk_6C[1] += rec->unk_6;
                        }
                        if ( model->unk_6C[2] != 0 ) {
                            model->unk_6C[2] += rec->unk_6;
                        }
                        if ( move->unk_0 >= 0x80 ) {
                            if ( model->unk_6C[0] != 0 ) {
                                model->unk_6C[0] = 0x80;
                            }
                            if ( model->unk_6C[1] != 0 ) {
                                model->unk_6C[1] = 0x80;
                            }
                            if ( model->unk_6C[2] != 0 ) {
                                model->unk_6C[2] = 0x80;
                            }
                            move->unk_8 = 1;
                        }
                        live++;
                    } else {
                        move->unk_0 -= rec->unk_6;
                        if ( model->unk_6C[0] != 0 ) {
                            model->unk_6C[0] -= rec->unk_6;
                        }
                        if ( model->unk_6C[1] != 0 ) {
                            model->unk_6C[1] -= rec->unk_6;
                        }
                        if ( model->unk_6C[2] != 0 ) {
                            model->unk_6C[2] -= rec->unk_6;
                        }
                        if ( move->unk_0 <= 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 1 );
            for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                k = ctx->unk_50.unk_4[i];
            group = &ctx->unk_50.unk_14[k];
                for ( j = 0; j < group->unk_A; j++ ) {
                    func_80089394( func_80071AAC( &group->unk_1C[group->unk_C[j]] ) );
                }
            }
        }
        break;
    }
}
