// 54.c -- BIN\CDEF.BIN entry 9, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef09/54.h"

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

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C334);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C528);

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

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017C8C4);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CBCC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017CFE8);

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

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017D2B0);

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

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017D4D8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017DD28);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017E194);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017E9F0);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017EDA8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017F1B8);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017F53C);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017F7CC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8017FAEC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_801803AC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_801804EC);

INCLUDE_ASM("asm/cdef09/nonmatchings/54", func_8018074C);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C000);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C010);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C020);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C030);

INCLUDE_RODATA("asm/cdef09/nonmatchings/54", D_8017C050);
