// 1C.c -- BIN\CDGD.BIN entry 6, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd06/1C.h"

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C428

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C428( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = -0x16300;
    ctx->unk_7048.unk_1C.vy = -0x32000;
    ctx->unk_7048.unk_1C.vz = -0x38400;
    ctx->unk_7048.unk_0 = 30;
    ctx->unk_7048.unk_4 = 30;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = ( unit->unk_10 - 0x9C ) << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C4B0

Sets up the camera moves
================
*/
void func_8017C4B0( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x34000;
    ctx->unk_7048.unk_1C.vy = -0xE400;
    ctx->unk_7048.unk_1C.vz = 0x46000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017C4F0

Sets up the camera moves
================
*/
void func_8017C4F0( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x3B400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x6E000;
    ctx->unk_7048.unk_0 = 24;
    ctx->unk_7048.unk_4 = 24;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x2BC00;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 24;
    ctx->unk_7084.unk_4 = 24;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017C558);

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017C5A4);

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017C7D8);

/*
================
func_8017CAD8

Starts effect 0x5E6: 10 entries
================
*/
void func_8017CAD8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
        entries[i].unk_4.unk_4 = delay;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5E6, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017CB9C);

/*
================
func_8017D028

Starts effect 0x5E7: 1 entry
================
*/
s32 func_8017D028( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 1;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    id = func_800A1C6C( ctx, 0x5E7, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd06/nonmatchings/1C", func_8017D0B4);
