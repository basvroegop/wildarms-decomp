// btl_guardian_ice.c -- the attack of Aru Sulato, the Guardian of the Ice Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 11, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd11/btl_guardian_ice.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunAruSulatoCmd

The command of Aru Sulato, the Guardian of the Ice Rune (guardianCmds[11]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: models that fall all over the field and burst on every enemy; as the High Guardian a
freezing beam at every enemy. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first
animation of guardianAnims, step 1 grows it to 0x1000 and fades the field to black, step 2 starts
the attack (by highGuardian): the Guardian on frame 40 with Btl_SpawnBarrage, the High Guardian on
frame 85 on every enemy; steps 2-4 play the animations of the table one after the other once no
effect is left, step 5 fades to white, step 6 waits for the fade and returns 1. Each frame plays the
sound of the animation it is in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunAruSulatoCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32        done;
    s32        anim;
    s32        k;
    s32        row;
    s32        i;
    s32        j;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        Btl_CamEnter( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x80;
        obj->view.scale.vy += 0x80;
        obj->view.scale.vz += 0x80;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_CamGrown( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 40 ) {
                unit->step++;
                Btl_CamAttack( ctx, obj );
                Btl_SpawnBarrage( ctx, unit, NULL );
            }
        } else if ( obj->anim.frame == 85 ) {
            unit->step++;
            Btl_CamAttackHigh( ctx, obj );
            for ( i = 0; i < ctx->groups.count; i++ ) {
                k = ctx->groups.ids[i];
                group = &ctx->groups.group[k];
                for ( j = 0; j < group->count; j++ ) {
                    Btl_SpawnFreeze( ctx, unit, &ctx->groups.group[k].unit[group->ids[j]],
                                     &obj->view.trans );
                }
            }
        }
    case 3:
    case 4:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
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
    row = obj->anim.loaded;
    if ( row < 3 ) {
        if ( row >= 0 && guardianSounds[row][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( guardianSounds[row][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == guardianSounds[row][i] ) {
                    Snd_Play( guardianSounds[row][0] );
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 30 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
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
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye and the target move on
in 32 frames
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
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
Btl_CamAttack

The camera as the attack starts: the eye moves on in 64 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 16 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x25800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = 0;
    ctx->cam.moves[CAM_AT].to.vz = 0xFA00;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== Fall ===== */

/*
================
Btl_SpawnFall

Starts FXKIND_FALL for unit on target: eight models (0x93) from random points high over the back of
the field, that come down 0x600 units further forward in 8 to 15 frames
================
*/
s32 Btl_SpawnFall( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 0;
            entries[i].gfxId = 0x93;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x60000;
            entries[i].move.frames = entries[i].move.left = ( rand() & 7 ) + 8;
            entries[i].move.ease = j * 16 + i;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_FALL, 8, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectFall

The handler of FXKIND_FALL: models that come down on the field one after the other. Step 1: the
record moves on; each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_COLOR) at
its place at size 0x4000 (0x6000 with highGuardian), turned at random (the same angle about all
three axes), grey 4; an entry with an object places it at scale 0. The colour lightColor starts at
0x1000. Step 2: an entry counts down its delay move.ease, and an object shows (animation gfxId,
shown 1) when it runs out; then each entry steps its move: a model turns by 0x80 a frame and
brightens by 4 up to 0x80, an object grows by 0x400 a frame up to 0x4000; either goes when its
frames run out. Each frame of step 2 raises lightColor by 0x80 up to 0x4000 and sets it
(Btl_SetLightColor); when nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectFall( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of model->view. R36: declared, unused
    view_t           view;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    move = &entry->move;
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                        highGuardian ? 0x6000 : 0x4000;
                    model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                        rand() & 0xFFF;
                    model->flags |= MDLF_COLOR;
                    model->color[0] = model->color[1] = model->color[2] = 4;
                } else {
                    move = &entry->move;
                    Btl_PlaceView( move, &obj->view );
                    obj->anim.scale.vx = obj->anim.scale.vy = 0;
                }
            }
        }
        lightColor.vx = lightColor.vy = lightColor.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    }
                    live++;
                } else {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        move = &entry->move;
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &model->view );
                        model->view.rot.vx += 0x80;
                        model->view.rot.vy += 0x80;
                        model->view.rot.vz += 0x80;
                        if ( move->left != 0 ) {
                            model->flags |= MDLF_COLOR;
                            live++;
                            if ( model->color[0] ) {
                                model->color[0] += 4;
                            }
                            if ( model->color[1] ) {
                                model->color[1] += 4;
                            }
                            if ( model->color[2] ) {
                                model->color[2] += 4;
                            }
                            if ( model->color[0] >= 0x80 ) {
                                model->color[0] = model->color[1] = model->color[2] = 0x80;
                            }
                        } else {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        }
                    } else {
                        move = &entry->move;
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &obj->view );
                        if ( obj->anim.scale.vx < 0x4000 ) {
                            obj->anim.scale.vx += 0x400;
                            obj->anim.scale.vy += 0x400;
                        }
                        if ( move->left != 0 ) {
                            live++;
                        } else {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        }
                    }
                }
            }
        }
        if ( lightColor.vx < 0x4000 ) {
            lightColor.vx += 0x80;
            lightColor.vy += 0x80;
            lightColor.vz += 0x80;
        }
        Btl_SetLightColor( ctx, lightColor.vx, lightColor.vy, lightColor.vz, 0, 0, LIGHTF_COLOR );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/* ===== The freezing beam ===== */

/*
================
Btl_SpawnFreeze

Starts FXKIND_FREEZE on target, for unit: from the Guardian's head (pos in whole units, moved by (0,
-0xF0, 0x64)) to target, a sprite (0x60) and the beam's model (0x4F)
================
*/
s32 Btl_SpawnFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x60;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = ( pos->vy - 0xF0 ) << 8;
        entries[i].move.from.vz = ( pos->vz + 0x64 ) << 8;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_FREEZE, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_SpawnFreezeModel

Starts FXKIND_FREEZE_MODEL on target, for unit: one model (0x5F) at its place for 16 frames, as
large as target (Btl_SizeKindRadius)
================
*/
s32 Btl_SpawnFreezeModel( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5F;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    entry.move.left = 0x10;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_FREEZE_MODEL, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxFreezeBurst

The end of FXKIND_FREEZE_MODEL on target: main's bursts of sprites (0x85) and of models (6)
================
*/
void Btl_FxFreezeBurst( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartBurst( ctx, target, 0x10, 1, 7, 0x85, 0x85 );
    Btl_StartModelBurst( ctx, target, 6, 1, 0xA );
}

/*
================
Btl_SpawnBurst

Starts main's FXKIND_BURST on target: twelve sprites (0x20) at its place
================
*/
s32 Btl_SpawnBurst( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 0x20;
        entries[i].gfxId = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_BURST, 12, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].unit = target;
            btlEffectArgs[id].flags = FXF_SCATTER_RISE;
        }
    }
    return 0;
}

/*
================
Btl_EffectFreeze

The handler of FXKIND_FREEZE: a beam that shoots at the target and freezes it. It runs as cdef01's
Btl_EffectSkyBeam (with the models facing half a turn more when the record target is a party unit)
but without the light, the camera and the objects' trail; when nothing is left, Btl_SpawnFreezeModel
and Btl_SpawnBurst run from the unit on the target and the record ends, takes one from
btlEffectsLeft and is freed
================
*/
void Btl_EffectFreeze( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR           prev;
    VECTOR           next;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              live;
    s32              angle;
    s32              dy;
    s32              dxz;
    s32              dist;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    model->flags |= MDLF_CLUT;
                    model->clutRow = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
                    angle = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                           entry->move.to.vz, entry->move.to.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                           entry->move.from.vz,
                                                           entry->move.to.vy,
                                                           entry->move.to.vz );
                    model->view.scale.vy = 0;
                    entry->move.frames = 16;
                    entry->move.left = 16;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    prev = move->pos;
                    Btl_StepMove( move );
                    next = move->pos;
                    move->pos = prev;
                    Btl_PlaceView( move, &model->view );
                    prev = move->to;
                    move->to = next;
                    dy = move->from.vy - move->pos.vy;
                    dxz = Btl_MoveLength( move );
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->view.scale.vy = ( dist << 12 ) / 100;
                    move->to = prev;
                    if ( move->left <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( move->left > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            Btl_SpawnFreezeModel( ctx, btlEffectArgs[rec - btlEffects].unit,
                                  btlEffectArgs[rec - btlEffects].target );
            Btl_SpawnBurst( ctx, btlEffectArgs[rec - btlEffects].unit,
                            btlEffectArgs[rec - btlEffects].target );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/*
================
Btl_EffectFreezeModel

The handler of FXKIND_FREEZE_MODEL: the block the target is frozen in, which breaks. Step 1: at 16
frames left shows each entry's model (MDLF_SHOWN) at a scale of the record's btlEffectArgs word arg
/ 60, a quarter of it as the shrink step, and runs Btl_PlayAnim on the record target's
Btl_GetUnitObjId id; counts the frames down, and when they run out moves the record on with 4 more.
Step 2: each model shrinks by its step while its frames last, then is dropped; when no entry is
left, runs Btl_FxFreezeBurst on the record's units, ends the record and takes one from
btlEffectsLeft
================
*/
void Btl_EffectFreezeModel( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    s32              i;
    s32              live;
    // RULE-EXCEPTION: R30, scale also holds the shrink step in step 2; a second local for it
    // moves the registers of step 1 (tested)
    s32 scale;
    s32 n;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 16 ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    scale = ( btlEffectArgs[rec - btlEffects].arg << 12 ) / 60;
                    entry->move.ease = scale / 4;
                    model->view.scale.vx = scale;
                    model->view.scale.vy = scale;
                    model->view.scale.vz = scale;
                    Btl_PlayAnim( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ),
                                  -1, 1 );
                }
                Btl_PlaceView( &entry->move, &model->view );
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                } else {
                    rec->step++;
                    entry->move.left = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_PlaceView( &entry->move, &model->view );
                scale = entry->move.ease;
                model->view.scale.vx -= scale;
                model->view.scale.vy -= scale;
                model->view.scale.vz -= scale;
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            n = rec - btlEffects;
            Btl_FxFreezeBurst( ctx, btlEffectArgs[n].unit, btlEffectArgs[n].target );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/* ===== The barrage ===== */

/*
================
Btl_SpawnBarrage

Starts FXKIND_BARRAGE around target's place on the ground (x cleared): within 16 units at first, for
60 frames
================
*/
s32 Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BARRAGE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
    }
    return 0;
}

/*
================
Btl_EffectBarrage

The handler of FXKIND_BARRAGE: the attack goes on for as long as its timer runs, at random places
that lie further apart each time. While the record's timer runs, on every other frame moves the
first entry's place to a random point around its start (x and z within its spread move.left, which
then grows by 0x20) and starts Btl_SpawnFall; then the record ends, takes one from btlEffectsLeft
and hits every enemy (Btl_StartModelBurst). The pattern of cdgd07's Btl_EffectBarrage
================
*/
void Btl_EffectBarrage( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x40 here (make eucheck: mixed; the rest of the US gap is 2.7.2's own);
    // cdgd07 Btl_EffectBarrage has the same entry. R36: declared, unused
    btlEffectEntry_t entry;
    btlMove_t *move;
    btlGroup_t *group;
    s32 d;
    s32 i;
    s32 j;
    s32 k;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move = &rec->entries[0].move;
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            Btl_SpawnFall( ctx, NULL, NULL );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            k = ctx->groups.ids[i];
            group = &ctx->groups.group[k];
            for ( j = 0; j < group->count; j++ ) {
                Btl_StartModelBurst( ctx, &ctx->groups.group[k].unit[group->ids[j]], 6, 1, 0xA );
            }
        }
    }
}
