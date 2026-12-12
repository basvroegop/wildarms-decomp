// 1C.c -- BIN\CDGD.BIN entry 3, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd03/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 (placed by the kind, D_8017DA80) and plays its first animation of D_8017DA30, step 1
grows it to 0x1000; step 2 for the first kind on frame 20 darkens the screen, aims the camera
and starts the effect on every unit of every group; for the second kind the model moves back
from frame 11 to 25 and forward from 31 to 57, with a camera turn on frame 40 and on frame 45
the effect on every unit, func_8017D518 on the first unit and a flash. Steps 2-4 play the
animations of the table one after the other, step 5 shrinks the second kind's model and fades
to white once no effect is left, step 6 waits for the fade and returns 1. Each frame plays the
sound of the loaded animation's D_8017DA50 row on its cue frames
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

    D_8017DA80 = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        if ( !D_8017DA80 ) {
            obj->unk_0.unk_C.vx = 0;
            obj->unk_0.unk_C.vy = -0x96;
            obj->unk_0.unk_C.vz = -0xFA;
            func_8017C708( ctx, obj );
        } else {
            obj->unk_0.unk_C.vx = 0;
            obj->unk_0.unk_C.vy = -0x96;
            obj->unk_0.unk_C.vz = 0x64;
            func_8017C860( ctx, obj );
        }
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017DA30[D_8017DA80][0], 4 );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            func_8006DCEC( ctx, 0xB, 0 );
            if ( !D_8017DA80 ) {
                func_8017C794( ctx, obj );
            } else {
                func_8017C8A8( ctx, obj );
            }
        }
        break;
    case 2:
        if ( !D_8017DA80 ) {
            // two tests, as retail makes them (the second kind's frames are ranges)
            if ( obj->unk_A38.unk_14 >= 20 ) {
                if ( obj->unk_A38.unk_14 == 20 ) {
                    func_80088728( ctx, 0, 0, 0, 1, 0 );
                    func_80088870( ctx, 0x7000, 0x7000, 0x7000, 0, 0, 2 );
                    func_80088870( ctx, 0, 0, 0, 0, 0, 4 );
                    ctx->unk_6EE4.unk_14.unk_2C.vx = obj->unk_0.unk_C.vx << 8;
                    ctx->unk_6EE4.unk_14.unk_2C.vy = ( obj->unk_0.unk_C.vy + 0x64 ) << 8;
                    ctx->unk_6EE4.unk_14.unk_2C.vz = ( obj->unk_0.unk_C.vz + 0x50 ) << 8;
                    func_8017C7F8( ctx, obj );
                    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the
                        // animation row below, as in cdgd09's handler
                        k = ctx->unk_50.unk_4[i];
                        group = &ctx->unk_50.unk_14[k];
                        for ( j = 0; j < group->unk_A; j++ ) {
                            func_8017C97C( ctx, unit,
                                           &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]],
                                           &obj->unk_0.unk_C );
                        }
                    }
                }
            }
        } else if ( obj->unk_A38.unk_14 >= 11 ) {
            if ( obj->unk_A38.unk_14 < 26 ) {
                obj->unk_0.unk_C.vz -= 0x6C;
            } else if ( obj->unk_A38.unk_14 >= 31 ) {
                if ( obj->unk_A38.unk_14 >= 40 && obj->unk_A38.unk_14 < 58 ) {
                    if ( obj->unk_A38.unk_14 == 40 ) {
                        func_8017C910( ctx, obj );
                    }
                    if ( obj->unk_A38.unk_14 == 45 ) {
                        for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                            k = ctx->unk_50.unk_4[i];
                            group = &ctx->unk_50.unk_14[k];
                            for ( j = 0; j < group->unk_A; j++ ) {
                                func_8017C97C( ctx, unit,
                                               &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]],
                                               &obj->unk_0.unk_C );
                            }
                        }
                        group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                        func_8017D518( ctx, &group->unk_1C[group->unk_C[0]] );
                        func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
                    }
                }
                if ( obj->unk_A38.unk_14 < 58 ) {
                    obj->unk_0.unk_C.vz += 0x6C;
                }
            }
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017DA30[D_8017DA80][unit->unk_18D - 1];
            if ( anim >= 0 ) {
                func_8006DCA0( ctx, 0xB, anim, 4 );
                unit->unk_18D++;
            } else {
                unit->unk_18D = 5;
            }
        }
        break;
    case 5:
        if ( D_8017DA80 && obj->unk_0.unk_1C.vx != 0 ) {
            obj->unk_0.unk_1C.vx -= 0x100;
            obj->unk_0.unk_1C.vy -= 0x100;
            obj->unk_0.unk_1C.vz -= 0x100;
        }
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
        if ( k >= 0 && D_8017DA50[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DA50[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DA50[k][i] ) {
                    func_800641E0( D_8017DA50[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C708

Sets up the camera moves
================
*/
void func_8017C708( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x38C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0xB000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x1F000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xFF00;
    ctx->unk_7024.unk_24[0].unk_0 = 13;
    ctx->unk_7024.unk_24[0].unk_4 = 13;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x7A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0x3000;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xB000;
    ctx->unk_7024.unk_24[1].unk_0 = 13;
    ctx->unk_7024.unk_24[1].unk_4 = 13;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C794

Moves the camera eye and target over 16 frames
================
*/
void func_8017C794( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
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
func_8017C7F8

Sets up the camera moves
================
*/
void func_8017C7F8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x25400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xA000;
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
func_8017C860

Sets up the camera moves
================
*/
void func_8017C860( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x19C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x14000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x44000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x8A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0x8000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C8A8

Sets up the camera moves
================
*/
void func_8017C8A8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x3C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x19000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0xC400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x19000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x9A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = -0x6000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C910

Sets up the camera moves
================
*/
void func_8017C910( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x19400;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x15000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x1F000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = -0x2000;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x9A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0xD000;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x2000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9A00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0xD000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C97C

Starts effect 0x5E3 from unit to target: for the second kind (D_8017DA80) 16 entries of kind 1
at target's place plus its offset, moved up to 0x7F units at random across and at height
pos->vz - 0x74, each to rise from there by up to 0x1FF units over 16 to 19 frames; else 8
entries of kind 0 from pos (moved at random by up to 0x3F units) to target's place plus its
offset over 8 frames. The entries start two frames apart
================
*/
s32 func_8017C97C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 n;
    s32 i;
    s32 j;
    s32 id;

    n = 8;
    if ( D_8017DA80 ) {
        n = 16;
    }
    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = D_8017DA80 != 0;
            if ( D_8017DA80 ) {
                entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
                func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
                entries[i].unk_4.unk_C.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
                entries[i].unk_4.unk_C.vy += ( ( rand() & 0xFF ) - 0x7F ) << 8;
                entries[i].unk_4.unk_C.vz = ( pos->vz - 0x74 ) << 8;
                entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
                func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
                entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
                entries[i].unk_4.unk_1C.vy = entries[i].unk_4.unk_C.vy;
                entries[i].unk_4.unk_1C.vz += ( rand() & 0x1FF ) << 8;
            } else {
                entries[i].unk_4.unk_C.vx = ( pos->vx + ( rand() & 0x7F ) - 0x3F ) << 8;
                entries[i].unk_4.unk_C.vy = ( pos->vy + ( rand() & 0x3F ) ) << 8;
                entries[i].unk_4.unk_C.vz = ( pos->vz + 0x43 ) << 8;
                entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
                func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            }
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = D_8017DA80 ? ( rand() & 3 ) + 16 : 8;
            entries[i].unk_4.unk_8 = i * 2 + j;
        }
        id = func_800A1C6C( ctx, 0x5E3, n, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017CC58

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place, turned half a turn (0x800) about y, at size 0x1000 (0x2000
for kind D_8017DA80), and for that kind grey 0x80 (flag 0x8); the colour D_8017DA84 starts at
0x1000. Step 2: an entry counts down its delay unk_4.unk_8; then it steps its move and grows by
0x100 a frame; once its frames run out its model goes, for kind D_8017DA80 only after fading by 8
a frame. Each frame of step 2 raises the colour by 0x80 up to 0x4000 and sets it
(func_80088870). When nothing is left the record ends, takes one from D_800D3034 and, for kind
0, starts func_8017D018 at the last entry's place
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CC58( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz =
                    D_8017DA80 ? 0x2000 : 0x1000;
                model->unk_4.unk_4.vy += 0x800;
                if ( D_8017DA80 ) {
                    model->unk_1 |= 0x8;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                }
            }
        }
        D_8017DA84.vx = D_8017DA84.vy = D_8017DA84.vz = 0x1000;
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
                    model->unk_4.unk_1C.vx += 0x100;
                    model->unk_4.unk_1C.vy += 0x100;
                    model->unk_4.unk_1C.vz += 0x100;
                    if ( move->unk_4 != 0 ) {
                        live++;
                        continue;
                    }
                    if ( D_8017DA80 ) {
                        model->unk_1 |= 0x8;
                        model->unk_6C[0] -= 8;
                        model->unk_6C[1] -= 8;
                        model->unk_6C[2] -= 8;
                        if ( model->unk_6C[0] != 0 ) {
                            live++;
                            continue;
                        }
                    }
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( D_8017DA84.vx < 0x4000 ) {
            D_8017DA84.vx += 0x80;
            D_8017DA84.vy += 0x80;
            D_8017DA84.vz += 0x80;
        }
        func_80088870( ctx, D_8017DA84.vx, D_8017DA84.vy, D_8017DA84.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            if ( !D_8017DA80 ) {
                // BUG: move is the last entry that reached its move; it is unset when none did
                func_8017D018( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz, 4 );
            }
        }
        break;
    }
}

/*
================
func_8017D018

Starts effect 0x5E4 D_8017DA80 + 1 times, five frames apart: 10 entries of kind 0x50 at (x, y, z)
================
*/
void func_8017D018( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
        entries[i].unk_4.unk_4 = delay;
    }
    for ( i = 0; i < D_8017DA80 + 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5E4, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017D100

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017D100( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                if ( entry->unk_4.unk_4 >= 0 ) {
                    model->unk_1 |= 0x4;
                    model->unk_2 = entry->unk_4.unk_4;
                }
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x6000;
                model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                    rand() & 0xFFF;
                func_800A385C( entry, pos, i, 1 );
                entry->unk_4.unk_0 = 20;
                entry->unk_4.unk_4 = 20;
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
                model->unk_4.unk_1C.vx -= ( scale << 12 ) / frames;
                model->unk_4.unk_1C.vy -= ( scale << 12 ) / frames;
                model->unk_4.unk_1C.vz -= ( scale << 12 ) / frames;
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
func_8017D518

Starts effect 0x61A on unit: four entries of kinds 0x4A..0x4D at its place plus its offset, on
the ground, turning one way and the other; the effect's timer 8
================
*/
s32 func_8017D518( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( unit ) );
        entries[i].unk_4.unk_4 = 4 - i;
        entries[i].unk_4.unk_C.vy = 0;
        if ( i & 1 ) {
            entries[i].unk_4.unk_8 = 0x10;
        } else {
            entries[i].unk_4.unk_8 = -0x10;
        }
        entries[i].unk_4.unk_0 = 0;
    }
    id = func_800A1C6C( ctx, 0x61A, 4, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D630

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale 0, green 8, and gives the entry the record's
unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8 and grows (0x2AA wide,
0x200 high); its count moves by unk_6. In step 2 its lit colours move by unk_6 too, and a
count reaching 0x80 holds them at 0x80; in step 3 the model shrinks in height by 0x400 and
sinks by unk_4.unk_4 * 0xC00, and a count reaching 0 drops it. When nothing is left step 2
moves on to step 3 with unk_6 negated, and step 3 ends the record and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D630( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_1 |= 0x8;
                model->unk_6C[0] = 0;
                model->unk_6C[1] = 8;
                model->unk_6C[2] = 0;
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
                model->unk_4.unk_1C.vx += 0x2AA;
                model->unk_4.unk_1C.vy += 0x200;
                model->unk_4.unk_1C.vz += 0x2AA;
                move->unk_0 += rec->unk_6;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_6C[0] ) {
                        model->unk_6C[0] += rec->unk_6;
                    }
                    if ( model->unk_6C[1] ) {
                        model->unk_6C[1] += rec->unk_6;
                    }
                    if ( model->unk_6C[2] ) {
                        model->unk_6C[2] += rec->unk_6;
                    }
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
                    model->unk_4.unk_1C.vy -= 0x400;
                    move->unk_2C.vy -= move->unk_4 * 0xC00;
                    func_8006CF9C( move, &model->unk_4 );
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
