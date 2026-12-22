// 1C.c -- BIN\CDGD.BIN entry 18, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd18/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a guardianCmds handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D8EC, step 1 grows it to 0xC00 and fades the
colour back over 0x20 frames, steps 2-4 play the animations of the table one after the other
(at step 2 the effect cues, by D_8017D93C, and the model turning to face back; at step 3 of the
other kind the wait for the effects), step 5 fades to white once no effect is left, step 6 waits
for the fade and returns 1. Each frame plays the sound of the loaded animation's D_8017D90C row
on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 done;
    s32 anim;
    s32 k;
    s32 i;

    D_8017D93C = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0xC8;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D8EC[D_8017D93C][0], 4 );
        func_8017C49C( ctx, obj );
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
        if ( !D_8017D93C ) {
            if ( obj->anim.frame == 20 ) {
                func_8017C628( ctx, unit, NULL, &obj->view.trans );
                func_8017C568( ctx, obj );
                setVector( &obj->view.rot, obj->view.rot.vx, obj->view.rot.vy + 0x80,
                           obj->view.rot.vz );
            } else if ( (s16)( obj->view.rot.vy % 4096 ) != 0x800 ) {
                setVector( &obj->view.rot, obj->view.rot.vx, obj->view.rot.vy + 0x80,
                           obj->view.rot.vz );
            }
        } else if ( obj->anim.frame == 10 ) {
            func_8017CBB4( ctx, unit, NULL, &obj->view.trans );
            Btl_SetAnimDone( ctx, 0xB, 1 );
            unit->step++;
            break;
        }
    case 3:
        if ( unit->step == 3 && D_8017D93C ) {
            if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_SetAnimDone( ctx, 0xB, 0 );
            } else if ( obj->anim.frame == 25 ) {
                func_8017D0E8( ctx, NULL, NULL, &obj->view.trans );
                func_8017C5C8( ctx, obj );
                unit->step++;
            }
            break;
        }
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D8EC[D_8017D93C][unit->step - 1];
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
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017D90C[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D90C[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D90C[k][i] ) {
                    Snd_Play( D_8017D90C[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C49C

Sets up the camera moves
================
*/
void func_8017C49C( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C52C

Sets up the camera moves
================
*/
void func_8017C52C( btlCtx_t *ctx )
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
func_8017C568

Sets up the camera moves
================
*/
void func_8017C568( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C5C8

Sets up the camera moves
================
*/
void func_8017C5C8( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C628

Starts effect 0x5FF 4 times on target, the n-th with timer n: 16 entries of kind 0x4F at pos
moved by (0, 0x5000, -0xFA00), their move.frames four times their index
================
*/
s32 func_8017C628( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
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
        id = Btl_StartUpperEffect( ctx, 0x5FF, 16, entries );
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
func_8017C760

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4 and 0x8, colour slot 6) on a circle around its place, angle
(the record's timer << 10) + i * 0x1000 / n (to.vy) at radius 0x46 (to.vz) and height
move.frames << 10, facing out, at scale (0x2000, 0x400) in the grey move.left. Steps 2 and 3:
each entry waits out its move.frames, then grows (and widens its circle) while above -0xA000, else
shrinks, narrows and slows its rise move.ease by 8 a frame; every frame it turns by -0x80 and rises
by move.ease, and its grey moves by move.left. In step 2 a grey reaching 0x80 turns the fade around;
in step 3 the models go once their grey is 0. When nothing is left step 2 moves on to step 3,
and step 3 ends the record and takes one from btlEffectsLeft. Group B holds for it (decision B2):
the unused 0x40 at sp+0x10 is cdef06 func_8017CB60's burst at the same offset
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdef06's Btl_EffectBulletClip)
s32 func_8017C760( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef06 Btl_EffectBulletClip uses it at sp+0x10
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = rec->timer << 10;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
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
                model->flags |= 0x4 | 0x8;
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
                model->flags |= 0x8;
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

/*
================
func_8017CBB4

Starts effect 0x600 four times, four frames apart: 16 entries of kind 0x15 at pos, raised by
0xC8 and moved 0xFA back (in 1/256 units); the records' btlEffectArgs word arg is 4
================
*/
s32 func_8017CBB4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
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
        id = Btl_StartUpperEffect( ctx, 0x600, 16, entries );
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
func_8017CCC0

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind gfxId, 1)
at the record's btlEffectArgs size arg and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames (as cdef06's
Btl_EffectGather). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and takes one from btlEffectsLeft (as cdgd15's func_8017D46C)
================
*/
void func_8017CCC0( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd18 func_8017D1E0 uses it at sp+0x20
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     r;
    s32                     m;
    s32                     n;
    s32                     more;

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
                    model->flags |= 0x1;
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

/*
================
func_8017D0E8

Starts effect 0x601 8 times, four frames apart: 16 entries at pos moved by (0, -0xC800,
-0xFA00), every fourth of kind 0x15 and the others of kind 0x16
================
*/
s32 func_8017D0E8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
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
        id = Btl_StartUpperEffect( ctx, 0x601, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017D1E0

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
gfxId, 0) spread around the first entry's place (Btl_ScatterEntry, by i & 3), after a delay of
i + 1 frames, moving over 16 frames (8 for every fourth), and runs func_8017D480 at that
place. Step 2: counts each delay down and shows the obj (1) when it runs out, then steps its
move until the obj is done and drops it; the record ends when no entry is left, and takes one
from btlEffectsLeft (cdgd02's func_8017D34C with the func_8017D480 call)
================
*/
void func_8017D1E0( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     far;
    s32                     live;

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
        func_8017D480( ctx, &rec->entries[0].move.from );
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

/*
================
func_8017D480

Starts effect 0x629: 1 entry
================
*/
s32 func_8017D480( btlCtx_t *ctx, VECTOR *pos )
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
    id = Btl_StartUpperEffect( ctx, 0x629, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017D52C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4 and 0x8) at its place at scale 0, colour slot 6, grey 8, and
gives the entry the record's timer as its count. Steps 2 and 3: each model turns by move.ease,
widens by move.left << 8 and grows by 0x100; its count and its lit colours move by timer. In
step 2 a count reaching 0x80 holds the colours at 0x80; in step 3 a count reaching 0 drops the
model. When nothing is left step 2 moves on to step 3 with timer negated, and step 3 ends the
record and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D52C( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                move = &entry->move;
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= 0x4 | 0x8;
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
                model->flags |= 0x8;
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
