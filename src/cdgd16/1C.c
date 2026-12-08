// 1C.c -- BIN\CDGD.BIN entry 16, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd16/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D420, step 1 grows it to 0xC00, steps 2-4 play
the animations of the table one after the other (at step 2 the camera and effect cues, by
D_8017D470), step 5 fades to white once no effect is left, step 6 waits for the fade and
returns 1. Each frame plays the sound of the loaded animation's D_8017D440 row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D470 = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = -0x78;
        obj->unk_0.unk_C.vz = -0xFA;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017D420[D_8017D470][0], 4 );
        if ( D_8017D470 ) {
            func_8017C430( ctx, obj );
        } else {
            func_8017C578( ctx, obj );
        }
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0xC00 ) {
            unit->unk_18D++;
            if ( D_8017D470 ) {
                func_8017C478( ctx, obj );
            } else {
                func_8017C5F4( ctx, obj );
            }
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D470 ) {
            if ( obj->unk_A38.unk_14 == 20 ) {
                func_8017C4F8( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 30 ) {
                func_8017C758( ctx, &obj->unk_0.unk_C );
            } else if ( obj->unk_A38.unk_14 == 35 ) {
                func_8017C534( ctx, obj );
            }
        } else {
            if ( obj->unk_A38.unk_14 == 20 ) {
                func_8017C68C( ctx, obj );
                func_8017CF28( ctx );
            } else if ( obj->unk_A38.unk_14 == 60 ) {
                func_8017CAEC( ctx, &obj->unk_0.unk_C );
            } else if ( obj->unk_A38.unk_14 == 62 ) {
                func_8017C6F8( ctx, obj );
            }
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D420[D_8017D470][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D440[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D440[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D440[k][i] ) {
                    func_800641E0( D_8017D440[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C430

Sets up the camera moves
================
*/
void func_8017C430( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x54A00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x16800;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0xEC00;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xA800;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0x3A00;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C478

Sets up the camera moves
================
*/
void func_8017C478( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x24C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xC200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x14000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vy = ( obj->unk_0.unk_C.vy - 0x40 ) << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C4F8

Sets up the camera moves
================
*/
void func_8017C4F8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x2400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x20000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x12000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C534

Sets up the camera moves
================
*/
void func_8017C534( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x3A400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xF200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x1B000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C578

Sets up the camera moves
================
*/
void func_8017C578( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x12800;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x4B400;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x42800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x4B400;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C5F4

Sets up the camera moves
================
*/
void func_8017C5F4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x22A00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x1F400;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x1C00;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x25A00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x19000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0xEC00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy + 0x10 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = ( obj->unk_0.unk_C.vz + 0x1A ) << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C68C

Sets up the camera moves
================
*/
void func_8017C68C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x23A00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x7800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x35C00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0x4000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xC800;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xD000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C6F8

Sets up the camera moves
================
*/
void func_8017C6F8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0xA00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x75800;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x1EC00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = 0xBC00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0x4000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C758

Starts effect 0x5FA: 16 entries of kind 0x20 at pos moved by (0, -0xFA00, -0xDC00)
================
*/
s32 func_8017C758( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 0x20;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy - 0xFA00;
        entries[i].unk_4.unk_C.vz = pos->vz - 0xDC00;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x5FA, 16, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017C838

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (func_800A385C, by i & 3), after a delay of
i * 2 + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from D_800D3034, running
func_8017CF28 when none is left (cdgd05's func_8017CFEC otherwise)
================
*/
void func_8017C838( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
            if ( --D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8017CF28( ctx );
            }
        }
    }
}

/*
================
func_8017CAEC

Starts effect 0x5FB: 1 entry
================
*/
s32 func_8017CAEC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz - 0x13600;
    }
    id = func_800A1C6C( ctx, 0x5FB, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017CB94

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models, each after its delay unk_4.unk_0, lowering all but the first, and fades
their colours by the record's step unk_6: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB94( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017CF28

Starts effect 0x626 8 times: 16 entries each, of kinds 0x17 and 0x18 by turns, at random places
ahead, each moving 0x20000 in z over 0x30..0x4F frames
================
*/
s32 func_8017CF28( UnkCtx_80071C48 *ctx )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 8; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].unk_0 = 4;
            entries[i].unk_1 = ( i & 1 ) + 0x17;
            entries[i].unk_4.unk_C.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0xFF ) + 0x100 ) << 8;
            entries[i].unk_4.unk_C.vz = -( ( rand() & 0xFF ) + 0x200 ) << 8;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz + 0x20000;
            entries[i].unk_4.unk_0 = entries[i].unk_4.unk_4 = ( rand() & 0x1F ) + 0x30;
            entries[i].unk_4.unk_8 = j * 16 + i;
        }
        func_800A1C6C( ctx, 0x626, 16, entries );
    }
    return 0;
}

/*
================
func_8017D044

Effect handler. Step 1: the record moves on; each entry with a model turns it on (func_80078A7C,
flags 0x1 and 0x8) at its place at size 0x4000 (0x6000 with D_8017D470), turned at random (the
same angle about all three axes), grey 4; an entry with an object places it at scale 0. Step 2:
an entry counts down its delay unk_4.unk_8, and an object shows (kind unk_1, 1) when it runs
out; then each entry steps its move: a model turns by 0x80 a frame and brightens by 4 up to
0x80, an object grows by 0x200 a frame up to 0x1000; either goes when its frames run out. When
nothing is left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D044( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                        D_8017D470 ? 0x6000 : 0x4000;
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
                        if ( obj->unk_50.unk_20.vx < 0x1000 ) {
                            obj->unk_50.unk_20.vx += 0x200;
                            obj->unk_50.unk_20.vy += 0x200;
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
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}
