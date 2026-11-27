// 20.c -- BIN\CDGD.BIN entry 12, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd12/20.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017C020);

/*
================
func_8017C47C

Sets up the camera moves
================
*/
void func_8017C47C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0xD000;
    ctx->unk_7048.unk_1C.vz = 0xE000;
    ctx->unk_7048.unk_0 = 24;
    ctx->unk_7048.unk_4 = 24;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

void func_8017C504(void) {
}

void func_8017C50C(void) {
}

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x42400;
    ctx->unk_7048.unk_1C.vy = -0x34200;
    ctx->unk_7048.unk_1C.vz = 0x3D000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x9B00;
    ctx->unk_7084.unk_1C.vz = 0x5600;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C57C

Sets up the camera moves
================
*/
void func_8017C57C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x1F400;
    ctx->unk_7048.unk_1C.vy = -0xD000;
    ctx->unk_7048.unk_1C.vz = 0xE000;
    ctx->unk_7048.unk_0 = 24;
    ctx->unk_7048.unk_4 = 24;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x19C00;
    ctx->unk_7048.unk_1C.vy = -0x10200;
    ctx->unk_7048.unk_1C.vz = -0x3A000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x6B00;
    ctx->unk_7084.unk_1C.vz = -0x1A00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C668

Starts effect 0x5F6: one entry of kind 0x24 from pos moved by (0x1400, -0x3200, -0xC800) to
target's place plus its offset at that height, x cleared; the effect's timer 0x73
================
*/
s32 func_8017C668( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0x24;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx + 0x1400;
        entries[i].unk_4.unk_C.vy = pos->vy - 0x3200;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xC800;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        entries[i].unk_4.unk_1C.vx = 0;
        entries[i].unk_4.unk_1C.vy = entries[i].unk_4.unk_C.vy;
    }
    id = func_800A1C6C( ctx, 0x5F6, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x73;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017C79C);

/*
================
func_8017CA14

Starts effect 0x5F7: 1 entry
================
*/
s32 func_8017CA14( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    id = func_800A1C6C( ctx, 0x5F7, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017CA9C);

/*
================
func_8017CE30

Starts effect 0x5F8 on target: one entry of kind 0x54 at its place plus its offset, x cleared;
the effect's timer 30
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CE30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x54;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = i * -200;
        entries[i].unk_4.unk_C.vx = 0;
    }
    id = func_800A1C6C( ctx, 0x5F8, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x1E;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = 0xCC;
        effect->unk_8[0].unk_4.unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017CF40);

/*
================
func_8017D270

Starts effect 0x5F9: 8 entries of kind 0x24 at pos, at a random height, turn and delay
================
*/
s32 func_8017D270( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 n )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 turn;
    s32 delay;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 0x24;
            entries[i].unk_1 = 2;
            turn = rand() & 0xFFF;
            delay = n / 4 + rand() % n;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vz = pos->vz;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0x3F ) + 0x14 ) << 8;
            entries[i].unk_4.unk_0 = turn;
            entries[i].unk_4.unk_8 = delay;
            entries[i].unk_4.unk_4 = ( rand() & 0x1F ) + 0x20;
        }
        func_800A1C6C( ctx, 0x5F9, 8, entries );
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd12/nonmatchings/20", func_8017D3BC);
