// 0.c -- BIN\CDEF.BIN entry 4, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef04/0.h"

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C000);

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C0B4);

/*
================
func_8017C168

Command callback that does nothing
================
*/
s32 func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    return 0;
}

/*
================
func_8017C170

Starts effect 0x12E on unit: one entry of kind 0x58 at its place plus its offset, 64 frames,
sized by its func_80071B0C value and its height; sound 5
================
*/
s32 func_8017C170( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 4;
    entry.unk_1 = 0x58;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_1C.vx = func_80071B0C( func_80071B00( unit ) );
    entry.unk_4.unk_1C.vz = entry.unk_4.unk_1C.vx / 256;
    entry.unk_4.unk_4 = 0x40;
    entry.unk_4.unk_0 = ( func_80071AF4( unit ) + 0xA00 ) / 64;
    entry.unk_4.unk_8 = entry.unk_4.unk_1C.vx / 64;
    func_800A1C6C( ctx, 0x12E, 1, &entry );
    func_800641E0( 5 );
    return 0;
}

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C270);

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C7F4);
