// btl_fx_enemy.c -- the effects of most enemy skills (btl_enemycmd's enemySkillKinds: "Brutal
// Attack!", "Poison!", "Megid Flame!", "Absolute Zero!", "Holy Light!", "Thunderbolt!", "Earth
// Shaker!", "Organism Missle!", "Gamma Ray!", "Fireball!", "Fire Breath!", "EM Laser!", "Mind
// Damage!", "Crimson Storm!", "Negative Rainbow!" and more) (BIN\CDEF.BIN entry 5, loaded at
// 0x8017C000). All names are invented (R7): the skills' own names come from main's tables, the
// other names say what the code does. Map and evidence: reports/overlays.md, section 4.
// Text at offset 0x0 of the overlay, formerly 0.c; the file name is invented (R7).

#include "common.h"
#include "cdef05/btl_fx_enemy.h"

#include <rand.h>

/* ===== The enemy skills' hits ===== */

/*
================
Btl_FxEnemyAttack

The hit of the physical enemy skills (enemySkillKinds[1]: "Brutal Attack!", "Fatal Blow!", "Rolling
Attack!" and the like): sound 9, a burst (0xB) and a flinch
================
*/
void Btl_FxEnemyAttack( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 5, 3, 0xB, 0xB );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxEnemyAilment

The hit of the enemy skills that bring an ailment (enemySkillKinds[2]: "Paralysis!", "Poison!",
"Disease!", "Evil Eye!" and the like; also at the turn of Btl_EffectInvert): sound 0x20, a burst
(0x7E, 0x3C) and a flinch. cdef09 has a copy for "Flash Bomb!"
================
*/
void Btl_FxEnemyAilment( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x20 );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x7E, 0x3C );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxEnemyFlame

The hit of "Spontaneous Combustion!", "Acid Missle!" and "Megid Flame!" (enemySkillKinds[3]) and of
a missile (Btl_EffectMissile): sound 9, a burst (0x51, 0x50), a model burst and a flinch
================
*/
void Btl_FxEnemyFlame( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 2, 6, 0x51, 0x50 );
    Btl_StartModelBurst( ctx, target, 5, 1, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxEnemyFreeze

The hit of "Absolute Zero!" and "Freezing Zone!" (enemySkillKinds[4]): sound 9, a burst (0x6C,
0x59), a model burst and a flinch
================
*/
void Btl_FxEnemyFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 2, 6, 0x6C, 0x59 );
    Btl_StartModelBurst( ctx, target, 6, 1, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxEnemyMagic

The hit of 15 magical enemy skills (enemySkillKinds[5]: "Wing Blade!", "Holy Light!", "Crystal
Storm!", "Black Hole Bullet!" and the like) and of a beam (Btl_EffectBeam): sound 9, a burst (0x6F,
0x5E) and a flinch
================
*/
void Btl_FxEnemyMagic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 5, 3, 0x6F, 0x5E );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== The enemy skills' effects ===== */

/*
================
Btl_FxEnemyBolt

The enemy skills "Thunderbolt!", "Purple Electric!", "EM Stunner!" and "Super Transmitted Mega
Crash!" (enemySkillKinds[6]), and the end of "EM Laser!": sound 0x25 and a model (0x5D) that stands
0x258 over target's place (FXKIND_BOLT)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_FxEnemyBolt( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    Snd_Play( 0x25 );
    entry.flags = 2;
    entry.gfxId = 0x5D;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy = -0x25800;
    id = Btl_StartUpperEffect( ctx, FXKIND_BOLT, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_FxEnemyBlast

The enemy skills "Earth Shaker!" and "Antimatter Bomb!" (enemySkillKinds[7]), and the end of
"Crimson Storm!": sound 9, a model (0x43) that grows out of target's place (FXKIND_BLAST, the timer
8 its brightening a frame) and a flinch
================
*/
s32 Btl_FxEnemyBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    Snd_Play( 9 );
    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x43;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BLAST, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    Btl_FlinchTargetBy( ctx, target, unit );
    return 0;
}

/*
================
Btl_FxEnemyMissile

The enemy skills "Linear Rail Cannon!", "Super Sonic Bullet!" and "Organism Missle!"
(enemySkillKinds[8]): one model (0x60) that flies from unit to target (FXKIND_MISSILE); sound 0x1B
================
*/
s32 Btl_FxEnemyMissile( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x60;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_MISSILE, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1B );
    return 0;
}

/*
================
Btl_FxEnemyBeam

The enemy skills "Energy Phaser!", "Gamma Ray!", "Organism Laser!" and the like
(enemySkillKinds[9]): a sprite (0x7B) and a stretched model (0x4F) from before unit (by its radius)
to target (FXKIND_BEAM); sound 0x1A
================
*/
s32 Btl_FxEnemyBeam( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x7B;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vz -= Btl_GetUnitRadius( unit );
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BEAM, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
Btl_FxEnemyBreath

The enemy skills "Poison Breath!" and "Rotten Breath!" (enemySkillKinds[11]): one sprite (0x7E)
from 0x32 over unit's place to target (FXKIND_BREATH; arg: the burst's sprites, 0x80). R36: an
implicit-int definition that falls off its end, as retail does: it keeps $v0 live at the exit (the
early-out branch leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_FxEnemyBreath( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x7E;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vy -= 0x3200;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_BREATH, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
        btlEffectArgs[id].arg = 0x80;
    }
}

/*
================
Btl_FxEnemyFireball

The enemy skills "Fireball!", "Genocide Flare!", "Flame Shooter!" and "Volcanic Bomb!"
(enemySkillKinds[12]): Btl_FxEnemyBreath with the sprite 0x6A from before unit (by its radius) and
the burst's sprites 0x50. R36: an implicit-int definition that falls off its end, as retail does
(the early-out branch leaves its delay slot empty)
================
*/
s32 Btl_FxEnemyFireball( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x6A;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vz -= Btl_GetUnitRadius( unit );
    entry.move.from.vy -= 0x3200;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_BREATH, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
        btlEffectArgs[id].arg = 0x50;
    }
}

/*
================
Btl_FxEnemyFireBreath

The enemy skills "Fire Breath!", "Minus Flare!" and "Flame Tongue!" (enemySkillKinds[13]): one
sprite (0x68) from unit to target (FXKIND_FIRE_BREATH)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_FxEnemyFireBreath( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 4;
    entry.gfxId = 0x68;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_FIRE_BREATH, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017CAE4

Starts kind FXKIND_CDEF05 + 6 on unit: one model (0x5E) at its place on the ground, that grows up
for 32 frames and sinks back. Nothing calls it, so its role is open and it keeps its placeholder
================
*/
void func_8017CAE4( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;

    entry.flags = 2;
    entry.gfxId = 0x5E;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vy = 0;
    entry.move.left = 0x20;
    Btl_StartUpperEffect( ctx, FXKIND_CDEF05 + 6, 1, &entry );
}

/*
================
Btl_FxEnemyMindDamage

The enemy skill "Mind Damage!" (enemySkillKinds[24]): sound 0x22 and eight models (0x41) from 0x19
over unit's place to target (FXKIND_MIND_DAMAGE)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_FxEnemyMindDamage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    s32 i;
    s32 id;

    Snd_Play( 0x22 );
    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x41;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vy -= 0x1900;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_MIND_DAMAGE, 8, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_FxEnemyEmLaser

The enemy skill "EM Laser!" (enemySkillKinds[23]): two stretched models (0x4F) and two sprites
(0x6D) from unit to target's place on the ground, for 64 frames (FXKIND_EM_LASER)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_FxEnemyEmLaser( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[4];
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        if ( i < 2 ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        } else {
            entries[i].flags = 4;
            entries[i].gfxId = 0x6D;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        entries[i].move.to.vy = 0;
        entries[i].move.frames = 0x40;
        entries[i].move.left = 0x40;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_EM_LASER, 4, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017CE34

Starts kind FXKIND_CDEF05 + 9 on unit: one model (0x61) at its place, the timer 2 its brightening a
frame. enemySkillKinds lists it as kind 28, which no skill has: it keeps its placeholder
================
*/
s32 func_8017CE34( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x61;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_CDEF05 + 9, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 2;
    }
    return 0;
}

/*
================
func_8017CF2C

Starts kind FXKIND_CDEF05 + 10 on unit: one model (0x45) at its place, the timer 4 its brightening
a frame. enemySkillKinds lists it as kind 29, which no skill has: it keeps its placeholder
================
*/
s32 func_8017CF2C( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entries[1];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x45;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_CDEF05 + 10, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 4;
    }
    return 0;
}

/*
================
Btl_FxEnemyCrimsonStorm

The enemy skill "Crimson Storm!" (enemySkillKinds[20]): Btl_FxEnemyBeam with an effect that ends in
a blast (FXKIND_CRIMSON_STORM)
================
*/
s32 Btl_FxEnemyCrimsonStorm( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x7B;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vz -= Btl_GetUnitRadius( unit );
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_CRIMSON_STORM, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
Btl_FxEnemyInvert

The enemy skills "Shriek!", "Direct Voice!", "Gas Cloud!", "Mycelium!", "Invade!" and "Maelstrom!"
(enemySkillKinds[30..32]): target's colours turn to their complement and back (FXKIND_INVERT,
without entries)
================
*/
s32 Btl_FxEnemyInvert( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    id = Btl_StartUpperEffect( ctx, FXKIND_INVERT, 0, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxEnemyNegativeRainbow

The enemy skill "Negative Rainbow!" (enemySkillKinds[22]): seven pairs of a sprite (rainbowSprites)
and a stretched model (0x4F, its CLUT row from rainbowCluts) from a circle around unit's place,
0x28 before the origin, to target, the colours in order from a random one
(FXKIND_NEGATIVE_RAINBOW); sound 0x1A. cdef12's Btl_FxRainbow is the same with an effect of its own
================
*/
s32 Btl_FxEnemyNegativeRainbow( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
        entries[i].move.from.vx += ( rcos( angle ) / 256 ) << 8;
        entries[i].move.from.vy += ( rsin( angle ) / 256 ) << 8;
        entries[i].move.from.vz = -0x2800;
        entries[i].move.ease = rainbowCluts[k / 2];
        k++;
        k %= 14;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_NEGATIVE_RAINBOW, 14, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
Btl_FxRainbowHit

The hit of "Negative Rainbow!" (enemySkillKinds[22]): sound 0x1D, a fading burst (0x50) and a
flinch. cdef12 has a copy for the spells "Rainbow" and "Hi Rainbow"
================
*/
void Btl_FxRainbowHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartFadingBurst( ctx, target, 0x10, 2, 0xA, 0x50 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectBolt

The handler of FXKIND_BOLT ("Thunderbolt!" and the like, "EM Laser!"). Step 1: shows each entry's
model, placed, at height scale 0x2000, for 0x20 frames. Step 2: places each model, turned to a
random y angle, with Btl_StartBurst's hit and Btl_FlinchTargetBy on the record's target at 16
frames left, until its frames run out, then drops it; the record ends when no entry is left, and
takes one from btlEffectsLeft
================
*/
void Btl_EffectBolt( btlCtx_t *ctx, btlEffect_t *rec )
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
                Btl_PlaceView( move, &model->view );
                model->view.scale.vy = 0x2000;
                entry->move.left = 0x20;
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
                model->view.rot.vy = rand() & 0xFFF;
                if ( entry->move.left == 0x10 ) {
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10,
                                   3, 4, 0x6D, 0x6D );
                    Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                }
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
        }
        break;
    }
}

/*
================
Btl_EffectBlast

The handler of FXKIND_BLAST ("Earth Shaker!", "Antimatter Bomb!", "Crimson Storm!"): shows the
model of each entry in use at scale 0 and the record's colour (its timer); then grows the models
and turns them by 0x40 a frame, each after its delay move.frames, lowering all but the first, and
fades their colours by the record's timer: up to 0x80 (step 2), then, with the step negated, down
to 0 (step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectBlast( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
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
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= MDLF_COLOR;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x40;
                model->view.scale.vx += 0x100;
                model->view.scale.vy += 0x100;
                model->view.scale.vz += 0x100;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= MDLF_SHOWN;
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
                    model->flags |= MDLF_COLOR;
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
Btl_EffectMissile

The handler of FXKIND_MISSILE ("Linear Rail Cannon!" and the like). Step 1: the record moves on and
each entry turns on its model (Btl_SetModel, MDLF_SHOWN) at scale 0x2000, facing along its move
(Btl_AngleTo plus half a turn, pitched by Btl_NegAngleTo plus a quarter), over 16 frames; the back
colour lightBackColor starts at 0x20. Step 2: each entry steps and places its move, shows
Btl_StartPlainEffect's kind 0, 0x7F at its place every other frame and goes once its frames run
out; when none is left, Btl_FxEnemyFlame runs from the unit on the target, the record ends, takes
one from btlEffectsLeft and the colours go back. While the record runs the camera looks at the
first entry's place
================
*/
void Btl_EffectMissile( btlCtx_t *ctx, btlEffect_t *rec )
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
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (btl_model.h)
                model->view.rot.vy = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                                       entry->move.to.vz,
                                                       entry->move.to.vx ) + 0x800;
                model->view.rot.vx = Btl_NegAngleTo( entry->move.to.vy,
                                                       entry->move.to.vz,
                                                       entry->move.from.vy,
                                                       entry->move.from.vz ) + 0x400;
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x2000;
                entry->move.frames = 16;
                entry->move.left = 16;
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
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StepMove( move );
                Btl_PlaceView( move, &model->view );
                if ( !( move->left & 1 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x7F, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            Btl_FxEnemyFlame( ctx, btlEffectArgs[rec - btlEffects].unit,
                              btlEffectArgs[rec - btlEffects].target );
            rec->step = 0;
            btlEffectsLeft--;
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
Btl_EffectBeam

The handler of FXKIND_BEAM ("Energy Phaser!" and the like). Step 1: the record moves on; each entry
with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_CLUT) facing along its move
(Btl_AngleTo, half a turn more when the record target is a party unit; pitched by Btl_NegAngleTo)
at scale 0xA000, 0; an entry without one shows its object (kind gfxId, 1); both over 16 frames. The
back colour lightBackColor starts at 0x20. Step 2: each model steps its move but stays at the place
before the step, shrinks by 0x800 a frame and stretches to the length of the step (from its start's
height, Btl_MoveLength); at scale 0 it goes and Btl_FxEnemyMagic runs from the unit on the target.
Each object steps and shows Btl_StartPlainEffect's kind 0, 0x7B at its place every fourth frame
until its frames run out. When nothing is left, the screen fades (Gfx_SetFade), the record ends,
takes one from btlEffectsLeft, is freed and the colours go back. While the record runs the camera
looks at the first entry's place
================
*/
void Btl_EffectBeam( btlCtx_t *ctx, btlEffect_t *rec )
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
                    model->clutRow = 0;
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
                        Btl_FxEnemyMagic( ctx, btlEffectArgs[rec - btlEffects].unit,
                                          btlEffectArgs[rec - btlEffects].target );
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( ( move->left & 3 ) == 1 ) {
                        Btl_StartPlainEffect( ctx, 0, 0x7B, move->pos, 0x7D00 );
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
Btl_EffectBreath

The handler of FXKIND_BREATH ("Poison Breath!", "Rotten Breath!", "Fireball!" and the like), as
Btl_EffectFireBreath: plays sound 0xF every third frame; step 1 shows each entry's object (kind
gfxId, 1) as a 32-frame move (30 left); step 2 steps it, shows Btl_StartPlainEffect's kind 0, gfxId
at its place every third frame and, when its frames run out, plays sound 9 and hits the record's
target (Btl_StartBurst with the record's arg as both sprites, Btl_FlinchTargetBy); when none is
left the record ends, takes one from btlEffectsLeft, is freed and the colours go back. After either
step, while the record runs, the camera looks at the first entry's place
================
*/
void Btl_EffectBreath( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;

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
                move->left = 30;
                move->frames = 32;
            }
        }
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( move->left % 3 == 0 ) {
                    Btl_StartPlainEffect( ctx, 0, entry->gfxId, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    Snd_Play( 9 );
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 4,
                                   btlEffectArgs[rec - btlEffects].arg,
                                   btlEffectArgs[rec - btlEffects].arg );
                    Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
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
Btl_EffectFireBreath

The handler of FXKIND_FIRE_BREATH ("Fire Breath!", "Minus Flare!", "Flame Tongue!"); plays sound
0xF every third frame. Step 1: the record moves on and each entry with an object shows it (kind
gfxId, 1) as a 32-frame move; the back colour lightBackColor starts at 0x20. Step 2: each object
steps and places its move, shows Btl_StartPlainEffect's kind 0, 0x68 at its place every fourth
frame, and when its frames run out plays sound 9 and hits the record's target (Btl_StartBurst,
Btl_FlinchTargetBy); when none is left the record ends, takes one from btlEffectsLeft, is freed
(Btl_FreeEffectObjs) and the colours go back. After either step, while the record runs, the camera
looks at the first entry's place
================
*/
void Btl_EffectFireBreath( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdgd13 Btl_EffectShards uses it at sp+0x20
    VECTOR pos;
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;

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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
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
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x68, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    Snd_Play( 9 );
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 4, 0x50,
                                    0x50 );
                    Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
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
func_8017ECB0

The handler of kind FXKIND_CDEF05 + 6 (func_8017CAE4, which nothing calls). Step 1: each model, on
its first frame (0x20 left), is shown at height scale 0 and then grows by 0x80 a frame; when its
frames run out the record moves on, with 0x20 frames again. Step 2: each model shrinks by 0x80 a
frame; when its frames run out it is dropped and the record ends, taking one from btlEffectsLeft
================
*/
void func_8017ECB0( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( entry->move.left == 0x20 ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    model->view.scale.vy = 0;
                }
                Btl_PlaceView( move, &model->view );
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    model->view.scale.vy += 0x80;
                } else {
                    rec->step++;
                    entry->move.left = 0x20;
                }
            }
        }
        break;
    case 2:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    model->view.scale.vy -= 0x80;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                    rec->step = 0;
                    btlEffectsLeft--;
                }
            }
        }
        break;
    }
}

/*
================
Btl_EffectMindDamage

The handler of FXKIND_MIND_DAMAGE ("Mind Damage!"). Step 1: shows each entry's model (MDLF_SHOWN),
placed, as a 64-frame move after i * 8 + 64, turned to face along it (half a turn more when the
record target is a party unit) and flat (0, 0x100, 0). Step 2: steps each move once its delay is
down to 64 frames, widening the model by 0x40 a frame, until its frames run out, then drops it;
when no entry is left, plays sound 0x25, runs Btl_StartBurst on the record target, ends the record
and takes one from btlEffectsLeft
================
*/
void Btl_EffectMindDamage( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                entry->move.left = i * 8 + 0x40;
                entry->move.frames = 0x40;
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
                model->view.scale.vy = 0x100;
                model->view.scale.vz = 0;
                model->view.scale.vx = 0;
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
                    if ( move->left <= 0x40 ) {
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &model->view );
                        model->view.scale.vx += 0x40;
                        model->view.scale.vz += 0x40;
                    } else {
                        move->left--;
                    }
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
            Snd_Play( 0x25 );
            Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 4, 0x70, 0x70 );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

INCLUDE_ASM("asm/cdef05/nonmatchings/btl_fx_enemy", Btl_EffectEmLaser);
#ifdef NON_MATCHING
/*
================
Btl_EffectEmLaser

The handler of FXKIND_EM_LASER ("EM Laser!"). The place is the unit's (Btl_GetUnitMove) raised by
its Btl_GetUnitOffset offset. Step 1: the record moves on; each entry with a model turns it on
(Btl_SetModel, MDLF_SHOWN and MDLF_CLUT, clutRow 3) at the place plus ofs[][i], aims it at a random
point along x (( rand() % 64 - 32 ) * 0xA00), half a turn more when the record target is a party
unit, and stretches it to that length; an entry without one shows its object (kind gfxId, 1) at the
place plus ofs[][i - 2]. Step 2: each model steps its move with a random jitter of -3..2 * 0xA00 on
each axis, aims and stretches the same way and shows Btl_StartPlainEffect's kind 0, 0x6D at the
move's end every sixth frame until its frames run out; each object stays at its place, counting its
frames down. When nothing is left, sound 0x25, Btl_FxEnemyBolt from the unit on the target, and the
record ends, taking one from btlEffectsLeft
NON_MATCHING: 261 of 584 words differ. Lane 11: move set before the object's move.pos stores
(and the stores through it) gives retail's step-1 loop pointer &entry->move.pos.vz; left
is a register swap (retail keeps move in $s0 and the loop pointer in $s1 in both steps, this
build the reverse; in step 1 combine folds move into the call's $a0) and the prologue, where
retail schedules the ofs stores in source order. Tried: move after the model test in step 2
(worse), the ofs initialiser (a .rodata copy)
Lane 43: move set and used for every entry->move access in step 2, in step 1 (set at the entry
test or in the model branch) or both: US unchanged or worse, EU worse (252-278 words)
================
*/
void Btl_EffectEmLaser( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlMove_t aim;
    VECTOR d;
    s32 ofs[3][2];
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;
    s32 dy;
    s32 dxz;

    ofs[0][0] = -0x5000;
    ofs[0][1] = 0x5000;
    ofs[1][0] = -0x6400;
    ofs[1][1] = -0x6400;
    ofs[2][0] = -0xBE00;
    ofs[2][1] = -0xBE00;
    aim.from = Btl_GetUnitMove( btlEffectArgs[rec - btlEffects].unit )->pos;
    Btl_AddPos( &aim.from, Btl_GetUnitOffset( btlEffectArgs[rec - btlEffects].unit ) );
    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    model->flags |= MDLF_CLUT;
                    model->clutRow = 3;
                    aim.pos.vx = aim.from.vx + ofs[0][i];
                    aim.pos.vy = aim.from.vy + ofs[1][i];
                    aim.pos.vz = aim.from.vz + ofs[2][i];
                    Btl_PlaceView( &aim, &model->view );
                    entry->move.from.vx = ( rand() % 64 - 32 ) * 0xA00;
                    entry->move.from.vy = 0;
                    entry->move.from.vz = 0;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
                    angle = Btl_AngleTo( aim.pos.vz, aim.pos.vx, entry->move.from.vz,
                                           entry->move.from.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( aim.pos.vy, aim.pos.vz,
                                                           entry->move.from.vy,
                                                           entry->move.from.vz ) & 0xFFF;
                    dy = ( entry->move.from.vy - aim.pos.vy ) / 256;
                    d.vx = ( entry->move.from.vx - aim.pos.vx ) / 256;
                    d.vy = ( entry->move.from.vy - aim.pos.vy ) / 256;
                    d.vz = ( entry->move.from.vz - aim.pos.vz ) / 256;
                    dxz = SquareRoot0( d.vx * d.vx + d.vz * d.vz );
                    model->view.scale.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    move = &entry->move;
                    move->pos.vx = aim.from.vx + ofs[0][i - 2];
                    move->pos.vy = aim.from.vy + ofs[1][i - 2];
                    move->pos.vz = aim.from.vz + ofs[2][i - 2];
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                move = &entry->move;
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    aim.pos.vx = aim.from.vx + ofs[0][i];
                    aim.pos.vy = aim.from.vy + ofs[1][i];
                    aim.pos.vz = aim.from.vz + ofs[2][i];
                    Btl_PlaceView( &aim, &model->view );
                    Btl_StepMove( move );
                    entry->move.pos.vx += ( rand() % 6 - 3 ) * 0xA00;
                    entry->move.pos.vy += ( rand() % 6 - 3 ) * 0xA00;
                    entry->move.pos.vz += ( rand() % 6 - 3 ) * 0xA00;
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
                    angle = Btl_AngleTo( aim.pos.vz, aim.pos.vx, entry->move.pos.vz,
                                           entry->move.pos.vx );
                    model->view.rot.vy = angle;
                    if ( btlEffectArgs[rec - btlEffects].target->chr ) {
                        model->view.rot.vy = angle + 0x800;
                    }
                    model->view.rot.vx = Btl_NegAngleTo( aim.pos.vy, aim.pos.vz,
                                                           entry->move.pos.vy,
                                                           entry->move.pos.vz );
                    dy = ( entry->move.pos.vy - aim.pos.vy ) / 256;
                    d.vx = ( entry->move.pos.vx - aim.pos.vx ) / 256;
                    d.vy = ( entry->move.pos.vy - aim.pos.vy ) / 256;
                    d.vz = ( entry->move.pos.vz - aim.pos.vz ) / 256;
                    dxz = SquareRoot0( d.vx * d.vx + d.vz * d.vz );
                    model->view.scale.vy = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 100;
                    if ( entry->move.left % 6 == 0 ) {
                        Snd_Play( 0x1B );
                        Btl_StartPlainEffect( ctx, 0, 0x6D, entry->move.pos, 0x7D00 );
                    }
                    if ( entry->move.left > 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                } else {
                    entry->move.pos.vx = aim.from.vx + ofs[0][i - 2];
                    entry->move.pos.vy = aim.from.vy + ofs[1][i - 2];
                    entry->move.pos.vz = aim.from.vz + ofs[2][i - 2];
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( entry->move.left > 0 ) {
                        entry->move.left--;
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                    }
                }
            }
        }
        if ( !live ) {
            Snd_Play( 0x25 );
            Btl_FxEnemyBolt( ctx, btlEffectArgs[rec - btlEffects].unit,
                             btlEffectArgs[rec - btlEffects].target );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}
#endif

/*
================
Btl_EffectCrimsonStorm

The handler of FXKIND_CRIMSON_STORM ("Crimson Storm!"). Step 1: the record moves on; each entry
with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_CLUT) facing along its move
(Btl_AngleTo, half a turn more when the record target is a party unit; pitched by Btl_NegAngleTo)
at scale 0xA000, 0; an entry without one shows its object (kind gfxId, 1); both over 16 frames. The
back colour lightBackColor starts at 0x20. Step 2: each model steps its move but stays at the place
before the step, shrinks by 0x800 a frame and stretches to the length of the step (from its start's
height, Btl_MoveLength); at scale 0 it goes and Btl_FxEnemyBlast runs from the unit on the target.
Each object steps and shows Btl_StartPlainEffect's kind 0, 0x7B at its place every fourth frame
until its frames run out. When nothing is left, the screen fades (Gfx_SetFade), the record ends,
takes one from btlEffectsLeft, is freed and the colours go back. While the record runs the camera
looks at the first entry's place
================
*/
void Btl_EffectCrimsonStorm( btlCtx_t *ctx, btlEffect_t *rec )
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
                    model->clutRow = 0;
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
                        Btl_FxEnemyBlast( ctx, btlEffectArgs[rec - btlEffects].unit,
                                          btlEffectArgs[rec - btlEffects].target );
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( ( move->left & 3 ) == 1 ) {
                        Btl_StartPlainEffect( ctx, 0, 0x7B, move->pos, 0x7D00 );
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
func_80180114

The handler of kind FXKIND_CDEF05 + 9 (func_8017CE34, which no skill uses): shows the model of each
entry in use at scale 0, tipped a quarter (0x400) about x, in the record's colour; then grows the
models (0x40 a frame) and turns them (0x40 about x and y, 0x10 about z), with a random CLUT row
(MDLF_CLUT) once their delay is out, each after its delay move.frames, lowering all but the first,
and fades their colours by the record's timer: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_80180114( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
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
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.rot.vx = 0x400;
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= MDLF_COLOR;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vz += 0x10;
                model->view.rot.vx += 0x40;
                model->view.rot.vy += 0x40;
                model->view.scale.vx += 0x40;
                model->view.scale.vy += 0x40;
                model->view.scale.vz += 0x40;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= MDLF_SHOWN;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    model->clutRow = rand() & 7;
                    if ( model->color[0] != 0 ) {
                        model->color[0] += rec->timer;
                    }
                    if ( model->color[1] != 0 ) {
                        model->color[1] += rec->timer;
                    }
                    if ( model->color[2] != 0 ) {
                        model->color[2] += rec->timer;
                    }
                    model->flags |= MDLF_CLUT | MDLF_COLOR;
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
func_801804E4

The handler of kind FXKIND_CDEF05 + 10 (func_8017CF2C, which no skill uses): shows the model of
each entry in use at height 0 and the record's colour; then grows the models (0x80 wide, 0x200 high
a frame) and turns them by 0x40, each after its delay move.frames, lowering all but the first, and
fades their colours by the record's timer: up to 0x80 (step 2), then, with the step negated, down
to 0 (step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_801804E4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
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
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy = 0;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= MDLF_COLOR;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x40;
                model->view.scale.vx += 0x80;
                model->view.scale.vy += 0x200;
                model->view.scale.vz += 0x80;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= MDLF_SHOWN;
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
                    model->flags |= MDLF_COLOR;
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
Btl_EffectInvert

The handler of FXKIND_INVERT ("Shriek!", "Gas Cloud!", "Invade!" and the like): turns the target
unit's CLUT row (partyImageArea's place, down by the unit's slot) into its complement and back,
through the buffer invertCluts (rows 0..2 saved, row 3 the work row). Step 1 saves the row
(StoreImage). Step 2 moves each colour's r, g and b by the timer (+4 a frame) toward 0x1F minus
itself, then holds from 0x21 and at 0x61 runs Btl_FxEnemyAilment from the unit on the target. Step
3 moves them back the same way; at 0x21 the record ends and takes one from btlEffectsLeft. Bit
0x8000 of the unit's flags is set while it runs
================
*/
void Btl_EffectInvert( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlImageArea_t area;
    btlImageArea_t *pa;   // retail keeps &area in one register from the copy on (so does
                            // Btl_LoadImages with its copies of fieldImageArea0)
    RECT rect;
    btlUnit_t *unit;
    u16 *src;
    u16 *dst;
    s32 i;
    s32 j;
    s32 r;
    s32 g;
    s32 b;
    s32 tr;
    s32 tg;
    s32 tb;

    area = partyImageArea;
    pa = &area;
    DrawSync( 0 );
    unit = btlEffectArgs[rec - btlEffects].target;
    unit->flags |= 0x8000;
    pa->clutY += unit->slot;
    switch ( rec->step ) {
    case 1:
        i = 0;  // retail clears the row count before the step's stores
        rec->step++;
        rec->timer = 0;
        for ( ; i < 1; i++ ) {
            setRECT( &rect, pa->clutX, pa->clutY, 0x70, 1 );
            StoreImage( &rect, (u_long *)invertCluts[unit->slot + i] );
            DrawSync( 0 );
            pa->clutY++;
        }
        break;
    case 2:
        rec->timer += 4;
        if ( rec->timer > 0x60 ) {
            rec->timer = 0;
            rec->step++;
            Btl_SetAnimDone( ctx, unit->objId, 0 );
            Btl_FxEnemyAilment( ctx, btlEffectArgs[rec - btlEffects].unit,
                                btlEffectArgs[rec - btlEffects].target );
        } else if ( rec->timer > 0x20 ) {
            Btl_SetAnimDone( ctx, unit->objId, 1 );
        } else {
            for ( i = 0; i < 1; i++ ) {
                src = invertCluts[unit->slot + i];
                dst = invertCluts[3];
                for ( j = 0; j < 0x70; j++ ) {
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
                setRECT( &rect, pa->clutX, pa->clutY, 0x70, 1 );
                LoadImage( &rect, (u_long *)invertCluts[3] );
                DrawSync( 0 );
                pa->clutY++;
            }
        }
        break;
    case 3:
        rec->timer += 4;
        if ( rec->timer > 0x20 ) {
            rec->step = 0;
            btlEffectsLeft--;
            unit->flags &= ~0x8000;
        } else {
            for ( i = 0; i < 1; i++ ) {
                src = invertCluts[unit->slot + i];
                dst = invertCluts[3];
                for ( j = 0; j < 0x70; j++ ) {
                    tr = *src & 0x1F;
                    tg = ( *src >> 5 ) & 0x1F;
                    tb = ( *src >> 10 ) & 0x1F;
                    r = 0x1F - tr;
                    g = 0x1F - tg;
                    b = 0x1F - tb;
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
                setRECT( &rect, pa->clutX, pa->clutY, 0x70, 1 );
                LoadImage( &rect, (u_long *)invertCluts[3] );
                DrawSync( 0 );
                pa->clutY++;
            }
        }
        break;
    }
}

/*
================
Btl_EffectNegativeRainbow

The handler of FXKIND_NEGATIVE_RAINBOW ("Negative Rainbow!"), as Btl_EffectBeam with a delay: step
1 turns each entry's model on (scale 0x8000, 0; its clutRow from the entry's move.ease,
rainbowCluts) or shows its object, over 6 frames after a delay of i rounded down to even. Step 2
counts each entry's delay down first; a model then aims along its step and shrinks by 0x800 to 0,
an object steps, shows Btl_StartPlainEffect's kind 0, gfxId every fourth frame and goes once its
frames run out. When nothing is left, the screen fades (Gfx_SetFade), the record ends, takes one
from btlEffectsLeft, is freed and the colours go back. While the record runs the camera looks at
the first entry's place
================
*/
void Btl_EffectNegativeRainbow( btlCtx_t *ctx, btlEffect_t *rec )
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
                    entry->move.ease = i / 2 * 2;
                    entry->move.frames = 6;
                    entry->move.left = 6;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.ease = i / 2 * 2;
                    entry->move.frames = 6;
                    entry->move.left = 6;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
        Btl_StopLight( ctx );
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( move->ease != 0 ) {
                    move->ease--;
                    live++;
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
            return;
        }
        break;
    default:
        return;
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}
