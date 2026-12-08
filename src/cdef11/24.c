// 24.c -- BIN\CDEF.BIN entry 11, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef11/24.h"

#include <rand.h>

/*
================
func_8017C024

Starts effect 0x2BC from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x70, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017C024( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x70;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x2BC, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    func_800641E0( 0x1A );
    return 0;
}

/*
================
func_8017C168

Command callback
================
*/
void func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800641E0( 0x1D );
    func_800A2194( ctx, target, 0x11, 2, 7, 0x88, 0x88 );
    func_800A2470( ctx, target, 2, 2, 0xA );
    func_800A1C3C( ctx, target, unit );
}

void func_8017C200(void) {
}

/*
================
func_8017C208

Starts effect 0x2BE from unit to target: 16 entries of kind 0x50 from target's place to unit's
(each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C208( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x2BE, 16, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017C34C

Starts effect 0x2BF on target: one entry of kind 0x60, 0x40 frames left
================
*/
s32 func_8017C34C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 4;
    entry.unk_1 = 0x60;
    entry.unk_4.unk_4 = 0x40;
    id = func_800A1C6C( ctx, 0x2BF, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017C3BC

Starts effect 0x2C0 on target: 16 entries of kind 0x58 at its place plus its offset, each two
frames after the one before; sound 5
================
*/
s32 func_8017C3BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x58;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_0 = i * 2;
    }
    id = func_800A1C6C( ctx, 0x2C0, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = func_80071B0C( func_80071B00( target ) ) / 256 + 0x14;
        D_8012D3F0[id].unk_0 = target;
    }
    func_800641E0( 5 );
    return 0;
}

void func_8017C500(void) {
}

/*
================
func_8017C508

Effect handler, as cdef12 func_8017CE3C (models flagged unk_2 = 2; objects show kind 0x70): as
cdef05 func_8017DEB0, but a model that has shrunk to 0 only goes. Each step ends with the camera
on the first entry's place, unless step 2 found nothing left: then the screen fades
(func_8002DC34), the record ends, takes one from D_800D3034, is freed and the colours go back
================
*/
void func_8017C508( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                    model->unk_2 = 2;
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
        D_8017D720.r = D_8017D720.g = D_8017D720.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017D720.r, D_8017D720.g, D_8017D720.b, 0, 0, 4 );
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
                        func_800A1BB0( ctx, 0, 0x70, move->unk_2C, 0x7D00 );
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
func_8017CA8C

Effect handler (byte twin of main's func_800A4EB4). Step 1: the record moves on; an entry with
a model shows it (func_80078A7C, flag 0x1) at its place, one with an object shows it (kind
unk_1, 0) on a circle around its place at angle i * 0x1000 / n - 0xA66 and the first entry's
radius (func_800A19B0). Step 2: the timer counts down (below 0x7D00); each entry falls by 0x4000
a frame down to height -0x1400. Once it is down, a model shakes by up to 7 units on each axis and
an object plays (unk_50.unk_16). When the timer runs out each model is dropped and leaves effect
0x64 (one entry of kind 0x42 at its place), each object is dropped; until then the objects
move round their circle, their scale flickering between 0x2000 and 0x1000 every two frames. The
record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CA8C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 spawn;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     ground;
    s32                     x;
    s32                     y;
    s32                     z;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    move = &entry->unk_4;
                    func_8006CF9C( move, &model->unk_4 );
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 0 );
                    move = &entry->unk_4;
                    move->unk_1C.vy = angle - 0xA66;
                    move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                    func_8006CF9C( func_800A19B0( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                }
            }
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            // RULE-EXCEPTION: R30, one local for the ground height and the "still falling" test:
            // retail keeps -0x1400 in $s3, stores it, and clears that register on landing; a
            // separate flag puts 0 / 1 there and the height in another register
            ground = -0x1400;
            move = &entry->unk_4;
            if ( move->unk_C.vy >= ground ) {
                move->unk_C.vy = ground;
                ground = 0;
            } else {
                move->unk_C.vy += 0x4000;
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                if ( !model->unk_0 ) {
                    continue;
                }
                if ( rec->unk_6 <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    spawn.unk_0 = 0;
                    spawn.unk_1 = 0x42;
                    spawn.unk_4.unk_C = move->unk_2C;
                    func_800A1C6C( ctx, 0x64, 1, &spawn );
                } else {
                    x = move->unk_C.vx;
                    if ( !ground ) {
                        x += ( rand() & 7 ) << 8;
                    }
                    move->unk_2C.vx = x;
                    y = move->unk_C.vy;
                    if ( !ground ) {
                        y += ( rand() & 7 ) << 8;
                    }
                    move->unk_2C.vy = y;
                    z = move->unk_C.vz;
                    if ( !ground ) {
                        z += ( rand() & 7 ) << 8;
                    }
                    move->unk_2C.vz = z;
                    func_8006CF9C( move, &model->unk_4 );
                    live++;
                }
            } else {
                if ( !ground ) {
                    obj->unk_50.unk_16 = 1;
                }
                if ( !obj->unk_0 ) {
                    continue;
                }
                if ( rec->unk_6 <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
                } else {
                    func_8006CF9C( func_800A19B0( move, move->unk_1C.vy, move->unk_1C.vz ),
                                   &obj->unk_4 );
                    move->unk_4++;
                    if ( move->unk_4 & 2 ) {
                        obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = 0x2000;
                    } else {
                        obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = 0x1000;
                    }
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

/*
================
func_8017CE9C

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x4, model 0) placed, at scale
0x3000, as a 0x20-frame move with 0x20 + i * 4 frames left. Step 2: each entry counts down to
0x20, then (after func_800A1C3C on the record's target from its unit at 0x20) moves
(func_8006C250) and places its model, turned at random; it is dropped when its frames run
out. The record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CE9C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_2 = 0;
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
func_8017D188

Effect handler. Step 1: for each entry that func_800A1778 finds no model for, colours the
record target's func_80071AAC object (identity colour matrix, grey 0x40) on its first frame
(64 frames left), then counts it down and drops the colour when it runs out; the record ends
when no entry is left, takes one from D_800D3034 and is freed (func_800A189C). cdef08's
func_8017F0AC is this function
================
*/
void func_8017D188( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    MATRIX                  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40 };
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkObj_8008E14C         *target;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                target = func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_4 );
                if ( entry->unk_4.unk_4 == 0x40 ) {
                    func_800890F8( target, colours, colour );
                }
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    live++;
                } else {
                    func_80089394( target );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
    }
}

/*
================
func_8017D394

Effect handler. Step 1: shows each entry's obj (kind unk_1, 1) on a circle of radius
rec->unk_6 around its place, a turn split evenly between the entries from a random start,
colours the unit's func_80071AAC object (func_800892C4) and sets D_8017D728 to its height
step. Step 2: each obj spirals in by 2 a frame, swaying up and down, until its radius runs
out; while the last one is still in its outer half the object sinks by D_8017D728. When no
entry is left, drops the colour, ends the record, takes one from D_800D3034 and frees it
(func_800A189C)
================
*/
void func_8017D394( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkObj_8008E14C         *target = func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_0 );
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;  // BUG: read after the step-2 loop even when no entry set it
    s32                     i;
    s32                     n;
    s32                     angle;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        // RULE-EXCEPTION: R30, n is the angle step here and the count of what is left in
        // step 2: retail keeps both in one saved register (as cdef06 func_8017CF60)
        n = 0x1000 / rec->unk_4;
        angle = rand() & 0xFFF;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += n ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                setVector( &entry->unk_4.unk_1C, angle, angle, rec->unk_6 );
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        func_800892C4( target );
        D_8017D728 = target->unk_0.unk_1C.vy / 2 / ( rec->unk_6 / 2 ) * 2;
        break;
    case 2:
        n = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vz -= 2;
                if ( move->unk_1C.vz >= 0 ) {
                    move->unk_1C.vy += 0x40;
                    move->unk_1C.vx += 0x100;
                    func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz );
                    move->unk_2C.vy = move->unk_C.vy +
                                      ( rsin( move->unk_1C.vx ) * move->unk_1C.vz / 4096 << 7 );
                    func_8006CF9C( move, &obj->unk_4 );
                    n++;
                }
            }
        }
        if ( move->unk_1C.vz >= rec->unk_6 / 2 ) {
            target->unk_0.unk_1C.vy -= D_8017D728;
        }
        if ( !n ) {
            func_80089394( target );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}

void func_8017D700(void) {
}
