// 1C.c -- BIN\CDGD.BIN entry 4, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd04/1C.h"

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C6AC

Sets up the camera moves
================
*/
void func_8017C6AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x23200;
    ctx->unk_7048.unk_2C.vy = -0x10600;
    ctx->unk_7048.unk_2C.vz = 0x2EA00;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0xFA) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C70C

Sets up the camera moves
================
*/
void func_8017C70C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x29A00;
    ctx->unk_7048.unk_1C.vy = 0;
    ctx->unk_7048.unk_1C.vz = 0xB200;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x86 ) << 8);
    ctx->unk_7084.unk_1C.vz = unit->unk_14 << 8;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C780

Sets up the camera moves
================
*/
void func_8017C780( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x15200;
    ctx->unk_7048.unk_1C.vy = -0x18600;
    ctx->unk_7048.unk_1C.vz = -0x3D600;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8A00;
    ctx->unk_7084.unk_1C.vz = -0x7000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C7E8

Sets up the camera moves
================
*/
void func_8017C7E8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x15200;
    ctx->unk_7048.unk_2C.vy = -0x18600;
    ctx->unk_7048.unk_2C.vz = -0x3D600;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x8A00;
    ctx->unk_7084.unk_2C.vz = -0x7000;
    ctx->unk_710A = 0;
}

/*
================
func_8017C830

Sets up the camera moves
================
*/
void func_8017C830( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x31200;
    ctx->unk_7048.unk_1C.vy = -0x5600;
    ctx->unk_7048.unk_1C.vz = -0x19600;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x40 ) << 8);
    ctx->unk_7084.unk_1C.vz = ((unit->unk_14 + 0x28) << 8);
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C8B0

Sets up the camera moves
================
*/
void func_8017C8B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x18200;
    ctx->unk_7048.unk_1C.vy = -0x5600;
    ctx->unk_7048.unk_1C.vz = -0x10800;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x50 ) << 8);
    ctx->unk_7084.unk_1C.vz = ((unit->unk_14 + 0x38) << 8);
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C930

Sets up the camera moves
================
*/
void func_8017C930( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x2C200;
    ctx->unk_7048.unk_2C.vy = -0x5600;
    ctx->unk_7048.unk_2C.vz = 0x38800;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0xB400;
    ctx->unk_7084.unk_2C.vz = 0xFE00;
    ctx->unk_710A = 0;
}

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017C974);

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017CA30);

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017CC28);

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017CD4C);

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017D0A8);

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017D180);
