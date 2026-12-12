// 20.c -- BIN\CDGD.BIN entry 12, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd12/20.h"

#include <rand.h>

/*
================
func_8017C020

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB,
flat (0x800, 0, 0x800) for the first kind and at scale 0 for the second (D_8017D70C), and plays
its first animation of D_8017D6BC, step 1 raises it to height 0x800 (the second kind grows in
all three), step 7 waits for the camera eye, step 2 runs the effect cue of the kind, steps 2-4
play the animations of the table one after the other, step 5 fades to white once no effect is
left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D6DC row on its cue frames
================
*/
s32 func_8017C020( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D70C = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = -0x4B;
        obj->unk_0.unk_C.vz = -0xFA;
        func_8006DCA0( ctx, 0xB, D_8017D6BC[D_8017D70C][0], 4 );
        if ( !D_8017D70C ) {
            setVector( &obj->unk_0.unk_1C, 0x800, 0, 0x800 );
            func_8017C47C( ctx, obj );
        } else {
            setVector( &obj->unk_0.unk_1C, 0, 0, 0 );
            func_8017C57C( ctx, obj );
        }
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        if ( !D_8017D70C ) {
            setVector( &obj->unk_0.unk_1C, obj->unk_0.unk_1C.vx, obj->unk_0.unk_1C.vy + 0x80,
                       obj->unk_0.unk_1C.vz );
        } else {
            setVector( &obj->unk_0.unk_1C, obj->unk_0.unk_1C.vx + 0x80,
                       obj->unk_0.unk_1C.vy + 0x80, obj->unk_0.unk_1C.vz + 0x80 );
        }
        if ( obj->unk_0.unk_1C.vy >= 0x800 ) {
            unit->unk_18D = 7;
        }
        break;
    case 7:
        if ( ctx->unk_7024.unk_24[0].unk_4 == 0 ) {
            unit->unk_18D = 2;
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D70C ) {
            if ( obj->unk_A38.unk_14 == 80 ) {
                func_8006DCEC( ctx, 0xB, 0 );
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                func_8017CE30( ctx, unit, &group->unk_1C[group->unk_C[0]] );
                func_8017C604( ctx, obj );
            }
        } else if ( obj->unk_A38.unk_14 == 45 ) {
            group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
            func_8017C668( ctx, unit, &group->unk_1C[group->unk_C[0]], &obj->unk_0.unk_C );
            func_8017C514( ctx, obj );
        }
    case 3:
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
func_8017C47C

Sets up the camera moves
================
*/
void func_8017C47C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xD000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xE000;
    ctx->unk_7024.unk_24[0].unk_0 = 24;
    ctx->unk_7024.unk_24[0].unk_4 = 24;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

void func_8017C504(void) {
}

void func_8017C50C(void) {
}

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x42400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x34200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x3D000;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9B00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x5600;
    ctx->unk_7024.unk_24[1].unk_0 = 64;
    ctx->unk_7024.unk_24[1].unk_4 = 64;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C57C

Sets up the camera moves
================
*/
void func_8017C57C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xD000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xE000;
    ctx->unk_7024.unk_24[0].unk_0 = 24;
    ctx->unk_7024.unk_24[0].unk_4 = 24;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C604

Sets up the camera moves
================
*/
void func_8017C604( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x19C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x10200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x3A000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x6B00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0x1A00;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C668

Starts effect 0x5F6: one entry of kind 0x24 from pos moved by (0x1400, -0x3200, -0xC800) to
target's place plus its offset at that height, x cleared; the effect's timer 0x73
================
*/
s32 func_8017C668( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0x24;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx + 0x1400;
        entries[i].unk_4.unk_C.vy = pos->vy - 0x3200;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xC800;
        entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
        entries[i].unk_4.unk_1C.vx = 0;
        entries[i].unk_4.unk_1C.vy = entries[i].unk_4.unk_C.vy;
    }
    id = func_800A1C6C( ctx, 0x5F6, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x73;
    }
    return 0;
}

/*
================
func_8017C79C

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
1) at its place, for 40 frames. Step 2 waits out the record's unk_6. Step 3: unk_6 counts up;
each object steps its move and bobs above it by rsin( unk_6 * 51 ) / 10 (in 1/256 units) until
its frames run out, then goes and starts func_8017CA14 at its place (height 0). When nothing is
left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C79C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_0 = 40;
                move->unk_4 = 40;
            }
        }
        break;
    case 2:
        if ( rec->unk_6 != 0 ) {
            rec->unk_6--;
        } else {
            rec->unk_0++;
        }
        break;
    case 3:
        live = 0;
        rec->unk_6++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                move->unk_2C.vy = move->unk_C.vy - ( rsin( rec->unk_6 * 51 ) << 8 ) / 10;
                func_8006CF9C( move, &obj->unk_4 );
                if ( move->unk_4 != 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
                    func_8017CA14( ctx, move->unk_2C.vx, 0, move->unk_2C.vz );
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
func_8017CA14

Starts effect 0x5F7: 1 entry
================
*/
s32 func_8017CA14( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    id = func_800A1C6C( ctx, 0x5F7, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017CA9C

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models, each after its delay unk_4.unk_0, lowering all but the first, and fades
their colours by the record's step unk_6: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CA9C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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

/*
================
func_8017CE30

Starts effect 0x5F8 on target: one entry of kind 0x54 at its place plus its offset, x cleared;
the effect's timer 30
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CE30( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x54;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vy = i * -200;
        entries[i].unk_4.unk_C.vx = 0;
    }
    id = func_800A1C6C( ctx, 0x5F8, 1, entries );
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
func_8017CF40

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x4, colour slot 8) at its place with no width or depth, at an
angle i * 0x1000 / n and the first entry's unk_4.unk_1C.vz. Then every frame each entry turns by
0x40 and counts up its unk_4.unk_4, starting func_8017D270 at its place every fourth frame; step
2 widens each model by 0x100 a frame while its vz grows by 4 up to the first entry's
unk_4.unk_8, step 3 waits out the record's unk_6, step 4 narrows them again and drops them once
vz is down to 0. When no entry is left in a step, the next one starts; after step 4 the record
ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CF40( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_2 = 8;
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
                if ( !( move->unk_4 & 3 ) ) {
                    func_8017D270( ctx, &move->unk_2C, move->unk_1C.vz );
                }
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
func_8017D270

Starts effect 0x5F9: 8 entries of kind 0x24 at pos, at a random height, turn and delay
================
*/
s32 func_8017D270( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 n )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 turn;
    s32 delay;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 0x24;
            entries[i].unk_1 = 2;
            turn = rand() & 0xFFF;
            delay = n / 4 + rand() % n;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vz = pos->vz;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0x3F ) + 0x14 ) << 8;
            entries[i].unk_4.unk_0 = turn;
            entries[i].unk_4.unk_8 = delay;
            entries[i].unk_4.unk_4 = ( rand() & 0x1F ) + 0x20;
        }
        func_800A1C6C( ctx, 0x5F9, 8, entries );
    }
    return 0;
}

/*
================
func_8017D3BC

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
1) on a circle around its start unk_4.unk_C in x and z: angle unk_4.unk_0, radius unk_4.unk_8
(in 1/256 units). Step 2: the record's unk_6 counts up; each object keeps its place on the
circle while it rises by 0x300 a frame and its scale (unk_50.unk_20 x and y) shrinks by 0x80;
the angle moves by unk_4.unk_4 and the radius narrows by 2 down to 0. An object goes once its
scale y is 0 or it has risen above 0. When nothing is left the record ends and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D3BC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_2C.vx = move->unk_C.vx
                                  + ( ( rcos( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                move->unk_2C.vz = move->unk_C.vz
                                  + ( ( rsin( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                move->unk_2C.vy = move->unk_C.vy;
                func_8006CF9C( move, &obj->unk_4 );
            }
        }
        break;
    case 2:
        live = 0;
        rec->unk_6++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                move->unk_2C.vx = move->unk_C.vx
                                  + ( ( rcos( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                move->unk_2C.vz = move->unk_C.vz
                                  + ( ( rsin( move->unk_0 ) * move->unk_8 / 4096 ) << 8 );
                move->unk_2C.vy += 0x300;
                func_8006CF9C( move, &obj->unk_4 );
                obj->unk_50.unk_20.vx -= 0x80;
                obj->unk_50.unk_20.vy -= 0x80;
                if ( obj->unk_50.unk_20.vy != 0 && move->unk_2C.vy < 0 ) {
                    live++;
                    move->unk_0 += move->unk_4;
                    if ( move->unk_8 != 0 ) {
                        move->unk_8 -= 2;
                        if ( move->unk_8 < 0 ) {
                            move->unk_8 = 0;
                        }
                    }
                } else {
                    entry->unk_0 &= ~0x1;
                    obj->unk_0 = 0;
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
