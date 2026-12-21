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
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;
    s32               j;

    D_8017D954 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D8E4[D_8017D954][0], 4 );
        func_8017C514( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 ) {
            if ( obj->anim.frame == 1 ) {
                func_8017C594( ctx, obj );
            } else if ( obj->anim.frame >= 8 ) {
                if ( obj->anim.frame < 17 ) {
                    obj->view.trans.vz -= 5;
                } else {
                    if ( obj->anim.frame == 17 ) {
                        func_8017CE58( ctx, &obj->view.trans );
                    }
                    obj->view.trans.vz += 50;
                }
            }
        }
    case 4:
        if ( unit->step == 4 && obj->anim.frame == 10 ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            if ( !D_8017D954 ) {
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    // RULE-EXCEPTION: R30, k holds the group index here and the animation row
                    // below, as in cdgd09's handler
                    k = ctx->groups.ids[i];
                    group = &ctx->groups.group[k];
                    for ( j = 0; j < group->count; j++ ) {
                        func_8017D0EC( ctx, unit, &ctx->groups.group[k].unit[group->ids[j]],
                                       &obj->view.trans );
                    }
                }
            } else {
                group = &ctx->groups.group[ctx->groups.ids[0]];
                func_8017C678( ctx, unit, &group->unit[group->ids[0]] );
                func_8017C608( ctx, obj );
            }
        }
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D8E4[D_8017D954][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            func_8002DC34( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !func_8002DCCC() ) {
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017D904[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D904[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D904[k][i] ) {
                    Snd_Play( D_8017D904[k][0] );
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
void func_8017C514( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x2AC00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x10000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0xAA00;
    ctx->cam.moves[CAM_EYE].to.vx = -0x5C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x10000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xAA00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = ((obj->view.trans.vx + 0x20) << 8);
    ctx->cam.moves[CAM_AT].pos.vy = (( obj->view.trans.vy - 0x92 ) << 8);
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C594

Sets up the camera moves
================
*/
void func_8017C594( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x4E400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xC200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x2E000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x12000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9200;
    ctx->cam.moves[CAM_AT].to.vz = -0xFA00;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C608

Sets up the camera moves
================
*/
void func_8017C608( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x50400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x1F200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x21000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x23000;
    ctx->cam.moves[CAM_AT].to.vy = -0xE00;
    ctx->cam.moves[CAM_AT].to.vz = -0xAA00;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C678

Starts effect 0x602 on target: one entry at its place plus its offset, with x and y
then cleared, 16 frames left
================
*/
s32 func_8017C678( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, 0x602, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
    }
    return 0;
}

/*
================
func_8017C770

Effect handler: while its timer runs, on every fourth frame starts func_8017C8C8 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then it starts func_8017C980 at that start, and the record ends and takes one from
btlEffectsLeft
================
*/
void func_8017C770( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 3 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            func_8017C8C8( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        func_8017C980( ctx, &move->from );
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
func_8017C8C8

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C8C8( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x45;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.left = 1;
        entries[i].move.ease = 0x40;
        entries[i].move.frames = -1;
    }
    id = Btl_StartUpperEffect( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017C980

Starts effect 0x603: 1 entry
================
*/
s32 func_8017C980( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x43;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.left = 2;
        entries[i].move.ease = 0;
        entries[i].move.frames = 4;
    }
    id = Btl_StartUpperEffect( ctx, 0x603, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 4;
    }
    return 0;
}

/*
================
func_8017CA30

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flag 0x1) at its place at scale 0, coloured by row unk_4.unk_0 of D_8017D934
(a random row when it is negative) times the record's unk_6, which becomes the entry's count.
Steps 2 and 3: each model turns by unk_4.unk_8, widens by unk_4.unk_4 << 8 and grows by 0x100;
its count and its lit colours move by unk_6. In step 2 a count reaching 0x80 holds the colours
at 0x80; in step 3 a count reaching 0 drops the model. When nothing is left step 2 moves on to
step 3 with unk_6 negated, and step 3 ends the record and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CA30( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     c;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->flags |= 0x8;
                c = move->frames;
                if ( c < 0 ) {
                    c = rand() & 7;
                }
                model->unk_6C[0] = D_8017D934[c].r * rec->timer;
                model->unk_6C[1] = D_8017D934[c].g * rec->timer;
                model->unk_6C[2] = D_8017D934[c].b * rec->timer;
                move->frames = rec->timer;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                model->view.rot.vy += move->ease;
                model->view.scale.vx += move->left << 8;
                model->view.scale.vy += 0x100;
                model->view.scale.vz += move->left << 8;
                move->frames += rec->timer;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += rec->timer;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] += rec->timer;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] += rec->timer;
                }
                model->flags |= 0x8;
                if ( rec->step == 2 ) {
                    if ( move->frames >= 0x80 ) {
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
                } else if ( rec->step == 3 ) {
                    if ( move->frames <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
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
s32 func_8017CE58( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0;
        entries[i].move.from.vx = pos->vx + 0xB400;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz + i * 0x1E00 - 0x1D600;
        entries[i].move.left = i;
    }
    Btl_StartUpperEffect( ctx, 0x604, 8, entries );
    return 0;
}

/*
================
func_8017CEE8

Effect handler. Step 1: places each entry's model, turned half a turn, at full size. Step 2:
each model waits out its frames, is shown when they run out, then shrinks by 0x100 a frame
until it is gone and is dropped; the record ends when no entry is left, and takes one from
btlEffectsLeft
================
*/
void func_8017CEE8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.rot.vy = 0x800;
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x1000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    live++;
                    if ( --move->left != 0 ) {
                        continue;
                    }
                    model->flags |= 0x1;
                }
                model->view.scale.vx -= 0x100;
                model->view.scale.vy -= 0x100;
                model->view.scale.vz -= 0x100;
                if ( model->view.scale.vz <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017D0EC

Starts effect 0x62A from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017D0EC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 2;
            entries[i].unk_1 = 0x62;
            entries[i].move.from = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
            entries[i].move.from.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
            entries[i].move.from.vy += ( ( rand() & 0x7F ) - 0xCF ) << 8;
            entries[i].move.from.vz = ( pos->vz - 0x190 ) << 8;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.to.vz += ( rand() & 0x1FF ) << 8;
            entries[i].move.left = 0x12;
            entries[i].move.frames = 0x12;
            entries[i].move.ease = j * 8 + i;
        }
        id = Btl_StartUpperEffect( ctx, 0x62A, 8, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017D2C8

Effect handler. Step 1: the record moves on and each entry with a model places it
(Btl_SetModel) at full size, turned a quarter (0x400) about z, flag 0x4, colour slot 6.
Step 2: an entry whose delay unk_4.unk_8 runs turns its model on (flag 0x1) when the delay
runs out; any other steps its move, and on every other frame starts func_8017D57C from its
place to the model's unk_4.unk_1C; once its frames run out the model goes. When nothing is
left the record ends, takes one from btlEffectsLeft and hits the record's target (Btl_StartBurst)
================
*/
void func_8017D2C8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = 0x1000;
                model->view.scale.vy = 0x1000;
                model->view.scale.vz = 0x1000;
                model->view.rot.vz += 0x400;
                model->flags |= 0x4;
                model->unk_2 = 6;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 ) {
                        model->flags |= 0x1;
                    }
                    live++;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    if ( move->left != 0 ) {
                        live++;
                        if ( !( move->left & 1 ) ) {
                            func_8017D57C( ctx, &move->pos, &model->view.scale );
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 2, 7, 0x91, 0x88 );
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
s32 func_8017D57C( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].flags = 2;
            entries[i].unk_1 = 0x62;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy;
            entries[i].move.from.vz = pos->vz;
            entries[i].move.to.vx = dest->vx;
            entries[i].move.to.vy = dest->vy;
            entries[i].move.to.vz = dest->vz;
        }
        Btl_StartUpperEffect( ctx, 0x62B, 1, entries );
    }
    return 0;
}

/*
================
func_8017D66C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4 and 0x8) at its place with the entry's scale unk_4.unk_1C,
turned a quarter (0x400) about z, colour slot 6 or 7 at random and grey 0x20. Step 2: each
model fades by 8 a frame and is dropped once its colour is gone; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void func_8017D66C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = entry->move.to.vx;
                model->view.scale.vy = entry->move.to.vy;
                model->view.scale.vz = entry->move.to.vz;
                model->view.rot.vz += 0x400;
                model->flags |= 0x4 | 0x8;
                model->unk_2 = ( rand() & 1 ) ? 6 : 7;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x20;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->unk_6C[0] -= 8;
                model->unk_6C[1] -= 8;
                model->unk_6C[2] -= 8;
                if ( model->unk_6C[0] != 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
