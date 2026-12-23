// btl_fx_foe2.c -- the effects of Cecilia's spells on enemies, second part: Flash, Blast, Flame,
// Confusion, Valkyrie, Spark, Silence, Vortex and their stronger ones (spellNames 24-31, 57, 58,
// 61, 63, 65, 66, 68, 84, 85, 98, 99); also of the enemy skills "Death Wing!" and "Flash Bomb!"
// (BIN\CDEF.BIN entry 9, loaded at 0x8017C000). All names are invented (R7): the spells' own names
// come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 4.
// Text at offset 0x54 of the overlay, formerly 54.c; the file name is invented (R7).

#include "common.h"
#include "cdef09/btl_fx_foe2.h"

#include <rand.h>

/* ===== Flash ===== */

/*
================
Btl_FxFlashStart

The start of the spell "Flash" (btl_spellcmd's Btl_SpellCmdFlash) and the enemy skill "Flash Bomb!"
(enemySkillKinds[25]): FXKIND_FLASH_RING, which has no entries
================
*/
s32 Btl_FxFlashStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;

    Btl_StartUpperEffect( ctx, FXKIND_FLASH_RING, 0, &entry );
    return 0;
}

/*
================
Btl_FxFlash

The spell "Flash": sound 5 and one sprite (0x4E) that goes once around target's head and leaves
sprites 0x30 behind (FXKIND_FLASH)
================
*/
s32 Btl_FxFlash( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    Snd_Play( 5 );
    entry.flags = 4;
    entry.gfxId = 0x4E;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= Btl_GetUnitHeight( target );
    entry.move.left = 0;
    id = Btl_StartUpperEffect( ctx, FXKIND_FLASH, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x30;
        effect->entries[0].move.to.vz = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxEnemyAilment

The hit of the enemy skill "Flash Bomb!" (enemySkillKinds[25]): sound 0x20, a burst (0x7E, 0x3C)
and a flinch. A twin of cdef05's, which is of the skills that bring an ailment
================
*/
void Btl_FxEnemyAilment( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x20 );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== Blast ===== */

/*
================
Btl_FxBlast

The spells "Blast", "Hi-Blast" (btl_spellcmd's Btl_SpellCmdBlast): one model (0x4F) from unit to the
ground at target (FXKIND_BLAST)
================
*/
s32 Btl_FxBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x4F;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    id = Btl_StartUpperEffect( ctx, FXKIND_BLAST, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxBlastRise

The end of "Blast" (Btl_EffectBlast): after timer frames one sprite (0x66) that rises from a random
point of the ground within target's reach to 0x64 over its head (FXKIND_BLAST_RISE); part (1..3)
says what it does to the scene. kind0 and kind1 are not read: the entry is always 4, 0x66, which is
what the callers pass
================
*/
s32 Btl_FxBlastRise( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                     s32 kind0, s32 kind1, s32 timer, s32 part )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 reach;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x66;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= 0x6400 + Btl_GetUnitHeight( target );
    reach = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    entry.move.from.vx += ( rand() % ( reach * 2 ) - reach ) << 8;
    entry.move.from.vz += ( rand() % ( reach * 2 ) - reach ) << 8;
    entry.move.to = entry.move.from;
    entry.move.from.vy = 0;
    id = Btl_StartUpperEffect( ctx, FXKIND_BLAST_RISE, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = timer;
        btlEffectArgs[id].arg = part;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/* ===== Flame ===== */

/*
================
Btl_FxFlame

The spells "Flame", "Hi-Flame", "Inferno", "Mega Flame" (btl_spellcmd's Btl_SpellCmdFlame, also
enemySkillKinds[14]): twice eight sprites (0x68) that circle unit and then fly to target
(FXKIND_FLAME); each record keeps both units, unit's height + 0x1400 (arg) and a random phase
(arg2), the second's half a turn on; timers 100 (which also colours the scene) and 2
================
*/
s32 Btl_FxFlame( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;
    s32 phase;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x68;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        D_800D2D30 = &entries[i].move.to;
    }
    phase = rand() & 0xFFF;
    for ( i = 0; i < 2; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_FLAME, 8, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = ( i != 0 ) ? i * 2 : 100;
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].arg = Btl_GetUnitHeight( unit ) + 0x1400;
            btlEffectArgs[id].arg2 = phase;
        }
        phase += 0x800;
    }
    return 0;
}

/*
================
Btl_FxFlameHit

The hit of "Flame" and its family: sound 9, a burst (0x51) and a flinch
================
*/
void Btl_FxFlameHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 4, 4, 0x51, 0x51 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== Confusion ===== */

/*
================
Btl_FxConfusion

The spells "Confusion", "Chaos" (btl_spellcmd's Btl_SpellCmdConfusion): one sprite (0x18) that
spirals from unit to target in 0x80 frames (FXKIND_CONFUSION), and sound 0x22
================
*/
s32 Btl_FxConfusion( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x18;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_CONFUSION, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x80;
    }
    Snd_Play( 0x22 );
    return 0;
}

/*
================
Btl_FxConfusionHit

The hit of "Confusion": sound 0x22 and a ring (0x18)
================
*/
void Btl_FxConfusionHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x22 );
    Btl_StartRing( ctx, target, 0x18, 0x18 );
}

/* ===== Valkyrie ===== */

/*
================
Btl_FxValkyrie

Part n (0..7) of the spell "Valkyrie" (Btl_RunValkyrieSpell): one sprite kinds[n] thrown from unit
to target in an arc through a random point (move.ease in x, -900..899, move.frames in y,
-550..-351), n * 12 frames after the first (FXKIND_VALKYRIE); valC[n] is the sprite it leaves
behind, val10[n] the one of its burst. The first part points D_800D2D30 at its end (a stack local:
BUG, dangling once this returns)
================
*/
s32 Btl_FxValkyrie( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 n )
{
    btlEffectEntry_t entry;
    // per n: the entry's kind, and the record's arg and arg2
    s16 kinds[8] = { 0x5C, 0x4A, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77 };
    s16 valC[8]  = { 0x2D, 0x2A, 0x24, 0x27, 0x30, 0x33, 0x36, 0x39 };
    s16 val10[8] = { 0x70, 0x79, 0x78, 0x6F, 0x7A, 0x7B, 0x7C, 0x7D };
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = kinds[n];
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    entry.move.ease = rand() % 1800 - 900;
    entry.move.frames = rand() % 200 - 550;
    id = Btl_StartUpperEffect( ctx, FXKIND_VALKYRIE, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = n * 12;
        btlEffectArgs[id].arg = valC[n];
        btlEffectArgs[id].arg2 = val10[n];
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    if ( n == 0 ) {
        D_800D2D30 = &entry.move.to;
    }
    return 0;
}

/*
================
Btl_RunValkyrieSpell

The command handler of the spell "Valkyrie" ("A spiritual attack/random"; btl_spellcmd's
Btl_SpellCmdValkyrie), after the drivers there (Btl_RunAttackSpell): step 0 lists the live party
slots (when unit has no character), then picks 8 targets, each a random unit of a random group (or a
random listed party slot), noted in valkyrieGroups / valkyrieSlots; each target with UST_REFLECT is
listed in btlReflects (Btl_StartReflectEffect, once per unit), and Btl_FxValkyrie starts part i on
it. Step 1, once btlEffectsLeft is down, runs Btl_TryReflect on the listed ones and
Btl_SpellHitTargetsStill on the other live ones, then casts the spell (Btl_CastSpell); returns 1
when done
================
*/
s32 Btl_RunValkyrieSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32 slots[4];
    s32 ret;
    s32 count;
    btlUnit_t *target;
    s32 i;
    s32 group;
    s32 slot;
    s32 n;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        Btl_AttackSpellShot( ctx, unit );
        if ( unit->chr == NULL ) {
            count = 0;
            for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
                slots[count] = ctx->groups.group[GROUP_PARTY].ids[i];
                target = &ctx->groups.group[GROUP_PARTY].unit[slots[count]];
                if ( target->hp != 0 ) {
                    count++;
                }
            }
        }
        n = 0;
        for ( i = 0; i < 8; i++, n++ ) {
            if ( unit->chr != NULL ) {
                group = ctx->groups.ids[rand() % ctx->groups.count];
                valkyrieGroups[i] = group;
                slot = ctx->groups.group[group].ids[rand() % ctx->groups.group[group].count];
                valkyrieSlots[i] = slot;
                target = &ctx->groups.group[group].unit[slot];
                if ( !( unit->flags & 0x40 )
                     && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                    Btl_StartReflectEffect( ctx, unit, target );
                    btlReflects[n].caster = unit;
                    btlReflects[n].target = target;
                    target->flags |= 0x40;
                }
                Btl_FxValkyrie( ctx, unit, target, i );
            } else {
                group = GROUP_PARTY;
                valkyrieGroups[i] = group;
                slot = slots[rand() % count];
                valkyrieSlots[i] = slot;
                target = &ctx->groups.group[group].unit[slot];
                if ( !( unit->flags & 0x40 )
                     && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                    Btl_StartReflectEffect( ctx, unit, target );
                    btlReflects[n].caster = unit;
                    btlReflects[n].target = target;
                    target->flags |= 0x40;
                }
                Btl_FxValkyrie( ctx, unit, target, i );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            n = 0;
            for ( i = 0; i < 8; i++, n++ ) {
                group = valkyrieGroups[i];
                slot = valkyrieSlots[i];
                target = &ctx->groups.group[group].unit[slot];
                if ( btlReflects[n].target != NULL ) {
                    Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                } else if ( target->hp != 0 ) {
                    Btl_SpellHitTargetsStill( ctx, group, slot );
                }
            }
            Btl_CastSpell( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/* ===== Spark ===== */

/*
================
Btl_FxSpark

The spells "Spark", "Hi-Spark", "Plasma" (btl_spellcmd's Btl_SpellCmdSpark): two crossed models
(0x5D) that fly from above unit (at height 0x258) over target and as far past it (FXKIND_SPARK)
================
*/
s32 Btl_FxSpark( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    btlEffectEntry_t *entry;
    s32 i;
    s32 id;
    s32 dist;

    for ( i = 0; i < 2; i++ ) {
        entry = &entries[i];
        entry->flags = 2;
        entry->gfxId = 0x5D;
        entry->move.from = Btl_GetUnitMove( unit )->pos;
        entry->move.from.vy = -0x25800;
        entry->move.to = Btl_GetUnitMove( target )->pos;
        entry->move.to.vy = -0x25800;
        dist = entry->move.to.vx - entry->move.from.vx;
        entry->move.to.vx += dist;
        dist = entry->move.to.vz - entry->move.from.vz;
        entry->move.to.vz += dist;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SPARK, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/* ===== Silence ===== */

/*
================
Btl_FxSilence

The spells "Silence", "Mute" (btl_spellcmd's Btl_SpellCmdSilence): two sprites (0x23) that wind
around target in 0x80 frames, one down from its head, one up from as far below (FXKIND_SILENCE)
================
*/
s32 Btl_FxSilence( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x23;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.to.vz = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        entries[i].move.left = 0x80;
        if ( i == 0 ) {
            entries[i].move.from.vy -= Btl_GetUnitHeight( target );
            entries[i].move.frames = entries[i].move.from.vy / 128;
        } else {
            entries[i].move.from.vy += Btl_GetUnitHeight( target );
            entries[i].move.frames = entries[0].move.frames;
        }
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SILENCE, 2, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
    }
    return 0;
}

/*
================
Btl_FxSilenceHit

The hit of "Silence": one flat model (0x51) as large as target, that brightens and then closes
(FXKIND_SILENCE_HIT), and sound 5
================
*/
s32 Btl_FxSilenceHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x51;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.left = 0x20;
    id = Btl_StartUpperEffect( ctx, FXKIND_SILENCE_HIT, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
    }
    Snd_Play( 5 );
    return 0;
}

/* ===== Vortex ===== */

/*
================
Btl_FxVortex

The spells "Vortex", "Hi-Vortex", "Keen Silf", "Twister" (btl_spellcmd's Btl_SpellCmdVortex) and the
enemy skill "Death Wing!" (enemySkillKinds[15]): one whirling model (0x47) that moves over the
ground from unit to target (FXKIND_VORTEX)
================
*/
s32 Btl_FxVortex( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x47;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.from.vy = 0;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    id = Btl_StartUpperEffect( ctx, FXKIND_VORTEX, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxVortexHit

The hit of "Vortex" and its family: sound 9, a model burst (7) and a flinch
================
*/
void Btl_FxVortexHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartModelBurst( ctx, target, 7, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectBlast

The handler of FXKIND_BLAST ("Blast", "Hi-Blast"): a jittering bolt from the unit to the target.
Step 1: each entry's model shows (MDLF_CLUT, CLUT row 6) at its start, aimed along its move
(Btl_AngleTo, half a turn more for a party target; pitched by Btl_NegAngleTo) and stretched to its
length (with the unit's height) at width 0x800, for 16 frames. Step 2: each model's end moves to a
random point of the ground within the target's reach (Btl_SizeKindRadius); the model aims and
stretches again, sound 1 plays, every eighth frame a plain effect (0x3D) starts at the end, and the
model goes when its frames run out. When none is left: sound 0x1D, the target flinches, four
Btl_FxBlastRise parts start (at 0, 0x1B, 9 and 0x12 frames) and the record ends, taking one from
btlEffectsLeft
================
*/
void Btl_EffectBlast( btlCtx_t *ctx, btlEffect_t *rec )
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
    s32 reach;
    s32 ofs;
    s32 dy;
    s32 dxz;
    s32 dist;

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
                model->clutRow = 6;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (btl_model.h)
                model->view.rot.vy = Btl_AngleTo( move->from.vz, move->from.vx,
                                                       move->to.vz, move->to.vx );
                model->view.rot.vx = Btl_NegAngleTo( move->from.vy, move->from.vz,
                                                       move->to.vy, move->to.vz );
                if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                    model->view.rot.vy += 0x800;
                }
                dy = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit ) / 256;
                dxz = Btl_MoveLength( move );
                dist = SquareRoot0( dy * dy + dxz * dxz );
                model->view.scale.vx = 0x800;
                model->view.scale.vy = ( dist << 12 ) / 100;
                move->left = 16;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].target )->pos;
                move->to.vy = 0;
                reach = Btl_SizeKindRadius( Btl_GetUnitSizeKind(
                            btlEffectArgs[rec - btlEffects].target ) ) / 256;
                ofs = rand() % ( reach / 5 ) * 10 - reach;
                move->to.vx += ofs << 8;
                ofs = rand() % ( reach / 5 ) * 10 - reach;
                move->to.vz += ofs << 8;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (btl_model.h)
                model->view.rot.vy = Btl_AngleTo( move->from.vz, move->from.vx,
                                                       move->to.vz, move->to.vx );
                model->view.rot.vx = Btl_NegAngleTo( move->from.vy, move->from.vz,
                                                       move->to.vy, move->to.vz );
                if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                    model->view.rot.vy += 0x800;
                }
                dy = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit ) / 256;
                dxz = Btl_MoveLength( move );
                dist = SquareRoot0( dy * dy + dxz * dxz );
                model->view.scale.vy = ( dist << 12 ) / 100;
                Snd_Play( 1 );
                if ( !( move->left & 7 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x3D, move->to, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    move->left--;
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            Snd_Play( 0x1D );
            Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                btlEffectArgs[rec - btlEffects].unit );
            Btl_FxBlastRise( ctx, btlEffectArgs[rec - btlEffects].unit,
                             btlEffectArgs[rec - btlEffects].target,
                             4, 0x66, 0, 1 );
            Btl_FxBlastRise( ctx, btlEffectArgs[rec - btlEffects].unit,
                             btlEffectArgs[rec - btlEffects].target,
                             4, 0x66, 0x1B, 2 );
            Btl_FxBlastRise( ctx, btlEffectArgs[rec - btlEffects].unit,
                             btlEffectArgs[rec - btlEffects].target,
                             4, 0x66, 9, 3 );
            Btl_FxBlastRise( ctx, btlEffectArgs[rec - btlEffects].unit,
                             btlEffectArgs[rec - btlEffects].target,
                             4, 0x66, 0x12, 3 );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
Btl_EffectBlastRise

The handler of FXKIND_BLAST_RISE (the end of "Blast"). Step 1 counts the record's timer down; part
1 (the arg of the record's btlEffectArgs) darkens the field and lights the target's object
(Btl_SetObjLight) with the matrix colours and back colour 0x40, part 3 fades the screen from blue
(Gfx_SetFade); then the record moves on and each entry's sprite shows at its start for 16 frames.
Step 2 steps each sprite along its move and leaves a plain effect (0x66) at its place every fourth
frame until its frames run out. When none is left the record ends, takes one from btlEffectsLeft
and is freed; part 2 sets the field and the target's light back (Btl_ReturnFieldColor,
Btl_ClearObjLight)
================
*/
void Btl_EffectBlastRise( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x28,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    MATRIX colours = { { { 0x800, 0x400, 0x200 },
                                          { 0x4000, 0x2000, 0x1000 },
                                          { 0x800, 0x400, 0x200 } },
                                        { 0, 0, 0 } };
    CVECTOR colour = { 0x40, 0x40, 0x40, 0 };
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        if ( rec->timer > 0 ) {
            rec->timer--;
            break;
        }
        if ( btlEffectArgs[rec - btlEffects].arg == 1 ) {
            Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
            Btl_SetObjLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target ), colours,
                           colour );
        }
        if ( btlEffectArgs[rec - btlEffects].arg == 3 ) {
            Gfx_SetFade( 0, 0, 0xFF, 0, 0, 0xFA, 1, -1 );
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( move, &obj->view );
                move->frames = 16;
                move->left = 16;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x66, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            if ( btlEffectArgs[rec - btlEffects].arg == 2 ) {
                Btl_ReturnFieldColor( ctx, 0x20 );
                Btl_ClearObjLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target ) );
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef09/nonmatchings/btl_fx_foe2", Btl_EffectFlame);
#ifdef NON_MATCHING
/*
================
Btl_EffectFlame

The handler of FXKIND_FLAME ("Flame" and its family): sprites that circle the unit, fly to the
target and spin in. The record whose timer is 100 also colours the scene (the back colour
lightBackColor to 0x20) and keeps the light at its first entry (its timer then counts on from 100).
Step 1 waits out the timer; then each entry's sprite starts from the unit to its place on an
upright circle around it (Btl_CircleMoveXY, the turn split evenly between the entries from the
effect's arg2, radius the unit's height / 256 + 0x32), which it reaches in 16 frames, slowing
(0xE0). Step 2 steps each sprite (Btl_EaseMove); one that arrives sets out to the target's place
over 48 frames, 4 * i frames later; when all have arrived the record moves on. Step 3 moves the
sprites to the target, each turning by 0x100 a frame around its way at a radius that shrinks over
the last 48 frames (from the effect's arg / 256); at the end each starts a burst (0x50) on the
target and makes it flinch. When none is left the record ends, takes one from btlEffectsLeft, is
freed, and (if the scene was coloured) the light goes back over 32 frames
NON_MATCHING: only step 1's head differs (2 words). Retail increments move.frames before it loads
move.left for the step and loads move.left again for the loop test; this build loads it once (CSE)
and increments after the division. A struct store between the division and the loop test
gives the reload (GCC 2.7's CSE drops struct-field loads on a struct store; case 2 reuses its
load), but then the scheduler keeps the increment after the division; all 24 orders of the
head's four statements tried. Lane 12: step 3 walks entry->move.ease as retail once its
fields are read through entry->move with move (set before the timer test) for Btl_StepMove
and after the place call, which takes &entry->move; the empty last delay slot is the implicit
int (s32, R36)
Lane 142: in step 1 move is set before Btl_StartEntryAnim and everything goes through it, and step 3
counts move->left down (EU's code shows both). Left in US and EU: step 1's head. Retail increments
the step, divides, then loads the count again and leaves that load's delay slot empty, as if a
block ended between the division and the loop test. All orders, the constant or the count in a
local, a guard (rec->count > 0) before the loop (it tests twice) and, as a probe, an empty loop at
every place do not give it
Lane 143, measured: the head is in source order (angle, rec->step++, the division, entry), and two
things keep it so. The scheduler leaves the store of the step before the load of the divisor, which
it does only when it cannot tell the two apart (same pointer, offsets 0 and 4: it would sink the
store to the branch, as this build does), and CSE does not join the divisor with the count of the
loop test, though no store lies between them. Probe (not source): the divisor read through a second
pointer that CSE cannot trace to rec (set in both arms of the timer == 100 test) gives retail's
order and both loads in US and EU; what is left then is that pointer's own register. So the divisor
and the loop test read the count through different pointers that end in one register, or the
accesses are volatile. Also excluded: the 60 orders with step = 0x1000; step /= rec->count; a copy
of rec made before the switch (CSE follows it)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectFlame( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR centre;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;
    s32 step;
    s32 r;

    switch ( rec->step ) {
    case 1:
        live = 0;
        if ( rec->timer == 100 ) {
            live = 1;
            rec->timer = 0;
        }
        if ( rec->timer > 0 ) {
            rec->timer--;
        } else {
            angle = btlEffectArgs[rec - btlEffects].arg2;
            rec->step++;
            entry = rec->entries;
            step = 0x1000 / rec->count;
            for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
                if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    move->ease = angle;
                    move->frames = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit ) / 256
                                   + 0x32;
                    Btl_PlaceView( move, &obj->view );
                    Btl_CircleMoveXY( move, move->ease, move->frames );
                    move->to = move->pos;
                    move->frames = 16;
                    move->left = 16;
                    move->ease = 0xE0;
                }
            }
        }
        if ( live ) {
            rec->timer = 100;
            lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
            Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
            Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                               LIGHTF_BACK );
            Btl_StopLight( ctx );
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    case 2:
        step = 0x1000 / rec->count;
        entry = rec->entries;
        angle = btlEffectArgs[rec - btlEffects].arg2;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_EaseMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( move->left > 0 ) {
                    live++;
                } else {
                    move->to = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].target )->pos;
                    Btl_AddPos( &move->to,
                                Btl_GetUnitOffset( btlEffectArgs[rec - btlEffects].target ) );
                    move->left = i * 4 + 0x30;
                    move->ease = angle;
                    move->frames = 0x30;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        if ( rec->timer >= 100 ) {
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    case 3:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( entry->move.left ) {
                    if ( entry->move.left <= 0x30 ) {
                        Btl_StepMove( move );
                        centre = entry->move.from;
                        entry->move.from = entry->move.pos;
                        entry->move.ease += 0x100;
                        r = btlEffectArgs[rec - btlEffects].arg * entry->move.left /
                            entry->move.frames / 256;
                    } else {
                        move->left--;
                        centre = entry->move.from;
                        r = btlEffectArgs[rec - btlEffects].arg / 256;
                    }
                    Btl_PlaceView( Btl_CircleMoveXY( &entry->move, entry->move.ease, r ),
                                   &obj->view );
                    move->from = centre;
                    if ( move->left > 0 ) {
                        live++;
                    } else {
                        Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 1, 2,
                                        0x50, 0x50 );
                        Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                       btlEffectArgs[rec - btlEffects].unit );
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            if ( rec->timer >= 100 ) {
                Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                Btl_ReturnLight( ctx, 0x20 );
            }
        } else if ( rec->timer >= 100 ) {
            Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        }
        break;
    }
    if ( rec->timer >= 100 ) {
        rec->timer++;
    }
}
#endif

/*
================
Btl_EffectConfusion

The handler of FXKIND_CONFUSION ("Confusion", "Chaos"): sprites that spiral to the target. Step 1:
each entry's sprite shows; its move keeps 1/128 of the way from its start (from) to its end (to) as
the step (left, frames and ease for x, y and z) and is placed by Btl_CircleMoveXY at one random
angle (below 0xFFF) for all, radius 0; the back colour lightBackColor goes to 0x20. Step 2: while
the record's timer runs down, each sprite's centre moves by the step, its angle turns by 0xC0 and
its radius grows by one every other frame, and it leaves a plain effect of kind 4 (0x18) at its
place. When the timer is out the record ends, takes one from btlEffectsLeft, is freed and the light
goes back over 32 frames. While it runs the light follows the first entry
================
*/
void Btl_EffectConfusion( btlCtx_t *ctx, btlEffect_t *rec )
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
    s32 angle;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        angle = rand() % 0xFFF;
        rec->step++;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->left = ( move->to.vx - move->from.vx ) / 128;
                move->frames = ( move->to.vy - move->from.vy ) / 128;
                move->ease = ( move->to.vz - move->from.vz ) / 128;
                move->to.vx = angle;
                move->to.vy = 0;
                Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vx, 0 ),
                               &obj->view );
            }
        }
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->from.vx += move->left;
                move->from.vy += move->frames;
                move->from.vz += move->ease;
                move->to.vx += 0xC0;
                if ( rec->timer & 0x1 ) {
                    move->to.vy++;
                }
                Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vx, move->to.vy ),
                               &obj->view );
                Btl_StartPlainEffect( ctx, 4, 0x18, move->pos, 0x20 );
                if ( rec->timer > 0 ) {
                    rec->timer--;
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
        break;
    default:
        return;
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}

/*
================
Btl_EffectValkyrie

The handler of FXKIND_VALKYRIE ("Valkyrie"): sprites thrown along an arc. Step 1 waits out the
record's timer; then each entry's sprite shows at its start at scale 0x2000 with the time move.left
at 0. Step 2 moves each sprite along the arc from move.from to move.to (Btl_Bezier per axis; the
control point is the move's ease in x, frames in y and -0x226 in z), the time counting up by 0x10
to 0x200, and leaves a plain effect of the sprite in the effect's arg at its place every third
frame. When none is still flying, sound 0x1D, a burst of the effect's arg2 and a flinch of the
target; the record ends, takes one from btlEffectsLeft and is freed
================
*/
void Btl_EffectValkyrie( btlCtx_t *ctx, btlEffect_t *rec )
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
        if ( rec->timer > 0 ) {
            rec->timer--;
            break;
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->pos = move->from;
                Btl_PlaceView( move, &obj->view );
                move->left = 0;
                obj->anim.scale.vx = 0x2000;
                obj->anim.scale.vy = 0x2000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->pos.vx = Btl_Bezier( move->from.vx / 256, move->ease,
                                                 move->to.vx / 256, move->left ) << 8;
                move->pos.vy = Btl_Bezier( move->from.vy / 256, move->frames,
                                                 move->to.vy / 256, move->left ) << 8;
                move->pos.vz = Btl_Bezier( move->from.vz / 256, -0x226,
                                                 move->to.vz / 256, move->left ) << 8;
                Btl_PlaceView( move, &obj->view );
                if ( move->left % 48 == 0 ) {
                    Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos,
                                          0x7D00 );
                }
                if ( move->left < 0x200 ) {
                    live++;
                }
                move->left += 0x10;
            }
        }
        if ( !live ) {
            Snd_Play( 0x1D );
            Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 1, 2,
                           btlEffectArgs[rec - btlEffects].arg2,
                           btlEffectArgs[rec - btlEffects].arg2 );
            Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                btlEffectArgs[rec - btlEffects].unit );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/*
================
Btl_EffectSpark

The handler of FXKIND_SPARK ("Spark", "Hi-Spark", "Plasma"), as cdef05's Btl_EffectBolt: step 1
shows each entry's model at height scale 0x2000, for a move of 64 frames. Step 2 steps and places
each model; entry 0 leaves plain effects (0x67, and four frames later 0x5A) at its place on the
ground every eight frames and picks a random y angle, each later entry turning a quarter more; at
32 frames left, over the target, entry 0 plays sound 0x1C, starts a burst (0x6D) on the target and
makes it flinch. A model whose frames run out goes; the record ends when no entry is left, and
takes one from btlEffectsLeft
================
*/
void Btl_EffectSpark( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;  // BUG: set by entry 0 only; unset if entry 0 is not shown

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( &entry->move, &model->view );
                entry->move.frames = 0x40;
                entry->move.left = 0x40;
                model->view.scale.vy = 0x2000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &model->view );
                if ( i == 0 ) {
                    if ( !( entry->move.left & 7 ) ) {
                        entry->move.pos.vy = 0;
                        Btl_StartPlainEffect( ctx, 0, 0x67, entry->move.pos, 0x7D00 );
                    }
                    if ( ( entry->move.left & 7 ) == 4 ) {
                        entry->move.pos.vy = 0;
                        Btl_StartPlainEffect( ctx, 0, 0x5A, entry->move.pos, 0x7D00 );
                    }
                    angle = rand() & 0xFFF;
                } else {
                    angle += 0x400;
                }
                model->view.rot.vy = angle;
                if ( entry->move.left > 0 ) {
                    if ( entry->move.left == 0x20 && i == 0 ) {
                        Snd_Play( 0x1C );
                        Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 2,
                                       0x6D, 0x6D );
                        Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                       btlEffectArgs[rec - btlEffects].unit );
                    }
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
Btl_EffectSilence

The handler of FXKIND_SILENCE ("Silence", "Mute"). Step 1: each entry shows its sprite on a circle
around its place, at angle i * ( 0x1000 / n + 0x800 ) and its radius (to.vz, Btl_CircleMoveXZ).
Step 2: the first entry turns by 0x80 a frame and moves down by its move.frames (which is
negative), the others turn back and move up; every other frame each leaves a plain effect (0x23) at
its place; the record ends when every entry's frames are out, takes one from btlEffectsLeft and is
freed (Btl_FreeEffectObjs)
================
*/
void Btl_EffectSilence( btlCtx_t *ctx, btlEffect_t *rec )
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

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step, angle += 0x800 ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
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
                if ( i == 0 ) {
                    entry->move.pos.vy -= entry->move.frames;
                    entry->move.to.vy += 0x80;
                } else {
                    entry->move.pos.vy += entry->move.frames;
                    entry->move.to.vy -= 0x80;
                }
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy, move->to.vz ),
                               &obj->view );
                if ( move->left & 1 ) {
                    Btl_StartPlainEffect( ctx, 0, 0x23, entry->move.pos, 0x7D00 );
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

/*
================
Btl_EffectSilenceHit

The handler of FXKIND_SILENCE_HIT (the hit of "Silence"). Step 1: each entry's model shows black on
its first frame, scaled by the record's btlEffectArgs word arg (in 1/60 steps; a quarter of it in
height, a 32nd kept as the entry's shrink step), and brightens by 4 a frame; when its 32 frames run
out the record moves on with 8 frames left. Step 2: each model shrinks by its step in x and z until
its frames run out, then goes; the record ends when no entry is left, and takes one from
btlEffectsLeft
================
*/
void Btl_EffectSilenceHit( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 scale;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left == 0x20 ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    scale = ( btlEffectArgs[rec - btlEffects].arg << 12 ) / 60;
                    move->ease = scale / 32;
                    model->view.scale.vx = scale;
                    model->view.scale.vy = scale / 4;
                    model->view.scale.vz = scale;
                    model->color[0] = 0;
                    model->color[1] = 0;
                    model->color[2] = 0;
                }
                Btl_PlaceView( &entry->move, &model->view );
                if ( move->left > 0 ) {
                    move->left--;
                    model->flags |= MDLF_COLOR;
                    model->color[0] += 4;
                    model->color[1] += 4;
                    model->color[2] += 4;
                } else {
                    rec->step++;
                    move->left = 8;
                }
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
                // RULE-EXCEPTION: R30, scale is also the shrink step here: retail keeps both in
                // one register (as cdef08 Btl_EffectFreezeModel)
                scale = move->ease;
                model->view.scale.vx -= scale;
                model->view.scale.vz -= scale;
                if ( move->left > 0 ) {
                    move->left--;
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
Btl_EffectVortex

The handler of FXKIND_VORTEX ("Vortex" and its family, "Death Wing!"): a whirlwind that goes to the
target, grows there and fades. Step 1: each entry's model shows (MDLF_CLUT, CLUT row 2) at its
place at scale 0 and colour 0x40, for a move of 0x40 frames; the back colour lightBackColor goes to
0x20 and the light to the first entry's place, at height 0x3200. Step 2: each model spins by 0x400
and grows by 0x10 a frame along its move, its place jittering by up to 5 units on x and z; on even
frames a plain effect (0x47) starts there, and a move that runs out starts step 3's frames from
where it is; when none is left the record moves on. Step 3: each model spins, grows by 0x60 up to
0x1000 and jitters by up to 15 units around that place; on even frames a plain effect (0x67) starts
there; its frames count down and restart at 0x20; when none is left the record moves on. Step 4:
the same, while the colour fades by 2 a frame and each entry goes when its frames run out; when
none is left the record ends, takes one from btlEffectsLeft and the light goes back. Steps 3 and 4
keep the light at the first entry's start
================
*/
void Btl_EffectVortex( btlCtx_t *ctx, btlEffect_t *rec )
{
    // BUG: its end is set on the even frames of steps 2 and 3 (retail stores to sp+0x54 and
    // jitters sp+0x50/0x58 uninitialised) and never read; the spawn it was set up for is not
    // there (Btl_StartPlainEffect gets the entry's end)
    btlEffectEntry_t burst;
    VECTOR pos;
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
                model->flags |= MDLF_CLUT;
                model->clutRow = 2;
                Btl_PlaceView( &entry->move, &model->view );
                entry->move.left = entry->move.frames = 0x40;
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->color[0] = 0x40;
                model->color[1] = 0x40;
                model->color[2] = 0x40;
            }
        }
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
        rec->entries[0].move.pos.vy = 0x3200;
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                model->view.rot.vy += 0x400;
                model->view.scale.vx += 0x10;
                model->view.scale.vy += 0x10;
                model->view.scale.vz += 0x10;
                Btl_StepMove( move );
                pos = move->pos;
                move->pos.vx += ( rand() % 10 - 5 ) << 8;
                move->pos.vz += ( rand() % 10 - 5 ) << 8;
                Btl_PlaceView( move, &model->view );
                model->flags |= MDLF_COLOR;
                if ( !( move->left & 0x1 ) ) {
                    burst.move.pos.vy = 0;
                    Btl_StartPlainEffect( ctx, 0, 0x47, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    move->left = 0x40;
                    move->from = move->pos;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        pos.vy = 0;
        Btl_PlaceLight( ctx, pos );
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x400;
                if ( model->view.scale.vx < 0x1000 ) {
                    model->view.scale.vx += 0x60;
                    model->view.scale.vy += 0x60;
                    model->view.scale.vz += 0x60;
                }
                entry->move.pos.vx = entry->move.from.vx + ( ( rand() % 30 - 15 ) << 8 );
                entry->move.pos.vz = entry->move.from.vz + ( ( rand() % 30 - 15 ) << 8 );
                Btl_PlaceView( &entry->move, &model->view );
                model->flags |= MDLF_COLOR;
                if ( !( entry->move.left & 0x1 ) ) {
                    burst.move.pos.vy = 0;
                    burst.move.pos.vx += ( rand() % 6 - 3 ) * 10 << 8;
                    burst.move.pos.vz += ( rand() % 6 - 3 ) * 10 << 8;
                    Btl_StartPlainEffect( ctx, 0, 0x67, entry->move.pos, 0x7D00 );
                }
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    entry->move.left = 0x20;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        rec->entries[0].move.from.vy = 0;
        Btl_PlaceLight( ctx, rec->entries[0].move.from );
        break;
    case 4:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x400;
                entry->move.pos.vx = entry->move.from.vx + ( ( rand() % 30 - 15 ) << 8 );
                entry->move.pos.vz = entry->move.from.vz + ( ( rand() % 30 - 15 ) << 8 );
                Btl_PlaceView( &entry->move, &model->view );
                model->flags |= MDLF_COLOR;
                model->color[0] -= 2;
                model->color[1] -= 2;
                model->color[2] -= 2;
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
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
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
        } else {
            rec->entries[0].move.from.vy = 0;
            Btl_PlaceLight( ctx, rec->entries[0].move.from );
        }
        break;
    }
}

/*
================
Btl_SetFlashRing

Lays out the 128 lines of Btl_EffectFlashRing as a ring: each line from radius flashRadii[0] (grey
0x60) out to radius flashRadii[1] (black), at angle i * 0x20, in the plane z = 0
================
*/
void Btl_SetFlashRing( btlLine_t *line )
{
    s32 i;
    s32 angle;

    angle = 0;
    i = 0;
    while ( i < 128 ) {
        line->p0.vx = rcos( angle ) * flashRadii[0] / 4096;
        line->p0.vy = rsin( angle ) * flashRadii[0] / 4096;
        line->p0.vz = 0;
        line->p1.vx = rcos( angle ) * flashRadii[1] / 4096;
        line->p1.vy = rsin( angle ) * flashRadii[1] / 4096;
        line->p1.vz = 0;
        line->color0.r = 0x60;
        line->color0.g = 0x60;
        line->color0.b = 0x60;
        line->color1.r = 0;
        line->color1.g = 0;
        line->color1.b = 0;
        i++;
        angle += 0x20;
        line++;
    }
}

INCLUDE_ASM("asm/cdef09/nonmatchings/btl_fx_foe2", Btl_EffectFlashRing);
#ifdef NON_MATCHING
/*
================
Btl_EffectFlashRing

The handler of FXKIND_FLASH_RING (the start of "Flash" and "Flash Bomb!"). Step 1: sets up the ring
of 128 lines at radius 0, darkens the field by 0x50, the back colour to 0x40, and turns the light
from the place the camera looks at to flashLightPos in 0x80 frames (Btl_OrbitLight). Step 2 widens
the outer radius by 16 a frame and step 3 the inner one by 8, each to 200; then the ring goes. Step
4 sets the colours and the light back, frees the lines and takes one from btlEffectsLeft
NON_MATCHING: steps 2 and 3, 56 words (lane 10: a radius pointer and a return in each
step give retail's per-step exits, a1 for the radius and a2 for the step's copy). Left: retail
loads btlLineSets into $v1 and keeps the radius pointer in $a3 (step 2) / $a2 (step 3), this
build $v0 and $v1, so its two call tails cross-jump into one. Earlier: the line hoisted or not,
both branch orders, a radius value local
Lane 12: steps 2 and 3 as one static inline helper that reports a full radius: worse (2.7
does not fold the inlined flag, 9 words more)
Lane 67: the radii read directly (no pointer) and line declared per case: EU 26 -> 5 words,
US residue 29 -> 20 (only step 2 left). Retail gives step 2's line $a0 before the copy of
rec->step ($a2); here the copy wins. The permuter's 30 and 60 both wrap the else arm or its
call in do { } while ( 0 ) (loop depth weights line's references): fake
Lane 142: about 900 forms, none below 5 words in EU. Step 2's line must rank above the switch's copy
of rec->step in the allocation; here it ranks below it (4000 against 5333)
Lane 144: retail's step 2 has line in $a0, the radius in $a1, the copy of rec->step in $a2 and the
radius pointer in $a3, so line and the radius both rank above the copy, and the radius is live over
the load of btlLineSets ($v1) and the test ($v0). One line for cases 1 and 2 (declared above the
switch) does give line $a0, but the copy then takes $a1, the radius $v1 and the pointer $a2 as in
step 3, and the two call tails cross-jump (148 words). Also without effect or worse: a pointer to
the line set, the line set as the argument (the load moves into the else arm), 34 orders of the
statements with a radius or pointer local, line shared by other subsets of the cases
================
*/
s32 Btl_EffectFlashRing( btlCtx_t *ctx, btlEffect_t *rec )
{
    switch ( rec->step ) {
    case 1: {
        btlLine_t *line;

        rec->step++;
        line = Btl_NewLineSet( 0, 0x80, 9, 1 )->lines;
        flashRadii[0] = 0;
        flashRadii[1] = 0;
        Btl_SetFlashRing( line );
        Btl_SetFieldColor( ctx, -0x50, -0x50, -0x50, 0, 1 );
        setVector( &flashLightPos, 0, -0x1400, 0x3C00 );
        Btl_SetLightColor( ctx, 0x4000, 0x4000, 0x4000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, 0x40, 0x40, 0x40, 0, 0, LIGHTF_BACK );
        Btl_OrbitLight( ctx, 0x80, ctx->cam.moves[CAM_AT].pos, flashLightPos );
        break;
    }
    case 2: {
        btlLine_t *line = btlLineSets->lines;

        if ( flashRadii[1] >= 200 ) {
            rec->step++;
        } else {
            flashRadii[1] += 16;
            Btl_SetFlashRing( line );
            return 0;
        }
        break;
    }
    case 3: {
        btlLine_t *line = btlLineSets->lines;

        if ( flashRadii[0] >= 200 ) {
            btlLineSets->used = 0;
            rec->step++;
        } else {
            flashRadii[0] += 8;
            Btl_SetFlashRing( line );
            return 0;
        }
        break;
    }
    case 4:
        Btl_ReturnFieldColor( ctx, 8 );
        Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
        Btl_ReturnLight( ctx, 0x20 );
        Btl_FreeLineSets();
        rec->step = 0;
        btlEffectsLeft--;
        break;
    }
    return 0;
}
#endif

/*
================
Btl_EffectFlash

The handler of FXKIND_FLASH ("Flash"), the template of cdef08's Btl_EffectDispell. Step 1: each
entry's sprite shows on a circle around its place at the radius of the first entry's to.vz, the
turn split evenly between the entries from 0x400 (0xC00 for an enemy target), which also sets the
effect's end angle arg one turn on; the back colour lightBackColor goes to 0x20. Later steps: each
sprite that plays turns on by 0x100 a frame and leaves a plain effect of the sprite in the record's
timer, until it reaches the end angle. When none is left the record ends, takes one from
btlEffectsLeft, is freed and the light goes back over 32 frames. While it runs the light follows
the first entry
================
*/
void Btl_EffectFlash( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    s32 i;
    s32 live;
    s32 angle;
    s32 step;

    if ( rec->step == 1 ) {
        entry = rec->entries;
        rec->step++;
        step = 0x1000 / rec->count;
        angle = 0x400;
        if ( !btlEffectArgs[rec - btlEffects].target->chr ) {
            angle = 0xC00;
        }
        btlEffectArgs[rec - btlEffects].arg = angle + 0x1000;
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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->objId];
                if ( obj->anim.shown ) {
                    entry->move.to.vy += 0x100;
                    if ( entry->move.to.vy < btlEffectArgs[rec - btlEffects].arg ) {
                        Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                      entry->move.to.vz ),
                                       &obj->view );
                        live++;
                        Btl_StartPlainEffect( ctx, 0, rec->timer, entry->move.pos, 0x7D00 );
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}
