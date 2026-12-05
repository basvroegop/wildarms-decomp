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

/*
================
func_8017C854

Effect handler, as cdef05 func_80180E80: step 1 turns each entry's model on (scale 0x8000, 0;
its unk_2 is the entry's delay) or shows its object, over 12 frames after a delay of i / 2 * 4.
The light D_8017DCF0 starts at 0x20. Step 2 counts each entry's delay down first (a waiting
entry does not count as left); a model then aims along its step and shrinks by 0x800 to 0, an
object steps, shows func_800A1BB0's kind 0, unk_1 every fourth frame and goes once its frames
run out. When nothing is left, the screen fades (func_8002DC34), the record ends, takes one from
D_800D3034, is freed and the colours go back; otherwise the camera looks at the first entry's
place
================
*/
void func_8017C854( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = entry->unk_4.unk_8;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                           entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vx = 0x8000;
                    model->unk_4.unk_1C.vy = 0;
                    entry->unk_4.unk_8 = i / 2 * 4;
                    entry->unk_4.unk_0 = 12;
                    entry->unk_4.unk_4 = 12;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_8 = i / 2 * 4;
                    entry->unk_4.unk_0 = 12;
                    entry->unk_4.unk_4 = 12;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        D_8017DCF0.r = D_8017DCF0.g = D_8017DCF0.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017DCF0.r, D_8017DCF0.g, D_8017DCF0.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( move->unk_8 != 0 ) {
                    move->unk_8--;
                } else if ( func_800A1778( entry, &model, &obj ) ) {
                    prev = move->unk_2C;
                    func_8006C250( move );
                    next = move->unk_2C;
                    move->unk_2C = prev;
                    func_8006CF9C( move, &model->unk_4 );
                    prev = move->unk_1C;
                    move->unk_1C = next;
                    dy = move->unk_C.vy - move->unk_2C.vy;
                    dxz = func_8006CFF4( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->unk_4.unk_1C.vx -= 0x800;
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( !( move->unk_4 & 3 ) ) {
                        func_800A1BB0( ctx, 0, entry->unk_1, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                    }
                }
            }
        }
        if ( !live ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        } else {
            func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        }
        break;
    }
}

/*
================
func_8017CE3C

Effect handler, as cdef05 func_8017DEB0 (models flagged unk_2 = 8; objects show kind 0x92) but
a model that has shrunk to 0 only goes. Each step ends with the camera on the first entry's
place, unless step 2 found nothing left: then the screen fades (func_8002DC34), the record ends,
takes one from D_800D3034, is freed and the colours go back
================
*/
void func_8017CE3C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = 8;
                    func_8006CF9C( move, &model->unk_4 );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                           entry->unk_4.unk_1C.vz, entry->unk_4.unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                           entry->unk_4.unk_C.vz,
                                                           entry->unk_4.unk_1C.vy,
                                                           entry->unk_4.unk_1C.vz );
                    model->unk_4.unk_1C.vy = 0;
                    model->unk_4.unk_1C.vx = 0xA000;
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    entry->unk_4.unk_0 = 16;
                    entry->unk_4.unk_4 = 16;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        D_8017DCF0.r = D_8017DCF0.g = D_8017DCF0.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017DCF0.r, D_8017DCF0.g, D_8017DCF0.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    prev = move->unk_2C;
                    func_8006C250( move );
                    next = move->unk_2C;
                    move->unk_2C = prev;
                    func_8006CF9C( move, &model->unk_4 );
                    prev = move->unk_1C;
                    move->unk_1C = next;
                    dy = move->unk_C.vy - move->unk_2C.vy;
                    dxz = func_8006CFF4( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->unk_4.unk_1C.vx -= 0x800;
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( ( move->unk_4 & 3 ) == 1 ) {
                        func_800A1BB0( ctx, 0, 0x92, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        } else {
            func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        }
        break;
    }
}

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

/*
================
func_8017D6AC

Effect handler. Step 1 plays sound 0x1B and moves on; each entry's model shows (func_80078A7C).
Entry 0 (flags 0x1, 0x4, a random model 0..7) starts its arc at unk_C, faces unk_1C (turned
half round when the record's target has unk_4 set) at scale 0x4000, 0x1000; every later entry
(flags 0x4, 0x8, model 6, colour rec->unk_6) waits i * 6 frames. Step 2 flies entry 0 along the
arc from unk_C to unk_1C (func_800A1B10 per axis; the peak is unk_8 in x, unk_0 in y and 0 in
z), the time counting up by 0x10 to 0x200, facing its way and shrinking by 1/32 a frame; each
later entry, once its wait runs out, shows at entry 0's place with its facing and scale, then
fades by 4 a frame and goes at 0. The record ends when no entry is left, and takes one from
D_800D3034
================
*/
void func_8017D6AC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    UnkEffectEntry_80087A74 burst;
    SVECTOR                 rot;
    VECTOR                  scale;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkEffectEntry_80087A74 *first;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;

    switch ( rec->unk_0 ) {
    case 1:
        func_800641E0( 0x1B );
        entry = rec->unk_8;
        rec->unk_0++;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                if ( i == 0 ) {
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = rand() & 0x7;
                    move->unk_2C = move->unk_C;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = func_8006C6A0( move->unk_2C.vz, move->unk_2C.vx,
                                           move->unk_1C.vz, move->unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( move->unk_2C.vy, move->unk_2C.vz,
                                                           move->unk_1C.vy, move->unk_1C.vz );
                    func_8006CF9C( move, &model->unk_4 );
                    model->unk_4.unk_1C.vy = 0x1000;
                    model->unk_4.unk_1C.vx = 0x4000;
                } else {
                    model->unk_1 |= 0xC;
                    model->unk_2 = 6;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                    move->unk_4 = i * 6;
                }
            }
        }
        break;
    case 2:
        live = 0;
        first = entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( i == 0 ) {
                    angle = func_8006C6A0( move->unk_2C.vz, move->unk_2C.vx,
                                           move->unk_1C.vz, move->unk_1C.vx );
                    model->unk_4.unk_4.vy = angle;
                    if ( D_8012D3F0[rec - D_800D2CDC].unk_4->unk_4 ) {
                        model->unk_4.unk_4.vy = angle + 0x800;
                    }
                    model->unk_4.unk_4.vx = func_8006C7B8( move->unk_2C.vy, move->unk_2C.vz,
                                                           move->unk_1C.vy, move->unk_1C.vz );
                    rot.vy = model->unk_4.unk_4.vy;
                    rot.vx = model->unk_4.unk_4.vx;
                    model->unk_4.unk_1C.vy -= model->unk_4.unk_1C.vy / 32;
                    model->unk_4.unk_1C.vx -= model->unk_4.unk_1C.vx / 32;
                    scale.vy = model->unk_4.unk_1C.vy;
                    scale.vx = model->unk_4.unk_1C.vx;
                    move->unk_2C.vx = func_800A1B10( move->unk_C.vx / 256, move->unk_8,
                                                     move->unk_1C.vx / 256, move->unk_4 ) << 8;
                    move->unk_2C.vy = func_800A1B10( move->unk_C.vy / 256, move->unk_0,
                                                     move->unk_1C.vy / 256, move->unk_4 ) << 8;
                    move->unk_2C.vz = func_800A1B10( move->unk_C.vz / 256, 0,
                                                     move->unk_1C.vz / 256, move->unk_4 ) << 8;
                    func_8006CF9C( move, &model->unk_4 );
                    if ( move->unk_4 < 0x200 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                    move->unk_4 += 0x10;
                } else if ( move->unk_4 != 0 ) {
                    if ( --move->unk_4 == 0 ) {
                        model->unk_1 |= 0x1;
                        // BUG: rot.vz is never set; entry 0 writes only vx and vy
                        model->unk_4.unk_4.vx = rot.vx;
                        model->unk_4.unk_4.vy = rot.vy;
                        model->unk_4.unk_4.vz = rot.vz;
                        model->unk_4.unk_1C.vx = scale.vx;
                        model->unk_4.unk_1C.vy = scale.vy;
                        move->unk_2C = first->unk_4.unk_2C;
                        func_8006CF9C( move, &model->unk_4 );
                    }
                    live++;
                } else {
                    model->unk_6C[0] -= 4;
                    model->unk_6C[1] -= 4;
                    model->unk_6C[2] -= 4;
                    if ( model->unk_6C[0] == 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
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
