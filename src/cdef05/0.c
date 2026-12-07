// 0.c -- BIN\CDEF.BIN entry 5, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef05/0.h"

#include <rand.h>

/*
================
func_8017C000

Command callback
================
*/
void func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 5, 3, 0xB, 0xB );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C07C

Command callback
================
*/
void func_8017C07C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x20 );
    func_800A2194( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C0FC

Command callback
================
*/
void func_8017C0FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 2, 6, 0x51, 0x50 );
    func_800A2470( ctx, target, 5, 1, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C198

Command callback
================
*/
void func_8017C198( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 2, 6, 0x6C, 0x59 );
    func_800A2470( ctx, target, 6, 1, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C234

Command callback
================
*/
void func_8017C234( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_800A2194( ctx, target, 0x10, 5, 3, 0x6F, 0x5E );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C2B4

Starts effect 0x320 from unit to target: one entry of kind 0x5D at target's place plus its
offset, at height -0x25800
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C2B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    func_800641E0( 0x25 );
    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy = -0x25800;
    id = func_800A1C6C( ctx, 0x320, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017C394

Command callback: sound 9, effect 0x321 on target (one entry of kind 0x43 at its place; the
effect's timer 8), then func_800A1C3C
================
*/
s32 func_8017C394( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[1];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    func_800641E0( 9 );
    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x43;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
    }
    id = func_800A1C6C( ctx, 0x321, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    func_800A1C3C( ctx, target, unit );
    return 0;
}

/*
================
func_8017C49C

Starts effect 0x322 from unit to target: one entry of kind 0x60 from the one's place to the
other's (each plus its offset); sound 0x1B
================
*/
s32 func_8017C49C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x60;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x322, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1B );
    return 0;
}

/*
================
func_8017C5AC

Starts effect 0x323 from unit to target: two entries from the one's place to the other's (each
plus its offset), raised by unit's unk_104 in z, the first of kind 0x7B, the second of kind
0x4F; sound 0x1A
================
*/
s32 func_8017C5AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x7B;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vz -= func_80071AE8( unit );
    }
    id = func_800A1C6C( ctx, 0x323, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017C714

Starts effect 0x324 from unit to target: one entry of kind 0x7E from unit's place (plus its
offset, raised by 0x32) to target's place plus its offset; the record keeps both units and
0x80 in its word unk_C. R36: an implicit-int definition that falls off its end, as retail
does: it keeps $v0 live at the exit (the early-out branch leaves its delay slot empty), so it
is written s32 with no return value
================
*/
s32 func_8017C714( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x7E;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vy -= 0x3200;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x324, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
        D_8012D3F0[id].unk_C = 0x80;
    }
}

/*
================
func_8017C85C

Starts effect 0x324 from unit to target: one entry of kind 0x6A from unit's place (plus its
offset, less its func_80071AE8 depth, raised by 0x32) to target's place plus its offset; the
record keeps both units and 0x50 in its word unk_C. R36: an implicit-int definition that falls
off its end, as retail does (the early-out branch leaves its delay slot empty)
================
*/
s32 func_8017C85C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x6A;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vz -= func_80071AE8( unit );
    entry.unk_4.unk_C.vy -= 0x3200;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x324, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
        D_8012D3F0[id].unk_C = 0x50;
    }
}

/*
================
func_8017C9B8

Starts effect 0x325 from unit to target: one entry of kind 0x68 from the one's place to the
other's (each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C9B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x68;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x325, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017CAE4

Starts effect 0x326 on unit: one entry of kind 0x5E at its place plus its offset, on the
ground, 0x20 frames left
================
*/
void func_8017CAE4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5E;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_4 = 0x20;
    func_800A1C6C( ctx, 0x326, 1, &entry );
}

/*
================
func_8017CB80

Command callback: sound 0x22, then effect 0x327 on target: 8 entries of kind 0x41 from unit's
place plus its offset, raised by 0x1900, to target's place plus its offset
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    s32 i;
    s32 id;

    func_800641E0( 0x22 );
    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x41;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vy -= 0x1900;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x327, 8, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017CCCC

Starts effect 0x328 from unit to target: four entries from unit's place to target's on the
ground (each plus its offset) over 64 frames, two of kind 0x4F, then two of kind 0x6D
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CCCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[4];
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        if ( i < 2 ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        } else {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x6D;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        entries[i].unk_4.unk_1C.vy = 0;
        entries[i].unk_4.unk_0 = 0x40;
        entries[i].unk_4.unk_4 = 0x40;
    }
    id = func_800A1C6C( ctx, 0x328, 4, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017CE34

Starts effect 0x329 on unit: one entry of kind 0x61 at its place plus its offset; the effect's
timer 2
================
*/
s32 func_8017CE34( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[1];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x61;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    id = func_800A1C6C( ctx, 0x329, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 2;
    }
    return 0;
}

/*
================
func_8017CF2C

Starts effect 0x32A on unit: one entry of kind 0x45 at its place; the effect's timer 4
================
*/
s32 func_8017CF2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[1];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    }
    id = func_800A1C6C( ctx, 0x32A, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

/*
================
func_8017D010

Starts effect 0x32B from unit to target: two entries from the one's place to the other's (each
plus its offset), raised by unit's unk_104 in z, the first of kind 0x7B, the second of kind
0x4F; sound 0x1A
================
*/
s32 func_8017D010( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x7B;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vz -= func_80071AE8( unit );
    }
    id = func_800A1C6C( ctx, 0x32B, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017D178

Starts effect 0x32C with no entries, from unit to target
================
*/
s32 func_8017D178( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    id = func_800A1C6C( ctx, 0x32C, 0, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017D1E8

Starts effect 0x32D from unit to target: seven pairs of entries (one of kind D_8018146C, one of
kind 0x4F) from unit's place to target's (each plus its offset), spread on a circle at depth
-0x28, each pair after its delay D_80181464, starting at a random pair; then sound 0x1A (as
cdef12's func_8017C000)
================
*/
s32 func_8017D1E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[14];
    s32 i;
    s32 k;
    s32 angle;
    s32 id;

    k = ( rand() % 7 ) * 2;
    for ( i = 0; i < 14; i++ ) {
        if ( !( i & 1 ) ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = D_8018146C[k / 2];
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        angle = ( i / 2 ) * 0x249;
        entries[i].unk_4.unk_C.vx += ( rcos( angle ) / 256 ) << 8;
        entries[i].unk_4.unk_C.vy += ( rsin( angle ) / 256 ) << 8;
        entries[i].unk_4.unk_C.vz = -0x2800;
        entries[i].unk_4.unk_8 = D_80181464[k / 2];
        k++;
        k %= 14;
    }
    id = func_800A1C6C( ctx, 0x32D, 14, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017D448

Command callback
================
*/
void func_8017D448( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2310( ctx, target, 0x10, 2, 0xA, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017D4C0

Effect handler. Step 1: shows each entry's model, placed, at height scale 0x2000, for 0x20
frames. Step 2: places each model, turned to a random y angle, with func_800A2194's hit and
func_800A1C3C on the record's target at 16 frames left, until its frames run out, then drops it;
the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017D4C0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vy = 0x2000;
                entry->unk_4.unk_4 = 0x20;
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
                model->unk_4.unk_4.vy = rand() & 0xFFF;
                if ( entry->unk_4.unk_4 == 0x10 ) {
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10,
                                   3, 4, 0x6D, 0x6D );
                    func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                   D_8012D3F0[rec - D_800D2CDC].unk_0 );
                }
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
        }
        break;
    }
}

/*
================
func_8017D778

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models and turns them by 0x40 a frame, each after its delay unk_4.unk_0, lowering all
but the first, and fades their colours by the record's step unk_6: up to 0x80 (step 2), then,
with the step negated, down to 0 (step 3), when the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D778( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                entry->unk_4.unk_0 = 0;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = 0;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vz = 0;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_1 |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vy += 0x40;
                model->unk_4.unk_1C.vx += 0x100;
                model->unk_4.unk_1C.vy += 0x100;
                model->unk_4.unk_1C.vz += 0x100;
                move = &entry->unk_4;
                if ( move->unk_0 != 0 ) {
                    if ( --move->unk_0 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->unk_2C.vz -= move->unk_4;
                        func_8006CF9C( move, &model->unk_4 );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
                    model->unk_1 |= 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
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
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 *= -1;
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
func_8017DB18

Effect handler. Step 1: the record moves on and each entry turns on its model (func_80078A7C,
flag 0x1) at scale 0x2000, facing along its move (func_8006C6A0 plus half a turn, pitched by
func_8006C7B8 plus a quarter), over 16 frames; the light D_801814AC starts at 0x20. Step 2:
each entry steps and places its move, shows func_800A1BB0's kind 0, 0x7F at its place every
other frame and goes once its frames run out; when none is left, func_8017C0FC runs from the
unit on the target, the record ends, takes one from D_800D3034 and the colours go back. While
the record runs the camera looks at the first entry's place
================
*/
void func_8017DB18( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
                model->unk_4.unk_4.vy = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                                       entry->unk_4.unk_1C.vz,
                                                       entry->unk_4.unk_1C.vx ) + 0x800;
                model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_1C.vy,
                                                       entry->unk_4.unk_1C.vz,
                                                       entry->unk_4.unk_C.vy,
                                                       entry->unk_4.unk_C.vz ) + 0x400;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x2000;
                entry->unk_4.unk_0 = 16;
                entry->unk_4.unk_4 = 16;
            }
        }
        D_801814AC.r = D_801814AC.g = D_801814AC.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_801814AC.r, D_801814AC.g, D_801814AC.b, 0, 0, 4 );
        func_80079FDC( ctx );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_8006C250( move );
                func_8006CF9C( move, &model->unk_4 );
                if ( !( move->unk_4 & 1 ) ) {
                    func_800A1BB0( ctx, 0, 0x7F, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            func_8017C0FC( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0,
                           D_8012D3F0[rec - D_800D2CDC].unk_4 );
            rec->unk_0 = 0;
            D_800D3034--;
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
func_8017DEB0

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x4) facing along its move (func_8006C6A0, half a turn more when the record target
is a party unit; pitched by func_8006C7B8) at scale 0xA000, 0; an entry without one shows its
object (kind unk_1, 1); both over 16 frames. The light D_801814AC starts at 0x20. Step 2: each
model steps its move but stays at the place before the step, shrinks by 0x800 a frame and
stretches to the length of the step (from its start's height, func_8006CFF4); at scale 0 it goes
and func_8017C234 runs from the unit on the target. Each object steps and shows func_800A1BB0's
kind 0, 0x7B at its place every fourth frame until its frames run out. When nothing is left, the
screen fades (func_8002DC34), the record ends, takes one from D_800D3034, is freed and the colours
go back. While the record runs the camera looks at the first entry's place
================
*/
void func_8017DEB0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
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
                    model->unk_2 = 0;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                           entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vy = 0;
                    model->unk_4.unk_1C.vx = 0xA000;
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
        D_801814AC.r = D_801814AC.g = D_801814AC.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_801814AC.r, D_801814AC.g, D_801814AC.b, 0, 0, 4 );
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
                    model->unk_4.unk_1C.vx -= 0x800;
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                        func_8017C234( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0,
                                       D_8012D3F0[rec - D_800D2CDC].unk_4 );
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( ( move->unk_4 & 3 ) == 1 ) {
                        func_800A1BB0( ctx, 0, 0x7B, move->unk_2C, 0x7D00 );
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
func_8017E484

Effect handler, as func_8017E8B0: plays sound 0xF every third frame; step 1 shows each entry's
object (kind unk_1, 1) as a 32-frame move (30 left); step 2 steps it, shows func_800A1BB0's kind
0, unk_1 at its place every third frame and, when its frames run out, plays sound 9 and hits the
record's target (func_800A2194 with the record's unk_C as both strengths, func_800A1C3C); when
none is left the record ends, takes one from D_800D3034, is freed and the colours go back. After
either step, while the record runs, the camera looks at the first entry's place
================
*/
void func_8017E484( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    if ( rec->unk_6 % 3 == 0 ) {
        func_800641E0( 0xF );
    }
    rec->unk_6++;
    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_4 = 30;
                move->unk_0 = 32;
            }
        }
        D_801814AC.r = D_801814AC.g = D_801814AC.b = 0x20;
        func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_801814AC.r, D_801814AC.g, D_801814AC.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( move->unk_4 % 3 == 0 ) {
                    func_800A1BB0( ctx, 0, entry->unk_1, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    func_800641E0( 9 );
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 3, 4,
                                   D_8012D3F0[rec - D_800D2CDC].unk_C,
                                   D_8012D3F0[rec - D_800D2CDC].unk_C );
                    func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                   D_8012D3F0[rec - D_800D2CDC].unk_0 );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            func_800887AC( ctx, 0x20 );
            return;
        }
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    }
}

/*
================
func_8017E8B0

Effect handler; plays sound 0xF every third frame. Step 1: the record moves on and each entry
with an object shows it (kind unk_1, 1) as a 32-frame move; the light D_801814AC starts at
0x20. Step 2: each object steps and places its move, shows func_800A1BB0's kind 0, 0x68 at its
place every fourth frame, and when its frames run out plays sound 9 and hits the record's
target (func_800A2194, func_800A1C3C); when none is left the record ends, takes one from
D_800D3034, is freed (func_800A189C) and the colours go back. After either step, while the
record runs, the camera looks at the first entry's place
================
*/
void func_8017E8B0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdgd13 func_8017D444 uses it at sp+0x20
    VECTOR                  pos;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    if ( rec->unk_6 % 3 == 0 ) {
        func_800641E0( 0xF );
    }
    rec->unk_6++;
    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_4 = 26;
                move->unk_0 = 32;
            }
        }
        D_801814AC.r = D_801814AC.g = D_801814AC.b = 0x20;
        func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_801814AC.r, D_801814AC.g, D_801814AC.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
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
                    func_800A1BB0( ctx, 0, 0x68, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    func_800641E0( 9 );
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 3, 4, 0x50, 0x50 );
                    func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                   D_8012D3F0[rec - D_800D2CDC].unk_0 );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            func_800887AC( ctx, 0x20 );
            return;
        }
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    }
}

/*
================
func_8017ECB0

Effect handler. Step 1: each model, on its first frame (0x20 left), is shown at height scale 0
and then grows by 0x80 a frame; when its frames run out the record moves on, with 0x20 frames
again. Step 2: each model shrinks by 0x80 a frame; when its frames run out it is dropped and
the record ends, taking one from D_800D3034
================
*/
void func_8017ECB0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( entry->unk_4.unk_4 == 0x20 ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_4.unk_1C.vy = 0;
                }
                func_8006CF9C( move, &model->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    model->unk_4.unk_1C.vy += 0x80;
                } else {
                    rec->unk_0++;
                    entry->unk_4.unk_4 = 0x20;
                }
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006CF9C( move, &model->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    model->unk_4.unk_1C.vy -= 0x80;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    rec->unk_0 = 0;
                    D_800D3034--;
                }
            }
        }
        break;
    }
}

/*
================
func_8017EEDC

Effect handler. Step 1: shows each entry's model (0x1), placed, as a 64-frame move after
i * 8 + 64, turned to face along it (half a turn more when the record target is a party unit)
and flat (0, 0x100, 0). Step 2: steps each move once its delay is down to 64 frames, widening
the model by 0x40 a frame, until its frames run out, then drops it; when no entry is left,
plays sound 0x25, runs func_800A2194 on the record target, ends the record and takes one from
D_800D3034
================
*/
void func_8017EEDC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                entry->unk_4.unk_4 = i * 8 + 0x40;
                entry->unk_4.unk_0 = 0x40;
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
                angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                       entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                model->unk_4.unk_4.vy = angle;
                if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                    model->unk_4.unk_4.vy = angle + 0x800;
                }
                model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                       entry->unk_4.unk_C.vz,
                                                       entry->unk_4.unk_1C.vy,
                                                       entry->unk_4.unk_1C.vz );
                model->unk_4.unk_1C.vy = 0x100;
                model->unk_4.unk_1C.vz = 0;
                model->unk_4.unk_1C.vx = 0;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_4 != 0 ) {
                    if ( move->unk_4 <= 0x40 ) {
                        func_8006C250( move );
                        func_8006CF9C( move, &model->unk_4 );
                        model->unk_4.unk_1C.vx += 0x40;
                        model->unk_4.unk_1C.vz += 0x40;
                    } else {
                        move->unk_4--;
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                }
            }
        }
        if ( !live ) {
            func_800641E0( 0x25 );
            func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 3, 4, 0x70, 0x70 );
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef05/nonmatchings/0", func_8017F220);
#ifdef NON_MATCHING
/*
================
func_8017F220

Effect handler. The record's place is the target unit's (func_80071A8C) raised by its
func_80071A94 offset. Step 1: the record moves on; each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x4, unk_2 3) at the place plus ofs[][i], aims it at a random
point along x (( rand() % 64 - 32 ) * 0xA00), half a turn more when the record target is a
party unit, and stretches it to that length; an entry without one shows its object (kind unk_1,
1) at the place plus ofs[][i - 2]. Step 2: each model steps its move with a random jitter of
-3..2 * 0xA00 on each axis, aims and stretches the same way and shows func_800A1BB0's kind 0,
0x6D at the move's end every sixth frame until its frames run out; each object stays at its
place, counting its frames down. When nothing is left, sound 0x25, func_8017C2B4 from the unit
on the target, and the record ends, taking one from D_800D3034
NON_MATCHING: 261 of 584 words differ. Lane 11: move set before the object's unk_2C stores
(and the stores through it) gives retail's step-1 loop pointer &entry->unk_4.unk_2C.vz; left
is a register swap (retail keeps move in $s0 and the loop pointer in $s1 in both steps, this
build the reverse; in step 1 combine folds move into the call's $a0) and the prologue, where
retail schedules the ofs stores in source order. Tried: move after the model test in step 2
(worse), the ofs initialiser (a .rodata copy)
Lane 43: move set and used for every entry->unk_4 access in step 2, in step 1 (set at the entry
test or in the model branch) or both: US unchanged or worse, EU worse (252-278 words)
================
*/
void func_8017F220( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkMove_8006C250        aim;
    VECTOR                  d;
    s32                     ofs[3][2];
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;

    ofs[0][0] = -0x5000;
    ofs[0][1] = 0x5000;
    ofs[1][0] = -0x6400;
    ofs[1][1] = -0x6400;
    ofs[2][0] = -0xBE00;
    ofs[2][1] = -0xBE00;
    aim.unk_C = func_80071A8C( D_8012D3F0[rec - D_800D2CDC].unk_0 )->unk_2C;
    func_8006CEF4( &aim.unk_C, func_80071A94( D_8012D3F0[rec - D_800D2CDC].unk_0 ) );
    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = 3;
                    aim.unk_2C.vx = aim.unk_C.vx + ofs[0][i];
                    aim.unk_2C.vy = aim.unk_C.vy + ofs[1][i];
                    aim.unk_2C.vz = aim.unk_C.vz + ofs[2][i];
                    func_8006CF9C( &aim, &model->unk_4 );
                    entry->unk_4.unk_C.vx = ( rand() % 64 - 32 ) * 0xA00;
                    entry->unk_4.unk_C.vy = 0;
                    entry->unk_4.unk_C.vz = 0;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( aim.unk_2C.vz, aim.unk_2C.vx, entry->unk_4.unk_C.vz,
                                           entry->unk_4.unk_C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( aim.unk_2C.vy, aim.unk_2C.vz,
                                                           entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz ) & 0xFFF;
                    dy = ( entry->unk_4.unk_C.vy - aim.unk_2C.vy ) / 256;
                    d.vx = ( entry->unk_4.unk_C.vx - aim.unk_2C.vx ) / 256;
                    d.vy = ( entry->unk_4.unk_C.vy - aim.unk_2C.vy ) / 256;
                    d.vz = ( entry->unk_4.unk_C.vz - aim.unk_2C.vz ) / 256;
                    dxz = SquareRoot0( d.vx * d.vx + d.vz * d.vz );
                    model->unk_4.unk_1C.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    move = &entry->unk_4;
                    move->unk_2C.vx = aim.unk_C.vx + ofs[0][i - 2];
                    move->unk_2C.vy = aim.unk_C.vy + ofs[1][i - 2];
                    move->unk_2C.vz = aim.unk_C.vz + ofs[2][i - 2];
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                move = &entry->unk_4;
                if ( func_800A1778( entry, &model, &obj ) ) {
                    aim.unk_2C.vx = aim.unk_C.vx + ofs[0][i];
                    aim.unk_2C.vy = aim.unk_C.vy + ofs[1][i];
                    aim.unk_2C.vz = aim.unk_C.vz + ofs[2][i];
                    func_8006CF9C( &aim, &model->unk_4 );
                    func_8006C250( move );
                    entry->unk_4.unk_2C.vx += ( rand() % 6 - 3 ) * 0xA00;
                    entry->unk_4.unk_2C.vy += ( rand() % 6 - 3 ) * 0xA00;
                    entry->unk_4.unk_2C.vz += ( rand() % 6 - 3 ) * 0xA00;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( aim.unk_2C.vz, aim.unk_2C.vx, entry->unk_4.unk_2C.vz,
                                           entry->unk_4.unk_2C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( aim.unk_2C.vy, aim.unk_2C.vz,
                                                           entry->unk_4.unk_2C.vy,
                                                           entry->unk_4.unk_2C.vz );
                    dy = ( entry->unk_4.unk_2C.vy - aim.unk_2C.vy ) / 256;
                    d.vx = ( entry->unk_4.unk_2C.vx - aim.unk_2C.vx ) / 256;
                    d.vy = ( entry->unk_4.unk_2C.vy - aim.unk_2C.vy ) / 256;
                    d.vz = ( entry->unk_4.unk_2C.vz - aim.unk_2C.vz ) / 256;
                    dxz = SquareRoot0( d.vx * d.vx + d.vz * d.vz );
                    model->unk_4.unk_1C.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                    if ( entry->unk_4.unk_4 % 6 == 0 ) {
                        func_800641E0( 0x1B );
                        func_800A1BB0( ctx, 0, 0x6D, entry->unk_4.unk_2C, 0x7D00 );
                    }
                    if ( entry->unk_4.unk_4 > 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                } else {
                    entry->unk_4.unk_2C.vx = aim.unk_C.vx + ofs[0][i - 2];
                    entry->unk_4.unk_2C.vy = aim.unk_C.vy + ofs[1][i - 2];
                    entry->unk_4.unk_2C.vz = aim.unk_C.vz + ofs[2][i - 2];
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                    if ( entry->unk_4.unk_4 > 0 ) {
                        entry->unk_4.unk_4--;
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                    }
                }
            }
        }
        if ( !live ) {
            func_800641E0( 0x25 );
            func_8017C2B4( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0, D_8012D3F0[rec - D_800D2CDC].unk_4 );
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}
#endif

/*
================
func_8017FB40

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x4) facing along its move (func_8006C6A0, half a turn more when the record target
is a party unit; pitched by func_8006C7B8) at scale 0xA000, 0; an entry without one shows its
object (kind unk_1, 1); both over 16 frames. The light D_801814AC starts at 0x20. Step 2: each
model steps its move but stays at the place before the step, shrinks by 0x800 a frame and
stretches to the length of the step (from its start's height, func_8006CFF4); at scale 0 it goes
and func_8017C394 runs from the unit on the target. Each object steps and shows func_800A1BB0's
kind 0, 0x7B at its place every fourth frame until its frames run out. When nothing is left, the
screen fades (func_8002DC34), the record ends, takes one from D_800D3034, is freed and the colours
go back. While the record runs the camera looks at the first entry's place
================
*/
void func_8017FB40( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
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
                    model->unk_2 = 0;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                           entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vy = 0;
                    model->unk_4.unk_1C.vx = 0xA000;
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
        D_801814AC.r = D_801814AC.g = D_801814AC.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_801814AC.r, D_801814AC.g, D_801814AC.b, 0, 0, 4 );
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
                    model->unk_4.unk_1C.vx -= 0x800;
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                        func_8017C394( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0,
                                       D_8012D3F0[rec - D_800D2CDC].unk_4 );
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( ( move->unk_4 & 3 ) == 1 ) {
                        func_800A1BB0( ctx, 0, 0x7B, move->unk_2C, 0x7D00 );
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
func_80180114

Effect handler: shows the model of each entry in use at scale 0, tipped a quarter (0x400) about
x, in the record's colour; then grows the models (0x40 a frame) and turns them (0x40 about x and
y, 0x10 about z), with a random colour slot (flag 0x4) once their delay is out, each after its
delay unk_4.unk_0, lowering all but the first, and fades their colours by the record's step
unk_6: up to 0x80 (step 2), then, with the step negated, down to 0 (step 3), when the record
ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_80180114( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                entry->unk_4.unk_0 = 0;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_4.vx = 0x400;
                model->unk_4.unk_1C.vx = 0;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vz = 0;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_1 |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vz += 0x10;
                model->unk_4.unk_4.vx += 0x40;
                model->unk_4.unk_4.vy += 0x40;
                model->unk_4.unk_1C.vx += 0x40;
                model->unk_4.unk_1C.vy += 0x40;
                model->unk_4.unk_1C.vz += 0x40;
                move = &entry->unk_4;
                if ( move->unk_0 != 0 ) {
                    if ( --move->unk_0 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->unk_2C.vz -= move->unk_4;
                        func_8006CF9C( move, &model->unk_4 );
                    }
                    model->unk_2 = rand() & 7;
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
                    model->unk_1 |= 0x4 | 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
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
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 *= -1;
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
func_801804E4

Effect handler: shows the model of each entry in use at height 0 and the record's colour; then
grows the models (0x80 wide, 0x200 high a frame) and turns them by 0x40, each after its delay
unk_4.unk_0, lowering all but the first, and fades their colours by the record's step unk_6: up
to 0x80 (step 2), then, with the step negated, down to 0 (step 3), when the record ends and
takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_801804E4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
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
                entry->unk_4.unk_0 = 0;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vy = 0;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_1 |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vy += 0x40;
                model->unk_4.unk_1C.vx += 0x80;
                model->unk_4.unk_1C.vy += 0x200;
                model->unk_4.unk_1C.vz += 0x80;
                move = &entry->unk_4;
                if ( move->unk_0 != 0 ) {
                    if ( --move->unk_0 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->unk_2C.vz -= move->unk_4;
                        func_8006CF9C( move, &model->unk_4 );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
                    model->unk_1 |= 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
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
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 *= -1;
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
func_8018087C

Effect handler that fades the target unit's CLUT row (D_800C8DE0's place, down by the unit's
unk_0) to its complement and back, through the buffer D_801814B0 (rows 0..2 saved, row 3 the
work row). Step 1 saves the row (StoreImage). Step 2 moves each colour's r, g and b by the
timer (unk_6, +4 a frame) toward 0x1F minus itself, then holds from 0x21 and at 0x61 runs
func_8017C07C from the unit on the target. Step 3 moves them back the same way; at 0x21 the
record ends and takes one from D_800D3034. Bit 0x8000 of the unit's unk_100 is set while it runs
================
*/
void func_8018087C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkArea_80069CE0 area;
    UnkArea_80069CE0 *pa;   // retail keeps &area in one register from the copy on (so does
                            // func_80069CE0 with its copies of D_800C8DBC)
    RECT             rect;
    UnkUnit_80071C48 *unit;
    u16              *src;
    u16              *dst;
    s32              i;
    s32              j;
    s32              r;
    s32              g;
    s32              b;
    s32              tr;
    s32              tg;
    s32              tb;

    area = D_800C8DE0;
    pa = &area;
    DrawSync( 0 );
    unit = D_8012D3F0[rec - D_800D2CDC].unk_4;
    unit->unk_100 |= 0x8000;
    pa->unk_6 += unit->unk_0;
    switch ( rec->unk_0 ) {
    case 1:
        i = 0;  // retail clears the row count before the step's stores
        rec->unk_0++;
        rec->unk_6 = 0;
        for ( ; i < 1; i++ ) {
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x70, 1 );
            StoreImage( &rect, (u_long *)D_801814B0[unit->unk_0 + i] );
            DrawSync( 0 );
            pa->unk_6++;
        }
        break;
    case 2:
        rec->unk_6 += 4;
        if ( rec->unk_6 > 0x60 ) {
            rec->unk_6 = 0;
            rec->unk_0++;
            func_8006DCEC( ctx, unit->unk_1D0, 0 );
            func_8017C07C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0, D_8012D3F0[rec - D_800D2CDC].unk_4 );
        } else if ( rec->unk_6 > 0x20 ) {
            func_8006DCEC( ctx, unit->unk_1D0, 1 );
        } else {
            for ( i = 0; i < 1; i++ ) {
                src = D_801814B0[unit->unk_0 + i];
                dst = D_801814B0[3];
                for ( j = 0; j < 0x70; j++ ) {
                    r = *src & 0x1F;
                    g = ( *src >> 5 ) & 0x1F;
                    b = ( *src >> 10 ) & 0x1F;
                    tr = 0x1F - r;
                    tg = 0x1F - g;
                    tb = 0x1F - b;
                    if ( tr < r ) {
                        r -= rec->unk_6;
                        if ( r < tr ) {
                            r = tr;
                        }
                    }
                    if ( r < tr ) {
                        r += rec->unk_6;
                        if ( r > tr ) {
                            r = tr;
                        }
                    }
                    if ( tg < g ) {
                        g -= rec->unk_6;
                        if ( g < tg ) {
                            g = tg;
                        }
                    }
                    if ( g < tg ) {
                        g += rec->unk_6;
                        if ( g > tg ) {
                            g = tg;
                        }
                    }
                    if ( tb < b ) {
                        b -= rec->unk_6;
                        if ( b < tb ) {
                            b = tb;
                        }
                    }
                    if ( b < tb ) {
                        b += rec->unk_6;
                        if ( b > tb ) {
                            b = tb;
                        }
                    }
                    *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *src++ & 0x8000 );
                }
                setRECT( &rect, pa->unk_4, pa->unk_6, 0x70, 1 );
                LoadImage( &rect, (u_long *)D_801814B0[3] );
                DrawSync( 0 );
                pa->unk_6++;
            }
        }
        break;
    case 3:
        rec->unk_6 += 4;
        if ( rec->unk_6 > 0x20 ) {
            rec->unk_0 = 0;
            D_800D3034--;
            unit->unk_100 &= ~0x8000;
        } else {
            for ( i = 0; i < 1; i++ ) {
                src = D_801814B0[unit->unk_0 + i];
                dst = D_801814B0[3];
                for ( j = 0; j < 0x70; j++ ) {
                    tr = *src & 0x1F;
                    tg = ( *src >> 5 ) & 0x1F;
                    tb = ( *src >> 10 ) & 0x1F;
                    r = 0x1F - tr;
                    g = 0x1F - tg;
                    b = 0x1F - tb;
                    if ( tr < r ) {
                        r -= rec->unk_6;
                        if ( r < tr ) {
                            r = tr;
                        }
                    }
                    if ( r < tr ) {
                        r += rec->unk_6;
                        if ( r > tr ) {
                            r = tr;
                        }
                    }
                    if ( tg < g ) {
                        g -= rec->unk_6;
                        if ( g < tg ) {
                            g = tg;
                        }
                    }
                    if ( g < tg ) {
                        g += rec->unk_6;
                        if ( g > tg ) {
                            g = tg;
                        }
                    }
                    if ( tb < b ) {
                        b -= rec->unk_6;
                        if ( b < tb ) {
                            b = tb;
                        }
                    }
                    if ( b < tb ) {
                        b += rec->unk_6;
                        if ( b > tb ) {
                            b = tb;
                        }
                    }
                    *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *src++ & 0x8000 );
                }
                setRECT( &rect, pa->unk_4, pa->unk_6, 0x70, 1 );
                LoadImage( &rect, (u_long *)D_801814B0[3] );
                DrawSync( 0 );
                pa->unk_6++;
            }
        }
        break;
    }
}

/*
================
func_80180E80

Effect handler, as func_8017DEB0 with a delay: step 1 turns each entry's model on (scale 0x8000,
0; its unk_2 is the entry's delay) or shows its object, over 6 frames after a delay of i rounded
down to even. Step 2 counts each entry's delay down first; a model then aims along its step and
shrinks by 0x800 to 0, an object steps, shows func_800A1BB0's kind 0, unk_1 every fourth frame
and goes once its frames run out. When nothing is left, the screen fades (func_8002DC34), the
record ends, takes one from D_800D3034, is freed and the colours go back. While the record runs
the camera looks at the first entry's place
================
*/
void func_80180E80( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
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
                    model->unk_2 = entry->unk_4.unk_8;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                           entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vx = 0x8000;
                    model->unk_4.unk_1C.vy = 0;
                    entry->unk_4.unk_8 = i / 2 * 2;
                    entry->unk_4.unk_0 = 6;
                    entry->unk_4.unk_4 = 6;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_8 = i / 2 * 2;
                    entry->unk_4.unk_0 = 6;
                    entry->unk_4.unk_4 = 6;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        D_801814AC.r = D_801814AC.g = D_801814AC.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_801814AC.r, D_801814AC.g, D_801814AC.b, 0, 0, 4 );
        func_80079FDC( ctx );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( move->unk_8 != 0 ) {
                    move->unk_8--;
                    live++;
                } else if ( func_800A1778( entry, &model, &obj ) ) {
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
                    model->unk_4.unk_1C.vx -= 0x800;
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( !( move->unk_4 & 3 ) ) {
                        func_800A1BB0( ctx, 0, entry->unk_1, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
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
