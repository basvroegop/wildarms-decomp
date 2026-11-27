// 1C.c -- BIN\CDGD.BIN entry 0, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd00/1C.h"

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C370

Sets up the camera moves
================
*/
void func_8017C370( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = ((unit->unk_C + 0x16C) << 8);
    ctx->unk_7048.unk_2C.vy = (( unit->unk_10 - 0xAA ) << 8);
    ctx->unk_7048.unk_2C.vz = ((unit->unk_14 + 0x270) << 8);
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0xAA ) << 8);
    ctx->unk_7084.unk_1C.vz = unit->unk_14 << 8;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C428

Sets up the camera moves
================
*/
void func_8017C428( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x7D000;
    ctx->unk_7048.unk_1C.vy = -0x67200;
    ctx->unk_7048.unk_1C.vz = 0x96000;
    ctx->unk_7048.unk_0 = 128;
    ctx->unk_7048.unk_4 = 128;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
}

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017C468);

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017C580);

/*
================
func_8017C938

Starts effect 0x5DD: 10 entries
================
*/
void func_8017C938( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
        entries[i].unk_4.unk_4 = delay;
    }
    for ( i = 0; i < 2; i++ ) {
        id = func_800A1C6C( ctx, 0x5DD, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017CA00);

/*
================
func_8017CE18

Starts effect 0x615: 1 entry
================
*/
s32 func_8017CE18( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_4 = 16;
    }
    id = func_800A1C6C( ctx, 0x615, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 120;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017CEC4);

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017CFB4);

/*
================
func_8017D140

Starts effect 0x616: 1 entry
================
*/
s32 func_8017D140( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x616, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017D1EC);
