// btl_fx_foe4.c -- the effects of Cecilia's spells on enemies, last part: Rainbow, Darkness, MP
// Drain, Lucky Shot and their stronger ones (spellNames 56, 59, 60, 62, 70, 92, 93, 95); also of
// the enemy skills of darkness ("Evil Quasar!", "The 7th Moon!", "Graviton!", "Resonance Wave!")
// (BIN\CDEF.BIN entry 12, loaded at 0x8017C000). All names are invented (R7): the spells' own names
// come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 4.
// Text at offset 0x0 of the overlay, formerly 0.c; the file name is invented (R7).

#include "common.h"
#include "cdef12/btl_fx_foe4.h"

#include <rand.h>

/* ===== The spells' effects ===== */

/*
================
Btl_FxRainbow

The spells "Rainbow", "Hi Rainbow" ("All 7 attr. attack"; btl_spellcmd's Btl_SpellCmdRainbow): seven
pairs of a sprite (rainbowSprites) and a beam (model 0x4F, on the pair's CLUT row, rainbowCluts)
that start on a circle around unit and fly to target, the colours from a random one on
(FXKIND_RAINBOW), and sound 0x1A
================
*/
s32 Btl_FxRainbow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
            entries[i].gfxId = rainbowSprites[k / 2];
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
        entries[i].move.ease = rainbowCluts[k / 2];
        k++;
        k %= 14;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_RAINBOW, 14, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
Btl_FxRainbowHit

The hit of "Rainbow": sound 0x1D, a fading burst (0x50) and a flinch. A twin of cdef05's, for
"Negative Rainbow!"
================
*/
void Btl_FxRainbowHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartFadingBurst( ctx, target, 0x10, 2, 0xA, 0x50 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxDarkness

The spells "Darkness", "Dark Ray", "Hi Dark" (btl_spellcmd's Btl_SpellCmdDarkness) and the enemy
skills of darkness (enemySkillKinds[18]: "Evil Quasar!", "The 7th Moon!", "Graviton!", "Resonance
Wave!"): a sprite (0x92) that flies from unit to target, with a beam (model 0x4F) stretched out
behind it (FXKIND_DARKNESS), and sound 0x1A
================
*/
s32 Btl_FxDarkness( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_DARKNESS, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
Btl_FxDarknessHit

The hit of "Darkness" and its family: sound 0x1D, a burst (0x87), a model burst (8) and a flinch
================
*/
void Btl_FxDarknessHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x11, 2, 7, 0x87, 0x87 );
    Btl_StartModelBurst( ctx, target, 8, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxMpDrain

The spell "MP Drain" (btl_spellcmd's Btl_SpellCmdMpDrain): 16 models (0x50) that fly one after the
other from target to unit (FXKIND_MP_DRAIN; as cdef11's Btl_FxLifeDrain)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_FxMpDrain( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_MP_DRAIN, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_FxLuckyShot

The spells "Lucky Shot", "Best Shot" (btl_spellcmd's Btl_SpellCmdLuckyShot): twice a model (0x4F)
with five after-images, thrown from unit to target in an arc through a random point (move.ease in x,
-200..199, move.frames in y, -320..-161; FXKIND_LUCKY_SHOT); timer 0x80, the after-images' colour
================
*/
s32 Btl_FxLuckyShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
        id = Btl_StartUpperEffect( ctx, FXKIND_LUCKY_SHOT, 6, entries );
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
Btl_FxLuckyShotHit

The hit of "Lucky Shot": sound 0x27, a ring (0x53) and a flinch
================
*/
void Btl_FxLuckyShotHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, target, 0x53, 0x53 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectRainbow

The handler of FXKIND_RAINBOW ("Rainbow", "Hi Rainbow"), as cdef05's Btl_EffectNegativeRainbow:
step 1 shows each entry's model (scale 0x8000, 0, on the CLUT row in its move.ease) or its sprite,
for a move of 12 frames after a delay of i / 2 * 4. The back colour lightBackColor goes to 0x20.
Step 2 counts each entry's delay down first (a waiting entry does not count as left); a model then
stretches along its move and narrows by 0x800 to 0, a sprite steps, leaves a plain effect of itself
every fourth frame and goes once its frames run out. When nothing is left, the screen fades from
white (Gfx_SetFade), the record ends, takes one from btlEffectsLeft, is freed and the light goes
back; otherwise the light is on the first entry's place
================
*/
void Btl_EffectRainbow( btlCtx_t *ctx, btlEffect_t *rec )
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
                    model->clutRow = entry->move.ease;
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
Btl_EffectDarkness

The handler of FXKIND_DARKNESS ("Darkness" and its family, the enemy skills of darkness), as
cdef05's Btl_EffectBeam (models on CLUT row 8; sprites leave plain effects 0x92), but a model that
has shrunk to 0 only goes. Each step ends with the light on the first entry's place, unless step 2
found nothing left: then the screen fades from white (Gfx_SetFade), the record ends, takes one from
btlEffectsLeft, is freed and the light goes back
================
*/
void Btl_EffectDarkness( btlCtx_t *ctx, btlEffect_t *rec )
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
                    model->clutRow = 8;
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
Btl_EffectMpDrain

The handler of FXKIND_MP_DRAIN ("MP Drain"), cdef11's Btl_EffectLifeDrain on CLUT row 4. Step 1:
shows each entry's model at its place at scale 0x3000, for a move of 0x20 frames after i * 4
frames. Step 2: each entry counts down to 0x20, makes the record's target flinch there, then moves
(Btl_StepMove), turned at random every frame; it goes when its frames run out. The record ends when
no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectMpDrain( btlCtx_t *ctx, btlEffect_t *rec )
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
Btl_EffectLuckyShot

The handler of FXKIND_LUCKY_SHOT ("Lucky Shot", "Best Shot"). Step 1 plays sound 0x1B and shows
entry 0's model on a random CLUT row (0..7) at move.from, facing move.to (turned half round for a
party target) at scale 0x4000, 0x1000; every later entry is an after-image (CLUT row 6, colour
rec->timer) that waits i * 6 frames. Step 2 flies entry 0 along the arc from move.from to move.to
(Btl_Bezier per axis; the control point is move.ease in x, move.frames in y and 0 in z), the time
counting up by 0x10 to 0x200, facing its way and shrinking by 1/32 a frame; each later entry, once
its wait runs out, shows at entry 0's place with its facing and scale, then fades by 4 a frame and
goes at 0. The record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectLuckyShot( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    SVECTOR rot;
    VECTOR scale;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlEffectEntry_t *first;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;

#ifdef PORT
    // PORT: never set (the BUG below): the after-images do not roll, as entry 0 does not
    rot.vz = 0;
#endif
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
                    model->flags |= MDLF_SHOWN;
                    model->flags |= MDLF_CLUT;
                    model->clutRow = rand() & 0x7;
                    move->pos = move->from;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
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
                    model->flags |= MDLF_CLUT | MDLF_COLOR;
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
                        model->flags |= MDLF_SHOWN;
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
