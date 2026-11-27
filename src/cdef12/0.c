// 0.c -- BIN\CDEF.BIN entry 12, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef12/0.h"

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C000);

/*
================
func_8017C258

Command callback
================
*/
void func_8017C258( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2310( ctx, target, 0x10, 2, 0xA, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C2D0

Starts effect 0x4B1 from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x92, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017C2D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x92;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x4B1, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017C414

Command callback
================
*/
void func_8017C414( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 2, 7, 0x87, 0x87 );
    func_800A2470( ctx, target, 8, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C4AC

Starts effect 0x4B2 from unit to target: 16 entries of kind 0x50 from target's place to unit's
(each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C4AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_1C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( unit ) );
    }
    id = func_800A1C6C( ctx, 0x4B2, 16, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C5F0);

/*
================
func_8017C7EC

Command callback
================
*/
void func_8017C7EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, target, 0x53, 0x53 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C854);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017CE3C);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017D3C0);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017D6AC);
