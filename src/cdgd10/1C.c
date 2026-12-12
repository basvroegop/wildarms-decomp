// 1C.c -- BIN\CDGD.BIN entry 10, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd10/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017DA38, step 1 grows it to 0xC00, fades the colour
back and moves the view, step 2 starts the effect of the kind (D_8017DAA8) once (D_8017DAAC) on
the first unit of the side, steps 2-4 play the animations of the table one after the other,
step 5 fades to white once no effect is left, step 6 waits for the fade and returns 1. Each
frame plays the sound of the loaded animation's D_8017DA58 row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    VECTOR            pos;
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48  *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017DAA8 = unit->unk_128->unk_1 >= 21;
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
        func_8006DCA0( ctx, 0xB, D_8017DA38[D_8017DAA8][0], 4 );
        func_8017C4A4( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0xC00 ) {
            unit->unk_18D++;
            func_8006DCEC( ctx, 0xB, 0 );
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
            setVector( &pos, 0, -0xFA, -0xFA0 );
            func_8007A148( ctx, &ctx->unk_6EE4.unk_14.unk_2C, &pos, 0x10 );
            D_8017DAAC = 0;
        }
        break;
    case 2:
        if ( !D_8017DAA8 ) {
            if ( obj->unk_A38.unk_14 == 23 && !D_8017DAAC ) {
                D_8017DAAC = 1;
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                target = &group->unk_1C[group->unk_C[0]];
                func_8017D044( ctx, unit, target, &obj->unk_0.unk_C );
                func_8017C598( ctx, obj );
            }
        } else if ( obj->unk_A38.unk_14 == 20 && !D_8017DAAC ) {
            D_8017DAAC = 1;
            group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
            target = &group->unk_1C[group->unk_C[0]];
            func_8017D044( ctx, unit, target, &obj->unk_0.unk_C );
            func_8017D554( ctx, unit, target );
            func_8017C604( ctx, obj );
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017DA38[D_8017DAA8][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017DA58[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DA58[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DA58[k][i] ) {
                    func_800641E0( D_8017DA58[k][0] );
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

Moves the camera eye over 32 frames, and puts the camera target at the model
================
*/
void func_8017C4A4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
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
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C528

Sets up the camera moves
================
*/
void func_8017C528( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( unit->unk_10 - 0x64 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C598

Sets up the camera moves
================
*/
void func_8017C598( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x28400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x36000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x2000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x600;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x3A400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x11200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x28000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xAC00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x600;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C66C

Starts effect 0x5FC on target: 8 entries of kind 0x4F at pos (moved 0x14 right, raised by
0x104, 0xA0 back), each with a random spread and a start 4 frames after the one before
================
*/
s32 func_8017C66C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffectEntry_80087A74 *entry;
    s32 i;
    s32 delay;
    s32 dx;
    s32 dz;
    s32 id;

    for ( i = 0, delay = 0; i < 8; i++, delay += 4 ) {
        entry = &entries[i];
        entry->unk_0 = 2;
        entry->unk_1 = 0x4F;
        entry->unk_4.unk_C.vx = pos->vx + 0x1400;
        entry->unk_4.unk_C.vy = pos->vy - 0x10400;
        entry->unk_4.unk_C.vz = pos->vz - 0xA000;
        dx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
        dz = ( rand() & 0x1FF ) << 8;
        entry->unk_4.unk_8 = delay;
        entry->unk_4.unk_1C.vx = dx;
        entry->unk_4.unk_1C.vy = 0;
        entry->unk_4.unk_1C.vz = dz;
    }
    id = func_800A1C6C( ctx, 0x5FC, 8, entries );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
    return 0;
}

/*
================
func_8017C79C

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x4, unk_2 = 2) facing along its move (func_8006C6A0, pitched by func_8006C7B8),
flat (unk_1C.vy 0), over 8 frames. Step 2 counts each entry's delay down first; then the model
steps its move but stays at the place before the step and stretches to the length of the step
(from its start's height, func_8006CFF4). At the end of the move it starts func_8017CB98 at the
move's end, 2 frames later, and marks its frames -1; from then on it narrows by 0x100 a frame and
goes at 0. When nothing is left the record ends and takes one from D_800D3034
================
*/
void func_8017C79C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     dy;
    s32                     dxz;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x4;
                model->unk_2 = 2;
                func_8006CF9C( move, &model->unk_4 );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->unk_4.unk_4.vy = func_8006C6A0( entry->unk_4.unk_C.vz,
                                                       entry->unk_4.unk_C.vx,
                                                       entry->unk_4.unk_1C.vz,
                                                       entry->unk_4.unk_1C.vx );
                model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                       entry->unk_4.unk_C.vz,
                                                       entry->unk_4.unk_1C.vy,
                                                       entry->unk_4.unk_1C.vz );
                model->unk_4.unk_1C.vy = 0;
                entry->unk_4.unk_0 = 8;
                entry->unk_4.unk_4 = 8;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( entry->unk_0 & 0x1 ) {
                if ( move->unk_8 != 0 ) {
                    live++;
                    move->unk_8--;
                } else if ( func_800A1778( entry, &model, &obj ) ) {
                    if ( move->unk_4 > 0 ) {
                        prev = move->unk_2C;
                        func_8006C250( move );
                        next = move->unk_2C;
                        move->unk_2C = prev;
                        func_8006CF9C( move, &model->unk_4 );
                        prev = move->unk_1C;
                        move->unk_1C = next;
                        dy = move->unk_C.vy - move->unk_2C.vy;
                        dxz = func_8006CFF4( move );
                        model->unk_4.unk_1C.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                        move->unk_1C = prev;
                        live++;
                    } else if ( move->unk_4 == 0 ) {
                        func_8017CB98( ctx, move->unk_1C.vx, move->unk_1C.vy, move->unk_1C.vz, 2 );
                        live++;
                        move->unk_4 = -1;
                    } else {
                        model->unk_4.unk_1C.vx -= 0x100;
                        if ( model->unk_4.unk_1C.vx > 0 ) {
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
func_8017CB98

Starts effect 0x5FD: 10 entries
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB98( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    id = func_800A1C6C( ctx, 0x5FD, 10, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0;
    }
}

/*
================
func_8017CC2C

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017CC2C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017D044

Starts effect 0x5FE 4 times from unit to target: 16 entries of kind 0x4F at pos moved by (0,
-0xFA00, -0x12C00), their unk_0 the round and their unk_8 a quarter of their index, plus one
================
*/
s32 func_8017D044( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x4F;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy - 0xFA00;
            entries[i].unk_4.unk_C.vz = pos->vz - 0x12C00;
            entries[i].unk_4.unk_0 = j;
            entries[i].unk_4.unk_8 = i / 4 + 1;
        }
        id = func_800A1C6C( ctx, 0x5FE, 16, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017D16C

Effect handler. Step 1: each entry with a model turns it on (func_80078A7C, flags 0x1, 0x4 and
0x8, unk_2 = 2, colour 0x80 grey) at its move's place, turned about z by its share of a circle
plus a quarter share per frame of its move, flat (unk_1C.vx 0); the colour (D_8017DAB0)
starts at 0x1000. Step 2 counts each entry's delay down first, then opens the model out
(unk_1C 0x6000 by a random height). Every frame the model shows a random frame (unk_2 0..7),
turns 16 more, grows by 0x100 and narrows by 0x100 while wide, and fades by 2; it goes when
black. The colour rises by 0x80 a frame to 0x4000 (func_80088870). When nothing is left the
record ends and takes one from D_800D3034
================
*/
void func_8017D16C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // B2/B3: declared, unused; func_8017C79C uses prev and next at sp+0x18/0x28, the same slots
    // among its locals, and EU (cdk) keeps the same 0x20 (make eucheck: source)
    VECTOR                  prev;   // R36: declared, unused (see above)
    VECTOR                  next;   // R36: declared, unused (see above)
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
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0xC;
                model->unk_2 = 2;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_4.vz = 0x1000 / rec->unk_4 * i
                                        + 0x1000 / rec->unk_4 / 4 * move->unk_0;
                model->unk_4.unk_4.vx = 0;
                model->unk_4.unk_1C.vx = 0;
            }
        }
        D_8017DAB0[0] = D_8017DAB0[1] = D_8017DAB0[2] = 0x1000;
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( move->unk_8 != 0 ) {
                    live++;
                    if ( --move->unk_8 != 0 ) {
                        continue;
                    }
                    model->unk_4.unk_1C.vx = 0x6000;
                    model->unk_4.unk_1C.vy = rand() & 0xFFF;
                }
                model->unk_1 |= 0xC;
                model->unk_2 = rand() & 0x7;
                model->unk_4.unk_4.vz += 16;
                model->unk_4.unk_1C.vy += 0x100;
                if ( model->unk_4.unk_1C.vx > 0 ) {
                    model->unk_4.unk_1C.vx -= 0x100;
                }
                model->unk_6C[0] -= 2;
                model->unk_6C[1] -= 2;
                model->unk_6C[2] -= 2;
                if ( model->unk_6C[0] ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( D_8017DAB0[0] < 0x4000 ) {
            D_8017DAB0[0] += 0x80;
            D_8017DAB0[1] += 0x80;
            D_8017DAB0[2] += 0x80;
        }
        func_80088870( ctx, D_8017DAB0[0], D_8017DAB0[1], D_8017DAB0[2], 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017D554

Starts effect 0x620 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017D554( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x620, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

/*
================
func_8017D64C

Effect handler: while its timer runs, on every other frame starts func_8017D798 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then the record ends and takes one from D_800D3034
================
*/
void func_8017D64C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            func_8017D798( ctx, &move->unk_2C );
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
func_8017D798

Starts effect 0x621: one entry of kind 0x64
================
*/
void func_8017D798( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 2;
    entry.unk_1 = 0x64;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = 0;
    entry.unk_4.unk_C.vz = pos->vz;
    func_800A1C6C( ctx, 0x621, 1, &entry );
}

/*
================
func_8017D7E4

Effect handler. Step 1: shows each entry's model, placed, flat (z scale 0), tilted -0x400,
coloured from D_8017DA88 at random. Step 2: places each model, shrinking by 0x200 a frame in x
and y and growing by 0x800 in z until it is gone, then drops it; the record ends when no entry
is left, and takes one from D_800D3034
================
*/
void func_8017D7E4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     k;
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
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vz = 0;
                model->unk_4.unk_4.vx = -0x400;
                model->unk_1 |= 0x8;
                k = rand() & 7;
                model->unk_6C[0] = D_8017DA88[k].r;
                model->unk_6C[1] = D_8017DA88[k].g;
                model->unk_6C[2] = D_8017DA88[k].b;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx -= 0x200;
                model->unk_4.unk_1C.vy -= 0x200;
                model->unk_4.unk_1C.vz += 0x800;
                if ( model->unk_4.unk_1C.vx > 0 ) {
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
