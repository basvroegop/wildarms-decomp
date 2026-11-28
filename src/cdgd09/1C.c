// 1C.c -- BIN\CDGD.BIN entry 9, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd09/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd09/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4AC

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C4AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = -0x16300;
    ctx->unk_7048.unk_1C.vy = -0x32000;
    ctx->unk_7048.unk_1C.vz = -0x38400;
    ctx->unk_7048.unk_0 = 30;
    ctx->unk_7048.unk_4 = 30;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = ( unit->unk_10 - 0x9C ) << 8;
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C534

Moves the camera eye and target over 32 frames
================
*/
void func_8017C534( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x34000;
    ctx->unk_7048.unk_1C.vy = -0xE400;
    ctx->unk_7048.unk_1C.vz = 0x46000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x12C00;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C598

Sets up the camera moves
================
*/
void func_8017C598( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x32400;
    ctx->unk_7048.unk_1C.vy = -0xE200;
    ctx->unk_7048.unk_1C.vz = 0x4B000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x9200;
    ctx->unk_7084.unk_1C.vz = 0x7600;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C600

Starts effect 0x613 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C600( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x613, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x14;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd09/nonmatchings/1C", func_8017C6F8);
#ifdef NON_MATCHING
/*
================
func_8017C6F8

Effect handler: while its timer runs, on every fourth frame starts func_8017C844 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then the record ends and takes one from D_800D3034
NON_MATCHING: group B (unused stack). The code is exact but retail's frame is 0x68, this one
0x28: 0x40 bytes of locals nothing reads, one UnkEffectEntry_80087A74 (as in cdef08
func_8017E008, also a caller of an effect starter). cdgd07's func_8017C82C and cdgd10's
func_8017D64C are this function on every other frame
================
*/
void func_8017C6F8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 3 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C844( ctx, &move->unk_2C );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        rec->unk_0 = 0;
        D_800D3034--;
    }
}
#endif

/*
================
func_8017C844

Starts effect 0x614: 1 entry
================
*/
s32 func_8017C844( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x57;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x614, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd09/nonmatchings/1C", func_8017C8FC);

/*
================
func_8017CD24

Starts effect 0x61F from unit on target: twelve entries of kind 0x62 from target's place plus
its offset, scattered (x by -0x7F..0x80, y by -0xCF..-0x51) at depth pos->vz - 0x190, to that
place pushed back by up to 0x1FF, 8 frames each, numbered 0..11 (unk_4.unk_8); the record
keeps both units
================
*/
s32 func_8017CD24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 12; i++ ) {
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
            entries[i].unk_4.unk_4 = 8;
            entries[i].unk_4.unk_0 = 8;
            entries[i].unk_4.unk_8 = j * 12 + i;
        }
        id = func_800A1C6C( ctx, 0x61F, 12, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd09/nonmatchings/1C", func_8017CF0C);
