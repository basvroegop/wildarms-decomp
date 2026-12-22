// btl_guardian_wind.c -- the attack of Fengalon, the Guardian of the Wind Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 3, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd03/btl_guardian_wind.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunFengalonCmd

The command of Fengalon, the Guardian of the Wind Rune (guardianCmds[3]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. Its attack: models that
fly from it at every enemy; as the High Guardian it flies back and then over the field, and models
rise under every enemy, with a whirl at the first. Step 0 loads the Guardian (model 0xB) at scale 0
(placed by highGuardian) and plays its first animation of guardianAnims, step 1 grows it to 0x1000;
step 2 as the Guardian on frame 20 turns the field black and the light up, moves the camera and
starts the effect on every enemy; as the High Guardian the model moves back from frame 11 to 25 and
forward from 31 to 57, with a camera turn on frame 40 and on frame 45 the effect on every enemy,
Btl_SpawnWhirl on the first enemy and a flash. Steps 2-4 play the animations of the table one after
the other, step 5 shrinks the High Guardian's model and fades to white once no effect is left, step
6 waits for the fade and returns 1. Each frame plays the sound of the animation it is in on its cue
frames (guardianSounds)
================
*/
s32 Btl_RunFengalonCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
        if ( !highGuardian ) {
            obj->view.trans.vx = 0;
            obj->view.trans.vy = -0x96;
            obj->view.trans.vz = -0xFA;
            Btl_CamEnter( ctx, obj );
        } else {
            obj->view.trans.vx = 0;
            obj->view.trans.vy = -0x96;
            obj->view.trans.vz = 0x64;
            Btl_CamEnterHigh( ctx, obj );
        }
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
            if ( !highGuardian ) {
                Btl_CamGrown( ctx, obj );
            } else {
                Btl_CamGrownHigh( ctx, obj );
            }
        }
        break;
    case 2:
        if ( !highGuardian ) {
            // two tests, as retail makes them (the High Guardian's frames are ranges)
            if ( obj->anim.frame >= 20 ) {
                if ( obj->anim.frame == 20 ) {
                    Btl_SetFieldColor( ctx, 0, 0, 0, 1, 0 );
                    Btl_SetLightColor( ctx, 0x7000, 0x7000, 0x7000, 0, 0, LIGHTF_COLOR );
                    Btl_SetLightColor( ctx, 0, 0, 0, 0, 0, LIGHTF_BACK );
                    ctx->light.move.pos.vx = obj->view.trans.vx << 8;
                    ctx->light.move.pos.vy = ( obj->view.trans.vy + 0x64 ) << 8;
                    ctx->light.move.pos.vz = ( obj->view.trans.vz + 0x50 ) << 8;
                    Btl_CamAttack( ctx, obj );
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the
                        // animation row below, as in cdgd09's handler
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
        } else if ( obj->anim.frame >= 11 ) {
            if ( obj->anim.frame < 26 ) {
                obj->view.trans.vz -= 0x6C;
            } else if ( obj->anim.frame >= 31 ) {
                if ( obj->anim.frame >= 40 && obj->anim.frame < 58 ) {
                    if ( obj->anim.frame == 40 ) {
                        Btl_CamAttackHigh( ctx, obj );
                    }
                    if ( obj->anim.frame == 45 ) {
                        for ( i = 0; i < ctx->groups.count; i++ ) {
                            k = ctx->groups.ids[i];
                            group = &ctx->groups.group[k];
                            for ( j = 0; j < group->count; j++ ) {
                                Btl_SpawnShots( ctx, unit,
                                                &ctx->groups.group[k].unit[group->ids[j]],
                                                &obj->view.trans );
                            }
                        }
                        group = &ctx->groups.group[ctx->groups.ids[0]];
                        Btl_SpawnWhirl( ctx, &group->unit[group->ids[0]] );
                        Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
                    }
                }
                if ( obj->anim.frame < 58 ) {
                    obj->view.trans.vz += 0x6C;
                }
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
        if ( highGuardian && obj->view.scale.vx != 0 ) {
            obj->view.scale.vx -= 0x100;
            obj->view.scale.vy -= 0x100;
            obj->view.scale.vz -= 0x100;
        }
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 13 frames and the
target moves on in 13 frames
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x38C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xB000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x1F000;
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xFF00;
    ctx->cam.moves[CAM_EYE].frames = 13;
    ctx->cam.moves[CAM_EYE].left = 13;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x7A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x3000;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xB000;
    ctx->cam.moves[CAM_AT].frames = 13;
    ctx->cam.moves[CAM_AT].left = 13;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye and the target move on
in 16 frames
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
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
Btl_CamAttack

The camera as the attack starts: the eye and the target move on in 16 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x25400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xA000;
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
Btl_CamEnterHigh

The camera as the Guardian comes in (step 0), for the High Guardian: the eye stands still and the
target stays where it is put
================
*/
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x19C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x14000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x44000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x8A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x8000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrownHigh

The camera once the Guardian has its full size (the end of step 1), for the High Guardian: the eye
swings to its place in 16 frames and the target stays where it is put
================
*/
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x3C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x19000;
    ctx->cam.moves[CAM_EYE].to.vx = -0xC400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x19000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x9A00;
    ctx->cam.moves[CAM_AT].pos.vz = -0x6000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye stands still and the target moves on
in 16 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x19400;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x15000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x1F000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = -0x2000;
    ctx->cam.moves[CAM_AT].pos.vy = -0x9A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0xD000;
    ctx->cam.moves[CAM_AT].to.vx = -0x2000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9A00;
    ctx->cam.moves[CAM_AT].to.vz = 0xD000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== Shots ===== */

/*
================
Btl_SpawnShots

Starts FXKIND_SHOTS for unit on target, two frames after each other. The Guardian: eight models (0)
from pos (moved at random by up to 0x3F units) to target in 8 frames. The High Guardian: 16 models
(1) at random points around target, at height pos->vz - 0x74, that rise by up to 0x1FF units in 16
to 19 frames
================
*/
s32 Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 n;
    s32 i;
    s32 j;
    s32 id;

    n = 8;
    if ( highGuardian ) {
        n = 16;
    }
    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = highGuardian != 0;
            if ( highGuardian ) {
                entries[i].move.from = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
                entries[i].move.from.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
                entries[i].move.from.vy += ( ( rand() & 0xFF ) - 0x7F ) << 8;
                entries[i].move.from.vz = ( pos->vz - 0x74 ) << 8;
                entries[i].move.to = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
                entries[i].move.to.vx = entries[i].move.from.vx;
                entries[i].move.to.vy = entries[i].move.from.vy;
                entries[i].move.to.vz += ( rand() & 0x1FF ) << 8;
            } else {
                entries[i].move.from.vx = ( pos->vx + ( rand() & 0x7F ) - 0x3F ) << 8;
                entries[i].move.from.vy = ( pos->vy + ( rand() & 0x3F ) ) << 8;
                entries[i].move.from.vz = ( pos->vz + 0x43 ) << 8;
                entries[i].move.to = Btl_GetUnitMove( target )->pos;
                Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            }
            entries[i].move.frames = entries[i].move.left = highGuardian ? ( rand() & 3 ) + 16 : 8;
            entries[i].move.ease = i * 2 + j;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_SHOTS, n, entries );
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

The handler of FXKIND_SHOTS: models that fly at the target, or as the High Guardian rise under it.
Step 1: the record moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at
its place, turned half a turn (0x800) about y, at size 0x1000 (0x2000 for the High Guardian), and
for that kind grey 0x80 (MDLF_COLOR); lightColor starts at 0x1000. Step 2: an entry counts down its
delay move.ease; then it steps its move and grows by 0x100 a frame; once its frames run out its
model goes, for the High Guardian only after fading by 8 a frame. Each frame of step 2 raises
lightColor by 0x80 up to 0x4000 and sets it (Btl_SetLightColor). When nothing is left the record
ends, takes one from btlEffectsLeft and, as the Guardian, starts Btl_SpawnShards at the last entry's
place
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectShots( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                    highGuardian ? 0x2000 : 0x1000;
                model->view.rot.vy += 0x800;
                if ( highGuardian ) {
                    model->flags |= MDLF_COLOR;
                    model->color[0] = model->color[1] = model->color[2] = 0x80;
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
                    entry->move.ease--;
                    live++;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vx += 0x100;
                    model->view.scale.vy += 0x100;
                    model->view.scale.vz += 0x100;
                    if ( move->left != 0 ) {
                        live++;
                        continue;
                    }
                    if ( highGuardian ) {
                        model->flags |= MDLF_COLOR;
                        model->color[0] -= 8;
                        model->color[1] -= 8;
                        model->color[2] -= 8;
                        if ( model->color[0] != 0 ) {
                            live++;
                            continue;
                        }
                    }
                    entry->flags &= ~0x1;
                    model->used = 0;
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
            if ( !highGuardian ) {
                // BUG: move is the last entry that reached its move; it is unset when none did
                Btl_SpawnShards( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 4 );
            }
        }
        break;
    }
}

/* ===== Shards ===== */

/*
================
Btl_SpawnShards

Starts FXKIND_SHARDS once, or twice for the High Guardian (five frames apart): 10 models (0x50) at
(x, y, z), which show after delay frames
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
    for ( i = 0; i < highGuardian + 1; i++ ) {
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

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: four models (0x4A..0x4D) at unit's place on the ground, that turn one way and
the other
================
*/
s32 Btl_SpawnWhirl( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = i + 0x4A;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.left = 4 - i;
        entries[i].move.from.vy = 0;
        if ( i & 1 ) {
            entries[i].move.ease = 0x10;
        } else {
            entries[i].move.ease = -0x10;
        }
        entries[i].move.frames = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_WHIRL, 4, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
Btl_EffectWhirl

The handler of FXKIND_WHIRL: models that turn, widen and light up, then fade. Step 1: the record
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at its place at scale 0,
green 8, and gives the entry the record's timer as its count. Steps 2 and 3: each model turns by
move.ease and grows (0x2AA wide, 0x200 high); its count moves by timer. In step 2 its lit colours
move by timer too, and a count reaching 0x80 holds them at 0x80; in step 3 the model shrinks in
height by 0x400 and rises by move.left * 0xC00, and a count reaching 0 drops it. When nothing is
left step 2 moves on to step 3 with timer negated, and step 3 ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectWhirl( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= MDLF_COLOR;
                model->color[0] = 0;
                model->color[1] = 8;
                model->color[2] = 0;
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
                model->view.scale.vx += 0x2AA;
                model->view.scale.vy += 0x200;
                model->view.scale.vz += 0x2AA;
                move->frames += rec->timer;
                if ( rec->step == 2 ) {
                    if ( model->color[0] ) {
                        model->color[0] += rec->timer;
                    }
                    if ( model->color[1] ) {
                        model->color[1] += rec->timer;
                    }
                    if ( model->color[2] ) {
                        model->color[2] += rec->timer;
                    }
                }
                model->flags |= MDLF_COLOR;
                if ( rec->step == 2 ) {
                    if ( move->frames >= 0x80 ) {
                        if ( model->color[0] ) {
                            model->color[0] = 0x80;
                        }
                        if ( model->color[1] ) {
                            model->color[1] = 0x80;
                        }
                        if ( model->color[2] ) {
                            model->color[2] = 0x80;
                        }
                    } else {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    model->view.scale.vy -= 0x400;
                    move->pos.vy -= move->left * 0xC00;
                    Btl_PlaceView( move, &model->view );
                    if ( move->frames <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        model->color[0] = model->color[1] = model->color[2] = 0;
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
