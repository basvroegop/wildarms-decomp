// 1C.c -- BIN\CDGD.BIN entry 18, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd18/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D8EC, step 1 grows it to 0xC00 and fades the
colour back over 0x20 frames, steps 2-4 play the animations of the table one after the other
(at step 2 the effect cues, by D_8017D93C, and the model turning to face back; at step 3 of the
other kind the wait for the effects), step 5 fades to white once no effect is left, step 6 waits
for the fade and returns 1. Each frame plays the sound of the loaded animation's D_8017D90C row
on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 done;
    s32 anim;
    s32 k;
    s32 i;

    D_8017D93C = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = -0xC8;
        obj->unk_0.unk_C.vz = -0xFA;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017D8EC[D_8017D93C][0], 4 );
        func_8017C49C( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0xC00 ) {
            unit->unk_18D++;
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D93C ) {
            if ( obj->unk_A38.unk_14 == 20 ) {
                func_8017C628( ctx, unit, NULL, &obj->unk_0.unk_C );
                func_8017C568( ctx, obj );
                setVector( &obj->unk_0.unk_4, obj->unk_0.unk_4.vx, obj->unk_0.unk_4.vy + 0x80,
                           obj->unk_0.unk_4.vz );
            } else if ( (s16)( obj->unk_0.unk_4.vy % 4096 ) != 0x800 ) {
                setVector( &obj->unk_0.unk_4, obj->unk_0.unk_4.vx, obj->unk_0.unk_4.vy + 0x80,
                           obj->unk_0.unk_4.vz );
            }
        } else if ( obj->unk_A38.unk_14 == 10 ) {
            func_8017CBB4( ctx, unit, NULL, &obj->unk_0.unk_C );
            func_8006DCEC( ctx, 0xB, 1 );
            unit->unk_18D++;
            break;
        }
    case 3:
        if ( unit->unk_18D == 3 && D_8017D93C ) {
            if ( ( obj->unk_A38.unk_C & 0x1 ) && D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8006DCEC( ctx, 0xB, 0 );
            } else if ( obj->unk_A38.unk_14 == 25 ) {
                func_8017D0E8( ctx, NULL, NULL, &obj->unk_0.unk_C );
                func_8017C5C8( ctx, obj );
                unit->unk_18D++;
            }
            break;
        }
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D8EC[D_8017D93C][unit->unk_18D - 1];
            if ( anim >= 0 ) {
                func_8006DCA0( ctx, 0xB, anim, 4 );
                unit->unk_18D++;
            } else {
                unit->unk_18D = 5;
            }
        }
        break;
    case 5:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_8002DC34( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->unk_18D++;
            func_800637F4();
        }
        break;
    case 6:
        if ( !func_8002DCCC() ) {
            func_800889E8( ctx, 0, 6 );
            func_80079FE4( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->unk_A38.unk_18;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017D90C[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D90C[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D90C[k][i] ) {
                    func_800641E0( D_8017D90C[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C49C

Sets up the camera moves
================
*/
void func_8017C49C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x2B400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x11000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x37000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = ( obj->unk_0.unk_C.vz + 0xFA ) << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C52C

Sets up the camera moves
================
*/
void func_8017C52C( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 8;
    ctx->unk_7024.unk_24[0].unk_4 = 8;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8017C568

Sets up the camera moves
================
*/
void func_8017C568( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x1200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x15000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8800;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xFA00;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C5C8

Sets up the camera moves
================
*/
void func_8017C5C8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x1200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x15000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8800;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xFA00;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C628

Starts effect 0x5FF 4 times on target, the n-th with timer n: 16 entries of kind 0x4F at pos
moved by (0, 0x5000, -0xFA00), their unk_0 four times their index
================
*/
s32 func_8017C628( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy + 0x5000;
            entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
            entries[i].unk_4.unk_4 = 2;
            entries[i].unk_4.unk_0 = i * 4;
            entries[i].unk_4.unk_8 = 0x400;
        }
        id = func_800A1C6C( ctx, 0x5FF, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = j;
            D_8012D3F0[id].unk_0 = target;
        }
    }
    return 0;
}

/*
================
func_8017C760

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4 and 0x8, colour slot 6) on a circle around its place, angle
(the record's unk_6 << 10) + i * 0x1000 / n (unk_1C.vy) at radius 0x46 (unk_1C.vz) and height
unk_0 << 10, facing out, at scale (0x2000, 0x400) in the grey unk_4.unk_4. Steps 2 and 3:
each entry waits out its unk_0, then grows (and widens its circle) while above -0xA000, else
shrinks, narrows and slows its rise unk_8 by 8 a frame; every frame it turns by -0x80 and rises
by unk_8, and its grey moves by unk_4. In step 2 a grey reaching 0x80 turns the fade around;
in step 3 the models go once their grey is 0. When nothing is left step 2 moves on to step 3,
and step 3 ends the record and takes one from D_800D3034. Group B holds for it (decision B2):
the unused 0x40 at sp+0x10 is cdef06 func_8017CB60's burst at the same offset
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdef06's func_8017CB60)
s32 func_8017C760( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdef06 func_8017CB60 uses it at sp+0x10
    UnkEffectEntry_80087A74 burst;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = rec->unk_6 << 10;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vz = 0x46;
                entry->unk_4.unk_2C.vy = entry->unk_4.unk_0 << 10;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vx = 0x2000;
                model->unk_4.unk_1C.vy = 0x400;
                model->unk_2 = 6;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4;
                model->unk_1 |= 0x4 | 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( move->unk_0 != 0 ) {
                    move->unk_0--;
                } else if ( move->unk_2C.vy > -0xA000 ) {
                    model->unk_4.unk_1C.vx += 0x20;
                    model->unk_4.unk_1C.vy += 0x20;
                    move->unk_1C.vz++;
                } else {
                    model->unk_4.unk_1C.vx -= 0x20;
                    model->unk_4.unk_1C.vy -= 0x20;
                    move->unk_1C.vz--;
                    if ( move->unk_8 > 0 ) {
                        move->unk_8 -= 8;
                    }
                }
                move->unk_2C.vy -= move->unk_8;
                move->unk_1C.vy -= 0x80;
                func_8006CF9C( func_800A1918( &entry->unk_4, move->unk_1C.vy,
                                              move->unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -move->unk_1C.vy + 0x400;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += move->unk_4;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] += move->unk_4;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] += move->unk_4;
                }
                model->unk_1 |= 0x8;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_6C[0] == 0x80 ) {
                        move->unk_4 = -move->unk_4;
                    } else {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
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
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

/*
================
func_8017CBB4

Starts effect 0x600 four times, four frames apart: 16 entries of kind 0x15 at pos, raised by
0xC8 and moved 0xFA back (in 1/256 units); the records' D_8012D3F0 word unk_C is 4
================
*/
s32 func_8017CBB4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x15;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x600, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = 4;
        }
    }
    return 0;
}

/*
================
func_8017CCC0

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames (as cdef06's
func_8017CF60). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and takes one from D_800D3034 (as cdgd15's func_8017D46C)
================
*/
void func_8017CCC0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd18 func_8017D1E0 uses it at sp+0x20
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
        // R36: copied and never read, as retail (a dead store to the stack, as in cdef06's
        // func_8017CF60)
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
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register (as cdef06's func_8017CF60)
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
        if ( !n ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
    }
}

/*
================
func_8017D0E8

Starts effect 0x601 8 times, four frames apart: 16 entries at pos moved by (0, -0xC800,
-0xFA00), every fourth of kind 0x15 and the others of kind 0x16
================
*/
s32 func_8017D0E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].unk_1 = 0x15;
        } else {
            entries[i].unk_1 = 0x16;
        }
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 8; i++ ) {
        id = func_800A1C6C( ctx, 0x601, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017D1E0

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i + 1 frames, moving over 16 frames (8 for every fourth), and runs func_8017D480 at that
place. Step 2: counts each delay down and shows the obj (1) when it runs out, then steps its
move until the obj is done and drops it; the record ends when no entry is left, and takes one
from D_800D3034 (cdgd02's func_8017D34C with the func_8017D480 call)
================
*/
void func_8017D1E0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     far;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        pos = rec->unk_8[0].unk_4.unk_C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                far = i & 3;
                if ( !func_800A1778( entry, &model, &obj ) ) {
                    func_800A17F0( entry, obj, entry->unk_1, 0 );
                    func_800A385C( entry, pos, far, 1 );
                    entry->unk_4.unk_8 = i + 1;
                    entry->unk_4.unk_4 = entry->unk_4.unk_0 = far ? 16 : 8;
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                }
            }
        }
        func_8017D480( ctx, &rec->unk_8[0].unk_4.unk_C );
    } else {
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_8 == 0 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    func_8006C250( &entry->unk_4 );
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                    if ( obj->unk_0 ) {
                        if ( !obj->unk_50.unk_16 ) {
                            entry->unk_0 &= ~0x1;
                            obj->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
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
func_8017D480

Starts effect 0x629: 1 entry
================
*/
s32 func_8017D480( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x57;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x629, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D52C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4 and 0x8) at its place at scale 0, colour slot 6, grey 8, and
gives the entry the record's unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8,
widens by unk_4.unk_4 << 8 and grows by 0x100; its count and its lit colours move by unk_6. In
step 2 a count reaching 0x80 holds the colours at 0x80; in step 3 a count reaching 0 drops the
model. When nothing is left step 2 moves on to step 3 with unk_6 negated, and step 3 ends the
record and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D52C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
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
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                move = &entry->unk_4;
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0;
                model->unk_1 |= 0x4 | 0x8;
                model->unk_2 = 6;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 8;
                move->unk_0 = rec->unk_6;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                model->unk_4.unk_4.vy += move->unk_8;
                model->unk_4.unk_1C.vx += move->unk_4 << 8;
                model->unk_4.unk_1C.vy += 0x100;
                model->unk_4.unk_1C.vz += move->unk_4 << 8;
                move->unk_0 += rec->unk_6;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += rec->unk_6;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] += rec->unk_6;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] += rec->unk_6;
                }
                model->unk_1 |= 0x8;
                if ( rec->unk_0 == 2 ) {
                    if ( move->unk_0 >= 0x80 ) {
                        if ( model->unk_6C[0] ) {
                            model->unk_6C[0] = 0x80;
                        }
                        if ( model->unk_6C[1] ) {
                            model->unk_6C[1] = 0x80;
                        }
                        if ( model->unk_6C[2] ) {
                            model->unk_6C[2] = 0x80;
                        }
                    } else {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( move->unk_0 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
                rec->unk_6 *= -1;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}
