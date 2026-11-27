// 1C.c -- BIN\CDGD.BIN entry 10, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd10/1C.h"

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4A4

Moves the camera eye over 32 frames, and puts the camera target at the unit
================
*/
void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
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
func_8017C528

Sets up the camera moves
================
*/
void func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x3200;
    ctx->unk_7048.unk_1C.vz = 0x32000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = ( unit->unk_10 - 0x64 ) << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C598

Sets up the camera moves
================
*/
void func_8017C598( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x28400;
    ctx->unk_7048.unk_1C.vy = -0x8200;
    ctx->unk_7048.unk_1C.vz = 0x36000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = -0x2000;
    ctx->unk_7084.unk_1C.vy = -0x8C00;
    ctx->unk_7084.unk_1C.vz = 0x600;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x3A400;
    ctx->unk_7048.unk_1C.vy = -0x11200;
    ctx->unk_7048.unk_1C.vz = 0x28000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xAC00;
    ctx->unk_7084.unk_1C.vz = 0x600;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017C66C);

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017C79C);

/*
================
func_8017CB98

Starts effect 0x5FD: 10 entries
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    id = func_800A1C6C( ctx, 0x5FD, 10, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
    }
}

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017CC2C);

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017D044);

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017D16C);

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017D554);

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017D64C);

/*
================
func_8017D798

Starts effect 0x621: one entry of kind 0x64
================
*/
void func_8017D798( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 2;
    entry.unk_1 = 0x64;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_C.vz = pos->vz;
    func_800A1C6C( ctx, 0x621, 1, &entry );
}

INCLUDE_ASM("asm/cdgd10/nonmatchings/1C", func_8017D7E4);
