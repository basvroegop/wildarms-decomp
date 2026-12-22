// 24.c -- BIN\CDEF.BIN entry 11, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef11/24.h"

#include <rand.h>

/*
================
func_8017C024

Starts effect 0x2BC from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x70, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017C024( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x70;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, 0x2BC, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
func_8017C168

Command callback
================
*/
void func_8017C168( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x11, 2, 7, 0x88, 0x88 );
    Btl_StartModelBurst( ctx, target, 2, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

void func_8017C200(void) {
}

/*
================
func_8017C208

Starts effect 0x2BE from unit to target: 16 entries of kind 0x50 from target's place to unit's
(each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C208( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.to = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( unit ) );
    }
    id = Btl_StartUpperEffect( ctx, 0x2BE, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017C34C

Starts effect 0x2BF on target: one entry of kind 0x60, 0x40 frames left
================
*/
s32 func_8017C34C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x60;
    entry.move.left = 0x40;
    id = Btl_StartUpperEffect( ctx, 0x2BF, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017C3BC

Starts effect 0x2C0 on target: 16 entries of kind 0x58 at its place plus its offset, each two
frames after the one before; sound 5
================
*/
s32 func_8017C3BC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x58;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.frames = i * 2;
    }
    id = Btl_StartUpperEffect( ctx, 0x2C0, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256 + 0x14;
        btlEffectArgs[id].unit = target;
    }
    Snd_Play( 5 );
    return 0;
}

void func_8017C500(void) {
}

/*
================
func_8017C508

Effect handler, as cdef12 func_8017CE3C (models flagged clutRow = 2; objects show kind 0x70): as
cdef05 Btl_EffectBeam, but a model that has shrunk to 0 only goes. Each step ends with the camera
on the first entry's place, unless step 2 found nothing left: then the screen fades
(Gfx_SetFade), the record ends, takes one from btlEffectsLeft, is freed and the colours go back
================
*/
void func_8017C508( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->clutRow = 2;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                           entry->move.to.vz, entry->move.to.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                           entry->move.from.vz,
                                                           entry->move.to.vy,
                                                           entry->move.to.vz );
                    model->view.scale.vy = 0;
                    model->view.scale.vx = 0xA000;
                    entry->move.frames = 16;
                    entry->move.left = 16;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        D_8017D720.r = D_8017D720.g = D_8017D720.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017D720.r, D_8017D720.g, D_8017D720.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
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
                    dist = SquareRoot0( dy * dy + dxz * dxz );
                    model->view.scale.vx -= 0x800;
                    model->view.scale.vy = ( dist << 12 ) / 100;
                    move->to = prev;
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
                        Btl_StartPlainEffect( ctx, 0, 0x70, move->pos, 0x7D00 );
                    }
                    if ( move->left > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
        } else {
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    }
}

/*
================
func_8017CA8C

Effect handler (byte twin of main's Btl_EffectAwaken). Step 1: the record moves on; an entry with
a model shows it (Btl_SetModel, flag 0x1) at its place, one with an object shows it (kind
gfxId, 0) on a circle around its place at angle i * 0x1000 / n - 0xA66 and the first entry's
radius (Btl_CircleMoveXY). Step 2: the timer counts down (below 0x7D00); each entry falls by 0x4000
a frame down to height -0x1400. Once it is down, a model shakes by up to 7 units on each axis and
an object plays (anim.shown). When the timer runs out each model is dropped and leaves effect
0x64 (one entry of kind 0x42 at its place), each object is dropped; until then the objects
move round their circle, their scale flickering between 0x2000 and 0x1000 every two frames. The
record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017CA8C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t spawn;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     ground;
    s32                     x;
    s32                     y;
    s32                     z;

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
func_8017CE9C

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x4, model 0) placed, at scale
0x3000, as a 0x20-frame move with 0x20 + i * 4 frames left. Step 2: each entry counts down to
0x20, then (after Btl_FlinchTargetBy on the record's target from its unit at 0x20) moves
(Btl_StepMove) and places its model, turned at random; it is dropped when its frames run
out. The record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017CE9C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->flags |= 0x4;
                model->clutRow = 0;
                Btl_PlaceView( move, &model->view );
                move->left = i * 4 + 0x20;
                move->frames = 0x20;
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x3000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    if ( move->left == 0x20 ) {
                        Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                       btlEffectArgs[rec - btlEffects].unit );
                    }
                    if ( move->left <= 0x20 ) {
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &model->view );
                    } else {
                        move->left--;
                    }
                    model->view.rot.vx = rand() & 0xFFF;
                    model->view.rot.vy = rand() & 0xFFF;
                    model->view.rot.vz = rand() & 0xFFF;
                    if ( move->left > 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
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

/*
================
func_8017D188

Effect handler. Step 1: for each entry that Btl_GetEntryObj finds no model for, colours the
record target's Btl_GetUnitObj object (identity colour matrix, grey 0x40) on its first frame
(64 frames left), then counts it down and drops the colour when it runs out; the record ends
when no entry is left, takes one from btlEffectsLeft and is freed (Btl_FreeEffectObjs). cdef08's
Btl_EffectTargetLight is this function
================
*/
void func_8017D188( btlCtx_t *ctx, btlEffect_t *rec )
{
    MATRIX                  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40 };
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlObj_t                *target;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                target = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target );
                if ( entry->move.left == 0x40 ) {
                    Btl_SetObjLight( target, colours, colour );
                }
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    Btl_ClearObjLight( target );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
    }
}

/*
================
func_8017D394

Effect handler. Step 1: shows each entry's obj (kind gfxId, 1) on a circle of radius
rec->timer around its place, a turn split evenly between the entries from a random start,
colours the unit's Btl_GetUnitObj object (Btl_SetObjPlainLight) and sets D_8017D728 to its height
step. Step 2: each obj spirals in by 2 a frame, swaying up and down, until its radius runs
out; while the last one is still in its outer half the object sinks by D_8017D728. When no
entry is left, drops the colour, ends the record, takes one from btlEffectsLeft and frees it
(Btl_FreeEffectObjs)
================
*/
void func_8017D394( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlObj_t                *target = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit );
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;  // BUG: read after the step-2 loop even when no entry set it
    s32                     i;
    s32                     n;
    s32                     angle;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        // RULE-EXCEPTION: R30, n is the angle step here and the count of what is left in
        // step 2: retail keeps both in one saved register (as cdef06 Btl_EffectGather)
        n = 0x1000 / rec->count;
        angle = rand() & 0xFFF;
        for ( i = 0; i < rec->count; i++, entry++, angle += n ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                setVector( &entry->move.to, angle, angle, rec->timer );
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        Btl_SetObjPlainLight( target );
        D_8017D728 = target->view.scale.vy / 2 / ( rec->timer / 2 ) * 2;
        break;
    case 2:
        n = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vz -= 2;
                if ( move->to.vz >= 0 ) {
                    move->to.vy += 0x40;
                    move->to.vx += 0x100;
                    Btl_CircleMoveXZ( move, move->to.vy, move->to.vz );
                    move->pos.vy = move->from.vy +
                                      ( rsin( move->to.vx ) * move->to.vz / 4096 << 7 );
                    Btl_PlaceView( move, &obj->view );
                    n++;
                }
            }
        }
        if ( move->to.vz >= rec->timer / 2 ) {
            target->view.scale.vy -= D_8017D728;
        }
        if ( !n ) {
            Btl_ClearObjLight( target );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

void func_8017D700(void) {
}
