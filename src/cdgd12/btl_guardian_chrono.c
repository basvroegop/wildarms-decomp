// btl_guardian_chrono.c -- the attack of Dan Dairam, the Guardian of the Chrono Rune
// (guardianNames, runeNames) (BIN\CDGD.BIN entry 12, loaded at 0x8017C000 while it is summoned):
// its command, the camera and the effects. All names are invented (R7): the Guardian and its rune
// come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 5.
// Text at offset 0x20 of the overlay, formerly 20.c; the file name is invented (R7).

#include "common.h"
#include "cdgd12/btl_guardian_chrono.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunDanDairamCmd

The command of Dan Dairam, the Guardian of the Chrono Rune (guardianCmds[12]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: a portal at the enemies that draws sprites in; as the High Guardian it throws something at
them that ends in a blast. Step 0 loads the Guardian (model 0xB), flat (0x800, 0, 0x800), or at
scale 0 as the High Guardian, and plays its first animation of guardianAnims, step 1 raises it to
height 0x800 (the High Guardian grows in all three), step 7 waits for the camera eye, step 2 runs
the effect cue, steps 2-4 play the animations of the table one after the other, step 5 fades to
white once no effect is left, step 6 waits for the fade and returns 1. Each frame plays the sound of
the animation it is in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunDanDairamCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
        obj->view.trans.vy = -0x4B;
        obj->view.trans.vz = -0xFA;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        if ( !highGuardian ) {
            setVector( &obj->view.scale, 0x800, 0, 0x800 );
            Btl_CamEnter( ctx, obj );
        } else {
            setVector( &obj->view.scale, 0, 0, 0 );
            Btl_CamEnterHigh( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        if ( !highGuardian ) {
            setVector( &obj->view.scale, obj->view.scale.vx, obj->view.scale.vy + 0x80,
                       obj->view.scale.vz );
        } else {
            setVector( &obj->view.scale, obj->view.scale.vx + 0x80,
                       obj->view.scale.vy + 0x80, obj->view.scale.vz + 0x80 );
        }
        if ( obj->view.scale.vy >= 0x800 ) {
            unit->step = 7;
        }
        break;
    case 7:
        if ( ctx->cam.moves[CAM_EYE].left == 0 ) {
            unit->step = 2;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 80 ) {
                Btl_SetAnimDone( ctx, 0xB, 0 );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnPortal( ctx, unit, &group->unit[group->ids[0]] );
                Btl_CamAttack( ctx, obj );
            }
        } else if ( obj->anim.frame == 45 ) {
            group = &ctx->groups.group[ctx->groups.ids[0]];
            Btl_SpawnThrow( ctx, unit, &group->unit[group->ids[0]], &obj->view.trans );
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 24 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xD000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xE000;
    ctx->cam.moves[CAM_EYE].frames = 24;
    ctx->cam.moves[CAM_EYE].left = 24;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C504

Empty; nothing calls it
================
*/
void func_8017C504( void )
{
}

/*
================
func_8017C50C

Empty; nothing calls it
================
*/
void func_8017C50C( void )
{
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 64 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x42400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x34200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x3D000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x9B00;
    ctx->cam.moves[CAM_AT].to.vz = 0x5600;
    ctx->cam.moves[CAM_AT].frames = 64;
    ctx->cam.moves[CAM_AT].left = 64;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamEnterHigh

The camera as the Guardian comes in (step 0), for the High Guardian: the eye swings to its place in
24 frames and the target stays on the Guardian
================
*/
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xD000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xE000;
    ctx->cam.moves[CAM_EYE].frames = 24;
    ctx->cam.moves[CAM_EYE].left = 24;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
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
    ctx->cam.moves[CAM_EYE].to.vx = -0x19C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x10200;
    ctx->cam.moves[CAM_EYE].to.vz = -0x3A000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x6B00;
    ctx->cam.moves[CAM_AT].to.vz = -0x1A00;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== The throw ===== */

/*
================
Btl_SpawnThrow

Starts FXKIND_THROW: one sprite (0x24) from the Guardian's hand (pos moved by (0x1400, -0x3200,
-0xC800)) to target's depth at that height, x cleared; it leaves after 0x73 frames
================
*/
s32 Btl_SpawnThrow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0x24;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx + 0x1400;
        entries[i].move.from.vy = pos->vy - 0x3200;
        entries[i].move.from.vz = pos->vz - 0xC800;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        entries[i].move.to.vx = 0;
        entries[i].move.to.vy = entries[i].move.from.vy;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_THROW, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x73;
    }
    return 0;
}

/*
================
Btl_EffectThrow

The handler of FXKIND_THROW: one thing thrown at the target. Step 1: the record moves on and each
entry with an object shows it (animation gfxId, shown 1) at its place, for 40 frames. Step 2 waits
out the record's timer. Step 3: timer counts up; each object steps its move and bobs above it by
rsin( timer * 51 ) / 10 (in 1/256 units) until its frames run out, then goes and starts
Btl_SpawnBlast at its place (height 0). When nothing is left the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectThrow( btlCtx_t *ctx, btlEffect_t *rec )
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
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                Btl_PlaceView( move, &obj->view );
                move->frames = 40;
                move->left = 40;
            }
        }
        break;
    case 2:
        if ( rec->timer != 0 ) {
            rec->timer--;
        } else {
            rec->step++;
        }
        break;
    case 3:
        live = 0;
        rec->timer++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                move->pos.vy = move->from.vy - ( rsin( rec->timer * 51 ) << 8 ) / 10;
                Btl_PlaceView( move, &obj->view );
                if ( move->left != 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                    Btl_SpawnBlast( ctx, move->pos.vx, 0, move->pos.vz );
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

/* ===== The blast ===== */

/*
================
Btl_SpawnBlast

Starts FXKIND_BLAST: one model (0) at (x, y, z)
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
        entries[i].gfxId = 0;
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

/* ===== The portal ===== */

/*
================
Btl_SpawnPortal

Starts FXKIND_PORTAL at target's place (x cleared): one model (0x54) that stays open for 30 frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_SpawnPortal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x54;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = i * -200;
        entries[i].move.from.vx = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_PORTAL, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x1E;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0xCC;
        effect->entries[0].move.left = 0;
    }
}

/*
================
Btl_EffectPortal

The handler of FXKIND_PORTAL: a ring of models that opens, stays and closes, turning. Step 1: the
record moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_CLUT,
CLUT row 8) at its place with no width or depth, at an angle i * 0x1000 / n and the first entry's
move.to.vz. Then every frame each entry turns by 0x40 and counts up its move.left, starting
Btl_SpawnSwirl at its place every fourth frame; step 2 widens each model by 0x100 a frame while its
vz grows by 4 up to the first entry's move.ease, step 3 waits out the record's timer, step 4 narrows
them again and drops them once vz is down to 0. When no entry is left in a step, the next one
starts; after step 4 the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectPortal( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x80 below model and obj (make eucheck: source); the starters
    // of the family (cdef01, cdef05, cdef08, cdef09, cdef11, cdef12) use entries[2].
    // R36: declared, unused
    btlEffectEntry_t entries[2];
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              angle;
    s32              step;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
                model->flags |= MDLF_CLUT;
                model->clutRow = 8;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x40;
                if ( rec->step == 2 ) {
                    move->to.vz += 4;
                    if ( move->to.vz < rec->entries[0].move.ease ) {
                        live++;
                        model->view.scale.vx += 0x100;
                        model->view.scale.vz += 0x100;
                    }
                } else if ( rec->step == 3 ) {
                    if ( rec->timer != 0 ) {
                        live++;
                        rec->timer--;
                    }
                } else if ( rec->step == 4 ) {
                    move->to.vz -= 4;
                    if ( move->to.vz <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                        model->view.scale.vx -= 0x100;
                        model->view.scale.vz -= 0x100;
                    }
                }
                move->left++;
                if ( !( move->left & 3 ) ) {
                    Btl_SpawnSwirl( ctx, &move->pos, move->to.vz );
                }
            }
        }
        if ( !live ) {
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/* ===== The swirl ===== */

/*
================
Btl_SpawnSwirl

Starts FXKIND_SWIRL: eight sprites around pos, 20 to 83 units up, at random angles, n / 4 to n * 5 /
4 units out
================
*/
s32 Btl_SpawnSwirl( btlCtx_t *ctx, VECTOR *pos, s32 n )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 turn;
    s32 delay;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 0x24;
            entries[i].gfxId = 2;
            turn = rand() & 0xFFF;
            delay = n / 4 + rand() % n;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vz = pos->vz;
            entries[i].move.from.vy = -( ( rand() & 0x3F ) + 0x14 ) << 8;
            entries[i].move.frames = turn;
            entries[i].move.ease = delay;
            entries[i].move.left = ( rand() & 0x1F ) + 0x20;
        }
        Btl_StartUpperEffect( ctx, FXKIND_SWIRL, 8, entries );
    }
    return 0;
}

/*
================
Btl_EffectSwirl

The handler of FXKIND_SWIRL: sprites that spiral in and sink to the ground, shrinking. Step 1: the
record moves on and each entry with an object shows it (animation gfxId, shown 1) on a circle around
its start move.from in x and z: angle move.frames, radius move.ease (in 1/256 units). Step 2: the
record's timer counts up; each object keeps its place on the circle while it sinks by 0x300 a frame
and its scale (anim.scale x and y) shrinks by 0x80; the angle moves by move.left and the radius
narrows by 2 down to 0. An object goes once its scale y is 0 or it has reached the ground. When
nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectSwirl( btlCtx_t *ctx, btlEffect_t *rec )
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
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->pos.vx = move->from.vx
                                  + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vz = move->from.vz
                                  + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vy = move->from.vy;
                Btl_PlaceView( move, &obj->view );
            }
        }
        break;
    case 2:
        live = 0;
        rec->timer++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->pos.vx = move->from.vx
                                  + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vz = move->from.vz
                                  + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vy += 0x300;
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx -= 0x80;
                obj->anim.scale.vy -= 0x80;
                if ( obj->anim.scale.vy != 0 && move->pos.vy < 0 ) {
                    live++;
                    move->frames += move->left;
                    if ( move->ease != 0 ) {
                        move->ease -= 2;
                        if ( move->ease < 0 ) {
                            move->ease = 0;
                        }
                    }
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
