// AC.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/AC.h"

#include <abs.h>

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017C0AC);

/*
================
func_8017C608

Sets the colour matrix D_80180AFC: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C608( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_80180AFC.m[0][0] = D_80180AFC.m[1][1] = D_80180AFC.m[2][2] = ONE;
        D_80180AFC.m[1][0] = D_80180AFC.m[2][0] = 0;
    } else {
        D_80180AFC.m[1][1] = D_80180AFC.m[2][2] = 0;
        D_80180AFC.m[0][0] = r;
        D_80180AFC.m[1][0] = g;
        D_80180AFC.m[2][0] = b;
    }
}

/*
================
func_8017C680
================
*/
void func_8017C680( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B24.vx = arg0;
    D_80180B24.vy = arg1;
    D_80180B24.vz = arg2;
    D_80180B2C.vx = arg3;
    D_80180B2C.vy = arg4;
    D_80180B2C.vz = arg5;
}

/*
================
func_8017C6C0
================
*/
void func_8017C6C0( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B34.vx = arg0;
    D_80180B34.vy = arg1;
    D_80180B34.vz = arg2;
    D_80180B3C.vx = arg3;
    D_80180B3C.vy = arg4;
    D_80180B3C.vz = arg5;
}

/*
================
func_8017C700
================
*/
void func_8017C700( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B44 = arg0 << 8;
    D_80180B48 = arg1 << 8;
    D_80180B4C = arg2 << 8;
    D_80180B50 = arg3;
    D_80180B54 = arg4;
    D_80180B58 = arg5;
}

/*
================
func_8017C74C

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017C74C( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz )
{
    UnkMove_8006C250 *move;
    s32 yaw;
    s32 pitch;

    move = &entry->unk_4;
    yaw = ratan2( move->unk_C.vx / 256 - move->unk_1C.vx / 256,
                  move->unk_C.vz / 256 - move->unk_1C.vz / 256 ) + 0x800;
    pitch = ratan2( move->unk_1C.vy / 256 - move->unk_C.vy / 256,
                    ABS( move->unk_1C.vz / 256 - move->unk_C.vz / 256 ) ) + 0x800;
    model->unk_4.unk_4.vx = ( pitch + rx + 0x1000 ) % 0x1000;
    model->unk_4.unk_4.vy = ( yaw + ry + 0x1000 ) % 0x1000;
    model->unk_4.unk_4.vz = ( rz + 0x1000 ) % 0x1000;
}

/*
================
func_8017C910

Places a move between its start unk_1C and its end unk_C, by the frames left: what
func_8006C250 (55710) does, without the step
================
*/
void func_8017C910( UnkMove_8006C250 *move )
{
    move->unk_2C.vx = move->unk_1C.vx + ( move->unk_C.vx - move->unk_1C.vx ) * move->unk_4 / move->unk_0;
    move->unk_2C.vy = move->unk_1C.vy + ( move->unk_C.vy - move->unk_1C.vy ) * move->unk_4 / move->unk_0;
    move->unk_2C.vz = move->unk_1C.vz + ( move->unk_C.vz - move->unk_1C.vz ) * move->unk_4 / move->unk_0;
}

/*
================
func_8017CA10

Spawns effect 0x3E8 on unit
================
*/
void func_8017CA10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 flags )
{
    D_80180B7C.unk_0 = flags | 1;
    D_80180B7C.unk_18 = 0x3E8;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x50;
    D_80180B7C.unk_C = arg2;
    D_80180B7C.unk_4 = 0x10;
    D_80180B7C.unk_5 = 0x10;
    D_80180B7C.unk_9 = 0;
    D_80180B7C.unk_8 = 0;
    D_80180B7C.unk_10 = 0;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, unit, unit );
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CAAC);

/*
================
func_8017CB80

Spawns effect 0x3EA from pos[0] to pos[1]
================
*/
void func_8017CB80( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags )
{
    D_80180B7C.unk_18 = 0x3EA;
    D_80180B7C.unk_6 = 4;
    D_80180B7C.unk_7 = kind;
    D_80180B7C.unk_4 = arg3;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_1C = pos;
    D_80180B7C.unk_20 = pos + 1;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    D_80180B7C.unk_0 = flags | 0x1000001;
    D_80180B7C.unk_9 = arg4;
    D_80180B7C.unk_8 = arg4;
    D_80180B7C.unk_10 = arg5;
    func_8017C0AC( ctx, NULL, NULL );
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017CC44);

/*
================
func_8017CDE4

Command callback
================
*/
void func_8017CDE4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x10, 3, 0x10, 0x66, 0x66 );
    func_800889E8( ctx, 0x20, 6 );
    func_80079FE4( ctx, 0x20 );
    func_800887AC( ctx, 0x20 );
}

/*
================
func_8017CE6C

Command callback: light vectors D_80180B24 (0x2000, 0x2000, 0x2000), then spawns effect 0x3EB
from unit's place to the place of its command's target
================
*/
s32 func_8017CE6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    VECTOR from;
    VECTOR to;

    from = func_80071A8C( unit )->unk_2C;
    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &to );
    func_8017C680( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80180B7C.unk_0 = 0x9020003;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x62;
    D_80180B7C.unk_4 = 3;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 8;
    D_80180B7C.unk_8 = 8;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_10 = 2;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    D_80180B7C.unk_1C = &from;
    D_80180B7C.unk_20 = &to;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017CFC8

Command callback: light 0 at (0x1000, 0, 0), then effects 0x3E9 and 0x3E8 on unit
================
*/
s32 func_8017CFC8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, unit, 0, 0, 0x44006 );
    func_8017CA10( ctx, unit, 5, 8 );
    return 0;
}

/*
================
func_8017D040

Command callback: light 0 at (0x1000, 0, 0), effects 0x3E9 and 0x3E8 on target
================
*/
s32 func_8017D040( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 9 );
    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, target, 0, 0, 4 );
    func_800A2194( ctx, target, 0x10, 1, 5, 0x50, 0x51 );
    func_8017CA10( ctx, target, 5, 0 );
    func_800A1C3C( ctx, target, unit );
    return 0;
}

/*
================
func_8017D104

Command callback: light vectors D_80180B24 (0x2000, 0x2000, 0x2000), spawns effect 0x3EB from
unit to target, func_800A1C3C, sound 0x1F
================
*/
void func_8017D104( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8017C680( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80180B7C.unk_0 = 0xC000001;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x63;
    D_80180B7C.unk_4 = 5;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 0x20;
    D_80180B7C.unk_8 = 0x20;
    D_80180B7C.unk_C = 0x14;
    D_80180B7C.unk_10 = 4;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, unit, target );
    func_800A1C3C( ctx, target, unit );
    func_800641E0( 0x1F );
}

/*
================
func_8017D214

Command callback: spawns effect 0x3EB from the spawn record
================
*/
s32 func_8017D214( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    D_80180B7C.unk_0 = 0xC003;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x5A;
    D_80180B7C.unk_4 = 1;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 0x20;
    D_80180B7C.unk_8 = 0x20;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_10 = 5;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    D_80180B7C.unk_1C = NULL;
    D_80180B7C.unk_20 = NULL;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017D2C8

Command callback: effect 0x3EC from unit to target (8 entries of kind 0x4F at target's place on
the ground, 4 frames left; the effect's timer 2), then effect 0x3E8 on target
================
*/
s32 func_8017D2C8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 4;
    }
    id = func_800A1C6C( ctx, 0x3EC, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 2;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    func_8017CA10( ctx, target, 7, 0x30 );
    return 0;
}

/*
================
func_8017D408

Command callback: light 0 at (0x1000, 0, 0), effect 0x3E9 on target, then effect 0x3ED on it: 8
entries of kind 0x4F at its place plus its offset, on the ground, 0x100 frames left; the
effect's timer 3
================
*/
s32 func_8017D408( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, target, 0, 0, 0x4006 );
    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 0x100;
    }
    id = func_800A1C6C( ctx, 0x3ED, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 3;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

void func_8017D54C(void) {
}

/*
================
func_8017D554

Spawns effect 0x3EB from the spawn record
================
*/
s32 func_8017D554( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    D_80180B7C.unk_0 = 0x400C003;
    D_80180B7C.unk_18 = 0x3EB;
    D_80180B7C.unk_6 = 2;
    D_80180B7C.unk_7 = 0x45;
    D_80180B7C.unk_4 = 2;
    D_80180B7C.unk_C = 0;
    D_80180B7C.unk_5 = 1;
    D_80180B7C.unk_9 = 0x10;
    D_80180B7C.unk_8 = 0x10;
    D_80180B7C.unk_10 = 7;
    D_80180B7C.unk_B = 0;
    D_80180B7C.unk_14 = 0;
    D_80180B7C.unk_16 = 0;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017D5FC

Command callback
================
*/
s32 func_8017D5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2194( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    func_800A2470( ctx, target, 0, 2, 0xA );
    return 0;
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D674);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017D7F0);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017DCDC);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E32C);

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E5C8);

/*
================
func_8017E8B8

Entry step: at step 1 makes the entry an 8-frame move starting i * 8 + 8 frames on, raised by
i * 0x3200, scaled by 0x200, and the last entry moves the record on; at step 2 drops the
entry. Then places the model, turned 0x800. Returns 1 while the entry lives (nothing for other
steps)
================
*/
s32 func_8017E8B8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 live;

    switch ( rec->unk_0 ) {
    case 1:
        move->unk_0 = 8;
        move->unk_4 = i * 8 + 8;
        move->unk_C.vy += -i * 0x3200;
        move->unk_1C.vy += -i * 0x3200;
        func_8006D090( move, 0x200 );
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            rec->unk_0++;
        }
        break;
    case 2:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    func_8017C74C( entry, model, 0, 0x800, 0 );
    return live;
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017E9D0);

/*
================
func_8017EDCC

Entry step: at steps 2 and 3 moves the entry and lifts it along a sine of its frames left by
the target's height; at step 4 by the unit's height, on a sine of twice the rate; at step 5 by
the unit's height. Each entry's model darkens by 32 per entry from 0xF0
================
*/
void func_8017EDCC( UnkEffect_800877E8 *rec, s32 i, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 rise = func_80071AF4( D_8012D3F0[n].unk_0 );
    s32 fall = func_80071AF4( target );

    switch ( rec->unk_0 - 1 ) {
    case 1:
    case 2:
        func_8017C910( move );
        move->unk_2C.vy -= rsin( move->unk_4 << 7 ) * fall / 4096;
        break;
    case 3:
        func_8017C910( move );
        move->unk_2C.vy -= rsin( ( move->unk_4 << 8 ) % 0x800 ) * rise / 4096;
        break;
    case 4:
        func_8017C910( move );
        move->unk_2C.vy -= rsin( move->unk_4 << 7 ) * rise / 4096;
        break;
    }
    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = -0x10 - i * 32;
    model->unk_1 |= 0x8;
}

INCLUDE_ASM("asm/cdef02/nonmatchings/AC", func_8017EF64);

/*
================
func_8017F198

The two func_80071AF4 calls are kept for nothing: their results are never used
================
*/
void func_8017F198( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;

    func_80071AF4( unit );
    func_80071AF4( target );
    if ( rec->unk_0 - 1 == 1 ) {
        model->unk_4.unk_1C.vy = 0x1000;
        model->unk_4.unk_1C.vx += 0x500;
        model->unk_4.unk_1C.vz += 0x500;
    }
    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4 * 15;
    model->unk_1 |= 8;
}
