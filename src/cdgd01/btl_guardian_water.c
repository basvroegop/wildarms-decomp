// btl_guardian_water.c -- the attack of Stoldark, the Guardian of the Water Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 1, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x20 of the overlay, formerly 20.c; the file name is invented (R7).

#include "common.h"
#include "cdgd01/btl_guardian_water.h"

#include <rand.h>

// The spin of step 1 is the SDK's setVector over the old vx and vz (retail loads and re-stores
// both), the growth and the shift of the camera target applyVector
/* ===== The command ===== */

/*
================
Btl_RunStoldarkCmd

The command of Stoldark, the Guardian of the Water Rune (guardianCmds[1]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. Its attack: sprites that
fly at every enemy and break into shards; as the High Guardian it spins forward through the field
between jets of sprites and breaks shards off every enemy. Step 0 loads the Guardian (model 0xB) at
scale 0 and plays its first animation of guardianAnims; step 1 grows it to 0x1000 while it spins
(effects every fourth frame from scale 0xAAA), then puts the camera and the light on it and
brightens the field; the Guardian plays the rest of guardianAnims (at step 2 frame 45 the effects on
every enemy), the High Guardian spins on (steps 2-3), moves the model back to z -100 and starts
FXKIND_SHARDS at every enemy (step 4), and on to z 1000 (step 5); step 6 fades to white once no
effect is left, step 7 waits for the fade and returns 1. Each frame plays the sound of the animation
it is in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunStoldarkCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t  *u;
    VECTOR     pos;
    s32        done;
    s32        anim;
    s32        g;
    s32        slot;   // a unit's index in its group, in both loops
    s32        k;
    s32        i;
    s32        j;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    cmdFrames++;
    done = 0;
    switch ( unit->step ) {
    case 0:
        cmdFrames = 0;
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        if ( !highGuardian ) {
            obj->view.trans.vx = 0;
            obj->view.trans.vy = -0xC8;
            obj->view.trans.vz = -0x12C;
            Btl_CamEnter( ctx, obj );
        } else {
            obj->view.trans.vx = 0;
            obj->view.trans.vy = -0xC8;
            obj->view.trans.vz = -0x1F4;
            Btl_CamEnterHigh( ctx, obj );
        }
        break;
    case 1:
        if ( obj->view.scale.vx >= 0xAAA && !( cmdFrames & 0x3 ) ) {
            Btl_SpawnWhirl( ctx, &obj->view.trans );
        }
        Btl_SetAnimDone( ctx, 0xB, 1 );
        applyVector( &obj->view.scale, 0x20, 0x20, 0x20, += );
        setVector( &obj->view.rot, obj->view.rot.vx, obj->view.rot.vy + 0x80,
                   obj->view.rot.vz );
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            if ( !highGuardian ) {
                Btl_CamGrown( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
            pos = obj->view.trans;
            applyVector( &pos, 8, 8, 8, <<= );
            Btl_PlaceLight( ctx, pos );
            Btl_StopLight( ctx );
            Btl_SetFieldColor( ctx, 0x28, 0x28, 0x28, 0x20, 1 );
        }
        break;
    case 2:
        if ( !( cmdFrames & 0x3 ) ) {
            Btl_SpawnWhirl( ctx, &obj->view.trans );
        }
        if ( !highGuardian ) {
            if ( obj->anim.frame == 45 ) {
                Btl_CamAttack( ctx, obj );
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    g = ctx->groups.ids[i];
                    group = &ctx->groups.group[g];
                    for ( j = 0; j < group->count; j++ ) {
                        slot = group->ids[j];
                        u = &ctx->groups.group[g].unit[slot];
                        Btl_SpawnShots( ctx, unit, u, &obj->view.trans );
                    }
                }
            }
        } else {
            if ( obj->anim.flags & 0x1 ) {
                unit->step++;
                Btl_CamAttackHigh( ctx, obj );
            }
            break;
        }
    case 3:
    case 4:
    case 5:
        if ( highGuardian ) {
            pos = obj->view.trans;
            applyVector( &pos, 8, 8, 8, <<= );
            Btl_PlaceLight( ctx, pos );
            Btl_StopLight( ctx );
            obj->view.rot.vy += 0x80;
            if ( obj->view.trans.vz < 1000 ) {
                if ( !( cmdFrames & 0x1 ) ) {
                    Btl_SpawnJets( ctx, &obj->view.trans, &obj->view.rot );
                }
                if ( !( cmdFrames & 0x3 ) ) {
                    Btl_SpawnWhirl( ctx, &obj->view.trans );
                }
            }
            if ( unit->step == 3 ) {
                if ( !( obj->view.rot.vy & 0xFFF ) ) {
                    unit->step++;
                }
            } else if ( unit->step == 4 ) {
                obj->view.trans.vz += 0x3C;
                if ( obj->view.trans.vz >= -100 ) {
                    unit->step++;
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        g = ctx->groups.ids[i];
                        group = &ctx->groups.group[g];
                        for ( j = 0; j < group->count; j++ ) {
                            slot = group->ids[j];
                            u = &ctx->groups.group[g].unit[slot];
                            pos = Btl_GetUnitMove( u )->pos;
                            Btl_AddPos( &pos, Btl_GetUnitOffset( u ) );
                            Btl_SpawnShards( ctx, pos.vx, pos.vy, pos.vz, 6 );
                        }
                    }
                }
            } else if ( unit->step == 5 ) {
                obj->view.trans.vz += 0x3C;
                if ( btlEffectsLeft <= 0 && obj->view.trans.vz >= 1000 ) {
                    btlEffectsLeft = 0;
                    unit->step = 6;
                }
            }
        } else if ( obj->anim.flags & 0x1 ) {
            anim = guardianAnims[highGuardian][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 6;
            }
        }
        break;
    case 6:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Gfx_SetFade( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 7:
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 128 frames and the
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
    ctx->cam.moves[CAM_EYE].frames = 128;
    ctx->cam.moves[CAM_EYE].left = 128;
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

The camera once the Guardian has its full size (the end of step 1): the eye moves on in 64 frames
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x19000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye and the target move on in 32 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x25800;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = 0;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamEnterHigh

The camera as the Guardian comes in (step 0), for the High Guardian: the eye swings to its place in
128 frames and the target stays on the Guardian
================
*/
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B000;
    ctx->cam.moves[CAM_EYE].frames = 128;
    ctx->cam.moves[CAM_EYE].left = 128;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrownHigh

The camera once the Guardian has its full size (the end of step 1), for the High Guardian: the eye
moves on in 16 frames. Nothing calls it (the name follows the other overlays')
================
*/
void Btl_CamGrownHigh( btlCtx_t *ctx )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x19000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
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
    ctx->cam.moves[CAM_EYE].to.vx = -0x52600;
    ctx->cam.moves[CAM_EYE].to.vy = -0x20A00;
    ctx->cam.moves[CAM_EYE].to.vz = 0x3DB00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xC800;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== Shots ===== */

/*
================
Btl_SpawnShots

Starts FXKIND_SHOTS from pos (in whole units, moved by (0, 0x50, 0xC8)) to target, for unit: four
sprites (0x24) that take 32 frames each, eight frames after each other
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
        for ( i = 0; i < 4; i++ ) {
            entries[i].flags = 0x24;
            entries[i].gfxId = 0;
            entries[i].move.from.vx = pos->vx << 8;
            entries[i].move.from.vy = ( pos->vy + 0x50 ) << 8;
            entries[i].move.from.vz = ( pos->vz + 0xC8 ) << 8;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.left = 0x20;
            entries[i].move.frames = 0x20;
            entries[i].move.ease = i * 8 + j * 4;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_SHOTS, 4, entries );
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

The handler of FXKIND_SHOTS: sprites that fly at their target one after the other, growing, and
break into shards. Step 1: the record moves on and each entry with an object places it at scale
0x400; lightColor starts at 0x1000. Step 2: each entry counts down its delay move.ease and shows its
object (animation gfxId, shown 1) when it runs out, then steps its move and grows by 0x100 a frame;
when its frames run out the object goes and starts Btl_SpawnShards (delay 6) at its place. Each
frame of step 2 raises lightColor by 0x80 up to 0x4000 and sets it (Btl_SetLightColor); when nothing
is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectShots( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of obj->view. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx = obj->anim.scale.vy = 0x400;
            }
        }
        lightColor.vx = lightColor.vy = lightColor.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    }
                    live++;
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    obj->anim.scale.vx += 0x100;
                    obj->anim.scale.vy += 0x100;
                    if ( move->left != 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                        Btl_SpawnShards( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 6 );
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

Starts FXKIND_SHARDS once, or twice for the High Guardian (five frames apart): 12 models (0x50) at
(x, y, z), which show after delay frames
================
*/
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
        entries[i].move.left = delay;
    }
    for ( i = 0; i < highGuardian + 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_SHARDS, 12, entries );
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

/* ===== Jets ===== */

/*
================
Btl_SpawnJets

Starts FXKIND_JETS: four sprites (0x6C) around pos (in whole units), a quarter turn apart from
rot->vy + 0x200 on, so that they turn along with the Guardian
================
*/
s32 Btl_SpawnJets( btlCtx_t *ctx, VECTOR *pos, SVECTOR *rot )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 4; i++ ) {
            entries[i].flags = 0;
            entries[i].gfxId = 0x6C;
            entries[i].move.from.vx = pos->vx << 8;
            entries[i].move.from.vy = pos->vy << 8;
            entries[i].move.from.vz = pos->vz << 8;
            entries[i].move.frames = rot->vy + 0x200 + i * 0x400;
        }
        Btl_StartUpperEffect( ctx, FXKIND_JETS, 4, entries );
    }
    return 0;
}

/*
================
Btl_EffectJets

The handler of FXKIND_JETS: sprites that shoot out to four sides. Step 1: shows each entry's obj
(animation gfxId, shown 1) and sets its move: from 150 units out from its place at the angle
move.frames to 1000 units out, in 64 frames. Step 2: steps each move until its frames run out, then
drops the obj; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectJets( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of obj->view. R36: declared, unused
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                Btl_CircleMoveXZ( move, move->frames, 1000 );
                move->to.vx = move->pos.vx;
                move->to.vy = move->pos.vy;
                move->to.vz = move->pos.vz;
                Btl_CircleMoveXZ( move, move->frames, 150 );
                move->from.vx = move->pos.vx;
                move->from.vy = move->pos.vy;
                move->from.vz = move->pos.vz;
                Btl_PlaceView( move, &obj->view );
                move->ease = 0;
                move->left = 64;
                move->frames = 64;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( move->left != 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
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

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: one model (0x45) at pos (in whole units), on the ground
================
*/
s32 Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x45;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = pos->vy << 8;
        entries[i].move.from.vz = pos->vz << 8;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 1;
        entries[i].move.ease = 0x40;
        entries[i].move.frames = -1;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_WHIRL, 1, entries );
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
blue 8, and gives the entry the record's timer as its count. Steps 2 and 3: each model turns by
move.ease, widens by move.left << 10 and grows by 0x200; its count and its lit colours move by
timer. In step 2 a count reaching 0x80 holds the colours at 0x80; in step 3 a count reaching 0 drops
the model. When nothing is left step 2 moves on to step 3 with timer negated, and step 3 ends the
record and takes one from btlEffectsLeft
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
                model->color[0] = model->color[1] = 0;
                model->color[2] = 8;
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
                model->view.scale.vx += move->left << 10;
                model->view.scale.vy += 0x200;
                model->view.scale.vz += move->left << 10;
                move->frames += rec->timer;
                if ( model->color[0] ) {
                    model->color[0] += rec->timer;
                }
                if ( model->color[1] ) {
                    model->color[1] += rec->timer;
                }
                if ( model->color[2] ) {
                    model->color[2] += rec->timer;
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
