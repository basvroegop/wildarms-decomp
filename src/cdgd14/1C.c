// 1C.c -- BIN\CDGD.BIN entry 14, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd14/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D6BC, step 1 grows it to 0x1200, step 3 turns
the camera on frame 16 and on frame 34 starts the effect of the kind (D_8017D70C) on every unit
of every group (func_8017C63C or func_8017CE14); steps 2-4 play the animations of the table one
after the other, step 5 fades to white once no effect is left, step 6 waits for the fade and
returns 1. Each frame plays the sound of the loaded animation's D_8017D6DC row on its cue frames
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

    D_8017D70C = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0x15E;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D6BC[D_8017D70C][0], 4 );
        func_8017C4F0( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x90;
        obj->view.scale.vy += 0x90;
        obj->view.scale.vz += 0x90;
        if ( obj->view.scale.vx >= 0x1200 ) {
            unit->step++;
            func_8017C578( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 ) {
            if ( obj->anim.frame == 16 ) {
                func_8017C5DC( ctx, obj );
            } else if ( obj->anim.frame == 34 ) {
                if ( !D_8017D70C ) {
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the animation
                        // row below, as in cdgd09's handler
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            func_8017C63C( ctx, unit,
                                           &ctx->groups.group[k].unit[group->ids[j]],
                                           &obj->view.trans );
                        }
                    }
                } else {
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            func_8017CE14( ctx, unit,
                                           &ctx->groups.group[k].unit[group->ids[j]],
                                           &obj->view.trans );
                        }
                    }
                }
            }
        }
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D6BC[D_8017D70C][unit->step - 1];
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
        if ( k >= 0 && D_8017D6DC[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D6DC[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D6DC[k][i] ) {
                    Snd_Play( D_8017D6DC[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C4F0

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C4F0( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = -0x16300;
    ctx->cam.moves[CAM_EYE].to.vy = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x38400;
    ctx->cam.moves[CAM_EYE].frames = 30;
    ctx->cam.moves[CAM_EYE].left = 30;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x9C ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C578

Moves the camera eye and target over 32 frames
================
*/
void func_8017C578( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x34000;
    ctx->cam.moves[CAM_EYE].to.vy = -0xE400;
    ctx->cam.moves[CAM_EYE].to.vz = 0x46000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x12C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C5DC

Sets up the camera moves
================
*/
void func_8017C5DC( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x43C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x16200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x38000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x6400;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C63C

Starts effect 0x607 from unit to target: one entry of kind 0 from pos moved by (0, -0x2800,
-0x5000) to target's place plus its offset, over 16 frames
================
*/
s32 func_8017C63C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].flags = 2;
            entries[i].unk_1 = 0;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy - 0x2800;
            entries[i].move.from.vz = pos->vz - 0x5000;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.ease = j + i * 2;
            entries[i].move.left = 0x10;
            entries[i].move.frames = 0x10;
        }
        id = Btl_StartUpperEffect( ctx, 0x607, 1, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017C79C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flag 0x1) at its place at scale 0x400, turned at random about x, half a turn
about y and 0x400 about z. Step 2: each entry counts down its delay unk_4.unk_8, then steps its
move, grows by 0x200 and turns by 0x100 about x a frame; when its frames run out it starts
func_8017CAB8 at its place and its model lights up grey 0x80 (flag 0x8), then fades by 8 a
frame and goes. When nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017C79C( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->flags |= 0x1;
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x400;
                model->view.rot.vx = rand() & 0xFFF;
                model->view.rot.vy = 0;
                model->view.rot.vz = 0x400;
                model->view.rot.vy += 0x800;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    entry->move.ease--;
                    live++;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vx += 0x200;
                    model->view.scale.vy += 0x200;
                    model->view.scale.vz += 0x200;
                    model->view.rot.vx += 0x100;
                    if ( entry->move.left != 0 ) {
                        live++;
                    } else if ( !( model->flags & 0x8 ) ) {
                        func_8017CAB8( ctx, move->pos.vx, move->pos.vy, move->pos.vz );
                        live++;
                        model->flags |= 0x8;
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                    } else {
                        model->unk_6C[0] -= 8;
                        model->unk_6C[1] -= 8;
                        model->unk_6C[2] -= 8;
                        if ( model->unk_6C[2] != 0 ) {
                            live++;
                        } else {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        }
                    }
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
func_8017CAB8

Starts effect 0x608: 12 entries
================
*/
s32 func_8017CAB8( btlCtx_t *ctx, s32 x, s32 y, s32 z )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 0;
        if ( !( i & 3 ) ) {
            entries[i].unk_1 = 0x89;
        } else {
            entries[i].unk_1 = 0x80;
        }
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x608, 12, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017CB80

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (Btl_ScatterEntry, by i & 3), after a delay of
i * 2 + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017CB80( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     far;
    s32                     live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.from;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                far = i & 3;
                if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                    Btl_ScatterEntry( entry, pos, far, 1 );
                    entry->move.ease = i * 2 + 1;
                    entry->move.left = entry->move.frames = far ? 16 : 8;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
    } else {
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( obj->flags ) {
                        if ( !obj->anim.shown ) {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
func_8017CE14

Starts effect 0x624 from unit to target: 8 entries of kind 0x62 from target's place plus its
offset, scattered at random and at pos's depth less 0x190, to target's place a random way
further on, over 18 frames
================
*/
s32 func_8017CE14( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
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
        id = Btl_StartUpperEffect( ctx, 0x624, 8, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017CFF0

Effect handler. Step 1: the record moves on and each entry with a model places it
(Btl_SetModel) at scale (0x1000, 0x200, 0x2000), turned a quarter (0x400) about z, flag 0x4,
colour slot 6, and the colour D_8017D710 starts at 0x1000. Step 2: an entry whose delay
unk_4.unk_8 runs turns its model on (flag 0x1) when the delay runs out; any other steps its
move, narrows by 0x155 and deepens by 0x100, and on every other frame starts func_8017D354 from
its place to the model's unk_4.unk_1C; once its frames run out the model goes. Each frame of
step 2 raises the colour by 0x80 up to 0x4000 and sets it (Btl_SetLightColor). When nothing is left
the record ends, takes one from btlEffectsLeft and hits the record's target (Btl_StartBurst)
================
*/
void func_8017CFF0( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->view.scale.vy = 0x200;
                model->view.scale.vz = 0x2000;
                model->view.rot.vz += 0x400;
                model->flags |= 0x4;
                model->unk_2 = 6;
            }
        }
        D_8017D710.vx = D_8017D710.vy = D_8017D710.vz = 0x1000;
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
                    model->view.scale.vx -= 0x155;
                    model->view.scale.vz += 0x100;
                    if ( move->left != 0 ) {
                        live++;
                        if ( !( move->left & 1 ) ) {
                            func_8017D354( ctx, &move->pos, &model->view.scale );
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
            }
        }
        if ( D_8017D710.vx < 0x4000 ) {
            D_8017D710.vx += 0x80;
            D_8017D710.vy += 0x80;
            D_8017D710.vz += 0x80;
        }
        Btl_SetLightColor( ctx, D_8017D710.vx, D_8017D710.vy, D_8017D710.vz, 0, 0, 2 );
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
func_8017D354

Starts effect 0x625: one entry of kind 0x62 from pos to dest
================
*/
s32 func_8017D354( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest )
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
        Btl_StartUpperEffect( ctx, 0x625, 1, entries );
    }
    return 0;
}

/*
================
func_8017D444

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4 and 0x8) at its place with the entry's scale unk_4.unk_1C,
turned a quarter (0x400) about z, colour slot 6 or 7 at random and grey 0x40. Step 2: each
model fades by 8 a frame and is dropped once its colour is gone; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void func_8017D444( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x40;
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
