// 1C.c -- BIN\CDGD.BIN entry 4, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd04/1C.h"

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017C01C);

/*
================
func_8017C6AC

Sets up the camera moves
================
*/
void func_8017C6AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_2C.vx = -0x23200;
    ctx->unk_7048.unk_2C.vy = -0x10600;
    ctx->unk_7048.unk_2C.vz = 0x2EA00;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7084.unk_2C.vz = ((unit->unk_14 + 0xFA) << 8);
    ctx->unk_710A = 0;
}

/*
================
func_8017C70C

Sets up the camera moves
================
*/
void func_8017C70C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x29A00;
    ctx->unk_7048.unk_1C.vy = 0;
    ctx->unk_7048.unk_1C.vz = 0xB200;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x86 ) << 8);
    ctx->unk_7084.unk_1C.vz = unit->unk_14 << 8;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C780

Sets up the camera moves
================
*/
void func_8017C780( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_1C.vx = -0x15200;
    ctx->unk_7048.unk_1C.vy = -0x18600;
    ctx->unk_7048.unk_1C.vz = -0x3D600;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = 0;
    ctx->unk_7084.unk_1C.vy = -0x8A00;
    ctx->unk_7084.unk_1C.vz = -0x7000;
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C7E8

Sets up the camera moves
================
*/
void func_8017C7E8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x15200;
    ctx->unk_7048.unk_2C.vy = -0x18600;
    ctx->unk_7048.unk_2C.vz = -0x3D600;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0x8A00;
    ctx->unk_7084.unk_2C.vz = -0x7000;
    ctx->unk_710A = 0;
}

/*
================
func_8017C830

Sets up the camera moves
================
*/
void func_8017C830( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x31200;
    ctx->unk_7048.unk_1C.vy = -0x5600;
    ctx->unk_7048.unk_1C.vz = -0x19600;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x40 ) << 8);
    ctx->unk_7084.unk_1C.vz = ((unit->unk_14 + 0x28) << 8);
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C8B0

Sets up the camera moves
================
*/
void func_8017C8B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7048.unk_1C.vx = -0x18200;
    ctx->unk_7048.unk_1C.vy = -0x5600;
    ctx->unk_7048.unk_1C.vz = -0x10800;
    ctx->unk_7048.unk_0 = 16;
    ctx->unk_7048.unk_4 = 16;
    ctx->unk_7048.unk_8 = 0;
    ctx->unk_7108 = 4;
    ctx->unk_7084.unk_1C.vx = unit->unk_C << 8;
    ctx->unk_7084.unk_1C.vy = (( unit->unk_10 - 0x50 ) << 8);
    ctx->unk_7084.unk_1C.vz = ((unit->unk_14 + 0x38) << 8);
    ctx->unk_7084.unk_0 = 16;
    ctx->unk_7084.unk_4 = 16;
    ctx->unk_7084.unk_8 = 0;
    ctx->unk_710A = 4;
}

/*
================
func_8017C930

Sets up the camera moves
================
*/
void func_8017C930( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7048.unk_2C.vx = -0x2C200;
    ctx->unk_7048.unk_2C.vy = -0x5600;
    ctx->unk_7048.unk_2C.vz = 0x38800;
    ctx->unk_7108 = 0;
    ctx->unk_7084.unk_2C.vx = 0;
    ctx->unk_7084.unk_2C.vy = -0xB400;
    ctx->unk_7084.unk_2C.vz = 0xFE00;
    ctx->unk_710A = 0;
}

/*
================
func_8017C974

Starts effect 0x5F3 from unit to target: one entry of kind 0x5D at pos moved by (dy, dz)
and raised by 0x258
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C974( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos, s32 dy, s32 dz )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = pos->vy + ( dy << 8 ) - 0x25800;
    entry.unk_4.unk_C.vz = pos->vz + ( dz << 8 );
    id = func_800A1C6C( ctx, 0x5F3, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017CA30);

/*
================
func_8017CC28

Starts effect 0x5F4 from unit to target: one entry of kind 0x5D from pos moved by (0, -0x8200,
-0x7800) to target's place plus its offset; the effect's timer is the move's length
================
*/
void func_8017CC28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = pos->vy - 0x8200;
    entry.unk_4.unk_C.vz = pos->vz - 0x7800;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x5F4, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = func_8006CFF4( &entry.unk_4 );
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017CD4C);

/*
================
func_8017D0A8

Starts effect 0x5F5 from unit to target: one entry of kind 0x5D at target's place plus its
offset, at height -0x25800
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D0A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy = -0x25800;
    id = func_800A1C6C( ctx, 0x5F5, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

INCLUDE_ASM("asm/cdgd04/nonmatchings/1C", func_8017D180);
