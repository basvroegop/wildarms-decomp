// 20.c -- BIN\CDGD.BIN entry 1, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd01/20.h"

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017C020);

/*
================
func_8017C838

Sets up the camera moves
================
*/
void func_8017C838( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x4B000;
    ctx->unk_7048.unk_1C.vz = 0x4B000;
    ctx->unk_7048.unk_0 = 128;
    ctx->unk_7048.unk_4 = 128;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C8BC

Sets up the camera moves
================
*/
void func_8017C8BC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x19000;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017C8FC

Sets up the camera moves
================
*/
void func_8017C8FC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x25800;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = 0;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C958

Sets up the camera moves
================
*/
void func_8017C958( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x4B000;
    ctx->unk_7048.unk_1C.vz = 0x4B000;
    ctx->unk_7048.unk_0 = 128;
    ctx->unk_7048.unk_4 = 128;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C9DC

Sets up the camera moves
================
*/
void func_8017C9DC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x19000;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017CA1C

Sets up the camera moves
================
*/
void func_8017CA1C( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x52600;
    ctx->unk_7048.unk_1C.vy = -0x20A00;
    ctx->unk_7048.unk_1C.vz = 0x3DB00;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xC800;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017CA80);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017CBF4);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017CEBC);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017CFA4);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017D3BC);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017D4A4);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017D6C0);

INCLUDE_ASM("asm/cdgd01/nonmatchings/20", func_8017D788);
