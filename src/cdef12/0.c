// 0.c -- BIN\CDEF.BIN entry 12, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef12/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0x4B0 from unit to target: seven pairs of entries (one of kind D_8017DCD8, one of
kind 0x4F) from unit's place to target's (each plus its offset), spread on a circle, each pair
after its delay D_8017DCD0, starting at a random pair; then sound 0x1A
================
*/
s32 func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[14];
    s32 i;
    s32 k;
    s32 angle;
    s32 id;

    k = ( rand() % 7 ) * 2;
    for ( i = 0; i < 14; i++ ) {
        if ( !( i & 1 ) ) {
            entries[i].flags = 4;
            entries[i].gfxId = D_8017DCD8[k / 2];
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        angle = ( i / 2 ) * 0x249;
        entries[i].move.from.vx += ( rcos( angle ) / 128 ) << 8;
        entries[i].move.from.vy += ( rsin( angle ) / 128 ) << 8;
        entries[i].move.ease = D_8017DCD0[k / 2];
        k++;
        k %= 14;
    }
    id = Btl_StartUpperEffect( ctx, 0x4B0, 14, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
func_8017C258

Command callback
================
*/
void func_8017C258( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartFadingBurst( ctx, target, 0x10, 2, 0xA, 0x50 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C2D0

Starts effect 0x4B1 from unit to target: two entries from the one's place to the other's (each
plus its offset), the first of kind 0x92, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017C2D0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x92;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, 0x4B1, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
func_8017C414

Command callback
================
*/
void func_8017C414( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x11, 2, 7, 0x87, 0x87 );
    Btl_StartModelBurst( ctx, target, 8, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C4AC

Starts effect 0x4B2 from unit to target: 16 entries of kind 0x50 from target's place to unit's
(each plus its offset)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C4AC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, 0x4B2, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017C5F0

Starts effect 0x4B3 from unit to target twice: six entries of kind 0x4F from unit's place to
target's (each plus its offset), each with a random move.ease (-200..199) and frame count
(-320..-161); each record keeps both units, timer 0x80
================
*/
s32 func_8017C5F0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[6];
    btlEffect_t *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 6; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
            entries[i].move.from = Btl_GetUnitMove( unit )->pos;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.left = 0;
            entries[i].move.ease = rand() % 400 - 200;
            entries[i].move.frames = rand() % 160 - 320;
        }
        id = Btl_StartUpperEffect( ctx, 0x4B3, 6, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = 0x80;
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017C7EC

Command callback
================
*/
void func_8017C7EC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, target, 0x53, 0x53 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C854

Effect handler, as cdef05 Btl_EffectNegativeRainbow: step 1 turns each entry's model on (scale
0x8000, 0; its clutRow is the entry's delay) or shows its object, over 12 frames after a delay of i
/ 2 * 4. The light D_8017DCF0 starts at 0x20. Step 2 counts each entry's delay down first (a
waiting entry does not count as left); a model then aims along its step and shrinks by 0x800 to 0,
an object steps, shows Btl_StartPlainEffect's kind 0, gfxId every fourth frame and goes once its
frames run out. When nothing is left, the screen fades (Gfx_SetFade), the record ends, takes one
from btlEffectsLeft, is freed and the colours go back; otherwise the camera looks at the first
entry's place
================
*/
void func_8017C854( btlCtx_t *ctx, btlEffect_t *rec )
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
                    model->clutRow = entry->move.ease;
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
                    model->view.scale.vx = 0x8000;
                    model->view.scale.vy = 0;
                    entry->move.ease = i / 2 * 4;
                    entry->move.frames = 12;
                    entry->move.left = 12;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.ease = i / 2 * 4;
                    entry->move.frames = 12;
                    entry->move.left = 12;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        D_8017DCF0.r = D_8017DCF0.g = D_8017DCF0.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017DCF0.r, D_8017DCF0.g, D_8017DCF0.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( move->ease != 0 ) {
                    move->ease--;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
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
                    if ( !( move->left & 3 ) ) {
                        Btl_StartPlainEffect( ctx, 0, entry->gfxId, move->pos, 0x7D00 );
                    }
                    if ( move->left > 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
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
func_8017CE3C

Effect handler, as cdef05 Btl_EffectBeam (models flagged clutRow = 8; objects show kind 0x92) but
a model that has shrunk to 0 only goes. Each step ends with the camera on the first entry's
place, unless step 2 found nothing left: then the screen fades (Gfx_SetFade), the record ends,
takes one from btlEffectsLeft, is freed and the colours go back
================
*/
void func_8017CE3C( btlCtx_t *ctx, btlEffect_t *rec )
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
                    model->clutRow = 8;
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
        D_8017DCF0.r = D_8017DCF0.g = D_8017DCF0.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017DCF0.r, D_8017DCF0.g, D_8017DCF0.b, 0, 0, 4 );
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
                        Btl_StartPlainEffect( ctx, 0, 0x92, move->pos, 0x7D00 );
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
func_8017D3C0

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x4, model 4) placed, at scale
0x3000, as a 0x20-frame move with 0x20 + i * 4 frames left. Step 2: each entry counts down to
0x20, then (after Btl_FlinchTargetBy on the record's target from its unit at 0x20) moves
(Btl_StepMove) and places its model, turned at random; it is dropped when its frames run out
(cdef11 Btl_EffectLifeDrain with model 4). The record ends when no entry is left, and takes one from
btlEffectsLeft
================
*/
void func_8017D3C0( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->clutRow = 4;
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
func_8017D6AC

Effect handler. Step 1 plays sound 0x1B and moves on; each entry's model shows (Btl_SetModel).
Entry 0 (flags 0x1, 0x4, a random model 0..7) starts its arc at move.from, faces move.to (turned
half round when the record's target has chr set) at scale 0x4000, 0x1000; every later entry
(flags 0x4, 0x8, model 6, colour rec->timer) waits i * 6 frames. Step 2 flies entry 0 along the
arc from move.from to move.to (Btl_Bezier per axis; the peak is move.ease in x, move.frames in y and
0 in z), the time counting up by 0x10 to 0x200, facing its way and shrinking by 1/32 a frame; each
later entry, once its wait runs out, shows at entry 0's place with its facing and scale, then
fades by 4 a frame and goes at 0. The record ends when no entry is left, and takes one from
btlEffectsLeft
================
*/
void func_8017D6AC( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    SVECTOR                 rot;
    VECTOR                  scale;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlEffectEntry_t *first;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;

    switch ( rec->step ) {
    case 1:
        Snd_Play( 0x1B );
        entry = rec->entries;
        rec->step++;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                if ( i == 0 ) {
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->clutRow = rand() & 0x7;
                    move->pos = move->from;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    angle = Btl_AngleTo( move->pos.vz, move->pos.vx,
                                           move->to.vz, move->to.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( move->pos.vy, move->pos.vz,
                                                           move->to.vy, move->to.vz );
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vy = 0x1000;
                    model->view.scale.vx = 0x4000;
                } else {
                    model->flags |= 0xC;
                    model->clutRow = 6;
                    model->color[0] = model->color[1] = model->color[2] = rec->timer;
                    move->left = i * 6;
                }
            }
        }
        break;
    case 2:
        live = 0;
        first = entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( i == 0 ) {
                    angle = Btl_AngleTo( move->pos.vz, move->pos.vx,
                                           move->to.vz, move->to.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( move->pos.vy, move->pos.vz,
                                                           move->to.vy, move->to.vz );
                    rot.vy = model->view.rot.vy;
                    rot.vx = model->view.rot.vx;
                    model->view.scale.vy -= model->view.scale.vy / 32;
                    model->view.scale.vx -= model->view.scale.vx / 32;
                    scale.vy = model->view.scale.vy;
                    scale.vx = model->view.scale.vx;
                    move->pos.vx = Btl_Bezier( move->from.vx / 256, move->ease,
                                                     move->to.vx / 256, move->left ) << 8;
                    move->pos.vy = Btl_Bezier( move->from.vy / 256, move->frames,
                                                     move->to.vy / 256, move->left ) << 8;
                    move->pos.vz = Btl_Bezier( move->from.vz / 256, 0,
                                                     move->to.vz / 256, move->left ) << 8;
                    Btl_PlaceView( move, &model->view );
                    if ( move->left < 0x200 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                    move->left += 0x10;
                } else if ( move->left != 0 ) {
                    if ( --move->left == 0 ) {
                        model->flags |= 0x1;
                        // BUG: rot.vz is never set; entry 0 writes only vx and vy
                        model->view.rot.vx = rot.vx;
                        model->view.rot.vy = rot.vy;
                        model->view.rot.vz = rot.vz;
                        model->view.scale.vx = scale.vx;
                        model->view.scale.vy = scale.vy;
                        move->pos = first->move.pos;
                        Btl_PlaceView( move, &model->view );
                    }
                    live++;
                } else {
                    model->color[0] -= 4;
                    model->color[1] -= 4;
                    model->color[2] -= 4;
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
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
