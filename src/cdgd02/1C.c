// 1C.c -- BIN\CDGD.BIN entry 2, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd02/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 at the place of the kind (D_8017DAF4) and plays its first animation of D_8017DA94,
step 1 grows it to 0x1000 while it rises, step 2 runs the cues of the kind (the second kind
rises, drops and bobs on a sine while it starts its effects), steps 2-4 play the animations of
the table one after the other, step 5 fades to white once no effect is left, step 6 waits for
the fade and returns 1. Each frame plays the sound of the loaded animation's D_8017DAB4 row on
its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    VECTOR            pos;
    UnkGroup_80071C48 *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017DAF4 = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017DA94[D_8017DAF4][0], 4 );
        if ( !D_8017DAF4 ) {
            func_8017C610( ctx, obj, D_8017DAF4 );
            setVector( &obj->unk_0.unk_C, 0, -0x64, -0xFA );
        } else {
            func_8017C660( ctx, obj, D_8017DAF4 );
            setVector( &obj->unk_0.unk_C, 0, -0x64, -0x177 );
        }
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_C.vy -= 10;
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            if ( !D_8017DAF4 ) {
                func_8017C6A4( ctx, obj );
            } else {
                func_8017C730( ctx, obj );
            }
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017DAF4 ) {
            if ( obj->unk_A38.unk_14 == 18 ) {
                func_8017C7B8( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 21 || obj->unk_A38.unk_14 == 33 ||
                        obj->unk_A38.unk_14 == 45 ) {
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                func_8017C880( ctx, unit, &group->unk_1C[group->unk_C[0]], &obj->unk_0.unk_C );
            }
        } else {
            if ( obj->unk_A38.unk_14 < 26 ) {
                obj->unk_0.unk_C.vy -= 0x30;
            } else if ( obj->unk_A38.unk_14 < 35 ) {
                obj->unk_0.unk_C.vy += 0x60;
            } else if ( obj->unk_A38.unk_14 >= 35 && obj->unk_A38.unk_14 < 43 ) {
                if ( obj->unk_A38.unk_14 == 35 ) {
                    D_8017DAE8 = obj->unk_0.unk_C.vy;
                }
                obj->unk_0.unk_C.vz += 100;
                obj->unk_0.unk_C.vy = D_8017DAE8 +
                                      rsin( ( obj->unk_A38.unk_14 - 35 ) * 192 ) * 300 / 4096;
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                func_8017C880( ctx, unit, &group->unk_1C[group->unk_C[0]], &obj->unk_0.unk_C );
            } else if ( obj->unk_A38.unk_14 == 43 ) {
                func_8017C854( ctx, obj );
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                pos = func_80071A8C( &group->unk_1C[group->unk_C[0]] )->unk_2C;
                func_8017D5D4( ctx, &pos );
            } else {
                obj->unk_0.unk_C.vy -= 6;
            }
            if ( obj->unk_A38.unk_14 == 39 ) {
                func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            }
            func_8017C820( ctx, obj );
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017DA94[D_8017DAF4][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017DAB4[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DAB4[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DAB4[k][i] ) {
                    func_800641E0( D_8017DAB4[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj, s32 arg2 )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x3B000;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x12C00;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x4A000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0xA000;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0xA800;
    ctx->unk_7024.unk_24[1].unk_2C.vz = -0xFA00;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C660

Sets up the camera moves
================
*/
void func_8017C660( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj, s32 arg2 )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x3C000;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x3400;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x4A000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x15800;
    ctx->unk_7024.unk_24[1].unk_2C.vz = -0x6A00;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C6A4

Sets up the camera moves
================
*/
void func_8017C6A4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x13400;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x8400;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x12700;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x22C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x12700;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x30 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = ( obj->unk_0.unk_C.vz + 0xAA ) << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C730

Sets up the camera moves
================
*/
void func_8017C730( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x3F000;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x2C00;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x19000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xC800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x64000;
    ctx->unk_7024.unk_24[0].unk_0 = 48;
    ctx->unk_7024.unk_24[0].unk_4 = 48;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C7B8

Sets up the camera moves
================
*/
void func_8017C7B8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x73600;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x1B400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x35900;
    ctx->unk_7024.unk_24[0].unk_0 = 96;
    ctx->unk_7024.unk_24[0].unk_4 = 96;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xB400;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 64;
    ctx->unk_7024.unk_24[1].unk_4 = 64;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C820

Sets up the camera moves
================
*/
void func_8017C820( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C854

Sets up the camera moves
================
*/
void func_8017C854( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x46000;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x2A800;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x4E000;
    ctx->unk_7024.unk_E4[0] = 0;
}

/*
================
func_8017C880

Starts effect 0x5E0 twice from unit to target: 10 entries scattered at random around pos (every
fourth of kind 0x71, the others of kind 0x68), each moving a random way on in z over 13..16
frames; with D_8017DAF4 set their unk_8 counts on from 8 (12 the second time)
================
*/
s32 func_8017C880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 n;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 10; i++ ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = ( i & 3 ) ? 0x68 : 0x71;
            entries[i].unk_4.unk_C.vx = pos->vx + ( ( ( rand() & 0x1FF ) - 0xFF ) << 8 );
            entries[i].unk_4.unk_C.vy = pos->vy - ( ( ( rand() & 0x1FF ) - 0x3F ) << 8 );
            entries[i].unk_4.unk_C.vz = pos->vz - 0xC800;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vz += ( ( rand() & 0x1FF ) - 0x3F ) << 8;
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = 0x10 - ( rand() & 3 );
            n = 0;
            if ( D_8017DAF4 != 0 ) {
                n = i + ( j + 2 ) * 4;
            }
            entries[i].unk_4.unk_8 = n;
        }
        id = func_800A1C6C( ctx, 0x5E0, 10, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017CA50

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
1) at its place, at scale 0x800 (0 for a repeat, D_8017DAF4); the colour D_8017DAF8 starts at
0x1000. Step 2: each entry counts down its delay unk_4.unk_8, then steps its move and grows by
0x200 a frame; when its frames run out the object goes and starts func_8017CD60 (delay 5) at its
place, and for a repeat func_8017D260 too. Each frame of step 2 raises the colour by 0x80 up to
0x4000 and sets it (func_80088870); when nothing is left the record ends and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CA50( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = D_8017DAF4 ? 0 : 0x800;
            }
        }
        D_8017DAF8.vx = D_8017DAF8.vy = D_8017DAF8.vz = 0x1000;
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    entry->unk_4.unk_8--;
                    live++;
                } else if ( !func_800A1778( entry, &model, &obj ) ) {
                    move = &entry->unk_4;
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    obj->unk_50.unk_20.vx += 0x200;
                    obj->unk_50.unk_20.vy += 0x200;
                    if ( entry->unk_4.unk_4 != 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                        func_8017CD60( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz, 5 );
                        if ( D_8017DAF4 ) {
                            func_8017D260( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz,
                                           1, 4, 0x51, 0x50 );
                        }
                    }
                }
            }
        }
        if ( D_8017DAF8.vx < 0x4000 ) {
            D_8017DAF8.vx += 0x80;
            D_8017DAF8.vy += 0x80;
            D_8017DAF8.vz += 0x80;
        }
        func_80088870( ctx, D_8017DAF8.vx, D_8017DAF8.vy, D_8017DAF8.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017CD60

Starts effect 0x5E1 D_8017DAF4 + 1 times, five frames apart: 10 entries of kind 0x50 at (x, y, z)
================
*/
void func_8017CD60( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    for ( i = 0; i < D_8017DAF4 + 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5E1, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017CE48

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017CE48( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017D260

Starts effect 0x5E2 times times, four frames apart: count entries at (x, y, z), every fourth of
kind kind0 and the others of kind kind1
================
*/
s32 func_8017D260( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 times, s32 count, s32 kind0,
                   s32 kind1 )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < count; i++ ) {
        entries[i].unk_0 = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].unk_1 = kind0;
        } else {
            entries[i].unk_1 = kind1;
        }
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
    }
    for ( i = 0; i < times; i++ ) {
        id = func_800A1C6C( ctx, 0x5E2, count, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017D34C

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017D34C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017D5D4

Starts effect 0x619: four entries of kinds 0x4A..0x4D at pos on the ground, turning one way and
the other; the effect's timer 8
================
*/
s32 func_8017D5D4( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 4 - i;
        if ( i & 1 ) {
            entries[i].unk_4.unk_8 = 0x10;
        } else {
            entries[i].unk_4.unk_8 = -0x10;
        }
        entries[i].unk_4.unk_0 = 0;
    }
    id = func_800A1C6C( ctx, 0x619, 4, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D69C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale 0, red 8, and gives the entry the record's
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
s32 func_8017D69C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
