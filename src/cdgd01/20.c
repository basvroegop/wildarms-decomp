// 20.c -- BIN\CDGD.BIN entry 1, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd01/20.h"

#include <rand.h>

// The spin of step 1 is the SDK's setVector over the old vx and vz (retail loads and re-stores
// both), the growth and the shift of the camera target applyVector
/*
================
func_8017C020

The guardian's command handler (a D_800C9C74 handler), as cdgd18's with D_8017DB98 for the
second kind: step 0 loads model 0xB at scale 0 and plays its first animation of D_8017DB40;
step 1 grows it to 0x1000 while it spins (effects every fourth frame from scale 0xAAA), then
puts the camera on it and fades the colour; the first kind plays the rest of D_8017DB40 (at
step 2 frame 45 the effects on every unit), the second kind spins on (steps 2-3), moves the
model back to z -100 and starts effect 0x5DF at every unit (step 4), and on to z 1000 (step 5);
step 6 fades to white once no effect is left, step 7 waits for the fade and returns 1. Each
frame plays the sound of the loaded animation's D_8017DB68 row on its cue frames
================
*/
s32 func_8017C020( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48  *u;
    VECTOR            pos;
    s32               done;
    s32               anim;
    s32               g;
    s32               slot;   // a unit's index in its group, in both loops
    s32               k;
    s32               i;
    s32               j;

    D_8017DB98 = unit->unk_128->unk_1 >= 21;
    D_8017DBAC++;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        D_8017DBAC = 0;
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017DB40[D_8017DB98][0], 4 );
        if ( !D_8017DB98 ) {
            obj->unk_0.unk_C.vx = 0;
            obj->unk_0.unk_C.vy = -0xC8;
            obj->unk_0.unk_C.vz = -0x12C;
            func_8017C838( ctx, obj );
        } else {
            obj->unk_0.unk_C.vx = 0;
            obj->unk_0.unk_C.vy = -0xC8;
            obj->unk_0.unk_C.vz = -0x1F4;
            func_8017C958( ctx, obj );
        }
        break;
    case 1:
        if ( obj->unk_0.unk_1C.vx >= 0xAAA && !( D_8017DBAC & 0x3 ) ) {
            func_8017D6C0( ctx, &obj->unk_0.unk_C );
        }
        func_8006DCEC( ctx, 0xB, 1 );
        applyVector( &obj->unk_0.unk_1C, 0x20, 0x20, 0x20, += );
        setVector( &obj->unk_0.unk_4, obj->unk_0.unk_4.vx, obj->unk_0.unk_4.vy + 0x80,
                   obj->unk_0.unk_4.vz );
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            if ( !D_8017DB98 ) {
                func_8017C8BC( ctx, obj );
            }
            func_8006DCEC( ctx, 0xB, 0 );
            pos = obj->unk_0.unk_C;
            applyVector( &pos, 8, 8, 8, <<= );
            func_80079FA8( ctx, pos );
            func_80079FDC( ctx );
            func_80088728( ctx, 0x28, 0x28, 0x28, 0x20, 1 );
        }
        break;
    case 2:
        if ( !( D_8017DBAC & 0x3 ) ) {
            func_8017D6C0( ctx, &obj->unk_0.unk_C );
        }
        if ( !D_8017DB98 ) {
            if ( obj->unk_A38.unk_14 == 45 ) {
                func_8017C8FC( ctx, obj );
                for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                    g = ctx->unk_50.unk_4[i];
                    group = &ctx->unk_50.unk_14[g];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        slot = group->unk_C[j];
                        u = &ctx->unk_50.unk_14[g].unk_1C[slot];
                        func_8017CA80( ctx, unit, u, &obj->unk_0.unk_C );
                    }
                }
            }
        } else {
            if ( obj->unk_A38.unk_C & 0x1 ) {
                unit->unk_18D++;
                func_8017CA1C( ctx, obj );
            }
            break;
        }
    case 3:
    case 4:
    case 5:
        if ( D_8017DB98 ) {
            pos = obj->unk_0.unk_C;
            applyVector( &pos, 8, 8, 8, <<= );
            func_80079FA8( ctx, pos );
            func_80079FDC( ctx );
            obj->unk_0.unk_4.vy += 0x80;
            if ( obj->unk_0.unk_C.vz < 1000 ) {
                if ( !( D_8017DBAC & 0x1 ) ) {
                    func_8017D3BC( ctx, &obj->unk_0.unk_C, &obj->unk_0.unk_4 );
                }
                if ( !( D_8017DBAC & 0x3 ) ) {
                    func_8017D6C0( ctx, &obj->unk_0.unk_C );
                }
            }
            if ( unit->unk_18D == 3 ) {
                if ( !( obj->unk_0.unk_4.vy & 0xFFF ) ) {
                    unit->unk_18D++;
                }
            } else if ( unit->unk_18D == 4 ) {
                obj->unk_0.unk_C.vz += 0x3C;
                if ( obj->unk_0.unk_C.vz >= -100 ) {
                    unit->unk_18D++;
                    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                        g = ctx->unk_50.unk_4[i];
                        group = &ctx->unk_50.unk_14[g];
                        for ( j = 0; j < group->unk_A; j++ ) {
                            slot = group->unk_C[j];
                            u = &ctx->unk_50.unk_14[g].unk_1C[slot];
                            pos = func_80071A8C( u )->unk_2C;
                            func_8006CEF4( &pos, func_80071A94( u ) );
                            func_8017CEBC( ctx, pos.vx, pos.vy, pos.vz, 6 );
                        }
                    }
                }
            } else if ( unit->unk_18D == 5 ) {
                obj->unk_0.unk_C.vz += 0x3C;
                if ( D_800D3034 <= 0 && obj->unk_0.unk_C.vz >= 1000 ) {
                    D_800D3034 = 0;
                    unit->unk_18D = 6;
                }
            }
        } else if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017DB40[D_8017DB98][unit->unk_18D - 1];
            if ( anim >= 0 ) {
                func_8006DCA0( ctx, 0xB, anim, 4 );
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
        if ( k >= 0 && D_8017DB68[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DB68[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017DB68[k][i] ) {
                    func_800641E0( D_8017DB68[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C838

Sets up the camera moves
================
*/
void func_8017C838( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4B000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_0 = 128;
    ctx->unk_7024.unk_24[0].unk_4 = 128;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C8BC

Sets up the camera moves
================
*/
void func_8017C8BC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x19000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8017C8FC

Sets up the camera moves
================
*/
void func_8017C8FC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x25800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C958

Sets up the camera moves
================
*/
void func_8017C958( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4B000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_0 = 128;
    ctx->unk_7024.unk_24[0].unk_4 = 128;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C9DC

Sets up the camera moves
================
*/
void func_8017C9DC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x19000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8017CA1C

Sets up the camera moves
================
*/
void func_8017CA1C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x52600;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x20A00;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x3DB00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xC800;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017CA80

Starts effect 0x5DE from unit to target: four entries of kind 0x24 from pos (in whole units,
moved by (0, 0x50, 0xC8)) to target's place plus its offset over 32 frames, eight frames apart
================
*/
s32 func_8017CA80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 4; i++ ) {
            entries[i].unk_0 = 0x24;
            entries[i].unk_1 = 0;
            entries[i].unk_4.unk_C.vx = pos->vx << 8;
            entries[i].unk_4.unk_C.vy = ( pos->vy + 0x50 ) << 8;
            entries[i].unk_4.unk_C.vz = ( pos->vz + 0xC8 ) << 8;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_4 = 0x20;
            entries[i].unk_4.unk_0 = 0x20;
            entries[i].unk_4.unk_8 = i * 8 + j * 4;
        }
        id = func_800A1C6C( ctx, 0x5DE, 4, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017CBF4

Effect handler. Step 1: the record moves on and each entry with an object places it at scale
0x400; the colour D_8017DB9C starts at 0x1000. Step 2: each entry counts down its delay
unk_4.unk_8 and shows its object (kind unk_1, 1) when it runs out, then steps its move and grows
by 0x100 a frame; when its frames run out the object goes and starts func_8017CEBC (delay 6) at
its place. Each frame of step 2 raises the colour by 0x80 up to 0x4000 and sets it
(func_80088870); when nothing is left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CBF4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                move = &entry->unk_4;
                func_8006CF9C( move, &obj->unk_4 );
                obj->unk_50.unk_20.vx = obj->unk_50.unk_20.vy = 0x400;
            }
        }
        D_8017DB9C.vx = D_8017DB9C.vy = D_8017DB9C.vz = 0x1000;
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                if ( entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_8 == 0 ) {
                        func_800A17F0( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    func_8006C250( move );
                    func_8006CF9C( move, &obj->unk_4 );
                    obj->unk_50.unk_20.vx += 0x100;
                    obj->unk_50.unk_20.vy += 0x100;
                    if ( move->unk_4 != 0 ) {
                        live++;
                    } else {
                        entry->unk_0 &= ~0x1;
                        obj->unk_0 = 0;
                        func_8017CEBC( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz, 6 );
                    }
                }
            }
        }
        if ( D_8017DB9C.vx < 0x4000 ) {
            D_8017DB9C.vx += 0x80;
            D_8017DB9C.vy += 0x80;
            D_8017DB9C.vz += 0x80;
        }
        func_80088870( ctx, D_8017DB9C.vx, D_8017DB9C.vy, D_8017DB9C.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017CEBC

Starts effect 0x5DF D_8017DB98 + 1 times, five frames apart: 12 entries of kind 0x50 at (x, y, z)
================
*/
void func_8017CEBC( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x50;
        entries[i].unk_4.unk_C.vx = x;
        entries[i].unk_4.unk_C.vy = y;
        entries[i].unk_4.unk_C.vz = z;
        entries[i].unk_4.unk_4 = delay;
    }
    for ( i = 0; i < D_8017DB98 + 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5DF, 12, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017CFA4

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017CFA4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017D3BC

Starts effect 0x617: four entries of kind 0x6C at pos (in whole units), their unk_0 a quarter
turn apart from rot->vy + 0x200
================
*/
s32 func_8017D3BC( UnkCtx_80071C48 *ctx, VECTOR *pos, SVECTOR *rot )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 4; i++ ) {
            entries[i].unk_0 = 0;
            entries[i].unk_1 = 0x6C;
            entries[i].unk_4.unk_C.vx = pos->vx << 8;
            entries[i].unk_4.unk_C.vy = pos->vy << 8;
            entries[i].unk_4.unk_C.vz = pos->vz << 8;
            entries[i].unk_4.unk_0 = rot->vy + 0x200 + i * 0x400;
        }
        func_800A1C6C( ctx, 0x617, 4, entries );
    }
    return 0;
}

/*
================
func_8017D4A4

Effect handler. Step 1: shows each entry's obj (kind unk_1, 1) and sets its move: from its
place 1000 out along unk_0 to 150 out, 64 frames. Step 2: steps each move until its frames run
out, then drops the obj; the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017D4A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of obj->unk_4. R36: declared, unused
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
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                func_800A1918( move, move->unk_0, 1000 );
                move->unk_1C.vx = move->unk_2C.vx;
                move->unk_1C.vy = move->unk_2C.vy;
                move->unk_1C.vz = move->unk_2C.vz;
                func_800A1918( move, move->unk_0, 150 );
                move->unk_C.vx = move->unk_2C.vx;
                move->unk_C.vy = move->unk_2C.vy;
                move->unk_C.vz = move->unk_2C.vz;
                func_8006CF9C( move, &obj->unk_4 );
                move->unk_8 = 0;
                move->unk_4 = 64;
                move->unk_0 = 64;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C250( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( move->unk_4 != 0 ) {
                    live++;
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

/*
================
func_8017D6C0

Starts effect 0x618: one entry of kind 0x45 at pos (in whole units) on the ground; the effect's
timer 8
================
*/
s32 func_8017D6C0( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x618, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D788

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale 0, blue 8, and gives the entry the record's
unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8, widens by unk_4.unk_4 << 10
and grows by 0x200; its count and its lit colours move by unk_6. In step 2 a count reaching 0x80
holds the colours at 0x80; in step 3 a count reaching 0 drops the model. When nothing is left
step 2 moves on to step 3 with unk_6 negated, and step 3 ends the record and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D788( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_6C[0] = model->unk_6C[1] = 0;
                model->unk_6C[2] = 8;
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
                model->unk_4.unk_1C.vx += move->unk_4 << 10;
                model->unk_4.unk_1C.vy += 0x200;
                model->unk_4.unk_1C.vz += move->unk_4 << 10;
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
