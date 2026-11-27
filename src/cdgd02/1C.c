// 1C.c -- BIN\CDGD.BIN entry 2, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd02/1C.h"

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x3B000;
    ctx->unk_7048.unk_2C.vy = -0x12C00;
    ctx->unk_7048.unk_2C.vz = 0x4A000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0xA000;
    ctx->unk_7084.unk_2C.vy = -0xA800;
    ctx->unk_7084.unk_2C.vz = -0xFA00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C660

Sets up the camera moves
================
*/
void func_8017C660( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x3C000;
    ctx->unk_7048.unk_2C.vy = -0x3400;
    ctx->unk_7048.unk_2C.vz = 0x4A000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x15800;
    ctx->unk_7084.unk_2C.vz = -0x6A00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C6A4

Sets up the camera moves
================
*/
void func_8017C6A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x13400;
    ctx->unk_7048.unk_2C.vy = -0x8400;
    ctx->unk_7048.unk_2C.vz = 0x12700;
    ctx->unk_7048.unk_1C.vx = 0x22C00;
    ctx->unk_7048.unk_1C.vy = -0x8400;
    ctx->unk_7048.unk_1C.vz = 0x12700;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0x30 ) << 8);
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0xAA) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C730

Sets up the camera moves
================
*/
void func_8017C730( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x3F000;
    ctx->unk_7048.unk_2C.vy = -0x2C00;
    ctx->unk_7048.unk_2C.vz = 0x19000;
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0xC800;
    ctx->unk_7048.unk_1C.vz = -0x64000;
    ctx->unk_7048.unk_0 = 48;
    ctx->unk_7048.unk_4 = 48;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C7B8

Sets up the camera moves
================
*/
void func_8017C7B8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x73600;
    ctx->unk_7048.unk_1C.vy = -0x1B400;
    ctx->unk_7048.unk_1C.vz = -0x35900;
    ctx->unk_7048.unk_0 = 96;
    ctx->unk_7048.unk_4 = 96;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xB400;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C820

Sets up the camera moves
================
*/
void func_8017C820( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C854

Sets up the camera moves
================
*/
void func_8017C854( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_2C.vx = 0x46000;
    ctx->unk_7048.unk_2C.vy = -0x2A800;
    ctx->unk_7048.unk_2C.vz = -0x4E000;
    ctx->unk_7108 = 0;
}

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017C880);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017CA50);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017CD60);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017CE48);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017D260);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017D34C);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017D5D4);

INCLUDE_ASM("asm/cdgd02/nonmatchings/1C", func_8017D69C);
