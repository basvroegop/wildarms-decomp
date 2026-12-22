// btl_fx_arm2.c -- the effects of the ARMs Bazooka, Phaser, Wild Bunch and Arch Smash (ARMs 4-7)
// (BIN\CDEF.BIN entry 1, loaded at 0x8017C000). All names are invented (R7): the skills' own names
// come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 4.
// Text at offset 0x8C of the overlay, formerly 8C.c; the file name is invented (R7).

#include "common.h"
#include "cdef01/btl_fx_arm2.h"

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
    D_80180C9C.vx = arg3;
    D_80180C9C.vy = arg4;
    D_80180C9C.vz = arg5;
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
    D_80180CAC.vx = arg3;
    D_80180CAC.vy = arg4;
    D_80180CAC.vz = arg5;
}

/*
================
func_8017C6AC

Sets six words that nothing reads. No caller; its role is open, so it keeps its placeholder
================
*/
void func_8017C6AC( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180CB4 = arg0 << 8;
    D_80180CB8 = arg1 << 8;
    D_80180CBC = arg2 << 8;
    D_80180CC0 = arg3;
    D_80180CC4 = arg4;
    D_80180CC8 = arg5;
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
what it grows by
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
alone after the call)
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
Btl_FxBazooka

"Bazooka" and "Arch Smash": the shell (0x60) from above unit down to the place of the command's
target in 16 frames, with a trail; for "Arch Smash" (ARM 7, not 4) the field also goes black. The
raise is the SDK's applyVector: retail loads vx and stores it back with its zero added
================
*/
void Btl_FxBazooka( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    applyVector( &pos[0], 0, -0x13600, 0x2800, += );
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &pos[1] );
    pos[1].vy = 0;
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_TURN | SPAWNF_POINTS | FXF_SHOWN | FXF_TRAIL;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x60;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = ( unit->cmd->action == 4 ) ? 0x50 : 0x7A;
    spawn.arg2 = MODELS_BAZOOKA;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    spawn.from = &pos[0];
    spawn.to = &pos[1];
    Btl_SpawnEffects( ctx, unit, target );
    if ( unit->cmd->action != 4 ) {
        Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
    }
}

/*
================
Btl_FxBazookaBlast

"Bazooka", where the shell lands (Btl_StepBazooka): a glow and a growing pillar (0x51,
Btl_StepBazookaBlast) on the ground at the command's target
================
*/
void Btl_FxBazookaBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &pos[0] );
    pos[0].vy = 0;
    pos[1] = pos[0];
    Btl_SpawnGlow( ctx, pos, SPAWNF_POINTS | FXF_LIGHT, 0, 8 );
    Btl_SetSpawnScale( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_TURN | SPAWNF_POINTS | FXF_SHOWN | 0x40;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x51;
    spawn.count = 1;
    spawn.records = 1;
    spawn.left = 0x10;
    spawn.frames = 0x10;
    spawn.arg = 0x50;
    spawn.arg2 = MODELS_BAZOOKA_BLAST;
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
Btl_FxWildBunchStart

"Wild Bunch", as unit starts its charge: a spray (0x50) that starts at unit. pos[1] is never set:
the spray does not use it
================
*/
void Btl_FxWildBunchStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_SpawnSpray( ctx, unit, pos, 0x50, 0x10, 0x20, 0x20411B, SPRAYF_FROM_UNIT );
}

/*
================
Btl_FxWildBunch

"Wild Bunch", at the end of the charge: target lit red, a glow on it and 16 models (0x4F) in a row
from unit on (Btl_StepWildBunch)
================
*/
void Btl_FxWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_SetObjColorMatrix( 0x1000, 0, 0 );
    Btl_SpawnGlow( ctx, target, FXF_LIGHT | FXF_OBJ_LIGHT, 0, 8 );
    Btl_SetSpawnScale( 0x4000, 0x1000, 0x1000, 0, 0, 0 );
    spawn.flags = SPAWNF_SCALE | SPAWNF_TURN | FXF_SHOWN;
    spawn.kind = FXKIND_MODELS;
    spawn.entryFlags = 2;
    spawn.gfxId = 0x4F;
    spawn.count = 0x10;
    spawn.records = 1;
    spawn.left = 0x40;
    spawn.frames = 0x40;
    spawn.arg = 0;
    spawn.arg2 = MODELS_WILD_BUNCH;
    spawn.timer = 0;
    spawn.fromLift = 0;
    spawn.toLift = 0;
    Btl_SpawnEffects( ctx, unit, target );
}

/*
================
Btl_FxWildBunchSpray

"Wild Bunch", with Btl_FxWildBunch: a second spray (0x50) that starts at unit. pos[1] is never set:
the spray does not use it
================
*/
void Btl_FxWildBunchSpray( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_SpawnSpray( ctx, unit, pos, 0x50, 0x10, 0x20, 0x5212, SPRAYF_FROM_UNIT );
}

/*
================
Btl_FxSkyBeam

Starts FXKIND_SKY_BEAM from unit up to (0, -0xFA00, 0): a sprite (0x60) and a beam model (0x4F);
sound 0x1A. No caller; named for what it does
================
*/
s32 Btl_FxSkyBeam( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x60;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.to.vx = 0;
        entries[i].move.to.vy = -0xFA00;
        entries[i].move.to.vz = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_SKY_BEAM, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
func_8017D178

Sound 9 and a burst on unit. No caller, so nothing says whose it is: it keeps its placeholder
================
*/
void func_8017D178( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, unit, 0x10, 1, 5, 0x50, 0x50 );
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
the move (Btl_SetSprayMove), then moves it until the frames or the animation run out; with
SPRAYF_RESTART an entry then starts over, up to 12 times the entry count in all (sprayRestarts).
The record ends when no entry is left, and takes one from btlEffectsLeft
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
    s32 flags = btlEffectArgs[rec - btlEffects].flags;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        entry = rec->entries;
        live = 0;
        sprayRestarts = 0;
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
                        Btl_SetSprayMove( ctx, rec, entry, i );
                    }
                    Btl_PlaceMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->flags ) {
                        if ( move->left <= 0 || !obj->anim.shown ) {
                            if ( ( flags & SPRAYF_RESTART ) && rec->count * 12 >= sprayRestarts ) {
                                live++;
                                sprayRestarts++;
                                move->left = move->frames;
                            } else {
                                entry->flags &= ~0x1;
                                obj->flags = 0;
                            }
                        } else {
                            live++;
                        }
                    }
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

/* ===== The steps of the models (FXKIND_MODELS) ===== */

/*
================
Btl_StepBazooka

The steps of the shell of "Bazooka" and "Arch Smash" (MODELS_BAZOOKA). Step 1 turns the model along
its move; step 2, where it lands, starts Btl_FxBazookaBlast or Btl_FxArchSmashBlast in its place
================
*/
s32 Btl_StepBazooka( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                     btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        Btl_TurnAlongMoveNeg( entry, model, 0, 0, 0 );
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    case 2:
        if ( unit->cmd->action == 4 ) {
            Btl_FxBazookaBlast( ctx, unit, target );
        } else {
            Btl_FxArchSmashBlast( ctx, unit, target );
        }
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

INCLUDE_ASM("asm/cdef01/nonmatchings/btl_fx_arm2", Btl_StepBazookaBlast);
#ifdef NON_MATCHING
/*
================
Btl_StepBazookaBlast

The steps of the pillar of "Bazooka" (MODELS_BAZOOKA_BLAST). Step 1 (32 frames) sets the colours
and FXF_MOVE; step 3 (32 frames) makes every unit of the target group flinch and starts up to 16
pairs of sprays (0x51, 0x50) at the entry's start; steps 2 and 4 take 8 frames; at step 5 it goes
NON_MATCHING: exact in EU (cdk) as written (lane 103); US 15 words, register-only: retail gives
rec $s4 and unit $s5, this build the reverse (global alloc: unit 3428 over rec 3025; one
weighted reference less on unit, or two more on rec, would flip it). EU settled the counters: step
3's first loop has its own counter (EU keeps it apart from i), the second loop reuses i (EU
keeps it in i's register); unit is initialised before flags (EU computes the record base first).
Before lane 103: i counted both loops (34 words in US, R30 exception), see lanes 12 and 67
The US flip needs unit live through case 1's code (unit 70 -> 80 insns) or two more weighted
references on rec: case 1 with its break inside the if (falling into case 3, same semantics)
gives exactly the priorities, 1 word off in US and EU (case 1's branch then goes to case 3, not
to the end); the permuter's exact states are that form (it masks branch targets) or a
do { } while ( 0 ). Not flipped: group in the block, the two spawns as two ifs, a pos local
================
*/
s32 Btl_StepBazookaBlast( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                          btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlMove_t *move = &entry->move;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 *flags = &btlEffectArgs[n].flags;
    btlGroup_t *group;
    s32 live;
    s32 j;

    switch ( rec->step ) {
    case 1:
        move->frames = 32;
        move->left = 32;
        model->clutRow = 5;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 3:
        move->frames = 32;
        move->left = 32;
        live = 1;
        if ( i == rec->count - 1 ) {
            group = &ctx->groups.group[unit->cmd->targetGroup];
            for ( j = 0; j < group->count; j++ ) {
                Btl_FlinchTargetBy( ctx, &group->unit[group->ids[j]], unit );
            }
            for ( i = 0; i < 16; i++ ) {
                if ( !Btl_SpawnSpray( ctx, unit, &move->from, 0x51, 0x10, 0x20, 0x257434, 0 ) ||
                     !Btl_SpawnSpray( ctx, unit, &move->from, 0x50, 0x10, 0x20, 0x257434, 0 ) ) {
                    break;
                }
            }
            rec->step++;
        }
        break;
    case 2:
    case 4:
        move->frames = 8;
        move->left = 8;
        live = 1;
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
    return live;
}
#endif

/*
================
Btl_MoveBazookaBlast

The pillar of "Bazooka": it turns, standing on the ground, wider while step 2's leg runs and taller
on step 3's, and brightens; then it fades, with sound 9 every sixth frame on step 4's leg
================
*/
void Btl_MoveBazookaBlast( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                           btlModel_t *model )
{
    switch ( rec->step - 1 ) {
    case 1:
        model->view.scale.vx += 0x200;
        model->view.scale.vz += 0x200;
        model->view.rot.vy += 0x100;
        entry->move.pos.vy = entry->move.from.vy - ( ( model->view.scale.vy / 128 ) << 8 );
        break;
    case 2:
        model->view.scale.vy += 0x1000;
        model->view.rot.vy += 0x100;
        entry->move.pos.vy = entry->move.from.vy - ( ( model->view.scale.vy / 128 ) << 8 );
        break;
    case 3:
        model->view.rot.vy += 0x100;
        entry->move.pos.vy = entry->move.from.vy - ( ( model->view.scale.vy / 128 ) << 8 );
        if ( entry->move.left % 6 == 0 ) {
            Snd_Play( 9 );
        }
        break;
    case 4:
        model->view.rot.vy += 0x100;
        entry->move.pos.vy = entry->move.from.vy - ( ( model->view.scale.vy / 128 ) << 8 );
        break;
    }
    switch ( rec->step - 1 ) {
    case 1:
    case 2:
        if ( model->color[0] < 0x80 ) {
            model->color[0] += 4;
        }
        if ( model->color[1] < 0x80 ) {
            model->color[1] += 4;
        }
        if ( model->color[2] < 0x80 ) {
            model->color[2] += 4;
        }
        break;
    case 3:
    case 4:
        if ( model->color[0] != 0 ) {
            model->color[0] -= 3;
        }
        if ( model->color[1] != 0 ) {
            model->color[1] -= 3;
        }
        if ( model->color[2] != 0 ) {
            model->color[2] -= 3;
        }
        break;
    }
}

/*
================
Btl_StepWildBunch

The steps of "Wild Bunch" (MODELS_WILD_BUNCH). Step 1 lines the models up from unit's place, along
the line from its home to there, i * 10 further on for entry i, over i + 16 frames. At step 2 they
go; the first plays sound 9 and hits target with a burst and a flinch. The offsets are rsin( angle
) * 10 * i: GCC 2.7 moves the constant across the product (rsin( angle ) * ( i * 10 )) and computes
i * 10 once, after the first rsin, as retail does
================
*/
s32 Btl_StepWildBunch( btlCtx_t *ctx, btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                       btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = rec - btlEffects;
    s32 *flags = &btlEffectArgs[n].flags;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 angle;
    s32 live;

    switch ( rec->step ) {
    case 1:
        move->left = move->frames = i + 0x10;
        move->from = Btl_GetUnitMove( unit )->pos;
        Btl_SetMoveTo( move, &unit->home );
        live = 1;
        angle = ratan2( move->from.vx / 256 - move->to.vx / 256,
                        move->from.vz / 256 - move->to.vz / 256 );
        move->from.vx += ( rsin( angle ) * 10 * i / 4096 ) << 8;
        move->from.vz += ( rcos( angle ) * 10 * i / 4096 ) << 8;
        move->to = move->from;
        move->to.vx += ( rsin( angle ) * 10 * i / 4096 ) << 8;
        move->to.vz += ( rcos( angle ) * 10 * i / 4096 ) << 8;
        model->view.rot.vy = angle + 0x400;
        model->clutRow = 5;
        model->color[0] = model->color[1] = model->color[2] = 0x80;
        model->flags |= MDLF_CLUT | MDLF_COLOR;
        if ( i == rec->count - 1 ) {
            *flags |= FXF_MOVE;
            rec->step++;
        }
        break;
    case 2:
        if ( i == 0 ) {
            Snd_Play( 9 );
            Btl_StartBurst( ctx, target, 0x10, 1, 5, 0x50, 0x50 );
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
Counts the frames in modelsFrames, which nothing reads. FXF_SHOWN shows the models once their move
starts; FXF_TRAIL starts the plain effect `arg` at the entry's place every frame, FXF_PUFF one 0x50
three frames before the end; FXF_LINE_RING runs Btl_StepLineRing. With FXF_LIGHT the field darkens
and the light (lightBackColor) follows the first entry: grey with FXF_GREY, else each of r, g and b
goes up by 8 to 0x80 with FXF_RED, FXF_GREEN, FXF_BLUE, or down to 0, step 1 not with
FXF_LATE_LIGHT. When no entry is left the record ends, takes one from btlEffectsLeft, and with
FXF_LIGHT and without FXF_KEEP_LIGHT the light and the field go back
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
            case MODELS_BAZOOKA:
                live += Btl_StepBazooka( ctx, rec, i, entry, model );
                break;
            case MODELS_BAZOOKA_BLAST:
                live += Btl_StepBazookaBlast( ctx, rec, i, entry, model );
                break;
            case MODELS_WILD_BUNCH:
                live += Btl_StepWildBunch( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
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
                case MODELS_BAZOOKA:
                    break;
                case MODELS_BAZOOKA_BLAST:
                    Btl_MoveBazookaBlast( ctx, rec, i, entry, model );
                    break;
                case MODELS_WILD_BUNCH:
                    Btl_MoveStretchIn( rec, i, entry, model );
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
                Btl_StartPlainEffect( ctx, 0, 0x50, move->pos, 0x7D00 );
            }
            if ( move->left > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case MODELS_PLAIN:
                    entry->flags &= ~0x1;
                    model->used = 0;
                    break;
                case MODELS_BAZOOKA:
                    live += Btl_StepBazooka( ctx, rec, i, entry, model );
                    break;
                case MODELS_BAZOOKA_BLAST:
                    live += Btl_StepBazookaBlast( ctx, rec, i, entry, model );
                    break;
                case MODELS_WILD_BUNCH:
                    live += Btl_StepWildBunch( ctx, rec, i, entry, model );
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

/* ===== The effects of their own kind: the sky beam, "Phaser", "Arch Smash" ===== */

/*
================
Btl_EffectSkyBeam

The handler of FXKIND_SKY_BEAM (Btl_FxSkyBeam; named for what it does). Step 1: a model turns along
its move, flat, a sprite shows; both take 16 frames. Step 2: a model stays one step behind its move
and stretches over the length of that step (Btl_MoveLength); a sprite moves, with the plain effect
0x69 every fourth frame. When nothing is left the screen fades, the record ends, takes one from
btlEffectsLeft and is freed, and the light goes back. Until then the light (lightBackColor, from
0x20) follows the first entry
================
*/
void Btl_EffectSkyBeam( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR prev;
    VECTOR next;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;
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
                    model->clutRow = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
                    model->view.rot.vy = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                                      entry->move.to.vz, entry->move.to.vx );
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy, entry->move.from.vz,
                                                         entry->move.to.vy, entry->move.to.vz );
                    model->view.scale.vy = 0;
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
                    model->view.scale.vy = ( dist << 12 ) / 100;
                    move->to = prev;
                    if ( move->left <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( !( move->left & 3 ) ) {
                        Btl_StartPlainEffect( ctx, 0, 0x69, move->pos, 0x7D00 );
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
Btl_FxPhaser

"Phaser": five shots from the muzzle to target, four frames apart: a sprite (0x7A) and a ring model
(0x65) each (FXKIND_PHASER)
================
*/
s32 Btl_FxPhaser( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].gfxId = 0x7A;
        } else {
            entries[i].flags = 2;
            entries[i].gfxId = 0x65;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vx += muzzlePos.vx;
        entries[i].move.from.vy += muzzlePos.vy;
        entries[i].move.from.vz += muzzlePos.vz;
        entries[i].move.to = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
    }
    for ( i = 0; i < 5; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_PHASER, 2, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            effect = &btlEffects[id];
            effect->timer = i * 4;
        }
    }
    return 0;
}

/*
================
Btl_EffectPhaser

The handler of FXKIND_PHASER ("Phaser"). Step 1, after the record's delay: a model turns along its
move, flat, for 4 frames, a sprite shows for 16. Step 2: a model stays one step behind its move and
grows along it (view.scale.vz); once its frames are out it also gets thinner, and goes at 0. A
sprite moves, with the plain effect 0x7A every fourth frame, and makes the target flinch when its
frames run out. When nothing is left the record ends, takes one from btlEffectsLeft and is freed
================
*/
void Btl_EffectPhaser( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR prev;
    VECTOR next;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    btlUnit_t *unit;
    btlUnit_t *target;
    s32 i;
    s32 live;

    unit = btlEffectArgs[rec - btlEffects].unit;
    target = btlEffectArgs[rec - btlEffects].target;
    switch ( rec->step ) {
    case 1:
        if ( rec->timer != 0 ) {
            rec->timer--;
            break;
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    model->flags |= MDLF_CLUT;
                    model->clutRow = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (btl_model.h)
                    model->view.rot.vy = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                                      entry->move.to.vz, entry->move.to.vx );
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy, entry->move.from.vz,
                                                         entry->move.to.vy, entry->move.to.vz )
                                         - 0x400;
                    model->view.scale.vx = model->view.scale.vy = 0x1000;
                    model->view.scale.vz = 0;
                    entry->move.frames = 4;
                    entry->move.left = 4;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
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
                    // the length of the step is not used here, as in retail (the handlers that
                    // stretch the model along it use it: Btl_EffectSkyBeam)
                    Btl_MoveLength( move );
                    move->to = prev;
                    model->view.scale.vz += 0xAAA;
                    if ( move->left == 0 ) {
                        model->view.scale.vx -= 0x200;
                        model->view.scale.vy -= 0x200;
                    }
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
                        Btl_StartPlainEffect( ctx, 0, 0x7A, move->pos, 0x7D00 );
                    }
                    if ( move->left > 0 ) {
                        live++;
                    } else {
                        Btl_FlinchTargetBy( ctx, target, unit );
                    }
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
Btl_FxArchSmashBlast

"Arch Smash", where the shell lands (Btl_StepBazooka): 16 growing models (0x45) one after another
at the first unit of the first target group (FXKIND_ARCH_SMASH), the units lit blue, and up to 16
pairs of sprays (0x70, 0x66) on the ground at the command's target
================
*/
s32 Btl_FxArchSmashBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    VECTOR pos;
    btlGroup_t *group;
    btlUnit_t *who;
    btlEffect_t *effect;
    s32 i;
    s32 id;

    group = &ctx->groups.group[ctx->groups.ids[0]];
    who = &group->unit[group->ids[0]];
    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x45;
        entries[i].move.from = Btl_GetUnitMove( who )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( who ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.left = i * 4;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_ARCH_SMASH, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    Btl_SetObjColorMatrix( 0, 0, 0x4000 );
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &pos );
    pos.vy = 0;
    for ( i = 0; i < 16; i++ ) {
        if ( !Btl_SpawnSpray( ctx, unit, &pos, 0x70, 0x10, 0x20, 0x257424, SPRAYF_RESTART ) ) {
            break;
        }
        if ( !Btl_SpawnSpray( ctx, unit, &pos, 0x66, 0x10, 0x20, 0x257424, SPRAYF_RESTART ) ) {
            break;
        }
    }
    return 0;
}

/*
================
Btl_EffectArchSmash

The handler of FXKIND_ARCH_SMASH ("Arch Smash"). Step 1 lights every unit of the target groups
(objColorMatrix, archSmashBackColor); each entry shows its model with no size, dark blue. Step 2:
after the entry's frames left, each model turns and grows; its brightness grows by the record's
timer to 0x80, then shrinks by it until the model goes. When none is left the record ends, takes
one from btlEffectsLeft and the units' light goes (Btl_ClearObjLight)
================
*/
void Btl_EffectArchSmash( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t view;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    btlGroup_t *group;
    s32 live;
    s32 i;
    s32 j;
    s32 k;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            k = ctx->groups.ids[i];
            group = &ctx->groups.group[k];
            for ( j = 0; j < group->count; j++ ) {
                Btl_SetObjLight( Btl_GetUnitObj( &group->unit[group->ids[j]] ), objColorMatrix,
                                 archSmashBackColor );
            }
        }
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= MDLF_COLOR;
                model->color[0] = model->color[1] = 0;
                model->color[2] = 8;
                entry->move.frames = rec->timer;
                entry->move.ease = 0;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    move->left--;
                    live++;
                } else {
                    model->view.rot.vy += 0x40;
                    model->view.scale.vx += 0x2AA;
                    model->view.scale.vy += 0x200;
                    model->view.scale.vz += 0x2AA;
                    model->flags |= MDLF_COLOR;
                    if ( move->ease == 0 ) {
                        move->frames += rec->timer;
                        if ( model->color[0] != 0 ) {
                            model->color[0] += rec->timer;
                        }
                        if ( model->color[1] != 0 ) {
                            model->color[1] += rec->timer;
                        }
                        if ( model->color[2] != 0 ) {
                            model->color[2] += rec->timer;
                        }
                        if ( move->frames >= 0x80 ) {
                            if ( model->color[0] != 0 ) {
                                model->color[0] = 0x80;
                            }
                            if ( model->color[1] != 0 ) {
                                model->color[1] = 0x80;
                            }
                            if ( model->color[2] != 0 ) {
                                model->color[2] = 0x80;
                            }
                            move->ease = 1;
                        }
                        live++;
                    } else {
                        move->frames -= rec->timer;
                        if ( model->color[0] != 0 ) {
                            model->color[0] -= rec->timer;
                        }
                        if ( model->color[1] != 0 ) {
                            model->color[1] -= rec->timer;
                        }
                        if ( model->color[2] != 0 ) {
                            model->color[2] -= rec->timer;
                        }
                        if ( move->frames <= 0 ) {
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
            rec->step = 0;
            btlEffectsLeft--;
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 1 );
            for ( i = 0; i < ctx->groups.count; i++ ) {
                k = ctx->groups.ids[i];
            group = &ctx->groups.group[k];
                for ( j = 0; j < group->count; j++ ) {
                    Btl_ClearObjLight( Btl_GetUnitObj( &group->unit[group->ids[j]] ) );
                }
            }
        }
        break;
    }
}
