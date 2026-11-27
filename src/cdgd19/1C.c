// 1C.c -- BIN\CDGD.BIN entry 19, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd19/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x2AC00;
    ctx->unk_7048.unk_2C.vy = -0x10000;
    ctx->unk_7048.unk_2C.vz = 0xAA00;
    ctx->unk_7048.unk_1C.vx = -0x5C00;
    ctx->unk_7048.unk_1C.vy = -0x10000;
    ctx->unk_7048.unk_1C.vz = 0xAA00;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = ((unit->unk_C + 0x20) << 8);
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0x92 ) << 8);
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
    ctx->unk_7048.unk_1C.vx = 0x4E400;
    ctx->unk_7048.unk_1C.vy = -0xC200;
    ctx->unk_7048.unk_1C.vz = 0x2E000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = -0x12000;
    ctx->unk_7084.unk_1C.vy = -0x9200;
    ctx->unk_7084.unk_1C.vz = -0xFA00;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C608

Sets up the camera moves
================
*/
void func_8017C608( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x50400;
    ctx->unk_7048.unk_1C.vy = -0x1F200;
    ctx->unk_7048.unk_1C.vz = 0x21000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = -0x23000;
    ctx->unk_7084.unk_1C.vy = -0xE00;
    ctx->unk_7084.unk_1C.vz = -0xAA00;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C678

Starts effect 0x602 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C678( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 0x10;
    }
    id = func_800A1C6C( ctx, 0x602, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017C770);

/*
================
func_8017C8C8

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C8C8( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017C980

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C980( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x43;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 2;
        entries[i].unk_4.unk_8 = 0;
        entries[i].unk_4.unk_0 = 4;
    }
    id = func_800A1C6C( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017CA30);

/*
================
func_8017CE58

Starts effect 0x604: 8 entries
================
*/
s32 func_8017CE58( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx + 0xB400;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz + i * 0x1E00 - 0x1D600;
        entries[i].unk_4.unk_4 = i;
    }
    func_800A1C6C( ctx, 0x604, 8, entries );
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017CEE8);

/*
================
func_8017D0EC

Starts effect 0x62A from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017D0EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
            entries[i].unk_4.unk_C.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
            entries[i].unk_4.unk_C.vy += ( ( rand() & 0x7F ) - 0xCF ) << 8;
            entries[i].unk_4.unk_C.vz = ( pos->vz - 0x190 ) << 8;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_1C.vz += ( rand() & 0x1FF ) << 8;
            entries[i].unk_4.unk_4 = 0x12;
            entries[i].unk_4.unk_0 = 0x12;
            entries[i].unk_4.unk_8 = j * 8 + i;
        }
        id = func_800A1C6C( ctx, 0x62A, 8, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017D2C8);

/*
================
func_8017D57C

Starts effect 0x62B: one entry of kind 0x62 from pos to dest
================
*/
s32 func_8017D57C( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy;
            entries[i].unk_4.unk_C.vz = pos->vz;
            entries[i].unk_4.unk_1C.vx = dest->vx;
            entries[i].unk_4.unk_1C.vy = dest->vy;
            entries[i].unk_4.unk_1C.vz = dest->vz;
        }
        func_800A1C6C( ctx, 0x62B, 1, entries );
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017D66C);
