// 1C.c -- BIN\CDGD.BIN entry 7, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd07/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D218, step 1 grows it to 0xC00, step 2 on the cue
frame of the kind (D_8017D268) fades the colour back, darkens the scene, points the view above
the model and starts the effects, steps 2-4 play the animations of the table one after the
other, step 5 fades to white 60 frames after the cue once no effect is left, step 6 waits for the fade and returns 1.
Each frame plays the sound of the loaded animation's D_8017D238 row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48  *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D268 = unit->unk_128->unk_1 < 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = -0x96;
        obj->unk_0.unk_C.vz = -0xFA;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017D218[D_8017D268][0], 4 );
        if ( !D_8017D268 ) {
            func_8017C578( ctx, obj );
        } else {
            func_8017C680( ctx, obj );
        }
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0xC00 ) {
            unit->unk_18D++;
            if ( !D_8017D268 ) {
                func_8017C5BC( ctx, obj );
            } else {
                func_8017C6C4( ctx, obj );
            }
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D268 ) {
            if ( obj->unk_A38.unk_14 == 35 ) {
                func_80088728( ctx, 0, 0, 0, 0x20, 0 );
                func_80088870( ctx, 0x7000, 0x7000, 0x7000, 0, 0, 2 );
                func_80088870( ctx, 0, 0, 0, 0, 0, 4 );
                ctx->unk_6EE4.unk_14.unk_2C.vx = obj->unk_0.unk_C.vx << 8;
                ctx->unk_6EE4.unk_14.unk_2C.vy = ( obj->unk_0.unk_C.vy + 0x1F4 ) << 8;
                ctx->unk_6EE4.unk_14.unk_2C.vz = ( obj->unk_0.unk_C.vz + 0x50 ) << 8;
                D_8017D27C = 0;
                func_8017C620( ctx, obj );
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                target = &group->unk_1C[group->unk_C[0]];
                func_8017CA78( ctx, unit, target );
                func_8017C728( ctx, unit, target );
            }
        } else if ( obj->unk_A38.unk_14 == 15 ) {
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
            func_80088870( ctx, 0x7000, 0x7000, 0x7000, 0, 0, 2 );
            func_80088870( ctx, 0, 0, 0, 0, 0, 4 );
            ctx->unk_6EE4.unk_14.unk_2C.vx = obj->unk_0.unk_C.vx << 8;
            ctx->unk_6EE4.unk_14.unk_2C.vy = ( obj->unk_0.unk_C.vy + 0x1F4 ) << 8;
            ctx->unk_6EE4.unk_14.unk_2C.vz = ( obj->unk_0.unk_C.vz + 0x50 ) << 8;
            D_8017D27C = 0;
            func_8017CE9C( ctx, &obj->unk_0.unk_C );
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D218[D_8017D268][unit->unk_18D - 1];
            if ( anim >= 0 ) {
                func_8006DCA0( ctx, 0xB, anim, 4 );
                unit->unk_18D++;
            } else {
                unit->unk_18D = 5;
            }
        }
        break;
    case 5:
        if ( ++D_8017D27C >= 60 && D_800D3034 <= 0 ) {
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
        if ( k >= 0 && D_8017D238[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D238[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D238[k][i] ) {
                    func_800641E0( D_8017D238[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C578

Sets up the camera moves
================
*/
void func_8017C578( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x38C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0xB000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x1F000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x7A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0x3000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C5BC

Moves the camera eye and target over 16 frames
================
*/
void func_8017C5BC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x21400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x4000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xB000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C620

Sets up the camera moves
================
*/
void func_8017C620( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x55800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x4000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C680

Sets up the camera moves
================
*/
void func_8017C680( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x38C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0xB000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x1F000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x7A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0x3000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C6C4

Sets up the camera moves
================
*/
void func_8017C6C4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x26A00;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x36000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xF000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C728

Starts effect 0x612 on target: one entry of kind 0 at its place plus its offset, x cleared and
y at -0x2800, 16 frames left; the effect's timer 60
================
*/
s32 func_8017C728( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
        entries[i].unk_4.unk_C.vy = -0x2800;
        entries[i].unk_4.unk_4 = 0x10;
    }
    id = func_800A1C6C( ctx, 0x612, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

/*
================
func_8017C82C

Effect handler: while its timer runs, on every other frame starts func_8017C978 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then the record ends and takes one from D_800D3034
================
*/
void func_8017C82C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    UnkEffectEntry_80087A74 entry;
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 1 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C978( ctx, &move->unk_2C );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_8017C978

Starts effect 0x65: four entries at pos, the first of kind 0x8A and the others of kind 0x81
================
*/
s32 func_8017C978( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = ( i != 0 ) ? 0x81 : 0x8A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x65, 4, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_8 = 0x10;
        }
    }
    return 0;
}

/*
================
func_8017CA78

Starts effect 0x61D on target: one entry of kind 0x53 at its place plus its offset, x cleared;
the effect's timer 30
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CA78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x53;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = i * -200;
        entries[i].unk_4.unk_C.vx = 0;
    }
    id = func_800A1C6C( ctx, 0x61D, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x1E;
        effect->unk_8[0].unk_4.unk_1C.vz = 0;
        effect->unk_8[0].unk_4.unk_8 = 0xCC;
        effect->unk_8[0].unk_4.unk_4 = 0;
    }
}

/*
================
func_8017CB88

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x4, colour slot 3) at its place with no width or depth, at an
angle i * 0x1000 / n and the first entry's unk_4.unk_1C.vz. Then every frame each entry turns
by 0x40 and counts up its unk_4.unk_4; step 2 widens each model by 0x100 a frame while its vz
grows by 4 up to the first entry's unk_4.unk_8, step 3 waits out the record's unk_6, step 4
narrows them again and drops them once vz is down to 0. When no entry is left in a step, the
next one starts; after step 4 the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CB88( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x80 below model and obj (make eucheck: source); the starters
    // of the family (cdef01, cdef05, cdef08, cdef09, cdef11, cdef12) use entries[2].
    // R36: declared, unused
    UnkEffectEntry_80087A74 entries[2];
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
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = rec->unk_8[0].unk_4.unk_1C.vz;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vz = 0;
                model->unk_1 |= 0x4;
                model->unk_2 = 3;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_1C.vy += 0x40;
                if ( rec->unk_0 == 2 ) {
                    move->unk_1C.vz += 4;
                    if ( move->unk_1C.vz < rec->unk_8[0].unk_4.unk_8 ) {
                        live++;
                        model->unk_4.unk_1C.vx += 0x100;
                        model->unk_4.unk_1C.vz += 0x100;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( rec->unk_6 != 0 ) {
                        live++;
                        rec->unk_6--;
                    }
                } else if ( rec->unk_0 == 4 ) {
                    move->unk_1C.vz -= 4;
                    if ( move->unk_1C.vz <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                        model->unk_4.unk_1C.vx -= 0x100;
                        model->unk_4.unk_1C.vz -= 0x100;
                    }
                }
                move->unk_4++;
            }
        }
        if ( !live ) {
            if ( ++rec->unk_0 >= 5 ) {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

/*
================
func_8017CE9C

Starts effect 0x61E: 10 entries
================
*/
s32 func_8017CE9C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 0x20;
        entries[i].unk_1 = i;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_0 = i * -0x199;
        entries[i].unk_4.unk_4 = i * 3 + 1;
        entries[i].unk_4.unk_8 = 0x118;
    }
    func_800A1C6C( ctx, 0x61E, 10, entries );
    return 0;
}

/*
================
func_8017CF34

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
0) on a circle around its start unk_4.unk_C: angle unk_4.unk_0, radius unk_4.unk_8 (in 1/256
units). Step 2: an entry counts down its delay unk_4.unk_4 and then shows its object again
(kind unk_1, 1); once the delay is out it keeps its place on the circle until its object's
model is done (unk_50.unk_16 0), when it goes. When nothing is left the record ends and takes
one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CF34( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of obj->unk_4. R36: declared, unused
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
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 0 );
                move = &entry->unk_4;
                move->unk_2C.vx = move->unk_C.vx
                                  + ( ( rcos( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                move->unk_2C.vy = move->unk_C.vy
                                  + ( ( rsin( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                move->unk_2C.vz = move->unk_C.vz;
                func_8006CF9C( move, &obj->unk_4 );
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
                    live++;
                    if ( --move->unk_4 == 0 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                    }
                } else {
                    move->unk_2C.vx = move->unk_C.vx
                                      + ( ( rcos( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                    move->unk_2C.vy = move->unk_C.vy
                                      + ( ( rsin( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( obj->unk_50.unk_16 ) {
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
        }
        break;
    }
}
