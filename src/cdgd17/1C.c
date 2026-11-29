// 1C.c -- BIN\CDGD.BIN entry 17, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd17/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D5E0, step 1 grows it to 0x1000 and fades the
screen in, step 3 on frame 15 starts the effect of the kind (D_8017D650): on every unit of every
group, or on the first unit of the side, steps 2-4 play the animations of the table one after
the other, step 5 fades to white once no effect is left, step 6 waits for the fade and returns
1. Each frame plays the sound of the loaded animation's D_8017D600 row on its cue frames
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

    D_8017D650 = unit->unk_128->unk_1 >= 21;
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
        func_8006DCA0( ctx, 0xB, D_8017D5E0[D_8017D650][0], 4 );
        func_8017C4A0( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x100;
        obj->unk_0.unk_1C.vy += 0x100;
        obj->unk_0.unk_1C.vz += 0x100;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            func_8017C524( ctx, obj );
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->unk_18D == 3 && obj->unk_A38.unk_14 == 15 ) {
            if ( !D_8017D650 ) {
                for ( i = 0; i < ctx->unk_50; i++ ) {
                    // RULE-EXCEPTION: R30, k holds the group index here and the animation row
                    // below, as in cdgd09's handler
                    k = ctx->unk_54[i];
                    group = &ctx->unk_64[k];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        func_8017CDE8( ctx, unit, &ctx->unk_64[k].unk_1C[group->unk_C[j]],
                                       &obj->unk_0.unk_C );
                    }
                }
            } else {
                group = &ctx->unk_64[ctx->unk_54[0]];
                func_8017C604( ctx, unit, &group->unk_1C[group->unk_C[0]] );
            }
            func_8017C594( ctx, obj );
        }
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D5E0[D_8017D650][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D600[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D600[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D600[k][i] ) {
                    func_800641E0( D_8017D600[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C4A0

Moves the camera eye over 32 frames, and puts the camera target at the model
================
*/
void func_8017C4A0( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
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
func_8017C524

Sets up the camera moves
================
*/
void func_8017C524( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1F400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x32000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x64 ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C594

Sets up the camera moves
================
*/
void func_8017C594( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x27C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x14200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x50000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0xB000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xA400;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0x11A00;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C604

Starts effect 0x605 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C604( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x605, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017C6FC);
#ifdef NON_MATCHING
/*
================
func_8017C6FC

Effect handler: while its timer runs, on every fourth frame starts func_8017C854 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then it starts func_8017C90C at that start, and the record ends and takes one from
D_800D3034
NON_MATCHING: group B (unused stack). Retail's frame is 0x68, this one 0x28: 0x40 bytes of
locals nothing reads, one UnkEffectEntry_80087A74 (as in cdgd07 func_8017C82C and cdef08
func_8017E008). cdgd19's func_8017C770 is this function
================
*/
void func_8017C6FC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 3 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C854( ctx, &move->unk_2C );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        func_8017C90C( ctx, &move->unk_C );
        rec->unk_0 = 0;
        D_800D3034--;
    }
}
#endif

/*
================
func_8017C854

Starts effect 0x606: 1 entry
================
*/
s32 func_8017C854( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x4E;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x606, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017C90C

Starts effect 0x606: 1 entry
================
*/
s32 func_8017C90C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x47;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 2;
        entries[i].unk_4.unk_8 = 0x200;
        entries[i].unk_4.unk_0 = 4;
    }
    id = func_800A1C6C( ctx, 0x606, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017C9C0);

/*
================
func_8017CDE8

Starts effect 0x627 from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017CDE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_C, func_80071A94( target ) );
            entries[i].unk_4.unk_C.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
            entries[i].unk_4.unk_C.vy += ( ( rand() & 0x7F ) - 0xCF ) << 8;
            entries[i].unk_4.unk_C.vz = ( pos->vz - 0x190 ) << 8;
            entries[i].unk_4.unk_1C = func_80071A8C( target )->unk_2C;
            func_8006CEF4( &entries[i].unk_4.unk_1C, func_80071A94( target ) );
            entries[i].unk_4.unk_1C.vz += ( rand() & 0x1FF ) << 8;
            entries[i].unk_4.unk_4 = 0x12;
            entries[i].unk_4.unk_0 = 0x12;
            entries[i].unk_4.unk_8 = j * 8 + i;
        }
        id = func_800A1C6C( ctx, 0x627, 8, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017CFC4);

/*
================
func_8017D278

Starts effect 0x628: one entry of kind 0x62 from pos to dest
================
*/
s32 func_8017D278( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 0x62;
            entries[i].unk_4.unk_C.vx = pos->vx;
            entries[i].unk_4.unk_C.vy = pos->vy;
            entries[i].unk_4.unk_C.vz = pos->vz;
            entries[i].unk_4.unk_1C.vx = dest->vx;
            entries[i].unk_4.unk_1C.vy = dest->vy;
            entries[i].unk_4.unk_1C.vz = dest->vz;
        }
        func_800A1C6C( ctx, 0x628, 1, entries );
    }
    return 0;
}

INCLUDE_ASM("asm/cdgd17/nonmatchings/1C", func_8017D368);
