// 70.c -- BIN\CDEF.BIN entry 0, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef00/70.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C070

The spawner: starts D_80180548.unk_5 effect records of kind unk_18, each of unk_4 entries
(unk_6, unk_7) moving from unit's place to target's (plus their offsets and, with flags
0x10000000 / 0x20000000, unk_14 / unk_16 times their heights), or with flags 0x01000000 from
*unk_1C to *unk_20; flags 0x02000000 scatter the end, 0x40000000 stagger the frames left (unk_8
+ unk_9 * i + a random part); each record's timer is unk_B (times the entry count with flag
0x80000000), its D_8012D3F0 record gets unit, target, flags, unk_C and unk_10, and flags
0x04000000 / 0x08000000 set its models' turn (D_801804E0) and scale (D_801804D0). Returns 0 if
a record could not be started, else 1
================
*/
s32 func_8017C070( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkEffect_800877E8      *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80180548.unk_4; i++ ) {
        entries[i].unk_0 = D_80180548.unk_6;
        entries[i].unk_1 = D_80180548.unk_7;
        if ( !( D_80180548.unk_0 & 0x1000000 ) ) {
            entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            if ( D_80180548.unk_0 & 0x10000000 ) {
                entries[i].unk_4.unk_C.vy += func_80071AF4( unit ) * D_80180548.unk_14;
            }
            if ( D_80180548.unk_0 & 0x20000000 ) {
                entries[i].unk_4.unk_1C.vy += func_80071AF4( target ) * D_80180548.unk_16;
            }
        } else {
            entries[i].unk_4.unk_C = *D_80180548.unk_1C;
            entries[i].unk_4.unk_1C = *D_80180548.unk_20;
            entries[i].unk_4.unk_2C = *D_80180548.unk_1C;
        }
        if ( D_80180548.unk_0 & 0x2000000 ) {
            entries[i].unk_4.unk_1C.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].unk_4.unk_1C.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80180548.unk_0 & 0x40000000 ) {
            entries[i].unk_4.unk_4 = D_80180548.unk_8 + D_80180548.unk_9 * i +
                                 rand() % ( D_80180548.unk_9 >> 2 );
        } else {
            entries[i].unk_4.unk_4 = D_80180548.unk_9;
        }
        entries[i].unk_4.unk_0 = D_80180548.unk_8;
        entries[i].unk_4.unk_8 = D_80180548.unk_A;
    }
    for ( j = 0; j < D_80180548.unk_5; j++ ) {
        id = func_800A1C6C( ctx, D_80180548.unk_18, D_80180548.unk_4, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            if ( D_80180548.unk_0 & 0x80000000 ) {
                effect->unk_6 = D_80180548.unk_B * i;
            } else {
                effect->unk_6 = D_80180548.unk_B;
            }
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            D_8012D3F0[id].unk_8 = D_80180548.unk_0;
            D_8012D3F0[id].unk_C = D_80180548.unk_C;
            D_8012D3F0[id].unk_10 = D_80180548.unk_10;
            entry = effect->unk_8;
            if ( D_80180548.unk_0 & 0xC000000 ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->unk_4; j++, entry++ ) {
                    if ( func_800A1778( entry, &model, &obj ) ) {
                        if ( D_80180548.unk_0 & 0x4000000 ) {
                            model->unk_4.unk_4.vx = D_801804E0.vx;
                            model->unk_4.unk_4.vy = D_801804E0.vy;
                            model->unk_4.unk_4.vz = D_801804E0.vz;
                        }
                        if ( D_80180548.unk_0 & 0x8000000 ) {
                            model->unk_4.unk_1C.vx = D_801804D0.vx;
                            model->unk_4.unk_1C.vy = D_801804D0.vy;
                            model->unk_4.unk_1C.vz = D_801804D0.vz;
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
NON_MATCHING: exact in US and in EU (cdk) as written (lane 103), parked on a user decision.
Retail copies who to $v0 in the from/to arm and steps it there; GCC 2.7 keeps that copy only
if who is overwritten in the arm before the stores (CSE then makes pos the class leader), and
both compilers also need target set in both arms. EU shows the same shape: who in $v1, target
in $a1, the else arm copying it: lane 11 found this form for US, EU now confirms it. Not exact in
either compiler: without `who = NULL` (13 / 11 words), target only after the if, `target = NULL`
with no write to who, an inline helper (an unmodified parameter is passed through, a walked one
folds back), walking who itself. Exact in both: `who = NULL` before the stores, read back by
`target = who` (here) or `target = who = NULL` (who then never read). EU stores unk_0 first,
US cannot tell. Open question for the user: is `pos = who; who = NULL;` read back through target
real source? Same function: cdef01 func_8017C7F8; same shape: func_8017C8AC, cdef01
func_8017C8C8 (all four exact US+EU), cdef02 func_8017CAAC, cdef03 func_8017CB70
================
*/
void func_8017C7DC( UnkCtx_80071C48 *ctx, void *who, s32 arg2, s32 flags )
{
    UnkUnit_80071C48 *target;
    VECTOR           *pos;

    if ( flags & 0x1000000 ) {
        pos = who;
        who = NULL;
        D_80180548.unk_1C = &pos[0];
        D_80180548.unk_20 = &pos[1];
        target = who;
    } else {
        target = who;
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
NON_MATCHING: exact in US and in EU (cdk) as written; parked as func_8017C7DC
================
*/
static inline UnkUnit_80071C48 *func_8017C8AC_target( void *who, s32 flags )
{
    if ( flags & 0x1000000 ) {
        D_80180548.unk_1C = (VECTOR *)who;
        D_80180548.unk_20 = (VECTOR *)who + 1;
        return NULL;
    }
    return who;
}

static inline void func_8017C8AC_path( VECTOR *pos )
{
    D_80180548.unk_1C = pos++;
    D_80180548.unk_20 = pos;
}

void func_8017C8AC( UnkCtx_80071C48 *ctx, void *who, s32 flags, s32 arg3, s32 arg4 )
{
    UnkUnit_80071C48 *target;
    VECTOR           *pos;

    if ( flags & 0x1000000 ) {
        pos = who;
        who = NULL;
        D_80180548.unk_1C = &pos[0];
        D_80180548.unk_20 = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180548.unk_0 = flags;
    D_80180548.unk_18 = 0x385;
    D_80180548.unk_6 = 2;
    D_80180548.unk_7 = 0x5F;
    D_80180548.unk_4 = 1;
    D_80180548.unk_5 = 1;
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

/*
================
func_8017C980

Spawns effect 0x386 from pos[0] to pos[1]; returns the spawner's result (cdef01's
func_80180490 tests it, and retail leaves $v0 alone after the call). cdef01's func_8017C99C is
the same function (effect 0x57A)
================
*/
s32 func_8017C980( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, VECTOR *pos, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 flags )
{
    D_80180548.unk_18 = 0x386;
    D_80180548.unk_6 = 0;
    D_80180548.unk_7 = arg3;
    D_80180548.unk_5 = 1;
    D_80180548.unk_1C = pos;
    D_80180548.unk_20 = pos + 1;
    D_80180548.unk_C = 0;
    D_80180548.unk_B = 0;
    D_80180548.unk_14 = 0;
    D_80180548.unk_16 = 0;
    D_80180548.unk_0 = flags | 0x1000001;
    D_80180548.unk_4 = arg4;
    D_80180548.unk_9 = arg5;
    D_80180548.unk_8 = arg5;
    D_80180548.unk_10 = arg6;
    return func_8017C070( ctx, unit, unit );
}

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

/*
================
func_8017CC70

Shows func_800A1BB0's kind 4, 0x49 for 0x46 frames at unit's place plus its offset and
D_800C962C
================
*/
void func_8017CC70( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entry;
    // EU (cdk) keeps the same 0x20 above entry (make eucheck: source); func_8017CA40 and
    // func_8017CD4C use their pos[2]. R36: declared, unused
    VECTOR                  pos[2];

    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vx += D_800C962C.vx;
    entry.unk_4.unk_C.vy += D_800C962C.vy;
    entry.unk_4.unk_C.vz += D_800C962C.vz;
    func_800A1BB0( ctx, 4, 0x49, entry.unk_4.unk_C, 0x46 );
}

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

Effect handler. Step 1, after the record's delay: with flag 0x4 colours the unit's object
(func_800890F8, D_801804A8, D_801804C8); each entry with an object turns on its model
(func_80078A7C, flag 0x1 sets its bit 0x1), the first sets the colour D_801804CC to the
record's D_8012D3F0 word unk_10 in red, and the last moves the record on; with flag 0x2 the
screen fades from grey, the light goes to D_801804CC and the camera looks at the last entry.
Step 2: each entry places its model; on the first the colour's nonzero parts below 0x80 grow by
unk_10; once D_800D3034 is down to 1 the models are dropped, the record ends and the colours
go back
cdef01 func_8017DBC8 is the same function
================
*/
void func_8017DCDC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps 16 bytes below model (make eucheck: the frame matches EU's with it; the
    // rest of the US gap is 2.7.2's own); a VECTOR, as the place its sibling func_8017D7F0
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
            func_800890F8( func_80071AAC( unit ), D_801804A8, D_801804C8 );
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
                    D_801804CC.r = step;
                    D_801804CC.g = 0;
                    D_801804CC.b = 0;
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
            func_80088870( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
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
                    if ( D_801804CC.r != 0 && D_801804CC.r < 0x80 ) {
                        D_801804CC.r += step;
                    }
                    if ( D_801804CC.g != 0 && D_801804CC.g < 0x80 ) {
                        D_801804CC.g += step;
                    }
                    if ( D_801804CC.b != 0 && D_801804CC.b < 0x80 ) {
                        D_801804CC.b += step;
                    }
                }
                if ( D_800D3034 == 1 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( ( flags & 0x2 ) && move != NULL ) {
            func_80088870( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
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

/*
================
func_8017E4E0

Effect handler. Step 1, after the record's delay: shows each entry's object, its frames left
its count plus its index, and the last entry moves the record on. Step 2: each entry counts
down; once under its count it shows its object (and runs func_8017E1FC) on the first frame,
moves (func_8017C6DC) and places it, and drops it when its frames or the object's unk_66 run
out. The record ends when no entry is left, and takes one from D_800D3034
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
                        if ( entry->unk_4.unk_4 <= 0 || !obj->unk_50.unk_16 ) {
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
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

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

/*
================
func_8017ED20

Entry step for a two-entry swing between unit and target (dx, dy: target's func_80071AE8 and
func_80071AF4 offsets), white in colour slot 7 (flags 0x4, 0x8). Step 1 starts each entry at
unit's place plus its offset over 8 frames; step 2 moves it to unit's side (+/- unit's
func_80071AE8, raised by its func_80071AF4) over 32 frames; step 3 aims at target's side over
16 frames (21, 24 frames left); steps 4 to 6 swing between target's sides crosswise in 13-frame
legs, step 4 and step 6 with sound 0x1E and func_800A1C3C on target, setting bit 0x400 of the
record's flags (step 5 clears it), and step 6 goes back to step 4 while func_8009D960 hits and
D_8012D860[0] (counted up) is below 9; step 7 returns to unit's side; step 8 starts again from
unit's place (8 or 11 frames left); step 9 drops the entry. The last entry moves the record on
(steps 1 and 8 also set bit 0x80 of the flags, step 3 clears it). The model is placed half a
turn round (func_8017D2EC) every frame. Returns 1 while the entry lives
================
*/
s32 func_8017ED20( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    UnkMove_8006C250 *move;
    s32 dx;
    s32 dy;
    s32 live;

    move = &entry->unk_4;
    dx = func_80071AE8( target );
    dy = func_80071AF4( target );
    switch ( rec->unk_0 ) {
    case 1:
        move->unk_0 = 8;
        move->unk_4 = 8;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &move->unk_C, func_80071AA4( unit ) );
        model->unk_2 = 7;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_1 |= 0xC;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        live = 1;
        move->unk_0 = 0x20;
        move->unk_4 = 0x20;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &move->unk_C, func_80071AA4( unit ) );
        if ( i == 0 ) {
            move->unk_C.vx += func_80071AE8( unit );
            move->unk_C.vy -= func_80071AF4( unit );
        } else {
            move->unk_C.vx -= func_80071AE8( unit );
            move->unk_C.vy -= func_80071AF4( unit );
        }
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    case 3:
        live = 1;
        move->unk_0 = 0x10;
        move->unk_4 = i * 3 + 0x15;
        move->unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &move->unk_1C, func_80071A94( target ) );
        if ( i == 0 ) {
            move->unk_1C.vx -= dx;
            move->unk_1C.vy -= dy;
            move->unk_1C.vz -= dx;
        } else {
            move->unk_1C.vx += dx;
            move->unk_1C.vy -= dy;
            move->unk_1C.vz += dx;
        }
        if ( i == rec->unk_4 - 1 ) {
            *flags &= ~0x80;
            rec->unk_0++;
        }
        break;
    case 4:
        live = 1;
        move->unk_0 = 5;
        move->unk_4 = 0xD;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &move->unk_1C, func_80071A94( target ) );
        if ( i == 0 ) {
            move->unk_1C.vx += dx;
            move->unk_1C.vy += dy;
            move->unk_1C.vz += dx;
        } else {
            move->unk_1C.vx -= dx;
            move->unk_1C.vy += dy;
            move->unk_1C.vz -= dx;
        }
        if ( i == rec->unk_4 - 1 ) {
            func_800641E0( 0x1E );
            func_800A1C3C( ctx, target, unit );
            *flags |= 0x400;
            rec->unk_0++;
        }
        break;
    case 5:
        live = 1;
        move->unk_0 = 5;
        move->unk_4 = 0xD;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &move->unk_1C, func_80071A94( target ) );
        if ( i == 0 ) {
            move->unk_1C.vx -= dx;
            move->unk_1C.vy -= dy;
            move->unk_1C.vz += dx;
        } else {
            move->unk_1C.vx += dx;
            move->unk_1C.vy -= dy;
            move->unk_1C.vz -= dx;
        }
        if ( i == rec->unk_4 - 1 ) {
            *flags &= ~0x400;
            rec->unk_0++;
        }
        break;
    case 6:
        live = 1;
        move->unk_0 = 5;
        move->unk_4 = 0xD;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &move->unk_1C, func_80071A94( target ) );
        if ( i == 0 ) {
            move->unk_1C.vx += dx;
            move->unk_1C.vy += dy;
            move->unk_1C.vz -= dx;
        } else {
            move->unk_1C.vx -= dx;
            move->unk_1C.vy += dy;
            move->unk_1C.vz += dx;
        }
        if ( i == rec->unk_4 - 1 ) {
            func_800641E0( 0x1E );
            func_800A1C3C( ctx, target, unit );
            *flags |= 0x400;
            if ( func_8009D960( ctx, 100, 50 ) && D_8012D860[0] < 9 ) {
                D_8012D860[0]++;
                rec->unk_0 = 4;
            } else {
                rec->unk_0++;
            }
        }
        break;
    case 7:
        live = 1;
        move->unk_0 = 0x10;
        move->unk_4 = 0x18;
        move->unk_C = move->unk_1C;
        move->unk_1C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &move->unk_1C, func_80071AA4( unit ) );
        if ( i == 0 ) {
            move->unk_1C.vx += func_80071AE8( unit );
            move->unk_1C.vy -= func_80071AF4( unit );
        } else {
            move->unk_1C.vx -= func_80071AE8( unit );
            move->unk_1C.vy -= func_80071AF4( unit );
        }
        if ( i == rec->unk_4 - 1 ) {
            *flags &= ~0x400;
            rec->unk_0++;
        }
        break;
    case 8:
        move->unk_0 = 8;
        move->unk_4 = ( i ^ 1 ) * 3 + 8;
        move->unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &move->unk_C, func_80071AA4( unit ) );
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 9:
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        live = 0;
        break;
    }
    func_8017D2EC( entry, model, 0x800, 0x800, 0 );
    return live;
}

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

/*
================
func_8017FAF4

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0-5; mode 5 places its model with func_8017D4B0 and sets bit 0x80 of the record's
flags at the last entry, and ends like mode 0), func_8017C6DC as the plain step and the light
D_801804CC
================
*/
void func_8017FAF4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_8018056C++;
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
                func_8017D2EC( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
                break;
            case 1:
                live += func_8017ED20( ctx, rec, i, entry, model );
                break;
            case 2:
                live += func_8017F7A0( ctx, rec, i, entry, model );
                break;
            case 3:
                live += func_8017E758( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017EA28( ctx, rec, i, entry, model );
                break;
            case 5:
                func_8017D4B0( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    D_8012D3F0[rec - D_800D2CDC].unk_8 |= 0x80;
                    rec->unk_0++;
                }
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 && !( flags & 0x1000 ) ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_801804CC.r < 0x80 ) {
                            D_801804CC.r += 8;
                        }
                    } else {
                        if ( D_801804CC.r ) {
                            D_801804CC.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_801804CC.g < 0x80 ) {
                            D_801804CC.g += 8;
                        }
                    } else {
                        if ( D_801804CC.g ) {
                            D_801804CC.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_801804CC.b < 0x80 ) {
                            D_801804CC.b += 8;
                        }
                    } else {
                        if ( D_801804CC.b ) {
                            D_801804CC.b -= 8;
                        }
                    }
                } else {
                    D_801804CC.r = D_801804CC.g = D_801804CC.b = 0x20;
                }
                func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                func_80088870( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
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
                    func_8017F4D8( rec, i, entry, model );
                    break;
                case 2:
                    func_8017F940( rec, i, entry, model );
                    break;
                case 3:
                    func_8017E9D8( rec, i, entry, model );
                    break;
                case 4:
                    func_8017EB90( ctx, rec, i, entry, model );
                    break;
                case 5:
                    func_8017C6DC( move );
                    func_8017D4B0( entry, model, 0, 0, 0 );
                    break;
                }
            } else {
                func_8017C6DC( move );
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
                case 1:
                    live += func_8017ED20( ctx, rec, i, entry, model );
                    break;
                case 2:
                    live += func_8017F7A0( ctx, rec, i, entry, model );
                    break;
                case 3:
                    live += func_8017E758( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017EA28( ctx, rec, i, entry, model );
                    break;
                case 0:
                case 5:
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_801804CC.r < 0x80 ) {
                            D_801804CC.r += 8;
                        }
                    } else {
                        if ( D_801804CC.r ) {
                            D_801804CC.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_801804CC.g < 0x80 ) {
                            D_801804CC.g += 8;
                        }
                    } else {
                        if ( D_801804CC.g ) {
                            D_801804CC.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_801804CC.b < 0x80 ) {
                            D_801804CC.b += 8;
                        }
                    } else {
                        if ( D_801804CC.b ) {
                            D_801804CC.b -= 8;
                        }
                    }
                }
                func_80088870( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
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

