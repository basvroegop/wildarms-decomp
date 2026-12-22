// btl_guardian_life.c -- the effect of Odoryuk, the Guardian of the Life Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 16, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd16/btl_guardian_life.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunOdoryukCmd

The command of Odoryuk, the Guardian of the Life Rune (guardianCmds[16]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. Its effect, for the
party: puffs, then sprites that drift down all over the field; as the High Guardian the drifting
sprites and a blast. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first animation
of guardianAnims, step 1 grows it to 0xC00, steps 2-4 play the animations of the table one after the
other (at step 2 the camera and effect cues, by highGuardian), step 5 fades to white once no effect
is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the animation it is
in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunOdoryukCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 done;
    s32 anim;
    s32 k;
    s32 i;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x78;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        if ( highGuardian ) {
            Btl_CamEnterHigh( ctx, obj );
        } else {
            Btl_CamEnter( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0xC00 ) {
            unit->step++;
            if ( highGuardian ) {
                Btl_CamGrownHigh( ctx, obj );
            } else {
                Btl_CamGrown( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 20 ) {
                Btl_CamCharge( ctx, obj );
            } else if ( obj->anim.frame == 30 ) {
                Btl_SpawnPuffs( ctx, &obj->view.trans );
            } else if ( obj->anim.frame == 35 ) {
                Btl_CamAttack( ctx, obj );
            }
        } else {
            if ( obj->anim.frame == 20 ) {
                Btl_CamAttackHigh( ctx, obj );
                Btl_SpawnFall( ctx );
            } else if ( obj->anim.frame == 60 ) {
                Btl_SpawnBlast( ctx, &obj->view.trans );
            } else if ( obj->anim.frame == 62 ) {
                Btl_CamBlastHigh( ctx, obj );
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
Btl_CamEnterHigh

The camera as the Guardian comes in (step 0), for the High Guardian: the eye stands still and the
target stays where it is put
================
*/
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x54A00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x16800;
    ctx->cam.moves[CAM_EYE].pos.vz = -0xEC00;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xA800;
    ctx->cam.moves[CAM_AT].to.vz = -0x3A00;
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
    ctx->cam.moves[CAM_EYE].to.vx = -0x24C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0xC200;
    ctx->cam.moves[CAM_EYE].to.vz = -0x14000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = ( obj->view.trans.vy - 0x40 ) << 8;
    ctx->cam.moves[CAM_AT].to.vz = obj->view.trans.vz << 8;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamCharge

The camera as the attack builds up: the eye moves on in 16 frames
================
*/
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x2400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x20000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x12000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye moves on in 16 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x3A400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xF200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x1B000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamEnter

The camera as the Guardian comes in (step 0): the eye swings to its place in 16 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x12800;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x4B400;
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x42800;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B400;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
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

The camera once the Guardian has its full size (the end of step 1): the eye swings to its place in
16 frames and the target stays on the Guardian
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x22A00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x1F400;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x1C00;
    ctx->cam.moves[CAM_EYE].to.vx = -0x25A00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x19000;
    ctx->cam.moves[CAM_EYE].to.vz = -0xEC00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy + 0x10 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = ( obj->view.trans.vz + 0x1A ) << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 16 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x23A00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x7800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x35C00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0x4000;
    ctx->cam.moves[CAM_AT].to.vy = -0xC800;
    ctx->cam.moves[CAM_AT].to.vz = -0xD000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamBlastHigh

The camera as the blast starts, for the High Guardian: the eye and the target move on in 16 frames
================
*/
void Btl_CamBlastHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0xA00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x75800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x1EC00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = 0xBC00;
    ctx->cam.moves[CAM_AT].to.vz = 0x4000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== Puffs ===== */

/*
================
Btl_SpawnPuffs

Starts FXKIND_PUFFS: 16 sprites at the Guardian's head (pos moved by (0, -0xFA00, -0xDC00))
================
*/
s32 Btl_SpawnPuffs( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 0x20;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy - 0xFA00;
        entries[i].move.from.vz = pos->vz - 0xDC00;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_PUFFS, 16, entries );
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
entry is left, and takes one from btlEffectsLeft, running Btl_SpawnFall when none is left (cdgd05's
Btl_EffectPuffs otherwise)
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
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_SpawnFall( ctx );
            }
        }
    }
}

/* ===== The blast ===== */

/*
================
Btl_SpawnBlast

Starts FXKIND_BLAST: one model (0) at pos, 0x136 units back
================
*/
s32 Btl_SpawnBlast( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz - 0x13600;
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

/* ===== Fall ===== */

/*
================
Btl_SpawnFall

Starts FXKIND_FALL eight times: 16 sprites (0x17 and 0x18 by turns) from random points over the back
of the field, that come down to the ground 0x200 units further forward in 0x30 to 0x4F frames, each
a frame after the one before
================
*/
s32 Btl_SpawnFall( btlCtx_t *ctx )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 8; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].flags = 4;
            entries[i].gfxId = ( i & 1 ) + 0x17;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0xFF ) + 0x100 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0xFF ) + 0x200 ) << 8;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x20000;
            entries[i].move.frames = entries[i].move.left = ( rand() & 0x1F ) + 0x30;
            entries[i].move.ease = j * 16 + i;
        }
        Btl_StartUpperEffect( ctx, FXKIND_FALL, 16, entries );
    }
    return 0;
}

/*
================
Btl_EffectFall

The handler of FXKIND_FALL: sprites that drift down on the field one after the other. Step 1: the
record moves on; each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_COLOR) at
its place at size 0x4000 (0x6000 with highGuardian), turned at random (the same angle about all
three axes), grey 4; an entry with an object places it at scale 0. Step 2: an entry counts down its
delay move.ease, and an object shows (animation gfxId, shown 1) when it runs out; then each entry
steps its move: a model turns by 0x80 a frame and brightens by 4 up to 0x80, an object grows by
0x200 a frame up to 0x1000; either goes when its frames run out. When nothing is left the record
ends and takes one from btlEffectsLeft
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
                        if ( obj->anim.scale.vx < 0x1000 ) {
                            obj->anim.scale.vx += 0x200;
                            obj->anim.scale.vy += 0x200;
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
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
