// 1C.c -- BIN\CDGD.BIN entry 20, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd20/1C.h"

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4BC

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C4BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
func_8017C544

Moves the camera eye and target over 32 frames
================
*/
void func_8017C544( UnkCtx_80071C48 *ctx )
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
func_8017C5A8

Sets up the camera moves
================
*/
void func_8017C5A8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x27000;
    ctx->unk_7048.unk_1C.vy = -0x8400;
    ctx->unk_7048.unk_1C.vz = 0xD000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0x17000;
    ctx->unk_7084.unk_1C.vy = -0xE600;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1B000;
    ctx->unk_7048.unk_1C.vy = -0x34400;
    ctx->unk_7048.unk_1C.vz = -0x47000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xE600;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C674

Sets up the camera moves
================
*/
void func_8017C674( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1E000;
    ctx->unk_7048.unk_1C.vy = -0x8400;
    ctx->unk_7048.unk_1C.vz = 0x9000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0x17000;
    ctx->unk_7084.unk_1C.vy = -0xE600;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C6DC

Sets up the camera moves
================
*/
void func_8017C6DC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x44200;
    ctx->unk_7048.unk_1C.vy = -0x13400;
    ctx->unk_7048.unk_1C.vz = -0x46C00;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xDC00;
    ctx->unk_7084.unk_1C.vz = 0xFA00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017C744);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017C874);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017C960);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017CB20);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017CBDC);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017CE9C);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017CFC8);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017D3CC);

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017D49C);
