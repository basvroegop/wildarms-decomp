// btl_guardian_sword.c -- the attack of Equitess, the Guardian of the Sword Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 14, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd14/btl_guardian_sword.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunEquitessCmd

The command of Equitess, the Guardian of the Sword Rune (guardianCmds[14]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: it throws a model at every enemy, which ends in puffs; as the High Guardian eight shots at
every enemy, with a trail. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first
animation of guardianAnims, step 1 grows it to 0x1200, step 3 turns the camera on frame 16 and on
frame 34 starts the attack (by highGuardian) on every enemy (Btl_SpawnThrow or Btl_SpawnShots);
steps 2-4 play the animations of the table one after the other, step 5 fades to white once no effect
is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the animation it is
in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunEquitessCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32        done;
    s32        anim;
    s32        k;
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
        obj->view.trans.vz = -0x15E;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        Btl_CamEnter( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x90;
        obj->view.scale.vy += 0x90;
        obj->view.scale.vz += 0x90;
        if ( obj->view.scale.vx >= 0x1200 ) {
            unit->step++;
            Btl_CamGrown( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 ) {
            if ( obj->anim.frame == 16 ) {
                Btl_CamAttack( ctx, obj );
            } else if ( obj->anim.frame == 34 ) {
                if ( !highGuardian ) {
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the animation
                        // row below, as in cdgd09's handler
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            Btl_SpawnThrow( ctx, unit,
                                            &ctx->groups.group[k].unit[group->ids[j]],
                                            &obj->view.trans );
                        }
                    }
                } else {
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            Btl_SpawnShots( ctx, unit,
                                            &ctx->groups.group[k].unit[group->ids[j]],
                                            &obj->view.trans );
                        }
                    }
                }
            }
        }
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

The camera as the attack starts: the eye and the target move on in 16 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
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

/* ===== The throw ===== */

/*
================
Btl_SpawnThrow

Starts FXKIND_THROW for unit on target: one model (0) from the Guardian's hand (pos moved by (0,
-0x2800, -0x5000)) to target in 16 frames
================
*/
s32 Btl_SpawnThrow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy - 0x2800;
            entries[i].move.from.vz = pos->vz - 0x5000;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.ease = j + i * 2;
            entries[i].move.left = 0x10;
            entries[i].move.frames = 0x10;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_THROW, 1, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectThrow

The handler of FXKIND_THROW: one thing thrown at the target. Step 1: the record moves on and each
entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at its place at scale 0x400, turned at
random about x, half a turn about y and 0x400 about z. Step 2: each entry counts down its delay
move.ease, then steps its move, grows by 0x200 and turns by 0x100 about x a frame; when its frames
run out it starts Btl_SpawnPuffs at its place and its model lights up grey 0x80 (MDLF_COLOR), then
fades by 8 a frame and goes. When nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectThrow( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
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
                    } else if ( !( model->flags & MDLF_COLOR ) ) {
                        Btl_SpawnPuffs( ctx, move->pos.vx, move->pos.vy, move->pos.vz );
                        live++;
                        model->flags |= MDLF_COLOR;
                        model->color[0] = model->color[1] = model->color[2] = 0x80;
                    } else {
                        model->color[0] -= 8;
                        model->color[1] -= 8;
                        model->color[2] -= 8;
                        if ( model->color[2] != 0 ) {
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

/* ===== Puffs ===== */

/*
================
Btl_SpawnPuffs

Starts FXKIND_PUFFS: twelve sprites at (x, y, z), every fourth 0x89 and the others 0x80
================
*/
s32 Btl_SpawnPuffs( btlCtx_t *ctx, s32 x, s32 y, s32 z )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 0;
        if ( !( i & 3 ) ) {
            entries[i].gfxId = 0x89;
        } else {
            entries[i].gfxId = 0x80;
        }
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_PUFFS, 12, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
        }
    }
    return 0;
}

/*
================
Btl_EffectPuffs

The handler of FXKIND_PUFFS: sprites that appear around a point one after the other and play once.
Step 1: waits out the record's timer, then shows each entry's obj (animation gfxId, shown 0) spread
around the first entry's place (Btl_ScatterEntry, by i & 3), after a delay of i * 2 + 1 frames,
moving over 16 frames (8 for every fourth). Step 2: counts each delay down and shows the obj (1)
when it runs out, then steps its move until the obj is done and drops it; the record ends when no
entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectPuffs( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    VECTOR           pos;
    s32              i;
    s32              far;
    s32              live;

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
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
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
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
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

/* ===== Shots ===== */

/*
================
Btl_SpawnShots

Starts FXKIND_SHOTS on target, for unit: eight models (0x62) from random points around target, 0x190
in front of the Guardian's depth pos, to target and up to 0x1FF units past it, in 18 frames each,
one frame after the other
================
*/
s32 Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x62;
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
        id = Btl_StartUpperEffect( ctx, FXKIND_SHOTS, 8, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectShots

The handler of FXKIND_SHOTS: models that fly at the target one after the other and leave a trail.
Step 1: the record moves on and each entry with a model places it (Btl_SetModel) at scale (0x1000,
0x200, 0x2000), turned a quarter (0x400) about z, MDLF_CLUT, CLUT row 6, and lightColor starts at
0x1000. Step 2: an entry whose delay move.ease runs turns its model on (MDLF_SHOWN) when the delay
runs out; any other steps its move, narrows by 0x155 and deepens by 0x100, and on every other frame
starts Btl_SpawnShotTrail from its place to the model's view.scale; once its frames run out the
model goes. Each frame of step 2 raises lightColor by 0x80 up to 0x4000 and sets it
(Btl_SetLightColor). When nothing is left the record ends, takes one from btlEffectsLeft and hits
the record's target (Btl_StartBurst)
================
*/
void Btl_EffectShots( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = 0x1000;
                model->view.scale.vy = 0x200;
                model->view.scale.vz = 0x2000;
                model->view.rot.vz += 0x400;
                model->flags |= MDLF_CLUT;
                model->clutRow = 6;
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
                    if ( --entry->move.ease == 0 ) {
                        model->flags |= MDLF_SHOWN;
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
                            Btl_SpawnShotTrail( ctx, &move->pos, &model->view.scale );
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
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
            Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 2, 7, 0x91, 0x88 );
        }
        break;
    }
}

/* ===== The trail of the shots ===== */

/*
================
Btl_SpawnShotTrail

Starts FXKIND_SHOT_TRAIL: one model (0x62) at pos, of the size scale (handed on in the entry's
move.to)
================
*/
s32 Btl_SpawnShotTrail( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x62;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy;
            entries[i].move.from.vz = pos->vz;
            entries[i].move.to.vx = dest->vx;
            entries[i].move.to.vy = dest->vy;
            entries[i].move.to.vz = dest->vz;
        }
        Btl_StartUpperEffect( ctx, FXKIND_SHOT_TRAIL, 1, entries );
    }
    return 0;
}

/*
================
Btl_EffectShotTrail

The handler of FXKIND_SHOT_TRAIL: the copy a shot leaves behind, which fades. Step 1: the record
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN, MDLF_CLUT and
MDLF_COLOR) at its place with the entry's scale move.to, turned a quarter (0x400) about z, CLUT row
6 or 7 at random and grey 0x40. Step 2: each model fades by 8 a frame and is dropped once its colour
is gone; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectShotTrail( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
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
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = entry->move.to.vx;
                model->view.scale.vy = entry->move.to.vy;
                model->view.scale.vz = entry->move.to.vz;
                model->view.rot.vz += 0x400;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
                model->clutRow = ( rand() & 1 ) ? 6 : 7;
                model->color[0] = model->color[1] = model->color[2] = 0x40;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->color[0] -= 8;
                model->color[1] -= 8;
                model->color[2] -= 8;
                if ( model->color[0] != 0 ) {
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
