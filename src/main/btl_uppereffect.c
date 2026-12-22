// btl_uppereffect.c -- the battle effects from kind 100: their handlers (btlUpperEffectFns)
// Starts at file offset 0x92A00 of WILDARMS.EXE; split in lane 139, which cut btl_armhit.c,
// btl_fastdrawhit.c, btl_enemyhit.c, btl_guardianhit.c and btl_upperstart.c from the start of this
// file (formerly 8CCB8.c) and menu_screen.c from its end. The cuts are group boundaries, see
// reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

// .sbss (Btl_EffectRing and func_800A5AC4 reach its bytes as $gp + 1 and + 2, which aspsx does only
// in the unit's own section, never in a common)
static CVECTOR effectLightColor;  // a colour, r = g = b (Btl_EffectRing, func_800A5AC4)

/* ===== Effects from kind 100: the handlers (btlUpperEffectFns) ===== */

/*
================
Btl_EffectPlain

The handler of the effects of kind 100 (invented name, R7): on its first step it shows each entry
in use; then it counts the timer down and frees the entries whose objects are done, ending the
effect when none is left
================
*/
void Btl_EffectPlain( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            } else if ( obj->flags ) {
                if ( rec->timer <= 0 || !obj->anim.shown ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    live++;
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
Btl_ScatterEntry

Places an entry at pos, moved by a random step of up to 31 << 8 per axis times spread; its second
point is a further step of 4 (or 0/1 by spread) times that (invented name, R7)
================
*/
void Btl_ScatterEntry( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread )
{
    s32 scale = 4;
    s32 r;
    s32 m;
    s32 d;

    if ( far == 0 ) {
        scale = spread != 0;
    }
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vx = entry->move.pos.vx = pos.vx + d * spread;
    entry->move.to.vx = entry->move.pos.vx + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vy = entry->move.pos.vy = pos.vy + d * spread;
    entry->move.to.vy = entry->move.pos.vy + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vz = entry->move.pos.vz = pos.vz + d * spread;
    entry->move.to.vz = entry->move.pos.vz + d * scale;
}

/*
================
Btl_EffectBurst

The handler of the effects of kind 101 (the bursts of Btl_StartBurst; invented name, R7): after the
timer, on its first step it shows each entry around the first entry's start (Btl_ScatterEntry; by
fours when the record's btlEffectArgs flags are below 16), the models at three times their size
with a random frame, each starting one frame after the one before; with flags 2 the unit's object
takes Btl_SetObjPlainLight. Then it turns the models (the faster the less time is left), shrinks
them and moves the entries, freeing the done ones; below 16 it also shrinks the unit's object back
================
*/
void Btl_EffectBurst( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlObj_t            *unitObj;
    VECTOR              pos;
    s32                 arg;
    s32                 phase;
    s32                 done;
    s32                 i;
    s32                 live;
    s32                 frame;

    arg = btlEffectArgs[rec - btlEffects].flags;
    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.from;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            phase = i;
            if ( arg < 16 ) {
                phase = i & 3;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags &= ~0x1;
                model->flags |= 0x4;
                frame = rand() % 7;
                model->clutRow = frame;
                model->view.scale.vz = model->view.scale.vy = model->view.scale.vx = 0x3000;
                Btl_ScatterEntry( entry, pos, i, arg < 16 );
                entry->move.ease = i + 1;
                entry->move.frames = 20;
                entry->move.left = 20;
                Btl_PlaceView( &entry->move, &model->view );
                rec->timer = 20;
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                Btl_ScatterEntry( entry, pos, phase, arg < 16 );
                entry->move.ease = i + 1;
                entry->move.left = entry->move.frames = phase ? 16 : 8;
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
        if ( arg == 2 ) {
            // RULE-EXCEPTION: R25, a callee without a parameter list (btl_target.h)
            Btl_SetObjPlainLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit ) );
        }
        return;
    }
    live = 0;
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
            model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            if ( model->view.scale.vx != 0 ) {
                model->view.scale.vx -= 0x200;
                model->view.scale.vy -= 0x200;
                model->view.scale.vz -= 0x200;
            }
            if ( entry->move.ease != 0 ) {
                if ( --entry->move.ease == 0 ) {
                    model->flags |= 0x1;
                }
                live++;
            } else {
                done = Btl_StepMove( &entry->move );
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( done ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
            }
        } else if ( entry->move.ease != 0 ) {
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
    if ( arg < 16 ) {
        // RULE-EXCEPTION: R25, a callee without a parameter list (btl_target.h)
        unitObj = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit );
        if ( unitObj->view.scale.vx > 0 ) {
            live++;
            if ( ( unitObj->view.scale.vy -= 0x80 ) <= 0 ) {
                unitObj->view.scale.vy = 0;
                unitObj->view.scale.vx -= 0x100;
                if ( ( unitObj->view.scale.vz -= 0x100 ) <= 0 ) {
                    live--;
                    unitObj->view.scale.vz = 0;
                    unitObj->view.scale.vx = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
Btl_EffectModelBurst

The handler of the effects of kind 102 (Btl_StartModelBurst; invented name, R7): after the timer, on
its first step it shows each entry's model at three times its size, turned at random, and places it
around the first entry's end (Btl_ScatterEntry), each 20 frames long; then it turns the models a
little more each frame (the faster the less time is left), shrinks them and moves them, freeing them
at the end
================
*/
void Btl_EffectModelBurst( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    VECTOR              pos;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            Btl_SetModel( entry->objId, entry->gfxId );
            model->flags |= 0x1;
            if ( entry->move.left >= 0 ) {
                model->flags |= 0x4;
                model->clutRow = entry->move.left;
            }
            model->view.scale.vz = model->view.scale.vy = model->view.scale.vx = 0x3000;
            model->view.rot.vx = model->view.rot.vy = model->view.rot.vz = rand() & 0xFFF;
            Btl_ScatterEntry( entry, pos, i, 1 );
            entry->move.frames = 20;
            entry->move.left = 20;
            Btl_PlaceView( &entry->move, &model->view );
            rec->timer = 20;
        }
        return;
    }
    live = 0;
    if ( rec->timer < 0x7D00 ) {
        rec->timer--;
    }
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
            continue;
        }
        model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.scale.vx -= 0x266;
        model->view.scale.vy -= 0x266;
        model->view.scale.vz -= 0x266;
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
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
Btl_EffectSpiral

The handler of the effects of kind 103 (Btl_StartSpiral; invented name, R7): from timer 60 down it
waits, then shows the entries 32 frames long, the models stretched in y and the objects on a circle
around the first entry (Btl_CircleMoveXZ), evenly spaced; then it spins the models, and the objects
circle inwards and rise, with a trail of Btl_StartPlainEffect, freeing them at the centre

The unused 0x40 bytes at sp+0x20 are a declared entry (decision B2: its twin Btl_EffectAwaken fills
one at sp+0x10, the same slot among its locals)
================
*/
void Btl_EffectSpiral( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10, the same slot among its locals
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    btlMove_t           *move;
    s32                 step;
    s32                 angle;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 60 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->view.scale.vy = 0x800;
                move = &entry->move;
                move->to.vy = 0;
                move->frames = 32;
                move->left = 32;
                move->from.vx = move->pos.vx;
                move->to.vx = move->pos.vx;
                move->from.vy = move->pos.vy;
                move->from.vz = move->pos.vz;
                move->to.vz = move->pos.vz;
                Btl_PlaceView( move, &model->view );
                rec->timer = 32;
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        return;
    }
    rand();
    live = 0;
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
            rec->timer--;
            Btl_StepMove( &entry->move );
            model->view.rot.vy += 0x100;
            Btl_PlaceView( &entry->move, &model->view );
            if ( model->used ) {
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                } else {
                    live++;
                }
            }
        } else {
            obj = &btlAnimObjs[entry->objId];
            if ( obj->anim.shown && obj->flags ) {
                move = &entry->move;
                move->pos.vy -= 0x100;
                move->to.vy += 0x100;
                move->to.vz -= 2;
                if ( move->to.vz > 0 ) {
                    live++;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                    Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                } else {
                    move->to.vz = 0;
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
        Btl_FreeEffectObjs( rec );
    }
}

/*
================
Btl_EffectRing

The handler of the effects of kind 104 (Btl_StartRing; invented name, R7): step 1 shows the entries'
objects (kind gfxId, 1) on a circle around the first entry (Btl_CircleMoveXZ), evenly spaced from a
quarter turn, and sets the colours; later steps turn each shown object further round, with a trail
of Btl_StartPlainEffect (kind timer), until it has gone once round; when none is left the record
ends, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs) and the colours go back. While
the record runs, the camera looks at the first entry's place
================
*/
void Btl_EffectRing( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10, the same slot among its locals
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    btlMove_t           *move;
    s32                 step;
    s32                 angle;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0x400;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        effectLightColor.r = effectLightColor.g = effectLightColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, effectLightColor.r, effectLightColor.g, effectLightColor.b, 0, 0,
                           4 );
        Btl_StopLight( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->objId];
                if ( obj->anim.shown ) {
                    move = &entry->move;
                    move->to.vy += 0x100;
                    if ( move->to.vy < 0x1400 ) {
                        live++;
                        Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                       &obj->view );
                        Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}

/*
================
Btl_EffectAbsorb

The handler of the effects of kind 105 (Btl_StartAbsorbEffect; invented name, R7): shows the model
of each entry in use, turned half a turn about y, in the record's colour: the first at its place on
the ground, the others hidden and scattered at random around it (x -0x40..0x3F, y up to 0x3F higher,
z 0..0x7F, in << 9 units) with a delay of their index and 4..11 << 10 frames. Then each model waits
out its delay and shows; all but the first fall by move.left a frame; the colours fade by the
record's step (its timer): up to 0x80 (step 2), then, with the step negated, down to 0 (step 3),
when the record ends and takes one from btlEffectsLeft. The template of cdgd06 Btl_EffectBlast
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectAbsorb( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t              view;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlMove_t           *move;
    s32                 i;
    s32                 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                move = &entry->move;
                if ( i != 0 ) {
                    model->flags &= ~0x1;
                    move->pos.vx += ( ( rand() & 0x7F ) - 0x40 ) << 9;
                    move->pos.vy -= ( rand() & 0x3F ) << 9;
                    move->pos.vz += ( rand() & 0x7F ) << 9;
                    move->left = ( ( rand() & 7 ) + 4 ) << 10;
                    move->frames = i;
                } else {
                    model->flags |= 0x1;
                    move->pos.vy = 0;
                    move->frames = 0;
                }
                Btl_PlaceView( move, &model->view );
                model->view.rot.vy += 0x800;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= 0x8;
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
                    if ( --move->frames == 0 ) {
                        model->flags |= 0x1;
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
                    model->flags |= 0x8;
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

/*
================
Btl_EffectAwaken

The handler of the effects of kind 106 (Btl_StartAwakenEffect; invented name, R7; byte twin of
cdef11 Btl_EffectAwakenCopy). Step 1: the record moves on; an entry with a model shows it
(Btl_SetModel, flag 0x1) at its place, one with an object shows it (kind gfxId, 0) on a circle
around its place at angle i * 0x1000 / n - 0xA66 and the first entry's radius (Btl_CircleMoveXY).
Step 2: the timer counts down (below 0x7D00); each entry falls by 0x4000 a frame down to height
-0x1400. Once it is down, a model shakes by up to 7 units on each axis and an object plays
(anim.shown). When the timer runs out each model is dropped and leaves effect 0x64 (one entry of
kind 0x42 at its place), each object is dropped; until then the objects move round their circle,
their scale flickering between 0x2000 and 0x1000 every two frames. The record ends when no entry is
left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectAwaken( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    btlMove_t           *move;
    s32                 i;
    s32                 angle;
    s32                 step;
    s32                 live;
    s32                 ground;
    s32                 x;
    s32                 y;
    s32                 z;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
                    move = &entry->move;
                    Btl_PlaceView( move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                    move = &entry->move;
                    move->to.vy = angle - 0xA66;
                    move->to.vz = rec->entries[0].move.to.vz;
                    Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                }
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            // RULE-EXCEPTION: R30, one local for the ground height and the "still falling" test:
            // retail keeps -0x1400 in $s3, stores it, and clears that register on landing; a
            // separate flag puts 0 / 1 there and the height in another register
            ground = -0x1400;
            move = &entry->move;
            if ( move->from.vy >= ground ) {
                move->from.vy = ground;
                ground = 0;
            } else {
                move->from.vy += 0x4000;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( !model->used ) {
                    continue;
                }
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                    spawn.flags = 0;
                    spawn.gfxId = 0x42;
                    spawn.move.from = move->pos;
                    Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &spawn );
                } else {
                    x = move->from.vx;
                    if ( !ground ) {
                        x += ( rand() & 7 ) << 8;
                    }
                    move->pos.vx = x;
                    y = move->from.vy;
                    if ( !ground ) {
                        y += ( rand() & 7 ) << 8;
                    }
                    move->pos.vy = y;
                    z = move->from.vz;
                    if ( !ground ) {
                        z += ( rand() & 7 ) << 8;
                    }
                    move->pos.vz = z;
                    Btl_PlaceView( move, &model->view );
                    live++;
                }
            } else {
                if ( !ground ) {
                    obj->anim.shown = 1;
                }
                if ( !obj->flags ) {
                    continue;
                }
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                    move->left++;
                    if ( move->left & 2 ) {
                        obj->anim.scale.vx = obj->anim.scale.vy = 0x2000;
                    } else {
                        obj->anim.scale.vx = obj->anim.scale.vy = 0x1000;
                    }
                    live++;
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
Btl_EffectReflect

The handler of the effects of kind 107 (Btl_StartReflectEffect; invented name, R7): step 1 sets
up each entry's model, step 2 shows them flat and bright (the third one turned), step 3 turns
the second and third ones opposite ways and grows them to full height, step 4 (after the timer
60) shrinks the first one back and fades the others out, ending the effect when none is left
================
*/
void Btl_EffectReflect( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    s32                 i;
    s32                 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        // R36: dead here; the head of steps 3 and 4, where live counts (decision O). US and EU
        // (make eucheck) are exact with it; without it US has a fifth dead-pseudo slot (0x98)
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->flags |= 0x1;
                model->view.scale.vy = 0;
                if ( i == 2 ) {
                    model->view.rot.vx = 0x800;
                }
                Btl_PlaceView( &entry->move, &model->view );
                model->color[0] = model->color[1] = model->color[2] = 0x80;
                model->flags |= 0x8;
            }
        }
        rec->step++;
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                switch ( i ) {
                case 1:
                    model->view.rot.vy -= 0x40;
                    break;
                case 2:
                    model->view.rot.vy += 0x40;
                    break;
                }
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy += 0x80;
                if ( model->view.scale.vy < 0x1000 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->timer = 60;
            rec->step++;
        }
        break;
    case 4:
        entry = rec->entries;
        live = 0;
        rec->timer--;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) || !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            switch ( i ) {
            case 1:
                model->view.rot.vy -= 0x40;
                break;
            case 2:
                model->view.rot.vy += 0x40;
                break;
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( !model->used ) {
                continue;
            }
            if ( i == 0 ) {
                model->view.scale.vy -= 0x80;
                if ( model->view.scale.vy > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            } else {
                if ( model->color[0] ) {
                    model->color[0] -= 8;
                }
                if ( model->color[1] ) {
                    model->color[1] -= 8;
                }
                if ( model->color[2] ) {
                    model->color[2] -= 8;
                }
                model->flags |= 0x8;
                if ( model->color[0] ) {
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

/*
================
Btl_EffectDummyDoll

The handler of the effects of kind 108 (Btl_StartDummyDollEffect; invented name, R7): shows the
model of each entry in use (Btl_SetModel, flags 0x1, 0x4 and 0x8, colour slot 2) at its place at
scale (0x1800, 0x1000, 0x1800), turned half a turn about y, in the record's colour; then fades the
colours by the record's step (its timer): up to 0x80 (step 2), then, with the step negated, down to
0 (step 3), when the record ends, takes one from btlEffectsLeft and, without a unit of its own, hits
the record's target (Btl_StartModelBurst)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectDummyDoll( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t              view;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlMove_t           *move;
    s32                 i;
    s32                 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0x1800;
                model->view.scale.vy = 0x1000;
                model->view.rot.vy += 0x800;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->clutRow = 2;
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
                // R36: dead here, left from the template (Btl_EffectAbsorb's steps 2 and 3 start
                // the same way); as a second set of move it keeps &entry->move out of a loop
                // register of its own in step 1 (US and EU exact only with it)
                move = &entry->move;
                if ( model->color[0] != 0 ) {
                    model->color[0] += rec->timer;
                }
                if ( model->color[1] != 0 ) {
                    model->color[1] += rec->timer;
                }
                if ( model->color[2] != 0 ) {
                    model->color[2] += rec->timer;
                }
                model->flags |= 0x8;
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
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
                if ( btlEffectArgs[rec - btlEffects].unit == NULL ) {
                    Btl_StartModelBurst( ctx, btlEffectArgs[rec - btlEffects].target, 2, 2, 10 );
                }
            }
        }
        break;
    }
}

/*
================
func_800A5AC4

The handler of the effects of kind 109 (func_800A32A4), as cdef05's Btl_EffectFireBreath: plays
sound 0xF every third frame. Step 1: the record moves on and each entry with an object shows it
(kind gfxId, 1) as a 32-frame move; the colour effectLightColor starts at 0x20. Step 2: each object
steps and places its move, shows Btl_StartPlainEffect's kind 0, 0x67 at its place every other
frame, and when its frames run out plays sound 9 and hits the record's target (Btl_StartBurst,
Btl_FlinchTargetBy); when none is left the record ends, takes one from btlEffectsLeft, is freed
(Btl_FreeEffectObjs) and the colours go back. After either step, while the record runs, the camera
looks at the first entry's place
================
*/
void func_800A5AC4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdgd13 Btl_EffectShards uses it at sp+0x20
    VECTOR              pos;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlMove_t           *move;
    s32                 i;
    s32                 live;

    if ( rec->timer % 3 == 0 ) {
        Snd_Play( 0xF );
    }
    rec->timer++;
    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( move, &obj->view );
                move->left = 26;
                move->frames = 32;
            }
        }
        effectLightColor.r = effectLightColor.g = effectLightColor.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, effectLightColor.r, effectLightColor.g, effectLightColor.b, 0, 0,
                           4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( !( move->left & 1 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x67, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    Snd_Play( 9 );
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 4, 0x68,
                                    0x68 );
                    Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ReturnFieldColor( ctx, 0x20 );
            return;
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    }
}

/*
================
Btl_EffectFadeOut

The handler of the effects of kind 110 (Btl_StartFadeOut; invented name, R7): fades the target
unit's two CLUT rows (encounterImageArea's place, down by the unit's slot) through the buffer at
0x8017C000 (rows 0 and 1 saved, rows 2 and 3 the work rows). Step 1 saves the rows (StoreImage).
Step 2 moves each colour's r, g and b by the timer (+2 a frame) toward 0x1F minus itself
until 0x20, with Btl_StartScatteredBurst every 8. Step 3 fades the complement to black by half the
timer (+1 a frame); past 0x3D the record ends, takes one from btlEffectsLeft, fades the screen
(Gfx_SetFade) and clears the unit's scale. The template of cdef05 Btl_EffectInvert
================
*/
// R36: no return value; falls off the end as retail does (implicit int: $v0 is live at the exit,
// so retail leaves case 3's row-loop branch slot empty and moves case 2's back jump, EU the same)
s32 Btl_EffectFadeOut( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlImageArea_t area;
    btlImageArea_t *pa;
    RECT             rect;
    btlUnit_t        *unit;
    btlObj_t         *obj;
    u16              *buf = (u16 *)0x8017C000;
    u16              *src;
    u16              *dst;
    s32              i;
    s32              j;
    s32              r;
    s32              g;
    s32              b;
    s32              tr;
    s32              tg;
    s32              tb;

    area = encounterImageArea;
    pa = &area;
    DrawSync( 0 );
    unit = btlEffectArgs[rec - btlEffects].target;
    pa->clutY += unit->slot;
    switch ( rec->step ) {
    case 1:
        i = 0;
        rec->step++;
        rec->timer = 0;
        for ( ; i < 2; i++ ) {
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            StoreImage( &rect, (u_long *)( buf + i * 0x100 ) );
            DrawSync( 0 );
            pa->clutY += 2;
        }
        break;
    case 2:
        if ( !( rec->timer & 7 ) ) {
            Btl_StartScatteredBurst( ctx, unit, 0x10, 1, 8, 0x84, 0x84 );
        }
        rec->timer += 2;
        if ( rec->timer > 0x20 ) {
            rec->timer = 0;
            rec->step++;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf + i * 0x100;
            dst = buf + ( i + 2 ) * 0x100;
            for ( j = 0; j < 0x100; j++ ) {
                r = *src & 0x1F;
                g = ( *src >> 5 ) & 0x1F;
                b = ( *src >> 10 ) & 0x1F;
                tr = 0x1F - r;
                tg = 0x1F - g;
                tb = 0x1F - b;
                if ( tr < r ) {
                    r -= rec->timer;
                    if ( r < tr ) {
                        r = tr;
                    }
                }
                if ( r < tr ) {
                    r += rec->timer;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->timer;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->timer;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->timer;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->timer;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *src++ & 0x8000 );
            }
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            LoadImage( &rect, (u_long *)( buf + ( i + 2 ) * 0x100 ) );
            DrawSync( 0 );
            pa->clutY += 2;
        }
        break;
    case 3:
        if ( !( rec->timer & 7 ) ) {
            Btl_StartScatteredBurst( ctx, unit, 0x10, 1, 8, 0x84, 0x87 );
        }
        rec->timer++;
        if ( ( rec->timer >> 1 ) > 0x1E ) {
            rec->step = 0;
            btlEffectsLeft--;
            Gfx_SetFade( 0x64, 0x64, 0x64, 0, 0, 0, 1, -1 );
            obj = Btl_GetUnitObj( unit );
            obj->view.scale.vx = obj->view.scale.vy = obj->view.scale.vz = 0;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf + i * 0x100;
            dst = buf + ( i + 2 ) * 0x100;
            for ( j = 0; j < 0x100; j++ ) {
                r = 0x1F - ( *src & 0x1F );
                g = 0x1F - ( ( *src >> 5 ) & 0x1F );
                b = 0x1F - ( ( *src >> 10 ) & 0x1F );
                tr = 0;
                tg = 0;
                tb = 0;
                if ( tr < r ) {
                    r -= rec->timer >> 1;
                    // the targets are 0 here; retail's clamp tests r against 0, not tr (the
                    // test after it keeps its own branch target, so the two tests differ)
                    if ( r < 0 ) {
                        r = 0;
                    }
                }
                if ( r < tr ) {
                    r += rec->timer >> 1;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->timer >> 1;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->timer >> 1;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->timer >> 1;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->timer >> 1;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst = r | ( g << 5 ) | ( b << 10 );
                src++;
                dst++;
            }
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            LoadImage( &rect, (u_long *)( buf + ( i + 2 ) * 0x100 ) );
            DrawSync( 0 );
            pa->clutY += 2;
        }
        break;
    }
}
