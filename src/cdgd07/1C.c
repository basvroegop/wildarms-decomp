// 1C.c -- BIN\CDGD.BIN entry 7, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd07/1C.h"

#include <rand.h>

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

/*
================
func_8017C728

Starts effect 0x612 on target: one entry of kind 0 at its place plus its offset, x cleared and
y at -0x2800, 16 frames left; the effect's timer 60
================
*/
s32 func_8017C728( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
        entries[i].unk_4.unk_C.vy = -0x2800;
        entries[i].unk_4.unk_4 = 0x10;
    }
    id = func_800A1C6C( ctx, 0x612, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd07/nonmatchings/1C", func_8017C82C);
#ifdef NON_MATCHING
/*
================
func_8017C82C

Effect handler: while its timer runs, on every other frame starts func_8017C978 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then the record ends and takes one from D_800D3034
NON_MATCHING: group B (unused stack). The code is exact but retail's frame is 0x68, this one
0x28: 0x40 bytes of locals nothing reads, one UnkEffectEntry_80087A74 (as in cdef08
func_8017E008, also a caller of an effect starter). cdgd10's func_8017D64C is this function
================
*/
void func_8017C82C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 1 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C978( ctx, &move->unk_2C );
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
func_8017C978

Starts effect 0x65: four entries at pos, the first of kind 0x8A and the others of kind 0x81
================
*/
s32 func_8017C978( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = ( i != 0 ) ? 0x81 : 0x8A;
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

/*
================
func_8017CA78

Starts effect 0x61D on target: one entry of kind 0x53 at its place plus its offset, x cleared;
the effect's timer 30
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CA78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x53;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = i * -200;
        entries[i].unk_4.unk_C.vx = 0;
    }
    id = func_800A1C6C( ctx, 0x61D, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x1E;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = 0xCC;
        effect->unk_8[0].unk_4.unk_4 = 0;
    }
}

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
