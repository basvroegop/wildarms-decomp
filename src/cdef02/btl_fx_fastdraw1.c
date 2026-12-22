// btl_fx_fastdraw1.c -- the effects of the Fast Draws Psycho Crack, Sonic Buster, Meteor Dive,
// Trickster, Heal Blade, Divide Shot, Blast Charge and Slash Rave (fastDrawNames 0-7) (BIN\CDEF.BIN
// entry 2, loaded at 0x8017C000). All names are invented (R7): the skills' own names come from
// main's tables, the other names say what the code does. Map and evidence: reports/overlays.md,
// section 4.
// Text at offset 0xAC of the overlay, formerly AC.c; the file name is invented (R7).

#include "common.h"
#include "cdef02/btl_fx_fastdraw1.h"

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
    D_80180B2C.vx = arg3;
    D_80180B2C.vy = arg4;
    D_80180B2C.vz = arg5;
}

/*
================
Btl_SetSpawnTurn

Sets spawnTurn, the turn SPAWNF_TURN gives the models. The last three arguments go to a second
vector that nothing reads. No caller
================
*/
void Btl_SetSpawnTurn( s32 x, s32 y, s32 z, s32 arg3, s32 arg4, s32 arg5 )
{
    spawnTurn.vx = x;
    spawnTurn.vy = y;
    spawnTurn.vz = z;
    D_80180B3C.vx = arg3;
    D_80180B3C.vy = arg4;
    D_80180B3C.vz = arg5;
}

/*
================
func_8017C700

Sets six words that nothing reads. No caller; its role is open, so it keeps its placeholder
================
*/
void func_8017C700( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B44 = arg0 << 8;
    D_80180B48 = arg1 << 8;
    D_80180B4C = arg2 << 8;
    D_80180B50 = arg3;
    D_80180B54 = arg4;
    D_80180B58 = arg5;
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
Btl_PlaceMove

Sets a move's pos between its from and its to, by the frames left: what Btl_StepMove (btl_main)
does, without counting the frame
================
*/
void Btl_PlaceMove( btlMove_t *move )
{
    move->pos.vx = move->to.vx + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz + ( move->from.vz - move->to.vz ) * move->left / move->frames;
}

/* ===== The shared effects (FXKIND_SCATTER, _GLOW, _SPRAY) ===== */

/*
================
Btl_SpawnScatter

Starts FXKIND_SCATTER at unit: records of models 0x50 in the CLUT row clutRow; flags takes
FXF_SCATTER_*
================
*/
void Btl_SpawnScatter( btlCtx_t *ctx, btlUnit_t *unit, s32 clutRow, s32 flags )
{
    spawn.flags = flags | FXF_SHOWN;
    spawn.kind = FXKIND_SCATTER;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x50;
    spawn.arg = clutRow;
    spawn.count = 0x10;
    spawn.records = 0x10;
    spawn.left = 0;
    spawn.frames = 0;
    spawn.arg2 = 0;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, unit );
}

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
again
================
*/
void Btl_SpawnSpray( btlCtx_t *ctx, VECTOR *pos, s32 gfxId, s32 count, s32 frames, s32 spread,
                     s32 flags )
{
    spawn.kind = FXKIND_SPRAY;
    spawn.entryFlags = 4;
    spawn.gfxId = gfxId;
    spawn.count = count;
    spawn.records = 1;
    spawn.arg = 0;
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
Btl_FxPsychoCrack

"Psycho Crack", on target: sound 0x1F, a white flash, the model 0x61 on target
(FXKIND_PSYCHO_CRACK), the field darkened and a grey light at target's place
================
*/
void Btl_FxPsychoCrack( btlCtx_t *ctx, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    Snd_Play( 0x1F );
    entry.flags = 2;
    entry.gfxId = 0x61;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, FXKIND_PSYCHO_CRACK, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
    Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
    Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
    Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                       LIGHTF_BACK );
    Btl_StopLight( ctx );
    Btl_PlaceLight( ctx, entry.move.from );
}

/*
================
Btl_FxFastDrawHit

The hit of "Psycho Crack" and "Divide Shot": sound 0x1D, a burst on target, and the light and the
field go back
================
*/
void Btl_FxFastDrawHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 0x10, 0x66, 0x66 );
    Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
    Btl_ReturnLight( ctx, 0x20 );
    Btl_ReturnFieldColor( ctx, 0x20 );
}

/*
================
Btl_FxSonicBuster

"Sonic Buster": three waves (0x62) from unit to the place of the command's target, 8 frames each
(Btl_StepSonicBuster)
================
*/
s32 Btl_FxSonicBuster( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR from;
    VECTOR to;

    from = Btl_GetUnitMove( unit )->pos;
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &to );
    Btl_SetSpawnScale( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_POINTS | FXF_SHOWN | FXF_LIGHT | FXF_GREY;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x62;
    spawn.count = 3;
    spawn.records = 1;
    spawn.left = 8;
    spawn.frames = 8;
    spawn.arg = 0;
    spawn.arg2 = MODELS_SONIC_BUSTER;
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
Btl_FxMeteorDiveStart

"Meteor Dive", the jump: unit lit red, a glow and a scatter on it
================
*/
s32 Btl_FxMeteorDiveStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetObjColorMatrix( 0x1000, 0, 0 );
    Btl_SpawnGlow( ctx, unit, 0, 0, FXF_LIGHT | FXF_OBJ_LIGHT | FXF_RED | GLOWF_KEEP_LIGHT );
    Btl_SpawnScatter( ctx, unit, 5, FXF_SCATTER_REVERSE );
    return 0;
}

/*
================
Btl_FxMeteorDiveHit

"Meteor Dive", the hit: sound 9; target lit red, a burst and a scatter on it, and a flinch
================
*/
s32 Btl_FxMeteorDiveHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_SetObjColorMatrix( 0x1000, 0, 0 );
    Btl_SpawnGlow( ctx, target, 0, 0, FXF_OBJ_LIGHT );
    Btl_StartBurst( ctx, target, 0x10, 1, 5, 0x50, 0x51 );
    Btl_SpawnScatter( ctx, target, 5, 0 );
    Btl_FlinchTargetBy( ctx, target, unit );
    return 0;
}

/*
================
Btl_FxTrickster

"Trickster": five models (0x63) after each other from unit around target and back
(Btl_StepTrickster), a flinch, sound 0x1F
================
*/
void Btl_FxTrickster( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_TURN | FXF_SHOWN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x63;
    spawn.count = 5;
    spawn.records = 1;
    spawn.left = 0x20;
    spawn.frames = 0x20;
    spawn.arg = 0x14;
    spawn.arg2 = MODELS_TRICKSTER;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    Btl_FlinchTargetBy( ctx, target, unit );
    Snd_Play( 0x1F );
}

/*
================
Btl_FxHealBlade

"Heal Blade": the blade (0x5A) that rises over unit and comes down (Btl_StepHealBlade)
================
*/
s32 Btl_FxHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    spawn.flags = FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x5A;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x20;
    spawn.frames = 0x20;
    spawn.arg = 0;
    spawn.arg2 = MODELS_HEAL_BLADE;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.from = NULL;
    spawn.to = NULL;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
Btl_FxHealBladeRing

"Heal Blade", as the blade comes down (Btl_StepHealBlade): a ring of eight models (0x4F) on the
ground around target (FXKIND_HEAL_BLADE_RING) and a scatter that rises
================
*/
s32 Btl_FxHealBladeRing( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 4;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_HEAL_BLADE_RING, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 2;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    Btl_SpawnScatter( ctx, target, 7, FXF_SCATTER_RISE | FXF_SCATTER_SPREAD );
    return 0;
}

/*
================
Btl_FxDivideShot

"Divide Shot": target lit red, a glow, and a ring of eight models (0x4F) on the ground around it
(FXKIND_DIVIDE_SHOT)
================
*/
s32 Btl_FxDivideShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    Btl_SetObjColorMatrix( 0x1000, 0, 0 );
    Btl_SpawnGlow( ctx, target, 0, 0, FXF_LIGHT | FXF_OBJ_LIGHT | FXF_RED );
    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x100;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_DIVIDE_SHOT, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 3;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017D54C

Empty; nothing calls it
================
*/
void func_8017D54C( void )
{
}

/*
================
Btl_FxBlastCharge

"Blast Charge": two shock waves (0x45) on target (Btl_StepBlastCharge)
================
*/
s32 Btl_FxBlastCharge( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    spawn.flags = SPAWNF_TURN | FXF_SHOWN | FXF_LIGHT | FXF_RED | FXF_GREEN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x45;
    spawn.count = 2;
    spawn.arg = 0;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg2 = MODELS_BLAST_CHARGE;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
    return 0;
}

/*
================
Btl_FxSlashRave

"Slash Rave", each hit: a burst and a model burst on target
================
*/
s32 Btl_FxSlashRave( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    Btl_StartModelBurst( ctx, target, 0, 2, 0xA );
    return 0;
}

/* ===== The shared effects' handlers ===== */

/*
================
Btl_ScatterMove

Scatters the entry's move around pos: on each axis the start is a random offset of up to 31 units
times mode, and the end is 6 or 1 (by mode) times that offset further on
================
*/
void Btl_ScatterMove( btlEffectEntry_t *entry, VECTOR pos, s32 mode )
{
    s32 kx;
    s32 ky;
    s32 kz;
    s32 r;
    s32 m;
    s32 d;

    switch ( mode ) {
    case 0:
        kx = ky = kz = 6;
        break;
    case 1:
        kx = 1;
        ky = 4;
        kz = 1;
        break;
    }

    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vx = entry->move.pos.vx = pos.vx + d * mode;
    entry->move.to.vx = entry->move.pos.vx + d * kx;

    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vy = entry->move.pos.vy = pos.vy + d * mode;
    entry->move.to.vy = entry->move.pos.vy + d * ky;

    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vz = entry->move.pos.vz = pos.vz + d * mode;
    entry->move.to.vz = entry->move.pos.vz + d * kz;
}

/*
================
Btl_EffectScatter

The handler of FXKIND_SCATTER (named for what it does): models that fly apart, or together. Step 1,
after the record's delay: each entry shows its model at scale 0x600 in the CLUT row arg and
scatters its move around its place (Btl_ScatterMove, mode FXF_SCATTER_SPREAD). FXF_SCATTER_RISE
keeps only the height of the move, upwards, or with FXF_SCATTER_REVERSE downwards;
FXF_SCATTER_REVERSE alone lets the models fly together. The moves and the record's timer take 20
frames. Step 2: each entry steps and places its move and turns its model; once the timer is out the
models go. The record ends when no model is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectScatter( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR pos;
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        if ( rec->timer != 0 ) {
            rec->timer--;
            break;
        }
        rec->step++;
        entry = rec->entries;
        // R36: copied and never read, as retail (a dead store to the stack)
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                model->flags |= MDLF_CLUT;
                model->flags |= MDLF_TURNED;
                model->clutRow = btlEffectArgs[rec - btlEffects].arg;
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x600;
                Btl_ScatterMove( entry, entry->move.pos,
                                 ( btlEffectArgs[rec - btlEffects].flags
                                   & FXF_SCATTER_SPREAD ) != 0 );
                if ( btlEffectArgs[rec - btlEffects].flags & FXF_SCATTER_RISE ) {
                    entry->move.pos = entry->move.from;
                    entry->move.from = entry->move.to;
                    if ( btlEffectArgs[rec - btlEffects].flags & FXF_SCATTER_REVERSE ) {
                        entry->move.from.vy = MIN( entry->move.pos.vy, entry->move.to.vy );
                        entry->move.to.vy = MAX( entry->move.pos.vy, entry->move.to.vy );
                    } else {
                        entry->move.from.vy = MAX( entry->move.pos.vy, entry->move.to.vy );
                        entry->move.to.vy = MIN( entry->move.pos.vy, entry->move.to.vy );
                    }
                } else if ( btlEffectArgs[rec - btlEffects].flags & FXF_SCATTER_REVERSE ) {
                    entry->move.pos = entry->move.from;
                    entry->move.from = entry->move.to;
                    entry->move.to = entry->move.pos;
                }
                entry->move.frames = 20;
                entry->move.left = 20;
                Btl_PlaceView( &entry->move, &model->view );
                rec->timer = 20;
            }
        }
        break;
    case 2:
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_PlaceView( move, &model->view );
                model->view.rot.vz += 0x100;
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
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

/*
================
Btl_EffectGlow

The handler of FXKIND_GLOW (named for what it does): a still model with a light at its place. Step
1, after the record's delay: FXF_OBJ_LIGHT lights the unit's object (Btl_SetObjLight:
objColorMatrix, objBackColor); each entry shows its model, and with FXF_LIGHT the field darkens and
the light (lightBackColor) goes to the first entry's place: grey with FXF_GREY, else each of r, g
and b goes up by 8 to 0x80 with FXF_RED, FXF_GREEN, FXF_BLUE, or down to 0. Step 2: each entry
places its model and the light goes on the same way. When this is the last effect left
(btlEffectsLeft) the models go, the record ends and the light and the field go back (not with
GLOWF_KEEP_LIGHT)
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
                    } else {
                        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
                    }
                    Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                    Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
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
                    Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b,
                                       0, 0, LIGHTF_BACK );
                    Btl_PlaceLight( ctx, move->pos );
                }
            }
        }
        if ( btlEffectsLeft == 1 ) {
            btlEffectsLeft--;
            rec->step = 0;
            if ( !( flags & GLOWF_KEEP_LIGHT ) ) {
                if ( ( flags & FXF_LIGHT ) && move != NULL ) {
                    Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                    Btl_ReturnLight( ctx, 0x20 );
                    Btl_ReturnFieldColor( ctx, 0x20 );
                }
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
sprite and moves it until the frames or the animation run out. Every twelfth frame
(spraySoundFrames) sound 0x1B plays while one of the animations 0x50, 0x51, 0x5E or 0x66 shows. The
record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectSpray( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 loud;

    loud = 0;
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
                    Btl_PlaceMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->flags ) {
                        if ( obj->anim.entry == 0x50 || obj->anim.entry == 0x51
                          || obj->anim.entry == 0x66 || obj->anim.entry == 0x5E ) {
                            loud++;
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
            if ( loud && spraySoundFrames % 12 == 0 ) {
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
Btl_StepSonicBuster

The steps of "Sonic Buster" (MODELS_SONIC_BUSTER). Step 1: an 8-frame move each, 8 frames after the
one before and 0x3200 higher, scaled by 0x200; at step 2 it goes
================
*/
s32 Btl_StepSonicBuster( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 live;

    switch ( rec->step ) {
    case 1:
        move->frames = 8;
        move->left = i * 8 + 8;
        move->from.vy += -i * 0x3200;
        move->to.vy += -i * 0x3200;
        Btl_ScaleMove( move, 0x200 );
        live = 1;
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    Btl_TurnAlongMove( entry, model, 0, 0x800, 0 );
    return live;
}

/*
================
Btl_StepTrickster

The steps of "Trickster" (MODELS_TRICKSTER), legs of 16 frames. Step 1: from unit to target's top,
the entries a frame apart; step 2: across target by its radius, and after the last entry one spray
(0x14); step 3: back beside unit; step 4: to unit; at step 5 it goes
================
*/
s32 Btl_StepTrickster( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                       btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = rec - btlEffects;
    s32 *flags = &btlEffectArgs[n].flags;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        move->frames = 16;
        move->left = i + 16;
        move->from = Btl_GetUnitMove( unit )->pos;
        move->to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &move->from, Btl_GetUnitAim( unit ) );
        Btl_AddPos( &move->to, Btl_GetUnitOffset( target ) );
        move->to.vy -= Btl_GetUnitHeight( target );
        if ( i == 0 ) {
            model->flags |= MDLF_OPAQUE;
        }
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 1;
        move->frames = 16;
        move->left = 16;
        move->from = move->to;
        move->to = Btl_GetUnitMove( target )->pos;
        move->to.vx += Btl_GetUnitRadius( target );
        move->to.vz -= Btl_GetUnitRadius( target );
        if ( i == rec->count - 1 ) {
            Btl_SetSpawnScale( 0x800, 0x800, 0, 0, 0, 0 );
            Btl_SpawnSpray( ctx, &move->from, 0x14, 1, 0xC, 0x90, SPAWNF_SCALE );
            rec->step++;
        }
        break;
    case 3:
        live = 1;
        move->frames = 16;
        move->left = 16;
        move->from = move->to;
        move->to = Btl_GetUnitMove( unit )->pos;
        move->to.vz += Btl_GetUnitRadius( unit ) * 2;
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    case 4:
        live = 1;
        move->frames = 16;
        move->left = 16;
        move->from = move->to;
        move->to = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &move->to, Btl_GetUnitAim( unit ) );
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    case 5:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    Btl_TurnAlongMove( entry, model, 0, 0, 0x800 );
    return live;
}

/*
================
Btl_MoveTrickster

"Trickster" on its way: a sine of the frames left lifts the model by target's height on the first
two legs, by unit's at twice the rate on the third and by unit's on the last. Each entry is 32
darker than the one before
================
*/
void Btl_MoveTrickster( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 rise = Btl_GetUnitHeight( btlEffectArgs[n].unit );
    s32 fall = Btl_GetUnitHeight( target );

    switch ( rec->step - 1 ) {
    case 1:
    case 2:
        Btl_PlaceMove( move );
        move->pos.vy -= rsin( move->left << 7 ) * fall / 4096;
        break;
    case 3:
        Btl_PlaceMove( move );
        move->pos.vy -= rsin( ( move->left << 8 ) % 0x800 ) * rise / 4096;
        break;
    case 4:
        Btl_PlaceMove( move );
        move->pos.vy -= rsin( move->left << 7 ) * rise / 4096;
        break;
    }
    model->color[0] = model->color[1] = model->color[2] = -0x10 - i * 32;
    model->flags |= MDLF_COLOR;
}

/*
================
Btl_StepBlastCharge

The steps of "Blast Charge" (MODELS_BLAST_CHARGE). Step 1 puts the shock wave on the ground at
target for 16 frames, 8 frames after the one before. At step 2 it goes, with two sprays (0x66,
0x5E) at target, and after the last one target is lit red with a glow
================
*/
s32 Btl_StepBlastCharge( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                         btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        entry->move.frames = 0x10;
        entry->move.left = i * 8 + 0x10;
        entry->move.from = Btl_GetUnitMove( target )->pos;
        entry->move.from.vy = 0;
        entry->move.to = entry->move.from;
        entry->move.pos = entry->move.from;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        Btl_AddPos( &entry->move.from, Btl_GetUnitOffset( target ) );
        Btl_SpawnSpray( ctx, &entry->move.from, 0x66, 0x10, 0x20, 0x7717, 0 );
        Btl_SpawnSpray( ctx, &entry->move.from, 0x5E, 0x10, 0x20, 0x7717, 0 );
        if ( i == rec->count - 1 ) {
            Btl_SetObjColorMatrix( 0x1000, 0, 0 );
            Btl_SpawnGlow( ctx, target, 0, 0, FXF_LIGHT | FXF_OBJ_LIGHT | FXF_RED );
        }
        break;
    }
    return live;
}

/*
================
Btl_MoveBlastCharge

A shock wave of "Blast Charge" widens and fades. The two Btl_GetUnitHeight calls are kept for
nothing: their results are never used
================
*/
void Btl_MoveBlastCharge( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;

    Btl_GetUnitHeight( unit );
    Btl_GetUnitHeight( target );
    if ( rec->step - 1 == 1 ) {
        model->view.scale.vy = 0x1000;
        model->view.scale.vx += 0x500;
        model->view.scale.vz += 0x500;
    }
    model->color[0] = model->color[1] = model->color[2] = entry->move.left * 15;
    model->flags |= 8;
}

/*
================
Btl_StepPhazerZapp

No caller: cdef03's step of "Phazer Zapp" (Btl_StepPhazerZapp there), with its table of CLUT rows
by element bit as a local and moves 12 frames apart instead of 3
================
*/
s32 Btl_StepPhazerZapp( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                        btlModel_t *model )
{
    s32 kinds[8] = { 0, 6, 5, 4, 7, 2, 3, 1 };
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 k = btlEffectArgs[n].arg;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        entry->move.frames = 0xC;
        entry->move.left = i * 0xC + 0xC;
        entry->move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entry->move.from, Btl_GetUnitOffset( target ) );
        entry->move.to = entry->move.from;
        model->clutRow = kinds[k];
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
Btl_StepHealBlade

The steps of "Heal Blade" (MODELS_HEAL_BLADE). Step 1: the blade rises 0x64 from unit over 24
frames, out of black; step 2: it comes down over 48 frames, and the last entry starts the plain
effect 0x49 and Btl_FxHealBladeRing; at step 3 it goes. Returns nothing defined at step 2
================
*/
s32 Btl_StepHealBlade( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                       btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;      // BUG: not set at step 2; retail returns whatever $fp holds

    switch ( rec->step ) {
    case 1:
        entry->move.frames = 0x18;
        entry->move.left = 0x18;
        entry->move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entry->move.from, Btl_GetUnitAim( unit ) );
        entry->move.to = entry->move.from;
        entry->move.to.vy -= 0x6400;
        Btl_TurnAlongMove( entry, model, 0x800, 0, 0 );
        model->color[0] = model->color[1] = model->color[2] = 0;
        model->flags |= MDLF_COLOR;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        entry->move.frames = 0x30;
        entry->move.left = 0x30;
        entry->move.from = entry->move.to;
        if ( i == rec->count - 1 ) {
            Btl_StartPlainEffect( ctx, 4, 0x49, entry->move.pos, 0x2D );
            Btl_FxHealBladeRing( ctx, unit, target );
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
Btl_MoveHealBlade

The blade of "Heal Blade": rolls and brightens as it rises, then tumbles in place
================
*/
void Btl_MoveHealBlade( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    switch ( rec->step - 1 ) {
    case 1:
        model->view.rot.vz += 0x100;
        model->color[0] = model->color[1] = model->color[2] = 0x80 - move->left * 5;
        model->flags |= 8;
        Btl_PlaceMove( move );
        break;
    case 2:
        model->view.rot.vx += 0x80;
        model->view.rot.vy = rsin( model->view.rot.vx ) / 8;
        break;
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
all other frames, else Btl_PlaceMove. MODELS_PLAIN has neither: one move, and the model goes. Mode
8 has labels but no steps. Counts the frames in modelsFrames, which nothing reads. FXF_SHOWN shows
the models once their move starts; FXF_TRAIL starts the plain effect `arg` at the entry's place
every frame, FXF_PUFF one `arg` three frames before the end; FXF_LINE_RING runs Btl_StepLineRing.
With FXF_LIGHT the field darkens and the light (lightBackColor) follows the first entry: grey with
FXF_GREY, else each of r, g and b goes up by 8 to 0x80 with FXF_RED, FXF_GREEN, FXF_BLUE, or down
to 0. When no entry is left the record ends, takes one from btlEffectsLeft, and with FXF_LIGHT the
light and the field go back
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
            case MODELS_SONIC_BUSTER:
                live += Btl_StepSonicBuster( ctx, rec, i, entry, model );
                break;
            case MODELS_TRICKSTER:
                live += Btl_StepTrickster( ctx, rec, i, entry, model );
                break;
            case MODELS_HEAL_BLADE:
                live += Btl_StepHealBlade( ctx, rec, i, entry, model );
                break;
            case MODELS_BLAST_CHARGE:
                live += Btl_StepBlastCharge( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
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
                } else {
                    lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
                }
                Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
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
                case MODELS_TRICKSTER:
                    Btl_MoveTrickster( rec, i, entry, model );
                    break;
                case MODELS_HEAL_BLADE:
                    Btl_MoveHealBlade( rec, i, entry, model );
                    break;
                case MODELS_BLAST_CHARGE:
                    Btl_MoveBlastCharge( rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            } else {
                Btl_PlaceMove( move );
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( flags & FXF_TRAIL ) {
                Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos,
                                      0x7D00 );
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
                case MODELS_SONIC_BUSTER:
                    live += Btl_StepSonicBuster( ctx, rec, i, entry, model );
                    break;
                case MODELS_TRICKSTER:
                    live += Btl_StepTrickster( ctx, rec, i, entry, model );
                    break;
                case MODELS_HEAL_BLADE:
                    live += Btl_StepHealBlade( ctx, rec, i, entry, model );
                    break;
                case MODELS_BLAST_CHARGE:
                    live += Btl_StepBlastCharge( ctx, rec, i, entry, model );
                    break;
                case 8:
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


/* ===== The effects of their own kind: "Heal Blade", "Divide Shot", "Psycho Crack" ===== */

/*
================
Btl_EffectHealBladeRing

The handler of FXKIND_HEAL_BLADE_RING ("Heal Blade"). Step 1: the models show on a circle of radius
0x37 around their place, facing out, in the CLUT row of the record's timer, with no height. Steps 2
and 3: they go round and grow in height; their colour goes up by move.left a frame until its red is
0x80 (step 2), then down until each model goes (step 3). Then the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectHealBladeRing( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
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
                entry->move.to.vx = 0;
                entry->move.to.vz = 0x37;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                 entry->move.to.vz ), &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = 0;
                model->view.scale.vx = 0x2000;
                model->clutRow = rec->timer;
                model->color[0] = model->color[1] = model->color[2] = entry->move.left;
                model->flags |= MDLF_SHOWN | MDLF_CLUT;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                entry->move.to.vy -= 0x80;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                 entry->move.to.vz ), &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy += 0x80;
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

/*
================
Btl_EffectDivideShot

The handler of FXKIND_DIVIDE_SHOT ("Divide Shot"). Step 1: the models show on a circle of radius 0
around target, facing out, flat, in the CLUT row of the record's timer; target's animation is held
(Btl_SetAnimDone). Steps 2 and 3: they go round while the circle grows, taller with the radius;
their width grows to 0x2000 (step 2), then shrinks until each model goes (step 3). Then target's
animation goes on, the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectDivideShot( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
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
                entry->move.to.vx = 0;
                entry->move.to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                 entry->move.to.vz ), &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = 0;
                model->view.scale.vx = 0;
                model->clutRow = rec->timer;
                model->flags |= MDLF_SHOWN | MDLF_CLUT;
            }
        }
        Btl_SetAnimDone( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), 1 );
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                entry->move.to.vy += 0xAA;
                entry->move.to.vz += 4;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                 entry->move.to.vz ), &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = entry->move.to.vz << 7;
                model->view.scale.vx += entry->move.left;
                if ( rec->step == 2 ) {
                    if ( model->view.scale.vx >= 0x2000 ) {
                        entry->move.left = -entry->move.left;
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
                rec->step = 3;
            } else {
                Btl_SetAnimDone( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ),
                                 0 );
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/*
================
Btl_EffectPsychoCrack

The handler of FXKIND_PSYCHO_CRACK ("Psycho Crack"). Step 1: the model shows, white, for 64 frames,
and target's animation is dropped (Btl_PlayAnim, -1). Step 2: it rolls and fades by two a frame
until its frames run out. The record ends when no entry is left, and takes one from btlEffectsLeft
(as cdgd20's Btl_EffectCrack)
================
*/
void Btl_EffectPsychoCrack( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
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
                model->flags |= MDLF_TURNED;
                Btl_PlaceView( &entry->move, &model->view );
                model->color[0] = 0x80;
                model->color[1] = 0x80;
                model->color[2] = 0x80;
                entry->move.left = 0x40;
                Btl_PlayAnim( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), -1,
                              1 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vz += 0x10;
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    model->flags |= MDLF_COLOR;
                    model->color[0] -= 2;
                    model->color[1] -= 2;
                    model->color[2] -= 2;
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
