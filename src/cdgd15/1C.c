// 1C.c -- BIN\CDGD.BIN entry 15, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd15/1C.h"

INCLUDE_ASM("asm/cdgd15/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C39C

Sets up the camera moves
================
*/
void func_8017C39C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = 0;
    ctx->unk_7048.unk_2C.vy = 0x4B000;
    ctx->unk_7048.unk_2C.vz = -0x32000;
    ctx->unk_7048.unk_1C.vx = -0x1F400;
    ctx->unk_7048.unk_1C.vy = -0x4B000;
    ctx->unk_7048.unk_1C.vz = 0x4B000;
    ctx->unk_7048.unk_0 = 32;
    ctx->unk_7048.unk_4 = 32;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = (( unit->unk_10 - 0x96 ) << 8);
    ctx->unk_7084.unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_710A = 0;
}

/*
================
func_8017C424

Sets up the camera moves
================
*/
void func_8017C424( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x4AC00;
    ctx->unk_7048.unk_1C.vy = -0x14200;
    ctx->unk_7048.unk_1C.vz = 0x34000;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = -0x1000;
    ctx->unk_7084.unk_1C.vy = -0x9600;
    ctx->unk_7084.unk_1C.vz = 0x4600;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C490

Sets up the camera moves
================
*/
void func_8017C490( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = 0x4AC00;
    ctx->unk_7048.unk_1C.vy = -0x14200;
    ctx->unk_7048.unk_1C.vz = 0x34000;
    ctx->unk_7048.unk_0 = 64;
    ctx->unk_7048.unk_4 = 64;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0x1000;
    ctx->unk_7084.unk_1C.vy = -0x9600;
    ctx->unk_7084.unk_1C.vz = 0x4600;
    ctx->unk_7084.unk_0 = 64;
    ctx->unk_7084.unk_4 = 64;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C4FC

Starts effect 0x609 from unit to target: one entry of kind 0 from pos moved by (0, -0xC800,
-0x5000) to target's place plus its offset, on the ground and in line with pos, over 8 frames
================
*/
s32 func_8017C4FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
            entries[i].unk_4.unk_C.vz = pos->vz - 0x5000;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_4 = 8;
            entries[i].unk_4.unk_0 = 8;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
        }
        id = func_800A1C6C( ctx, 0x609, 1, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd15/nonmatchings/1C", func_8017C65C);

/*
================
func_8017CA80

Starts effect 0x60A: 1 entry
================
*/
s32 func_8017CA80( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 1;
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    id = func_800A1C6C( ctx, 0x60A, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd15/nonmatchings/1C", func_8017CB10);

/*
================
func_8017CEBC

Starts effect 0x60B: 1 entry
================
*/
s32 func_8017CEBC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_4 = 16;
    }
    id = func_800A1C6C( ctx, 0x60B, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 60;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd15/nonmatchings/1C", func_8017CF58);

/*
================
func_8017D0C0

Starts effect 0x60C: one entry of kind 0x5D
================
*/
void func_8017D0C0( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = -0x25800;
    entry.unk_4.unk_C.vz = pos->vz;
    func_800A1C6C( ctx, 0x60C, 1, &entry );
}

INCLUDE_ASM("asm/cdgd15/nonmatchings/1C", func_8017D114);

/*
================
func_8017D360

Starts effect 0x60D four times, four frames apart: 16 entries of kind 0x4E at pos, raised by
0x8C and moved 0xC8 back (in 1/256 units); the records' D_8012D3F0 word unk_C is 4
================
*/
s32 func_8017D360( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x4E;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0x8C00;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xC800;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x60D, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = 4;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd15/nonmatchings/1C", func_8017D46C);
