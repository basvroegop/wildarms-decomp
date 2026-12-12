// 1C.c -- BIN\CDGD.BIN entry 4, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd04/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D3E8, step 1 grows it to 0x1000, step 2 runs the
cues of the kind (D_8017D438): screen flashes, func_8017C974 bursts, the effect on every unit of
every group (once for the first kind, D_8017D43C), camera turns, and for the second kind the
model moves forward from frame 25 to 54; steps 2-4 play the animations of the table one after
the other, step 5 fades to white once no effect is left, step 6 waits for the fade and returns
1. Each frame plays the sound of the loaded animation's D_8017D408 row on its cue frames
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

    D_8017D438 = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = -0x64;
        obj->unk_0.unk_C.vz = -0xFA;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017D3E8[D_8017D438][0], 4 );
        if ( !D_8017D438 ) {
            func_8017C6AC( ctx, obj );
        } else {
            func_8017C7E8( ctx, obj );
        }
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            if ( !D_8017D438 ) {
                func_8017C70C( ctx, obj );
            } else {
                func_8017C830( ctx, obj );
            }
            func_8006DCEC( ctx, 0xB, 0 );
        }
        D_8017D43C = 0;
        break;
    case 2:
        if ( !D_8017D438 ) {
            if ( obj->unk_A38.unk_14 == 19 || obj->unk_A38.unk_14 == 24 ||
                 obj->unk_A38.unk_14 == 43 || obj->unk_A38.unk_14 == 45 ) {
                func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            } else if ( obj->unk_A38.unk_14 == 20 ) {
                func_8017C974( ctx, unit, NULL, &obj->unk_0.unk_C, -0x118, -0x136 );
            } else if ( obj->unk_A38.unk_14 == 40 ) {
                if ( !D_8017D43C ) {
                    D_8017D43C = 1;
                    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the animation
                        // row below, as in cdgd09's handler
                        k = ctx->unk_50.unk_4[i];
                        group = &ctx->unk_50.unk_14[k];
                        for ( j = 0; j < group->unk_A; j++ ) {
                            func_8017CC28( ctx, unit,
                                           &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]],
                                           &obj->unk_0.unk_C );
                        }
                    }
                }
                func_8017C780( ctx, obj );
            }
        } else {
            if ( obj->unk_A38.unk_14 == 8 || obj->unk_A38.unk_14 == 12 ||
                 obj->unk_A38.unk_14 == 38 || obj->unk_A38.unk_14 == 42 ) {
                func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            } else if ( obj->unk_A38.unk_14 == 10 ) {
                func_8017C974( ctx, unit, NULL, &obj->unk_0.unk_C, -0xB4, -0xB4 );
                func_8017C8B0( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 30 ) {
                func_8017C930( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 40 ) {
                for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                    k = ctx->unk_50.unk_4[i];
                    group = &ctx->unk_50.unk_14[k];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        func_8017D0A8( ctx, unit, &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]] );
                    }
                }
            }
            if ( obj->unk_A38.unk_14 >= 25 && obj->unk_A38.unk_14 < 55 ) {
                obj->unk_0.unk_C.vz += 0x48;
            }
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D3E8[D_8017D438][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D408[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D408[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D408[k][i] ) {
                    func_800641E0( D_8017D408[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C6AC

Sets up the camera moves
================
*/
void func_8017C6AC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x23200;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x10600;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x2EA00;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = ((obj->unk_0.unk_C.vz + 0xFA) << 8);
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C70C

Sets up the camera moves
================
*/
void func_8017C70C( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x29A00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = 0;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xB200;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vy = (( obj->unk_0.unk_C.vy - 0x86 ) << 8);
    ctx->unk_7024.unk_24[1].unk_1C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C780

Sets up the camera moves
================
*/
void func_8017C780( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x15200;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x18600;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x3D600;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x8A00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0x7000;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C7E8

Sets up the camera moves
================
*/
void func_8017C7E8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x15200;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x18600;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x3D600;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0x8A00;
    ctx->unk_7024.unk_24[1].unk_2C.vz = -0x7000;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C830

Sets up the camera moves
================
*/
void func_8017C830( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x31200;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x5600;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x19600;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vy = (( obj->unk_0.unk_C.vy - 0x40 ) << 8);
    ctx->unk_7024.unk_24[1].unk_1C.vz = ((obj->unk_0.unk_C.vz + 0x28) << 8);
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C8B0

Sets up the camera moves
================
*/
void func_8017C8B0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x18200;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x5600;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x10800;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vy = (( obj->unk_0.unk_C.vy - 0x50 ) << 8);
    ctx->unk_7024.unk_24[1].unk_1C.vz = ((obj->unk_0.unk_C.vz + 0x38) << 8);
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C930

Sets up the camera moves
================
*/
void func_8017C930( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x2C200;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x5600;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x38800;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = -0xB400;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0xFE00;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C974

Starts effect 0x5F3 from unit to target: one entry of kind 0x5D at pos moved by (dy, dz)
and raised by 0x258
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C974( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos, s32 dy, s32 dz )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = pos->vy + ( dy << 8 ) - 0x25800;
    entry.unk_4.unk_C.vz = pos->vz + ( dz << 8 );
    id = func_800A1C6C( ctx, 0x5F3, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017CA30

Effect handler. Step 1: shows each entry's model, placed, sized (0xAAA, 0x2000), for 10
frames. Step 2: places each model, turned to a random y angle, until its frames run out, then
drops it; the record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CA30( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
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
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = 0xAAA;
                model->unk_4.unk_1C.vy = 0x2000;
                entry->unk_4.unk_4 = 10;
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
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017CC28

Starts effect 0x5F4 from unit to target: one entry of kind 0x5D from pos moved by (0, -0x8200,
-0x7800) to target's place plus its offset; the effect's timer is the move's length
================
*/
void func_8017CC28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;
    UnkEffect_800877E8 *effect;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C.vx = pos->vx;
    entry.unk_4.unk_C.vy = pos->vy - 0x8200;
    entry.unk_4.unk_C.vz = pos->vz - 0x7800;
    entry.unk_4.unk_1C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_1C, func_80071A94( target ) );
    id = func_800A1C6C( ctx, 0x5F4, 1, &entry );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = func_8006CFF4( &entry.unk_4 );
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017CD4C

Effect handler. Step 1: shows each entry's model (0x1), placed, 0x400 wide and as tall as the
record's timer / 300, turned to face along its move, for 40 frames. Step 2: each model flickers
in width and rocks from side to side by its frames; at 40 and 20 frames left runs
func_800A2194 on the record target, and when the frames run out drops the model; the record
ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CD4C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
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
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vy = ( rec->unk_6 << 12 ) / 300;
                model->unk_4.unk_1C.vx = 0x400;
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
                model->unk_4.unk_4.vy = func_8006C6A0( entry->unk_4.unk_C.vz, entry->unk_4.unk_C.vx,
                                                       entry->unk_4.unk_1C.vz,
                                                       entry->unk_4.unk_1C.vx );
                entry->unk_4.unk_4 = 0x28;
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
                model->unk_4.unk_1C.vx = ( rand() & 0x1FF ) + 0x400;
                if ( move->unk_4 & 1 ) {
                    model->unk_4.unk_4.vy += 0x400;
                    model->unk_4.unk_4.vx = func_8006C7B8( move->unk_C.vy,
                                                           move->unk_C.vz,
                                                           move->unk_1C.vy,
                                                           move->unk_1C.vz ) + 0x800;
                    model->unk_4.unk_4.vz = 0;
                } else {
                    model->unk_4.unk_4.vy -= 0x400;
                    model->unk_4.unk_4.vz = func_8006C7B8( move->unk_C.vy,
                                                           move->unk_C.vz,
                                                           move->unk_1C.vy,
                                                           move->unk_1C.vz );
                    model->unk_4.unk_4.vx = 0x800;
                }
                if ( move->unk_4 == 40 || move->unk_4 == 20 ) {
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 2, 4, 0x6D,
                                   0x5A );
                }
                if ( move->unk_4 > 0 ) {
                    move->unk_4--;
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
func_8017D0A8

Starts effect 0x5F5 from unit to target: one entry of kind 0x5D at target's place plus its
offset, at height -0x25800
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D0A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x5D;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vy = -0x25800;
    id = func_800A1C6C( ctx, 0x5F5, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_0 = unit;
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017D180

Effect handler. Step 1: shows each entry's model, placed, at height scale 0x2000, for 0x20
frames. Step 2: places each model, turned to a random y angle, with func_800A2194's hit on the
record's target at 16 frames left, until its frames run out, then drops it; the record ends
when no entry is left, and takes one from D_800D3034
================
*/
void func_8017D180( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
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
                move = &entry->unk_4;
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vy = 0x2000;
                entry->unk_4.unk_4 = 0x20;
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
                if ( entry->unk_4.unk_4 == 0x10 ) {
                    func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10,
                                   2, 7, 0x6D, 0x5A );
                }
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
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}
