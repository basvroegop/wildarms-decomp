// C4.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/C4.h"

#include <rand.h>

/*
================
func_8017C0C4

Starts effect 0x1F5 on unit: 5 entries of the given kind at the unit's place plus its offset
================
*/
s32 func_8017C0C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time )
{
    UnkEffectEntry_80087A74 entries[5];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    n = func_800A1C6C( ctx, 0x1F5, 5, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_4 = func_80071B0C( func_80071B00( unit ) ) / 256 + 0x14;
    }
    return 0;
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C1F0);

/*
================
func_8017C354

Command callback
================
*/
void func_8017C354( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 6 );
    func_800A2194( ctx, target, 0x10, 1, 4, 0x50, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C3D0
================
*/
void func_8017C3D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C0C4( ctx, target, 0x49, 0x49 );
}

/*
================
func_8017C3F8
================
*/
void func_8017C3F8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C0C4( ctx, target, 0x4B, 0x4B );
}

/*
================
func_8017C420

Command callback: func_800A1BB0 kind 4, 0x3D at target's place plus its offset, raised by its
height
================
*/
s32 func_8017C420( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= func_80071AF4( target );
    func_800A1BB0( ctx, 4, 0x3D, entry.unk_4.unk_C, 0x20 );
    return 0;
}

/*
================
func_8017C4D8

Starts effect 0x1F6 on target: 12 entries of kind 0x7F at its place plus its offset, raised by
its height, each after a random delay below 16
================
*/
s32 func_8017C4D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[12];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x7F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy -= func_80071AF4( target );
        entries[i].unk_4.unk_0 = rand() % 16;
    }
    id = func_800A1C6C( ctx, 0x1F6, 12, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_8[0].unk_4.unk_4 = func_80071B0C( func_80071B00( target ) ) / 256 + 0x14;
        effect->unk_6 = 0;
    }
    return 0;
}

/*
================
func_8017C634

Command callback: func_800A1BB0 kind 0, 0x7F at target's place plus its offset, raised by its
height; sound 9
================
*/
s32 func_8017C634( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy -= func_80071AF4( target );
    func_800A1BB0( ctx, 0, 0x7F, entry.unk_4.unk_C, 0x7D00 );
    func_800641E0( 9 );
    return 0;
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017C6F4);

/*
================
func_8017CC60

Starts effect 0x1F7 from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x60, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017CC60( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x1F7, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017CDA4);

/*
================
func_8017CE90

Command callback
================
*/
void func_8017CE90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 3, 4, 0x6C, 0x6C );
    func_800A2470( ctx, target, 6, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017CF28

Starts effect 0x1F9 on target: one entry of kind 0x60, 0x40 frames left
================
*/
s32 func_8017CF28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x60;
    entry.unk_4.unk_4 = 0x40;
    id = func_800A1C6C( ctx, 0x1F9, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017CF98

Starts effect 0x1FA on target: 16 entries of kind 0x48 at its place plus its offset; sound 5
================
*/
s32 func_8017CF98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffectEntry_80087A74 *entry;
    s32 i;

    for ( i = 0; i < 16; i++ ) {
        entry = &entries[i];
        entry->unk_0 = 4;
        entry->unk_1 = 0x48;
        entry->unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071A94( target ) );
        entry->unk_4.unk_4 = func_80071B0C( func_80071B00( target ) ) / 256 + 0x14;
    }
    func_800A1C6C( ctx, 0x1FA, 16, entries );
    func_800641E0( 5 );
    return 0;
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017D090);

/*
================
func_8017D18C

Command callback
================
*/
void func_8017D18C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, target, 0x58, 0x58 );
}

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017D1D8);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017DA18);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E008);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E06C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E45C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017E82C);

INCLUDE_ASM("asm/cdef08/nonmatchings/C4", func_8017EDDC);
