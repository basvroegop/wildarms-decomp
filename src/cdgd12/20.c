// 20.c -- BIN\CDGD.BIN entry 12, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd12/20.h"

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017C020);

/*
================
func_8017C47C

Sets up the camera moves
================
*/
void func_8017C47C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0xD000;
    ctx->unk_7048.unk_1C.vz = 0xE000;
    ctx->unk_7048.unk_0 = 24;
    ctx->unk_7048.unk_4 = 24;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

void func_8017C504(void) {
}

void func_8017C50C(void) {
}

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x42400;
    ctx->unk_7048.unk_1C.vy = -0x34200;
    ctx->unk_7048.unk_1C.vz = 0x3D000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x9B00;
    ctx->unk_7084.unk_1C.vz = 0x5600;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C57C

Sets up the camera moves
================
*/
void func_8017C57C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0xD000;
    ctx->unk_7048.unk_1C.vz = 0xE000;
    ctx->unk_7048.unk_0 = 24;
    ctx->unk_7048.unk_4 = 24;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x19C00;
    ctx->unk_7048.unk_1C.vy = -0x10200;
    ctx->unk_7048.unk_1C.vz = -0x3A000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x6B00;
    ctx->unk_7084.unk_1C.vz = -0x1A00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017C668);

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017C79C);

/*
================
func_8017CA14

Starts effect 0x5F7: 1 entry
================
*/
s32 func_8017CA14( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    id = func_800A1C6C( ctx, 0x5F7, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017CA9C);

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017CE30);

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017CF40);

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017D270);

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017D3BC);
