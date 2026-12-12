// 20.c -- BIN\CDGD.BIN entry 13, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd13/20.h"

#include <rand.h>

/*
================
func_8017C020

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017DE28, step 1 grows it to 0x1000, step 3 moves it
back until frame 41 and on frame 65 starts the effect of the kind (D_8017DE80), step 4 waits for
the effects, step 5 turns it and shrinks it away, and each animation of the table that ends
starts the next one (placing the model for it: 0 the far place, others the near one) once no
effect is left; step 6 fades to white, step 7 waits for the fade and returns 1. Each frame plays
the sound of the loaded animation's D_8017DE50 row on its cue frames
================
*/
s32 func_8017C020( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48  *target;
    s32               done;
    s32               k;
    s32               i;

    D_8017DE80 = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = -0x8C;
        obj->unk_0.unk_C.vz = -0x172;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017DE28[D_8017DE80][0], 4 );
        func_8017C538( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->unk_18D == 3 ) {
            if ( obj->unk_A38.unk_14 < 41 ) {
                obj->unk_0.unk_C.vz += 3;
            } else if ( obj->unk_A38.unk_14 == 65 ) {
                func_8006DCEC( ctx, 0xB, 1 );
                if ( !D_8017DE80 ) {
                    // BUG: target is never set; retail passes whatever $s3 holds
                    func_8017CD24( ctx, unit, target );
                    func_8017C68C( ctx, obj );
                } else {
                    group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                    func_8017D880( ctx, &group->unk_1C[group->unk_C[0]], &obj->unk_0.unk_C );
                    func_8017C628( ctx, obj );
                }
                unit->unk_18D++;
                break;
            }
        }
    case 4:
        if ( unit->unk_18D == 4 ) {
            if ( D_800D3034 > 0 ) {
                break;
            }
            D_800D3034 = 0;
            func_8006DCEC( ctx, 0xB, 0 );
            func_8017C6F0( ctx, obj );
            unit->unk_18D++;
        }
    case 5:
        if ( unit->unk_18D == 5 ) {
            obj->unk_0.unk_4.vx -= 0x100;
            obj->unk_0.unk_C.vz -= 0x14;
            obj->unk_0.unk_C.vy -= 0x14;
            if ( obj->unk_0.unk_1C.vx >= 0x80 ) {
                obj->unk_0.unk_1C.vx -= 0x80;
                obj->unk_0.unk_1C.vy -= 0x80;
                obj->unk_0.unk_1C.vz -= 0x80;
            }
        }
        if ( ( obj->unk_A38.unk_C & 0x1 ) && D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            if ( D_8017DE28[D_8017DE80][unit->unk_18D - 1] >= 0 ) {
                func_8006DCA0( ctx, 0xB, D_8017DE28[D_8017DE80][unit->unk_18D - 1], 4 );
                if ( D_8017DE28[D_8017DE80][unit->unk_18D - 1] == 0 ) {
                    setVector( &obj->unk_0.unk_C, 0, 0, -0x172 );
                } else {
                    setVector( &obj->unk_0.unk_C, 0, -0x8C, -0xFA );
                }
                unit->unk_18D++;
            } else {
                unit->unk_18D = 6;
            }
        }
        break;
    case 6:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_8002DC34( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->unk_18D++;
            func_800637F4();
        }
        break;
    case 7:
        if ( !func_8002DCCC() ) {
            func_800889E8( ctx, 0, 6 );
            func_80079FE4( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->unk_A38.unk_18;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017DE50[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DE50[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DE50[k][i] ) {
                    func_800641E0( D_8017DE50[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C538

Moves the camera eye over 32 frames, and puts the camera target at the unit
================
*/
void func_8017C538( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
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
func_8017C5BC

Sets up the camera moves
================
*/
void func_8017C5BC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = unit->unk_C << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = unit->unk_10 << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = unit->unk_14 << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C628

Sets up the camera moves
================
*/
void func_8017C628( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4B000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x56000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C68C

Sets up the camera moves
================
*/
void func_8017C68C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4B000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x56000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C6F0

Sets up the camera moves
================
*/
void func_8017C6F0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x56C00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0xA000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C72C

Starts effect 0x5EE: two entries from pos to unit's place plus its offset (x cleared, z moved
by 0x3E800), the first of kind 0x7A, the second of kind 0x65
================
*/
s32 func_8017C72C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = 0x7A;
        } else {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x65;
        }
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_1C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( unit ) );
        entries[i].unk_4.unk_1C.vx = 0;
        entries[i].unk_4.unk_1C.vz += 0x3E800;
    }
    func_800A1C6C( ctx, 0x5EE, 2, entries );
    return 0;
}

/*
================
func_8017C844

Command callback
================
*/
void func_8017C844( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_800A2194( ctx, target, 0x11, 2, 7, 0x85, 0x85 );
    func_800A2470( ctx, target, 6, 2, 0xA );
}

/*
================
func_8017C8B4

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x4, unk_2 = 6) facing along its move (func_8006C6A0; pitched by func_8006C7B8 less
a quarter) at scale 0x6000, 0x6000, 0, over 4 frames; an entry without one shows its object
(kind unk_1, 1) over 16. Step 2 counts the record's timer unk_6 up; each model steps its move but
stays at the place before the step and stretches to half the length of the step (from its
start's height, func_8006CFF4); once its frames are out it shrinks by 0x400 a frame and goes at
0. Each object steps and shows func_800A1BB0's kind 0, 0x7A at its place every fourth frame until
its frames run out. When nothing is left the record ends, takes one from D_800D3034 and is freed
================
*/
void func_8017C8B4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            if ( entry->unk_0 & 0x1 ) {
                if ( func_800A1778( entry, &model, &obj ) ) {
                    func_80078A7C( entry->unk_2, entry->unk_1 );
                    model->unk_1 |= 0x1;
                    model->unk_1 |= 0x4;
                    model->unk_2 = 6;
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
                                                           entry->unk_4.unk_1C.vz ) - 0x400;
                    model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = 0x6000;
                    model->unk_4.unk_1C.vz = 0;
                    entry->unk_4.unk_0 = 4;
                    entry->unk_4.unk_4 = 4;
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
        rec->unk_6++;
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
                    move->unk_1C = prev;
                    model->unk_4.unk_1C.vz = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 200;
                    if ( move->unk_4 == 0 ) {
                        model->unk_4.unk_1C.vx -= 0x400;
                        model->unk_4.unk_1C.vy -= 0x400;
                    }
                    if ( model->unk_4.unk_1C.vx <= 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    if ( ( move->unk_4 & 3 ) == 1 ) {
                        func_800A1BB0( ctx, 0, 0x7A, move->unk_2C, 0x7D00 );
                    }
                    if ( move->unk_4 > 0 ) {
                        live++;
                    }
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

/*
================
func_8017CD24

Starts effect 0x5EF twice from unit to target: 10 entries of kind 2 at random places ahead, each
moving 0x60000 in z over 0x20..0x2F frames
================
*/
s32 func_8017CD24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 10; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 2;
            entries[i].unk_4.unk_C.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].unk_4.unk_C.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz + 0x60000;
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = ( rand() & 0xF ) + 0x20;
            entries[i].unk_4.unk_8 = j * 16 + i;
        }
        id = func_800A1C6C( ctx, 0x5EF, 10, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017CE84

Starts effect 0x65 1 time(s), four frames apart: 8 entries of kind 0x6A at pos
================
*/
s32 func_8017CE84( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x6A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x65, 8, entries );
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
func_8017CF70

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x8) at its place, turned at random (the same angle about all
three axes), grey 4; the colour D_8017DE84 starts at 0x1000. Step 2: each entry counts down its
delay unk_4.unk_8, then steps its move, turns by 0x80 a frame and brightens by 4 up to 0x80,
showing func_800A1BB0's kind 0, 0x50 at its place every fourth frame; once its frames run out
the model goes and the entry starts func_8017CE84 and func_8017D34C (delay 5) there. Each frame
of step 2 raises the colour by 0x80 up to 0x4000 and sets it (func_80088870); when nothing is
left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CF70( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                    rand() & 0xFFF;
                model->unk_1 |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 4;
            }
        }
        D_8017DE84.vx = D_8017DE84.vy = D_8017DE84.vz = 0x1000;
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
                    model->unk_4.unk_4.vx += 0x80;
                    model->unk_4.unk_4.vy += 0x80;
                    model->unk_4.unk_4.vz += 0x80;
                    if ( entry->unk_4.unk_4 != 0 ) {
                        if ( !( entry->unk_4.unk_4 & 3 ) ) {
                            func_800A1BB0( ctx, 0, 0x50, entry->unk_4.unk_2C, 0x7D00 );
                        }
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
                        func_8017CE84( ctx, &entry->unk_4.unk_2C );
                        func_8017D34C( ctx, &entry->unk_4.unk_2C, 5 );
                    }
                }
            }
        }
        if ( D_8017DE84.vx < 0x4000 ) {
            D_8017DE84.vx += 0x80;
            D_8017DE84.vy += 0x80;
            D_8017DE84.vz += 0x80;
        }
        func_80088870( ctx, D_8017DE84.vx, D_8017DE84.vy, D_8017DE84.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017D34C

Starts effect 0x5F0 D_8017DE80 + 1 times, five frames apart: 10 entries of kind 0x50 at pos
================
*/
void func_8017D34C( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 delay )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = delay;
    }
    for ( i = 0; i < D_8017DE80 + 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5F0, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017D444

Effect handler: waits out the record's timer, then shows the model of each entry in use at
six times scale (in colour slot unk_4.unk_4 unless it is negative) and a random turn, spread
around the first entry's place (func_800A385C), as a 20-frame move to twice its end point.
After that it spins the models a little faster each frame and shrinks them to nothing over 20
frames; the record ends when no model is left, and takes one from D_800D3034 (as cdgd01's
func_8017CFA4)
================
*/
void func_8017D444( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017D880

Starts effect 0x623 four times on target, four frames apart: 16 entries of kind 0x53 at pos,
raised by 0x96 and moved 0x8C forward; the records' D_8012D3F0 word unk_C is 4
================
*/
s32 func_8017D880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x53;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = ( pos->vy - 0x96 ) << 8;
        entries[i].unk_4.unk_C.vz = ( pos->vz + 0x8C ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x623, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
            D_8012D3F0[id].unk_C = 4;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017D9A0

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames (as cdef06's
func_8017CF60). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and once D_800D3034 runs out it starts func_8017C72C from the first entry's start
================
*/
void func_8017D9A0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd13 func_8017D444 uses it at sp+0x20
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
            if ( --D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8017C72C( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4,
                               &rec->unk_8[0].unk_4.unk_2C );
            }
        }
    }
}
