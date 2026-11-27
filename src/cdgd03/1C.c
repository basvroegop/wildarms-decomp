// 1C.c -- BIN\CDGD.BIN entry 3, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd03/1C.h"

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C708

Sets up the camera moves
================
*/
void func_8017C708( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0x38C00;
    ctx->unk_7048.unk_2C.vy = -0xB000;
    ctx->unk_7048.unk_2C.vz = 0x1F000;
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x8000;
    ctx->unk_7048.unk_1C.vz = 0xFF00;
    ctx->unk_7048.unk_0 = 13;
    ctx->unk_7048.unk_4 = 13;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x7A00;
    ctx->unk_7084.unk_2C.vz = 0x3000;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xAA00;
    ctx->unk_7084.unk_1C.vz = -0xB000;
    ctx->unk_7084.unk_0 = 13;
    ctx->unk_7084.unk_4 = 13;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C794

Moves the camera eye and target over 16 frames
================
*/
void func_8017C794( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x21400;
    ctx->unk_7048.unk_1C.vy = -0x8000;
    ctx->unk_7048.unk_1C.vz = -0x4000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xAA00;
    ctx->unk_7084.unk_1C.vz = -0xB000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C7F8

Sets up the camera moves
================
*/
void func_8017C7F8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x25400;
    ctx->unk_7048.unk_1C.vy = -0xA000;
    ctx->unk_7048.unk_1C.vz = -0x32000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xAA00;
    ctx->unk_7084.unk_1C.vz = 0x4000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C860

Sets up the camera moves
================
*/
void func_8017C860( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0x19C00;
    ctx->unk_7048.unk_2C.vy = -0x14000;
    ctx->unk_7048.unk_2C.vz = 0x44000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x8A00;
    ctx->unk_7084.unk_2C.vz = 0x8000;
    ctx->unk_710A = 0;
}

/*
================
func_8017C8A8

Sets up the camera moves
================
*/
void func_8017C8A8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0x3C00;
    ctx->unk_7048.unk_2C.vy = -0x8000;
    ctx->unk_7048.unk_2C.vz = 0x19000;
    ctx->unk_7048.unk_1C.vx = -0xC400;
    ctx->unk_7048.unk_1C.vy = -0x8000;
    ctx->unk_7048.unk_1C.vz = 0x19000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x9A00;
    ctx->unk_7084.unk_2C.vz = -0x6000;
    ctx->unk_710A = 0;
}

/*
================
func_8017C910

Sets up the camera moves
================
*/
void func_8017C910( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x19400;
    ctx->unk_7048.unk_2C.vy = -0x15000;
    ctx->unk_7048.unk_2C.vz = -0x1F000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = -0x2000;
    ctx->unk_7084.unk_2C.vy = -0x9A00;
    ctx->unk_7084.unk_2C.vz = 0xD000;
    ctx->unk_7084.unk_1C.vx = -0x2000;
    ctx->unk_7084.unk_1C.vy = -0x9A00;
    ctx->unk_7084.unk_1C.vz = 0xD000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017C97C);

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017CC58);

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017D018);

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017D100);

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017D518);

INCLUDE_ASM("asm/cdgd03/nonmatchings/1C", func_8017D630);
