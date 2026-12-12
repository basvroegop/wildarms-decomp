// 1C.c -- BIN\CDGD.BIN entry 5, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd05/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler): step 0 loads model 0xB at scale 0 and
plays its first animation of D_8017DB2C, step 1 grows it to full size, steps 2-4 play the
animations of the table one after the other (at step 3 the camera and effect cues of frames 12,
24 and 26), step 5 fades to white once no effect is left, step 6 waits for the fade and returns 1.
Each frame plays the sound of the loaded animation's D_8017DB4C row on its cue frames (retail
tests k < 3 and k >= 0 apart: GCC folds k >= 0 && k < 3 into one unsigned test)
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017DB7C = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = 0;
        obj->unk_0.unk_C.vz = -0xFA;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017DB2C[D_8017DB7C][0], 4 );
        func_8017C3BC( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x200;
        obj->unk_0.unk_1C.vy += 0x200;
        obj->unk_0.unk_1C.vz += 0x200;
        if ( obj->unk_0.unk_1C.vx >= 0x1E00 ) {
            unit->unk_18D++;
            func_8017C444( ctx, obj );
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->unk_18D == 3 ) {
            if ( obj->unk_A38.unk_14 == 12 ) {
                func_8017C480( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 24 ) {
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                func_8017C528( ctx, unit, &group->unk_1C[group->unk_C[0]] );
            } else if ( obj->unk_A38.unk_14 == 26 ) {
                func_8017C4E4( ctx, obj );
            }
        }
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017DB2C[D_8017DB7C][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017DB4C[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DB4C[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DB4C[k][i] ) {
                    func_800641E0( D_8017DB4C[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C3BC

Sets up the camera moves
================
*/
void func_8017C3BC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4B000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x8C ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C444

Sets up the camera moves
================
*/
void func_8017C444( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8017C480

Sets up the camera moves
================
*/
void func_8017C480( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x1DC00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xD200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x46000;
    ctx->unk_7024.unk_24[0].unk_0 = 8;
    ctx->unk_7024.unk_24[0].unk_4 = 8;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 8;
    ctx->unk_7024.unk_24[1].unk_4 = 8;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C4E4

Sets up the camera moves
================
*/
void func_8017C4E4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x1DC00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3E800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x46000;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C528

Starts effect 0x60E on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 0x10;
    }
    id = func_800A1C6C( ctx, 0x60E, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

/*
================
func_8017C620

Effect handler: while its timer runs, on every fourth frame starts func_8017C79C and
func_8017D280 at a random place around the first entry's start (x and z within its spread
unk_4.unk_4, which then grows by 0x40); then, with D_8017DB7C set, it starts func_8017D6EC at
that start, and the record ends and takes one from D_800D3034
================
*/
void func_8017C620( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    UnkEffectEntry_80087A74 entry;
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    VECTOR *pos;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 3 ) ) {
            pos = &move->unk_2C;
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C79C( ctx, pos );
            func_8017D280( ctx, pos );
            move->unk_4 += 0x40;
        }
        rec->unk_6--;
    } else {
        if ( D_8017DB7C ) {
            func_8017D6EC( ctx, &move->unk_C );
        }
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_8017C79C

Starts effect 0x60F: one entry of kind 1
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C79C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 1;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_C.vz = pos->vz;
    id = func_800A1C6C( ctx, 0x60F, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
    }
}

/*
================
func_8017C818

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place, for 20 frames. Step 2: the record's unk_6 counts up;
each model bobs above its start by rsin( unk_6 * 51 ) / 20 (in 1/256 units) until its frames run
out, then goes and starts func_8017CF24 and func_8017CA98 at its place. When nothing is left the
record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C818( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_1 |= 0x1;
                move = &entry->unk_4;
                func_8006CF9C( move, &model->unk_4 );
                move->unk_0 = 20;
                move->unk_4 = 20;
            }
        }
        break;
    case 2:
        live = 0;
        rec->unk_6++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_4--;
                move->unk_2C.vx = move->unk_C.vx;
                move->unk_2C.vz = move->unk_C.vz;
                move->unk_2C.vy = move->unk_C.vy - ( rsin( rec->unk_6 * 51 ) << 8 ) / 20;
                func_8006CF9C( move, &model->unk_4 );
                if ( move->unk_4 != 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    func_8017CF24( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz );
                    func_8017CA98( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz );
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
func_8017CA98

Starts effect 0x610: 6 entries
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CA98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 6; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    id = func_800A1C6C( ctx, 0x610, 6, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
    }
}

/*
================
func_8017CB20

Effect handler: waits out the record's timer, then shows the model of each entry in use at
three times scale and a random turn, spread around the first entry's place (func_800A385C),
as a 20-frame move to twice its end point. After that it spins the models a little faster each
frame and shrinks them to nothing over 20 frames; the record ends when no model is left, and
takes one from D_800D3034 (as cdgd01's func_8017CFA4)
================
*/
void func_8017CB20( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;
    s32                     scale;
    s32                     frames;

    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
            return;
        }
        rec->unk_0++;
        entry = rec->unk_8;
        pos = rec->unk_8[0].unk_4.unk_2C;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x3000;
                model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                    rand() & 0xFFF;
                func_800A385C( entry, pos, i, 1 );
                entry->unk_4.unk_0 = 20;
                entry->unk_4.unk_4 = 20;
                entry->unk_4.unk_1C.vx *= 2;
                entry->unk_4.unk_1C.vy *= 2;
                entry->unk_4.unk_1C.vz *= 2;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            }
        }
        rec->unk_6 = 20;
    } else {
        live = 0;
        entry = rec->unk_8;
        scale = 6;
        frames = 20;
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
        }
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vx += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
                model->unk_4.unk_4.vy += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
                model->unk_4.unk_4.vz += ( rand() % 4 + 4 ) * 8 + rec->unk_6 * 6;
                if ( model->unk_4.unk_1C.vx > 0 ) {
                    model->unk_4.unk_1C.vx -= ( scale << 12 ) / frames;
                    model->unk_4.unk_1C.vy -= ( scale << 12 ) / frames;
                    model->unk_4.unk_1C.vz -= ( scale << 12 ) / frames;
                }
                func_8006C250( &entry->unk_4 );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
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
    }
}

/*
================
func_8017CF24

Starts effect 0x611: 12 entries
================
*/
s32 func_8017CF24( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 0;
        if ( !( i & 3 ) ) {
            entries[i].unk_1 = 0x51;
        } else {
            entries[i].unk_1 = 0x50;
        }
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x611, 12, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017CFEC

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i * 2 + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CFEC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                    entry->unk_4.unk_8 = i * 2 + 1;
                    entry->unk_4.unk_4 = entry->unk_4.unk_0 = far ? 16 : 8;
                    func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                }
            }
        }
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
func_8017D280

Starts effect 0x61B: 1 entry
================
*/
s32 func_8017D280( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x61B, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D32C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale (0x400, 0x4000, 0x400), red 8, and gives the
entry the record's unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8, widens by
unk_4.unk_4 << 7 and shrinks in height by 0x200; its count and its lit colours move by unk_6. In
step 2 a count reaching 0x40 holds the colours at 0x40; in step 3 a count reaching 0 drops the
model. When nothing is left step 2 moves on to step 3 with unk_6 negated, and step 3 ends the
record and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D32C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0x400;
                model->unk_4.unk_1C.vy = 0x4000;
                model->unk_1 |= 0x8;
                model->unk_6C[0] = 8;
                model->unk_6C[1] = model->unk_6C[2] = 0;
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
                model->unk_4.unk_1C.vx += move->unk_4 << 7;
                model->unk_4.unk_1C.vy -= 0x200;
                model->unk_4.unk_1C.vz += move->unk_4 << 7;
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
                    if ( move->unk_0 >= 0x40 ) {
                        if ( model->unk_6C[0] ) {
                            model->unk_6C[0] = 0x40;
                        }
                        if ( model->unk_6C[1] ) {
                            model->unk_6C[1] = 0x40;
                        }
                        if ( model->unk_6C[2] ) {
                            model->unk_6C[2] = 0x40;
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

/*
================
func_8017D6EC

Starts effect 0x61C: 1 entry
================
*/
s32 func_8017D6EC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x43;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    id = func_800A1C6C( ctx, 0x61C, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

/*
================
func_8017D78C

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models (0x200 wide, 0x155 high a frame) and turns them by 0x40, each after its delay
unk_4.unk_0, lowering all but the first, and fades their colours by the record's step unk_6: up
to 0x80 (step 2), then, with the step negated, down to 0 (step 3), when the record ends and
takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D78C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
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
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_0 = 0;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = 0;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vz = 0;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
                model->unk_1 |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vy += 0x40;
                model->unk_4.unk_1C.vx += 0x200;
                model->unk_4.unk_1C.vy += 0x155;
                model->unk_4.unk_1C.vz += 0x200;
                move = &entry->unk_4;
                if ( move->unk_0 != 0 ) {
                    if ( --move->unk_0 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->unk_2C.vz -= move->unk_4;
                        func_8006CF9C( move, &model->unk_4 );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
                    model->unk_1 |= 0x8;
                    if ( rec->unk_0 == 2 ) {
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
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
