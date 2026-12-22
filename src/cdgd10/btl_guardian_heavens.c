// btl_guardian_heavens.c -- the attack of Solus Emsu, the Guardian of the Heavens Rune
// (guardianNames, runeNames) (BIN\CDGD.BIN entry 10, loaded at 0x8017C000 while it is summoned):
// its command, the camera and the effects. All names are invented (R7): the Guardian and its rune
// come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd10/btl_guardian_heavens.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunSolusEmsuCmd

The command of Solus Emsu, the Guardian of the Heavens Rune (guardianCmds[10]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: rays that fan out around it (Btl_SpawnHalo); as the High Guardian also pillars of light
around the first enemy. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first
animation of guardianAnims, step 1 grows it to 0xC00, fades the field to black and moves the light,
step 2 starts the attack (by highGuardian) once (attackStarted) on the first enemy, steps 2-4 play
the animations of the table one after the other, step 5 fades to white once no effect is left, step
6 waits for the fade and returns 1. Each frame plays the sound of the animation it is in on its cue
frames (guardianSounds)
================
*/
s32 Btl_RunSolusEmsuCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    VECTOR     pos;
    btlGroup_t *group;
    btlUnit_t  *target;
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
        obj->view.trans.vy = -0xC8;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        Btl_CamEnter( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0xC00 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            setVector( &pos, 0, -0xFA, -0xFA0 );
            Btl_MoveLight( ctx, &ctx->light.move.pos, &pos, 0x10 );
            attackStarted = 0;
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 23 && !attackStarted ) {
                attackStarted = 1;
                group = &ctx->groups.group[ctx->groups.ids[0]];
                target = &group->unit[group->ids[0]];
                Btl_SpawnHalo( ctx, unit, target, &obj->view.trans );
                Btl_CamAttack( ctx, obj );
            }
        } else if ( obj->anim.frame == 20 && !attackStarted ) {
            attackStarted = 1;
            group = &ctx->groups.group[ctx->groups.ids[0]];
            target = &group->unit[group->ids[0]];
            Btl_SpawnHalo( ctx, unit, target, &obj->view.trans );
            Btl_SpawnBarrage( ctx, unit, target );
            Btl_CamAttackHigh( ctx, obj );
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 32 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye moves on in 16 frames
and the target stays on the Guardian. Nothing calls it (the name follows the other overlays')
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x64 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye and the target move on in 32 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x28400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x36000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x2000;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0x600;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 32 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x3A400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x11200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x28000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAC00;
    ctx->cam.moves[CAM_AT].to.vz = 0x600;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== Rays (without a caller) ===== */

/*
================
Btl_SpawnRays

Starts FXKIND_RAYS on target: eight models (0x4F) from the Guardian's head (pos moved by (0x14,
-0x104, -0xA0)) to random points around target on the ground, four frames after each other. Nothing
here calls it (cdgd15 has a copy, also without a caller)
================
*/
s32 Btl_SpawnRays( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffectEntry_t *entry;
    s32 i;
    s32 delay;
    s32 dx;
    s32 dz;
    s32 id;

    for ( i = 0, delay = 0; i < 8; i++, delay += 4 ) {
        entry = &entries[i];
        entry->flags = 2;
        entry->gfxId = 0x4F;
        entry->move.from.vx = pos->vx + 0x1400;
        entry->move.from.vy = pos->vy - 0x10400;
        entry->move.from.vz = pos->vz - 0xA000;
        dx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
        dz = ( rand() & 0x1FF ) << 8;
        entry->move.ease = delay;
        entry->move.to.vx = dx;
        entry->move.to.vy = 0;
        entry->move.to.vz = dz;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_RAYS, 8, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_EffectRays

The handler of FXKIND_RAYS: models that stretch along their way to the target. Step 1: the record
moves on; each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_CLUT, CLUT row 2)
facing along its move (Btl_AngleTo, pitched by Btl_NegAngleTo), flat (scale.vy 0), over 8 frames.
Step 2 counts each entry's delay down first; then the model steps its move but stays at the place
before the step and stretches to the length of the step (from its start's height, Btl_MoveLength).
At the end of the move it starts Btl_SpawnShards at the move's end, 2 frames later, and marks its
frames -1; from then on it narrows by 0x100 a frame and goes at 0. When nothing is left the record
ends and takes one from btlEffectsLeft
================
*/
void Btl_EffectRays( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR           prev;
    VECTOR           next;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              live;
    s32              dy;
    s32              dxz;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                model->flags |= MDLF_CLUT;
                model->clutRow = 2;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (btl_model.h)
                model->view.rot.vy = Btl_AngleTo( entry->move.from.vz,
                                                       entry->move.from.vx,
                                                       entry->move.to.vz,
                                                       entry->move.to.vx );
                model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                       entry->move.from.vz,
                                                       entry->move.to.vy,
                                                       entry->move.to.vz );
                model->view.scale.vy = 0;
                entry->move.frames = 8;
                entry->move.left = 8;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( move->ease != 0 ) {
                    live++;
                    move->ease--;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    if ( move->left > 0 ) {
                        prev = move->pos;
                        Btl_StepMove( move );
                        next = move->pos;
                        move->pos = prev;
                        Btl_PlaceView( move, &model->view );
                        prev = move->to;
                        move->to = next;
                        dy = move->from.vy - move->pos.vy;
                        dxz = Btl_MoveLength( move );
                        model->view.scale.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                        move->to = prev;
                        live++;
                    } else if ( move->left == 0 ) {
                        Btl_SpawnShards( ctx, move->to.vx, move->to.vy, move->to.vz, 2 );
                        live++;
                        move->left = -1;
                    } else {
                        model->view.scale.vx -= 0x100;
                        if ( model->view.scale.vx > 0 ) {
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

/* ===== Shards ===== */

/*
================
Btl_SpawnShards

Starts FXKIND_SHARDS once: ten models (0x50) at (x, y, z), which show after delay frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
        entries[i].move.left = delay;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SHARDS, 10, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
    }
}

/*
================
Btl_EffectShards

The handler of FXKIND_SHARDS: models that fly apart from one point, spinning, and shrink to nothing.
Waits out the record's timer, then shows the model of each entry in use at full scale and a random
turn, spread around the first entry's place, as a 20-frame move. After that it spins the models a
little faster each frame and shrinks them to nothing over 20 frames; the record ends when no model
is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectShards( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    VECTOR           pos;
    s32              i;
    s32              live;
    s32              scale;
    s32              frames;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                if ( entry->move.left >= 0 ) {
                    model->flags |= MDLF_CLUT;
                    model->clutRow = entry->move.left;
                }
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x6000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                Btl_ScatterEntry( entry, pos, i, 1 );
                entry->move.frames = 20;
                entry->move.left = 20;
                Btl_PlaceView( &entry->move, &model->view );
            }
        }
        rec->timer = 20;
    } else {
        live = 0;
        entry = rec->entries;
        scale = 6;
        frames = 20;
        if ( rec->timer != 0 ) {
            rec->timer--;
        }
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.scale.vx -= ( scale << 12 ) / frames;
                model->view.scale.vy -= ( scale << 12 ) / frames;
                model->view.scale.vz -= ( scale << 12 ) / frames;
                Btl_StepMove( &entry->move );
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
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

/* ===== The halo ===== */

/*
================
Btl_SpawnHalo

Starts FXKIND_HALO four times for unit on target: 16 models (0x4F) at the Guardian's head (pos moved
by (0, -0xFA00, -0x12C00)); each four of them wait one frame more, and every next start fills the
gaps of the one before
================
*/
s32 Btl_SpawnHalo( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy - 0xFA00;
            entries[i].move.from.vz = pos->vz - 0x12C00;
            entries[i].move.frames = j;
            entries[i].move.ease = i / 4 + 1;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_HALO, 16, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectHalo

The handler of FXKIND_HALO: models fanned out around a point that open, turn and fade. Step 1: each
entry with a model turns it on (Btl_SetModel, MDLF_SHOWN, MDLF_CLUT and MDLF_COLOR, CLUT row 2,
colour 0x80 grey) at its move's place, turned about z by its share of a circle plus a quarter share
per frame of its move, flat (scale.vx 0); lightColor starts at 0x1000. Step 2 counts each entry's
delay down first, then opens the model out (view.scale 0x6000 by a random height). Every frame the
model shows a random frame (clutRow 0..7), turns 16 more, grows by 0x100 and narrows by 0x100 while
wide, and fades by 2; it goes when black. The colour rises by 0x80 a frame to 0x4000
(Btl_SetLightColor). When nothing is left the record ends and takes one from btlEffectsLeft
================
*/
void Btl_EffectHalo( btlCtx_t *ctx, btlEffect_t *rec )
{
    // B2/B3: declared, unused; Btl_EffectRays uses prev and next at sp+0x18/0x28, the same slots
    // among its locals, and EU (cdk) keeps the same 0x20 (make eucheck: source)
    VECTOR           prev;   // R36: declared, unused (see above)
    VECTOR           next;   // R36: declared, unused (see above)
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
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
                model->clutRow = 2;
                model->color[0] = model->color[1] = model->color[2] = 0x80;
                Btl_PlaceView( move, &model->view );
                model->view.rot.vz = 0x1000 / rec->count * i
                                        + 0x1000 / rec->count / 4 * move->frames;
                model->view.rot.vx = 0;
                model->view.scale.vx = 0;
            }
        }
        lightColor[0] = lightColor[1] = lightColor[2] = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( move->ease != 0 ) {
                    live++;
                    if ( --move->ease != 0 ) {
                        continue;
                    }
                    model->view.scale.vx = 0x6000;
                    model->view.scale.vy = rand() & 0xFFF;
                }
                model->flags |= MDLF_CLUT | MDLF_COLOR;
                model->clutRow = rand() & 0x7;
                model->view.rot.vz += 16;
                model->view.scale.vy += 0x100;
                if ( model->view.scale.vx > 0 ) {
                    model->view.scale.vx -= 0x100;
                }
                model->color[0] -= 2;
                model->color[1] -= 2;
                model->color[2] -= 2;
                if ( model->color[0] ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( lightColor[0] < 0x4000 ) {
            lightColor[0] += 0x80;
            lightColor[1] += 0x80;
            lightColor[2] += 0x80;
        }
        Btl_SetLightColor( ctx, lightColor[0], lightColor[1], lightColor[2], 0, 0, LIGHTF_COLOR );
        if ( !live ) {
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
that lie further apart each time. While the record's timer runs, on every other frame starts
Btl_SpawnPillar at a random place around the first entry's start (x and z within its spread
move.left, which then grows by 0x20); then the record ends and takes one from btlEffectsLeft
================
*/
void Btl_EffectBarrage( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 Btl_FxBreak uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            Btl_SpawnPillar( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/* ===== Pillars ===== */

/*
================
Btl_SpawnPillar

Starts FXKIND_PILLAR: one model (0x64) at pos
================
*/
void Btl_SpawnPillar( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entry;

    entry.flags = 2;
    entry.gfxId = 0x64;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = 0;
    entry.move.from.vz = pos->vz;
    Btl_StartUpperEffect( ctx, FXKIND_PILLAR, 1, &entry );
}

/*
================
Btl_EffectPillar

The handler of FXKIND_PILLAR: a tall column that narrows until it is gone. Step 1: shows each
entry's model, placed, flat (z scale 0), tilted -0x400, coloured from pillarColors at random. Step
2: places each model, shrinking by 0x200 a frame in x and y and growing by 0x800 in z until it is
gone, then drops it; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectPillar( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlMove_t        *move;
    s32              i;
    s32              k;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vz = 0;
                model->view.rot.vx = -0x400;
                model->flags |= MDLF_COLOR;
                k = rand() & 7;
                model->color[0] = pillarColors[k].r;
                model->color[1] = pillarColors[k].g;
                model->color[2] = pillarColors[k].b;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx -= 0x200;
                model->view.scale.vy -= 0x200;
                model->view.scale.vz += 0x800;
                if ( model->view.scale.vx > 0 ) {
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
