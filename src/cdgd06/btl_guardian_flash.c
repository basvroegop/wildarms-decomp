// btl_guardian_flash.c -- the attack of Stare Roe, the Guardian of the Flash Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 6, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd06/btl_guardian_flash.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunStareRoeCmd

The command of Stare Roe, the Guardian of the Flash Rune (guardianCmds[6]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: sixteen models that fall on the first enemy and break into shards; as the High Guardian one
that falls straight on it, with a blast. Step 0 loads the Guardian (model 0xB) at scale 0 and plays
its first animation of guardianAnims, step 1 grows it to 0x1000, step 2 fades the field to black on
frame 36 and starts Btl_SpawnFall on the first enemy on frame 74, step 3 waits for the effects,
steps 2-4 play the animations of the table one after the other once no effect is left, step 5 fades
to white, step 6 waits for the fade and returns 1. Each frame plays the sound of the animation it is
in on its cue frames (guardianSounds). The step-2 cues sit in the template's two arms by
highGuardian (cdgd16, cdgd20 give the arms different cues); here both have the same ones, and GCC
merges the arms (the register allocation shows them)
================
*/
s32 Btl_RunStareRoeCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 36 ) {
                Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
                Btl_CamCharge( ctx, obj );
            }
            if ( obj->anim.frame == 74 ) {
                unit->step++;
                Btl_CamAttack( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnFall( ctx, unit, &group->unit[group->ids[0]] );
            }
        } else {
            if ( obj->anim.frame == 36 ) {
                Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
                Btl_CamCharge( ctx, obj );
            }
            if ( obj->anim.frame == 74 ) {
                unit->step++;
                Btl_CamAttack( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnFall( ctx, unit, &group->unit[group->ids[0]] );
            }
        }
    case 3:
        if ( unit->step == 3 && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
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

The camera once the Guardian has its full size (the end of step 1): the eye moves on in 32 frames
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
}

/*
================
Btl_CamCharge

The camera as the attack builds up: the eye and the target move on in 24 frames
================
*/
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x3B400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x6E000;
    ctx->cam.moves[CAM_EYE].frames = 24;
    ctx->cam.moves[CAM_EYE].left = 24;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x2BC00;
    ctx->cam.moves[CAM_AT].to.vz = -0xFA00;
    ctx->cam.moves[CAM_AT].frames = 24;
    ctx->cam.moves[CAM_AT].left = 24;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye stands still and the target stays where it is put
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x3E800;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = 0;
    ctx->cam.moves[CAM_AT].pos.vz = 0xFA00;
    Btl_CamOrbit( ctx, 8 );
}

/* ===== Fall ===== */

/*
================
Btl_SpawnFall

Starts FXKIND_FALL for unit on target: 16 models (2) from random points 0x200 to 0x3FF units above
target that come down in 8 frames, two frames after each other; as the High Guardian one model (0)
from straight above it
================
*/
s32 Btl_SpawnFall( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 n;
    s32 id;

    n = 16;
    if ( highGuardian ) {
        n = 1;
    }
    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].flags = 2;
            if ( highGuardian ) {
                entries[i].gfxId = 0;
                entries[i].move.from = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
                entries[i].move.from.vx = 0;
                entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
                entries[i].move.to.vy = 0;
                entries[i].move.to.vx = entries[i].move.from.vx;
                entries[i].move.to.vz = entries[i].move.from.vz;
            } else {
                entries[i].gfxId = 2;
                entries[i].move.from = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
                entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
                entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
                entries[i].move.from.vz += ( ( rand() & 0x1FF ) - 0xFF ) << 8;
                entries[i].move.to.vy = 0;
                entries[i].move.to.vx = entries[i].move.from.vx;
                entries[i].move.to.vz = entries[i].move.from.vz;
            }
            entries[i].move.left = 8;
            entries[i].move.frames = 8;
            entries[i].move.ease = j * 32 + i * 2;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_FALL, n, entries );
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
record moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at its place;
lightColor starts at 0x1000. Step 2: each entry counts down its delay move.ease, then steps its
move; when its frames run out it starts Btl_SpawnShards (and, for highGuardian, Btl_SpawnBlast) at
its place and its delay becomes -1, after which its model narrows by 0x200 a frame and goes. Each
frame of step 2 raises lightColor by 0x80 up to 0x4000 and sets it (Btl_SetLightColor); when nothing
is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectFall( btlCtx_t *ctx, btlEffect_t *rec )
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
            }
        }
        lightColor.vx = lightColor.vy = lightColor.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.ease > 0 ) {
                    entry->move.ease--;
                    live++;
                } else if ( entry->move.ease < 0 ) {
                    model->view.scale.vx -= 0x200;
                    model->view.scale.vz -= 0x200;
                    if ( model->view.scale.vx > 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                } else {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    if ( entry->move.left != 0 ) {
                        live++;
                    } else {
                        entry->move.ease = -1;
                        Btl_SpawnShards( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 4 );
                        live++;
                        if ( highGuardian ) {
                            Btl_SpawnBlast( ctx, move->pos.vx, move->pos.vy,
                                            move->pos.vz );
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

/* ===== Shards ===== */

/*
================
Btl_SpawnShards

Starts FXKIND_SHARDS once: ten models (0x50) at (x, y, z), which show after delay frames
================
*/
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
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
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_SHARDS, 10, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 5;
        }
    }
}

/*
================
Btl_EffectShards

The handler of FXKIND_SHARDS: models that fly apart from one point, spinning, and shrink to nothing.
Waits out the record's timer, then shows the model of each entry in use at six times scale (eight
with highGuardian) and a random turn, spread around the first entry's place (Btl_ScatterEntry), as a
20-frame move (with highGuardian 40 frames, to four times its end point). After that it spins the
models a little faster each frame and shrinks them to nothing over 20 frames (40); the record ends
when no model is left, and takes one from btlEffectsLeft (as cdgd01's Btl_EffectShards)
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
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                    highGuardian ? 0x8000 : 0x6000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                Btl_ScatterEntry( entry, pos, i, 1 );
                if ( highGuardian ) {
                    entry->move.to.vx *= 4;
                    entry->move.to.vy *= 4;
                    entry->move.to.vz *= 4;
                }
                entry->move.left = entry->move.frames = highGuardian ? 40 : 20;
                Btl_PlaceView( &entry->move, &model->view );
            }
        }
        rec->timer = 20;
    } else {
        live = 0;
        scale = highGuardian ? 8 : 6;
        frames = highGuardian ? 40 : 20;
        entry = rec->entries;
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

/* ===== The blast ===== */

/*
================
Btl_SpawnBlast

Starts FXKIND_BLAST: one model (1) at (x, y, z)
================
*/
s32 Btl_SpawnBlast( btlCtx_t *ctx, s32 x, s32 y, s32 z )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 1;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BLAST, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
Btl_EffectBlast

The handler of FXKIND_BLAST: models that grow from nothing and light up, then fade. Shows the model
of each entry in use at scale 0 and the record's colour; then grows the models, each after its delay
move.frames, moving all but the first back, and fades their colours by the record's timer: up to
0x80 (step 2), then, with the step negated, down to 0 (step 3), when the record ends and takes one
from btlEffectsLeft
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
                model->view.scale.vx += 0x100;
                model->view.scale.vy += 0x100;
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
