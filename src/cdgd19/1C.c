// 1C.c -- BIN\CDGD.BIN entry 19, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd19/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D8E4, step 1 grows it to 0x1000; at step 3 the
model moves back from frame 8 and forward from frame 17 (with func_8017CE58 there), and the
camera turns on frame 1; step 4 on frame 10 flashes the screen and starts the effect of the
kind (D_8017D954): on every unit of every group, or on the first unit of the side; steps 2-4
play the animations of the table one after the other, step 5 fades to white once no effect is
left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D904 row on its cue frames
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

    D_8017D954 = unit->unk_128->unk_1 >= 21;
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
        func_8006DCA0( ctx, 0xB, D_8017D8E4[D_8017D954][0], 4 );
        func_8017C514( ctx, obj );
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
    case 3:
        if ( unit->unk_18D == 3 ) {
            if ( obj->unk_A38.unk_14 == 1 ) {
                func_8017C594( ctx, obj );
            } else if ( obj->unk_A38.unk_14 >= 8 ) {
                if ( obj->unk_A38.unk_14 < 17 ) {
                    obj->unk_0.unk_C.vz -= 5;
                } else {
                    if ( obj->unk_A38.unk_14 == 17 ) {
                        func_8017CE58( ctx, &obj->unk_0.unk_C );
                    }
                    obj->unk_0.unk_C.vz += 50;
                }
            }
        }
    case 4:
        if ( unit->unk_18D == 4 && obj->unk_A38.unk_14 == 10 ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            if ( !D_8017D954 ) {
                for ( i = 0; i < ctx->unk_50; i++ ) {
                    // RULE-EXCEPTION: R30, k holds the group index here and the animation row
                    // below, as in cdgd09's handler
                    k = ctx->unk_54[i];
                    group = &ctx->unk_64[k];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        func_8017D0EC( ctx, unit, &ctx->unk_64[k].unk_1C[group->unk_C[j]],
                                       &obj->unk_0.unk_C );
                    }
                }
            } else {
                group = &ctx->unk_64[ctx->unk_54[0]];
                func_8017C678( ctx, unit, &group->unk_1C[group->unk_C[0]] );
                func_8017C608( ctx, obj );
            }
        }
        if ( obj->unk_A38.unk_C & 0x1 ) {
            anim = D_8017D8E4[D_8017D954][unit->unk_18D - 1];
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
        if ( k >= 0 && D_8017D904[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D904[k][i] < 0 ) {
                    break;
                }
                if ( obj->unk_A38.unk_14 == D_8017D904[k][i] ) {
                    func_800641E0( D_8017D904[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C514

Sets up the camera moves
================
*/
void func_8017C514( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_2C.vx = -0x2AC00;
    ctx->unk_7024.unk_24[0].unk_2C.vy = -0x10000;
    ctx->unk_7024.unk_24[0].unk_2C.vz = 0xAA00;
    ctx->unk_7024.unk_24[0].unk_1C.vx = -0x5C00;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x10000;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0xAA00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_2C.vx = ((obj->unk_0.unk_C.vx + 0x20) << 8);
    ctx->unk_7024.unk_24[1].unk_2C.vy = (( obj->unk_0.unk_C.vy - 0x92 ) << 8);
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
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x4E400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0xC200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x2E000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x12000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x9200;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xFA00;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C608

Sets up the camera moves
================
*/
void func_8017C608( UnkCtx_80071C48 *ctx, UnkObj_8008E14C *obj )
{
    ctx->unk_7024.unk_24[0].unk_1C.vx = 0x50400;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x1F200;
    ctx->unk_7024.unk_24[0].unk_1C.vz = 0x21000;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C.vx = -0x23000;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0xE00;
    ctx->unk_7024.unk_24[1].unk_1C.vz = -0xAA00;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8017C678

Starts effect 0x602 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C678( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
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
    id = func_800A1C6C( ctx, 0x602, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 0x3C;
    }
    return 0;
}

/*
================
func_8017C770

Effect handler: while its timer runs, on every fourth frame starts func_8017C8C8 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then it starts func_8017C980 at that start, and the record ends and takes one from
D_800D3034
================
*/
void func_8017C770( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    UnkEffectEntry_80087A74 entry;
    UnkMove_8006C250 *move = &rec->unk_8[0].unk_4;
    s32 d;

    if ( rec->unk_6 != 0 ) {
        if ( !( rec->unk_6 & 3 ) ) {
            move->unk_2C.vx = move->unk_C.vx + ( ( rand() % move->unk_4 - move->unk_4 / 2 ) << 8 );
            d = rand() % move->unk_4 - move->unk_4 / 2;
            move->unk_2C.vy = move->unk_C.vy;
            move->unk_2C.vz = move->unk_C.vz + ( d << 8 );
            func_8017C8C8( ctx, &move->unk_2C );
            move->unk_4 += 0x20;
        }
        rec->unk_6--;
    } else {
        func_8017C980( ctx, &move->unk_C );
        rec->unk_0 = 0;
        D_800D3034--;
    }
}

/*
================
func_8017C8C8

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C8C8( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x45;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 1;
        entries[i].unk_4.unk_8 = 0x40;
        entries[i].unk_4.unk_0 = -1;
    }
    id = func_800A1C6C( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 8;
    }
    return 0;
}

/*
================
func_8017C980

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C980( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    UnkEffect_800877E8 *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0x43;
        entries[i].unk_4.unk_C.vx = pos->vx;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz;
        entries[i].unk_4.unk_4 = 2;
        entries[i].unk_4.unk_8 = 0;
        entries[i].unk_4.unk_0 = 4;
    }
    id = func_800A1C6C( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &D_800D2CDC[id];
        effect->unk_6 = 4;
    }
    return 0;
}

/*
================
func_8017CA30

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flag 0x1) at its place at scale 0, coloured by row unk_4.unk_0 of D_8017D934
(a random row when it is negative) times the record's unk_6, which becomes the entry's count.
Steps 2 and 3: each model turns by unk_4.unk_8, widens by unk_4.unk_4 << 8 and grows by 0x100;
its count and its lit colours move by unk_6. In step 2 a count reaching 0x80 holds the colours
at 0x80; in step 3 a count reaching 0 drops the model. When nothing is left step 2 moves on to
step 3 with unk_6 negated, and step 3 ends the record and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CA30( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     c;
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
                c = move->unk_0;
                if ( c < 0 ) {
                    c = rand() & 7;
                }
                model->unk_6C[0] = D_8017D934[c].r * rec->unk_6;
                model->unk_6C[1] = D_8017D934[c].g * rec->unk_6;
                model->unk_6C[2] = D_8017D934[c].b * rec->unk_6;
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
                model->unk_4.unk_1C.vx += move->unk_4 << 8;
                model->unk_4.unk_1C.vy += 0x100;
                model->unk_4.unk_1C.vz += move->unk_4 << 8;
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

/*
================
func_8017CE58

Starts effect 0x604: 8 entries
================
*/
s32 func_8017CE58( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    UnkEffectEntry_80087A74 entries[16];
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        entries[i].unk_0 = 2;
        entries[i].unk_1 = 0;
        entries[i].unk_4.unk_C.vx = pos->vx + 0xB400;
        entries[i].unk_4.unk_C.vy = pos->vy;
        entries[i].unk_4.unk_C.vz = pos->vz + i * 0x1E00 - 0x1D600;
        entries[i].unk_4.unk_4 = i;
    }
    func_800A1C6C( ctx, 0x604, 8, entries );
    return 0;
}

INCLUDE_ASM("asm/cdgd19/nonmatchings/1C", func_8017CEE8);
#ifdef NON_MATCHING
/*
================
func_8017CEE8

Effect handler. Step 1: places each entry's model, turned half a turn, at full size. Step 2:
each model waits out its frames, is shown when they run out, then shrinks by 0x100 a frame
until it is gone and is dropped; the record ends when no entry is left, and takes one from
D_800D3034
NON_MATCHING: group B (unused stack), the 0x50 family: retail keeps model and obj at sp+0x60
with 0x50 bytes of locals below them that nothing reads (as cdgd06 func_8017D0B4). The body is
not exact yet either: retail shares step 2's shrink tail between the two arms (0x204 bytes,
this spelling 0x24C)
================
*/
void func_8017CEE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_4.vy = 0x800;
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x1000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                if ( entry->unk_4.unk_4 != 0 ) {
                    live++;
                    entry->unk_4.unk_4--;
                    if ( entry->unk_4.unk_4 == 0 ) {
                        model->unk_1 |= 0x1;
                        model->unk_4.unk_1C.vx -= 0x100;
                        model->unk_4.unk_1C.vz -= 0x100;
                        model->unk_4.unk_1C.vy -= 0x100;
                        if ( model->unk_4.unk_1C.vz <= 0 ) {
                            entry->unk_0 &= ~0x1;
                            model->unk_0 = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    model->unk_4.unk_1C.vx -= 0x100;
                    model->unk_4.unk_1C.vz -= 0x100;
                    model->unk_4.unk_1C.vy -= 0x100;
                    if ( model->unk_4.unk_1C.vz <= 0 ) {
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
        break;
    }
}
#endif

/*
================
func_8017D0EC

Starts effect 0x62A from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017D0EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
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
        id = func_800A1C6C( ctx, 0x62A, 8, entries );
        if ( id >= 0 ) {
            D_8012D3F0[id].unk_0 = unit;
            D_8012D3F0[id].unk_4 = target;
        }
    }
    return 0;
}

/*
================
func_8017D2C8

Effect handler. Step 1: the record moves on and each entry with a model places it
(func_80078A7C) at full size, turned a quarter (0x400) about z, flag 0x4, colour slot 6.
Step 2: an entry whose delay unk_4.unk_8 runs turns its model on (flag 0x1) when the delay
runs out; any other steps its move, and on every other frame starts func_8017D57C from its
place to the model's unk_4.unk_1C; once its frames run out the model goes. When nothing is
left the record ends, takes one from D_800D3034 and hits the record's target (func_800A2194)
================
*/
void func_8017D2C8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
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
                func_8006CF9C( move, &model->unk_4 );
                model->unk_4.unk_1C.vx = 0x1000;
                model->unk_4.unk_1C.vy = 0x1000;
                model->unk_4.unk_1C.vz = 0x1000;
                model->unk_4.unk_4.vz += 0x400;
                model->unk_1 |= 0x4;
                model->unk_2 = 6;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( entry->unk_0 & 0x1 ) {
                if ( entry->unk_4.unk_8 != 0 ) {
                    if ( --entry->unk_4.unk_8 == 0 ) {
                        model->unk_1 |= 0x1;
                    }
                    live++;
                } else if ( func_800A1778( entry, &model, &obj ) ) {
                    move = &entry->unk_4;
                    func_8006C250( move );
                    func_8006CF9C( move, &model->unk_4 );
                    if ( move->unk_4 != 0 ) {
                        live++;
                        if ( !( move->unk_4 & 1 ) ) {
                            func_8017D57C( ctx, &move->unk_2C, &model->unk_4.unk_1C );
                        }
                    } else {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A2194( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 0x10, 2, 7, 0x91, 0x88 );
        }
        break;
    }
}

/*
================
func_8017D57C

Starts effect 0x62B: one entry of kind 0x62 from pos to dest
================
*/
s32 func_8017D57C( UnkCtx_80071C48 *ctx, VECTOR *pos, VECTOR *dest )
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
        func_800A1C6C( ctx, 0x62B, 1, entries );
    }
    return 0;
}

/*
================
func_8017D66C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4 and 0x8) at its place with the entry's scale unk_4.unk_1C,
turned a quarter (0x400) about z, colour slot 6 or 7 at random and grey 0x20. Step 2: each
model fades by 8 a frame and is dropped once its colour is gone; the record ends when no entry
is left, and takes one from D_800D3034
================
*/
void func_8017D66C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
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
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_4.unk_1C.vx = entry->unk_4.unk_1C.vx;
                model->unk_4.unk_1C.vy = entry->unk_4.unk_1C.vy;
                model->unk_4.unk_1C.vz = entry->unk_4.unk_1C.vz;
                model->unk_4.unk_4.vz += 0x400;
                model->unk_1 |= 0x4 | 0x8;
                model->unk_2 = ( rand() & 1 ) ? 6 : 7;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x20;
            }
        }
        break;
    case 2:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_6C[0] -= 8;
                model->unk_6C[1] -= 8;
                model->unk_6C[2] -= 8;
                if ( model->unk_6C[0] != 0 ) {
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
