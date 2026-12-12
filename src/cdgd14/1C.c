// 1C.c -- BIN\CDGD.BIN entry 14, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd14/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D6BC, step 1 grows it to 0x1200, step 3 turns
the camera on frame 16 and on frame 34 starts the effect of the kind (D_8017D70C) on every unit
of every group (func_8017C63C or func_8017CE14); steps 2-4 play the animations of the table one
after the other, step 5 fades to white once no effect is left, step 6 waits for the fade and
returns 1. Each frame plays the sound of the loaded animation's D_8017D6DC row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;
    s32               j;

    D_8017D70C = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = 0;
        obj->unk_0.unk_C.vz = -0x15E;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017D6BC[D_8017D70C][0], 4 );
        func_8017C4F0( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x90;
        obj->unk_0.unk_1C.vy += 0x90;
        obj->unk_0.unk_1C.vz += 0x90;
        if ( obj->unk_0.unk_1C.vx >= 0x1200 ) {
            unit->unk_18D++;
            func_8017C578( ctx, obj );
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->unk_18D == 3 ) {
            if ( obj->unk_A38.unk_14 == 16 ) {
                func_8017C5DC( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 34 ) {
                if ( !D_8017D70C ) {
                    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the animation
                        // row below, as in cdgd09's handler
                        k = ctx->unk_50.unk_4[i];
                        group = &ctx->unk_50.unk_14[k];
                        for ( j = 0; j < group->unk_A; j++ ) {
                            func_8017C63C( ctx, unit,
                                           &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]],
                                           &obj->unk_0.unk_C );
                        }
                    }
                } else {
                    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                        k = ctx->unk_50.unk_4[i];
                        group = &ctx->unk_50.unk_14[k];
                        for ( j = 0; j < group->unk_A; j++ ) {
                            func_8017CE14( ctx, unit,
                                           &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]],
                                           &obj->unk_0.unk_C );
                        }
                    }
                }
            }
        }
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D6BC[D_8017D70C][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D6DC[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D6DC[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D6DC[k][i] ) {
                    func_800641E0( D_8017D6DC[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C4F0

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C4F0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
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
func_8017C578

Moves the camera eye and target over 32 frames
================
*/
void func_8017C578( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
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
func_8017C5DC

Sets up the camera moves
================
*/
void func_8017C5DC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x43C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x16200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x38000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x6400;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C63C

Starts effect 0x607 from unit to target: one entry of kind 0 from pos moved by (0, -0x2800,
-0x5000) to target's place plus its offset, over 16 frames
================
*/
s32 func_8017C63C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy - 0x2800;
            entries[i].unk_4.unk_C.vz = pos->vz - 0x5000;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_8 = j + i * 2;
            entries[i].unk_4.unk_4 = 0x10;
            entries[i].unk_4.unk_0 = 0x10;
        }
        id = func_800A1C6C( ctx, 0x607, 1, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017C79C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale 0x400, turned at random about x, half a turn
about y and 0x400 about z. Step 2: each entry counts down its delay unk_4.unk_8, then steps its
move, grows by 0x200 and turns by 0x100 about x a frame; when its frames run out it starts
func_8017CAB8 at its place and its model lights up grey 0x80 (flag 0x8), then fades by 8 a
frame and goes. When nothing is left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C79C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x400;
                model->unk_4.unk_4.vx = rand() & 0xFFF;
                model->unk_4.unk_4.vy = 0;
                model->unk_4.unk_4.vz = 0x400;
                model->unk_4.unk_4.vy += 0x800;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    entry->unk_4.unk_8--;
                    live++;
                } else if ( func_800A1778( entry, &model, &obj ) ) {
                    move = &entry->unk_4;
                    func_8006C250( move );
                    func_8006CF9C( move, &model->unk_4 );
                    model->unk_4.unk_1C.vx += 0x200;
                    model->unk_4.unk_1C.vy += 0x200;
                    model->unk_4.unk_1C.vz += 0x200;
                    model->unk_4.unk_4.vx += 0x100;
                    if ( entry->unk_4.unk_4 != 0 ) {
                        live++;
                    } else if ( !( model->unk_1 & 0x8 ) ) {
                        func_8017CAB8( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz );
                        live++;
                        model->unk_1 |= 0x8;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                    } else {
                        model->unk_6C[0] -= 8;
                        model->unk_6C[1] -= 8;
                        model->unk_6C[2] -= 8;
                        if ( model->unk_6C[2] != 0 ) {
                            live++;
                        } else {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        }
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
func_8017CAB8

Starts effect 0x608: 12 entries
================
*/
s32 func_8017CAB8( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 0;
        if ( !( i & 3 ) ) {
            entries[i].unk_1 = 0x89;
        } else {
            entries[i].unk_1 = 0x80;
        }
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x608, 12, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017CB80

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i * 2 + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CB80( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017CE14

Starts effect 0x624 from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017CE14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
            entries[i].unk_4.unk_C.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
            entries[i].unk_4.unk_C.vy += ( ( rand() & 0x7F ) - 0xCF ) << 8;
            entries[i].unk_4.unk_C.vz = ( pos->vz - 0x190 ) << 8;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_1C.vz += ( rand() & 0x1FF ) << 8;
            entries[i].unk_4.unk_4 = 0x12;
            entries[i].unk_4.unk_0 = 0x12;
            entries[i].unk_4.unk_8 = j * 8 + i;
        }
        id = func_800A1C6C( ctx, 0x624, 8, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017CFF0

Effect handler. Step 1: the record moves on and each entry with a model places it
(func_80078A7C) at scale (0x1000, 0x200, 0x2000), turned a quarter (0x400) about z, flag 0x4,
colour slot 6, and the colour D_8017D710 starts at 0x1000. Step 2: an entry whose delay
unk_4.unk_8 runs turns its model on (flag 0x1) when the delay runs out; any other steps its
move, narrows by 0x155 and deepens by 0x100, and on every other frame starts func_8017D354 from
its place to the model's unk_4.unk_1C; once its frames run out the model goes. Each frame of
step 2 raises the colour by 0x80 up to 0x4000 and sets it (func_80088870). When nothing is left
the record ends, takes one from D_800D3034 and hits the record's target (func_800A2194)
================
*/
void func_8017CFF0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = 0x1000;
                model->unk_4.unk_1C.vy = 0x200;
                model->unk_4.unk_1C.vz = 0x2000;
                model->unk_4.unk_4.vz += 0x400;
                model->unk_1 |= 0x4;
                model->unk_2 = 6;
            }
        }
        D_8017D710.vx = D_8017D710.vy = D_8017D710.vz = 0x1000;
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_8 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                    live++;
                } else if ( func_800A1778( entry, &model, &obj ) ) {
                    move = &entry->unk_4;
                    func_8006C250( move );
                    func_8006CF9C( move, &model->unk_4 );
                    model->unk_4.unk_1C.vx -= 0x155;
                    model->unk_4.unk_1C.vz += 0x100;
                    if ( move->unk_4 != 0 ) {
                        live++;
                        if ( !( move->unk_4 & 1 ) ) {
                            func_8017D354( ctx, &move->unk_2C, &model->unk_4.unk_1C );
                        }
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                }
            }
        }
        if ( D_8017D710.vx < 0x4000 ) {
            D_8017D710.vx += 0x80;
            D_8017D710.vy += 0x80;
            D_8017D710.vz += 0x80;
        }
        func_80088870( ctx, D_8017D710.vx, D_8017D710.vy, D_8017D710.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 2, 7, 0x91, 0x88 );
        }
        break;
    }
}

/*
================
func_8017D354

Starts effect 0x625: one entry of kind 0x62 from pos to dest
================
*/
s32 func_8017D354( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy;
            entries[i].unk_4.unk_C.vz = pos->vz;
            entries[i].unk_4.unk_1C.vx = dest->vx;
            entries[i].unk_4.unk_1C.vy = dest->vy;
            entries[i].unk_4.unk_1C.vz = dest->vz;
        }
        func_800A1C6C( ctx, 0x625, 1, entries );
    }
    return 0;
}

/*
================
func_8017D444

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4 and 0x8) at its place with the entry's scale unk_4.unk_1C,
turned a quarter (0x400) about z, colour slot 6 or 7 at random and grey 0x40. Step 2: each
model fades by 8 a frame and is dropped once its colour is gone; the record ends when no entry
is left, and takes one from D_800D3034
================
*/
void func_8017D444( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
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
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = entry->unk_4.unk_1C.vx;
                model->unk_4.unk_1C.vy = entry->unk_4.unk_1C.vy;
                model->unk_4.unk_1C.vz = entry->unk_4.unk_1C.vz;
                model->unk_4.unk_4.vz += 0x400;
                model->unk_1 |= 0x4 | 0x8;
                model->unk_2 = ( rand() & 1 ) ? 6 : 7;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x40;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_6C[0] -= 8;
                model->unk_6C[1] -= 8;
                model->unk_6C[2] -= 8;
                if ( model->unk_6C[0] != 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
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
