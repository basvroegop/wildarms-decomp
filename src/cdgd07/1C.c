// 1C.c -- BIN\CDGD.BIN entry 7, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd07/1C.h"

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C578

Sets up the camera moves
================
*/
void func_8017C578( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0x38C00;
    ctx->unk_7048.unk_2C.vy = -0xB000;
    ctx->unk_7048.unk_2C.vz = 0x1F000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x7A00;
    ctx->unk_7084.unk_2C.vz = 0x3000;
    ctx->unk_710A = 0;
}

/*
================
func_8017C5BC

Moves the camera eye and target over 16 frames
================
*/
void func_8017C5BC( UnkCtx_80071C48 *ctx )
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
func_8017C620

Sets up the camera moves
================
*/
void func_8017C620( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x55800;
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
func_8017C680

Sets up the camera moves
================
*/
void func_8017C680( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0x38C00;
    ctx->unk_7048.unk_2C.vy = -0xB000;
    ctx->unk_7048.unk_2C.vz = 0x1F000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x7A00;
    ctx->unk_7084.unk_2C.vz = 0x3000;
    ctx->unk_710A = 0;
}

/*
================
func_8017C6C4

Sets up the camera moves
================
*/
void func_8017C6C4( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x26A00;
    ctx->unk_7048.unk_1C.vz = 0x36000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xAA00;
    ctx->unk_7084.unk_1C.vz = -0xF000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017C728);

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017C82C);

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017C978);

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017CA78);

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017CB88);

/*
================
func_8017CE9C

Starts effect 0x61E: 10 entries
================
*/
s32 func_8017CE9C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 0x20;
        entries[i].unk_1 = i;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_0 = i * -0x199;
        entries[i].unk_4.unk_4 = i * 3 + 1;
        entries[i].unk_4.unk_8 = 0x118;
    }
    func_800A1C6C( ctx, 0x61E, 10, entries );
    return 0;
}

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017CF34);
