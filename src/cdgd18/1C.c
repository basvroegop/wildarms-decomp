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

/*
================
func_8017C628

Starts effect 0x5FF 4 times on target, the n-th with timer n: 16 entries of kind 0x4F at pos
moved by (0, 0x5000, -0xFA00), their unk_0 four times their index
================
*/
s32 func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy + 0x5000;
            entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
            entries[i].unk_4.unk_4 = 2;
            entries[i].unk_4.unk_0 = i * 4;
            entries[i].unk_4.unk_8 = 0x400;
        }
        id = func_800A1C6C( ctx, 0x5FF, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = j;
            D_8012D3F0[id].unk_0 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017C760);

/*
================
func_8017CBB4

Starts effect 0x600 four times, four frames apart: 16 entries of kind 0x15 at pos, raised by
0xC8 and moved 0xFA back (in 1/256 units); the records' D_8012D3F0 word unk_C is 4
================
*/
s32 func_8017CBB4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x15;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x600, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = 4;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd18/nonmatchings/1C", func_8017CCC0);

/*
================
func_8017D0E8

Starts effect 0x601 8 times, four frames apart: 16 entries at pos moved by (0, -0xC800,
-0xFA00), every fourth of kind 0x15 and the others of kind 0x16
================
*/
s32 func_8017D0E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].unk_1 = 0x15;
        } else {
            entries[i].unk_1 = 0x16;
        }
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 8; i++ ) {
        id = func_800A1C6C( ctx, 0x601, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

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
