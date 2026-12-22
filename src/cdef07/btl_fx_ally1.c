// btl_fx_ally1.c -- the effects of Cecilia's spells on allies, first part: Shield, Protect,
// Suction, Hide, Revive, Heal, Field, Dark Blow, Light Blow, Rage, Reflect, Air Screen, Quick and
// their stronger ones (spellNames 0-15, 32, 38, 44, 81, 82) (BIN\CDEF.BIN entry 7, loaded at
// 0x8017C000; also the overlay main loads by default). All names are invented (R7): the spells' own
// names come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 4.
// Text at offset 0x0 of the overlay, formerly 0.c; the file name is invented (R7).

#include "common.h"
#include "cdef07/btl_fx_ally1.h"

#include <rand.h>

/* ===== The shared effects ===== */

/*
================
Btl_SpawnAura

Starts FXKIND_AURA on target: eight models (0x4F) in a ring around its place, that grow up from the
ground; clutRow is their CLUT row, which gives each spell its colour
================
*/
s32 Btl_SpawnAura( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 clutRow )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
        entries[i].move.left = 8;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_AURA, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = clutRow;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
Btl_SpawnMotes

Starts FXKIND_MOTES on target: 16 sprites gfxId that rise from random points within radius of it,
each after a random delay
================
*/
s32 Btl_SpawnMotes( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId,
                    s32 radius )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 angle;
    s32 dist;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = gfxId;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        entries[i].move.from = entries[i].move.to;
        angle = rand() & 0xFFF;
        dist = rand() % radius;
        entries[i].move.from.vx += rcos( angle ) * dist / 4096 << 8;
        entries[i].move.from.vz += rsin( angle ) * dist / 4096 << 8;
        entries[i].move.to.vx = entries[i].move.from.vx;
        entries[i].move.to.vz = entries[i].move.from.vz;
        entries[i].move.from.vy = -( rand() & 0x1F ) << 8;
        entries[i].move.to.vy = entries[i].move.from.vy - ( ( ( rand() & 0x3F ) + 0x10 ) << 8 );
        entries[i].move.left = ( rand() & 0x1F ) + 1;
        entries[i].move.ease = 1;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_MOTES, 16, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
Btl_SpawnSpread

Starts FXKIND_SPREAD on target: count sprites gfxId just above its head, that spread out in a
circle up to radius within timer frames
================
*/
// R36: no return value; falls off the end as retail does (retail keeps $v0 live at the exit:
// an implicit-int definition)
s32 Btl_SpawnSpread( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId,
                     s32 count, s32 radius, s32 timer )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < count; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = gfxId;
        entries[i].arg = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( target );
        entries[i].move.left = i * 2;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SPREAD, count, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = timer;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = radius;
        btlEffectArgs[id].unit = target;
    }
}

/*
================
Btl_SpawnSwell

Starts FXKIND_SWELL on target: one flat model gfxId at its place, that turns and grows up to radius
while it fades (60 frames, or timer if that is longer)
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as Btl_SpawnSpread)
s32 Btl_SpawnSwell( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 gfxId,
                    s32 radius, s32 timer )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = gfxId;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.left = 240;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SWELL, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = timer;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = radius;
        btlEffectArgs[id].unit = target;
    }
}

/*
================
Btl_SpawnHeal

Starts FXKIND_HEAL on unit: 16 sprites gfxId that circle over it and sink to the ground, each two
frames after the one before (cdef06's Btl_SpawnHeal, but timer is not read)
================
*/
s32 Btl_SpawnHeal( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 timer )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = gfxId;
        entries[i].arg = 0;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( unit );
        entries[i].move.left = i * 2;
    }
    n = Btl_StartUpperEffect( ctx, FXKIND_HEAL, 16, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = 0;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER count times on unit, four frames apart: 16 sprites gfxId of the size scale
that fly together to its place. Nothing here calls it (cdef06 and cdef10 use theirs)
================
*/
s32 Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 count, s32 scale )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = gfxId;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_GATHER, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = scale;
        }
    }
    return 0;
}

/* ===== The spells' effects ===== */

/*
================
Btl_FxShield

The spells "Shield", "Hi-Shield" (btl_spellcmd's Btl_SpellCmdShield): four sprites (0x61) that
spread out over target if it has hp (Btl_SpawnSpread), and the aura of CLUT row 2
================
*/
void Btl_FxShield( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( target->hp != 0 ) {
        Btl_SpawnSpread( ctx, unit, target, 0x61, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    Btl_SpawnAura( ctx, unit, target, 2 );
}

/*
================
Btl_FxProtect

The spell "Protect" (btl_spellcmd's Btl_SpellCmdProtect): four sprites (0x62) that spread out over
target if it has hp (Btl_SpawnSpread), and the aura of CLUT row 3
================
*/
void Btl_FxProtect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( target->hp != 0 ) {
        Btl_SpawnSpread( ctx, unit, target, 0x62, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    Btl_SpawnAura( ctx, unit, target, 3 );
}

/*
================
Btl_FxSuction

The spell "Suction" (btl_spellcmd's Btl_SpellCmdSuction): main's absorb effect
================
*/
void Btl_FxSuction( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartAbsorbEffect( ctx, unit, target );
}

/*
================
Btl_FxHide

The spell "Hide" (btl_spellcmd's Btl_SpellCmdHide): a model (0x53) at target's place that opens,
takes target's tint away and closes (FXKIND_HIDE), and motes (0x22) around it
================
*/
s32 Btl_FxHide( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x53;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_HIDE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    Btl_SpawnMotes( ctx, unit, target, 0x22, 0x40 );
    return 0;
}

/*
================
Btl_SpawnRevive

Starts FXKIND_REVIVE on target: 16 sprites (0x3B) in a circle on the ground as wide as target, that
rise one after the other
================
*/
void Btl_SpawnRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x3B;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_REVIVE, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        btlEffectArgs[id].unit = target;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    }
}

/*
================
Btl_FxRevive

The spell "Revive" (btl_spellcmd's Btl_SpellCmdRevive): Btl_SpawnRevive
================
*/
void Btl_FxRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnRevive( ctx, unit, target );
}

/*
================
Btl_FxHeal

The spells "Heal", "Remedy" (btl_spellcmd's Btl_SpellCmdHeal): the healing sprites 0x15
(Btl_SpawnHeal)
================
*/
void Btl_FxHeal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnHeal( ctx, target, 0x15, 0 );
}

/*
================
Btl_FxAwaken

The spell "Awaken": main's awaken effect. Nothing calls it: btl_spellcmd's Btl_SpellCmdAwaken starts
main's effect itself
================
*/
void Btl_FxAwaken( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartAwakenEffect( ctx, unit, target );
}

/*
================
Btl_FxField

The spell "Field" ("50% attribute field"; btl_spellcmd's Btl_SpellCmdField): seven models (0x54),
each in its own CLUT row, that circle around the middle of the field (FXKIND_FIELD)
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as Btl_SpawnSpread)
s32 Btl_FxField( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[7];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 7; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x54;
        entries[i].move.from.vx = entries[i].move.from.vy = entries[i].move.from.vz = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_FIELD, 7, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0x80;
    }
}

/*
================
Btl_FxDarkBlow

The aura of the spell "Dark Blow" (Btl_RunBlowSpell): CLUT row 8
================
*/
void Btl_FxDarkBlow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnAura( ctx, unit, target, 8 );
}

/*
================
Btl_FxLightBlow

The aura of the spell "Light Blow" (Btl_RunBlowSpell): CLUT row 2
================
*/
void Btl_FxLightBlow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnAura( ctx, unit, target, 2 );
}

/*
================
Btl_StepBlowRays

Sets up the n lines from the rays of blowRays around obj's screen position: black at the inner end,
grey at the outer end, the outer end shrinking and the ray turning each frame. Returns the rays
still running. Main's Btl_StepBeatenRays (btl_monster) is this function with its own rays, turning
16 a frame instead of 32
================
*/
s32 Btl_StepBlowRays( btlLine_t *line, s32 n, btlObj_t *obj )
{
    btlRay_t *ray;
    DVECTOR centre;
    s32 len;
    s32 i;
    s32 live;

    centre.vx = obj->screen.xy.vx - 160;
    centre.vy = obj->screen.xy.vy - 120;
    live = 0;
    for ( i = 0; i < n; i++, line++ ) {
        ray = &blowRays[i];
        if ( ray->delay != 0 ) {
            ray->delay--;
            live++;
            setVector( &line->p0, 0, 0, 0 );
            setVector( &line->p1, 0, 0, 0 );
            line->color0.r = 0;
            line->color0.g = 0;
            line->color0.b = 0;
            line->color1.r = 0;
            line->color1.g = 0;
            line->color1.b = 0;
        } else if ( ray->outer != 0 ) {
            len = ray->outer - ray->length;
            if ( len < 0 ) {
                len = 0;
            }
            line->p0.vx = centre.vx + rcos( ray->angle ) * len / 4096;
            line->p0.vy = centre.vy + rsin( ray->angle ) * len / 4096;
            line->p0.vz = 0;
            line->p1.vx = centre.vx + rcos( ray->angle ) * ray->outer / 4096;
            line->p1.vy = centre.vy + rsin( ray->angle ) * ray->outer / 4096;
            line->p1.vz = 0;
            line->color0.r = 0;
            line->color0.g = 0;
            line->color0.b = 0;
            line->color1.r = 0x60;
            line->color1.g = 0x60;
            line->color1.b = 0x60;
            ray->outer -= 24;
            if ( ray->outer < 0 ) {
                ray->outer = 0;
            }
            ray->angle = ( ray->angle + 32 ) % 4096;
            live++;
        }
    }
    return live;
}

/*
================
Btl_RunBlowSpell

The command handler of the spells "Dark Blow" and "Light Blow" (btl_spellcmd's Btl_SpellCmdBlow):
step 0 turns the camera, starts the spell's aura (Btl_FxDarkBlow, Btl_FxLightBlow) and a set of 64
lines, blowRays with random lengths, angles and start delays around the target; step 1 redraws them,
restarting each ray that ran out, until no effect is left, then frees the lines and casts the spell
(Btl_CastSpell); step 2 waits for btlMsgBox. As main's btl_monster handler around Btl_StepBeatenRays
================
*/
s32 Btl_RunBlowSpell( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlUnit_t *target;
    btlLine_t *lines;
    s32 done;
    s32 i;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SupportSpellShot( ctx, unit );
        if ( unit->cmd->action == SPELL_DARK_BLOW ) {
            Btl_FxDarkBlow( ctx, unit, target );
            lines = Btl_NewLineSet( 0, 64, 9, 2 )->lines;
        } else {
            Btl_FxLightBlow( ctx, unit, target );
            lines = Btl_NewLineSet( 0, 64, 9, 1 )->lines;
        }
        for ( i = 0; i < 64; i++ ) {
            blowRays[i].length = rand() % 50 + 100;
            blowRays[i].outer = 200;
            blowRays[i].angle = rand() % 4096;
            blowRays[i].delay = i + rand() % 10;
        }
        Btl_StepBlowRays( lines, 64, Btl_GetUnitObj( target ) );
        break;
    case 1:
        lines = btlLineSets->lines;
        Btl_StepBlowRays( lines, 64, Btl_GetUnitObj( target ) );
        for ( i = 0; i < 64; i++ ) {
            if ( blowRays[i].outer == 0 ) {
                blowRays[i].length = rand() % 50 + 100;
                blowRays[i].outer = 200;
                blowRays[i].angle = rand() % 4096;
                blowRays[i].delay = 0;
            }
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_FreeLineSets();
            Btl_CastSpell( ctx );
        }
        break;
    case 2:
        if ( btlMsgBox.state == 0 ) {
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_FxRage

The spells "Rage", "Anger" (btl_spellcmd's Btl_SpellCmdRage): motes (0x52) and a flat model (0x51)
that grows under target
================
*/
void Btl_FxRage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnMotes( ctx, unit, target, 0x52, 0x40 );
    Btl_SpawnSwell( ctx, unit, target, 0x51, Btl_GetUnitRadius( target ) / 256, 0x3C );
}

/*
================
Btl_FxReflect

The spells "Reflect", "Hi-Reflect" (btl_spellcmd's Btl_SpellCmdReflect): main's reflect effect
================
*/
void Btl_FxReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartReflectEffect( ctx, unit, target );
}

/*
================
Btl_FxAirScreen

The spells "Air Screen", "Hi-Screen" (btl_spellcmd's Btl_SpellCmdAirScreen): motes (0xC) and a
whirling model (0x47) at target's place (FXKIND_AIR_SCREEN)
================
*/
s32 Btl_FxAirScreen( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[1];
    s32 i;
    s32 id;

    Btl_SpawnMotes( ctx, unit, target, 0xC, 0x60 );
    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x47;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        entries[i].move.left = 4;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_AIR_SCREEN, 1, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
Btl_FxQuick

The spell "Quick" (btl_spellcmd's Btl_SpellCmdQuick): four sprites (0x64) that spread out over
target if it has hp (Btl_SpawnSpread), and the aura of CLUT row 6
================
*/
void Btl_FxQuick( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( target->hp != 0 ) {
        Btl_SpawnSpread( ctx, unit, target, 0x64, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    Btl_SpawnAura( ctx, unit, target, 6 );
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectAura

The handler of FXKIND_AURA (named for what it does; "Shield", "Protect", "Dark Blow", "Light Blow",
"Quick"): models in a ring around the unit that grow up from the ground. Step 1 shows each entry's
model on a circle around its place (angle i * 0x1000 / n in to.vy, radius 0x32 in to.vz,
Btl_CircleMoveXZ), turned outward, at height scale 0 and in the grey move.left, on the CLUT row in
the record's timer; the field goes to 0x40 over 16 frames, the back colour to the models' and the
light to the record's unit. Steps 2 and 3: the ring turns by 0x80 a frame, the models grow by 0x100
in height and their colour moves by move.left, up to 0x80 in step 2 and back to 0 in step 3, where
they go; the back colour follows the models. Then the record ends and takes one from
btlEffectsLeft; the last one sets the colours and the light back.
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectAura( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;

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
                entry->move.to.vy = angle;
                entry->move.to.vz = 0x32;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                 entry->move.to.vz ),
                               &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = 0;
                model->clutRow = rec->timer;
                model->color[0] = model->color[1] = model->color[2] = entry->move.left;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
            }
        }
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, model->color[0], model->color[1], model->color[2], 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
        pos = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].unit )->pos;
        Btl_PlaceLight( ctx, pos );
        break;
    case 2:
    case 3:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    entry->move.to.vy -= 0x80;
                    Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                     entry->move.to.vz ),
                                   &model->view );
                    model->view.rot.vy = -entry->move.to.vy + 0x400;
                    model->view.scale.vy += 0x100;
                    if ( model->color[0] ) {
                        model->color[0] += entry->move.left;
                    }
                    if ( model->color[1] ) {
                        model->color[1] += entry->move.left;
                    }
                    if ( model->color[2] ) {
                        model->color[2] += entry->move.left;
                    }
                    model->flags |= MDLF_COLOR;
                    if ( rec->step == 2 ) {
                        if ( model->color[0] == 0x80 ) {
                            entry->move.left = -entry->move.left;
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
                Btl_SetLightColor( ctx, model->color[0], model->color[1], model->color[2], 0, 0,
                               4 );
                pos = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].unit )->pos;
                Btl_PlaceLight( ctx, pos );
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
            } else {
                rec->step = 0;
                if ( --btlEffectsLeft <= 0 ) {
                    btlEffectsLeft = 0;
                    Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                    Btl_ReturnLight( ctx, 0x20 );
                    Btl_ReturnFieldColor( ctx, 0x20 );
                }
            }
        }
        break;
    }
}

/*
================
Btl_EffectMotes

The handler of FXKIND_MOTES (named for what it does): shows the sprite of each entry in use,
hidden; then each entry counts down its delay move.left while move.ease is set, starts its
animation and rises for 16 frames; it goes once its animation has ended. The record ends when no
entry is left; it takes one from btlEffectsLeft.
================
*/
void Btl_EffectMotes( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    s32 i;
    s32 live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
    } else {
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left != 0 && entry->move.ease != 0 ) {
                    if ( --entry->move.left == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                        entry->move.ease = 0;
                        entry->move.left = 16;
                        entry->move.frames = 16;
                    } else {
                        live++;
                    }
                } else if ( obj->flags ) {
                    Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( !obj->anim.shown ) {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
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
    }
}

/*
================
Btl_EffectSpread

The handler of FXKIND_SPREAD and FXKIND_SWELL (named for what it does): things that spread out flat
from one place. Step 1: an entry with a model shows it flat (Btl_SetModel, MDLF_SHOWN and
MDLF_COLOR) at scale (0, 0x1000, 0) in the grey move.left, one with a sprite shows it (gfxId, 1) on
a circle around its place, angle i * 0x1000 / n (to.vy) at the first entry's radius (to.vz). Step
2, while the record's timer runs or an entry's move.left is set: each model turns by 0x40 and grows
by 0x400 a frame in x and z up to the first entry's move.ease * 64, fading by 4 a frame while
move.left is set; each sprite's circle widens by 4 up to the first entry's move.ease, and once the
timer has run out the sprites go. The record ends when nothing is left and takes one from
btlEffectsLeft (the template of cdef06's Btl_EffectBulletClip).
================
*/
void Btl_EffectSpread( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef06 Btl_EffectBulletClip uses it at sp+0x10
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    Btl_PlaceView( &entry->move, &model->view );
                    model->view.scale.vy = 0x1000;
                    model->view.scale.vx = model->view.scale.vz = 0;
                    model->color[0] = model->color[1] = model->color[2] = entry->move.left;
                    model->flags |= MDLF_COLOR;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    move = &entry->move;
                    move->to.vy = angle;
                    move->to.vz = rec->entries[0].move.to.vz;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        break;
    case 2:
        if ( rec->timer != 0 ) {
            rec->timer--;
        }
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    if ( rec->timer != 0 || move->left != 0 ) {
                        model->view.rot.vy += 0x40;
                        model->view.scale.vx += 0x400;
                        model->view.scale.vz += 0x400;
                        if ( model->view.scale.vz >= rec->entries[0].move.ease << 6 ) {
                            model->view.scale.vx = rec->entries[0].move.ease << 6;
                            model->view.scale.vz = rec->entries[0].move.ease << 6;
                        }
                        Btl_PlaceView( move, &model->view );
                        if ( move->left != 0 ) {
                            if ( model->color[0] ) {
                                model->color[0] -= 4;
                            }
                            if ( model->color[1] ) {
                                model->color[1] -= 4;
                            }
                            if ( model->color[2] ) {
                                model->color[2] -= 4;
                            }
                            model->flags |= MDLF_COLOR;
                            if ( model->color[0] ) {
                                live++;
                            }
                        } else {
                            live++;
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                } else if ( rec->timer != 0 ) {
                    move = &entry->move;
                    move->to.vz += 4;
                    if ( move->to.vz >= rec->entries[0].move.ease ) {
                        move->to.vz = rec->entries[0].move.ease;
                    }
                    live++;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &obj->view );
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

/*
================
Btl_EffectHeal

The handler of FXKIND_HEAL ("Heal", "Remedy"). Step 1: the record moves on and each entry shows its
object (gfxId, 1) on a circle around its place: angle i * 0x1000 / n (to.vy) at the first entry's
radius (to.vz), Btl_CircleMoveXZ; the back colour goes to 0x40 and the light to the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first entry's
move.ease, then waits out its frames; then it sinks by 0x600 a frame to the ground, where its
object stops, and one entry picked at random leaves a plain effect of the next sprite (gfxId + 1)
at its place (while the record's timer is not negative). The light follows the first entry still
playing; the record ends when none is left, takes one from btlEffectsLeft, is freed
(Btl_FreeEffectObjs) and the light goes back. B2 holds for the unused 0x40 (cdef06
Btl_EffectBulletClip's burst). A byte twin of cdef06's and cdef10's
================
*/
void Btl_EffectHeal( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;
    s32 pick;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = angle;
                entry->move.to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, 0x40, 0x40, 0x40, 0, 0, LIGHTF_BACK );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
    } else {
        entry = rec->entries;
        pick = rand() % rec->count;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->objId];
                if ( obj->anim.shown ) {
                    entry->move.to.vz += 4;
                    move = &entry->move;
                    if ( move->to.vz >= rec->entries[0].move.ease ) {
                        move->to.vz = rec->entries[0].move.ease;
                        if ( move->left != 0 ) {
                            move->left--;
                        } else {
                            if ( move->pos.vy < 0 ) {
                                move->pos.vy += 0x600;
                            } else {
                                obj->anim.shown = 0;
                            }
                            if ( i == pick && rec->timer >= 0 ) {
                                Btl_StartPlainEffect( ctx, 0, entry->gfxId + 1, move->pos, 0x7D00 );
                            }
                        }
                    }
                    Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy,
                                                  move->to.vz ),
                                   &obj->view );
                    live++;
                }
            }
        }
        if ( live ) {
            Btl_PlaceLight( ctx, rec->entries[rec->count - live].move.pos );
        } else {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
        }
    }
}

/*
================
Btl_EffectGather

The handler of FXKIND_GATHER (named for what it does; nothing here starts it): sprites that fly
together to a place and shrink. Step 1, after the record's delay: the record moves on; an entry
with a model turns it on (Btl_SetModel, MDLF_SHOWN) and places it, one with an object shows it
(gfxId, 1) at the size arg of the record's btlEffectArgs and moves it to its place from a random
point up to 7 units off on each axis, times the entry's number, in 12..43 frames; the back colour
lightBackColor starts at 0x20 and the light goes to the first entry's place (at height 0). Step 2:
the models go when the record's timer runs out; each object moves and shrinks with its frames left
and goes once its move ends; while something is left the back colour grows by one up to 0x80, else
the record ends, and once btlEffectsLeft runs out the light goes back.
================
*/
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR center;
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    s32 i;
    s32 r;
    s32 m;
    s32 n;
    s32 more;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        // R36: copied and never read, as retail (a dead store to the stack; func_8017D7F0 in
        // cdef00 has the same)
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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
        pos = rec->entries[0].move.to;
        pos.vy = 0;
        Btl_PlaceLight( ctx, pos );
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register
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
        if ( n ) {
            if ( lightBackColor.r < 0x80 ) {
                lightBackColor.r++;
                lightBackColor.g++;
                lightBackColor.b++;
                Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                                   LIGHTF_BACK );
            }
            pos = rec->entries[0].move.to;
            pos.vy = 0;
            Btl_PlaceLight( ctx, pos );
        } else {
            rec->step = 0;
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                Btl_ReturnLight( ctx, 0x20 );
            }
        }
    }
}

/*
================
Btl_EffectHide

The handler of FXKIND_HIDE ("Hide"). Step 1 shows each entry's model at its place with no width or
depth scale; the back colour hideBackColor starts at 0x20 and the light goes to the first entry's
place. Step 2: each model grows by 0x100 in width and depth until 0x1000. Step 3 waits while the
target's object still has its tint on (flags 0x20). Step 4: each model shrinks by 0x100 and goes at
0. The back colour brightens to 0x80 in steps 2 and 3 and dims to 0x20 in step 4. When nothing
counts as left the record moves on; after step 2 the target gets tint mode 4 (Btl_SetObjTint)
unless it has no character, no hp or the magic is blocked (Btl_IsMagicBlocked), else step 3 is
skipped; after step 4 the record ends, takes one from btlEffectsLeft and sets the colours and the
light back
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectHide( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    // R36: declared, unused; cdef07 Btl_EffectAura uses it at sp+0x60
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlUnit_t *target = btlEffectArgs[rec - btlEffects].target;
    btlEffectEntry_t *entry;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
            }
        }
        hideBackColor.r = hideBackColor.g = hideBackColor.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, hideBackColor.r, hideBackColor.g, hideBackColor.b, 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
    case 3:
    case 4:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( rec->step == 2 ) {
                    model->view.scale.vx += 0x100;
                    model->view.scale.vz += 0x100;
                    if ( model->view.scale.vx < 0x1000 ) {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( Btl_GetUnitObj( target )->flags & 0x20 ) {
                        live++;
                    }
                } else if ( rec->step == 4 ) {
                    model->view.scale.vx -= 0x100;
                    model->view.scale.vz -= 0x100;
                    if ( model->view.scale.vx <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( rec->step == 4 ) {
            if ( hideBackColor.r > 0x20 ) {
                Btl_SetLightColor( ctx, --hideBackColor.r, --hideBackColor.g, --hideBackColor.b, 0,
                                   0, LIGHTF_BACK );
            }
        } else if ( hideBackColor.r < 0x80 ) {
            Btl_SetLightColor( ctx, ++hideBackColor.r, ++hideBackColor.g, ++hideBackColor.b, 0, 0,
                               LIGHTF_BACK );
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        if ( !live ) {
            if ( rec->step == 2 ) {
                if ( target->chr && target->hp
                     && !Btl_IsMagicBlocked( ctx, btlEffectArgs[rec - btlEffects].unit ) ) {
                    Btl_SetObjTint( ctx, Btl_GetUnitObjId( target ), 4, Btl_GetUnitSlot( target ) );
                } else {
                    rec->step++;
                }
            }
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
                Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                Btl_ReturnLight( ctx, 0x20 );
                Btl_ReturnFieldColor( ctx, 0x20 );
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef07/nonmatchings/btl_fx_ally1", Btl_EffectRevive);
#ifdef NON_MATCHING
/*
================
Btl_EffectRevive

The handler of FXKIND_REVIVE ("Revive"). Step 1: the record moves on; the entries' objects show
(gfxId, 1) on a circle (Btl_CircleMoveXZ, angle i * 0x1000 / n, radius arg of the record's
btlEffectArgs) on the ground, each to rise from its place to height -0x9600 in 32 frames, started
after 4 * k frames in a shuffled order k; the field darkens, the back colour goes to 0x20, the
light to the first entry's end and the unit's object takes colour mode 5 (Btl_SetObjTint). Step 2:
each entry counts down, then moves and leaves a plain effect (0x3C) at its place every eighth
frame; once its frames run out it goes; the record ends when no entry is left, takes one from
btlEffectsLeft and the colours go back
NON_MATCHING: a byte twin of cdef06's Btl_EffectRevive, and its draft: the walls and what was tried
are noted there
================
*/
void Btl_EffectRevive( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR center;     // group B: the unused 16 bytes of retail's frame, as in cdef06
    VECTOR pos;
    s16 order[16];
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlUnit_t *unit = btlEffectArgs[rec - btlEffects].unit;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 a;
    s32 b;
    s32 t;
    s32 angle;
    s32 step;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 15; i >= 0; i-- ) {
            order[i] = i;
        }
        for ( i = 0; i < 16; i++ ) {
            a = rand() % 16;
            b = rand() % 16;
            t = order[a];
            order[a] = order[b];
            order[b] = t;
        }
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, angle,
                                              btlEffectArgs[rec - btlEffects].arg ),
                               &obj->view );
                entry->move.from = entry->move.pos;
                entry->move.to = entry->move.pos;
                entry->move.to.vy = -0x9600;
                entry->move.frames = 32;
                entry->move.left = order[i] * 4 + 32;
            }
        }
        Btl_SetFieldColor( ctx, 0x20, 0x20, 0x20, 0x20, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, 0x20, 0x20, 0x20, 0, 0, LIGHTF_BACK );
        Btl_StopLight( ctx );
        pos = rec->entries[0].move.to;
        Btl_PlaceLight( ctx, pos );
        Btl_SetObjTint( ctx, Btl_GetUnitObjId( unit ), 5, Btl_GetUnitSlot( unit ) );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    if ( move->left <= 32 ) {
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &obj->view );
                        if ( !( move->left & 7 ) ) {
                            Btl_StartPlainEffect( ctx, 0, 0x3C, move->pos, 0x7D00 );
                        }
                    } else {
                        move->left--;
                    }
                    if ( entry->move.left > 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_SetObjTint( ctx, Btl_GetUnitObjId( unit ), 0, Btl_GetUnitSlot( unit ) );
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ReturnFieldColor( ctx, 0x20 );
        }
        break;
    }
}
#endif

INCLUDE_ASM("asm/cdef07/nonmatchings/btl_fx_ally1", Btl_EffectField);
#ifdef NON_MATCHING
/*
================
Btl_EffectField

The handler of FXKIND_FIELD ("Field"). Step 1: the record moves on and each entry with a model
turns it on (Btl_SetModel, MDLF_SHOWN, MDLF_CLUT and MDLF_COLOR, CLUT row i, grey 0x80) at its
place with no width or depth, at an angle i * 0x1000 / n and the first entry's move.to.vz; the
field darkens (Btl_SetFieldColor), the back colour goes to 0x80 and the light to the first entry's
place. Then every frame each entry turns by 0x40 on its circle (Btl_CircleMoveXZ); step 2 widens
each model by 0x100 up to 0x3000 while its radius grows by 4 up to the first entry's move.ease,
step 3 waits out the record's timer and then sets the colours and the light back, step 4 fades the
models by 2 a frame and drops them. When no entry is left in a step, the next one starts; after
step 4 the record ends and takes one from btlEffectsLeft
NON_MATCHING: one word: retail computes move as entry + 4 ($s5 = $s1 + 4); this spelling copies
the loop's &entry->move register. The frame is exact with the B3 view. EU (cdk) agrees with
move-> for every access and &entry->move as the two calls' first argument (EU differs only in
which of $s4/$s5 holds rec). Tried (2026-12-03): move set per step, one nested call, move as the
first argument; a permuter run (15 min) found no exact state
Lane 43 (cc1 -dL): in steps 2-4 move's giv (add 4, not replaceable) is combined with the giv of
the calls' &entry->move and copied from it; retail leaves move unreduced ($s1 + 4) while that
giv still carries the field addresses. move as the calls' argument (9 words; then nothing is
left to combine with), move set at the loop top, the step accesses through entry->move:
unchanged
Lane 45: exact (US) with a second, dead `move = &entry->move` in both for headers (move set
twice per loop, so not a giv); EU (cdk) gets worse (55 -> 66 words): a dead store, not taken
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectField( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;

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
                model->clutRow = i;
                model->color[0] = model->color[1] = model->color[2] = 0x80;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
            }
        }
        Btl_SetFieldColor( ctx, 0x20, 0x20, 0x20, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0x10, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, 0x80, 0x80, 0x80, 0x10, 0, LIGHTF_BACK );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->entries;
        if ( rec->step == 3 && rec->timer != 0 ) {
            rec->timer--;
        }
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x40;
                if ( rec->step == 2 ) {
                    if ( model->view.scale.vx < 0x3000 ) {
                        model->view.scale.vx += 0x100;
                        model->view.scale.vz += 0x100;
                    }
                    move->to.vz += 4;
                    if ( move->to.vz < rec->entries[0].move.ease ) {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( rec->timer != 0 ) {
                        live++;
                    } else {
                        Btl_ReturnLightColor( ctx, 0x40, LIGHTF_COLOR | LIGHTF_BACK );
                        Btl_ReturnLight( ctx, 0x40 );
                        Btl_ReturnFieldColor( ctx, 0x40 );
                    }
                } else if ( rec->step == 4 ) {
                    if ( model->color[0] != 0 ) {
                        model->color[0] -= 2;
                        model->color[1] -= 2;
                        model->color[2] -= 2;
                    }
                    if ( model->color[0] == 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
                Btl_CircleMoveXZ( &entry->move, move->to.vy, move->to.vz );
                Btl_PlaceView( &entry->move, &model->view );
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
#endif

/*
================
Btl_EffectAirScreen

The handler of FXKIND_AIR_SCREEN ("Air Screen", "Hi-Screen"). Step 1 shows each entry's model
(MDLF_SHOWN and MDLF_CLUT, CLUT row 1) at its place at scale 0, its red at move.left (here only a
counter: the model does not take its colour). Steps 2 and 3: each model turns by -0x200 a frame and
its red moves by move.left; in step 2 it grows by 0x80 a frame until a red of 0x80 turns the
counter around; in step 3 it rises by 0x2000 and narrows by 0x100 a frame and goes at red 0. When
nothing is left step 2 moves on to step 3, and step 3 ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectAirScreen( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy = model->view.scale.vx = model->view.scale.vz = 0;
                model->color[0] = entry->move.left;
                model->flags |= MDLF_CLUT;
                model->clutRow = 1;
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
                if ( rec->step != 2 ) {
                    entry->move.pos.vy -= 0x2000;
                }
                Btl_PlaceView( move, &model->view );
                if ( rec->step == 2 ) {
                    model->view.scale.vy += 0x80;
                    model->view.scale.vx += 0x80;
                    model->view.scale.vz += 0x80;
                } else {
                    model->view.scale.vx -= 0x100;
                    model->view.scale.vz -= 0x100;
                }
                model->view.rot.vy -= 0x200;
                if ( model->color[0] ) {
                    model->color[0] += move->left;
                }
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
