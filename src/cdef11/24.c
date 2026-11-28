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

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017C508);

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017CA8C);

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

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017D188);
#ifdef NON_MATCHING
/*
================
func_8017D188

Effect handler. Step 1: for each entry that func_800A1778 finds no model for, colours the
record target's func_80071AAC object (identity colour matrix, grey 0x40) on its first frame
(64 frames left), then counts it down and drops the colour when it runs out; the record ends
when no entry is left, takes one from D_800D3034 and is freed (func_800A189C). cdef08's
func_8017F0AC is this function
NON_MATCHING: build flags. Exact when the unit is compiled with -G0 (cc1 and maspsx; tested):
GCC 2.7.2 at -G8 puts the 4-byte initialiser of colour in .sdata, which the overlay link
discards, where retail has it in .rodata (D_8017C020, after the matrix D_8017C000). All
cdef/cdgd units built at -G0 keep their 34 gates OK, so the overlays were probably built at -G0
(they have no $gp area of their own)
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
#endif

INCLUDE_ASM("asm/cdef11/nonmatchings/24", func_8017D394);
#ifdef NON_MATCHING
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
NON_MATCHING: unfinished draft (the worker stopped here); 154 of 221 words differ, built 0x374
bytes against 0x36C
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
    s32                     live;
    s32                     angle;
    s32                     step;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        rec->unk_0++;
        step = 0x1000 / rec->unk_4;
        angle = rand() & 0xFFF;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vx = angle;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = rec->unk_6;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy, rec->unk_6 ),
                               &obj->unk_4 );
            }
            angle += step;
        }
        func_800892C4( target );
        D_8017D728 = target->unk_0.unk_1C.vy / 2 / ( rec->unk_6 / 2 ) * 2;
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( ( move->unk_1C.vz -= 2 ) >= 0 ) {
                    move->unk_1C.vy += 0x40;
                    move->unk_1C.vx += 0x100;
                    func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz );
                    move->unk_2C.vy = move->unk_C.vy + ( rsin( move->unk_1C.vx ) * move->unk_1C.vz / 4096 << 7 );
                    live++;
                    func_8006CF9C( move, &obj->unk_4 );
                }
            }
        }
        if ( move->unk_1C.vz >= rec->unk_6 / 2 ) {
            target->unk_0.unk_1C.vy -= D_8017D728;
        }
        if ( !live ) {
            func_80089394( target );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}
#endif

void func_8017D700(void) {
}

INCLUDE_RODATA("asm/cdef11/nonmatchings/24", D_8017C000);

INCLUDE_RODATA("asm/cdef11/nonmatchings/24", D_8017C020);
