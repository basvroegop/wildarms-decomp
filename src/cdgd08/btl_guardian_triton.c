// btl_guardian_triton.c -- the attack of Lucadia, the Guardian of the Triton Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 8, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd08/btl_guardian_triton.h"

/* ===== The command ===== */

/*
================
Btl_RunLucadiaCmd

The command of Lucadia, the Guardian of the Triton Rune (guardianCmds[8]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. It comes in with a
ripple. Its attack: a blast at the first enemy; as the High Guardian a surge from behind it over the
field. Step 0 loads the Guardian (model 0xB) at full size, plays its first animation of
guardianAnims and starts Btl_SpawnRipple at its place, step 1 waits for frame 70 (camera moves on 30
and 70), step 2 starts on frame 130 the attack (by highGuardian) on the first enemy, steps 2-4 play
the animations of the table one after the other, step 5 fades to white once no effect is left, step
6 waits for the fade and returns 1. Each frame plays the sound of the animation it is in on its cue
frames (guardianSounds)
================
*/
s32 Btl_RunLucadiaCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32        done;
    s32        anim;
    s32        k;
    s32        i;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0x1000;
        obj->view.scale.vy = 0x1000;
        obj->view.scale.vz = 0x1000;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        Btl_CamEnter( ctx, obj );
        Btl_SpawnRipple( ctx, unit, NULL, &obj->view.trans );
        break;
    case 1:
        if ( obj->anim.frame == 30 ) {
            Btl_CamAbove( ctx, obj );
        } else if ( obj->anim.frame == 70 ) {
            unit->step++;
            Btl_CamBelow( ctx, obj );
        }
        break;
    case 2:
        if ( obj->anim.frame == 130 ) {
            unit->step++;
            if ( !highGuardian ) {
                Btl_CamAttack( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnBlast( ctx, unit, &group->unit[group->ids[0]] );
            } else {
                Btl_CamAttackHigh( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnSurge( ctx, unit, &group->unit[group->ids[0]], &obj->view.trans );
            }
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = guardianAnims[highGuardian][unit->step - 1];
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
            Gfx_SetFade( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !Gfx_IsFading() ) {
            Btl_ReturnLightColor( ctx, 0, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && guardianSounds[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( guardianSounds[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == guardianSounds[k][i] ) {
                    Snd_Play( guardianSounds[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/* ===== The camera ===== */

/*
================
Btl_CamEnter

The camera as the Guardian comes in (step 0): the eye stands still and the target stays on the
Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0xFA00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x4600;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x3E800;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0xE6 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAbove

The camera on frame 30 of the entrance (step 1): the eye stands still
================
*/
void Btl_CamAbove( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0xFA00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x9C400;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x3E800;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
}

/*
================
Btl_CamBelow

The camera on frame 70 of the entrance (the end of step 1): the eye stands still and the target
stays on the Guardian
================
*/
void Btl_CamBelow( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x2EA00;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x35C00;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x1C800;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x166 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye swings to its place in 32 frames and the target stays where
it is put
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x25800;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x1F400;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x29800;
    ctx->cam.moves[CAM_EYE].to.vy = -0x48400;
    ctx->cam.moves[CAM_EYE].to.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = 0;
    ctx->cam.moves[CAM_AT].pos.vz = 0xFA00;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye stands still and the target stays on
the Guardian
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x1400;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x4B000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x1C2 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/* ===== The ripple ===== */

/*
================
Btl_SpawnRipple

Starts FXKIND_RIPPLE: one model (1) at pos (in whole units)
================
*/
s32 Btl_SpawnRipple( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 1;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = pos->vy << 8;
        entries[i].move.from.vz = pos->vz << 8;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_RIPPLE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
Btl_EffectRipple

The handler of FXKIND_RIPPLE: a flat model that widens on the ground and fades. Shows the model of
each entry in use at height 0 and the record's colour; then widens the models (0x400 a frame) and
turns them by 0x40, each after its delay move.frames, moving all but the first back, and fades their
colours by the record's timer: up to 0x80 while they grow in height by 0x155 (step 2), then, with
the step negated, down to 0 while they shrink again (step 3), when the record ends and takes one
from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectRipple( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlMove_t        *move;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy = 0;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= MDLF_COLOR;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x40;
                model->view.scale.vx += 0x400;
                model->view.scale.vz += 0x400;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= MDLF_SHOWN;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    if ( model->color[0] != 0 ) {
                        model->color[0] += rec->timer;
                    }
                    if ( model->color[1] != 0 ) {
                        model->color[1] += rec->timer;
                    }
                    if ( model->color[2] != 0 ) {
                        model->color[2] += rec->timer;
                    }
                    model->flags |= MDLF_COLOR;
                    if ( rec->step == 2 ) {
                        model->view.scale.vy += 0x155;
                        if ( model->color[0] >= 0x80 ) {
                            model->color[0] = model->color[1] = model->color[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        model->view.scale.vy -= 0x155;
                        if ( model->color[0] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->color[0] = model->color[1] = model->color[2] = 0;
                        } else {
                            live++;
                        }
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

/* ===== The blast ===== */

/*
================
Btl_SpawnBlast

Starts FXKIND_BLAST: one model (2) at target's place on the ground, x cleared
================
*/
s32 Btl_SpawnBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 2;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BLAST, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 4;
    }
    return 0;
}

/*
================
Btl_EffectBlast

The handler of FXKIND_BLAST: models that grow from nothing and light up, then fade. Shows the model
of each entry in use at width 0 and the record's colour; then widens the models (0x100 a frame) and
turns them by 0x40, each after its delay move.frames, moving all but the first back, and fades their
colours by the record's timer: up to 0x80 (step 2), then, with the step negated, down to 0 (step 3,
lowering their height by 0x100 a frame while it lasts), when the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectBlast( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlMove_t        *move;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = 0;
                model->view.scale.vz = 0;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= MDLF_COLOR;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x40;
                model->view.scale.vx += 0x100;
                model->view.scale.vz += 0x100;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= MDLF_SHOWN;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    if ( model->color[0] != 0 ) {
                        model->color[0] += rec->timer;
                    }
                    if ( model->color[1] != 0 ) {
                        model->color[1] += rec->timer;
                    }
                    if ( model->color[2] != 0 ) {
                        model->color[2] += rec->timer;
                    }
                    model->flags |= MDLF_COLOR;
                    if ( rec->step == 2 ) {
                        if ( model->color[0] >= 0x80 ) {
                            model->color[0] = model->color[1] = model->color[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->view.scale.vy != 0 ) {
                            model->view.scale.vy -= 0x100;
                        }
                        if ( model->color[0] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->color[0] = model->color[1] = model->color[2] = 0;
                        } else {
                            live++;
                        }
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

/* ===== The surge ===== */

/*
================
Btl_SpawnSurge

Starts FXKIND_SURGE: one model (0) at pos (in whole units), 0x320 units back
================
*/
s32 Btl_SpawnSurge( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = pos->vy << 8;
        entries[i].move.from.vz = ( pos->vz - 0x320 ) << 8;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SURGE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 2;
    }
    return 0;
}

/*
================
Btl_EffectSurge

The handler of FXKIND_SURGE: a model as wide as the field that rises, comes forward and sinks. Shows
the model of each entry in use turned half a turn (0x800) at height and depth 0 and the record's
colour; then widens the models (0x80 wide, 0x100 deep a frame), each after its delay move.frames,
moving all but the first back, and fades their colours by the record's step timer: up to 0x80 while
they grow in height by 0x40 (step 2), then, with the step negated, down to 0 while they shrink again
(step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectSurge( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlMove_t        *move;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.rot.vy = 0x800;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= MDLF_COLOR;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.scale.vx += 0x80;
                model->view.scale.vz += 0x100;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= MDLF_SHOWN;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    if ( model->color[0] != 0 ) {
                        model->color[0] += rec->timer;
                    }
                    if ( model->color[1] != 0 ) {
                        model->color[1] += rec->timer;
                    }
                    if ( model->color[2] != 0 ) {
                        model->color[2] += rec->timer;
                    }
                    model->flags |= MDLF_COLOR;
                    if ( rec->step == 2 ) {
                        model->view.scale.vy += 0x40;
                        if ( model->color[0] >= 0x80 ) {
                            model->color[0] = model->color[1] = model->color[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        model->view.scale.vy -= 0x40;
                        if ( model->color[0] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->color[0] = model->color[1] = model->color[2] = 0;
                        } else {
                            live++;
                        }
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
