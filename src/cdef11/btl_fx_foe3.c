// btl_fx_foe3.c -- the effects of Cecilia's spells on enemies, third part: Saint, Life Drain,
// Banish and their stronger ones (spellNames 49, 51, 52, 69, 91, 94); also of the enemy skill "Body
// Power Steal!" (BIN\CDEF.BIN entry 11, loaded at 0x8017C000). All names are invented (R7): the
// spells' own names come from main's tables, the other names say what the code does. Map and
// evidence: reports/overlays.md, section 4.
// Text at offset 0x24 of the overlay, formerly 24.c; the file name is invented (R7).

#include "common.h"
#include "cdef11/btl_fx_foe3.h"

#include <rand.h>

/* ===== The spells' effects ===== */

/*
================
Btl_FxSaint

The spells "Saint", "Glow Blast", "Hi Saint" (btl_spellcmd's Btl_SpellCmdSaint): a sprite (0x70)
that flies from unit to target, with a beam (model 0x4F) stretched out behind it (FXKIND_SAINT), and
sound 0x1A
================
*/
s32 Btl_FxSaint( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_SAINT, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
Btl_FxSaintHit

The hit of "Saint" and its family: sound 0x1D, a burst (0x88), a model burst (2) and a flinch
================
*/
void Btl_FxSaintHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x11, 2, 7, 0x88, 0x88 );
    Btl_StartModelBurst( ctx, target, 2, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017C200

Empty; nothing here or in main calls it
================
*/
void func_8017C200( void )
{
}

/*
================
Btl_FxLifeDrain

The spell "Life Drain" (btl_spellcmd's Btl_SpellCmdLifeDrain) and the enemy skill "Body Power
Steal!" (enemySkillKinds[21]): 16 models (0x50) that fly one after the other from target to unit
(FXKIND_LIFE_DRAIN)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_FxLifeDrain( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_LIFE_DRAIN, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_FxBanish

The start of the spells "Banish", "Hi Vanish" (btl_spellcmd's Btl_SpellCmdBanish): target in a light
of its own for 64 frames (FXKIND_TARGET_LIGHT; as cdef08's Btl_FxDispell)
================
*/
s32 Btl_FxBanish( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x60;
    entry.move.left = 0x40;
    id = Btl_StartUpperEffect( ctx, FXKIND_TARGET_LIGHT, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxBanishHit

The spells "Banish", "Hi Vanish" once the light is over: 16 sprites (0x58) that spiral in on target
while it shrinks (FXKIND_BANISH), and sound 5
================
*/
s32 Btl_FxBanishHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_BANISH, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256 + 0x14;
        btlEffectArgs[id].unit = target;
    }
    Snd_Play( 5 );
    return 0;
}

/*
================
func_8017C500

Empty; nothing here or in main calls it
================
*/
void func_8017C500( void )
{
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectSaint

The handler of FXKIND_SAINT ("Saint" and its family), as cdef12's Btl_EffectDarkness (models on
CLUT row 2; sprites leave plain effects 0x70): as cdef05's Btl_EffectBeam, but a model that has
shrunk to 0 only goes. Each step ends with the light on the first entry's place, unless step 2
found nothing left: then the screen fades from white (Gfx_SetFade), the record ends, takes one from
btlEffectsLeft, is freed and the light goes back
================
*/
void Btl_EffectSaint( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR prev;
    VECTOR next;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;
    s32 dy;
    s32 dxz;
    s32 dist;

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
                    model->clutRow = 2;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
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
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
        } else {
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    }
}

/*
================
Btl_EffectAwakenCopy

A byte twin of main's Btl_EffectAwaken (the "Copy" only keeps the two names apart); nothing here
starts its kind, FXKIND_CDEF11 + 1. Step 1: the record moves on; an entry with a model shows it at
its place, one with a sprite shows it (gfxId, 0) on a circle around its place at angle i * 0x1000 /
n - 0xA66 and the first entry's radius (Btl_CircleMoveXY). Step 2: the timer counts down (below
0x7D00); each entry falls by 0x4000 a frame down to height -0x1400. Once it is down, a model shakes
by up to 7 units on each axis and a sprite plays (anim.shown). When the timer runs out each model
goes and leaves a plain effect (0x42) at its place, each sprite goes; until then the sprites move
round their circle, their scale flickering between 0x2000 and 0x1000 every two frames. The record
ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectAwakenCopy( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t spawn;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;
    s32 ground;
    s32 x;
    s32 y;
    s32 z;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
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
Btl_EffectLifeDrain

The handler of FXKIND_LIFE_DRAIN ("Life Drain", "Body Power Steal!"). Step 1: shows each entry's
model (MDLF_CLUT, CLUT row 0) at its place at scale 0x3000, for a move of 0x20 frames after i * 4
frames. Step 2: each entry counts down to 0x20, makes the record's target flinch there, then moves
(Btl_StepMove), turned at random every frame; it goes when its frames run out. The record ends when
no entry is left, and takes one from btlEffectsLeft. cdef12's Btl_EffectMpDrain is the same handler
on CLUT row 4
================
*/
void Btl_EffectLifeDrain( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                model->flags |= MDLF_CLUT;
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
Btl_EffectTargetLight

The handler of FXKIND_TARGET_LIGHT (named for what it does; "Banish", "Hi Vanish"): for each entry
with a sprite, gives the record target's object a light of its own (an identity colour matrix, back
colour 0x40; Btl_SetObjLight) on its first frame (64 frames left), then counts it down and takes
the light away; the record ends when no entry is left, takes one from btlEffectsLeft and is freed
(Btl_FreeEffectObjs). cdef08's Btl_EffectTargetLight is this function
================
*/
void Btl_EffectTargetLight( btlCtx_t *ctx, btlEffect_t *rec )
{
    MATRIX colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR colour = { 0x40, 0x40, 0x40 };
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlObj_t *target;
    s32 i;
    s32 live;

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
Btl_EffectBanish

The handler of FXKIND_BANISH ("Banish", "Hi Vanish"). Step 1: shows each entry's sprite on a circle
of radius rec->timer around its place, a turn split evenly between the entries from a random start,
gives the unit's object a plain light (Btl_SetObjPlainLight) and sets banishShrink to a step of its
height scale. Step 2: each sprite spirals in by 2 a frame, swaying up and down, until its radius
runs out; while the last one is still in its outer half the object's height shrinks by
banishShrink, to half. When no entry is left, takes the light away, ends the record, takes one from
btlEffectsLeft and frees it (Btl_FreeEffectObjs)
================
*/
void Btl_EffectBanish( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlObj_t *target = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit );
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;  // BUG: read after the step-2 loop even when no entry set it
    s32 i;
    s32 n;
    s32 angle;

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
        banishShrink = target->view.scale.vy / 2 / ( rec->timer / 2 ) * 2;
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
            target->view.scale.vy -= banishShrink;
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

/*
================
func_8017D700

Empty; the handler of kind FXKIND_CDEF11 + 5, which nothing starts
================
*/
void func_8017D700( void )
{
}
