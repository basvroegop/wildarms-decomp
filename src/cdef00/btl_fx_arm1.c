// btl_fx_arm1.c -- the effects of the ARMs Hand Cann., Prism Ray, Rocket L. and Twin Orbs (ARMs
// 0-3) (BIN\CDEF.BIN entry 0, loaded at 0x8017C000). All names are invented (R7): the skills' own
// names come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 4.
// Text at offset 0x70 of the overlay, formerly 70.c; the file name is invented (R7).

#include "common.h"
#include "cdef00/btl_fx_arm1.h"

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
    D_801804D8.vx = arg3;
    D_801804D8.vy = arg4;
    D_801804D8.vz = arg5;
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
    D_801804E8.vx = arg3;
    D_801804E8.vy = arg4;
    D_801804E8.vz = arg5;
}

/*
================
func_8017C690

Sets six words that nothing reads. No caller; its role is open, so it keeps its placeholder
================
*/
void func_8017C690( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_801804F0 = arg0 << 8;
    D_801804F4 = arg1 << 8;
    D_801804F8 = arg2 << 8;
    D_801804FC = arg3;
    D_80180500 = arg4;
    D_80180504 = arg5;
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

Starts FXKIND_SCATTER at who (a unit, or with SPAWNF_POINTS two VECTORs, from and to): 16 records
of 16 models (0x50) in the CLUT row clutRow; flags takes FXF_SCATTER_*. No caller
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void Btl_SpawnScatter( btlCtx_t *ctx, void *who, s32 clutRow, s32 flags )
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
    Btl_SpawnEffects( ctx, target, target );
}

/*
================
Btl_SpawnGlow

Starts FXKIND_GLOW at who (a unit, or with SPAWNF_POINTS two VECTORs, from and to): one model 0x5F
for 32 frames; flags takes FXF_LIGHT and FXF_OBJ_LIGHT, step is the light's red at the start and
what it grows by. No caller
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void Btl_SpawnGlow( btlCtx_t *ctx, void *who, s32 flags, s32 arg, s32 step )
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
    spawn.left = 0x20;
    spawn.frames = 0x20;
    spawn.arg = arg;
    spawn.arg2 = step;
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
again. Returns the spawner's result (cdef01's Btl_FxArchSmashBlast tests it, and retail leaves $v0
alone after the call). No caller
================
*/
s32 Btl_SpawnSpray( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos, s32 gfxId, s32 count, s32 frames,
                    s32 spread, s32 flags )
{
    spawn.kind = FXKIND_SPRAY;
    spawn.entryFlags = 0;
    spawn.gfxId = gfxId;
    spawn.records = 1;
    spawn.from = pos;
    spawn.to = pos + 1;
    spawn.arg = 0;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.flags = flags | SPAWNF_POINTS | FXF_SHOWN;
    spawn.count = count;
    spawn.left = frames;
    spawn.frames = frames;
    spawn.arg2 = spread;
    return Btl_SpawnEffects( ctx, unit, unit );
}

/* ===== The ARMs' effects ===== */

/*
================
Btl_FxHandCannon

"Hand Cann.": one model (0x60) from the muzzle to target in 16 frames, turned along its path, a
trail of plain effects 0x7F behind it
================
*/
void Btl_FxHandCannon( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    pos[0].vx += muzzlePos.vx;
    pos[0].vy += muzzlePos.vy;
    pos[0].vz += muzzlePos.vz;
    pos[1] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( target ) );
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_POINTS | FXF_SHOWN | FXF_TRAIL;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x60;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0x7F;
    spawn.arg2 = MODELS_HAND_CANNON;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.from = &pos[0];
    spawn.to = &pos[1];
    Btl_SpawnEffects( ctx, unit, target );
}

/*
================
Btl_FxShotHit

The hit of the ARMs that shoot (cdef00: "Hand Cann."; cdef01: "Phaser"): sound 9 and a burst on
target
================
*/
void Btl_FxShotHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
}

/*
================
Btl_FxPrismRayMuzzle

"Prism Ray", before the shot: the plain effect 0x49 at the muzzle for 0x46 frames
================
*/
void Btl_FxPrismRayMuzzle( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;
    // EU (cdk) keeps the same 0x20 above entry (make eucheck: source); Btl_FxHandCannon and
    // Btl_FxPrismRay use their pos[2]. R36: declared, unused
    VECTOR pos[2];

    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vx += muzzlePos.vx;
    entry.move.from.vy += muzzlePos.vy;
    entry.move.from.vz += muzzlePos.vz;
    Btl_StartPlainEffect( ctx, 4, 0x49, entry.move.from, 0x46 );
}

/*
================
Btl_FxPrismRay

"Prism Ray": 14 models (0x56) one after another from the muzzle to around target, each in a random
colour (Btl_StepPrismRay)
================
*/
void Btl_FxPrismRay( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    pos[0].vx += muzzlePos.vx;
    pos[0].vy += muzzlePos.vy;
    pos[0].vz += muzzlePos.vz;
    pos[1] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( target ) );
    Btl_SetObjColorMatrix( 0, 0, 0 );
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_STAGGER | SPAWNF_SCALE | SPAWNF_SCATTER | SPAWNF_POINTS | FXF_SHOWN
                  | 0x40;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x56;
    spawn.count = 0xE;
    spawn.records = 1;
    spawn.left = 5;
    spawn.frames = 9;
    spawn.arg = 0;
    spawn.arg2 = MODELS_PRISM_RAY;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.from = &pos[0];
    spawn.to = &pos[1];
    Btl_SpawnEffects( ctx, unit, target );
}

/*
================
Btl_FxRocketLauncher

"Rocket L.": rocket `shot` (0x60) from the muzzle to target, shot * 5 frames after the first
(Btl_StepRocket)
================
*/
void Btl_FxRocketLauncher( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target, s32 shot )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    pos[0].vx += muzzlePos.vx;
    pos[0].vy += muzzlePos.vy;
    pos[0].vz += muzzlePos.vz;
    pos[1] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( target ) );
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_POINTS | FXF_SHOWN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x60;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = shot;
    spawn.arg2 = MODELS_ROCKET;
    spawn.timer = shot * 5;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.from = &pos[0];
    spawn.to = &pos[1];
    Btl_SpawnEffects( ctx, unit, target );
}

/*
================
Btl_FxTwinOrbs

"Twin Orbs": the two orbs (0x66) that fly from unit to target, hit it and come back
(Btl_StepTwinOrbs)
================
*/
void Btl_FxTwinOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_TURN | FXF_SHOWN | FXF_TRAIL;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x66;
    spawn.count = 2;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0x5E;
    spawn.arg2 = MODELS_TWIN_ORBS;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
}

/*
================
Btl_FxCirclingOrbs

The orbs of "Twin Orbs" (0x66) circling unit for 32 frames (Btl_StepCirclingOrbs). No caller; named
for what it does
================
*/
void Btl_FxCirclingOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_TURN | FXF_SHOWN | FXF_TRAIL;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x66;
    spawn.count = 2;
    spawn.records = 1;
    spawn.left = 0x20;
    spawn.frames = 0x20;
    spawn.arg = 0x5E;
    spawn.arg2 = MODELS_CIRCLING_ORBS;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, unit );
}

/* ===== Turning models and scattering moves ===== */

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
Btl_ScatterMove

Scatters the entry's move around pos: on each axis the start is a random offset of up to 31 units
times mode, and the end is 4 or 1 (by mode) times that offset further on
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
        kx = 4;
        ky = 4;
        kz = 4;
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

/* ===== The shared effects' handlers ===== */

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
the light (lightBackColor, red arg2) goes to the last entry's place. Step 2: each entry places its
model, and the light's colours that are not 0 grow by arg2 up to 0x80. When this is the last effect
left (btlEffectsLeft) the models go, the record ends and the light and the field go back
================
*/
void Btl_EffectGlow( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 16 bytes below model (make eucheck: the frame matches EU's with it; the
    // rest of the US gap is 2.7.2's own); a VECTOR, as the place its sibling Btl_EffectScatter
    // copies. R36: declared, unused
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    s32 live;
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 flags = btlEffectArgs[n].flags;
    s32 step = btlEffectArgs[n].arg2;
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
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                if ( flags & FXF_SHOWN ) {
                    model->flags |= MDLF_SHOWN;
                }
                if ( i == 0 ) {
                    lightBackColor.r = step;
                    lightBackColor.g = 0;
                    lightBackColor.b = 0;
                }
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
            }
        }
        if ( ( flags & FXF_LIGHT ) && move != NULL ) {
            Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
            Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
            Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                               LIGHTF_BACK );
            Btl_StopLight( ctx );
            Btl_PlaceLight( ctx, move->pos );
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
                if ( i == 0 ) {
                    if ( lightBackColor.r != 0 && lightBackColor.r < 0x80 ) {
                        lightBackColor.r += step;
                    }
                    if ( lightBackColor.g != 0 && lightBackColor.g < 0x80 ) {
                        lightBackColor.g += step;
                    }
                    if ( lightBackColor.b != 0 && lightBackColor.b < 0x80 ) {
                        lightBackColor.b += step;
                    }
                }
                if ( btlEffectsLeft == 1 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( ( flags & FXF_LIGHT ) && move != NULL ) {
            Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                               LIGHTF_BACK );
            Btl_PlaceLight( ctx, move->pos );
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

Sets a sprite's move: from its place (with SPRAYF_FROM_UNIT the unit's) to a point that arg2 of the
record's btlEffectArgs gives, per axis x, y, z in bits 8-11, 4-7 and 0-3: a distance in units of
0x40, below 0 with the top bit. Bits 0x4000, 0x2000, 0x1000 take a random part of up to twice that
off, bits 0x40000, 0x20000, 0x10000 move the start along. With bit 0x200000 a y distance below 0
moves the start along and the end twice as far, and one above 0 moves the end the other way.
Returns 1
================
*/
s32 Btl_SetSprayMove( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry, s32 i )
{
    s32 n = rec - btlEffects;
    s32 flags = btlEffectArgs[n].arg2;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 nx;
    s32 ny;
    s32 nz;
    s32 d;

    if ( btlEffectArgs[n].flags & SPRAYF_FROM_UNIT ) {
        entry->move.from = Btl_GetUnitMove( unit )->pos;
    }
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
        if ( flags & 0x200000 ) {
            if ( d < 0 ) {
                entry->move.from.vy += d << 8;
                entry->move.to.vy = entry->move.from.vy + ( d << 8 );
            } else {
                entry->move.to.vy -= d << 8;
            }
        } else {
            entry->move.to.vy += d << 8;
            if ( flags & 0x20000 ) {
                entry->move.from.vy = entry->move.to.vy;
            }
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
    return 1;
}

/*
================
Btl_EffectSpray

The handler of FXKIND_SPRAY (named for what it does): sprites that fly apart one after another.
Step 1, after the record's delay: each entry gets its sprite, hidden, and i frames more than its
move. Step 2: each entry counts down; on the first frame of its move it shows the sprite and sets
the move (Btl_SetSprayMove), then moves it until the frames or the animation run out. The record
ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectSpray( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;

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
                entry->move.left = entry->move.frames + i;
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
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
                if ( entry->move.left != 0 ) {
                    entry->move.left--;
                }
                if ( entry->move.left < entry->move.frames ) {
                    if ( entry->move.left == entry->move.frames - 1 ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                        Btl_SetSprayMove( ctx, rec, entry, i );
                    }
                    Btl_PlaceMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->flags ) {
                        if ( entry->move.left <= 0 || !obj->anim.shown ) {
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
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/* ===== The steps of the models (FXKIND_MODELS) ===== */

/*
================
Btl_StepPrismRay

The steps of "Prism Ray" (MODELS_PRISM_RAY). Step 1 turns the model along its move and gives it one
of eight CLUT rows at random. Step 2, at target: the plain effect 0x50 in the model's place; every
fourth entry makes target flinch, the first lights target's object and the last takes that light
away
================
*/
s32 Btl_StepPrismRay( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                      btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        Btl_TurnAlongMove( entry, model, 0, 0x800, 0 );
        model->clutRow = rand() % 8;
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
        Btl_StartPlainEffect( ctx, 0, 0x50, entry->move.pos, 0x7D00 );
        if ( !( i & 3 ) ) {
            Btl_FlinchTargetBy( ctx, target, unit );
        }
        if ( i == 0 ) {
            Btl_SetObjLight( Btl_GetUnitObj( target ), objColorMatrix, objBackColor );
        } else if ( i == rec->count - 1 ) {
            Btl_ClearObjLight( Btl_GetUnitObj( target ) );
        }
        break;
    }
    return live;
}

/*
================
Btl_MovePrismRay

"Prism Ray" in flight: the model moves and rolls
================
*/
void Btl_MovePrismRay( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        Btl_PlaceMove( move );
        model->view.rot.vz += 0x100;
    }
}

/*
================
Btl_StepRocket

The steps of "Rocket L." (MODELS_ROCKET). Step 1 only sets FXF_MOVE. Step 2, at target: sound 9, a
flinch and a burst in the rocket's place
================
*/
s32 Btl_StepRocket( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    s32 n = rec - btlEffects;
    s32 *flags = &btlEffectArgs[n].flags;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 live;

    switch ( rec->step ) {
    case 1:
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
        Snd_Play( 9 );
        Btl_FlinchTargetBy( ctx, target, unit );
        Btl_StartBurst( ctx, target, 0x10, 1, 5, 0x50, 0x50 );
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    }
    return live;
}

/*
================
Btl_MoveRocket

A rocket of "Rocket L." in flight: moves and rolls, swaying out by rocketSwaysX and rocketSwaysY of
its shot (arg), with the plain effect 0x7F behind it on even frames
================
*/
void Btl_MoveRocket( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                     btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = btlEffectArgs[rec - btlEffects].arg;

    if ( rec->step - 1 == 1 ) {
        Btl_PlaceMove( move );
        Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
        move->pos.vx += rsin( move->left << 7 ) * rocketSwaysX[n] / 4096 << 8;
        move->pos.vy -= rsin( move->left << 7 ) * rocketSwaysY[n] / 4096 << 8;
        model->view.rot.vz += 0x100;
        if ( !( move->left & 1 ) ) {
            Btl_StartPlainEffect( ctx, 0, 0x7F, move->pos, 0x7D00 );
        }
    }
}

/*
================
Btl_StepTwinOrbs

The steps of "Twin Orbs" (MODELS_TWIN_ORBS); entry 0 and 1 mirror each other. Step 1 starts them at
unit over 8 frames; step 2 takes them to unit's sides, step 3 to target's sides. Steps 4 to 6 cross
target from side to side in legs of 5 frames; at the start of steps 4 and 6 sound 0x1E plays and
target flinches, and step 6 goes back to step 4 while Btl_ArmChance( ctx, 100, 50 ) allows it and
armHits[0] is below 9. Step 7 takes them back to unit's sides, step 8 to unit, and at step 9 they
go
================
*/
s32 Btl_StepTwinOrbs( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                      btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    btlMove_t *move;
    s32 dx;
    s32 dy;
    s32 live;

    move = &entry->move;
    dx = Btl_GetUnitRadius( target );
    dy = Btl_GetUnitHeight( target );
    switch ( rec->step ) {
    case 1:
        move->frames = 8;
        move->left = 8;
        move->from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &move->from, Btl_GetUnitAim( unit ) );
        model->clutRow = 7;
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        live = 1;
        move->frames = 0x20;
        move->left = 0x20;
        move->from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &move->from, Btl_GetUnitAim( unit ) );
        if ( i == 0 ) {
            move->from.vx += Btl_GetUnitRadius( unit );
            move->from.vy -= Btl_GetUnitHeight( unit );
        } else {
            move->from.vx -= Btl_GetUnitRadius( unit );
            move->from.vy -= Btl_GetUnitHeight( unit );
        }
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    case 3:
        live = 1;
        move->frames = 0x10;
        move->left = i * 3 + 0x15;
        move->to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &move->to, Btl_GetUnitOffset( target ) );
        if ( i == 0 ) {
            move->to.vx -= dx;
            move->to.vy -= dy;
            move->to.vz -= dx;
        } else {
            move->to.vx += dx;
            move->to.vy -= dy;
            move->to.vz += dx;
        }
        if ( i == rec->count - 1 ) {
            *flags &= ~FXF_MOVE;
            rec->step++;
        }
        break;
    case 4:
        live = 1;
        move->frames = 5;
        move->left = 0xD;
        move->from = move->to;
        move->to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &move->to, Btl_GetUnitOffset( target ) );
        if ( i == 0 ) {
            move->to.vx += dx;
            move->to.vy += dy;
            move->to.vz += dx;
        } else {
            move->to.vx -= dx;
            move->to.vy += dy;
            move->to.vz -= dx;
        }
        if ( i == rec->count - 1 ) {
            Snd_Play( 0x1E );
            Btl_FlinchTargetBy( ctx, target, unit );
            *flags |= FXF_PUFF;
            rec->step++;
        }
        break;
    case 5:
        live = 1;
        move->frames = 5;
        move->left = 0xD;
        move->from = move->to;
        move->to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &move->to, Btl_GetUnitOffset( target ) );
        if ( i == 0 ) {
            move->to.vx -= dx;
            move->to.vy -= dy;
            move->to.vz += dx;
        } else {
            move->to.vx += dx;
            move->to.vy -= dy;
            move->to.vz -= dx;
        }
        if ( i == rec->count - 1 ) {
            *flags &= ~FXF_PUFF;
            rec->step++;
        }
        break;
    case 6:
        live = 1;
        move->frames = 5;
        move->left = 0xD;
        move->from = move->to;
        move->to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &move->to, Btl_GetUnitOffset( target ) );
        if ( i == 0 ) {
            move->to.vx += dx;
            move->to.vy += dy;
            move->to.vz -= dx;
        } else {
            move->to.vx -= dx;
            move->to.vy += dy;
            move->to.vz += dx;
        }
        if ( i == rec->count - 1 ) {
            Snd_Play( 0x1E );
            Btl_FlinchTargetBy( ctx, target, unit );
            *flags |= FXF_PUFF;
            if ( Btl_ArmChance( ctx, 100, 50 ) && armHits[0] < 9 ) {
                armHits[0]++;
                rec->step = 4;
            } else {
                rec->step++;
            }
        }
        break;
    case 7:
        live = 1;
        move->frames = 0x10;
        move->left = 0x18;
        move->from = move->to;
        move->to = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &move->to, Btl_GetUnitAim( unit ) );
        if ( i == 0 ) {
            move->to.vx += Btl_GetUnitRadius( unit );
            move->to.vy -= Btl_GetUnitHeight( unit );
        } else {
            move->to.vx -= Btl_GetUnitRadius( unit );
            move->to.vy -= Btl_GetUnitHeight( unit );
        }
        if ( i == rec->count - 1 ) {
            *flags &= ~FXF_PUFF;
            rec->step++;
        }
        break;
    case 8:
        move->frames = 8;
        move->left = ( i ^ 1 ) * 3 + 8;
        move->from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &move->from, Btl_GetUnitAim( unit ) );
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 9:
        entry->flags &= ~0x1;
        model->used = 0;
        live = 0;
        break;
    }
    Btl_TurnAlongMove( entry, model, 0x800, 0x800, 0 );
    return live;
}

/*
================
Btl_MoveTwinOrbs

"Twin Orbs" on the legs with FXF_MOVE, around the move's from: at step 2 they circle out from unit
by its height, at step 3 they hover, at step 9 they circle back in
================
*/
void Btl_MoveTwinOrbs( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 r = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit );

    switch ( rec->step - 1 ) {
    case 1:
        if ( i == 0 ) {
            move->pos.vx = move->from.vx + rcos( move->left << 7 ) * r / 4096;
            move->pos.vy = move->from.vy - rcos( move->left << 7 ) * r / 4096;
            move->pos.vz = move->from.vz - rsin( move->left << 7 ) * r / 4096;
        } else {
            move->pos.vx = move->from.vx - rcos( move->left << 7 ) * r / 4096;
            move->pos.vy = move->from.vy - rcos( move->left << 7 ) * r / 4096;
            move->pos.vz = move->from.vz - rsin( move->left << 7 ) * r / 4096;
        }
        break;
    case 2:
        move->pos.vx = move->from.vx;
        move->pos.vy = move->from.vy + ( rsin( move->left << 7 ) * 10 / 4096 << 8 );
        move->pos.vz = move->from.vz;
        break;
    case 8:
        if ( i == 0 ) {
            move->pos.vx = move->from.vx + rsin( move->left << 7 ) * r / 4096;
            move->pos.vy = move->from.vy - rsin( move->left << 7 ) * r / 4096;
            move->pos.vz = move->from.vz - rcos( move->left << 7 ) * r / 4096;
        } else {
            move->pos.vx = move->from.vx - rsin( move->left << 7 ) * r / 4096;
            move->pos.vy = move->from.vy - rsin( move->left << 7 ) * r / 4096;
            move->pos.vz = move->from.vz - rcos( move->left << 7 ) * r / 4096;
        }
        break;
    }
}

/*
================
Btl_StepCirclingOrbs

The steps of MODELS_CIRCLING_ORBS (Btl_FxCirclingOrbs). Step 1 puts the orbs at unit for 32 frames;
at step 2 they go. Both turn the model along its path
================
*/
s32 Btl_StepCirclingOrbs( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = rec - btlEffects;
    s32 *flags = &btlEffectArgs[n].flags;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        move->frames = 0x20;
        move->left = 0x20;
        move->from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &move->from, Btl_GetUnitAim( unit ) );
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
    move->to = move->pos;
    Btl_TurnAlongMove( entry, model, 0x800, 0x800, 0 );
    return live;
}

/*
================
Btl_MoveCirclingOrbs

The orbs of Btl_FxCirclingOrbs circle unit at the radius of its height, entry 0 and 1 opposite each
other in x, rising and falling, and face along their path
================
*/
void Btl_MoveCirclingOrbs( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 r = Btl_GetUnitHeight( btlEffectArgs[rec - btlEffects].unit );

    if ( rec->step - 1 == 1 ) {
        if ( i == 0 ) {
            move->pos.vx = move->from.vx + rsin( move->left << 8 ) * r / 4096;
            move->pos.vy = move->from.vy + rsin( ( move->left + 2 ) << 8 ) * r / 4096;
            move->pos.vz = move->from.vz + rcos( move->left << 8 ) * r / 4096;
        } else {
            move->pos.vx = move->from.vx - rsin( move->left << 8 ) * r / 4096;
            move->pos.vy = move->from.vy + rsin( ( move->left + 2 ) << 8 ) * r / 4096;
            move->pos.vz = move->from.vz + rcos( move->left << 8 ) * r / 4096;
        }
    }
    move->to = move->pos;
    Btl_TurnAlongMove( entry, model, 0x800, 0x800, 0 );
}

/* ===== The models' handler ===== */

/*
================
Btl_EffectModels

The handler of FXKIND_MODELS (named for what it does): models along a move, with the step functions
of the mode in arg2 of the record's btlEffectArgs (MODELS_*). A mode's Btl_Step* runs in step 1 and
each time an entry's frames run out: it sets up the next leg, moves the record's step on with the
last entry and returns 1 while the entry lives. With FXF_MOVE its Btl_Move* places the model on
all other frames, else Btl_PlaceMove. MODELS_PLAIN has neither: one move, and the model goes, as
does MODELS_HAND_CANNON, which turns it with Btl_TurnAlongMoveNeg. Counts the frames in
modelsFrames, which nothing reads. FXF_SHOWN shows the models once their move starts; FXF_TRAIL
starts the plain effect `arg` at the entry's place every frame, FXF_PUFF one 0x50 three frames
before the end; FXF_LINE_RING runs Btl_StepLineRing. With FXF_LIGHT the field darkens and the light
(lightBackColor) follows the first entry: grey with FXF_GREY, else each of r, g and b goes up by 8
to 0x80 with FXF_RED, FXF_GREEN, FXF_BLUE, or down to 0, step 1 not with FXF_LATE_LIGHT. When no
entry is left the record ends, takes one from btlEffectsLeft, and with FXF_LIGHT and without
FXF_KEEP_LIGHT the light and the field go back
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
            case MODELS_TWIN_ORBS:
                live += Btl_StepTwinOrbs( ctx, rec, i, entry, model );
                break;
            case MODELS_CIRCLING_ORBS:
                live += Btl_StepCirclingOrbs( ctx, rec, i, entry, model );
                break;
            case MODELS_PRISM_RAY:
                live += Btl_StepPrismRay( ctx, rec, i, entry, model );
                break;
            case MODELS_ROCKET:
                live += Btl_StepRocket( ctx, rec, i, entry, model );
                break;
            case MODELS_HAND_CANNON:
                Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    btlEffectArgs[rec - btlEffects].flags |= FXF_MOVE;
                    rec->step++;
                }
                break;
            }
            if ( ( flags & FXF_LIGHT ) && i == 0 && !( flags & FXF_LATE_LIGHT ) ) {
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
                case MODELS_TWIN_ORBS:
                    Btl_MoveTwinOrbs( rec, i, entry, model );
                    break;
                case MODELS_CIRCLING_ORBS:
                    Btl_MoveCirclingOrbs( rec, i, entry, model );
                    break;
                case MODELS_PRISM_RAY:
                    Btl_MovePrismRay( rec, i, entry, model );
                    break;
                case MODELS_ROCKET:
                    Btl_MoveRocket( ctx, rec, i, entry, model );
                    break;
                case MODELS_HAND_CANNON:
                    Btl_PlaceMove( move );
                    Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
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
                Btl_StartPlainEffect( ctx, 0, 0x50, move->pos, 0x7D00 );
            }
            if ( move->left > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case MODELS_TWIN_ORBS:
                    live += Btl_StepTwinOrbs( ctx, rec, i, entry, model );
                    break;
                case MODELS_CIRCLING_ORBS:
                    live += Btl_StepCirclingOrbs( ctx, rec, i, entry, model );
                    break;
                case MODELS_PRISM_RAY:
                    live += Btl_StepPrismRay( ctx, rec, i, entry, model );
                    break;
                case MODELS_ROCKET:
                    live += Btl_StepRocket( ctx, rec, i, entry, model );
                    break;
                case MODELS_PLAIN:
                case MODELS_HAND_CANNON:
                    entry->flags &= ~0x1;
                    model->used = 0;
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
            if ( ( flags & ( FXF_LIGHT | FXF_KEEP_LIGHT ) ) == FXF_LIGHT ) {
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

