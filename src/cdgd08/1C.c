// 1C.c -- BIN\CDGD.BIN entry 8, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd08/1C.h"

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
full size, plays its first animation of D_8017D2BC and starts func_8017C598 at its place, step 1
waits for frame 70 (camera moves on 30 and 70), step 2 starts on frame 130 the effect of the
kind (D_8017D30C) on the first unit of the side, steps 2-4 play the animations of the table one
after the other, step 5 fades to white once no effect is left, step 6 waits for the fade and
returns 1. Each frame plays the sound of the loaded animation's D_8017D2DC row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D30C = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = 0;
        obj->unk_0.unk_C.vz = -0xFA;
        obj->unk_0.unk_1C.vx = 0x1000;
        obj->unk_0.unk_1C.vy = 0x1000;
        obj->unk_0.unk_1C.vz = 0x1000;
        func_8006DCA0( ctx, 0xB, D_8017D2BC[D_8017D30C][0], 4 );
        func_8017C3EC( ctx, obj );
        func_8017C598( ctx, unit, NULL, &obj->unk_0.unk_C );
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == 30 ) {
            func_8017C448( ctx, obj );
        } else if ( obj->unk_A38.unk_14 == 70 ) {
            unit->unk_18D++;
            func_8017C474( ctx, obj );
        }
        break;
    case 2:
        if ( obj->unk_A38.unk_14 == 130 ) {
            unit->unk_18D++;
            if ( !D_8017D30C ) {
                func_8017C4D4( ctx, obj );
                group = &ctx->unk_64[ctx->unk_54[0]];
                func_8017C9DC( ctx, unit, &group->unk_1C[group->unk_C[0]] );
            } else {
                func_8017C544( ctx, obj );
                group = &ctx->unk_64[ctx->unk_54[0]];
                func_8017CE7C( ctx, unit, &group->unk_1C[group->unk_C[0]], &obj->unk_0.unk_C );
            }
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D2BC[D_8017D30C][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D2DC[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D2DC[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D2DC[k][i] ) {
                    func_800641E0( D_8017D2DC[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C3EC

Sets up the camera moves
================
*/
void func_8017C3EC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0xFA00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x4600;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x3E800;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0xE6 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C448

Sets up the camera moves
================
*/
void func_8017C448( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0xFA00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x9C400;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x3E800;
    ctx->unk_7024.unk_E4[0] = 0;
}

/*
================
func_8017C474

Sets up the camera moves
================
*/
void func_8017C474( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x2EA00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x35C00;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x1C800;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x166 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C4D4

Sets up the camera moves
================
*/
void func_8017C4D4( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0x25800;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x1F400;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x29800;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x48400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vy = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vz = 0xFA00;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C544

Sets up the camera moves
================
*/
void func_8017C544( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x1400;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0x4B000;
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x1C2 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C598

Starts effect 0x5E8: 1 entry
================
*/
s32 func_8017C598( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 1;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
    }
    id = func_800A1C6C( ctx, 0x5E8, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017C644);

/*
================
func_8017C9DC

Starts effect 0x5E9 on target: one entry of kind 2 at its place plus its offset, with x and y
then cleared; the effect's timer 4
================
*/
s32 func_8017C9DC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 2;
        entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
        func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
        entries[i].unk_4.unk_C.vx = 0;
        entries[i].unk_4.unk_C.vy = 0;
    }
    id = func_800A1C6C( ctx, 0x5E9, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017CAD0);

/*
================
func_8017CE7C

Starts effect 0x5EA: 1 entry
================
*/
s32 func_8017CE7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = ( pos->vz - 0x320 ) << 8;
    }
    id = func_800A1C6C( ctx, 0x5EA, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 2;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd08/nonmatchings/1C", func_8017CF28);
