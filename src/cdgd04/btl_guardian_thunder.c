// btl_guardian_thunder.c -- the attack of Nua Shakks, the Guardian of the Thunder Rune
// (guardianNames, runeNames) (BIN\CDGD.BIN entry 4, loaded at 0x8017C000 while it is summoned): its
// command, the camera and the effects. All names are invented (R7): the Guardian and its rune come
// from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd04/btl_guardian_thunder.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunNuaShakksCmd

The command of Nua Shakks, the Guardian of the Thunder Rune (guardianCmds[4]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: a bolt on itself, then arcs to every enemy; as the High Guardian it flies forward and a bolt
strikes every enemy. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first animation
of guardianAnims, step 1 grows it to 0x1000, step 2 runs the cues (by highGuardian): screen flashes,
Btl_SpawnCharge bursts, the effect on every enemy (once as the Guardian, arcsStarted), camera turns,
and as the High Guardian the model moves forward from frame 25 to 54; steps 2-4 play the animations
of the table one after the other, step 5 fades to white once no effect is left, step 6 waits for the
fade and returns 1. Each frame plays the sound of the animation it is in on its cue frames
(guardianSounds)
================
*/
s32 Btl_RunNuaShakksCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
        obj->view.trans.vy = -0x64;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        if ( !highGuardian ) {
            Btl_CamEnter( ctx, obj );
        } else {
            Btl_CamEnterHigh( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            if ( !highGuardian ) {
                Btl_CamGrown( ctx, obj );
            } else {
                Btl_CamGrownHigh( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        arcsStarted = 0;
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 19 || obj->anim.frame == 24 ||
                 obj->anim.frame == 43 || obj->anim.frame == 45 ) {
                Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            } else if ( obj->anim.frame == 20 ) {
                Btl_SpawnCharge( ctx, unit, NULL, &obj->view.trans, -0x118, -0x136 );
            } else if ( obj->anim.frame == 40 ) {
                if ( !arcsStarted ) {
                    arcsStarted = 1;
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the animation
                        // row below, as in cdgd09's handler
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            Btl_SpawnArc( ctx, unit,
                                          &ctx->groups.group[k].unit[group->ids[j]],
                                          &obj->view.trans );
                        }
                    }
                }
                Btl_CamAttack( ctx, obj );
            }
        } else {
            if ( obj->anim.frame == 8 || obj->anim.frame == 12 ||
                 obj->anim.frame == 38 || obj->anim.frame == 42 ) {
                Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            } else if ( obj->anim.frame == 10 ) {
                Btl_SpawnCharge( ctx, unit, NULL, &obj->view.trans, -0xB4, -0xB4 );
                Btl_CamChargeHigh( ctx, obj );
            } else if ( obj->anim.frame == 30 ) {
                Btl_CamAttackHigh( ctx, obj );
            } else if ( obj->anim.frame == 40 ) {
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    k = ctx->groups.ids[i];
                    group = &ctx->groups.group[k];
                    for ( j = 0; j < group->count; j++ ) {
                        Btl_SpawnBolt( ctx, unit, &ctx->groups.group[k].unit[group->ids[j]] );
                    }
                }
            }
            if ( obj->anim.frame >= 25 && obj->anim.frame < 55 ) {
                obj->view.trans.vz += 0x48;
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
    ctx->cam.moves[CAM_EYE].pos.vx = -0x23200;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x10600;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x2EA00;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = ((obj->view.trans.vz + 0xFA) << 8);
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye moves on in 16 frames
and the target moves to the Guardian in 16 frames
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x29A00;
    ctx->cam.moves[CAM_EYE].to.vy = 0;
    ctx->cam.moves[CAM_EYE].to.vz = 0xB200;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0x86 ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = obj->view.trans.vz << 8;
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
    ctx->cam.moves[CAM_EYE].to.vx = -0x15200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x18600;
    ctx->cam.moves[CAM_EYE].to.vz = -0x3D600;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8A00;
    ctx->cam.moves[CAM_AT].to.vz = -0x7000;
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
    ctx->cam.moves[CAM_EYE].pos.vx = -0x15200;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x18600;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x3D600;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x8A00;
    ctx->cam.moves[CAM_AT].pos.vz = -0x7000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrownHigh

The camera once the Guardian has its full size (the end of step 1), for the High Guardian: the eye
moves on in 16 frames and the target moves to the Guardian in 16 frames
================
*/
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x31200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x5600;
    ctx->cam.moves[CAM_EYE].to.vz = -0x19600;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0x40 ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = ((obj->view.trans.vz + 0x28) << 8);
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamChargeHigh

The camera as the attack builds up, for the High Guardian: the eye moves on in 16 frames and the
target moves to the Guardian in 16 frames
================
*/
void Btl_CamChargeHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x18200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x5600;
    ctx->cam.moves[CAM_EYE].to.vz = -0x10800;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0x50 ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = ((obj->view.trans.vz + 0x38) << 8);
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye stands still and the target stays
where it is put
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x2C200;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x5600;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x38800;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0xB400;
    ctx->cam.moves[CAM_AT].pos.vz = 0xFE00;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/* ===== The charge ===== */

/*
================
Btl_SpawnCharge

Starts FXKIND_CHARGE for unit on target: one model (0x5D) at pos moved by (dy, dz), 0x258 units up
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_SpawnCharge( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                      VECTOR *pos, s32 dy, s32 dz )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5D;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = pos->vy + ( dy << 8 ) - 0x25800;
    entry.move.from.vz = pos->vz + ( dz << 8 );
    id = Btl_StartUpperEffect( ctx, FXKIND_CHARGE, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_EffectCharge

The handler of FXKIND_CHARGE: the bolt on the Guardian itself, that flickers for ten frames. Step 1:
shows each entry's model, placed, sized (0xAAA, 0x2000), for 10 frames. Step 2: places each model,
turned to a random y angle, until its frames run out, then drops it; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectCharge( btlCtx_t *ctx, btlEffect_t *rec )
{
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
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = 0xAAA;
                model->view.scale.vy = 0x2000;
                entry->move.left = 10;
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
                model->view.rot.vy = rand() & 0xFFF;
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
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/* ===== Arcs ===== */

/*
================
Btl_SpawnArc

Starts FXKIND_ARC for unit on target: one model (0x5D) from the Guardian's head (pos moved by (0,
-0x8200, -0x7800)) to target; the effect's timer is the way's length
================
*/
void Btl_SpawnArc( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5D;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = pos->vy - 0x8200;
    entry.move.from.vz = pos->vz - 0x7800;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_ARC, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = Btl_MoveLength( &entry.move );
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_EffectArc

The handler of FXKIND_ARC: a bolt that stretches from the Guardian to its target. Step 1: shows each
entry's model (MDLF_SHOWN), placed, 0x400 wide and as tall as the record's timer / 300, turned to
face along its move, for 40 frames. Step 2: each model flickers in width and rocks from side to side
by its frames; at 40 and 20 frames left runs Btl_StartBurst on the record target, and when the
frames run out drops the model; the record ends when no entry is left, and takes one from
btlEffectsLeft
================
*/
void Btl_EffectArc( btlCtx_t *ctx, btlEffect_t *rec )
{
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
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vy = ( rec->timer << 12 ) / 300;
                model->view.scale.vx = 0x400;
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (btl_model.h)
                model->view.rot.vy = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                                       entry->move.to.vz,
                                                       entry->move.to.vx );
                entry->move.left = 0x28;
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
                model->view.scale.vx = ( rand() & 0x1FF ) + 0x400;
                if ( move->left & 1 ) {
                    model->view.rot.vy += 0x400;
                    model->view.rot.vx = Btl_NegAngleTo( move->from.vy,
                                                           move->from.vz,
                                                           move->to.vy,
                                                           move->to.vz ) + 0x800;
                    model->view.rot.vz = 0;
                } else {
                    model->view.rot.vy -= 0x400;
                    model->view.rot.vz = Btl_NegAngleTo( move->from.vy,
                                                           move->from.vz,
                                                           move->to.vy,
                                                           move->to.vz );
                    model->view.rot.vx = 0x800;
                }
                if ( move->left == 40 || move->left == 20 ) {
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 2, 4, 0x6D,
                                   0x5A );
                }
                if ( move->left > 0 ) {
                    move->left--;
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

/* ===== Bolts ===== */

/*
================
Btl_SpawnBolt

Starts FXKIND_BOLT for unit on target: one model (0x5D) 0x258 units above target
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_SpawnBolt( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5D;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy = -0x25800;
    id = Btl_StartUpperEffect( ctx, FXKIND_BOLT, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_EffectBolt

The handler of FXKIND_BOLT: a bolt that comes down on its target. Step 1: shows each entry's model,
placed, at height scale 0x2000, for 0x20 frames. Step 2: places each model, turned to a random y
angle, with Btl_StartBurst's hit on the record's target at 16 frames left, until its frames run out,
then drops it; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectBolt( btlCtx_t *ctx, btlEffect_t *rec )
{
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
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vy = 0x2000;
                entry->move.left = 0x20;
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
                model->view.rot.vy = rand() & 0xFFF;
                if ( entry->move.left == 0x10 ) {
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10,
                                   2, 7, 0x6D, 0x5A );
                }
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
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
