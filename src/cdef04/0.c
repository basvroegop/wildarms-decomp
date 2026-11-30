// 0.c -- BIN\CDEF.BIN entry 4, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef04/0.h"

/*
================
func_8017C000

Starts effect 0x12C on target: five entries (flags 0x1C) of kind 0x54, the last of kind 0x56;
the record keeps target and the words 0x55 (unk_C) and 0x57 (unk_10)
================
*/
s32 func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 0x1C;
        entries[i].unk_1 = ( i != 4 ) ? 0x54 : 0x56;
    }
    id = func_800A1C6C( ctx, 0x12C, 5, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = 0x55;
        D_8012D3F0[id].unk_4 = target;
        D_8012D3F0[id].unk_10 = 0x57;
    }
    return 0;
}

/*
================
func_8017C0B4

Starts effect 0x12C on target: five entries (flags 0x1C) of kind 0x54, the last of kind 0x94;
the record keeps target and the words 0x95 (unk_C) and 0x94 (unk_10)
================
*/
s32 func_8017C0B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].unk_0 = 0x1C;
        entries[i].unk_1 = ( i != 4 ) ? 0x54 : 0x94;
    }
    id = func_800A1C6C( ctx, 0x12C, 5, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = 0x95;
        D_8012D3F0[id].unk_4 = target;
        D_8012D3F0[id].unk_10 = 0x94;
    }
    return 0;
}

/*
================
func_8017C168

Command callback that does nothing
================
*/
s32 func_8017C168( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    return 0;
}

/*
================
func_8017C170

Starts effect 0x12E on unit: one entry of kind 0x58 at its place plus its offset, 64 frames,
sized by its func_80071B0C value and its height; sound 5
================
*/
s32 func_8017C170( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 4;
    entry.unk_1 = 0x58;
    entry.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( unit ) );
    entry.unk_4.unk_1C.vx = func_80071B0C( func_80071B00( unit ) );
    entry.unk_4.unk_1C.vz = entry.unk_4.unk_1C.vx / 256;
    entry.unk_4.unk_4 = 0x40;
    entry.unk_4.unk_0 = ( func_80071AF4( unit ) + 0xA00 ) / 64;
    entry.unk_4.unk_8 = entry.unk_4.unk_1C.vx / 64;
    func_800A1C6C( ctx, 0x12E, 1, &entry );
    func_800641E0( 5 );
    return 0;
}

INCLUDE_ASM("asm/cdef04/nonmatchings/0", func_8017C270);

/*
================
func_8017C7F4

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) at
angle 0 and its radius (unk_1C.vz) around its place (func_800A1918). Step 2: each entry's
radius follows unk_1C.vx, which shrinks by unk_8 a frame (in 1/256), while its angle turns by
0x60 and its place sinks by unk_0; every fourth frame shows func_800A1BB0's kind 0, unk_1 at its
place; the record ends when every entry's frames are out, takes one from D_800D3034 and is freed
(func_800A189C)
================
*/
void func_8017C7F4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = 0;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vy += 0x60;
                move->unk_1C.vx -= move->unk_8;
                move->unk_1C.vz = move->unk_1C.vx / 256;
                move->unk_2C.vy -= move->unk_0;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                if ( !( move->unk_4 & 3 ) ) {
                    func_800A1BB0( ctx, 0, entry->unk_1, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}
