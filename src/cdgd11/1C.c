// 1C.c -- BIN\CDGD.BIN entry 11, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd11/1C.h"

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4A4

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
func_8017C52C

Moves the camera eye and target over 32 frames
================
*/
void func_8017C52C( UnkCtx_80071C48 *ctx )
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
func_8017C590

Sets up the camera moves
================
*/
void func_8017C590( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017C5CC

Sets up the camera moves
================
*/
void func_8017C5CC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x25800;
    ctx->unk_7048.unk_1C.vz = -0x32000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = 0;
    ctx->unk_7084.unk_1C.vz = 0xFA00;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017C62C);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017C780);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017CBF8);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017CD2C);

/*
================
func_8017CE30

Command callback
================
*/
void func_8017CE30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2194( ctx, target, 0x10, 1, 7, 0x85, 0x85 );
    func_800A2470( ctx, target, 6, 1, 0xA );
}

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017CEA0);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017CFC8);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017D490);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017D7B0);

INCLUDE_ASM("asm/cdgd11/nonmatchings/1C", func_8017D8A8);
