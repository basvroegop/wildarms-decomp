// 1C.c -- BIN\CDGD.BIN entry 20, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd20/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C4BC

Command callback: moves the camera eye over 30 frames, and puts the camera target 0x9C above
the unit
================
*/
void func_8017C4BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
func_8017C544

Moves the camera eye and target over 32 frames
================
*/
void func_8017C544( UnkCtx_80071C48 *ctx )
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
func_8017C5A8

Sets up the camera moves
================
*/
void func_8017C5A8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x27000;
    ctx->unk_7048.unk_1C.vy = -0x8400;
    ctx->unk_7048.unk_1C.vz = 0xD000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0x17000;
    ctx->unk_7084.unk_1C.vy = -0xE600;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1B000;
    ctx->unk_7048.unk_1C.vy = -0x34400;
    ctx->unk_7048.unk_1C.vz = -0x47000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xE600;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C674

Sets up the camera moves
================
*/
void func_8017C674( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x1E000;
    ctx->unk_7048.unk_1C.vy = -0x8400;
    ctx->unk_7048.unk_1C.vz = 0x9000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0x17000;
    ctx->unk_7084.unk_1C.vy = -0xE600;
    ctx->unk_7084.unk_1C.vz = 0;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C6DC

Sets up the camera moves
================
*/
void func_8017C6DC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x44200;
    ctx->unk_7048.unk_1C.vy = -0x13400;
    ctx->unk_7048.unk_1C.vz = -0x46C00;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0xDC00;
    ctx->unk_7084.unk_1C.vz = 0xFA00;
    ctx->unk_7084.unk_0 = 32;
    ctx->unk_7084.unk_4 = 32;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C744

Starts effect 0x5F1 on target (one entry of kind 0 at its place plus its offset, x and y
cleared, 16 frames left; the effect's timer 0x78), clears the colour D_8017D8E8 and fades the
screen to (0x80, 0, 0) over 0x40 frames
================
*/
s32 func_8017C744( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x5F1, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x78;
    }
    D_8017D8E8 = D_8017D8EC = D_8017D8F0 = 0;
    func_80088728( ctx, 0x80, 0, 0, 0x40, 0 );
    return 0;
}

/*
================
func_8017C874

Starts effect 0x65 1 time(s), four frames apart: 4 entries of kind 0x6A at pos
================
*/
s32 func_8017C874( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x6A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x65, 4, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_8 = 0x10;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017C960);

/*
================
func_8017CB20

Starts effect 0x5F2 on target: one entry of kind 0x61 at its place plus its offset, with x and
y then cleared
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x61;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vx = 0;
    entry.unk_4.unk_C.vy = 0;
    id = func_800A1C6C( ctx, 0x5F2, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
}

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017CBDC);

/*
================
func_8017CE9C

Starts effect 0x62C four times, four frames apart: 16 entries of kind 0x35 or 0x53 (at
random) at pos, raised by 0x1C2 and moved 0xA forward; the records' D_8012D3F0 word unk_C
is 4
================
*/
s32 func_8017CE9C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = ( rand() & 1 ) ? 0x53 : 0x35;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = ( pos->vy - 0x1C2 ) << 8;
        entries[i].unk_4.unk_C.vz = ( pos->vz + 0xA ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x62C, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = 4;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017CFC8);

/*
================
func_8017D3CC

Starts effect 0x62D: four entries of kinds 0x4A..0x4D at pos, turning one way and the other;
the effect's timer 8
================
*/
s32 func_8017D3CC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 4 - i;
        if ( i & 1 ) {
            entries[i].unk_4.unk_8 = 0x10;
        } else {
            entries[i].unk_4.unk_8 = -0x10;
        }
        entries[i].unk_4.unk_0 = 0;
    }
    id = func_800A1C6C( ctx, 0x62D, 4, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd20/nonmatchings/1C", func_8017D49C);
