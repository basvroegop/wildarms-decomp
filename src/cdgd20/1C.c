// 1C.c -- BIN\CDGD.BIN entry 20, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#define FUNC_80079FA8_UNPROTOTYPED   // see the call below (BUG, R25)

#include "common.h"
#include "cdgd20/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D894, step 1 grows it to 0x1000, step 2 runs the
camera and effect cues of the kind (D_8017D8E4), steps 2-4 play the animations of the table one
after the other, step 5 drops the model of the second kind to scale 0 and fades to white once no
effect is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D8B4 row on its cue frames
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48  *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;
    s32               n;

    D_8017D8E4 = unit->unk_128->unk_1 >= 21;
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
        func_8006DCA0( ctx, 0xB, D_8017D894[D_8017D8E4][0], 4 );
        func_8017C4BC( ctx, obj );
        break;
    case 1:
        func_8006DCEC( ctx, 0xB, 1 );
        obj->unk_0.unk_1C.vx += 0x80;
        obj->unk_0.unk_1C.vy += 0x80;
        obj->unk_0.unk_1C.vz += 0x80;
        if ( obj->unk_0.unk_1C.vx >= 0x1000 ) {
            unit->unk_18D++;
            func_8017C544( ctx, obj );
            func_8006DCEC( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D8E4 ) {
            if ( obj->unk_A38.unk_14 == 55 ) {
                func_8017CE9C( ctx, &obj->unk_0.unk_C );
                func_8017C5A8( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 107 ) {
                func_8017C610( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 123 ) {
                // RULE-EXCEPTION: R30, n is the group's index, then the unit's slot: retail
                // loads the slot into the index's register (the 140 cue below does not)
                n = ctx->unk_50.unk_4[0];
                group = &ctx->unk_50.unk_14[n];
                n = group->unk_C[0];
                target = &group->unk_1C[n];
                func_8017C744( ctx, unit, target );
            }
        } else {
            if ( obj->unk_A38.unk_14 == 67 ) {
                func_8017C674( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 132 ) {
                func_8017C6DC( ctx, obj );
            } else if ( obj->unk_A38.unk_14 == 140 ) {
                group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[0]];
                target = &group->unk_1C[group->unk_C[0]];
                func_8017CB20( ctx, unit, target, &obj->unk_0.unk_C );
                func_8017C744( ctx, unit, target );
            }
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D894[D_8017D8E4][unit->unk_18D - 1];
            if ( anim >= 0 ) {
                func_8006DCA0( ctx, 0xB, anim, 4 );
                unit->unk_18D++;
            } else {
                unit->unk_18D = 5;
            }
        }
        break;
    case 5:
        if ( D_8017D8E4 && obj->unk_0.unk_1C.vx != 0 ) {
            obj->unk_0.unk_1C.vx -= 0x1000;
            obj->unk_0.unk_1C.vy -= 0x1000;
            obj->unk_0.unk_1C.vz -= 0x1000;
        }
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
func_8017C4BC

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C4BC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = 0;
    ctx->unk_7024.unk_24[0].unk_2C.vy = 0x4B000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x16300;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x32000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x38400;
    ctx->unk_7024.unk_24[0].unk_0 = 30;
    ctx->unk_7024.unk_24[0].unk_4 = 30;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = ( obj->unk_0.unk_C.vy - 0x9C ) << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_8017C544

Moves the camera eye and target over 32 frames
================
*/
void func_8017C544( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x34000;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xE400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x46000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x12C00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C5A8

Sets up the camera moves
================
*/
void func_8017C5A8( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x27000;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xD000;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0x17000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xE600;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1B000;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x34400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x47000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xE600;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C674

Sets up the camera moves
================
*/
void func_8017C674( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x1E000;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x8400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x9000;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0x17000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xE600;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
    ctx->unk_7024.unk_24[1].unk_0 = 64;
    ctx->unk_7024.unk_24[1].unk_4 = 64;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C6DC

Sets up the camera moves
================
*/
void func_8017C6DC( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x44200;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x13400;
    ctx->unk_7024.unk_24[0].unk_1C.vz = -0x46C00;
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xDC00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = 0xFA00;
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C744

Starts effect 0x5F1 on target (one entry of kind 0 at its place plus its offset, x and y
cleared, 16 frames left; the effect's timer 0x78), clears the colour D_8017D8E8 and fades the
screen to (0x80, 0, 0) over 0x40 frames
================
*/
s32 func_8017C744( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x5F1, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x78;
    }
    D_8017D8E8.unk_0 = D_8017D8E8.unk_4 = D_8017D8E8.unk_8 = 0;
    func_80088728( ctx, 0x80, 0, 0, 0x40, 0 );
    return 0;
}

/*
================
func_8017C874

Starts effect 0x65 1 time(s), four frames apart: 4 entries of kind 0x6A at pos
================
*/
s32 func_8017C874( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x6A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = func_800A1C6C( ctx, 0x65, 4, entries );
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
func_8017C960

Effect handler: turns the view to (0, 0x7D0, 0) and raises the red of D_8017D8E8 by 0x40 a
frame up to 0x1000 (func_80088870); while its timer runs, on every other frame starts
func_8017C874 at a random place around the first entry's start (x and z within its spread
unk_4.unk_4, which then grows by 0x10); then the record ends, takes one from D_800D3034 and
starts func_8017D3CC at that start
================
*/
void func_8017C960( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    UnkEffectEntry_80087A74 entry;
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    VECTOR pos;
    s32 d;

    pos.vx = 0;
    pos.vy = 0x7D0;
    pos.vz = 0;
    // BUG: passes &pos where func_80079FA8 (6824C) takes the VECTOR by value: main's callers
    // pass the four words in a1-a3 and at sp+0x10, retail here passes a1 = sp+0x60 (the
    // callee stores the address as vx and a2, a3, sp+0x10 as vy..pad). As cdgd00's
    // func_8017C01C.
    // RULE-EXCEPTION: R25, the overlay called it without 6824C's prototype (the bytes: a1 = &pos,
    // nothing in a2, a3, sp+0x10)
    func_80079FA8( ctx, &pos );
    if ( D_8017D8E8.unk_0 < 0x1000 ) {
        D_8017D8E8.unk_0 += 0x40;
    }
    func_80088870( ctx, D_8017D8E8.unk_0, D_8017D8E8.unk_4, D_8017D8E8.unk_8, 0, 0, 2 );
    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 1 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C874( ctx, &move->unk_2C );
            move->unk_4 += 0x10;
        }
        rec->unk_6--;
    } else {
        rec->unk_0 = 0;
        D_800D3034--;
        func_8017D3CC( ctx, &move->unk_C );
    }
}

/*
================
func_8017CB20

Starts effect 0x5F2 on target: one entry of kind 0x61 at its place plus its offset, with x and
y then cleared
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit). pos is not read: func_8017C01C passes it (the (ctx, unit, target, pos)
// starters of the guardian overlays, as cdgd18's)
s32 func_8017CB20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                   VECTOR *pos )
{
    UnkEffectEntry_80087A74 entry;
    s32 id;

    entry.unk_0 = 2;
    entry.unk_1 = 0x61;
    entry.unk_4.unk_C = func_80071A8C( target )->unk_2C;
    func_8006CEF4( &entry.unk_4.unk_C, func_80071A94( target ) );
    entry.unk_4.unk_C.vx = 0;
    entry.unk_4.unk_C.vy = 0;
    id = func_800A1C6C( ctx, 0x5F2, 1, &entry );
    if ( id >= 0 ) {
        D_8012D3F0[id].unk_4 = target;
    }
}

/*
================
func_8017CBDC

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x20), placed, white, and runs
func_8006DCA0 on the record target's func_80071C04 id. Step 2: each model, coloured (0x8),
spins by 0x10 a frame and fades by one a frame until its colour is gone, then is dropped; the
record ends when no entry is left, and takes one from D_800D3034
================
*/
void func_8017CBDC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_1 |= 0x20;
                func_8006CF9C( move, &model->unk_4 );
                model->unk_6C[0] = 0x80;
                model->unk_6C[1] = 0x80;
                model->unk_6C[2] = 0x80;
                func_8006DCA0( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), -1, 1 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vz += 0x10;
                model->unk_1 |= 0x8;
                model->unk_6C[0]--;
                model->unk_6C[1]--;
                model->unk_6C[2]--;
                if ( model->unk_6C[2] != 0 ) {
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
func_8017CE9C

Starts effect 0x62C four times, four frames apart: 16 entries of kind 0x35 or 0x53 (at
random) at pos, raised by 0x1C2 and moved 0xA forward; the records' D_8012D3F0 word unk_C
is 4
================
*/
s32 func_8017CE9C( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].unk_0 = 4;
        entries[i].unk_1 = ( rand() & 1 ) ? 0x53 : 0x35;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = ( pos->vy - 0x1C2 ) << 8;
        entries[i].unk_4.unk_C.vz = ( pos->vz + 0xA ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = func_800A1C6C( ctx, 0x62C, 16, entries );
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
func_8017CFC8

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (func_80078A7C, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's D_8012D3F0 size unk_C and moves it from its place to a random point, times
the entry's number, in 12..43 frames: up to 7 units either way in x, 0..31 units in +y and
0..15 units in +z (cdgd15's func_8017D46C scatters all three axes both ways). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and takes one from D_800D3034 (as cdgd15's func_8017D46C)
================
*/
void func_8017CFC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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

                    n = ( rand() & 0x1F ) << 8;
                    entry->unk_4.unk_1C.vy = entry->unk_4.unk_2C.vy;
                    entry->unk_4.unk_C.vy = entry->unk_4.unk_2C.vy + n * ( i + 1 );

                    n = ( rand() & 0xF ) << 8;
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

/*
================
func_8017D3CC

Starts effect 0x62D: four entries of kinds 0x4A..0x4D at pos, turning one way and the other;
the effect's timer 8
================
*/
s32 func_8017D3CC( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = i + 0x4A;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 4 - i;
        if ( i & 1 ) {
            entries[i].unk_4.unk_8 = 0x10;
        } else {
            entries[i].unk_4.unk_8 = -0x10;
        }
        entries[i].unk_4.unk_0 = 0;
    }
    id = func_800A1C6C( ctx, 0x62D, 4, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D49C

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
s32 func_8017D49C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
