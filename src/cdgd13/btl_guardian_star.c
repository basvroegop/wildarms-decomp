// btl_guardian_star.c -- the attack of Rigdobrite, the Guardian of the Star Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 13, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x20 of the overlay, formerly 20.c; the file name is invented (R7).

#include "common.h"
#include "cdgd13/btl_guardian_star.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunRigdobriteCmd

The command of Rigdobrite, the Guardian of the Star Rune (guardianCmds[13]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: twenty models that fall on the field and break into shards; as the High Guardian sprites
gather at it and a beam shoots over the enemies. Step 0 loads the Guardian (model 0xB) at scale 0
and plays its first animation of guardianAnims, step 1 grows it to 0x1000, step 3 moves it back
until frame 41 and on frame 65 starts the attack (by highGuardian), step 4 waits for the effects,
step 5 turns it and shrinks it away, and each animation of the table that ends starts the next one
(placing the model for it: 0 the far place, others the near one) once no effect is left; step 6
fades to white, step 7 waits for the fade and returns 1. Each frame plays the sound of the animation
it is in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunRigdobriteCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t  *target;
    s32        done;
    s32        k;
    s32        i;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x8C;
        obj->view.trans.vz = -0x172;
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
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 ) {
            if ( obj->anim.frame < 41 ) {
                obj->view.trans.vz += 3;
            } else if ( obj->anim.frame == 65 ) {
                Btl_SetAnimDone( ctx, 0xB, 1 );
                if ( !highGuardian ) {
                    // BUG: target is never set; retail passes whatever $s3 holds
                    Btl_SpawnFall( ctx, unit, target );
                    Btl_CamAttack( ctx, obj );
                } else {
                    group = &ctx->groups.group[ctx->groups.ids[0]];
                    Btl_SpawnGather( ctx, &group->unit[group->ids[0]], &obj->view.trans );
                    Btl_CamAttackHigh( ctx, obj );
                }
                unit->step++;
                break;
            }
        }
    case 4:
        if ( unit->step == 4 ) {
            if ( btlEffectsLeft > 0 ) {
                break;
            }
            btlEffectsLeft = 0;
            Btl_SetAnimDone( ctx, 0xB, 0 );
            Btl_CamLeave( ctx, obj );
            unit->step++;
        }
    case 5:
        if ( unit->step == 5 ) {
            obj->view.rot.vx -= 0x100;
            obj->view.trans.vz -= 0x14;
            obj->view.trans.vy -= 0x14;
            if ( obj->view.scale.vx >= 0x80 ) {
                obj->view.scale.vx -= 0x80;
                obj->view.scale.vy -= 0x80;
                obj->view.scale.vz -= 0x80;
            }
        }
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            if ( guardianAnims[highGuardian][unit->step - 1] >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][unit->step - 1], 4 );
                if ( guardianAnims[highGuardian][unit->step - 1] == 0 ) {
                    setVector( &obj->view.trans, 0, 0, -0x172 );
                } else {
                    setVector( &obj->view.trans, 0, -0x8C, -0xFA );
                }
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

The camera once the Guardian has its full size (the end of step 1): the eye moves on in 32 frames
and the target stays on the Guardian. Nothing calls it (the name follows the other overlays')
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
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
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 32 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x56000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye and the target move on in 32 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x56000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamLeave

The camera as the Guardian leaves (from step 4 to 5): the eye stands still and the target stays
where it is put
================
*/
void Btl_CamLeave( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x56C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xA000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/* ===== The beam ===== */

/*
================
Btl_SpawnBeam

Starts FXKIND_BEAM: from pos over unit's place (x cleared) to 0x3E8 units past it, a sprite (0x7A)
and the beam's model (0x65)
================
*/
s32 Btl_SpawnBeam( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x7A;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x65;
        }
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.to = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( unit ) );
        entries[i].move.to.vx = 0;
        entries[i].move.to.vz += 0x3E800;
    }
    Btl_StartUpperEffect( ctx, FXKIND_BEAM, 2, entries );
    return 0;
}

/*
================
Btl_FxBeamHit

The beam's hit on target: main's bursts of sprites (0x85) and of models (6). Nothing here calls it;
the name follows cdgd11's Btl_FxFreezeBurst, which has the same body, and cdef01's beams
================
*/
void Btl_FxBeamHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartBurst( ctx, target, 0x11, 2, 7, 0x85, 0x85 );
    Btl_StartModelBurst( ctx, target, 6, 2, 0xA );
}

/*
================
Btl_EffectBeam

The handler of FXKIND_BEAM: a beam that stretches over the enemies from the Guardian. Step 1: the
record moves on; each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_CLUT, CLUT
row 6) facing along its move (Btl_AngleTo; pitched by Btl_NegAngleTo less a quarter) at scale
0x6000, 0x6000, 0, over 4 frames; an entry without one shows its object (animation gfxId, shown 1)
over 16. Step 2 counts the record's timer up; each model steps its move but stays at the place
before the step and stretches to half the length of the step (from its start's height,
Btl_MoveLength); once its frames are out it shrinks by 0x400 a frame and goes at 0. Each object
steps and shows Btl_StartPlainEffect's kind 0, 0x7A at its place every fourth frame until its frames
run out. When nothing is left the record ends, takes one from btlEffectsLeft and is freed
================
*/
void Btl_EffectBeam( btlCtx_t *ctx, btlEffect_t *rec )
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
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    model->flags |= MDLF_CLUT;
                    model->clutRow = 6;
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
                                                           entry->move.to.vz ) - 0x400;
                    model->view.scale.vx = model->view.scale.vy = 0x6000;
                    model->view.scale.vz = 0;
                    entry->move.frames = 4;
                    entry->move.left = 4;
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
        rec->timer++;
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
                    move->to = prev;
                    model->view.scale.vz = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 200;
                    if ( move->left == 0 ) {
                        model->view.scale.vx -= 0x400;
                        model->view.scale.vy -= 0x400;
                    }
                    if ( model->view.scale.vx <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( ( move->left & 3 ) == 1 ) {
                        Btl_StartPlainEffect( ctx, 0, 0x7A, move->pos, 0x7D00 );
                    }
                    if ( move->left > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/* ===== Fall ===== */

/*
================
Btl_SpawnFall

Starts FXKIND_FALL twice for unit on target: ten models (2) from random points high over the back of
the field, that come down 0x600 units further forward in 0x20 to 0x2F frames, one frame after the
other
================
*/
s32 Btl_SpawnFall( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 10; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 2;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x60000;
            entries[i].move.frames = entries[i].move.left = ( rand() & 0xF ) + 0x20;
            entries[i].move.ease = j * 16 + i;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_FALL, 10, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_SpawnBurst

Starts main's FXKIND_BURST once at pos: eight sprites (0x6A) that scatter straight up
================
*/
s32 Btl_SpawnBurst( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0x6A;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_BURST, 8, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].flags = FXF_SCATTER_RISE;
        }
    }
    return 0;
}

/*
================
Btl_EffectFall

The handler of FXKIND_FALL: models that come down on the field one after the other. Step 1: the
record moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_COLOR) at
its place, turned at random (the same angle about all three axes), grey 4; lightColor starts at
0x1000. Step 2: each entry counts down its delay move.ease, then steps its move, turns by 0x80 a
frame and brightens by 4 up to 0x80, showing Btl_StartPlainEffect's kind 0, 0x50 at its place every
fourth frame; once its frames run out the model goes and the entry starts Btl_SpawnBurst and
Btl_SpawnShards (delay 5) there. Each frame of step 2 raises lightColor by 0x80 up to 0x4000 and
sets it (Btl_SetLightColor); when nothing is left the record ends and takes one from btlEffectsLeft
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
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                model->flags |= MDLF_COLOR;
                model->color[0] = model->color[1] = model->color[2] = 4;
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
                    model->view.rot.vx += 0x80;
                    model->view.rot.vy += 0x80;
                    model->view.rot.vz += 0x80;
                    if ( entry->move.left != 0 ) {
                        if ( !( entry->move.left & 3 ) ) {
                            Btl_StartPlainEffect( ctx, 0, 0x50, entry->move.pos, 0x7D00 );
                        }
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
                        Btl_SpawnBurst( ctx, &entry->move.pos );
                        Btl_SpawnShards( ctx, &entry->move.pos, 5 );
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

Starts FXKIND_SHARDS once, or twice for the High Guardian (five frames apart): ten models (0x50) at
pos, which show after delay frames
================
*/
void Btl_SpawnShards( btlCtx_t *ctx, VECTOR *pos, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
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
Waits out the record's timer, then shows the model of each entry in use at six times scale (in CLUT
row move.left unless it is negative) and a random turn, spread around the first entry's place
(Btl_ScatterEntry), as a 20-frame move to twice its end point. After that it spins the models a
little faster each frame and shrinks them to nothing over 20 frames; the record ends when no model
is left, and takes one from btlEffectsLeft (as cdgd01's Btl_EffectShards)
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
                entry->move.to.vx *= 2;
                entry->move.to.vy *= 2;
                entry->move.to.vz *= 2;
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

/* ===== Gathering ===== */

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER four times for target, four frames apart: 16 sprites (0x53) at four times their
size around the Guardian (pos in whole units, 0x96 up and 0x8C forward)
================
*/
s32 Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *target, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x53;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = ( pos->vy - 0x96 ) << 8;
        entries[i].move.from.vz = ( pos->vz + 0x8C ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_GATHER, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = 4;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectGather

The handler of FXKIND_GATHER: sprites that come together at a point from all around it, shrinking.
Step 1, after the record's delay: the record moves on; an entry with a model turns it on
(Btl_SetModel, MDLF_SHOWN) and places it, one with an object shows it (animation gfxId, shown 1) at
the record's btlEffectArgs size arg and moves it to its place from a random point up to 7 units off
on each axis, times the entry's number, in 12..43 frames (as cdef06's Btl_EffectGather). Step 2: the
models go when the record's timer runs out; each object moves and shrinks with its frames left and
goes once its move ends; the record ends when nothing is left, and once btlEffectsLeft runs out it
starts Btl_SpawnBeam from the first entry's start
================
*/
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd13 Btl_EffectShards uses it at sp+0x20
    VECTOR           pos;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    s32              i;
    s32              r;
    s32              m;
    s32              n;
    s32              more;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        // R36: copied and never read, as retail (a dead store to the stack, as in cdef06's
        // Btl_EffectGather)
        center = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    Btl_PlaceView( &entry->move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    obj->anim.scale.vx = obj->anim.scale.vy =
                        btlEffectArgs[rec - btlEffects].arg << 12;

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vx = entry->move.pos.vx;
                    entry->move.from.vx = entry->move.pos.vx + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vy = entry->move.pos.vy;
                    entry->move.from.vy = entry->move.pos.vy + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vz = entry->move.pos.vz;
                    entry->move.from.vz = entry->move.pos.vz + n * ( i + 1 );

                    entry->move.left = entry->move.frames = ( rand() & 0x1F ) + 12;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register (as cdef06's Btl_EffectGather)
        n = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    if ( model->used ) {
                        if ( rec->timer <= 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        } else {
                            n++;
                        }
                    }
                } else if ( obj->flags ) {
                    obj->anim.scale.vx = obj->anim.scale.vy =
                        btlEffectArgs[rec - btlEffects].arg *
                            ( entry->move.left << 12 ) / entry->move.frames;
                    more = Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( !more ) {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                    } else {
                        n++;
                    }
                }
            }
        }
        if ( !n ) {
            rec->step = 0;
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_SpawnBeam( ctx, btlEffectArgs[rec - btlEffects].target,
                               &rec->entries[0].move.pos );
            }
        }
    }
}
