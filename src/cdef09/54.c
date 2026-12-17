// 54.c -- BIN\CDEF.BIN entry 9, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef09/54.h"

#include <rand.h>

/*
================
func_8017C054

Starts effect 0x455 with no entries
================
*/
s32 func_8017C054( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    func_800A1C6C( ctx, 0x455, 0, &entry );
    return 0;
}

/*
================
func_8017C07C

Command callback: sound 5, then effect 0x456 from unit to target: one entry of kind 0x4E at
target's place plus its offset, raised by its height; the effect's timer 0x30
================
*/
s32 func_8017C07C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    func_800641E0( 5 );
    entry.unk_0 = 4;
    entry.unk_1 = 0x4E;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= func_80071AF4( target );
    entry.unk_4.unk_4 = 0;
    id = func_800A1C6C( ctx, 0x456, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x30;
        effect->unk_8[0].unk_4.unk_1C.vz = func_80071B0C( func_80071B00( target ) ) / 256;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017C1BC

Command callback
================
*/
void func_8017C1BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x20 );
    func_800A2194( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C23C

Starts effect 0x44C from unit to target: one entry of kind 0x4F from unit's place plus its
offset to target's place on the ground
================
*/
s32 func_8017C23C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x4F;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_1C.vy = 0;
    id = func_800A1C6C( ctx, 0x44C, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017C334

Starts effect 0x44D on target after time frames: one entry of kind 0x66 that falls from above
it (0x64 over its height) to a random point within its func_80071B0C reach around its place
plus its offset, on the ground; the record keeps target and arg6 in its word unk_C. kind0 and
kind1 are not read: the entry is always 4, 0x66, which is what the callers pass
================
*/
s32 func_8017C334( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   s32 kind0, s32 kind1, s32 time, s32 arg6 )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 reach;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x66;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= 0x6400 + func_80071AF4( target );
    reach = func_80071B0C( func_80071B00( target ) ) / 256;
    entry.unk_4.unk_C.vx += ( rand() % ( reach * 2 ) - reach ) << 8;
    entry.unk_4.unk_C.vz += ( rand() % ( reach * 2 ) - reach ) << 8;
    entry.unk_4.unk_1C = entry.unk_4.unk_C;
    entry.unk_4.unk_C.vy = 0;
    id = func_800A1C6C( ctx, 0x44D, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = time;
        D_8012D3F0[id].unk_C = arg6;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017C528

Starts effect 0x44E from unit to target twice: eight entries of kind 0x68 from unit's place
to target's (each plus its offset), D_800D2D30 pointed at the last one's end; each record
keeps both units, unit's height + 0x1400 (unk_C) and a random phase (unk_10), the second's
half a turn on; timers 100 and 2
================
*/
s32 func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;
    s32 phase;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x68;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        D_800D2D30 = &entries[i].unk_4.unk_1C;
    }
    phase = rand() & 0xFFF;
    for ( i = 0; i < 2; i++ ) {
        id = func_800A1C6C( ctx, 0x44E, 8, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = ( i != 0 ) ? i * 2 : 100;
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
            D_8012D3F0[id].unk_C = func_80071AF4( unit ) + 0x1400;
            D_8012D3F0[id].unk_10 = phase;
        }
        phase += 0x800;
    }
    return 0;
}

/*
================
func_8017C6E8

Command callback
================
*/
void func_8017C6E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 4, 4, 0x51, 0x51 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C764

Starts effect 0x44F from unit to target: one entry of kind 0x18 from the one's place to the
other's (each plus its offset); the effect's timer 0x80; sound 0x22
================
*/
s32 func_8017C764( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x18;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x44F, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x80;
    }
    func_800641E0( 0x22 );
    return 0;
}

/*
================
func_8017C878

Command callback
================
*/
void func_8017C878( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x22 );
    func_800A2ACC( ctx, target, 0x18, 0x18 );
}

/*
================
func_8017C8C4

Starts effect 0x450 for part n (0..7) of a series: one entry of kind kinds[n] from unit's place
to target's (each plus its offset), with a random unk_8 (-900..899) and frame count (-550..-351);
the record keeps both units, valC[n] (unk_C) and val10[n] (unk_10) and waits n * 12 frames. The
first part points D_800D2D30 at its end (a stack local: BUG, dangling once this returns)
================
*/
s32 func_8017C8C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, s32 n )
{
    UnkEffectEntry_80087A74 entry;
    // per n: the entry's kind, and the record's unk_C and unk_10
    s16                     kinds[8] = { 0x5C, 0x4A, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77 };
    s16                     valC[8]  = { 0x2D, 0x2A, 0x24, 0x27, 0x30, 0x33, 0x36, 0x39 };
    s16                     val10[8] = { 0x70, 0x79, 0x78, 0x6F, 0x7A, 0x7B, 0x7C, 0x7D };
    UnkEffect_800877E8      *effect;
    s32                     id;

    entry.unk_0 = 4;
    entry.unk_1 = kinds[n];
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    entry.unk_4.unk_8 = rand() % 1800 - 900;
    entry.unk_4.unk_0 = rand() % 200 - 550;
    id = func_800A1C6C( ctx, 0x450, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = n * 12;
        D_8012D3F0[id].unk_C = valC[n];
        D_8012D3F0[id].unk_10 = val10[n];
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    if ( n == 0 ) {
        D_800D2D30 = &entry.unk_4.unk_1C;
    }
    return 0;
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CBCC);
#ifdef NON_MATCHING
/*
================
func_8017CBCC

Command driver: step 0 lists the live party slots (when unit has no character), then picks 8
targets, each a random unit of a random group (or a random listed party slot), noted in
D_80180B3C / D_80180B5C; each target func_800705D0 finds with bit 23 is listed in D_80104458
(func_800A3060, once per unit), and func_8017C8C4 starts part i on it. Step 1, once D_800D3034
is down, runs func_80081C1C on the listed ones and func_80080EE4 on the other live ones, then
func_8004A4E4; returns 1 when done
NON_MATCHING: lane 103 draft, US 125 words (LCS), EU (cdk) 76 (was 157 / 116). From both
compilers: group is set to 4 in the party arm and stored from its register; the slot-list loop and
step 1 compute target first (target's register); EU has no party pointer (US's spilled ctx +
0x1E64 is 2.7.2's hoisted invariant). Open: both load unit->unk_100 at the end of each arm and
test it at the join (the tail written in both arms does not cross-jump: 14 calls); the registers
(EU: unit $s5, ctx $s4, count $fp, i $s3; US spills ret, count and the hoisted pointer)
================
*/
s32 func_8017CBCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32                 slots[4];
    s32                 ret;
    s32                 count;
    UnkUnit_80071C48    *target;
    s32                 i;
    s32                 group;
    s32                 slot;

    ret = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8008BC58();
        func_8007D5B8( ctx, unit );
        if ( unit->unk_4 == NULL ) {
            count = 0;
            for ( i = 0; i < ctx->unk_50.unk_14[4].unk_A; i++ ) {
                slots[count] = ctx->unk_50.unk_14[4].unk_C[i];
                target = &ctx->unk_50.unk_14[4].unk_1C[slots[count]];
                if ( target->unk_C != 0 ) {
                    count++;
                }
            }
        }
        for ( i = 0; i < 8; i++ ) {
            if ( unit->unk_4 != NULL ) {
                group = ctx->unk_50.unk_4[rand() % ctx->unk_50.unk_0];
                D_80180B3C[i] = group;
                slot = ctx->unk_50.unk_14[group].unk_C[rand() % ctx->unk_50.unk_14[group].unk_A];
                D_80180B5C[i] = slot;
                target = &ctx->unk_50.unk_14[group].unk_1C[slot];
            } else {
                group = 4;
                D_80180B3C[i] = group;
                slot = slots[rand() % count];
                D_80180B5C[i] = slot;
                target = &ctx->unk_50.unk_14[4].unk_1C[slot];
            }
            if ( !( unit->unk_100 & 0x40 ) && func_800705D0( target->unk_1D, 23 ) ) {
                func_800A3060( ctx, unit, target );
                D_80104458[i].unk_0 = unit;
                D_80104458[i].unk_4 = target;
                target->unk_100 |= 0x40;
            }
            func_8017C8C4( ctx, unit, target, i );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            for ( i = 0; i < 8; i++ ) {
                group = D_80180B3C[i];
                slot = D_80180B5C[i];
                target = &ctx->unk_50.unk_14[group].unk_1C[slot];
                if ( D_80104458[i].unk_4 != NULL ) {
                    func_80081C1C( ctx, D_80104458[i].unk_0, D_80104458[i].unk_4 );
                } else if ( target->unk_C != 0 ) {
                    func_80080EE4( ctx, group, slot );
                }
            }
            func_8004A4E4( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CFE8);
#ifdef NON_MATCHING
/*
================
func_8017CFE8

Starts effect 0x451 from unit to target: two entries of kind 0x5D from above unit (at height
0x258) to as far past target, at the same height; the record keeps both units
NON_MATCHING: scheduling wall in the loop tail. Retail loads the destination's vz only after
it stores the new vx (as if the two could alias), and fills the loop branch's delay slot with
the next iteration's first move; this build hoists the load. Tried: index form, x + (x - c)
Lane 12: from / to pointer locals (other base registers for the alias test), the indexed
entries[i] form, and to.vy copied from from.vy: no change or worse; the order is sched1's
priority, not a memory dependence
Lane 67: the vy store between vx and vz, vz before vx, every mix of x + (x - c), -c + x and
x -= c - x: 11..15 words (EU the same); x * 2 - c gives retail's word count but an sll. The
permuter's best (55) loads from.vx and from.vz into temporaries first: retail reads both from
values before to.vz
================
*/
s32 func_8017CFE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    UnkEffectEntry_80087A74 *entry;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        entry = &entries[i];
        entry->unk_0 = 2;
        entry->unk_1 = 0x5D;
        entry->unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entry->unk_4.unk_C.vy = -0x25800;
        entry->unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        entry->unk_4.unk_1C.vy = -0x25800;
        entry->unk_4.unk_1C.vx += entry->unk_4.unk_1C.vx - entry->unk_4.unk_C.vx;
        entry->unk_4.unk_1C.vz += entry->unk_4.unk_1C.vz - entry->unk_4.unk_C.vz;
    }
    id = func_800A1C6C( ctx, 0x451, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}
#endif

/*
================
func_8017D140

Starts effect 0x452 on target: two entries of kind 0x23 at its place plus its offset, 0x80
frames left, the first raised by target's height (its unk_4.unk_0 that height / 128), the
second lowered by it (and starting after as many frames)
================
*/
s32 func_8017D140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x23;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_1C.vz = func_80071B0C( func_80071B00( target ) ) / 256;
        entries[i].unk_4.unk_4 = 0x80;
        if ( i == 0 ) {
            entries[i].unk_4.unk_C.vy -= func_80071AF4( target );
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_C.vy / 128;
        } else {
            entries[i].unk_4.unk_C.vy += func_80071AF4( target );
            entries[i].unk_4.unk_0 = entries[0].unk_4.unk_0;
        }
    }
    id = func_800A1C6C( ctx, 0x452, 2, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
    }
    return 0;
}

/*
================
func_8017D2B0

Starts effect 0x453 on target: one entry of kind 0x51 at its place plus its offset, for 32
frames; the record keeps target's func_80071B0C value. Sound 5
================
*/
s32 func_8017D2B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x51;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_4 = 0x20;
    id = func_800A1C6C( ctx, 0x453, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 256;
    }
    func_800641E0( 5 );
    return 0;
}

/*
================
func_8017D398

Starts effect 0x454 from unit to target: one entry of kind 0x47 from the one's place to the
other's, both on the ground
================
*/
s32 func_8017D398( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x47;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_1C.vy = 0;
    id = func_800A1C6C( ctx, 0x454, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017D468

Command callback
================
*/
void func_8017D468( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2470( ctx, target, 7, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017D4D8

Effect handler (models that drop onto the target). Step 1: the record moves on; each entry's
model turns on (func_80078A7C, flags 0x1 and 0x4, unk_2 6) at its start, aimed along its move
(func_8006C6A0, half a turn more for a party target; pitched by func_8006C7B8) and stretched to
its length (with the unit's height, func_80071AF4) at width 0x800; its frames are 16. Step 2:
each model's end moves to a random point within the target's func_80071B0C reach around the
target's place, on the ground; the model aims and stretches again, sound 1 plays, every eighth
frame func_800A1BB0's kind 0, 0x3D shows at the end, and it goes when its frames run out. When
none is left: sound 0x1D, func_800A1C3C on the target, four func_8017C334 drops (at 0, 0x1B, 9 and
0x12 frames) and the record ends, taking one from D_800D3034
================
*/
void func_8017D4D8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     reach;
    s32                     ofs;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x4;
                model->unk_2 = 6;
                func_8006CF9C( move, &model->unk_4 );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->unk_4.unk_4.vy = func_8006C6A0( move->unk_C.vz, move->unk_C.vx,
                                                       move->unk_1C.vz, move->unk_1C.vx );
                model->unk_4.unk_4.vx = func_8006C7B8( move->unk_C.vy, move->unk_C.vz,
                                                       move->unk_1C.vy, move->unk_1C.vz );
                if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                    model->unk_4.unk_4.vy += 0x800;
                }
                dy = func_80071AF4( D_8012D3F0[rec - D_800D2CDC].unk_0 ) / 256;
                dxz = func_8006CFF4( move );
                dist = SquareRoot0( dy * dy + dxz * dxz );
                model->unk_4.unk_1C.vx = 0x800;
                model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                move->unk_4 = 16;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C = func_80071A8C( D_8012D3F0[rec - D_800D2CDC].unk_4 )->unk_2C;
                move->unk_1C.vy = 0;
                reach = func_80071B0C( func_80071B00( D_8012D3F0[rec - D_800D2CDC].unk_4 ) ) / 256;
                ofs = rand() % ( reach / 5 ) * 10 - reach;
                move->unk_1C.vx += ofs << 8;
                ofs = rand() % ( reach / 5 ) * 10 - reach;
                move->unk_1C.vz += ofs << 8;
                func_8006CF9C( move, &model->unk_4 );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->unk_4.unk_4.vy = func_8006C6A0( move->unk_C.vz, move->unk_C.vx,
                                                       move->unk_1C.vz, move->unk_1C.vx );
                model->unk_4.unk_4.vx = func_8006C7B8( move->unk_C.vy, move->unk_C.vz,
                                                       move->unk_1C.vy, move->unk_1C.vz );
                if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                    model->unk_4.unk_4.vy += 0x800;
                }
                dy = func_80071AF4( D_8012D3F0[rec - D_800D2CDC].unk_0 ) / 256;
                dxz = func_8006CFF4( move );
                dist = SquareRoot0( dy * dy + dxz * dxz );
                model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                func_800641E0( 1 );
                if ( !( move->unk_4 & 7 ) ) {
                    func_800A1BB0( ctx, 0, 0x3D, move->unk_1C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            func_800641E0( 0x1D );
            func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, D_8012D3F0[rec - D_800D2CDC].unk_0 );
            func_8017C334( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0, D_8012D3F0[rec - D_800D2CDC].unk_4,
                           4, 0x66, 0, 1 );
            func_8017C334( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0, D_8012D3F0[rec - D_800D2CDC].unk_4,
                           4, 0x66, 0x1B, 2 );
            func_8017C334( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0, D_8012D3F0[rec - D_800D2CDC].unk_4,
                           4, 0x66, 9, 3 );
            func_8017C334( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0, D_8012D3F0[rec - D_800D2CDC].unk_4,
                           4, 0x66, 0x12, 3 );
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017DD28

Effect handler. Step 1 counts the record's timer unk_6 down; for kind 1 (the effect's unk_C)
it tints the scene (func_80088728: 0x40 grey over 16 frames) and lights the target's object
(func_800890F8) with the colour matrix colours and the colour 0x40 grey, for kind 3 it fades the
screen (func_8002DC34) to blue; then the record moves on and each entry's object (one without a
model) shows (kind unk_1, 1) at its start for 16 frames. Step 2 steps each object along its move
and shows func_800A1BB0's kind 0, 0x66 at its place every fourth frame until its frames run out.
When none is left the record ends, takes one from D_800D3034 and is freed; for kind 2 the scene
and the target's light go back (func_800887AC, func_80089394)
================
*/
void func_8017DD28( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x28,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    MATRIX                  colours = { { { 0x800, 0x400, 0x200 },
                                          { 0x4000, 0x2000, 0x1000 },
                                          { 0x800, 0x400, 0x200 } },
                                        { 0, 0, 0 } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40, 0 };
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 > 0 ) {
            rec->unk_6--;
            break;
        }
        if ( D_8012D3F0[rec - D_800D2CDC].unk_C == 1 ) {
            func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
            func_800890F8( func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_4 ), colours, colour );
        }
        if ( D_8012D3F0[rec - D_800D2CDC].unk_C == 3 ) {
            func_8002DC34( 0, 0, 0xFF, 0, 0, 0xFA, 1, -1 );
        }
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_0 = 16;
                move->unk_4 = 16;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( !( move->unk_4 & 3 ) ) {
                    func_800A1BB0( ctx, 0, 0x66, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            if ( D_8012D3F0[rec - D_800D2CDC].unk_C == 2 ) {
                func_800887AC( ctx, 0x20 );
                func_80089394( func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_4 ) );
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017E194);
#ifdef NON_MATCHING
/*
================
func_8017E194

Effect handler (objects that circle the unit, gather on the target and spin in). The record's
timer unk_6 at 100 also colours the scene (0x2000 grey, then D_80180B7C, grey 0x20) and makes
the camera follow the first entry (unk_6 then counts on from 100). Step 1 waits out the timer;
then each entry's object (one without a model) shows (kind unk_1, 1) on a circle around the unit
(func_800A19B0, the turn split evenly between the entries from the effect's unk_10, radius the
unit's height / 256 + 0x32) and starts from there over 16 frames, angle 0xE0. Step 2 steps each
object (func_8006C37C); one that arrives sets out to the target's place (plus its offset) over
48 frames, its frames 0x30 + 4 * i, at its share of the turn; when all have arrived the record
moves on. Step 3 spins each object around the target by 0x100 a frame at a radius that shrinks
with its last 48 frames (from the effect's unk_C / 256), holding its centre; at the end
func_800A2194's hit and func_800A1C3C run on the target. When none is left the record ends,
takes one from D_800D3034, is freed, and (if the scene was coloured) the colours and camera
return over 32 frames
NON_MATCHING: only step 1's head differs (2 words). Retail increments unk_0 before it loads
unk_4 for the step and loads unk_4 again for the loop test; this build loads it once (CSE)
and increments after the division. A struct store between the division and the loop test
gives the reload (GCC 2.7's CSE drops struct-field loads on a struct store; case 2 reuses its
load), but then the scheduler keeps the increment after the division; all 24 orders of the
head's four statements tried. Lane 12: step 3 walks entry->unk_4.unk_8 as retail once its
fields are read through entry->unk_4 with move (set before the timer test) for func_8006C250
and after the place call, which takes &entry->unk_4; the empty last delay slot is the implicit
int (s32, R36)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017E194( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  centre;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;
    s32                     r;

    switch ( rec->unk_0 ) {
    case 1:
        live = 0;
        if ( rec->unk_6 == 100 ) {
            live = 1;
            rec->unk_6 = 0;
        }
        if ( rec->unk_6 > 0 ) {
            rec->unk_6--;
        } else {
            angle = D_8012D3F0[rec - D_800D2CDC].unk_10;
            rec->unk_0++;
            entry = rec->unk_8;
            step = 0x1000 / rec->unk_4;
            for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
                if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_8 = angle;
                    move = &entry->unk_4;
                    move->unk_0 = func_80071AF4( D_8012D3F0[rec - D_800D2CDC].unk_0 ) / 256 + 0x32;
                    func_8006CF9C( move, &obj->unk_4 );
                    func_800A19B0( move, move->unk_8, move->unk_0 );
                    move->unk_1C = move->unk_2C;
                    move->unk_0 = 16;
                    move->unk_4 = 16;
                    move->unk_8 = 0xE0;
                }
            }
        }
        if ( live ) {
            rec->unk_6 = 100;
            D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
            func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
            func_80088870( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
            func_80079FDC( ctx );
            func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        }
        break;
    case 2:
        step = 0x1000 / rec->unk_4;
        entry = rec->unk_8;
        angle = D_8012D3F0[rec - D_800D2CDC].unk_10;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C37C( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    move->unk_1C = func_80071A8C( D_8012D3F0[rec - D_800D2CDC].unk_4 )->unk_2C;
                    func_8006CEF4( &move->unk_1C, func_80071A94( D_8012D3F0[rec - D_800D2CDC].unk_4 ) );
                    move->unk_4 = i * 4 + 0x30;
                    move->unk_8 = angle;
                    move->unk_0 = 0x30;
                }
            }
        }
        if ( !live ) {
            rec->unk_0++;
        }
        if ( rec->unk_6 >= 100 ) {
            func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        }
        break;
    case 3:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( entry->unk_4.unk_4 ) {
                    if ( entry->unk_4.unk_4 <= 0x30 ) {
                        func_8006C250( move );
                        centre = entry->unk_4.unk_C;
                        entry->unk_4.unk_C = entry->unk_4.unk_2C;
                        entry->unk_4.unk_8 += 0x100;
                        r = D_8012D3F0[rec - D_800D2CDC].unk_C * entry->unk_4.unk_4 / entry->unk_4.unk_0 / 256;
                    } else {
                        entry->unk_4.unk_4--;
                        centre = entry->unk_4.unk_C;
                        r = D_8012D3F0[rec - D_800D2CDC].unk_C / 256;
                    }
                    func_8006CF9C( func_800A19B0( &entry->unk_4, entry->unk_4.unk_8, r ), &obj->unk_4 );
                    move->unk_C = centre;
                    if ( move->unk_4 > 0 ) {
                        live++;
                    } else {
                        func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 1, 2, 0x50, 0x50 );
                        func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                       D_8012D3F0[rec - D_800D2CDC].unk_0 );
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            if ( rec->unk_6 >= 100 ) {
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
            }
        } else if ( rec->unk_6 >= 100 ) {
            func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        }
        break;
    }
    if ( rec->unk_6 >= 100 ) {
        rec->unk_6++;
    }
}
#endif

/*
================
func_8017E9F0

Effect handler (spiralling objects). Step 1: the record moves on; each entry's object (one
without a model) shows (kind unk_1, 1); its move keeps 1/128 of the way from its start unk_C to
its end unk_1C as the step (unk_4, unk_0 and unk_8 for x, y and z) and is placed by
func_800A19B0 at one random angle (below 0xFFF) for all, radius 0; the scene is coloured (0x2000
grey, then D_80180B7C, grey 0x20). Step 2: while the record's timer unk_6 runs down, each object's
centre moves by the step, its angle turns by 0xC0 and its radius grows by one every other frame,
and it shows func_800A1BB0's kind 4, 0x18 at its place. When the timer is out the record ends,
takes one from D_800D3034, is freed and the colours and camera return over 32 frames. While it
runs the camera looks at the first entry
================
*/
void func_8017E9F0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        angle = rand() % 0xFFF;
        rec->unk_0++;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_4 = ( move->unk_1C.vx - move->unk_C.vx ) / 128;
                move->unk_0 = ( move->unk_1C.vy - move->unk_C.vy ) / 128;
                move->unk_8 = ( move->unk_1C.vz - move->unk_C.vz ) / 128;
                move->unk_1C.vx = angle;
                move->unk_1C.vy = 0;
                func_8006CF9C( func_800A19B0( move, move->unk_1C.vx, 0 ),
                               &obj->unk_4 );
            }
        }
        D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
        func_80079FDC( ctx );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_C.vx += move->unk_4;
                move->unk_C.vy += move->unk_0;
                move->unk_C.vz += move->unk_8;
                move->unk_1C.vx += 0xC0;
                if ( rec->unk_6 & 0x1 ) {
                    move->unk_1C.vy++;
                }
                func_8006CF9C( func_800A19B0( move, move->unk_1C.vx, move->unk_1C.vy ),
                               &obj->unk_4 );
                func_800A1BB0( ctx, 4, 0x18, move->unk_2C, 0x20 );
                if ( rec->unk_6 > 0 ) {
                    rec->unk_6--;
                    live++;
                }
            }
        }
        if ( !live ) {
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
func_8017EDA8

Effect handler for objects thrown along an arc. Step 1 waits out the record's timer unk_6, then
moves on; each entry's object (one without a model) shows (kind unk_1, 1) at its start with
scale 0x2000 and the time unk_4 at 0. Step 2 moves each object along the arc from unk_C to
unk_1C (func_800A1B10 per axis; the peak is the move's unk_8 in x, unk_0 in y and -0x226 in z),
the time counting up by 0x10 to 0x200, and shows func_800A1BB0's kind 0, the effect's unk_C,
at its place every 48. When no object is still flying, sound 0x1D, func_800A2194's hit and
func_800A1C3C on the target, and the record ends, takes one from D_800D3034 and is freed
================
*/
void func_8017EDA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 > 0 ) {
            rec->unk_6--;
            break;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_2C = move->unk_C;
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_4 = 0;
                obj->unk_50.unk_20.vx = 0x2000;
                obj->unk_50.unk_20.vy = 0x2000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_2C.vx = func_800A1B10( move->unk_C.vx / 256, move->unk_8,
                                                 move->unk_1C.vx / 256, move->unk_4 ) << 8;
                move->unk_2C.vy = func_800A1B10( move->unk_C.vy / 256, move->unk_0,
                                                 move->unk_1C.vy / 256, move->unk_4 ) << 8;
                move->unk_2C.vz = func_800A1B10( move->unk_C.vz / 256, -0x226,
                                                 move->unk_1C.vz / 256, move->unk_4 ) << 8;
                func_8006CF9C( move, &obj->unk_4 );
                if ( move->unk_4 % 48 == 0 ) {
                    func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 < 0x200 ) {
                    live++;
                }
                move->unk_4 += 0x10;
            }
        }
        if ( !live ) {
            func_800641E0( 0x1D );
            func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 1, 2,
                           D_8012D3F0[rec - D_800D2CDC].unk_10, D_8012D3F0[rec - D_800D2CDC].unk_10 );
            func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, D_8012D3F0[rec - D_800D2CDC].unk_0 );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}

/*
================
func_8017F1B8

Effect handler, as cdef05 func_8017D4C0: step 1 shows each entry's model (func_80078A7C, flag
0x1), placed, at height scale 0x2000, as a 64-frame move. Step 2 steps and places each model;
entry 0 shows func_800A1BB0's kind 0, 0x67 (and four frames later 0x5A) at its place on the
ground every eight frames and picks a random y angle, each later entry turning a quarter more;
at 32 frames left entry 0 plays sound 0x1C and hits the record's target (func_800A2194,
func_800A1C3C). A model whose frames run out is dropped; the record ends when no entry is left,
and takes one from D_800D3034
================
*/
void func_8017F1B8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;  // BUG: set by entry 0 only; unset if entry 0 is not shown

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                entry->unk_4.unk_0 = 0x40;
                entry->unk_4.unk_4 = 0x40;
                model->unk_4.unk_1C.vy = 0x2000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006CF9C( move, &model->unk_4 );
                if ( i == 0 ) {
                    if ( !( entry->unk_4.unk_4 & 7 ) ) {
                        entry->unk_4.unk_2C.vy = 0;
                        func_800A1BB0( ctx, 0, 0x67, entry->unk_4.unk_2C, 0x7D00 );
                    }
                    if ( ( entry->unk_4.unk_4 & 7 ) == 4 ) {
                        entry->unk_4.unk_2C.vy = 0;
                        func_800A1BB0( ctx, 0, 0x5A, entry->unk_4.unk_2C, 0x7D00 );
                    }
                    angle = rand() & 0xFFF;
                } else {
                    angle += 0x400;
                }
                model->unk_4.unk_4.vy = angle;
                if ( entry->unk_4.unk_4 > 0 ) {
                    if ( entry->unk_4.unk_4 == 0x20 && i == 0 ) {
                        func_800641E0( 0x1C );
                        func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 3, 2,
                                       0x6D, 0x6D );
                        func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                       D_8012D3F0[rec - D_800D2CDC].unk_0 );
                    }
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

/*
================
func_8017F53C

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place, at angle i * ( 0x1000 / n + 0x800 ) and its radius (unk_1C.vz,
func_800A1918). Step 2: the first entry turns by 0x80 a frame and rises by its unk_0, the others
turn back and sink; every other frame each shows func_800A1BB0's kind 0, 0x23 at its place; the
record ends when every entry's frames are out, takes one from D_800D3034 and is freed
(func_800A189C)
================
*/
void func_8017F53C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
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
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step, angle += 0x800 ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( i == 0 ) {
                    entry->unk_4.unk_2C.vy -= entry->unk_4.unk_0;
                    entry->unk_4.unk_1C.vy += 0x80;
                } else {
                    entry->unk_4.unk_2C.vy += entry->unk_4.unk_0;
                    entry->unk_4.unk_1C.vy -= 0x80;
                }
                func_8006CF9C( func_800A1918( &entry->unk_4, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                if ( move->unk_4 & 1 ) {
                    func_800A1BB0( ctx, 0, 0x23, entry->unk_4.unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
                    live++;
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
func_8017F7CC

Effect handler. Step 1: each model entry, on its first frame (32 frames left), shows its model
black, scaled by the record's D_8012D3F0 word unk_C (in 1/60 steps; a quarter of it in height,
a 32nd kept as the entry's shrink step); it places the model and brightens it by 4 a frame,
and when the delay runs out moves the record on with 8 frames left. Step 2: each model
shrinks by its step until its frames run out, then is dropped; the record ends when no entry
is left, and takes one from D_800D3034
================
*/
void func_8017F7CC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     scale;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_4 == 0x20 ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    scale = ( D_8012D3F0[rec - D_800D2CDC].unk_C << 12 ) / 60;
                    move->unk_8 = scale / 32;
                    model->unk_4.unk_1C.vx = scale;
                    model->unk_4.unk_1C.vy = scale / 4;
                    model->unk_4.unk_1C.vz = scale;
                    model->unk_6C[0] = 0;
                    model->unk_6C[1] = 0;
                    model->unk_6C[2] = 0;
                }
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
                    model->unk_1 |= 0x8;
                    model->unk_6C[0] += 4;
                    model->unk_6C[1] += 4;
                    model->unk_6C[2] += 4;
                } else {
                    rec->unk_0++;
                    move->unk_4 = 8;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006CF9C( move, &model->unk_4 );
                // RULE-EXCEPTION: R30, scale is also the shrink step here: retail keeps both in
                // one register (as cdef08 func_8017EDDC)
                scale = move->unk_8;
                model->unk_4.unk_1C.vx -= scale;
                model->unk_4.unk_1C.vz -= scale;
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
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

/*
================
func_8017FAEC

Effect handler. Step 1: the record moves on; each entry's model shows (func_80078A7C, flags 0x1,
0x4, model 2) at its place with no scale and colour 0x40, its move 0x40 frames long; the light
D_80180B7C starts at 0x20 and the camera looks at the first entry's end, raised to 0x3200.
Step 2: each model spins by 0x400 and grows by 0x10 a frame along its move, its end jittering
up to 5 units on x and z; on even frames func_800A1BB0's kind 0, 0x47 shows there, and a move
that runs out starts again from its end; when none is left the record moves on. Step 3: each
model spins, grows by 0x60 up to 0x1000 and its end jitters up to 15 units around the start; on
even frames kind 0, 0x67 shows there; its frames count down and restart at 0x20; when none is
left the record moves on. Step 4: the same, while the colour fades by 2 a frame and each entry
goes when its frames run out; when none is left the record ends, takes one from D_800D3034 and
sets the colours and view back. Steps 3 and 4 keep the camera on the first entry's start
================
*/
void func_8017FAEC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // BUG: its end is set on the even frames of steps 2 and 3 (retail stores to sp+0x54 and
    // jitters sp+0x50/0x58 uninitialised) and never read; the spawn it was set up for is not
    // there (func_800A1BB0 gets the entry's end)
    UnkEffectEntry_80087A74 burst;
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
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
                model->unk_1 |= 0x4;
                model->unk_2 = 2;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                entry->unk_4.unk_4 = entry->unk_4.unk_0 = 0x40;
                model->unk_4.unk_1C.vx = 0;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vz = 0;
                model->unk_6C[0] = 0x40;
                model->unk_6C[1] = 0x40;
                model->unk_6C[2] = 0x40;
            }
        }
        D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
        func_80079FDC( ctx );
        rec->unk_8[0].unk_4.unk_2C.vy = 0x3200;
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                model->unk_4.unk_4.vy += 0x400;
                model->unk_4.unk_1C.vx += 0x10;
                model->unk_4.unk_1C.vy += 0x10;
                model->unk_4.unk_1C.vz += 0x10;
                func_8006C250( move );
                pos = move->unk_2C;
                move->unk_2C.vx += ( rand() % 10 - 5 ) << 8;
                move->unk_2C.vz += ( rand() % 10 - 5 ) << 8;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_1 |= 0x8;
                if ( !( move->unk_4 & 0x1 ) ) {
                    burst.unk_4.unk_2C.vy = 0;
                    func_800A1BB0( ctx, 0, 0x47, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    move->unk_4 = 0x40;
                    move->unk_C = move->unk_2C;
                }
            }
        }
        if ( !live ) {
            rec->unk_0++;
        }
        pos.vy = 0;
        func_80079FA8( ctx, pos );
        break;
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vy += 0x400;
                if ( model->unk_4.unk_1C.vx < 0x1000 ) {
                    model->unk_4.unk_1C.vx += 0x60;
                    model->unk_4.unk_1C.vy += 0x60;
                    model->unk_4.unk_1C.vz += 0x60;
                }
                entry->unk_4.unk_2C.vx = entry->unk_4.unk_C.vx + ( ( rand() % 30 - 15 ) << 8 );
                entry->unk_4.unk_2C.vz = entry->unk_4.unk_C.vz + ( ( rand() % 30 - 15 ) << 8 );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_1 |= 0x8;
                if ( !( entry->unk_4.unk_4 & 0x1 ) ) {
                    burst.unk_4.unk_2C.vy = 0;
                    burst.unk_4.unk_2C.vx += ( rand() % 6 - 3 ) * 10 << 8;
                    burst.unk_4.unk_2C.vz += ( rand() % 6 - 3 ) * 10 << 8;
                    func_800A1BB0( ctx, 0, 0x67, entry->unk_4.unk_2C, 0x7D00 );
                }
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    live++;
                } else {
                    entry->unk_4.unk_4 = 0x20;
                }
            }
        }
        if ( !live ) {
            rec->unk_0++;
        }
        rec->unk_8[0].unk_4.unk_C.vy = 0;
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_C );
        break;
    case 4:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vy += 0x400;
                entry->unk_4.unk_2C.vx = entry->unk_4.unk_C.vx + ( ( rand() % 30 - 15 ) << 8 );
                entry->unk_4.unk_2C.vz = entry->unk_4.unk_C.vz + ( ( rand() % 30 - 15 ) << 8 );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_1 |= 0x8;
                model->unk_6C[0] -= 2;
                model->unk_6C[1] -= 2;
                model->unk_6C[2] -= 2;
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
            rec->unk_0 = 0;
            D_800D3034--;
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        } else {
            rec->unk_8[0].unk_4.unk_C.vy = 0;
            func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_C );
        }
        break;
    }
}

/*
================
func_801803AC

Lays out a part's 128 lines as a ring: each line from radius D_80180BB0[0] (grey 0x60) out to
radius D_80180BB0[1] (black), at angle i * 0x20, in the plane z = 0
================
*/
void func_801803AC( UnkPartData_80078DB0 *line )
{
    s32 i;
    s32 angle;

    angle = 0;
    i = 0;
    while ( i < 128 ) {
        line->unk_4.vx = rcos( angle ) * D_80180BB0[0] / 4096;
        line->unk_4.vy = rsin( angle ) * D_80180BB0[0] / 4096;
        line->unk_4.vz = 0;
        line->unk_10.vx = rcos( angle ) * D_80180BB0[1] / 4096;
        line->unk_10.vy = rsin( angle ) * D_80180BB0[1] / 4096;
        line->unk_10.vz = 0;
        line->unk_0.r = 0x60;
        line->unk_0.g = 0x60;
        line->unk_0.b = 0x60;
        line->unk_C.r = 0;
        line->unk_C.g = 0;
        line->unk_C.b = 0;
        i++;
        angle += 0x20;
        line++;
    }
}

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_801804EC);
#ifdef NON_MATCHING
/*
================
func_801804EC

Effect handler. Step 1: sets up the ring of 128 lines (part 0x80, kind 9) at radius 0, fades
the colour by -0x50, darkens the scene and turns the view from the camera target to D_80180B80
over 0x80 frames. Step 2 widens the outer radius by 16 a frame and step 3 the inner one by 8,
each to 200; then the part is dropped. Step 4 restores the colours and view, frees the parts
and takes one from D_800D3034
NON_MATCHING: steps 2 and 3, 56 words (lane 10: a radius pointer and a return in each
step give retail's per-step exits, a1 for the radius and a2 for the step's copy). Left: retail
loads D_800D2C44 into $v1 and keeps the radius pointer in $a3 (step 2) / $a2 (step 3), this
build $v0 and $v1, so its two call tails cross-jump into one. Earlier: the line hoisted or not,
both branch orders, a radius value local
Lane 12: steps 2 and 3 as one static inline helper that reports a full radius: worse (2.7
does not fold the inlined flag, 9 words more)
Lane 67: the radii read directly (no pointer) and line declared per case: EU 26 -> 5 words,
US residue 29 -> 20 (only step 2 left). Retail gives step 2's line $a0 before the copy of
rec->unk_0 ($a2); here the copy wins. The permuter's 30 and 60 both wrap the else arm or its
call in do { } while ( 0 ) (loop depth weights line's references): fake
================
*/
s32 func_801804EC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    switch ( rec->unk_0 ) {
    case 1: {
        UnkPartData_80078DB0 *line;

        rec->unk_0++;
        line = func_80078DB0( 0, 0x80, 9, 1 )->unk_54;
        D_80180BB0[0] = 0;
        D_80180BB0[1] = 0;
        func_801803AC( line );
        func_80088728( ctx, -0x50, -0x50, -0x50, 0, 1 );
        setVector( &D_80180B80, 0, -0x1400, 0x3C00 );
        func_80088870( ctx, 0x4000, 0x4000, 0x4000, 0, 0, 2 );
        func_80088870( ctx, 0x40, 0x40, 0x40, 0, 0, 4 );
        func_80079FF8( ctx, 0x80, ctx->unk_7024.unk_24[1].unk_2C, D_80180B80 );
        break;
    }
    case 2: {
        UnkPartData_80078DB0 *line = D_800D2C44->unk_54;

        if ( D_80180BB0[1] >= 200 ) {
            rec->unk_0++;
        } else {
            D_80180BB0[1] += 16;
            func_801803AC( line );
            return 0;
        }
        break;
    }
    case 3: {
        UnkPartData_80078DB0 *line = D_800D2C44->unk_54;

        if ( D_80180BB0[0] >= 200 ) {
            D_800D2C44->unk_0 = 0;
            rec->unk_0++;
        } else {
            D_80180BB0[0] += 8;
            func_801803AC( line );
            return 0;
        }
        break;
    }
    case 4:
        func_800887AC( ctx, 8 );
        func_800889E8( ctx, 0x20, 6 );
        func_80079FE4( ctx, 0x20 );
        func_80078D84();
        rec->unk_0 = 0;
        D_800D3034--;
        break;
    }
    return 0;
}
#endif

/*
================
func_8018074C

Effect handler (the template of cdef08 func_8017F2B8). Step 1: the record moves on; each entry's
object (one without a model) shows (kind unk_1, 1) on a circle around its place at the radius of
the first entry's unk_1C.vz, the turn split evenly between the entries from 0x400 (0xC00 for an
enemy target), which also sets the effect's end angle unk_C one turn on; the scene is coloured
(0x2000 grey, then D_80180B7C, grey 0x20). Later steps: once each object's model is drawn, it
turns on by 0x100 a frame and shows func_800A1BB0's kind 0, the record's unk_6, until it reaches
the end angle. When none is left the record ends, takes one from D_800D3034, is freed and the
colours and camera return over 32 frames. While it runs the camera looks at the first entry
================
*/
void func_8018074C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;

    if ( rec->unk_0 == 1 ) {
        entry = rec->unk_8;
        rec->unk_0++;
        step = 0x1000 / rec->unk_4;
        angle = 0x400;
        if ( !D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
            angle = 0xC00;
        }
        D_8012D3F0[rec - D_800D2CDC].unk_C = angle + 0x1000;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        D_80180B7C.r = D_80180B7C.g = D_80180B7C.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_80180B7C.r, D_80180B7C.g, D_80180B7C.b, 0, 0, 4 );
        func_80079FDC( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                obj = &D_800D2C60[entry->unk_2];
                if ( obj->unk_50.unk_16 ) {
                    entry->unk_4.unk_1C.vy += 0x100;
                    if ( entry->unk_4.unk_1C.vy < D_8012D3F0[rec - D_800D2CDC].unk_C ) {
                        func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                                      entry->unk_4.unk_1C.vz ),
                                       &obj->unk_4 );
                        live++;
                        func_800A1BB0( ctx, 0, rec->unk_6, entry->unk_4.unk_2C, 0x7D00 );
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            return;
        }
    }
    func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
}
