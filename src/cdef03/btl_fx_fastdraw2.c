// btl_fx_fastdraw2.c -- the effects of the Fast Draws Soul Breaker, Guilty Blade, Magnum Fang,
// Shadow Bind, Phazer Zapp, Cosmic Nova, Void and Trump Card (fastDrawNames 8-15), and of the enemy
// skills "Guilty Blade!" and "Magnum Fang!" (BIN\CDEF.BIN entry 3, loaded at 0x8017C000). All names
// are invented (R7): the skills' own names come from main's tables, the other names say what the
// code does. Map and evidence: reports/overlays.md, section 4.
// Text at offset 0xD4 of the overlay, formerly D4.c; the file name is invented (R7).

#include "common.h"
#include "cdef03/btl_fx_fastdraw2.h"

#include <abs.h>
#include <rand.h>

/* ===== The spawner and its settings ===== */

/*
================
Btl_SpawnEffects

The spawner: starts spawn.records effect records of kind spawn.kind, each with `count` entries
(entryFlags, gfxId) that move from unit's place to target's (plus their offsets and, with
SPAWNF_LIFT_FROM / SPAWNF_LIFT_TO, fromLift / toLift times their heights), or with SPAWNF_POINTS
from *from to *to. SPAWNF_SCATTER scatters the end, SPAWNF_STAGGER staggers the frames left (frames
+ left * i + a random part). Each record's timer is `timer` (times the entry count with
SPAWNF_TIMER_STEP), and its btlEffectArgs record gets unit, target, flags, arg and arg2;
SPAWNF_TURN / SPAWNF_SCALE give its models spawnTurn / spawnScale. Returns 0 if a record could not
be started, else 1
================
*/
s32 Btl_SpawnEffects( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlEffect_t *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( i = 0; i < spawn.count; i++ ) {
        entries[i].flags = spawn.entryFlags;
        entries[i].gfxId = spawn.gfxId;
        if ( !( spawn.flags & SPAWNF_POINTS ) ) {
            entries[i].move.from = Btl_GetUnitMove( unit )->pos;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            if ( spawn.flags & SPAWNF_LIFT_FROM ) {
                entries[i].move.from.vy += Btl_GetUnitHeight( unit ) * spawn.fromLift;
            }
            if ( spawn.flags & SPAWNF_LIFT_TO ) {
                entries[i].move.to.vy += Btl_GetUnitHeight( target ) * spawn.toLift;
            }
        } else {
            entries[i].move.from = *spawn.from;
            entries[i].move.to = *spawn.to;
            entries[i].move.pos = *spawn.from;
        }
        if ( spawn.flags & SPAWNF_SCATTER ) {
            entries[i].move.to.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].move.to.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( spawn.flags & SPAWNF_STAGGER ) {
            entries[i].move.left = spawn.frames + spawn.left * i +
                                 rand() % ( spawn.left >> 2 );
        } else {
            entries[i].move.left = spawn.left;
        }
        entries[i].move.frames = spawn.frames;
        entries[i].move.ease = spawn.ease;
    }
    for ( j = 0; j < spawn.records; j++ ) {
        id = Btl_StartUpperEffect( ctx, spawn.kind, spawn.count, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            if ( spawn.flags & SPAWNF_TIMER_STEP ) {
                effect->timer = spawn.timer * i;
            } else {
                effect->timer = spawn.timer;
            }
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].flags = spawn.flags;
            btlEffectArgs[id].arg = spawn.arg;
            btlEffectArgs[id].arg2 = spawn.arg2;
            entry = effect->entries;
            if ( spawn.flags & ( SPAWNF_TURN | SPAWNF_SCALE ) ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->count; j++, entry++ ) {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        if ( spawn.flags & SPAWNF_TURN ) {
                            model->view.rot.vx = spawnTurn.vx;
                            model->view.rot.vy = spawnTurn.vy;
                            model->view.rot.vz = spawnTurn.vz;
                        }
                        if ( spawn.flags & SPAWNF_SCALE ) {
                            model->view.scale.vx = spawnScale.vx;
                            model->view.scale.vy = spawnScale.vy;
                            model->view.scale.vz = spawnScale.vz;
                        }
                    } else if ( spawn.flags & SPAWNF_SCALE ) {
                        obj->anim.scale.vx = spawnScale.vx;
                        obj->anim.scale.vy = spawnScale.vy;
                    }
                }
            }
        } else {
            return 0;
        }
    }
    return 1;
}

/*
================
Btl_SetObjColorMatrix

Sets objColorMatrix, the light Btl_EffectGlow puts on the unit's object: white from all three
lights when r, g and b are 0, else light 0 in (r, g, b) and the others off
================
*/
void Btl_SetObjColorMatrix( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        objColorMatrix.m[0][0] = objColorMatrix.m[1][1] = objColorMatrix.m[2][2] = ONE;
        objColorMatrix.m[1][0] = objColorMatrix.m[2][0] = 0;
    } else {
        objColorMatrix.m[1][1] = objColorMatrix.m[2][2] = 0;
        objColorMatrix.m[0][0] = r;
        objColorMatrix.m[1][0] = g;
        objColorMatrix.m[2][0] = b;
    }
}

/*
================
Btl_SetSpawnScale

Sets spawnScale, the scale SPAWNF_SCALE gives the models (ONE: life size). The last three arguments
go to a second vector that nothing reads
================
*/
void Btl_SetSpawnScale( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 )
{
    spawnScale.vx = x;
    spawnScale.vy = y;
    spawnScale.vz = z;
    D_8018237C.vx = arg3;
    D_8018237C.vy = arg4;
    D_8018237C.vz = arg5;
}

/*
================
Btl_TurnAlongMove

Turns model to face along the entry's move, from its from to its to, plus the offsets rx, ry and rz
(4096 to the turn)
================
*/
void Btl_TurnAlongMove( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
{
    btlMove_t *move;
    s32 yaw;
    s32 pitch;

    move = &entry->move;
    yaw = ratan2( move->from.vx / 256 - move->to.vx / 256,
                  move->from.vz / 256 - move->to.vz / 256 ) + 0x800;
    pitch = ratan2( move->to.vy / 256 - move->from.vy / 256,
                    ABS( move->to.vz / 256 - move->from.vz / 256 ) ) + 0x800;
    model->view.rot.vx = ( pitch + rx + 0x1000 ) % 0x1000;
    model->view.rot.vy = ( yaw + ry + 0x1000 ) % 0x1000;
    model->view.rot.vz = ( rz + 0x1000 ) % 0x1000;
}

/*
================
Btl_TurnAlongMoveNeg

Btl_TurnAlongMove with the pitch the other way (as main's Btl_NegAngleTo is to Btl_AngleTo)
================
*/
void Btl_TurnAlongMoveNeg( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
{
    btlMove_t *move;
    s32 yaw;
    s32 pitch;

    move = &entry->move;
    yaw = ratan2( move->from.vx / 256 - move->to.vx / 256,
                  move->from.vz / 256 - move->to.vz / 256 ) + 0x800;
    pitch = ratan2( move->from.vy / 256 - move->to.vy / 256,
                    ABS( move->to.vz / 256 - move->from.vz / 256 ) ) + 0x800;
    model->view.rot.vx = ( pitch + rx + 0x1000 ) % 0x1000;
    model->view.rot.vy = ( yaw + ry + 0x1000 ) % 0x1000;
    model->view.rot.vz = ( rz + 0x1000 ) % 0x1000;
}

/*
================
Btl_PlaceMove

Sets a move's pos between its from and its to, by the frames left: what Btl_StepMove (btl_util)
does, without counting the frame
================
*/
void Btl_PlaceMove( btlMove_t *move )
{
    move->pos.vx = move->to.vx + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz + ( move->from.vz - move->to.vz ) * move->left / move->frames;
}

/* ===== The shared effects (FXKIND_GLOW, _SPRAY) ===== */

/*
================
Btl_SpawnGlow

Starts FXKIND_GLOW at who (a unit, or with SPAWNF_POINTS two VECTORs, from and to): one model 0x5F
for 32 frames; flags takes FXF_LIGHT with its colours and FXF_OBJ_LIGHT. The handler reads neither
arg nor arg2
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void Btl_SpawnGlow( btlCtx_t *ctx, void *who, s32 arg, s32 arg2, s32 flags )
{
    btlUnit_t *target;
    VECTOR *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        spawn.from = &pos[0];
        spawn.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    spawn.flags = flags;
    spawn.kind = FXKIND_GLOW;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5F;
    spawn.count = 1;
    spawn.records = 1;
    spawn.arg = arg;
    spawn.left = 0x20;
    spawn.frames = 0x20;
    spawn.arg2 = arg2;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, target, target );
}

/*
================
Btl_SpawnSpray

Starts FXKIND_SPRAY from pos[0]: count sprites of animation gfxId, frames frames each, sent apart
by spread (Btl_SetSprayMove). pos[1] goes along as the spawner's `to`, which Btl_SetSprayMove sets
again. With SPRAYF_GROW each sprite grows by 0x200 a frame
================
*/
void Btl_SpawnSpray( btlCtx_t *ctx, VECTOR *pos, s32 gfxId, s32 count, s32 frames, s32 spread,
                     s32 flags )
{
    spawn.kind = FXKIND_SPRAY;
    spawn.entryFlags = 4;
    spawn.records = 1;
    spawn.gfxId = gfxId;
    spawn.count = count;
    spawn.arg = 0x200;
    spawn.from = pos;
    spawn.to = pos + 1;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.flags = flags | SPAWNF_POINTS | FXF_SHOWN;
    spawn.left = frames;
    spawn.frames = frames;
    spawn.arg2 = spread;
    Btl_SpawnEffects( ctx, NULL, NULL );
}

/* ===== The Fast Draws' effects ===== */

/*
================
Btl_FxSoulBreaker

"Soul Breaker": target lit, a glow, and eight rays (0x50) out from target (Btl_StepSoulBreaker). It
also works out both places (each plus its offset) but never uses them: the flags do not ask for
SPAWNF_POINTS
================
*/
s32 Btl_FxSoulBreaker( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR to;
    VECTOR from;

    to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &to, Btl_GetUnitOffset( target ) );
    from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &from, Btl_GetUnitOffset( unit ) );
    Btl_SetObjColorMatrix( 0x800, 0x800, 0x800 );
    Btl_SpawnGlow( ctx, target, 0, 0, FXF_OBJ_LIGHT );
    spawn.flags = SPAWNF_TURN | FXF_SHOWN | FXF_LIGHT | FXF_GREY;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x50;
    spawn.count = 8;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0;
    spawn.arg2 = MODELS_SOUL_BREAKER;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
Btl_FxSoulBreakerHit

"Soul Breaker", the hit: one growing sprite (0x74) at target, sent in z towards unit by the
distance between the two, in steps of 64 (0 to 7). pos[1] is unit's place, which the spray does not
use
================
*/
s32 Btl_FxSoulBreakerHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];
    s32 n;

    pos[0] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( target ) );
    pos[1] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( unit ) );
    n = MAX( MIN( ( pos[0].vz / 256 - pos[1].vz / 256 + 0x40 ) / 64, 7 ), 0 );
    Btl_SpawnSpray( ctx, pos, 0x74, 1, 0x20, n + 8, SPRAYF_GROW );
    return 0;
}

/*
================
Btl_FxGuiltyBlade

"Guilty Blade": the blade (0x5A) from unit up to (0, -0xFA00, 0) (Btl_StepGuiltyBlade brings it
down on the targets), a trail of plain effects 0x3D behind it
================
*/
s32 Btl_FxGuiltyBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR from;
    VECTOR to;

    from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &from, Btl_GetUnitOffset( unit ) );
    to.vx = 0;
    to.vy = -0xFA00;
    to.vz = 0;
    Btl_SetSpawnScale( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_POINTS | FXF_SHOWN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5A;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0x3D;
    spawn.arg2 = MODELS_GUILTY_BLADE;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.from = &from;
    spawn.to = &to;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
Btl_FxEnemyGuiltyBlade

The enemy skill "Guilty Blade!": the two sprays (0x6C, 0x59) that end Jack's (Btl_StepGuiltyBlade),
at a fixed place. pos[1] is never set: the spray does not use it
================
*/
void Btl_FxEnemyGuiltyBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0].vx = 0;
    pos[0].vy = -0x3200;
    pos[0].vz = -0xFA00;
    Btl_SpawnSpray( ctx, pos, 0x6C, 0x10, 0x20, 0x7717, 0 );
    Btl_SpawnSpray( ctx, pos, 0x59, 0x10, 0x20, 0x7717, 0 );
}

/*
================
Btl_FxGuiltyBladeHit

"Guilty Blade", the hit: a model burst on target
================
*/
void Btl_FxGuiltyBladeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartModelBurst( ctx, target, 0, 2, 0xA );
}

/*
================
Btl_FxEnemyGuiltyBladeHit

The enemy skill "Guilty Blade!", the hit: Btl_FxGuiltyBladeHit and a flinch
================
*/
void Btl_FxEnemyGuiltyBladeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_FxGuiltyBladeHit( ctx, unit, target );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxMagnumFang

"Magnum Fang", and the enemy skill "Magnum Fang!": a white flash and the fangs (0x5E) that come in
on target from all sides (Btl_StepMagnumFang)
================
*/
s32 Btl_FxMagnumFang( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    Btl_SetSpawnScale( 0x800, 0x800, 0x800, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5E;
    spawn.count = 0xC;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0;
    spawn.arg2 = MODELS_MAGNUM_FANG;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
Btl_FxMagnumFangHit

"Magnum Fang", the hit: sound 0x1D, a burst and a fading burst on target
================
*/
void Btl_FxMagnumFangHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    Btl_StartFadingBurst( ctx, target, 0x10, 2, 0xA, 0x50 );
}

/*
================
Btl_FxEnemyMagnumFangHit

The enemy skill "Magnum Fang!", the hit: Btl_FxMagnumFangHit and a flinch
================
*/
void Btl_FxEnemyMagnumFangHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_FxMagnumFangHit( ctx, unit, target );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxShadowBind

"Shadow Bind": one blade (0x5A) from unit to target in 16 frames (Btl_StepShadowBind), a trail of
plain effects behind it: 0x5B when target has UST_NULLIFY, else 0x3D
================
*/
s32 Btl_FxShadowBind( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN | MODELSF_SLOW_TRAIL;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5A;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    if ( Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
        spawn.arg = 0x5B;
    } else {
        spawn.arg = 0x3D;
    }
    spawn.arg2 = MODELS_SHADOW_BIND;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/* ===== "Phazer Zapp" ===== */

/*
================
Btl_FxPhazerZappGather

"Phazer Zapp", before the hit: twice two sprays at unit, their animations by the highest element of
its attack. pos[1] is never set: the spray does not use it
================
*/
void Btl_FxPhazerZappGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];
    s32 kind;
    s32 i;

    if ( unit->attackElements & ELEM_EARTH ) {
        kind = 0x35;
    } else if ( unit->attackElements & ELEM_WATER ) {
        kind = 0x30;
    } else if ( unit->attackElements & ELEM_FIRE ) {
        kind = 0x26;
    } else if ( unit->attackElements & ELEM_WIND ) {
        kind = 0x23;
    } else if ( unit->attackElements & ELEM_THUNDER ) {
        kind = 0x29;
    } else if ( unit->attackElements & ELEM_HOLY ) {
        kind = 0x2C;
    } else if ( unit->attackElements & ELEM_EVIL ) {
        kind = 0x38;
    } else {
        kind = 0x32;
    }
    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    for ( i = 0; i < 2; i++ ) {
        Btl_SpawnSpray( ctx, pos, kind, 0x10, 0x20, 0x7212, 0 );
        Btl_SpawnSpray( ctx, pos, kind + 1, 0x10, 0x20, 0x7212, 0 );
    }
}

/*
================
Btl_FxPhazerZapp

"Phazer Zapp": sound 0x1F, a white flash and a growing model (0x61) on target, its colour by the
lowest element bit of unit's attack (8 without one; Btl_StepPhazerZapp)
================
*/
s32 Btl_FxPhazerZapp( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    s32 bit;

    for ( bit = 0; bit < 8; bit++ ) {
        if ( ( unit->attackElements >> bit ) & 1 ) {
            break;
        }
    }
    Snd_Play( 0x1F );
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    Btl_SetSpawnScale( 0, 0, 0, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x61;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = bit;
    spawn.arg2 = MODELS_PHAZER_ZAPP;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
Btl_FxPhazerZappHit

"Phazer Zapp", the hit: runs the one for the highest element of unit's attack
================
*/
void Btl_FxPhazerZappHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( unit->attackElements & ELEM_EARTH ) {
        Btl_FxPhazerEarth( ctx, unit, target );
    } else if ( unit->attackElements & ELEM_WATER ) {
        Btl_FxPhazerWater( ctx, unit, target );
    } else if ( unit->attackElements & ELEM_FIRE ) {
        Btl_FxPhazerFire( ctx, unit, target );
    } else if ( unit->attackElements & ELEM_WIND ) {
        Btl_FxPhazerWind( ctx, unit, target );
    } else if ( unit->attackElements & ELEM_THUNDER ) {
        Btl_FxPhazerThunder( ctx, unit, target );
    } else if ( unit->attackElements & ELEM_HOLY ) {
        Btl_FxPhazerHoly( ctx, unit, target );
    } else if ( unit->attackElements & ELEM_EVIL ) {
        Btl_FxPhazerEvil( ctx, unit, target );
    } else {
        Btl_FxPhazerPlain( ctx, unit, target );
    }
}

/*
================
Btl_FxPhazerEarth

"Phazer Zapp" with ELEM_EARTH: models (0x5E) that shoot up from the ground around target
(Btl_StepPhazerEarth), a burst and a flinch
================
*/
void Btl_FxPhazerEarth( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5E;
    spawn.count = 8;
    spawn.records = 1;
    spawn.left = 0xA0;
    spawn.frames = 0xA0;
    spawn.arg = 0;
    spawn.arg2 = MODELS_PHAZER_EARTH;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0xA, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerWater

"Phazer Zapp" with ELEM_WATER: one model (0x5F) that closes in on target (FXKIND_PHAZER_WATER), as
large as target; its handler ends with Btl_FxFreezeHit
================
*/
s32 Btl_FxPhazerWater( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x5F;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    entry.move.left = 0x10;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_PHAZER_WATER, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
Btl_FxFreezeHit

The ice hit, of "Phazer Zapp" with ELEM_WATER (cdef03) and of the spell "Freeze" (cdef08): sound
0x1D, a burst, a model burst and a flinch
================
*/
void Btl_FxFreezeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6C, 0x6C );
    Btl_StartModelBurst( ctx, target, 6, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerFire

"Phazer Zapp" with ELEM_FIRE: sound 0x1D, a burst and a flinch
================
*/
void Btl_FxPhazerFire( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerWind

"Phazer Zapp" with ELEM_WIND: a growing whirl (0x47) on target (Btl_StepPhazerWind), a burst and a
flinch
================
*/
void Btl_FxPhazerWind( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0, 0, 0, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x47;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x40;
    spawn.frames = 0x40;
    spawn.arg = 0;
    spawn.arg2 = MODELS_PHAZER_WIND;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x67, 0x67 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerThunder

"Phazer Zapp" with ELEM_THUNDER: two crossed bolts (0x5D) on target (Btl_StepPhazerThunder), a
burst and a flinch
================
*/
void Btl_FxPhazerThunder( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x1000, 0x2000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5D;
    spawn.count = 2;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0;
    spawn.arg2 = MODELS_PHAZER_THUNDER;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x6D, 0x6D );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerHoly

"Phazer Zapp" with ELEM_HOLY: sound 0x1D, a burst and a flinch
================
*/
void Btl_FxPhazerHoly( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x91, 0x91 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerEvil

"Phazer Zapp" with ELEM_EVIL: sound 0x1D, a burst and a flinch
================
*/
void Btl_FxPhazerEvil( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x90, 0x90 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
Btl_FxPhazerPlain

"Phazer Zapp" without an element: sound 0x1D, a burst and a flinch
================
*/
void Btl_FxPhazerPlain( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x11, 4, 8, 0xA, 0x3C );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/* ===== "Cosmic Nova", "Void" and "Trump Card" ===== */

/*
================
Btl_FxCosmicNova

"Cosmic Nova": 16 models (0x62) from unit towards the targets (Btl_StepCosmicNova)
================
*/
void Btl_FxCosmicNova( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x62;
    spawn.count = 0xA;
    spawn.records = 1;
    spawn.left = 0x40;
    spawn.frames = 0x40;
    spawn.arg = 0;
    spawn.arg2 = MODELS_COSMIC_NOVA;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
}

/*
================
Btl_FxVoid

"Void": three rings of eight models (0x4F), one at each of voidPlaces (FXKIND_VOID)
================
*/
s32 Btl_FxVoid( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 8; j++ ) {
            entries[j].flags = 2;
            entries[j].gfxId = 0x4F;
            entries[j].move.from = voidPlaces[i];
            entries[j].move.left = 0x100;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_VOID, 8, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = 3;
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_SpawnTrumpCardSprays

Twice two sprays at unit, their animations by trumpCardLevel (trumpCardSprays, trumpCardSprays2),
frames frames each and as large as scale. arg2 is not read
================
*/
void Btl_SpawnTrumpCardSprays( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 frames, s32 scale )
{
    VECTOR pos[2];
    s32 i;

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    Btl_SetSpawnScale( scale, scale, 0, 0, 0, 0 );
    for ( i = 0; i < 2; i++ ) {
        Btl_SpawnSpray( ctx, pos, trumpCardSprays[trumpCardLevel], 0x10, frames, 0x7212,
                        SPAWNF_SCALE );
        Btl_SpawnSpray( ctx, pos, trumpCardSprays2[trumpCardLevel], 0x10, frames, 0x7212,
                        SPAWNF_SCALE );
    }
}

/*
================
Btl_FxTrumpCardGather

"Trump Card", before the hit: Btl_SpawnTrumpCardSprays on unit for 16 frames
================
*/
s32 Btl_FxTrumpCardGather( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 arg3 )
{
    Btl_SpawnTrumpCardSprays( ctx, unit, arg3, 0x10, 0x1000 );
    return 0;
}

/*
================
Btl_FxTrumpCard

"Trump Card": a white flash and the cards (0x61) on target (Btl_StepTrumpCard)
================
*/
s32 Btl_FxTrumpCard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    spawn.flags = SPAWNF_TURN | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x61;
    spawn.count = 2;
    spawn.records = 1;
    spawn.left = 0x40;
    spawn.frames = 0x40;
    spawn.arg = 0;
    spawn.arg2 = MODELS_TRUMP_CARD;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
func_8017E4C4

Empty: the handler of kind FXKIND_CDEF03 + 0, the scatter of cdef00..02; nothing starts it here
================
*/
void func_8017E4C4( void )
{
}

/* ===== The shared effects' handlers ===== */

/*
================
Btl_EffectGlow

The handler of FXKIND_GLOW (named for what it does): a still model with a light at its place. Step
1, after the record's delay: FXF_OBJ_LIGHT lights the unit's object (Btl_SetObjLight:
objColorMatrix, objBackColor); each entry shows its model, and with FXF_LIGHT the field darkens and
the light (lightBackColor) goes to the first entry's place: grey with FXF_GREY, else each of r, g
and b goes up by 0x10 to 0x80 with FXF_RED, FXF_GREEN, FXF_BLUE, or down to 0. Step 2: each entry
places its model and the light goes on the same way. When this is the last effect left
(btlEffectsLeft) the models go, the record ends and the light and the field go back
================
*/
void Btl_EffectGlow( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 16 bytes below model (make eucheck: source): a VECTOR, as in
    // cdef01's Btl_EffectGlow. R36: declared, unused
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    s32 live;
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 flags = btlEffectArgs[n].flags;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;

    move = NULL;
    switch ( rec->step ) {
    case 1:
        if ( rec->timer != 0 ) {
            rec->timer--;
            break;
        }
        entry = rec->entries;
        if ( flags & FXF_OBJ_LIGHT ) {
            Btl_SetObjLight( Btl_GetUnitObj( unit ), objColorMatrix, objBackColor );
        }
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                move = &entry->move;
                if ( flags & FXF_SHOWN ) {
                    model->flags |= MDLF_SHOWN;
                }
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                if ( ( flags & FXF_LIGHT ) && i == 0 ) {
                    if ( !( flags & FXF_GREY ) ) {
                        if ( flags & FXF_RED ) {
                            if ( lightBackColor.r < 0x80 ) {
                                lightBackColor.r += 0x10;
                            }
                        } else {
                            if ( lightBackColor.r ) {
                                lightBackColor.r -= 0x10;
                            }
                        }
                        if ( flags & FXF_GREEN ) {
                            if ( lightBackColor.g < 0x80 ) {
                                lightBackColor.g += 0x10;
                            }
                        } else {
                            if ( lightBackColor.g ) {
                                lightBackColor.g -= 0x10;
                            }
                        }
                        if ( flags & FXF_BLUE ) {
                            if ( lightBackColor.b < 0x80 ) {
                                lightBackColor.b += 0x10;
                            }
                        } else {
                            if ( lightBackColor.b ) {
                                lightBackColor.b -= 0x10;
                            }
                        }
                        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
                    } else {
                        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
                        Btl_SetFieldColor( ctx, 0, 0, 0, 0x10, 0 );
                        Btl_SetLightColor( ctx, 0x800, 0x800, 0x800, 0, 0, LIGHTF_COLOR );
                    }
                    Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b,
                                       0, 0, LIGHTF_BACK );
                    Btl_StopLight( ctx );
                    Btl_PlaceLight( ctx, move->pos );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    case 2:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                if ( btlEffectsLeft == 1 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
                if ( ( flags & FXF_LIGHT ) && i == 0 ) {
                    if ( !( flags & FXF_GREY ) ) {
                        if ( flags & FXF_RED ) {
                            if ( lightBackColor.r < 0x80 ) {
                                lightBackColor.r += 0x10;
                            }
                        } else {
                            if ( lightBackColor.r ) {
                                lightBackColor.r -= 0x10;
                            }
                        }
                        if ( flags & FXF_GREEN ) {
                            if ( lightBackColor.g < 0x80 ) {
                                lightBackColor.g += 0x10;
                            }
                        } else {
                            if ( lightBackColor.g ) {
                                lightBackColor.g -= 0x10;
                            }
                        }
                        if ( flags & FXF_BLUE ) {
                            if ( lightBackColor.b < 0x80 ) {
                                lightBackColor.b += 0x10;
                            }
                        } else {
                            if ( lightBackColor.b ) {
                                lightBackColor.b -= 0x10;
                            }
                        }
                    }
                    Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b,
                                       0, 0, LIGHTF_BACK );
                    Btl_PlaceLight( ctx, move->pos );
                }
            }
        }
        if ( btlEffectsLeft == 1 ) {
            btlEffectsLeft--;
            rec->step = 0;
            if ( ( flags & FXF_LIGHT ) && move != NULL ) {
                Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                Btl_ReturnLight( ctx, 0x20 );
                Btl_ReturnFieldColor( ctx, 0x20 );
            }
            if ( flags & FXF_OBJ_LIGHT ) {
                Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
            }
        }
        break;
    }
}

/*
================
Btl_SetSprayMove

Sets a sprite's move: from its place to a point that arg2 of the record's btlEffectArgs gives, per
axis x, y, z in bits 8-11, 4-7 and 0-3: a distance in units of 0x40, below 0 with the top bit. Bits
0x4000, 0x2000, 0x1000 take a random part of up to twice that off, bits 0x40000, 0x20000, 0x10000
move the start along. Its frames left are its frames plus i, and the last entry moves the record
on. Returns 1
================
*/
s32 Btl_SetSprayMove( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry, s32 i )
{
    s32 flags = btlEffectArgs[rec - btlEffects].arg2;
    s32 nx;
    s32 ny;
    s32 nz;
    s32 d;

    entry->move.to = entry->move.from;
    if ( flags & 0xF00 ) {
        if ( flags & 0x800 ) {
            d = -( ( ( flags >> 8 ) & 7 ) << 6 );
        } else {
            nx = ( flags >> 8 ) & 7;
            d = nx << 6;
            if ( flags & 0x4000 ) {
                d -= rand() % ( nx << 7 );
            }
        }
        entry->move.to.vx += d << 8;
        if ( flags & 0x40000 ) {
            entry->move.from.vx = entry->move.to.vx;
        }
    }
    if ( flags & 0xF0 ) {
        if ( flags & 0x80 ) {
            d = -( ( ( flags >> 4 ) & 7 ) << 6 );
        } else {
            ny = ( flags >> 4 ) & 7;
            d = ny << 6;
            if ( flags & 0x2000 ) {
                d -= rand() % ( ny << 7 );
            }
        }
        entry->move.to.vy += d << 8;
        if ( flags & 0x20000 ) {
            entry->move.from.vy = entry->move.to.vy;
        }
    }
    if ( flags & 0xF ) {
        if ( flags & 0x8 ) {
            d = -( ( flags & 7 ) << 6 );
        } else {
            nz = flags & 7;
            d = nz << 6;
            if ( flags & 0x1000 ) {
                d -= rand() % ( nz << 7 );
            }
        }
        entry->move.to.vz += d << 8;
        if ( flags & 0x10000 ) {
            entry->move.from.vz = entry->move.to.vz;
        }
    }
    entry->move.left = entry->move.frames + i;
    if ( i == rec->count - 1 ) {
        rec->step++;
    }
    return 1;
}

/*
================
Btl_EffectSpray

The handler of FXKIND_SPRAY (named for what it does): sprites that fly apart one after another.
Step 1, after the record's delay: each entry gets its sprite, hidden, and its move
(Btl_SetSprayMove). Step 2: each entry counts down; from the first frame of its move it shows the
sprite and moves it, larger each time by arg with SPRAYF_GROW, until the frames or the animation
run out. Every twelfth frame (spraySoundFrames) sound 0x1B plays while one of the animations 0x50,
0x51, 0x59, 0x6C or 0x90 shows. The record ends when no entry is left, and takes one from
btlEffectsLeft
R36: an implicit-int definition that falls off its end, as retail does (the branch past the sound
test leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_EffectSpray( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 sound;
    s32 n;

    sound = 0;
    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                live += Btl_SetSprayMove( ctx, rec, entry, i );
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    } else {
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    move->left--;
                }
                if ( move->left < move->frames ) {
                    if ( move->left == move->frames - 1 ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    }
                    n = rec - btlEffects;
                    if ( btlEffectArgs[n].flags & SPRAYF_GROW ) {
                        obj->anim.scale.vx += btlEffectArgs[n].arg;
                        obj->anim.scale.vy += btlEffectArgs[n].arg;
                    }
                    Btl_PlaceMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->flags ) {
                        if ( obj->anim.entry == 0x50 || obj->anim.entry == 0x51 ||
                             obj->anim.entry == 0x6C || obj->anim.entry == 0x59 ||
                             obj->anim.entry == 0x90 ) {
                            sound++;
                        }
                        if ( move->left <= 0 || !obj->anim.shown ) {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    live++;
                }
            }
        }
        if ( live ) {
            spraySoundFrames++;
            if ( sound && spraySoundFrames % 12 == 0 ) {
                Snd_Play( 0x1B );
            }
        } else {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/* ===== The steps of the models (FXKIND_MODELS) ===== */

/*
================
Btl_StepTrumpCard

The steps of "Trump Card" (MODELS_TRUMP_CARD). Step 1: the model stays at target for 64 frames, the
first entry in CLUT row 2, the others in 6. Steps 2 to 4, 16 frames each: the model is hidden, the
sprays of Btl_SpawnTrumpCardSprays start on target, and after 1 (trumpCardLevel 1 to 3), 2 (level
4) or 3 (level 0) of them target flinches and the entry is let go; at step 5 it goes
================
*/
s32 Btl_StepTrumpCard( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                       btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlMove_t *move = &entry->move;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 steps;
    s32 live;

    switch ( trumpCardLevel ) {
    case 0:
        steps = 2;
        break;
    case 1:
    case 2:
    case 3:
        steps = 0;
        break;
    case 4:
        steps = 1;
        break;
    }
    switch ( rec->step ) {
    case 1:
        live = 1;
        move->frames = 64;
        move->left = 64;
        move->from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &move->from, Btl_GetUnitOffset( target ) );
        move->to = move->from;
        move->pos = move->from;
        if ( i == 0 ) {
            model->clutRow = 2;
        } else {
            model->clutRow = 6;
        }
        model->flags |= MDLF_CLUT | MDLF_TURNED;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        *flags &= ~FXF_SHOWN;
        model->flags &= ~MDLF_SHOWN;
        Btl_SetSpawnScale( 0x2000, 0x2000, 0, 0, 0, 0 );
        move->frames = 16;
        move->left = 16;
        Btl_SpawnTrumpCardSprays( ctx, target, 0, move->left, 0x2000 );
        if ( steps <= 0 ) {
            Btl_FlinchTargetBy( ctx, target, unit );
            entry->flags &= ~0x1;
            model->used = 0;
        }
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        live = 1;
        break;
    case 3:
        move->frames = 16;
        move->left = 16;
        Btl_SpawnTrumpCardSprays( ctx, target, 1, move->left, 0x2000 );
        if ( steps < 2 ) {
            Btl_FlinchTargetBy( ctx, target, unit );
            entry->flags &= ~0x1;
            model->used = 0;
        }
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        live = 1;
        break;
    case 4:
        move->frames = 16;
        move->left = 16;
        Btl_SpawnTrumpCardSprays( ctx, target, 2, move->left, 0x2000 );
        Btl_FlinchTargetBy( ctx, target, unit );
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        live = 1;
        break;
    case 5:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MoveTrumpCard

The cards of "Trump Card" roll, the first one way and the others the other, and fade
================
*/
void Btl_MoveTrumpCard( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        if ( i == 0 ) {
            model->view.rot.vz += 0x64;
        } else {
            model->view.rot.vz -= 0x64;
        }
        model->color[0] = model->color[1] = model->color[2] = move->left * 2;
        model->flags |= 8;
    }
}

/*
================
Btl_StepSoulBreaker

The steps of "Soul Breaker" (MODELS_SOUL_BREAKER). Step 1 puts the rays at target for 32 frames,
each 0x200 further round, and holds target's animation (Btl_SetAnimDone); at step 2 they go and it
goes on
================
*/
s32 Btl_StepSoulBreaker( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;

    switch ( rec->step ) {
    case 1:
        entry->move.frames = 0x20;
        entry->move.left = 0x20;
        entry->move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entry->move.from, Btl_GetUnitOffset( target ) );
        entry->move.to = entry->move.from;
        entry->move.pos = entry->move.from;
        model->view.rot.vz = i << 9;
        model->clutRow = 2;
        model->flags |= MDLF_CLUT | MDLF_OPAQUE;
        live = 1;
        if ( i == rec->count - 1 ) {
            Btl_SetAnimDone( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), 1 );
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        entry->flags &= ~0x1;
        model->used = 0;
        live = 0;
        if ( i == rec->count - 1 ) {
            Btl_SetAnimDone( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), 0 );
        }
        break;
    }
    return live;
}

/*
================
Btl_MoveSoulBreaker

A ray of "Soul Breaker" grows out from target along its own direction and fades
================
*/
void Btl_MoveSoulBreaker( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    s32 r;

    if ( rec->step - 1 == 1 ) {
        model->view.scale.vy += 0x300;
        r = model->view.scale.vy / 200;
        entry->move.pos.vx = entry->move.from.vx
                               + ( rcos( model->view.rot.vz + 0x400 ) * r / 4096 << 8 );
        entry->move.pos.vy = entry->move.from.vy
                               + ( rsin( model->view.rot.vz + 0x400 ) * r / 4096 << 8 );
        model->color[0] = model->color[1] = model->color[2] = entry->move.left * 2;
        model->flags |= 8;
    }
}

/*
================
Btl_StepGuiltyBlade

The steps of "Guilty Blade" (MODELS_GUILTY_BLADE). Step 1 (12 frames): the blade goes up; step 2
(16 frames): it tumbles, after the plain effect 0x49 at its place; step 3 (12 frames): it comes
down to the place of the command's target; step 4 (8 frames): two sprays (0x6C, 0x59) there; then
it goes
================
*/
s32 Btl_StepGuiltyBlade( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlMove_t *move = &entry->move;
    s32 *flags = &btlEffectArgs[n].flags;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    VECTOR *pos;
    s32 live;

    switch ( rec->step ) {
    case 1:
        move->frames = 12;
        move->left = 12;
        Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        move->frames = 16;
        move->left = 16;
        live = 1;
        if ( i == rec->count - 1 ) {
            Btl_StartPlainEffect( ctx, 0, 0x49, move->pos, 0x7D00 );
            rec->step++;
        }
        break;
    case 3:
        move->frames = 12;
        move->left = 12;
        move->from = move->to;
        Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &move->to );
        move->to.vy = 0;
        Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_TRAIL;
            rec->step++;
        }
        break;
    case 4:
        move->frames = 8;
        move->left = 8;
        move->from = move->to;
        pos = &move->from;
        if ( i == rec->count - 1 ) {
            Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, pos );
            Btl_SpawnSpray( ctx, pos, 0x6C, 0x10, 0x20, 0x7717, 0 );
            Btl_SpawnSpray( ctx, pos, 0x59, 0x10, 0x20, 0x7717, 0 );
            rec->step++;
        }
    case 5:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MoveGuiltyBlade

The blade of "Guilty Blade": rolls as it goes up and comes down, tumbles in place in between
================
*/
void Btl_MoveGuiltyBlade( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    switch ( rec->step - 1 ) {
    case 1:
    case 3:
    case 4:
        model->view.rot.vz += 0x100;
        Btl_PlaceMove( move );
        break;
    case 2:
        model->view.rot.vx -= 0x80;
        model->view.rot.vy = rsin( model->view.rot.vx ) / 8;
        break;
    }
}

/*
================
Btl_StepMagnumFang

The steps of "Magnum Fang" (MODELS_MAGNUM_FANG). Step 1 puts each fang on a sphere around target,
four times its radius out (magnumFangTurns, magnumFangPitches), to come in to its centre in 3
frames, 3 frames after the one before; step 2 leaves them there, and at step 3 they go
================
*/
s32 Btl_StepMagnumFang( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 r = Btl_GetUnitRadius( target ) * 4;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        entry->move.frames = 3;
        entry->move.left = i * 3 + 3;
        entry->move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entry->move.to, Btl_GetUnitOffset( target ) );
        entry->move.from.vx = entry->move.to.vx + rsin( magnumFangTurns[i] + 0x400 ) * r / 4096;
        entry->move.from.vz = entry->move.to.vz + rcos( magnumFangTurns[i] + 0x400 ) * r / 4096;
        entry->move.from.vy = entry->move.to.vy - rsin( magnumFangPitches[i] ) * r / 4096;
        Btl_TurnAlongMove( entry, model, 0, 0x800, 0 );
        model->clutRow = 6;
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->flags |= MDLF_CLUT | MDLF_COLOR | MDLF_OPAQUE;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags &= ~FXF_MOVE;
            rec->step++;
        }
        break;
    case 3:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MoveMagnumFang

A fang of "Magnum Fang" comes in and grows longer; three of every four make target flinch as they
start
================
*/
void Btl_MoveMagnumFang( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        if ( move->left == move->frames - 1 && ( i & 3 ) ) {
            Btl_FlinchTargetBy( ctx, target, unit );
        }
        if ( move->left != 0 ) {
            model->view.scale.vz += 0x2A55;
        }
        Btl_PlaceMove( move );
    }
}

/*
================
Btl_StepPhazerZapp

The steps of "Phazer Zapp" (MODELS_PHAZER_ZAPP). Step 1 puts the model at target for 12 frames, in
the CLUT row phazerZappCluts gives for the element bit in arg; at step 2 it goes
================
*/
s32 Btl_StepPhazerZapp( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 k = btlEffectArgs[n].arg;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        entry->move.frames = 0xC;
        entry->move.left = i * 3 + 0xC;
        entry->move.pos = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entry->move.pos, Btl_GetUnitOffset( target ) );
        model->clutRow = phazerZappCluts[k];
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->flags |= MDLF_CLUT | MDLF_COLOR | MDLF_TURNED;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MovePhazerZapp

The model of "Phazer Zapp" grows
================
*/
void Btl_MovePhazerZapp( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    if ( rec->step - 1 == 1 ) {
        model->view.scale.vx += 0x155;
        model->view.scale.vy += 0x155;
    }
}

/*
================
Btl_StepPhazerEarth

The steps of "Phazer Zapp" with ELEM_EARTH (MODELS_PHAZER_EARTH). Step 1 puts each model on the
ground at a random point of a circle around target, twice its radius out, to rise by twice its
height over 16 frames, 4 frames after the one before; at step 2 it goes
================
*/
s32 Btl_StepPhazerEarth( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 r = Btl_GetUnitRadius( target ) * 2;
    s32 step;
    s32 live;

    switch ( rec->step ) {
    case 1:
        step = 0x1000 / rec->count;
        entry->move.frames = 0x10;
        entry->move.left = i * 4 + 0x10;
        entry->move.from = Btl_GetUnitMove( target )->pos;
        live = 1;
        entry->move.from.vx += rsin( step * ( rand() % rec->count ) ) * r / 4096;
        entry->move.from.vz += rcos( step * ( rand() % rec->count ) ) * r / 4096;
        entry->move.from.vy = 0;
        entry->move.to = entry->move.from;
        entry->move.to.vy -= Btl_GetUnitHeight( target ) * 2;
        model->clutRow = 0;
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MovePhazerEarth

A model of Btl_FxPhazerEarth shoots up, with sound 6 four frames before the end
================
*/
void Btl_MovePhazerEarth( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        if ( move->left == 4 ) {
            Snd_Play( 6 );
        }
        Btl_TurnAlongMove( entry, model, 0, 0, 0 );
        Btl_PlaceMove( move );
    }
}

/*
================
Btl_StepPhazerWind

The steps of "Phazer Zapp" with ELEM_WIND (MODELS_PHAZER_WIND). Step 1 puts the whirl on the ground
at target for 64 frames, with sound 0x23; at step 2 it goes
================
*/
s32 Btl_StepPhazerWind( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;

    Btl_GetUnitRadius( target );
    switch ( rec->step ) {
    case 1:
        entry->move.frames = 0x40;
        entry->move.left = 0x40;
        entry->move.pos = Btl_GetUnitMove( target )->pos;
        entry->move.pos.vy = 0;
        model->clutRow = 1;
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        live = 1;
        if ( i == rec->count - 1 ) {
            Snd_Play( 0x23 );
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MovePhazerWind

The whirl of Btl_FxPhazerWind turns and grows
================
*/
void Btl_MovePhazerWind( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    if ( rec->step - 1 == 1 ) {
        model->view.scale.vx += 0x80;
        model->view.scale.vy += 0x80;
        model->view.scale.vz += 0x80;
        model->view.rot.vy += 0xAA;
    }
}

/*
================
Btl_StepPhazerThunder

The steps of "Phazer Zapp" with ELEM_THUNDER (MODELS_PHAZER_THUNDER). Step 1 stands the bolts on
the ground at target for 16 frames; at step 2 they go
================
*/
s32 Btl_StepPhazerThunder( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                           btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;

    Btl_GetUnitRadius( target );
    switch ( rec->step ) {
    case 1:
        entry->move.frames = 0x10;
        entry->move.left = 0x10;
        entry->move.pos = Btl_GetUnitMove( target )->pos;
        entry->move.pos.vy = 0;
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->clutRow = 0;
        model->view.rot.vx = 0x800;
        model->view.rot.vy = 0;
        model->view.rot.vz = 0;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MovePhazerThunder

The bolts of Btl_FxPhazerThunder: entry 0 turns to a random yaw each frame and keeps it in arg, the
others turn 0x400 past it; sound 0x25 with 1 or 4 frames left
================
*/
void Btl_MovePhazerThunder( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    s32 *yaw = &btlEffectArgs[rec - btlEffects].arg;

    if ( rec->step - 1 == 1 ) {
        if ( entry->move.left == 1 || entry->move.left == 4 ) {
            Snd_Play( 0x25 );
        }
        if ( i == 0 ) {
            model->view.rot.vy = *yaw = rand() % 0x1000;
        } else {
            model->view.rot.vy = *yaw + 0x400;
        }
    }
}

/*
================
Btl_StepShadowBind

The steps of "Shadow Bind" (MODELS_SHADOW_BIND). Step 1 turns the blade along its 16-frame move. At
step 2, at target, it goes; the last entry plays sound 0x1F, starts two sprays (0x3D; or 0x86 and
0x90 with sound 9 when target has UST_NULLIFY) and makes target flinch
================
*/
s32 Btl_StepShadowBind( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    VECTOR *pos;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        entry->move.frames = 0x10;
        entry->move.left = 0x10;
        Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        entry->move.from = entry->move.to;
        pos = &entry->move.from;
        if ( i == rec->count - 1 ) {
            Snd_Play( 0x1F );
            if ( !Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
                Btl_SpawnSpray( ctx, pos, 0x3D, 6, 0x20, 0x7222, 0 );
                Btl_SpawnSpray( ctx, pos, 0x3D, 4, 0x20, 0x7222, 0 );
            } else {
                Btl_SpawnSpray( ctx, pos, 0x86, 6, 0x20, 0x7222, 0 );
                Btl_SpawnSpray( ctx, pos, 0x90, 4, 0x20, 0x7222, 0 );
                Snd_Play( 9 );
            }
            Btl_FlinchTargetBy( ctx, target, unit );
        }
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

/*
================
Btl_MoveShadowBind

The blade of "Shadow Bind" flies and rolls
================
*/
void Btl_MoveShadowBind( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    if ( rec->step - 1 == 1 ) {
        model->view.rot.vz += 0x100;
        Btl_PlaceMove( &entry->move );
    }
}

INCLUDE_ASM("asm/cdef03/nonmatchings/btl_fx_fastdraw2", Btl_StepCosmicNova);
#ifdef NON_MATCHING
/*
================
Btl_StepCosmicNova

The steps of "Cosmic Nova" (MODELS_COSMIC_NOVA). Step 1 starts the models at unit towards the place
of the command's target, one behind the other, each i * 8 bright and taking i + 16 frames. At step
2 they go; the last makes every unit of every group flinch and starts two sprays (0x50, 0x51) at
that place
NON_MATCHING: first draft, register allocation (159 words, same calls and CFG; built 4 bytes
short). Retail holds ctx $s5, rec $s2, i $s1, entry $s4, the flags pointer $s3, unit $s6 and
live $s7 (set to 1 right after Btl_GetTargetPos, so it lives across the calls); this build sinks
live = 1 and colours the rest differently. Tried: the orders of the initialisers
Lane 67: a target local for the hit unit (lane 57), case 2's locals in its own block, live = 1
first in case 1: all byte-identical to this draft
Lane 104: unit before flags gives EU's prologue (EU 78 -> 45 words, US unchanged). The wall is
sched1: combine leaves live = 1 right after Btl_GetTargetPos, and sched1 sinks it past the
Btl_TurnAlongMove call to the bne (live crosses calls, so nothing ties it); retail keeps it there.
Every placement of live = 1 gives the same bytes. Only a loop note after it holds it (permuter:
every state under 935 is a do { } while ( 0 ); one right after live = 1 gives US 30, EU worse).
Best pointer: a one-pass loop around "move->to = move->from; move->to.vz += ..." (with
or without the from.vz store) gives every register in US and EU (6 / 7 words left: live = 1
rises above Btl_GetTargetPos, the 0x2000 store sits before the arguments). A static inline helper or
a plain block there changes nothing; a do-while macro is the only C that gives that loop note,
and nothing else in the overlays shows such a macro: open, not a fakematch to take
Lane 142: the first scheduling pass moves live = 1 down to the end of its block; blocks end only at
labels and jumps, so its place in the source does not matter
Lane 144, from sched.c: an insn nothing in its block uses is tied to the block's last jump, and
that is why live = 1 sinks; a LOOP_BEG or LOOP_END note makes the next insn wait for all before it
and holds all after it. Retail needs three things at once: live = 1 held below Btl_GetTargetPos
without counting as inside a loop (in the one-pass loop it does follow the call, but its
references weigh more and it trades $s7 for flags' $s3); the argument moves of Btl_TurnAlongMove
kept out of the load delay of to.vz (a nop in retail), so a second hold before them; and the
0x2000 store below those moves, where neither its priority nor its place in the source puts it
(as the fifth argument's left operand it is 11 words off). An if with two equal arms does not
merge away (13 words more). No source form found that gives the three
================
*/
s32 Btl_StepCosmicNova( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 *flags = &btlEffectArgs[n].flags;
    btlGroup_t *group;
    VECTOR *pos;
    s32 live;
    s32 j;
    s32 k;

    switch ( rec->step ) {
    case 1:
        move->left = move->frames = i + 16;
        move->from = Btl_GetUnitMove( unit )->pos;
        Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &move->to );
        live = 1;
        move->from.vz = i * 0x1400;
        move->to = move->from;
        move->to.vz += i * 0x1400;
        model->view.scale.vx = 0x2000;
        Btl_TurnAlongMove( entry, model, ( i << 6 ) + 0x800, 0, 0 );
        model->clutRow = 7;
        model->color[0] = model->color[1] = model->color[2] = i * 8;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        if ( i == rec->count - 1 ) {
            for ( k = 0; k < ctx->groups.count; k++ ) {
                group = &ctx->groups.group[ctx->groups.ids[k]];
                for ( j = 0; j < group->count; j++ ) {
                    Btl_FlinchTargetBy( ctx, &group->unit[group->ids[j]], unit );
                }
            }
            pos = &move->to;
            Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, pos );
            Btl_SpawnSpray( ctx, pos, 0x50, 0x10, 0x20, 0x7525, 0 );
            Btl_SpawnSpray( ctx, pos, 0x51, 0x10, 0x20, 0x7525, 0 );
        }
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}
#endif

/*
================
Btl_MoveStretchIn

The model stretches in height and brightens from black over its last 16 frames ("Wild Bunch" in
cdef01, "Cosmic Nova" in cdef03; named for what it does)
================
*/
void Btl_MoveStretchIn( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    u8 c;
    s32 scale;

    if ( rec->step - 1 == 1 ) {
        if ( 0x80 - move->left * 8 >= 0 ) {
            c = 0x80 - move->left * 8;
        } else {
            c = 0;
        }
        model->color[0] = model->color[1] = model->color[2] = c;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        scale = ( 0x10 - move->left ) << 10;
        if ( scale < 0 ) {
            scale = 0;
        }
        model->view.scale.vy = scale;
        Btl_PlaceMove( move );
    }
}

/* ===== The models' handler ===== */

/*
================
Btl_EffectModels

The handler of FXKIND_MODELS (named for what it does): models along a move, with the step functions
of the mode in arg2 of the record's btlEffectArgs (MODELS_*). A mode's Btl_Step* runs in step 1 and
each time an entry's frames run out: it sets up the next leg, moves the record's step on with the
last entry and returns 1 while the entry lives. With FXF_MOVE its Btl_Move* places the model on
all other frames, else Btl_PlaceMove. MODELS_PLAIN has neither: one move, and the model goes.
MODELSF_SLOW_TRAIL is FXF_TRAIL on every third frame. Counts the frames in modelsFrames, which
nothing reads. FXF_SHOWN shows the models once their move starts; FXF_TRAIL starts the plain effect
`arg` at the entry's place every frame, FXF_PUFF one `arg` three frames before the end;
FXF_LINE_RING runs Btl_StepLineRing. With FXF_LIGHT the field darkens and the light
(lightBackColor) follows the first entry: grey with FXF_GREY, else each of r, g and b goes up by 8
to 0x80 with FXF_RED, FXF_GREEN, FXF_BLUE, or down to 0. When no entry is left the record ends,
takes one from btlEffectsLeft, and with FXF_LIGHT the light and the field go back
================
*/
void Btl_EffectModels( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 flags;
    s32 mode;
    s32 i;
    s32 live;

    modelsFrames++;
    flags = btlEffectArgs[rec - btlEffects].flags;
    mode = btlEffectArgs[rec - btlEffects].arg2;
    if ( rec->step == 1 ) {
        if ( rec->timer ) {
            rec->timer--;
            return;
        }
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) || !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            Btl_SetModel( entry->objId, entry->gfxId );
            move = &entry->move;
            switch ( mode ) {
            case MODELS_PLAIN:
                Btl_TurnAlongMove( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                break;
            case MODELS_SOUL_BREAKER:
                live += Btl_StepSoulBreaker( ctx, rec, i, entry, model );
                break;
            case MODELS_GUILTY_BLADE:
                live += Btl_StepGuiltyBlade( ctx, rec, i, entry, model );
                break;
            case MODELS_MAGNUM_FANG:
                live += Btl_StepMagnumFang( ctx, rec, i, entry, model );
                break;
            case MODELS_SHADOW_BIND:
                live += Btl_StepShadowBind( ctx, rec, i, entry, model );
                break;
            case MODELS_PHAZER_ZAPP:
                live += Btl_StepPhazerZapp( ctx, rec, i, entry, model );
                break;
            case MODELS_COSMIC_NOVA:
                live += Btl_StepCosmicNova( ctx, rec, i, entry, model );
                break;
            case MODELS_TRUMP_CARD:
                live += Btl_StepTrumpCard( ctx, rec, i, entry, model );
                break;
            case MODELS_PHAZER_EARTH:
                live += Btl_StepPhazerEarth( ctx, rec, i, entry, model );
                break;
            case MODELS_PHAZER_WIND:
                live += Btl_StepPhazerWind( ctx, rec, i, entry, model );
                break;
            case MODELS_PHAZER_THUNDER:
                live += Btl_StepPhazerThunder( ctx, rec, i, entry, model );
                break;
            }
            if ( ( flags & FXF_LIGHT ) && i == 0 ) {
                if ( !( flags & FXF_GREY ) ) {
                    if ( flags & FXF_RED ) {
                        if ( lightBackColor.r < 0x80 ) {
                            lightBackColor.r += 8;
                        }
                    } else {
                        if ( lightBackColor.r ) {
                            lightBackColor.r -= 8;
                        }
                    }
                    if ( flags & FXF_GREEN ) {
                        if ( lightBackColor.g < 0x80 ) {
                            lightBackColor.g += 8;
                        }
                    } else {
                        if ( lightBackColor.g ) {
                            lightBackColor.g -= 8;
                        }
                    }
                    if ( flags & FXF_BLUE ) {
                        if ( lightBackColor.b < 0x80 ) {
                            lightBackColor.b += 8;
                        }
                    } else {
                        if ( lightBackColor.b ) {
                            lightBackColor.b -= 8;
                        }
                    }
                    Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                    Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
                } else {
                    lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
                    Btl_SetFieldColor( ctx, 0, 0, 0, 0x10, 0 );
                    Btl_SetLightColor( ctx, 0x800, 0x800, 0x800, 0, 0, LIGHTF_COLOR );
                }
                Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0,
                                   0, LIGHTF_BACK );
                Btl_StopLight( ctx );
                Btl_PlaceLight( ctx, move->pos );
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        } else if ( flags & FXF_LINE_RING ) {
            Btl_StepLineRing( 0 );
        }
    } else {
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) || !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            move = &entry->move;
            if ( move->left ) {
                move->left--;
            }
            if ( move->left >= move->frames ) {
                live++;
                continue;
            }
            if ( flags & FXF_SHOWN ) {
                model->flags |= MDLF_SHOWN;
            }
            if ( flags & FXF_MOVE ) {
                switch ( mode ) {
                case MODELS_PLAIN:
                    break;
                case MODELS_SOUL_BREAKER:
                    Btl_MoveSoulBreaker( rec, i, entry, model );
                    break;
                case MODELS_GUILTY_BLADE:
                    Btl_MoveGuiltyBlade( rec, i, entry, model );
                    break;
                case MODELS_MAGNUM_FANG:
                    Btl_MoveMagnumFang( ctx, rec, i, entry, model );
                    break;
                case MODELS_SHADOW_BIND:
                    Btl_MoveShadowBind( rec, i, entry, model );
                    break;
                case MODELS_PHAZER_ZAPP:
                    Btl_MovePhazerZapp( rec, i, entry, model );
                    break;
                case MODELS_COSMIC_NOVA:
                    Btl_MoveStretchIn( rec, i, entry, model );
                    break;
                case MODELS_TRUMP_CARD:
                    Btl_MoveTrumpCard( rec, i, entry, model );
                    break;
                case MODELS_PHAZER_EARTH:
                    Btl_MovePhazerEarth( rec, i, entry, model );
                    break;
                case MODELS_PHAZER_WIND:
                    Btl_MovePhazerWind( rec, i, entry, model );
                    break;
                case MODELS_PHAZER_THUNDER:
                    Btl_MovePhazerThunder( rec, i, entry, model );
                    break;
                }
            } else {
                Btl_PlaceMove( move );
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( flags & ( FXF_TRAIL | MODELSF_SLOW_TRAIL ) ) {
                if ( ( flags & FXF_TRAIL ) || !( move->left % 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos,
                                          0x7D00 );
                }
            }
            if ( ( flags & FXF_PUFF ) && move->left == 3 ) {
                Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos,
                                      0x7D00 );
            }
            if ( move->left > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case MODELS_PLAIN:
                    entry->flags &= ~0x1;
                    model->used = 0;
                    break;
                case MODELS_SOUL_BREAKER:
                    live += Btl_StepSoulBreaker( ctx, rec, i, entry, model );
                    break;
                case MODELS_GUILTY_BLADE:
                    live += Btl_StepGuiltyBlade( ctx, rec, i, entry, model );
                    break;
                case MODELS_MAGNUM_FANG:
                    live += Btl_StepMagnumFang( ctx, rec, i, entry, model );
                    break;
                case MODELS_SHADOW_BIND:
                    live += Btl_StepShadowBind( ctx, rec, i, entry, model );
                    break;
                case MODELS_PHAZER_ZAPP:
                    live += Btl_StepPhazerZapp( ctx, rec, i, entry, model );
                    break;
                case MODELS_COSMIC_NOVA:
                    live += Btl_StepCosmicNova( ctx, rec, i, entry, model );
                    break;
                case MODELS_TRUMP_CARD:
                    live += Btl_StepTrumpCard( ctx, rec, i, entry, model );
                    break;
                case MODELS_PHAZER_EARTH:
                    live += Btl_StepPhazerEarth( ctx, rec, i, entry, model );
                    break;
                case MODELS_PHAZER_WIND:
                    live += Btl_StepPhazerWind( ctx, rec, i, entry, model );
                    break;
                case MODELS_PHAZER_THUNDER:
                    live += Btl_StepPhazerThunder( ctx, rec, i, entry, model );
                    break;
                }
            }
            if ( ( flags & FXF_LIGHT ) && i == 0 ) {
                if ( !( flags & FXF_GREY ) ) {
                    if ( flags & FXF_RED ) {
                        if ( lightBackColor.r < 0x80 ) {
                            lightBackColor.r += 8;
                        }
                    } else {
                        if ( lightBackColor.r ) {
                            lightBackColor.r -= 8;
                        }
                    }
                    if ( flags & FXF_GREEN ) {
                        if ( lightBackColor.g < 0x80 ) {
                            lightBackColor.g += 8;
                        }
                    } else {
                        if ( lightBackColor.g ) {
                            lightBackColor.g -= 8;
                        }
                    }
                    if ( flags & FXF_BLUE ) {
                        if ( lightBackColor.b < 0x80 ) {
                            lightBackColor.b += 8;
                        }
                    } else {
                        if ( lightBackColor.b ) {
                            lightBackColor.b -= 8;
                        }
                    }
                }
                Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0,
                                   0, LIGHTF_BACK );
                Btl_PlaceLight( ctx, move->pos );
            }
        }
        if ( !live ) {
            if ( flags & FXF_LINE_RING ) {
                Btl_StepLineRing( 2 );
            }
            if ( flags & FXF_LIGHT ) {
                Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                Btl_ReturnLight( ctx, 0x20 );
                Btl_ReturnFieldColor( ctx, 0x20 );
            }
            rec->step = 0;
            btlEffectsLeft--;
        } else if ( flags & FXF_LINE_RING ) {
            Btl_StepLineRing( 1 );
        }
    }
}


/* ===== The effects of their own kind: "Phazer Zapp" with water, "Void" ===== */

/*
================
Btl_EffectPhazerWater

The handler of FXKIND_PHAZER_WATER (Btl_FxPhazerWater). Step 1: with 16 frames left each entry
shows its model as large as target (arg / 60) and target's animation is dropped (Btl_PlayAnim, -1);
when the frames run out the record moves on with 4 more. Step 2: each model shrinks by a quarter a
frame, then goes; when none is left Btl_FxFreezeHit runs on target, the record ends and takes one
from btlEffectsLeft (as cdgd11's Btl_EffectFreezeModel)
================
*/
void Btl_EffectPhazerWater( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    s32 i;
    s32 live;
    // RULE-EXCEPTION: R30, scale also holds the shrink step in step 2; a second local for it
    // moves the registers of step 1 (tested)
    s32 scale;
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 16 ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    scale = ( btlEffectArgs[rec - btlEffects].arg << 12 ) / 60;
                    entry->move.ease = scale / 4;
                    model->view.scale.vx = scale;
                    model->view.scale.vy = scale;
                    model->view.scale.vz = scale;
                    Btl_PlayAnim( ctx, Btl_GetUnitObjId( target ), -1, 1 );
                }
                Btl_PlaceView( &entry->move, &model->view );
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                } else {
                    rec->step++;
                    entry->move.left = 4;
                }
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_PlaceView( &entry->move, &model->view );
                scale = entry->move.ease;
                model->view.scale.vx -= scale;
                model->view.scale.vy -= scale;
                model->view.scale.vz -= scale;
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
            Btl_FxFreezeHit( ctx, unit, target );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
Btl_EffectVoid

The handler of FXKIND_VOID ("Void"). Step 1: the models show on a circle of radius 0 around their
place, facing out, with no width or height. Steps 2 and 3: they go round while the circle grows,
taller with the radius; their width grows to 0x2000 (step 2), then shrinks until each model goes
(step 3). Step 2 ends by making every unit of the target groups flinch, with two sprays (0x50,
0x51) at the place of the command's target; step 3 ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectVoid( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    // R36: declared, unused; cdef07 Btl_EffectAura uses it at sp+0x60
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlUnit_t *unit = btlEffectArgs[rec - btlEffects].unit;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    btlGroup_t *group;
    s32 i;
    s32 j;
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
                move->to.vx = 0;
                move->to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ), &model->view );
                model->view.rot.vy = -move->to.vy + 0x400;
                model->view.scale.vx = model->view.scale.vy = 0;
                model->clutRow = 8;
                model->color[0] = model->color[1] = model->color[2] = 0x80;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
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
                move->to.vy += 0xAA;
                move->to.vz += 4;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ), &model->view );
                model->view.rot.vy = -move->to.vy + 0x400;
                model->view.scale.vy = move->to.vz << 7;
                model->view.scale.vx += move->left;
                if ( rec->step == 2 ) {
                    if ( model->view.scale.vx >= 0x2000 ) {
                        move->left = -move->left;
                    } else {
                        live++;
                    }
                } else if ( model->view.scale.vx <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    group = &ctx->groups.group[ctx->groups.ids[i]];
                    for ( j = 0; j < group->count; j++ ) {
                        Btl_FlinchTargetBy( ctx, &group->unit[group->ids[j]], unit );
                    }
                }
                Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot,
                                  &move->from );
                Btl_SpawnSpray( ctx, &move->from, 0x50, 0x10, 0x20, 0x7717, 0 );
                Btl_SpawnSpray( ctx, &move->from, 0x51, 0x10, 0x20, 0x7717, 0 );
                rec->step = 3;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}
