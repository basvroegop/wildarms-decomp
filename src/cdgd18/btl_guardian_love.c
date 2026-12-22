// btl_guardian_love.c -- the effect of Raftina, the Guardian of the Love Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 18, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd18/btl_guardian_love.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunRaftinaCmd

The command of Raftina, the Guardian of the Love Rune (guardianCmds[18]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. Its effect, for the
party: rings that rise around it; as the High Guardian sprites gather at it, then puffs and whirls
come out. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first animation of
guardianAnims, step 1 grows it to 0xC00 and fades the field to black over 0x20 frames, steps 2-4
play the animations of the table one after the other (at step 2 the effect cues, by highGuardian,
and the model turning to face back; at step 3 of the High Guardian the wait for the effects), step 5
fades to white once no effect is left, step 6 waits for the fade and returns 1. Each frame plays the
sound of the animation it is in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunRaftinaCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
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
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 20 ) {
                Btl_SpawnRiseRing( ctx, unit, NULL, &obj->view.trans );
                Btl_CamAttack( ctx, obj );
                setVector( &obj->view.rot, obj->view.rot.vx, obj->view.rot.vy + 0x80,
                           obj->view.rot.vz );
            } else if ( (s16)( obj->view.rot.vy % 4096 ) != 0x800 ) {
                setVector( &obj->view.rot, obj->view.rot.vx, obj->view.rot.vy + 0x80,
                           obj->view.rot.vz );
            }
        } else if ( obj->anim.frame == 10 ) {
            Btl_SpawnGather( ctx, unit, NULL, &obj->view.trans );
            Btl_SetAnimDone( ctx, 0xB, 1 );
            unit->step++;
            break;
        }
    case 3:
        if ( unit->step == 3 && highGuardian ) {
            if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_SetAnimDone( ctx, 0xB, 0 );
            } else if ( obj->anim.frame == 25 ) {
                Btl_SpawnPuffs( ctx, NULL, NULL, &obj->view.trans );
                Btl_CamAttackHigh( ctx, obj );
                unit->step++;
            }
            break;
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 32 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x2B400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x11000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x37000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = ( obj->view.trans.vz + 0xFA ) << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye moves on in 8 frames.
Nothing calls it (the name follows the other overlays')
================
*/
void Btl_CamGrown( btlCtx_t *ctx )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 8;
    ctx->cam.moves[CAM_EYE].left = 8;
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
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x1200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x15000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8800;
    ctx->cam.moves[CAM_AT].to.vz = -0xFA00;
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
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x1200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x15000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8800;
    ctx->cam.moves[CAM_AT].to.vz = -0xFA00;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== The rising rings ===== */

/*
================
Btl_SpawnRiseRing

Starts FXKIND_RISE_RING four times on target, a frame apart: 16 models (0x4F) around the Guardian
(pos moved by (0, 0x5000, -0xFA00)), four frames after each other. The command hands NULL for target
================
*/
s32 Btl_SpawnRiseRing( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                       VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 4; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy + 0x5000;
            entries[i].move.from.vz = pos->vz - 0xFA00;
            entries[i].move.left = 2;
            entries[i].move.frames = i * 4;
            entries[i].move.ease = 0x400;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_RISE_RING, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = j;
            btlEffectArgs[id].unit = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectRiseRing

The handler of FXKIND_RISE_RING: a ring of models that rises in a spiral, widens, then narrows and
fades. Step 1: the record moves on and each entry with a model turns it on (Btl_SetModel,
MDLF_SHOWN, MDLF_CLUT and MDLF_COLOR, CLUT row 6) on a circle around its place, angle (the record's
timer << 10) + i * 0x1000 / n (to.vy) at radius 0x46 (to.vz) and height move.frames << 10, facing
out, at scale (0x2000, 0x400) in the grey move.left. Steps 2 and 3: each entry waits out its
move.frames, then grows (and widens its circle) while above -0xA000, else shrinks, narrows and slows
its rise move.ease by 8 a frame; every frame it turns by -0x80 and rises by move.ease, and its grey
moves by move.left. In step 2 a grey reaching 0x80 turns the fade around; in step 3 the models go
once their grey is 0. When nothing is left step 2 moves on to step 3, and step 3 ends the record and
takes one from btlEffectsLeft. Group B holds for it (decision B2): the unused 0x40 at sp+0x10 is
cdef06 Btl_EffectBulletClip's burst at the same offset
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdef06's Btl_EffectBulletClip)
s32 Btl_EffectRiseRing( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef06 Btl_EffectBulletClip uses it at sp+0x10
    btlEffectEntry_t burst;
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
        angle = rec->timer << 10;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.to.vy = angle;
                entry->move.to.vz = 0x46;
                entry->move.pos.vy = entry->move.frames << 10;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vx = 0x2000;
                model->view.scale.vy = 0x400;
                model->clutRow = 6;
                model->color[0] = model->color[1] = model->color[2] = entry->move.left;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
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
                if ( move->frames != 0 ) {
                    move->frames--;
                } else if ( move->pos.vy > -0xA000 ) {
                    model->view.scale.vx += 0x20;
                    model->view.scale.vy += 0x20;
                    move->to.vz++;
                } else {
                    model->view.scale.vx -= 0x20;
                    model->view.scale.vy -= 0x20;
                    move->to.vz--;
                    if ( move->ease > 0 ) {
                        move->ease -= 8;
                    }
                }
                move->pos.vy -= move->ease;
                move->to.vy -= 0x80;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy,
                                              move->to.vz ),
                               &model->view );
                model->view.rot.vy = -move->to.vy + 0x400;
                if ( model->color[0] ) {
                    model->color[0] += move->left;
                }
                if ( model->color[1] ) {
                    model->color[1] += move->left;
                }
                if ( model->color[2] ) {
                    model->color[2] += move->left;
                }
                model->flags |= MDLF_COLOR;
                if ( rec->step == 2 ) {
                    if ( model->color[0] == 0x80 ) {
                        move->left = -move->left;
                    } else {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( model->color[0] == 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/* ===== Gathering ===== */

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER four times, four frames apart: 16 sprites (0x15) at four times their size
around the Guardian (pos raised by 0xC8 and moved back by 0xFA units). unit and target are not read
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
        entries[i].gfxId = 0x15;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy - 0xC800;
        entries[i].move.from.vz = pos->vz - 0xFA00;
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
goes once its move ends; the record ends when nothing is left, and takes one from btlEffectsLeft (as
cdgd15's Btl_EffectGather)
================
*/
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd18 Btl_EffectPuffs uses it at sp+0x20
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

/* ===== Puffs ===== */

/*
================
Btl_SpawnPuffs

Starts FXKIND_PUFFS eight times, four frames apart: 16 sprites, every fourth 0x15 and the others
0x16, at the point Btl_SpawnGather's come together at. unit and target are not read
================
*/
s32 Btl_SpawnPuffs( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].gfxId = 0x15;
        } else {
            entries[i].gfxId = 0x16;
        }
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy - 0xC800;
        entries[i].move.from.vz = pos->vz - 0xFA00;
    }
    for ( i = 0; i < 8; i++ ) {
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
around the first entry's place (Btl_ScatterEntry, by i & 3), after a delay of i + 1 frames, moving
over 16 frames (8 for every fourth), and runs Btl_SpawnWhirl at that place. Step 2: counts each
delay down and shows the obj (1) when it runs out, then steps its move until the obj is done and
drops it; the record ends when no entry is left, and takes one from btlEffectsLeft (cdgd02's
Btl_EffectPuffs with the Btl_SpawnWhirl call)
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
                    entry->move.ease = i + 1;
                    entry->move.left = entry->move.frames = far ? 16 : 8;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
        Btl_SpawnWhirl( ctx, &rec->entries[0].move.from );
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

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: one model (0x57) at pos, on the ground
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
        entries[i].gfxId = 0x57;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = 0;
        entries[i].move.from.vz = pos->vz;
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
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN, MDLF_CLUT and
MDLF_COLOR) at its place at scale 0, CLUT row 6, grey 8, and gives the entry the record's timer as
its count. Steps 2 and 3: each model turns by move.ease, widens by move.left << 8 and grows by
0x100; its count and its lit colours move by timer. In step 2 a count reaching 0x80 holds the
colours at 0x80; in step 3 a count reaching 0 drops the model. When nothing is left step 2 moves on
to step 3 with timer negated, and step 3 ends the record and takes one from btlEffectsLeft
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
                model->flags |= MDLF_CLUT | MDLF_COLOR;
                model->clutRow = 6;
                model->color[0] = model->color[1] = model->color[2] = 8;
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
                model->view.scale.vx += move->left << 8;
                model->view.scale.vy += 0x100;
                model->view.scale.vz += move->left << 8;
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
