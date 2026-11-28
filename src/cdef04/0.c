// 0.c -- BIN\CDEF.BIN entry 4, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef04/0.h"

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C000);
#ifdef NON_MATCHING
/*
================
func_8017C000

Starts effect 0x12C on target: five entries (flags 0x1C) of kind 0x54, the last of kind 0x56;
the record keeps target and the words 0x55 (unk_C) and 0x57 (unk_10)
NON_MATCHING: header. Exact once D_8012D3F0[].unk_10 is an s32 (8CCB8.h has u8 unk_10[4]): retail
stores it with sw, and every overlay access of it is lw/sw (tested with that change).
================
*/
s32 func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 0x1C;
        entries[i].unk_1 = ( i != 4 ) ? 0x54 : 0x56;
    }
    id = func_800A1C6C( ctx, 0x12C, 5, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = 0x55;
        D_8012D3F0[id].unk_4 = target;
        D_8012D3F0[id].unk_10 = 0x57;
    }
    return 0;
}
#endif

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C0B4);
#ifdef NON_MATCHING
/*
================
func_8017C0B4

Starts effect 0x12C on target: five entries (flags 0x1C) of kind 0x54, the last of kind 0x94;
the record keeps target and the words 0x95 (unk_C) and 0x94 (unk_10)
NON_MATCHING: header. Exact once D_8012D3F0[].unk_10 is an s32 (8CCB8.h has u8 unk_10[4]): retail
stores it with sw, and every overlay access of it is lw/sw (tested with that change).
================
*/
s32 func_8017C0B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 0x1C;
        entries[i].unk_1 = ( i != 4 ) ? 0x54 : 0x94;
    }
    id = func_800A1C6C( ctx, 0x12C, 5, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = 0x95;
        D_8012D3F0[id].unk_4 = target;
        D_8012D3F0[id].unk_10 = 0x94;
    }
    return 0;
}
#endif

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
