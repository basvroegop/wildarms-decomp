// 24.c -- BIN\CDEF.BIN entry 11, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef11/24.h"

/*
================
func_8017C024

Starts effect 0x2BC from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x70, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017C024( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x70;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x2BC, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017C168

Command callback
================
*/
void func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 2, 7, 0x88, 0x88 );
    func_800A2470( ctx, target, 2, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

void func_8017C200(void) {
}

/*
================
func_8017C208

Starts effect 0x2BE from unit to target: 16 entries of kind 0x50 from target's place to unit's
(each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C208( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x2BE, 16, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017C34C

Starts effect 0x2BF on target: one entry of kind 0x60, 0x40 frames left
================
*/
s32 func_8017C34C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x60;
    entry.unk_4.unk_4 = 0x40;
    id = func_800A1C6C( ctx, 0x2BF, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017C3BC

Starts effect 0x2C0 on target: 16 entries of kind 0x58 at its place plus its offset, each two
frames after the one before; sound 5
================
*/
s32 func_8017C3BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x58;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_0 = i * 2;
    }
    id = func_800A1C6C( ctx, 0x2C0, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = func_80071B0C( func_80071B00( target ) ) / 256 + 0x14;
        D_8012D3F0[id].unk_0 = target;
    }
    func_800641E0( 5 );
    return 0;
}

void func_8017C500(void) {
}

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C508);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017CA8C);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017CE9C);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017D188);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017D394);

void func_8017D700(void) {
}

INCLUDE_RODATA("asm/cdef11/nonmatchings/24", D_8017C000);

INCLUDE_RODATA("asm/cdef11/nonmatchings/24", D_8017C020);
