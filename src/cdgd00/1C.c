// 1C.c -- BIN\CDGD.BIN entry 0, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#define FUNC_80079FA8_UNPROTOTYPED   // see the call below (BUG, R25)

#include "common.h"
#include "cdgd00/1C.h"

#include <rand.h>

INCLUDE_ASM("asm/cdgd00/nonmatchings/1C", func_8017C01C);
#ifdef NON_MATCHING
/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd10's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D5B0, step 1 grows it to 0x1000, step 2 at frame
30 of its animation sets the camera, fades the colour back, turns the view and starts
func_8017CE18 at the model; steps 2-4 play the animations of the table one after the other,
step 5 fades to white once no effect is left, step 6 waits for the fade and returns 1. Each
frame plays the sound of D_8017D5D0's first row on its cue frames
NON_MATCHING: two walls left (lane ovl-18). (1) Frame: retail's is 0x60, this 0x48; the 0x18
bytes above pos that nothing reads are not one type (make eucheck: source, gap 28 in US and EU),
so no B3 local, nor an array (decision Q); a VECTOR plus a RECT there closes the frame (probe
only). (2) With that frame
the only difference is ctx and obj swapped between s0 and s1. The tail is exact with the
template's row variable k (cdgd10/cdgd20 read it from obj->unk_A38.unk_18; here it is 0); a
constant [0] index lets cse keep the table's address in a register. The &pos call is proven
(see func_8017C960 in cdgd20)
================
*/
s32 func_8017C01C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    VECTOR pos;
    s32    done;
    s32    anim;
    s32    k;
    s32    i;

    D_8017D600 = unit->unk_128->unk_1 >= 21;
    done = 0;
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8006D258( 1, 0xB, ctx );
        obj->unk_0.unk_C.vx = 0;
        obj->unk_0.unk_C.vy = 0;
        obj->unk_0.unk_C.vz = -0xC8;
        obj->unk_0.unk_1C.vx = 0;
        obj->unk_0.unk_1C.vy = 0;
        obj->unk_0.unk_1C.vz = 0;
        func_8006DCA0( ctx, 0xB, D_8017D5B0[D_8017D600][0], 4 );
        func_8017C370( ctx, obj );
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
        if ( obj->unk_A38.unk_14 == 30 ) {
            func_8017C428( ctx, obj );
            func_80088728( ctx, 0, 0, 0, 0x20, 0 );
            setVector( &pos, 0, 0x3E8, 0 );
            // BUG: passes &pos where func_80079FA8 (6824C) takes the VECTOR by value (as cdgd20's
            // func_8017C960). RULE-EXCEPTION: R25, called without 6824C's prototype
            func_80079FA8( ctx, &pos );
            setVector( &pos, 0, 0x7D0, 0 );
            func_8007A148( ctx, &ctx->unk_6EE4.unk_14.unk_2C, &pos, 0x10 );
            func_8017CE18( ctx, &obj->unk_0.unk_C );
        }
    case 3:
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D5B0[D_8017D600][unit->unk_18D - 1];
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
    k = 0;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017D5D0[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D5D0[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D5D0[k][i] ) {
                    func_800641E0( D_8017D5D0[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}
#endif

/*
================
func_8017C370

Sets up the camera moves
================
*/
void func_8017C370( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = ((obj->unk_0.unk_C.vx + 0x16C) << 8);
    ctx->unk_7024.unk_24[0].unk_2C.vy = (( obj->unk_0.unk_C.vy - 0xAA ) << 8);
    ctx->unk_7024.unk_24[0].unk_2C.vz = ((obj->unk_0.unk_C.vz + 0x270) << 8);
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_24[1].unk_2C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vy = obj->unk_0.unk_C.vy << 8;
    ctx->unk_7024.unk_24[1].unk_2C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vx = obj->unk_0.unk_C.vx << 8;
    ctx->unk_7024.unk_24[1].unk_1C.vy = (( obj->unk_0.unk_C.vy - 0xAA ) << 8);
    ctx->unk_7024.unk_24[1].unk_1C.vz = obj->unk_0.unk_C.vz << 8;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C428

Sets up the camera moves
================
*/
// obj is not read (func_8017C01C passes it, as the other guardians' camera setups that read it)
void func_8017C428( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x7D000;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x67200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x96000;
    ctx->unk_7024.unk_24[0].unk_0 = 128;
    ctx->unk_7024.unk_24[0].unk_4 = 128;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8017C468

Starts effect 0x5DC: four entries of kind 1 at random places ahead, each moving 0x60000 in z
over 16 frames
================
*/
s32 func_8017C468( UnkCtx_80071C48 *ctx )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 4; i++ ) {
            entries[i].unk_0 = 2;
            entries[i].unk_1 = 1;
            entries[i].unk_4.unk_C.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].unk_4.unk_C.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].unk_4.unk_C.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].unk_4.unk_1C.vx = entries[i].unk_4.unk_C.vx;
            entries[i].unk_4.unk_1C.vy = 0;
            entries[i].unk_4.unk_1C.vz = entries[i].unk_4.unk_C.vz + 0x60000;
            entries[i].unk_4.unk_4 = 0x10;
            entries[i].unk_4.unk_0 = 0x10;
            entries[i].unk_4.unk_8 = i * 4 + j * 2;
        }
        func_800A1C6C( ctx, 0x5DC, 4, entries );
    }
    return 0;
}

/*
================
func_8017C580

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1 and 0x8) at its place at size 0x4000, turned at random (the same angle
about all three axes), grey 4; the colour D_8017D604 starts at 0x1000. Step 2: each entry counts
down its delay unk_4.unk_8, then steps its move, turns by 0x80 a frame and brightens by 4 up to
0x80; once its frames run out the model goes and the entry starts func_8017C938 (delay 7) there.
Each frame of step 2 raises the colour by 0x80 up to 0x4000 and sets it (func_80088870); when
nothing is left the record ends and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C580( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x4000;
                model->unk_4.unk_4.vx = model->unk_4.unk_4.vy = model->unk_4.unk_4.vz =
                    rand() & 0xFFF;
                model->unk_1 |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 4;
            }
        }
        D_8017D604.vx = D_8017D604.vy = D_8017D604.vz = 0x1000;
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
                        func_8017C938( ctx, move->unk_2C.vx, move->unk_2C.vy, move->unk_2C.vz, 7 );
                    }
                }
            }
        }
        if ( D_8017D604.vx < 0x4000 ) {
            D_8017D604.vx += 0x80;
            D_8017D604.vy += 0x80;
            D_8017D604.vz += 0x80;
        }
        func_80088870( ctx, D_8017D604.vx, D_8017D604.vy, D_8017D604.vz, 0, 0, 2 );
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}

/*
================
func_8017C938

Starts effect 0x5DD: 10 entries
================
*/
void func_8017C938( UnkCtx_80071C48 *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    for ( i = 0; i < 2; i++ ) {
        id = func_800A1C6C( ctx, 0x5DD, 10, entries );
        if ( id >= 0 ) {
            effect = &D_800D2CDC[id];
            effect->unk_6 = i * 5;
        }
    }
}

/*
================
func_8017CA00

Effect handler: waits out the record's timer, then shows the model of each entry in use at
full scale and a random turn, spread around the first entry's place, as a 20-frame move. After
that it spins the models a little faster each frame and shrinks them to nothing over 20 frames;
the record ends when no model is left, and takes one from D_800D3034
================
*/
void func_8017CA00( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
func_8017CE18

Starts effect 0x615: 1 entry
================
*/
s32 func_8017CE18( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx << 8;
        entries[i].unk_4.unk_C.vy = pos->vy << 8;
        entries[i].unk_4.unk_C.vz = pos->vz << 8;
        entries[i].unk_4.unk_4 = 16;
    }
    id = func_800A1C6C( ctx, 0x615, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 120;
    }
    return 0;
}

/*
================
func_8017CEC4

Starts effect 0x65 4 time(s), four frames apart: 4 entries of kind 0x7F at pos
================
*/
s32 func_8017CEC4( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].unk_0 = 0;
        entries[i].unk_1 = 0x7F;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
    }
    for ( i = 0; i < 4; i++ ) {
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
func_8017CFB4

Effect handler: while its timer runs, on every other frame starts func_8017CEC4 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x10), and on every eighth frame func_8017D140 at that start and, with D_8017D600 set,
func_8017C468; then the record ends and takes one from D_800D3034
================
*/
void func_8017CFB4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    UnkEffectEntry_80087A74 entry;
    UnkMove_8006C250 *move;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 1 ) ) {
            move = &rec->unk_8[0].unk_4;
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017CEC4( ctx, &move->unk_2C );
            if ( !( rec->unk_6 & 7 ) ) {
                func_8017D140( ctx, &move->unk_C );
                if ( D_8017D600 ) {
                    func_8017C468( ctx );
                }
            }
            move->unk_4 += 0x10;
        }
        rec->unk_6--;
    } else {
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_8017D140

Starts effect 0x616: 1 entry
================
*/
s32 func_8017D140( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = 0;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x616, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017D1EC

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale 0, grey 8, and gives the entry the record's
unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8, widens by unk_4.unk_4 << 10
and grows by 0x200; its count and its lit colours move by unk_6. In step 2 a count reaching 0x80
holds the colours at 0x80; in step 3 a count reaching 0 drops the model. When nothing is left
step 2 moves on to step 3 with unk_6 negated, and step 3 ends the record and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D1EC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                model->unk_4.unk_1C.vx = 0;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vz = 0;
                model->unk_1 |= 0x8;
                model->unk_6C[0] = 8;
                model->unk_6C[1] = 8;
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
