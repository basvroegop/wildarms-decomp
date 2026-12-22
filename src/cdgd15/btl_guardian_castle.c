// btl_guardian_castle.c -- the effect of Zeldukes, the Guardian of the Castle Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 15, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd15/btl_guardian_castle.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunZeldukesCmd

The command of Zeldukes, the Guardian of the Castle Rune (guardianCmds[15]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
effect, for the party: sprites gather at it and pillars of light come down around it; as the High
Guardian a blast ends it. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first
animation of guardianAnims, step 1 grows it to 0x1000 and fades the field to black over 0x20 frames,
steps 2-4 play the animations of the table one after the other (effect cues on frame 1 of step 3 and
frame 5 of step 4), step 5 fades to white once no effect is left, step 6 waits for the fade and
returns 1. Each frame plays the sound of the animation it is in on its cue frames (guardianSounds).
The step-4 cue sits in the template's two arms by highGuardian (cdgd16, cdgd20 give the arms
different cues); here both have the same one, and GCC merges the arms (the register allocation shows
them)
================
*/
s32 Btl_RunZeldukesCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlUnit_t *target;
    s32       done;
    s32       anim;
    s32       k;
    s32       i;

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
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 && obj->anim.frame == 1 ) {
            // BUG: target is never set; retail passes whatever $a3 holds (Btl_SpawnGather does not
            // read it)
            Btl_SpawnGather( ctx, unit, target, &obj->view.trans );
        }
    case 4:
        if ( !highGuardian ) {
            if ( unit->step == 4 && obj->anim.frame == 5 ) {
                Btl_SpawnBarrage( ctx, &obj->view.trans );
                Btl_CamAttack( ctx, obj );
            }
        } else {
            if ( unit->step == 4 && obj->anim.frame == 5 ) {
                Btl_SpawnBarrage( ctx, &obj->view.trans );
                Btl_CamAttack( ctx, obj );
            }
        }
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
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x96 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye and the target move on
in 16 frames. Nothing calls it (the name follows the other overlays')
================
*/
void Btl_CamGrown( btlCtx_t *ctx )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x4AC00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x14200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x34000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x1000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9600;
    ctx->cam.moves[CAM_AT].to.vz = 0x4600;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye and the target move on in 64 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x4AC00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x14200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x34000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0x1000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9600;
    ctx->cam.moves[CAM_AT].to.vz = 0x4600;
    ctx->cam.moves[CAM_AT].frames = 64;
    ctx->cam.moves[CAM_AT].left = 64;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== Rays (without a caller) ===== */

/*
================
Btl_SpawnRays

Starts FXKIND_RAYS for unit on target: one model (0) from the Guardian (pos moved by (0, -0xC800,
-0x5000)) straight ahead to target's depth, on the ground, in 8 frames. Nothing here calls it (as
cdgd10's)
================
*/
s32 Btl_SpawnRays( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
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
            entries[i].move.from.vy = pos->vy - 0xC800;
            entries[i].move.from.vz = pos->vz - 0x5000;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.to.vy = 0;
            entries[i].move.left = 8;
            entries[i].move.frames = 8;
            entries[i].move.to.vx = entries[i].move.from.vx;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_RAYS, 1, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectRays

The handler of FXKIND_RAYS: models that stretch along their way to the target. Step 1: the record
moves on; each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_COLOR, color[0..2]
0x80) facing along its move (Btl_AngleTo; pitched by Btl_NegAngleTo less a quarter), 0x20 wide and
flat. Step 2: while its frames run, each model steps its move but stays at the place before the step
and stretches to a fifth of the length of the step (from its start's height, Btl_MoveLength); then
it widens by 0x200 a frame while color[2], then [1], then [0] count down by 0x10 a frame, and goes.
Each model's height shrinks by 0x200 a frame down to 0. When nothing is left the record ends and
takes one from btlEffectsLeft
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
                model->flags |= MDLF_COLOR;
                model->color[0] = model->color[1] = model->color[2] = 0x80;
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
                model->view.scale.vx = 0x20;
                model->view.scale.vz = 0;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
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
                    model->view.scale.vz = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 500;
                    move->to = prev;
                    live++;
                } else {
                    model->view.scale.vx += 0x200;
                    model->flags |= MDLF_COLOR;
                    if ( model->color[2] != 0 ) {
                        model->color[2] -= 0x10;
                        live++;
                    } else if ( model->color[1] != 0 ) {
                        model->color[1] -= 0x10;
                        live++;
                    } else if ( model->color[0] != 0 ) {
                        model->color[0] -= 0x10;
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
                model->view.scale.vy -= 0x200;
                if ( model->view.scale.vy <= 0 ) {
                    model->view.scale.vy = 0;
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

Starts FXKIND_BLAST: one model (1) on the ground in the middle, at pos's depth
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
        entries[i].gfxId = 1;
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.from.vz = pos->vz;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BLAST, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 4;
    }
    return 0;
}

/*
================
Btl_EffectBlast

The handler of FXKIND_BLAST: models that grow from nothing and light up, then fade. Shows the model
of each entry in use at scale 0, coloured (0, timer, timer) from the record's timer; then grows the
models and turns them by 0x40 a frame, each after its delay move.frames, moving all but the first
back, and fades their colours by the record's timer: up to 0x80 (step 2), then, with the step
negated, down to 0 (step 3), when the record ends and takes one from btlEffectsLeft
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
                model->color[0] = 0;
                model->color[1] = model->color[2] = rec->timer;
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
                model->view.rot.vy += 0x40;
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
                        if ( model->color[1] >= 0x80 ) {
                            model->color[0] = 0;
                            model->color[1] = model->color[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->color[1] == 0 ) {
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

/* ===== The barrage ===== */

/*
================
Btl_SpawnBarrage

Starts FXKIND_BARRAGE around pos (in whole units) on the ground: within 16 units at first, for 60
frames
================
*/
s32 Btl_SpawnBarrage( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = 0;
        entries[i].move.from.vz = pos->vz << 8;
        entries[i].move.left = 16;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BARRAGE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 60;
    }
    return 0;
}

/*
================
Btl_EffectBarrage

The handler of FXKIND_BARRAGE: the attack goes on for as long as its timer runs, at random places
that lie further apart each time. While the record's timer runs, on every other frame starts
Btl_SpawnPillar at a random place around the first entry's start (x and z within its spread
move.left, which then grows by 0x20); then, with highGuardian set, it starts Btl_SpawnBlast at that
start, and the record ends and takes one from btlEffectsLeft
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
        if ( highGuardian ) {
            Btl_SpawnBlast( ctx, &move->from );
        }
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/* ===== Pillars ===== */

/*
================
Btl_SpawnPillar

Starts FXKIND_PILLAR: one model (0x5D) over pos, 0x258 units up
================
*/
void Btl_SpawnPillar( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entry;

    entry.flags = 2;
    entry.gfxId = 0x5D;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = -0x25800;
    entry.move.from.vz = pos->vz;
    Btl_StartUpperEffect( ctx, FXKIND_PILLAR, 1, &entry );
}

/*
================
Btl_EffectPillar

The handler of FXKIND_PILLAR: a tall column that narrows until it is gone. Step 1: shows each
entry's model, placed, at height scale 0x2000, coloured from pillarColors at random. Step 2: places
each model, turned to a random y angle, shrinking by 0x400 a frame in x and z until it is gone, then
drops it; the record ends when no entry is left, and takes one from btlEffectsLeft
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
                model->view.scale.vy = 0x2000;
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
                model->view.rot.vy = rand() & 0xFFF;
                model->view.scale.vx -= 0x400;
                model->view.scale.vz -= 0x400;
                if ( model->view.scale.vz > 0 ) {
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

/* ===== Gathering ===== */

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER four times, four frames apart: 16 sprites (0x4E) at four times their size
around the Guardian (pos raised by 0x8C and moved back by 0xC8 units). unit and target are not read
================
*/
s32 Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x4E;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy - 0x8C00;
        entries[i].move.from.vz = pos->vz - 0xC800;
    }
    for ( i = 0; i < 4; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_GATHER, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = 4;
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
goes once its move ends; the record ends when nothing is left, and takes one from btlEffectsLeft
(cdgd13's Btl_EffectGather without its closing effect)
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
            btlEffectsLeft--;
        }
    }
}
