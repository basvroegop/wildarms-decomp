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
#ifdef NON_MATCHING
/*
================
func_8017C270

Effect handler. Step 1: the record moves on; each entry shows its object (kind unk_1, flag 0
for entry 4) and moves 32 frames from the target's screen position (func_80071AAC) plus its
offset (D_8017CA40/D_8017CA4C) to the position itself, with the object's scale
D_8017CA58/D_8017CA64. Step 2: the entries step, their scales shrink by D_8017CA70/D_8017CA7C;
on every even frame above 2 (not entry 4) a burst of kind 0x64 starts at the entry's place with
the entry's scale; the step ends when no entry has frames left. Step 3: the entries count their
frames back up to 32, showing model D_8012D3F0's unk_C (entry 4: unk_10), flag 1 on even
frames; then the record takes one from D_800D3034 and is freed (func_800A189C)
NON_MATCHING: byte-exact once func_800A17F0 takes int arguments (8CCB8.h declares s16 arg2,
u8 arg3: retail passes the model id as the full lw word, which an s16 parameter narrows to lh).
Every gate stays green with `s32 arg2, s32 arg3` in 8CCB8.h and 8CCB8.c (header request)
================
*/
void func_8017C270( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkModel_800789BC       *partModel;
    UnkObj_800A17F0         *partObj;
    UnkObj_8008E14C         *view;
    UnkEffectEntry_80087A74 *entry;
    UnkEffectEntry_80087A74 *part;
    UnkMove_8006C250        *move;
    s32                     x;
    s32                     y;
    s32                     i;
    s32                     j;
    s32                     id;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        view = func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_4 );
        x = view->unk_54.xy.vx - 160;
        y = view->unk_54.xy.vy - 120;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, i != 4 );
                move = &entry->unk_4;
                move->unk_C.vx = x + D_8017CA40[i];
                move->unk_C.vy = y + D_8017CA4C[i];
                move->unk_C.vz = 0;
                move->unk_1C.vx = x;
                move->unk_1C.vy = y;
                move->unk_1C.vz = 0;
                move->unk_2C = move->unk_C;
                func_8006C54C( move, 0x100 );
                func_8006CF9C( move, &obj->unk_4 );
                obj->unk_70.vx = D_8017CA58[i];
                obj->unk_70.vy = D_8017CA64[i];
                move->unk_0 = 0x20;
                move->unk_4 = 0x20;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006C54C( move, 0x100 );
                func_8006CF9C( move, &obj->unk_4 );
                obj->unk_70.vx -= D_8017CA70[i];
                obj->unk_70.vy -= D_8017CA7C[i];
                if ( move->unk_4 >= 3 ) {
                    if ( i != 4 && !( move->unk_4 & 0x1 ) ) {
                        burst.unk_0 = 0x1C;
                        burst.unk_1 = entry->unk_1;
                        burst.unk_4.unk_C = move->unk_2C;
                        id = func_800A1C6C( ctx, 0x64, 1, &burst );
                        if ( id >= 0 ) {
                            D_800D2CDC[id].unk_6 = 8;
                            part = D_800D2CDC[id].unk_8;
                            for ( j = 0; j < D_800D2CDC[id].unk_4; j++, part++ ) {
                                if ( ( part->unk_0 & 0x1 ) &&
                                     !func_800A1778( part, &partModel, &partObj ) ) {
                                    partObj->unk_70.vx = obj->unk_70.vx;
                                    partObj->unk_70.vy = obj->unk_70.vy;
                                }
                            }
                        }
                    }
                    live++;
                } else {
                    move->unk_4 = 0;
                }
            }
        }
        if ( !live ) {
            rec->unk_0++;
        }
        break;
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006CF9C( move, &obj->unk_4 );
                // RULE-EXCEPTION: R30, one local for the burst's record id (step 2) and the
                // entries' model id here: retail keeps both in $a2
                if ( i != 4 ) {
                    id = D_8012D3F0[rec - D_800D2CDC].unk_C;
                } else {
                    id = D_8012D3F0[rec - D_800D2CDC].unk_10;
                }
                if ( !( move->unk_4 & 0x1 ) ) {
                    func_800A17F0( entry, obj, id, 1 );
                } else {
                    func_800A17F0( entry, obj, id, 0 );
                }
                if ( move->unk_4 < 0x20 ) {
                    move->unk_4++;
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
#endif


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
