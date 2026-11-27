// 1C.c -- BIN\CDGD.BIN entry 17, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd17/1C.h"

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4A0

Moves the camera eye over 32 frames, and puts the camera target at the unit
================
*/
void func_8017C4A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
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
func_8017C524

Sets up the camera moves
================
*/
void func_8017C524( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0x64 ) << 8);
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C594

Sets up the camera moves
================
*/
void func_8017C594( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x27C00;
    ctx->unk_7048.unk_1C.vy = -0x14200;
    ctx->unk_7048.unk_1C.vz = -0x50000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = -0xB000;
    ctx->unk_7084.unk_1C.vy = -0xA400;
    ctx->unk_7084.unk_1C.vz = -0x11A00;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017C604);

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017C6FC);

/*
================
func_8017C854

Starts effect 0x606: 1 entry
================
*/
s32 func_8017C854( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4E;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x606, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017C90C

Starts effect 0x606: 1 entry
================
*/
s32 func_8017C90C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x47;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 2;
        entries[i].unk_4.unk_8 = 0x200;
        entries[i].unk_4.unk_0 = 4;
    }
    id = func_800A1C6C( ctx, 0x606, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017C9C0);

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017CDE8);

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017CFC4);

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017D278);

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017D368);
