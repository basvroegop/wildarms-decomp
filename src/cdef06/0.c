// 0.c -- BIN\CDEF.BIN entry 6, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef06/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0xC8 on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before
================
*/
s32 func_8017C000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 time )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vy -= 0x800 + func_80071AF4( unit );
        entries[i].unk_4.unk_4 = i * 2;
    }
    n = func_800A1C6C( ctx, 0xC8, 16, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = time;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C14C

Starts effect 0xCA count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' D_8012D3F0 word unk_C is arg4
================
*/
s32 func_8017C14C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind, s32 count, s32 arg4 )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = kind;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = func_800A1C6C( ctx, 0xCA, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = arg4;
        }
    }
    return 0;
}

/*
================
func_8017C290
================
*/
void func_8017C290( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, target, 0x15, 0 );
}

/*
================
func_8017C2B4
================
*/
void func_8017C2B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, target, 0x17, -1 );
}

/*
================
func_8017C2D8
================
*/
void func_8017C2D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C000( ctx, target, 0x58, -1 );
}

/*
================
func_8017C2FC
================
*/
void func_8017C2FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C14C( ctx, target, 0x58, 1, 4 );
}

/*
================
func_8017C328

Starts effect 0xCB on unit after time frames: 16 entries of kind 0x3B at its place plus its
offset, on the ground; the record keeps unit and its func_80071B0C value
================
*/
void func_8017C328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s16 time )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x3B;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_C.vy = 0;
    }
    id = func_800A1C6C( ctx, 0xCB, 16, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = time;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( unit ) ) / 256;
    }
}

/*
================
func_8017C474
================
*/
void func_8017C474( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    func_8017C328( ctx, target, 0 );
}

/*
================
func_8017C494

Starts effect 0xCC on target: eight entries of kind 0x3D at its place plus its offset, timer
0x60; the record keeps target's func_80071B0C value and its height (func_80071AF4), each
/ 2560; then func_8017C328 on target with time 0
================
*/
void func_8017C494( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[8];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x3D;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0xCC, 8, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x60;
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 2560;
        D_8012D3F0[id].unk_10 = func_80071AF4( target ) / 2560;
    }
    func_8017C328( ctx, target, 0 );
}

/*
================
func_8017C5FC
================
*/
void func_8017C5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 )
{
    func_8017C000( ctx, target, D_8017DE34[arg2 - 6], 0 );
}

/*
================
func_8017C628
================
*/
void func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2 )
{
    func_8017C000( ctx, target, D_8017DE34[arg2 - 7], 0 );
}

void func_8017C654(void) {
}

/*
================
func_8017C65C

Starts effect 0xC9 on unit: 12 entries of kind 0x40 at its place plus its offset, each starting
a frame after the one before; the effect's timer is its own record number
================
*/
s32 func_8017C65C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[12];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x40;
        entries[i].unk_3 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_4 = i;
    }
    n = func_800A1C6C( ctx, 0xC9, 12, entries );
    if ( n >= 0 ) {
        effect = &D_800D2CDC[n];
        effect->unk_6 = n;
        effect->unk_8[0].unk_4.unk_1C.vz = 0x100;
        effect->unk_8[0].unk_4.unk_8 = func_80071AE8( unit ) / 256;
        D_8012D3F0[n].unk_0 = unit;
    }
    return 0;
}

/*
================
func_8017C798

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), func_800A1918; the light goes to 0x40 and the camera looks at the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first
entry's unk_8, then waits out its frames; then it rises by 0x600 a frame to its place, where its
object stops, and one entry picked at random shows func_800A1BB0's kind 0, unk_1 + 1 at its place
(while the record's timer unk_6 is not negative). The camera follows the first entry still
playing; the record ends when none is left, takes one from D_800D3034, is freed (func_800A189C)
and the colours and view go back. B2 holds for the unused 0x40 (cdef06 func_8017CB60's burst).
cdef07 func_8017E128 and cdef10 func_8017DD8C are the same function
================
*/
void func_8017C798( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     pick;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, 0x40, 0x40, 0x40, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
    } else {
        entry = rec->unk_8;
        pick = rand() % rec->unk_4;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                obj = &D_800D2C60[entry->unk_2];
                if ( obj->unk_50.unk_16 ) {
                    entry->unk_4.unk_1C.vz += 4;
                    move = &entry->unk_4;
                    if ( move->unk_1C.vz >= rec->unk_8[0].unk_4.unk_8 ) {
                        move->unk_1C.vz = rec->unk_8[0].unk_4.unk_8;
                        if ( move->unk_4 != 0 ) {
                            move->unk_4--;
                        } else {
                            if ( move->unk_2C.vy < 0 ) {
                                move->unk_2C.vy += 0x600;
                            } else {
                                obj->unk_50.unk_16 = 0;
                            }
                            if ( i == pick && rec->unk_6 >= 0 ) {
                                func_800A1BB0( ctx, 0, entry->unk_1 + 1, move->unk_2C, 0x7D00 );
                            }
                        }
                    }
                    func_8006CF9C( func_800A1918( &entry->unk_4, move->unk_1C.vy,
                                                  move->unk_1C.vz ),
                                   &obj->unk_4 );
                    live++;
                }
            }
        }
        if ( live ) {
            func_80079FA8( ctx, rec->unk_8[rec->unk_4 - live].unk_4.unk_2C );
        } else {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        }
    }
}

/*
================
func_8017CB60

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 0) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), func_800A1918. Step 2: each entry waits out its frames, then lets its object play
(unk_66) and pulls its radius in by 0x20 a frame down to the first entry's unk_8; once every
radius is in, the record moves on and starts effect 0x64 (kind 0x41) at the unit's place 0x1000
above it plus its height, 60 frames later. Step 3: each radius shrinks by 4 to 0; the record
ends when every one is 0, takes one from D_800D3034 and is freed (func_800A189C)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB60( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    UnkUnit_80071C48        *unit;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     id;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        rec->unk_0++;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 0 );
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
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
                if ( move->unk_4 != 0 ) {
                    if ( --move->unk_4 == 0 ) {
                        obj->unk_50.unk_16 = 1;
                    }
                } else {
                    move->unk_1C.vz -= 0x20;
                    if ( move->unk_1C.vz <= rec->unk_8[0].unk_4.unk_8 ) {
                        move->unk_1C.vz = rec->unk_8[0].unk_4.unk_8;
                    } else {
                        live++;
                    }
                }
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
            }
        }
        if ( !live ) {
            rec->unk_0++;
            unit = D_8012D3F0[rec - D_800D2CDC].unk_0;
            burst.unk_0 = 4;
            burst.unk_1 = 0x41;
            burst.unk_4.unk_C = func_80071A8C( unit )->unk_2C;
            func_8006CEF4( &burst.unk_4.unk_C, func_80071A94( unit ) );
            burst.unk_4.unk_C.vy -= 0x1000 + func_80071AF4( unit );
            id = func_800A1C6C( ctx, 0x64, 1, &burst );
            if ( id >= 0 ) {
                D_800D2CDC[id].unk_6 = 60;
            }
        }
        break;
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vz -= 4;
                if ( move->unk_1C.vz <= 0 ) {
                    move->unk_1C.vz = 0;
                } else {
                    live++;
                }
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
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

/*
================
func_8017CF60

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames; the light D_8017DE54 starts
at 0x20 and the camera looks at the first entry's start (at height 0). Step 2: the models go
when the record's timer runs out; each object moves and shrinks with its frames left and goes
once its move ends; while something is left the light grows by one up to 0x80 and the camera
keeps looking, else the record ends, and once D_800D3034 runs out the colours go back
================
*/
void func_8017CF60( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  center;
    VECTOR                  pos;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     r;
    s32                     m;
    s32                     n;
    s32                     more;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        // R36: copied and never read, as retail (a dead store to the stack; func_8017D7F0 in
        // cdef00 has the same)
        center = rec->unk_8[0].unk_4.unk_2C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    func_8006CF9C( &entry->unk_4, &model->unk_4 );
                } else {
                    func_800A17F0( entry, obj, entry->unk_1, 1 );
                    obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy =
                        D_8012D3F0[rec - D_800D2CDC].unk_C << 12;

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->unk_4.unk_1C.vx = entry->unk_4.unk_2C.vx;
                    entry->unk_4.unk_C.vx = entry->unk_4.unk_2C.vx + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy;
                    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->unk_4.unk_1C.vz = entry->unk_4.unk_2C.vz;
                    entry->unk_4.unk_C.vz = entry->unk_4.unk_2C.vz + n * ( i + 1 );

                    entry->unk_4.unk_4 = entry->unk_4.unk_0 = ( rand() & 0x1F ) + 12;
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                }
            }
        }
        D_8017DE54.r = D_8017DE54.g = D_8017DE54.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017DE54.r, D_8017DE54.g, D_8017DE54.b, 0, 0, 4 );
        func_80079FDC( ctx );
        pos = rec->unk_8[0].unk_4.unk_1C;
        pos.vy = 0;
        func_80079FA8( ctx, pos );
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register
        n = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    if ( model->unk_0 ) {
                        if ( rec->unk_6 <= 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        } else {
                            n++;
                        }
                    }
                } else if ( obj->unk_0 ) {
                    obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy =
                        D_8012D3F0[rec - D_800D2CDC].unk_C *
                            ( entry->unk_4.unk_4 << 12 ) / entry->unk_4.unk_0;
                    more = func_8006C250( &entry->unk_4 );
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                    if ( !more ) {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                    } else {
                        n++;
                    }
                }
            }
        }
        if ( n ) {
            if ( D_8017DE54.r < 0x80 ) {
                D_8017DE54.r++;
                D_8017DE54.g++;
                D_8017DE54.b++;
                func_80088870( ctx, D_8017DE54.r, D_8017DE54.g, D_8017DE54.b, 0, 0, 4 );
            }
            pos = rec->unk_8[0].unk_4.unk_1C;
            pos.vy = 0;
            func_80079FA8( ctx, pos );
        } else {
            rec->unk_0 = 0;
            if ( --D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
            }
        }
    }
}

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017D4F0);
#ifdef NON_MATCHING
/*
================
func_8017D4F0

Effect handler. Step 1: the record moves on; the entries' objects show (kind unk_1, 1) on a
circle (func_800A1918, angle i * 0x1000 / n, radius the record's D_8012D3F0 word unk_C), each
to rise from height -0x9600 to its place in 32 frames, started after 32 + 4 * k frames in a
shuffled order k; the screen fades from grey, the light goes to 0x20, the camera looks at the
first entry's start and the unit's object takes colour mode 5 (func_80088B88). Step 2: each
entry counts down, then moves and shows func_800A1BB0's kind 0, 0x3C at its place every 8th
frame; once its frames run out it goes; the record ends when no entry is left, takes one from
D_800D3034 and the colours go back
NON_MATCHING: first draft (315 words; frame 8 bytes short, registers). Also group B: retail's
frame has 16 bytes at sp+0x20, below pos (sp+0x30), that nothing touches (the unused VECTOR
here); func_8017CF60 has its center VECTOR (written, never read) at the same offset. Open:
retail spills the angle step (sp+0x68) and keeps unit in $fp. cdef07 func_8017EFC8 and cdef10
func_8017E154 are the same function
Lane 104: on opcodes only 8 of 336 differ; the rest is colouring. Retail reduces &entry->unk_4 in
the step-1 loop to its own register ($s2, +0x40 a pass; entry->unk_1 is -3($s2)) and copies it to
move ($s0) for the stores: one more register live over the loop, hence the step spill and unit in
$fp. Here CSE folds move = &entry->unk_4 into entry+N addresses (entry is the class leader), so
loop.c finds that giv not worth while. Tried, same or worse: move in step 1 (set before or after
func_800A17F0, with or without move in step 2, block-scoped), &rec->unk_8[i] instead of entry++,
step before entry (EU's order)
================
*/
void func_8017D4F0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  center;     // group B: the unused 16 bytes of retail's frame
    VECTOR                  pos;
    s16                     order[16];
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkUnit_80071C48        *unit = D_8012D3F0[rec - D_800D2CDC].unk_0;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     a;
    s32                     b;
    s32                     t;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 15; i >= 0; i-- ) {
            order[i] = i;
        }
        for ( i = 0; i < 16; i++ ) {
            a = rand() % 16;
            b = rand() % 16;
            t = order[a];
            order[a] = order[b];
            order[b] = t;
        }
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( func_800A1918( &entry->unk_4, angle,
                                              D_8012D3F0[rec - D_800D2CDC].unk_C ),
                               &obj->unk_4 );
                entry->unk_4.unk_C = entry->unk_4.unk_2C;
                entry->unk_4.unk_1C = entry->unk_4.unk_2C;
                entry->unk_4.unk_1C.vy = -0x9600;
                entry->unk_4.unk_0 = 32;
                entry->unk_4.unk_4 = order[i] * 4 + 32;
            }
        }
        func_80088728( ctx, 0x20, 0x20, 0x20, 0x20, 0 );
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, 0x20, 0x20, 0x20, 0, 0, 4 );
        func_80079FDC( ctx );
        pos = rec->unk_8[0].unk_4.unk_1C;
        func_80079FA8( ctx, pos );
        func_80088B88( ctx, func_80071C04( unit ), 5, func_80071BF8( unit ) );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_4 != 0 ) {
                    if ( move->unk_4 <= 32 ) {
                        func_8006C250( move );
                        func_8006CF9C( move, &obj->unk_4 );
                        if ( !( move->unk_4 & 7 ) ) {
                            func_800A1BB0( ctx, 0, 0x3C, move->unk_2C, 0x7D00 );
                        }
                    } else {
                        move->unk_4--;
                    }
                    if ( entry->unk_4.unk_4 > 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_80088B88( ctx, func_80071C04( unit ), 0, func_80071BF8( unit ) );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            func_800887AC( ctx, 0x20 );
        }
        break;
    }
}
#endif

/*
================
func_8017DA38

Effect handler. Step 1 (after the record's delay): shows each entry's obj (kind unk_1, 1),
scatters it by a random amount in both directions within the record's D_8012D3F0 ranges (unk_C
across, unk_10 up, in 10-unit steps), places it and starts it i * 4 + 1 frames later. Step 2:
counts each entry down, then lets its obj play (unk_66, unk_64 2) and drops the entry once it
has stopped; the record ends when no entry is left, and takes one from D_800D3034. cdef10's
func_8017E69C is this function
================
*/
void func_8017DA38( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     n;
    s32                     d;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        if ( rec->unk_6 > 0 ) {
            rec->unk_6--;
            break;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                n = rand() % D_8012D3F0[rec - D_800D2CDC].unk_C * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->unk_2C.vx += d;
                n = rand() % D_8012D3F0[rec - D_800D2CDC].unk_C * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->unk_2C.vz += d;
                n = rand() % D_8012D3F0[rec - D_800D2CDC].unk_10 * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->unk_2C.vy += d;
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                obj->unk_50.unk_16 = 0;
                move->unk_4 = i * 4 + 1;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 == 0 ) {
                    if ( obj->unk_0 != 0 ) {
                        if ( obj->unk_50.unk_16 == 0 ) {
                            entry->unk_0 &= ~0x1;
                            obj->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    if ( --entry->unk_4.unk_4 == 0 ) {
                        obj->unk_50.unk_16 = 1;
                        obj->unk_50.unk_1A = -1;
                        obj->unk_50.unk_14 = 2;
                    }
                    live++;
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
