// btl_fx_ally2.c -- the effects of Cecilia's spells on allies, second part: Life Guard, Hyper,
// Hi-Revive, Hi-Heal, Restore, Counter Up, Anti Magic, Bomb, Soul Guard, Lock State and their
// stronger ones (spellNames 33-45, 71, 86-90) (BIN\CDEF.BIN entry 10, loaded at 0x8017C000). All
// names are invented (R7): the spells' own names come from main's tables, the other names say what
// the code does. Map and evidence: reports/overlays.md, section 4.
// Text at offset 0x0 of the overlay, formerly 0.c; the file name is invented (R7).

#include "common.h"
#include "cdef10/btl_fx_ally2.h"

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
each after a random delay. Nothing here calls it (cdef07 uses its own)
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
while it fades (60 frames, or timer if that is longer). Nothing here calls it (cdef07 uses its own)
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
frames after the one before; timer < 0: without the sparks they leave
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
        effect->timer = timer;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER count times on unit, four frames apart: 16 sprites gfxId of the size scale
that fly together to its place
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
Btl_FxLifeGuard

The spell "Life Guard" (btl_spellcmd's Btl_SpellCmdLifeGuard): the aura of CLUT row 4
================
*/
void Btl_FxLifeGuard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnAura( ctx, unit, target, 0 );
}

/*
================
Btl_FxHyper

The spells "Hyper", "Hyper Plus" (btl_spellcmd's Btl_SpellCmdHyper): four sprites (0x65) that spread
out over target if it has hp and is not at full Hyper yet (UST_HYPER at 100 or more), and the aura
of CLUT row 5
================
*/
void Btl_FxHyper( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( ( Btl_TestBit( target->stateBits,
                        UST_HYPER ) == 0 || target->stateValues[UST_HYPER] < 100 )
         && target->hp != 0 ) {
        Btl_SpawnSpread( ctx, unit, target, 0x65, 4, Btl_GetUnitRadius( target ) / 256 * 4, 0x18 );
    }
    Btl_SpawnAura( ctx, unit, target, 5 );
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
Btl_FxHiRevive

The spells "Hi-Revive", "Regenerate" (btl_spellcmd's Btl_SpellCmdHiRevive): eight sparkling sprites
(0x3D) all over target after 0x60 frames (FXKIND_SPARKLE), and Btl_SpawnRevive (as cdef06's
Btl_FxFullRevive)
================
*/
void Btl_FxHiRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0x3D;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SPARKLE, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x60;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 2560;
        btlEffectArgs[id].arg2 = Btl_GetUnitHeight( target ) / 2560;
    }
    Btl_SpawnRevive( ctx, unit, target );
}

/*
================
Btl_FxHiHeal

The spells "Hi-Heal", "Hi-Remedy" (btl_spellcmd's Btl_SpellCmdHiHeal): the healing sprites 0x58
without sparks (Btl_SpawnHeal)
================
*/
void Btl_FxHiHeal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnHeal( ctx, target, 0x58, -1 );
}

/*
================
Btl_FxRestore

The spells "Restore", "Hi-Restore" (btl_spellcmd's Btl_SpellCmdRestore): eight healing sprites, each
another one (restoreSprites), each two frames after the one before (FXKIND_HEAL)
================
*/
s32 Btl_FxRestore( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = restoreSprites[i % 8];
        entries[i].arg = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( target );
        entries[i].move.left = i * 2;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_HEAL, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( target ) / 256;
    }
    return 0;
}

/*
================
Btl_FxCounterUp

The spells "Counter Up", "Hi-Cntr Up" (btl_spellcmd's Btl_SpellCmdCounterUp): sprites (0x1C) that
fly together to target (Btl_SpawnGather)
================
*/
void Btl_FxCounterUp( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SpawnGather( ctx, target, 0x1C, 1, 4 );
}

/*
================
Btl_FxAntiMagic

The spell "Anti Magic" ("An anti magic field"; btl_spellcmd's Btl_SpellCmdAntiMagic, also the enemy
skill "Anti Magic"): seven models (0x53), each in its own CLUT row, that circle around the middle of
the field (FXKIND_FIELD)
================
*/
// R36: no return value; falls off the end as retail does (implicit int, as Btl_SpawnSpread)
s32 Btl_FxAntiMagic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[7];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 7; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x53;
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
Btl_FxBomb

The spell "Bomb" (btl_spellcmd's Btl_SpellCmdBomb): one sprite (0x68) that winds up around target in
48 frames and leaves sprites 0x7F behind (FXKIND_COIL)
================
*/
s32 Btl_FxBomb( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x68;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.to.vx = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) );
    entry.move.to.vz = entry.move.to.vx / 256;
    entry.move.left = 0x30;
    entry.move.frames = ( Btl_GetUnitHeight( target ) + 0xA00 ) / 32;
    entry.move.ease = entry.move.to.vx / 64;
    id = Btl_StartUpperEffect( ctx, FXKIND_COIL, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x7F;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
Btl_FxSoulGuard

The spells "Soul Guard", "Soul Shield" (btl_spellcmd's Btl_SpellCmdSoulGuard): one sprite (0x8C)
that winds up around target in 48 frames and leaves sprites 0x2F behind (FXKIND_COIL)
================
*/
s32 Btl_FxSoulGuard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x8C;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.to.vx = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) );
    entry.move.to.vz = entry.move.to.vx / 256;
    entry.move.left = 0x30;
    entry.move.frames = ( Btl_GetUnitHeight( target ) + 0xA00 ) / 32;
    entry.move.ease = entry.move.to.vx / 64;
    id = Btl_StartUpperEffect( ctx, FXKIND_COIL, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x2F;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/*
================
Btl_FxLockState

The spell "Lock State" (btl_spellcmd's Btl_SpellCmdLockState): the aura (Btl_SpawnAura) with each
model in its own CLUT row (auraCluts)
================
*/
s32 Btl_FxLockState( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
        effect->timer = -1;
        btlEffectArgs[id].unit = target;
    }
    return 0;
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectAura

The handler of FXKIND_AURA (named for what it does; "Life Guard", "Hyper", "Lock State"): models in
a ring around the unit that grow up from the ground. Step 1 shows each entry's model on a circle
around its place (angle i * 0x1000 / n in to.vy, radius 0x32 in to.vz, Btl_CircleMoveXZ), turned
outward, at height scale 0 and in the grey move.left, on the CLUT row in the record's timer or,
when that is negative, on the entry's own (auraCluts); the field goes to 0x40 over 16 frames, the
back colour to the models' and the light to the record's unit. Steps 2 and 3: the ring turns by
0x80 a frame, the models grow by 0x100 in height and their colour moves by move.left, up to 0x80 in
step 2 and back to 0 in step 3, where they go; the back colour follows the models. Then the record
ends and takes one from btlEffectsLeft; the last one sets the colours and the light back. As
cdef07's, which has no auraCluts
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
    btlMove_t *move;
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
                move = &entry->move;
                model->flags |= MDLF_SHOWN;
                move->to.vy = angle;
                move->to.vz = 0x32;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &model->view );
                model->view.rot.vy = -move->to.vy + 0x400;
                model->view.scale.vy = 0;
                if ( rec->timer >= 0 ) {
                    model->clutRow = rec->timer;
                } else {
                    model->clutRow = auraCluts[i];
                }
                model->color[0] = model->color[1] = model->color[2] = move->left;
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
                    move = &entry->move;
                    move->to.vy -= 0x80;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &model->view );
                    model->view.rot.vy = -move->to.vy + 0x400;
                    model->view.scale.vy += 0x100;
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

The handler of FXKIND_HEAL ("Hi-Heal", "Hi-Remedy", "Restore", "Hi-Restore"). Step 1: the record
moves on and each entry shows its object (gfxId, 1) on a circle around its place: angle i * 0x1000
/ n (to.vy) at the first entry's radius (to.vz), Btl_CircleMoveXZ; the back colour goes to 0x40 and
the light to the first entry's place. Step 2: each entry whose object plays widens its radius by 4
a frame up to the first entry's move.ease, then waits out its frames; then it sinks by 0x600 a
frame to the ground, where its object stops, and one entry picked at random leaves a plain effect
of the next sprite (gfxId + 1) at its place (while the record's timer is not negative). The light
follows the first entry still playing; the record ends when none is left, takes one from
btlEffectsLeft, is freed (Btl_FreeEffectObjs) and the light goes back. B2 holds for the unused 0x40
(cdef06 Btl_EffectBulletClip's burst). A byte twin of cdef06's and cdef07's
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

INCLUDE_ASM("asm/cdef10/nonmatchings/btl_fx_ally2", Btl_EffectRevive);
#ifdef NON_MATCHING
/*
================
Btl_EffectRevive

The handler of FXKIND_REVIVE ("Hi-Revive", "Regenerate"). Step 1: the record moves on; the entries'
objects show (gfxId, 1) on a circle (Btl_CircleMoveXZ, angle i * 0x1000 / n, radius arg of the
record's btlEffectArgs) on the ground, each to rise from its place to height -0x9600 in 32 frames,
started after 4 * k frames in a shuffled order k; the field darkens, the back colour goes to 0x20,
the light to the first entry's end and the unit's object takes colour mode 5 (Btl_SetObjTint). Step
2: each entry counts down, then moves and leaves a plain effect (0x3C) at its place every eighth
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

/*
================
Btl_EffectSparkle

The handler of FXKIND_SPARKLE (named for what it does; "Hi-Revive", "Regenerate"): sprites that
sparkle one after the other all over the unit. Step 1, after the record's delay: shows each entry's
object (gfxId, 1), moves it by a random amount within the ranges of the record's btlEffectArgs (arg
across, arg2 up and down, in 10-unit steps) and hides it for i * 4 + 1 frames. Step 2: each entry
counts down, then lets its object play twice (anim.shown, anim.loops 2) and goes once it has
stopped; the record ends when no entry is left, and takes one from btlEffectsLeft. A byte twin of
cdef06's
================
*/
void Btl_EffectSparkle( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 n;
    s32 d;
    s32 live;

    switch ( rec->step ) {
    case 1:
        if ( rec->timer > 0 ) {
            rec->timer--;
            break;
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                n = rand() % btlEffectArgs[rec - btlEffects].arg * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vx += d;
                n = rand() % btlEffectArgs[rec - btlEffects].arg * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vz += d;
                n = rand() % btlEffectArgs[rec - btlEffects].arg2 * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vy += d;
                Btl_PlaceView( &entry->move, &obj->view );
                obj->anim.shown = 0;
                move->left = i * 4 + 1;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 0 ) {
                    if ( obj->flags != 0 ) {
                        if ( obj->anim.shown == 0 ) {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    if ( --entry->move.left == 0 ) {
                        obj->anim.shown = 1;
                        obj->anim.entrySet = -1;
                        obj->anim.loops = 2;
                    }
                    live++;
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
Btl_EffectGather

The handler of FXKIND_GATHER (named for what it does; "Counter Up", "Hi-Cntr Up"): sprites that fly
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

INCLUDE_ASM("asm/cdef10/nonmatchings/btl_fx_ally2", Btl_EffectField);
#ifdef NON_MATCHING
/*
================
Btl_EffectField

The handler of FXKIND_FIELD ("Anti Magic"). Step 1: the record moves on and each entry with a model
turns it on (Btl_SetModel, MDLF_SHOWN, MDLF_CLUT and MDLF_COLOR, CLUT row i, grey 0x80) at its
place with no width or depth, at an angle i * 0x1000 / n and the first entry's move.to.vz; the
field darkens (Btl_SetFieldColor), the back colour goes to 0x80 and the light to the first entry's
place. Then every frame each entry turns by 0x40 on its circle (Btl_CircleMoveXZ); step 2 widens
each model by 0x100 up to 0x3000 while its radius grows by 4 up to the first entry's move.ease,
step 3 waits out the record's timer and then sets the colours and the light back, step 4 fades the
models by 2 a frame and drops them. When no entry is left in a step, the next one starts; after
step 4 the record ends and takes one from btlEffectsLeft
NON_MATCHING: a byte twin of cdef07's Btl_EffectField, and its draft: one word, noted there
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
Btl_EffectCoil

The handler of FXKIND_COIL (named for what it does; "Bomb", "Soul Guard", "Soul Shield"). Step 1
shows each sprite at angle 0 and its radius (to.vz) around its place (Btl_CircleMoveXZ). Step 2:
each sprite goes round by 0xC0 a frame and rises by move.frames, while its radius follows to.vx,
which shrinks by move.ease; every fourth frame it leaves a plain effect of the sprite in the
record's timer. The record ends when every entry's frames are out, takes one from btlEffectsLeft
and is freed (Btl_FreeEffectObjs). cdef04's Btl_EffectMystic is the same handler
================
*/
void Btl_EffectCoil( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0xC0;
                move->to.vx -= move->ease;
                move->to.vz = move->to.vx / 256;
                move->pos.vy -= move->frames;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    move->left--;
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}
