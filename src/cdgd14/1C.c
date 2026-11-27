// 1C.c -- BIN\CDGD.BIN entry 14, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd14/1C.h"

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4F0

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C4F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
func_8017C578

Moves the camera eye and target over 32 frames
================
*/
void func_8017C578( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x34000;
    ctx->unk_7048.unk_1C.vy = -0xE400;
    ctx->unk_7048.unk_1C.vz = 0x46000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x12C00;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C5DC

Sets up the camera moves
================
*/
void func_8017C5DC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x43C00;
    ctx->unk_7048.unk_1C.vy = -0x16200;
    ctx->unk_7048.unk_1C.vz = 0x38000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x6400;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017C63C);

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017C79C);

/*
================
func_8017CAB8

Starts effect 0x608: 12 entries
================
*/
s32 func_8017CAB8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 0;
        if ( !( i & 3 ) ) {
            entries[i].unk_1 = 0x89;
        } else {
            entries[i].unk_1 = 0x80;
        }
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x608, 12, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017CB80);

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017CE14);

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017CFF0);

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017D354);

INCLUDE_ASM("asm/cdgd14/nonmatchings/1C", func_8017D444);
