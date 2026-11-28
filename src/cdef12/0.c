// 0.c -- BIN\CDEF.BIN entry 12, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef12/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0x4B0 from unit to target: seven pairs of entries (one of kind D_8017DCD8, one of
kind 0x4F) from unit's place to target's (each plus its offset), spread on a circle, each pair
after its delay D_8017DCD0, starting at a random pair; then sound 0x1A
================
*/
s32 func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[14];
    s32 i;
    s32 k;
    s32 angle;
    s32 id;

    k = ( rand() % 7 ) * 2;
    for ( i = 0; i < 14; i++ ) {
        if ( !( i & 1 ) ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = D_8017DCD8[k / 2];
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        angle = ( i / 2 ) * 0x249;
        entries[i].unk_4.unk_C.vx += ( rcos( angle ) / 128 ) << 8;
        entries[i].unk_4.unk_C.vy += ( rsin( angle ) / 128 ) << 8;
        entries[i].unk_4.unk_8 = D_8017DCD0[k / 2];
        k++;
        k %= 14;
    }
    id = func_800A1C6C( ctx, 0x4B0, 14, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017C258

Command callback
================
*/
void func_8017C258( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2310( ctx, target, 0x10, 2, 0xA, 0x50 );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C2D0

Starts effect 0x4B1 from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x92, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017C2D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x92;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x4B1, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017C414

Command callback
================
*/
void func_8017C414( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 2, 7, 0x87, 0x87 );
    func_800A2470( ctx, target, 8, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

/*
================
func_8017C4AC

Starts effect 0x4B2 from unit to target: 16 entries of kind 0x50 from target's place to unit's
(each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C4AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_1C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( unit ) );
    }
    id = func_800A1C6C( ctx, 0x4B2, 16, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017C5F0

Starts effect 0x4B3 from unit to target twice: six entries of kind 0x4F from unit's place to
target's (each plus its offset), each with a random unk_8 (-200..199) and frame count
(-320..-161); each record keeps both units, timer 0x80
================
*/
s32 func_8017C5F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[6];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 6; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
            entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_4 = 0;
            entries[i].unk_4.unk_8 = rand() % 400 - 200;
            entries[i].unk_4.unk_0 = rand() % 160 - 320;
        }
        id = func_800A1C6C( ctx, 0x4B3, 6, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = 0x80;
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017C7EC

Command callback
================
*/
void func_8017C7EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x27 );
    func_800A2ACC( ctx, target, 0x53, 0x53 );
    func_800A1C3C( ctx, target, unit );
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017C854);

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017CE3C);

/*
================
func_8017D3C0

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x4, model 4) placed, at scale
0x3000, as a 0x20-frame move with 0x20 + i * 4 frames left. Step 2: each entry counts down to
0x20, then (after func_800A1C3C on the record's target from its unit at 0x20) moves
(func_8006C250) and places its model, turned at random; it is dropped when its frames run out
(cdef11 func_8017CE9C with model 4). The record ends when no entry is left, and takes one from
D_800D3034
================
*/
void func_8017D3C0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x4;
                model->unk_2 = 4;
                func_8006CF9C( move, &model->unk_4 );
                move->unk_4 = i * 4 + 0x20;
                move->unk_0 = 0x20;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x3000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_4 != 0 ) {
                    if ( move->unk_4 == 0x20 ) {
                        func_800A1C3C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                                       D_8012D3F0[rec - D_800D2CDC].unk_0 );
                    }
                    if ( move->unk_4 <= 0x20 ) {
                        func_8006C250( move );
                        func_8006CF9C( move, &model->unk_4 );
                    } else {
                        move->unk_4--;
                    }
                    model->unk_4.unk_4.vx = rand() & 0xFFF;
                    model->unk_4.unk_4.vy = rand() & 0xFFF;
                    model->unk_4.unk_4.vz = rand() & 0xFFF;
                    if ( move->unk_4 > 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef12/nonmatchings/0", func_8017D6AC);
