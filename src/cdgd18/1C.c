// 1C.c -- BIN\CDGD.BIN entry 18, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd18/1C.h"

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C49C

Sets up the camera moves
================
*/
void func_8017C49C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x2B400;
    ctx->unk_7048.unk_1C.vy = -0x11000;
    ctx->unk_7048.unk_1C.vz = 0x37000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0xFA) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C52C

Sets up the camera moves
================
*/
void func_8017C52C( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 8;
    ctx->unk_7048.unk_4 = 8;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

/*
================
func_8017C568

Sets up the camera moves
================
*/
void func_8017C568( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x1200;
    ctx->unk_7048.unk_1C.vz = 0x15000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8800;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C5C8

Sets up the camera moves
================
*/
void func_8017C5C8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0;
    ctx->unk_7048.unk_1C.vy = -0x1200;
    ctx->unk_7048.unk_1C.vz = 0x15000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8800;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017C628);

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017C760);

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017CBB4);

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017CCC0);

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017D0E8);

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017D1E0);

/*
================
func_8017D480

Starts effect 0x629: 1 entry
================
*/
s32 func_8017D480( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x57;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x629, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017D52C);
