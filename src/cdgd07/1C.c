// 1C.c -- BIN\CDGD.BIN entry 7, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd07/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a guardianCmds handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D218, step 1 grows it to 0xC00, step 2 on the cue
frame of the kind (D_8017D268) fades the colour back, darkens the scene, points the view above
the model and starts the effects, steps 2-4 play the animations of the table one after the
other, step 5 fades to white 60 frames after the cue once no effect is left, step 6 waits for the fade and returns 1.
Each frame plays the sound of the loaded animation's D_8017D238 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t         *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D268 = unit->cmd->action < 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x96;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D218[D_8017D268][0], 4 );
        if ( !D_8017D268 ) {
            func_8017C578( ctx, obj );
        } else {
            func_8017C680( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0xC00 ) {
            unit->step++;
            if ( !D_8017D268 ) {
                func_8017C5BC( ctx, obj );
            } else {
                func_8017C6C4( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D268 ) {
            if ( obj->anim.frame == 35 ) {
                Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
                Btl_SetLightColor( ctx, 0x7000, 0x7000, 0x7000, 0, 0, 2 );
                Btl_SetLightColor( ctx, 0, 0, 0, 0, 0, 4 );
                ctx->light.move.pos.vx = obj->view.trans.vx << 8;
                ctx->light.move.pos.vy = ( obj->view.trans.vy + 0x1F4 ) << 8;
                ctx->light.move.pos.vz = ( obj->view.trans.vz + 0x50 ) << 8;
                D_8017D27C = 0;
                func_8017C620( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                target = &group->unit[group->ids[0]];
                func_8017CA78( ctx, unit, target );
                func_8017C728( ctx, unit, target );
            }
        } else if ( obj->anim.frame == 15 ) {
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            Btl_SetLightColor( ctx, 0x7000, 0x7000, 0x7000, 0, 0, 2 );
            Btl_SetLightColor( ctx, 0, 0, 0, 0, 0, 4 );
            ctx->light.move.pos.vx = obj->view.trans.vx << 8;
            ctx->light.move.pos.vy = ( obj->view.trans.vy + 0x1F4 ) << 8;
            ctx->light.move.pos.vz = ( obj->view.trans.vz + 0x50 ) << 8;
            D_8017D27C = 0;
            func_8017CE9C( ctx, &obj->view.trans );
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D218[D_8017D268][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( ++D_8017D27C >= 60 && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Gfx_SetFade( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !Gfx_IsFading() ) {
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017D238[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D238[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D238[k][i] ) {
                    Snd_Play( D_8017D238[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C578

Sets up the camera moves
================
*/
void func_8017C578( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x38C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xB000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x1F000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x7A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x3000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C5BC

Moves the camera eye and target over 16 frames
================
*/
void func_8017C5BC( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x21400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x4000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xB000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C620

Sets up the camera moves
================
*/
void func_8017C620( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x55800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = 0x4000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C680

Sets up the camera moves
================
*/
void func_8017C680( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x38C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xB000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x1F000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x7A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x3000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C6C4

Sets up the camera moves
================
*/
void func_8017C6C4( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x26A00;
    ctx->cam.moves[CAM_EYE].to.vz = 0x36000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xF000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C728

Starts effect 0x612 on target: one entry of kind 0 at its place plus its offset, x cleared and
y at -0x2800, 16 frames left; the effect's timer 60
================
*/
s32 func_8017C728( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = -0x2800;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, 0x612, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
    }
    return 0;
}

/*
================
func_8017C82C

Effect handler: while its timer runs, on every other frame starts func_8017C978 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then the record ends and takes one from btlEffectsLeft
================
*/
void func_8017C82C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            func_8017C978( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
func_8017C978

Starts effect 0x65: four entries at pos, the first of kind 0x8A and the others of kind 0x81
================
*/
s32 func_8017C978( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = ( i != 0 ) ? 0x81 : 0x8A;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_BURST, 4, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].flags = 0x10;
        }
    }
    return 0;
}

/*
================
func_8017CA78

Starts effect 0x61D on target: one entry of kind 0x53 at its place plus its offset, x cleared;
the effect's timer 30
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CA78( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x53;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = i * -200;
        entries[i].move.from.vx = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x61D, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x1E;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0xCC;
        effect->entries[0].move.left = 0;
    }
}

/*
================
func_8017CB88

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1 and 0x4, colour slot 3) at its place with no width or depth, at an
angle i * 0x1000 / n and the first entry's unk_4.unk_1C.vz. Then every frame each entry turns
by 0x40 and counts up its unk_4.unk_4; step 2 widens each model by 0x100 a frame while its vz
grows by 4 up to the first entry's unk_4.unk_8, step 3 waits out the record's unk_6, step 4
narrows them again and drops them once vz is down to 0. When no entry is left in a step, the
next one starts; after step 4 the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CB88( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x80 below model and obj (make eucheck: source); the starters
    // of the family (cdef01, cdef05, cdef08, cdef09, cdef11, cdef12) use entries[2].
    // R36: declared, unused
    btlEffectEntry_t entries[2];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
                model->flags |= 0x4;
                model->clutRow = 3;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x40;
                if ( rec->step == 2 ) {
                    move->to.vz += 4;
                    if ( move->to.vz < rec->entries[0].move.ease ) {
                        live++;
                        model->view.scale.vx += 0x100;
                        model->view.scale.vz += 0x100;
                    }
                } else if ( rec->step == 3 ) {
                    if ( rec->timer != 0 ) {
                        live++;
                        rec->timer--;
                    }
                } else if ( rec->step == 4 ) {
                    move->to.vz -= 4;
                    if ( move->to.vz <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                        model->view.scale.vx -= 0x100;
                        model->view.scale.vz -= 0x100;
                    }
                }
                move->left++;
            }
        }
        if ( !live ) {
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/*
================
func_8017CE9C

Starts effect 0x61E: 10 entries
================
*/
s32 func_8017CE9C( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 0x20;
        entries[i].gfxId = i;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = pos->vy << 8;
        entries[i].move.from.vz = pos->vz << 8;
        entries[i].move.frames = i * -0x199;
        entries[i].move.left = i * 3 + 1;
        entries[i].move.ease = 0x118;
    }
    Btl_StartUpperEffect( ctx, 0x61E, 10, entries );
    return 0;
}

/*
================
func_8017CF34

Effect handler. Step 1: the record moves on and each entry with an object shows it (kind unk_1,
0) on a circle around its start unk_4.unk_C: angle unk_4.unk_0, radius unk_4.unk_8 (in 1/256
units). Step 2: an entry counts down its delay unk_4.unk_4 and then shows its object again
(kind unk_1, 1); once the delay is out it keeps its place on the circle until its object's
model is done (anim.shown 0), when it goes. When nothing is left the record ends and takes
one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CF34( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of obj->unk_4. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                move = &entry->move;
                move->pos.vx = move->from.vx
                                  + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vy = move->from.vy
                                  + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vz = move->from.vz;
                Btl_PlaceView( move, &obj->view );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    live++;
                    if ( --move->left == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    }
                } else {
                    move->pos.vx = move->from.vx
                                      + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                    move->pos.vy = move->from.vy
                                      + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->anim.shown ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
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
