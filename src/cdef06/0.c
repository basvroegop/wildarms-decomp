// 0.c -- BIN\CDEF.BIN entry 6, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef06/0.h"

/*
================
func_8017C000

Starts effect 0xC8 on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before
================
*/
s32 func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vy -= 0x800 + func_80071AF4( unit );
        entries[i].unk_4.unk_4 = i * 2;
    }
    n = func_800A1C6C( ctx, 0xC8, 16, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C14C

Starts effect 0xCA count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' D_8012D3F0 word unk_C is arg4
================
*/
s32 func_8017C14C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 count, s32 arg4 )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = func_800A1C6C( ctx, 0xCA, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = arg4;
        }
    }
    return 0;
}

/*
================
func_8017C290
================
*/
void func_8017C290( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, target, 0x15, 0 );
}

/*
================
func_8017C2B4
================
*/
void func_8017C2B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, target, 0x17, -1 );
}

/*
================
func_8017C2D8
================
*/
void func_8017C2D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, target, 0x58, -1 );
}

/*
================
func_8017C2FC
================
*/
void func_8017C2FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C14C( ctx, target, 0x58, 1, 4 );
}

/*
================
func_8017C328

Starts effect 0xCB on unit after time frames: 16 entries of kind 0x3B at its place plus its
offset, on the ground; the record keeps unit and its func_80071B0C value
================
*/
void func_8017C328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s16 time )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x3B;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vy = 0;
    }
    id = func_800A1C6C( ctx, 0xCB, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = time;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( unit ) ) / 256;
    }
}

/*
================
func_8017C474
================
*/
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C328( ctx, target, 0 );
}

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017C494);
#ifdef NON_MATCHING
/*
================
func_8017C494

Starts effect 0xCC on target: eight entries of kind 0x3D at its place plus its offset, timer
0x60; the record keeps target's func_80071B0C value and its height (func_80071AF4), each
/ 2560; then func_8017C328 on target with time 0
NON_MATCHING: header. Exact once D_8012D3F0[].unk_10 is an s32 (8CCB8.h has u8 unk_10[4]; retail
stores it with sw; tested with that change).
================
*/
void func_8017C494( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x3D;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0xCC, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x60;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 2560;
        D_8012D3F0[id].unk_10 = func_80071AF4( target ) / 2560;
    }
    func_8017C328( ctx, target, 0 );
}
#endif

/*
================
func_8017C5FC
================
*/
void func_8017C5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 )
{
    func_8017C000( ctx, target, D_8017DE34[arg2 - 6], 0 );
}

/*
================
func_8017C628
================
*/
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 )
{
    func_8017C000( ctx, target, D_8017DE34[arg2 - 7], 0 );
}

void func_8017C654(void) {
}

/*
================
func_8017C65C

Starts effect 0xC9 on unit: 12 entries of kind 0x40 at its place plus its offset, each starting
a frame after the one before; the effect's timer is its own record number
================
*/
s32 func_8017C65C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[12];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x40;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_4 = i;
    }
    n = func_800A1C6C( ctx, 0xC9, 12, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = n;
        effect->unk_8[0].unk_4.unk_1C.vz = 0x100;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( unit ) / 256;
        D_8012D3F0[n].unk_0 = unit;
    }
    return 0;
}

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017C798);

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017CB60);

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017CF60);

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017D4F0);

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017DA38);
