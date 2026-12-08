// 1C.c -- BIN\CDGD.BIN entry 15, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd15/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D894, step 1 grows it to 0x1000 and fades the
colour back over 0x20 frames, steps 2-4 play the animations of the table one after the other
(effect cues on frame 1 of step 3 and frame 5 of step 4), step 5 fades to white once no effect
is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D8B4 row on its cue frames. The step-4 cue sits in the template's two arms by
kind (cdgd16, cdgd20 give the arms different cues); here both kinds have the same one, and GCC
merges the arms (the register allocation shows them)
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkUnit_80071C48  *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D904 = unit->unk_128->unk_1 >= 21;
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
        func_8006DCA0( ctx, 0xB, D_8017D894[D_8017D904][0], 4 );
        func_8017C39C( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->unk_18D == 3 && obj->unk_A38.unk_14 == 1 ) {
            // BUG: target is never set; retail passes whatever $a3 holds (func_8017D360 does not
            // read it)
            func_8017D360( ctx, unit, target, &obj->unk_0.unk_C );
        }
    case 4:
        if ( !D_8017D904 ) {
            if ( unit->unk_18D == 4 && obj->unk_A38.unk_14 == 5 ) {
                func_8017CEBC( ctx, &obj->unk_0.unk_C );
                func_8017C490( ctx, obj );
            }
        } else {
            if ( unit->unk_18D == 4 && obj->unk_A38.unk_14 == 5 ) {
                func_8017CEBC( ctx, &obj->unk_0.unk_C );
                func_8017C490( ctx, obj );
            }
        }
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D894[D_8017D904][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D8B4[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D8B4[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D8B4[k][i] ) {
                    func_800641E0( D_8017D8B4[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C39C

Sets up the camera moves
================
*/
void func_8017C39C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4B000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x96 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C424

Sets up the camera moves
================
*/
void func_8017C424( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x4AC00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x14200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x34000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x1000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9600;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x4600;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C490

Sets up the camera moves
================
*/
void func_8017C490( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x4AC00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x14200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x34000;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0x1000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9600;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x4600;
    ctx->unk_7024.unk_24[1].unk_0 = 64;
    ctx->unk_7024.unk_24[1].unk_4 = 64;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C4FC

Starts effect 0x609 from unit to target: one entry of kind 0 from pos moved by (0, -0xC800,
-0x5000) to target's place plus its offset, on the ground and in line with pos, over 8 frames
================
*/
s32 func_8017C4FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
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
            entries[i].unk_4.unk_C.vy = pos->vy - 0xC800;
            entries[i].unk_4.unk_C.vz = pos->vz - 0x5000;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_4 = 8;
            entries[i].unk_4.unk_0 = 8;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
        }
        id = func_800A1C6C( ctx, 0x609, 1, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017C65C

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x8, unk_6C[0..2] 0x80) facing along its move (func_8006C6A0; pitched by
func_8006C7B8 less a quarter), 0x20 wide and flat. Step 2: while its frames run, each model
steps its move but stays at the place before the step and stretches to a fifth of the length of
the step (from its start's height, func_8006CFF4); then it widens by 0x200 a frame while
unk_6C[2], then [1], then [0] count down by 0x10 a frame, and goes. Each model's height shrinks
by 0x200 a frame down to 0. When nothing is left the record ends and takes one from D_800D3034
================
*/
void func_8017C65C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_1 |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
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
                model->unk_4.unk_1C.vx = 0x20;
                model->unk_4.unk_1C.vz = 0;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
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
                    model->unk_4.unk_1C.vz = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 500;
                    move->unk_1C = prev;
                    live++;
                } else {
                    model->unk_4.unk_1C.vx += 0x200;
                    model->unk_1 |= 0x8;
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] -= 0x10;
                        live++;
                    } else if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] -= 0x10;
                        live++;
                    } else if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] -= 0x10;
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                }
                model->unk_4.unk_1C.vy -= 0x200;
                if ( model->unk_4.unk_1C.vy <= 0 ) {
                    model->unk_4.unk_1C.vy = 0;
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
func_8017CA80

Starts effect 0x60A: 1 entry
================
*/
s32 func_8017CA80( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 1;
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    id = func_800A1C6C( ctx, 0x60A, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

/*
================
func_8017CB10

Effect handler: shows the model of each entry in use at scale 0, coloured (0, unk_6, unk_6) from
the record's unk_6; then grows the models and turns them by 0x40 a frame, each after its delay
unk_4.unk_0, lowering all but the first, and fades their colours by the record's step unk_6: up
to 0x80 (step 2), then, with the step negated, down to 0 (step 3), when the record ends and
takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB10( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_6C[0] = 0;
                model->unk_6C[1] = model->unk_6C[2] = rec->unk_6;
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
                model->unk_4.unk_1C.vx += 0x100;
                model->unk_4.unk_1C.vy += 0x100;
                model->unk_4.unk_1C.vz += 0x100;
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
                        if ( model->unk_6C[1] >= 0x80 ) {
                            model->unk_6C[0] = 0;
                            model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->unk_0 == 3 ) {
                        if ( model->unk_6C[1] == 0 ) {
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

/*
================
func_8017CEBC

Starts effect 0x60B: 1 entry
================
*/
s32 func_8017CEBC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_4 = 16;
    }
    id = func_800A1C6C( ctx, 0x60B, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 60;
    }
    return 0;
}

/*
================
func_8017CF58

Effect handler: while its timer runs, on every other frame starts func_8017D0C0 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then, with D_8017D904 set, it starts func_8017CA80 at that start, and the record
ends and takes one from D_800D3034
================
*/
void func_8017CF58( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            func_8017D0C0( ctx, &move->unk_2C );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        if ( D_8017D904 ) {
            func_8017CA80( ctx, &move->unk_C );
        }
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_8017D0C0

Starts effect 0x60C: one entry of kind 0x5D
================
*/
void func_8017D0C0( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = -0x25800;
    entry.unk_4.unk_C.vz = pos->vz;
    func_800A1C6C( ctx, 0x60C, 1, &entry );
}

/*
================
func_8017D114

Effect handler. Step 1: shows each entry's model, placed, at height scale 0x2000, coloured
from D_8017D8E4 at random. Step 2: places each model, turned to a random y angle, shrinking
by 0x400 a frame in x and z until it is gone, then drops it; the record ends when no entry
is left, and takes one from D_800D3034
================
*/
void func_8017D114( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vy = 0x2000;
                model->unk_1 |= 0x8;
                k = rand() & 7;
                model->unk_6C[0] = D_8017D8E4[k].r;
                model->unk_6C[1] = D_8017D8E4[k].g;
                model->unk_6C[2] = D_8017D8E4[k].b;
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
                model->unk_4.unk_4.vy = rand() & 0xFFF;
                model->unk_4.unk_1C.vx -= 0x400;
                model->unk_4.unk_1C.vz -= 0x400;
                if ( model->unk_4.unk_1C.vz > 0 ) {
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

/*
================
func_8017D360

Starts effect 0x60D four times, four frames apart: 16 entries of kind 0x4E at pos, raised by
0x8C and moved 0xC8 back (in 1/256 units); the records' D_8012D3F0 word unk_C is 4
================
*/
s32 func_8017D360( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = 0x4E;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0x8C00;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xC800;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x60D, 16, entries );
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
func_8017D46C

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames (as cdef06's
func_8017CF60). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and takes one from D_800D3034 (cdgd13's func_8017D9A0 without its closing effect)
================
*/
void func_8017D46C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            D_800D3034--;
        }
    }
}
