// 20.c -- BIN\CDGD.BIN entry 13, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd13/20.h"

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017C020);

/*
================
func_8017C538

Moves the camera eye over 32 frames, and puts the camera target at the unit
================
*/
void func_8017C538( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x4B000;
    ctx->unk_7048.unk_1C.vz = 0x4B000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C5BC

Sets up the camera moves
================
*/
void func_8017C5BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C628

Sets up the camera moves
================
*/
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x4B000;
    ctx->unk_7048.unk_1C.vz = 0x56000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8C00;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C68C

Sets up the camera moves
================
*/
void func_8017C68C( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x4B000;
    ctx->unk_7048.unk_1C.vz = 0x56000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8C00;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C6F0

Sets up the camera moves
================
*/
void func_8017C6F0( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x56C00;
    ctx->unk_7048.unk_2C.vy = -0xA000;
    ctx->unk_7048.unk_2C.vz = 0;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8C00;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_710A = 0;
}

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017C72C);

/*
================
func_8017C844

Command callback
================
*/
void func_8017C844( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2194( ctx, target, 0x11, 2, 7, 0x85, 0x85 );
    func_800A2470( ctx, target, 6, 2, 0xA );
}

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017C8B4);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017CD24);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017CE84);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017CF70);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017D34C);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017D444);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017D880);

INCLUDE_ASM("asm/cdgd13/nonmatchings/20", func_8017D9A0);
