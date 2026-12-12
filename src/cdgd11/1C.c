// 1C.c -- BIN\CDGD.BIN entry 11, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd11/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017DAC8, step 1 grows it to 0x1000 and fades the
screen in, step 2 starts the effect of the kind (D_8017DB18): the first kind on frame 40 with
func_8017D7B0, the second on frame 85 on every unit of every group; steps 2-4 play the
animations of the table one after the other once no effect is left, step 5 fades to white,
step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded animation's
D_8017DAE8 row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               row;
    s32               i;
    s32               j;

    D_8017DB18 = unit->unk_128->unk_1 >= 21;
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
        func_8006DCA0( ctx, 0xB, D_8017DAC8[D_8017DB18][0], 4 );
        func_8017C4A4( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x80;
        obj->unk_0.unk_1C.vy += 0x80;
        obj->unk_0.unk_1C.vz += 0x80;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            func_8017C52C( ctx, obj );
            func_8006DCEC( ctx, 0xB, 0 );
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
        }
        break;
    case 2:
        if ( !D_8017DB18 ) {
            if ( obj->unk_A38.unk_14 == 40 ) {
                unit->unk_18D++;
                func_8017C590( ctx, obj );
                func_8017D7B0( ctx, unit, NULL );
            }
        } else if ( obj->unk_A38.unk_14 == 85 ) {
            unit->unk_18D++;
            func_8017C5CC( ctx, obj );
            for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                k = ctx->unk_50.unk_4[i];
                group = &ctx->unk_50.unk_14[k];
                for ( j = 0; j < group->unk_A; j++ ) {
                    func_8017CBF8( ctx, unit, &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]],
                                   &obj->unk_0.unk_C );
                }
            }
        }
    case 3:
    case 4:
        if ( ( obj->unk_A38.unk_C & 0x1 ) && D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            anim = D_8017DAC8[D_8017DB18][unit->unk_18D - 1];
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
    row = obj->unk_A38.unk_18;
    if ( row < 3 ) {
        if ( row >= 0 && D_8017DAE8[row][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DAE8[row][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DAE8[row][i] ) {
                    func_800641E0( D_8017DAE8[row][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C4A4

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x16300;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x38400;
    ctx->unk_7024.unk_24[0].unk_0 = 30;
    ctx->unk_7024.unk_24[0].unk_4 = 30;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x9C ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C52C

Moves the camera eye and target over 32 frames
================
*/
void func_8017C52C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x34000;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xE400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x46000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x12C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C590

Sets up the camera moves
================
*/
void func_8017C590( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8017C5CC

Sets up the camera moves
================
*/
void func_8017C5CC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x25800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0xFA00;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C62C

Starts effect 0x5EB from unit to target: 8 entries of kind 0x93 at random places ahead, each
moving 0x60000 in z over 8..15 frames
================
*/
s32 func_8017C62C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 0;
            entries[i].unk_1 = 0x93;
            entries[i].unk_4.unk_C.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].unk_4.unk_C.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz + 0x60000;
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = ( rand() & 7 ) + 8;
            entries[i].unk_4.unk_8 = j * 16 + i;
        }
        id = func_800A1C6C( ctx, 0x5EB, 8, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017C780

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x8) at its place at size 0x4000 (0x6000 with D_8017DB18), turned at random (the
same angle about all three axes), grey 4; an entry with an object places it at scale 0. The
colour D_8017DB1C starts at 0x1000. Step 2: an entry counts down its delay unk_4.unk_8, and an
object shows (kind unk_1, 1) when it runs out; then each entry steps its move: a model turns by
0x80 a frame and brightens by 4 up to 0x80, an object grows by 0x400 a frame up to 0x4000; either
goes when its frames run out. Each frame of step 2 raises the colour by 0x80 up to 0x4000 and
sets it (func_80088870); when nothing is left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C780( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of model->unk_4. R36: declared, unused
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
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    move = &entry->unk_4;
                    func_8006CF9C( move, &model->unk_4 );
                    model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz =
                        D_8017DB18 ? 0x6000 : 0x4000;
                    model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                        rand() & 0xFFF;
                    model->unk_1 |= 0x8;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 4;
                } else {
                    move = &entry->unk_4;
                    func_8006CF9C( move, &obj->unk_4 );
                    obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = 0;
                }
            }
        }
        D_8017DB1C.vx = D_8017DB1C.vy = D_8017DB1C.vz = 0x1000;
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_8 == 0 && !func_800A1778( entry, &model, &obj ) ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    if ( func_800A1778( entry, &model, &obj ) ) {
                        move = &entry->unk_4;
                        func_8006C250( move );
                        func_8006CF9C( move, &model->unk_4 );
                        model->unk_4.unk_4.vx += 0x80;
                        model->unk_4.unk_4.vy += 0x80;
                        model->unk_4.unk_4.vz += 0x80;
                        if ( move->unk_4 != 0 ) {
                            model->unk_1 |= 0x8;
                            live++;
                            if ( model->unk_6C[0] ) {
                                model->unk_6C[0] += 4;
                            }
                            if ( model->unk_6C[1] ) {
                                model->unk_6C[1] += 4;
                            }
                            if ( model->unk_6C[2] ) {
                                model->unk_6C[2] += 4;
                            }
                            if ( model->unk_6C[0] >= 0x80 ) {
                                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                            }
                        } else {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        }
                    } else {
                        move = &entry->unk_4;
                        func_8006C250( move );
                        func_8006CF9C( move, &obj->unk_4 );
                        if ( obj->unk_50.unk_20.vx < 0x4000 ) {
                            obj->unk_50.unk_20.vx += 0x400;
                            obj->unk_50.unk_20.vy += 0x400;
                        }
                        if ( move->unk_4 != 0 ) {
                            live++;
                        } else {
                            entry->unk_0 &= ~0x1;
                            obj->unk_0 = 0;
                        }
                    }
                }
            }
        }
        if ( D_8017DB1C.vx < 0x4000 ) {
            D_8017DB1C.vx += 0x80;
            D_8017DB1C.vy += 0x80;
            D_8017DB1C.vz += 0x80;
        }
        func_80088870( ctx, D_8017DB1C.vx, D_8017DB1C.vy, D_8017DB1C.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017CBF8

Starts effect 0x5EC on target: two entries from pos (in whole units, moved by (0, -0xF0, 0x64))
to target's place plus its offset, the first of kind 0x60, the second of kind 0x4F
================
*/
s32 func_8017CBF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x60;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = ( pos->vy - 0xF0 ) << 8;
        entries[i].unk_4.unk_C.vz = ( pos->vz + 0x64 ) << 8;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
    }
    id = func_800A1C6C( ctx, 0x5EC, 2, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017CD2C

Starts effect 0x5ED from unit on target: one entry of kind 0x5F at target's place plus its
offset, for 16 frames; the record keeps both units and target's func_80071B0C value
================
*/
s32 func_8017CD2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5F;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    entry.unk_4.unk_4 = 0x10;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x5ED, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_C = func_80071B0C( func_80071B00( target ) ) / 256;
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017CE30

Command callback
================
*/
void func_8017CE30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2194( ctx, target, 0x10, 1, 7, 0x85, 0x85 );
    func_800A2470( ctx, target, 6, 1, 0xA );
}

/*
================
func_8017CEA0

Starts effect 0x65 on target: 12 entries of kind 0x20 at its place plus its offset
================
*/
s32 func_8017CEA0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 0x20;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x65, 12, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_0 = target;
            D_8012D3F0[id].unk_8 = 0x10;
        }
    }
    return 0;
}

/*
================
func_8017CFC8

Effect handler, as cdef01 func_8017F90C (with the models facing half a turn more when the record
target is a party unit) but without the light, the camera and the objects' trail; when nothing
is left, func_8017CD2C and func_8017CEA0 run from the unit on the target and the record ends,
takes one from D_800D3034 and is freed
================
*/
void func_8017CFC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                    model->unk_2 = 6;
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
                    model->unk_4.unk_1C.vy = ( dist << 12 ) / 100;
                    move->unk_1C = prev;
                    if ( move->unk_4 <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( move->unk_4 > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            func_8017CD2C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0,
                           D_8012D3F0[rec - D_800D2CDC].unk_4 );
            func_8017CEA0( ctx, D_8012D3F0[rec - D_800D2CDC].unk_0,
                           D_8012D3F0[rec - D_800D2CDC].unk_4 );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
        break;
    }
}

/*
================
func_8017D490

Effect handler. Step 1: at 16 frames left shows each entry's model (0x1) at a scale of the
record's D_8012D3F0 word unk_C / 60, a quarter of it as the shrink step, and runs
func_8006DCA0 on the record target's func_80071C04 id; counts the frames down, and when they
run out moves the record on with 4 more. Step 2: each model shrinks by its step while its
frames last, then is dropped; when no entry is left, runs func_8017CE30 on the record's units,
ends the record and takes one from D_800D3034
================
*/
void func_8017D490( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;
    // RULE-EXCEPTION: R30, scale also holds the shrink step in step 2; a second local for it
    // moves the registers of step 1 (tested)
    s32                     scale;
    s32                     n;

    switch ( rec->unk_0 ) {
    case 1:
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 == 16 ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    scale = ( D_8012D3F0[rec - D_800D2CDC].unk_C << 12 ) / 60;
                    entry->unk_4.unk_8 = scale / 4;
                    model->unk_4.unk_1C.vx = scale;
                    model->unk_4.unk_1C.vy = scale;
                    model->unk_4.unk_1C.vz = scale;
                    func_8006DCA0( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), -1,
                                   1 );
                }
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                } else {
                    rec->unk_0++;
                    entry->unk_4.unk_4 = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                scale = entry->unk_4.unk_8;
                model->unk_4.unk_1C.vx -= scale;
                model->unk_4.unk_1C.vy -= scale;
                model->unk_4.unk_1C.vz -= scale;
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            n = rec - D_800D2CDC;
            func_8017CE30( ctx, D_8012D3F0[n].unk_0, D_8012D3F0[n].unk_4 );
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017D7B0

Starts effect 0x622 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017D7B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x622, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

/*
================
func_8017D8A8

Effect handler: while its timer runs, on every other frame moves the first entry's place to a
random point around its start (x and z within its spread unk_4.unk_4, which then grows by 0x20)
and starts func_8017C62C; then the record ends, takes one from D_800D3034 and hits every unit of
every group (func_800A2470). The pattern of cdgd07's func_8017C82C
================
*/
void func_8017D8A8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps 0x40 here (make eucheck: mixed; the rest of the US gap is 2.7.2's own);
    // cdgd07 func_8017C82C has the same entry. R36: declared, unused
    UnkEffectEntry_80087A74 entry;
    UnkMove_8006C250 *move;
    UnkGroup_80071C48 *group;
    s32 d;
    s32 i;
    s32 j;
    s32 k;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 1 ) ) {
            move = &rec->unk_8[0].unk_4;
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C62C( ctx, NULL, NULL );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        rec->unk_0 = 0;
        D_800D3034--;
        for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
            k = ctx->unk_50.unk_4[i];
            group = &ctx->unk_50.unk_14[k];
            for ( j = 0; j < group->unk_A; j++ ) {
                func_800A2470( ctx, &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]], 6, 1, 0xA );
            }
        }
    }
}
