// 1C.c -- BIN\CDGD.BIN entry 8, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd08/1C.h"

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C3EC

Sets up the camera moves
================
*/
void func_8017C3EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0xFA00;
    ctx->unk_7048.unk_2C.vy = -0x4600;
    ctx->unk_7048.unk_2C.vz = -0x3E800;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0xE6 ) << 8);
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C448

Sets up the camera moves
================
*/
void func_8017C448( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0xFA00;
    ctx->unk_7048.unk_2C.vy = -0x9C400;
    ctx->unk_7048.unk_2C.vz = -0x3E800;
    ctx->unk_7108 = 0;
}

/*
================
func_8017C474

Sets up the camera moves
================
*/
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    ctx->unk_7048.unk_2C.vx = -0x2EA00;
    ctx->unk_7048.unk_2C.vy = 0x35C00;
    ctx->unk_7048.unk_2C.vz = -0x1C800;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = target->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = ( target->unk_10 - 0x166 ) << 8;
    ctx->unk_7084.unk_2C.vz = target->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C4D4

Sets up the camera moves
================
*/
void func_8017C4D4( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = 0x25800;
    ctx->unk_7048.unk_2C.vy = -0x1F400;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = 0x29800;
    ctx->unk_7048.unk_1C.vy = -0x48400;
    ctx->unk_7048.unk_1C.vz = -0x32000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = 0;
    ctx->unk_7084.unk_2C.vz = 0xFA00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C544

Sets up the camera moves
================
*/
void func_8017C544( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = -0x1400;
    ctx->unk_7048.unk_2C.vz = 0x4B000;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0x1C2 ) << 8);
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C598

Starts effect 0x5E8: 1 entry
================
*/
s32 func_8017C598( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 1;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
    }
    id = func_800A1C6C( ctx, 0x5E8, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017C644);

/*
================
func_8017C9DC

Starts effect 0x5E9 on target: one entry of kind 2 at its place plus its offset, with x and y
then cleared; the effect's timer 4
================
*/
s32 func_8017C9DC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 2;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
    }
    id = func_800A1C6C( ctx, 0x5E9, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017CAD0);

/*
================
func_8017CE7C

Starts effect 0x5EA: 1 entry
================
*/
s32 func_8017CE7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = ( pos->vz - 0x320 ) << 8;
    }
    id = func_800A1C6C( ctx, 0x5EA, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 2;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017CF28);
