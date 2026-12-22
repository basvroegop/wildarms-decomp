// 70.c -- BIN\CDEF.BIN entry 0, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef00/70.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C070

The spawner: starts D_80180548.records effect records of kind `kind`, each of `count` entries
(entryFlags, unk_7) moving from unit's place to target's (plus their offsets and, with
SPAWNF_LIFT_FROM / SPAWNF_LIFT_TO, fromLift / toLift times their heights), or with SPAWNF_POINTS
from *from to *to; SPAWNF_SCATTER scatters the end, SPAWNF_STAGGER staggers the frames left
(frames + left * i + a random part); each record's timer is `timer` (times the entry count with
SPAWNF_TIMER_STEP), its btlEffectArgs record gets unit, target, flags, arg and arg2, and
SPAWNF_TURN / SPAWNF_SCALE set its models' turn and scale (the overlay's rotation and scale
vectors). Returns 0 if a record could not be started, else 1
================
*/
s32 func_8017C070( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlEffect_t             *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80180548.count; i++ ) {
        entries[i].flags = D_80180548.entryFlags;
        entries[i].unk_1 = D_80180548.unk_7;
        if ( !( D_80180548.flags & SPAWNF_POINTS ) ) {
            entries[i].move.from = Btl_GetUnitMove( unit )->pos;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            if ( D_80180548.flags & SPAWNF_LIFT_FROM ) {
                entries[i].move.from.vy += Btl_GetUnitHeight( unit ) * D_80180548.fromLift;
            }
            if ( D_80180548.flags & SPAWNF_LIFT_TO ) {
                entries[i].move.to.vy += Btl_GetUnitHeight( target ) * D_80180548.toLift;
            }
        } else {
            entries[i].move.from = *D_80180548.from;
            entries[i].move.to = *D_80180548.to;
            entries[i].move.pos = *D_80180548.from;
        }
        if ( D_80180548.flags & SPAWNF_SCATTER ) {
            entries[i].move.to.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].move.to.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80180548.flags & SPAWNF_STAGGER ) {
            entries[i].move.left = D_80180548.frames + D_80180548.left * i +
                                 rand() % ( D_80180548.left >> 2 );
        } else {
            entries[i].move.left = D_80180548.left;
        }
        entries[i].move.frames = D_80180548.frames;
        entries[i].move.ease = D_80180548.ease;
    }
    for ( j = 0; j < D_80180548.records; j++ ) {
        id = Btl_StartUpperEffect( ctx, D_80180548.kind, D_80180548.count, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            if ( D_80180548.flags & SPAWNF_TIMER_STEP ) {
                effect->timer = D_80180548.timer * i;
            } else {
                effect->timer = D_80180548.timer;
            }
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].flags = D_80180548.flags;
            btlEffectArgs[id].arg = D_80180548.arg;
            btlEffectArgs[id].arg2 = D_80180548.arg2;
            entry = effect->entries;
            if ( D_80180548.flags & ( SPAWNF_TURN | SPAWNF_SCALE ) ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->count; j++, entry++ ) {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        if ( D_80180548.flags & SPAWNF_TURN ) {
                            model->view.rot.vx = D_801804E0.vx;
                            model->view.rot.vy = D_801804E0.vy;
                            model->view.rot.vz = D_801804E0.vz;
                        }
                        if ( D_80180548.flags & SPAWNF_SCALE ) {
                            model->view.scale.vx = D_801804D0.vx;
                            model->view.scale.vy = D_801804D0.vy;
                            model->view.scale.vz = D_801804D0.vz;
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
func_8017C598

Sets the colour matrix D_801804A8: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C598( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_801804A8.m[0][0] = D_801804A8.m[1][1] = D_801804A8.m[2][2] = ONE;
        D_801804A8.m[1][0] = D_801804A8.m[2][0] = 0;
    } else {
        D_801804A8.m[1][1] = D_801804A8.m[2][2] = 0;
        D_801804A8.m[0][0] = r;
        D_801804A8.m[1][0] = g;
        D_801804A8.m[2][0] = b;
    }
}

/*
================
func_8017C610
================
*/
void func_8017C610( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_801804D0.vx = arg0;
    D_801804D0.vy = arg1;
    D_801804D0.vz = arg2;
    D_801804D8.vx = arg3;
    D_801804D8.vy = arg4;
    D_801804D8.vz = arg5;
}

/*
================
func_8017C650
================
*/
void func_8017C650( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_801804E0.vx = arg0;
    D_801804E0.vy = arg1;
    D_801804E0.vz = arg2;
    D_801804E8.vx = arg3;
    D_801804E8.vy = arg4;
    D_801804E8.vz = arg5;
}

/*
================
func_8017C690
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
func_8017C6DC

Places a move between its start unk_1C and its end unk_C, by the frames left: what
Btl_StepMove (55710) does, without the step
================
*/
void func_8017C6DC( btlMove_t *move )
{
    move->pos.vx = move->to.vx + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz + ( move->from.vz - move->to.vz ) * move->left / move->frames;
}

/*
================
func_8017C7DC

Spawns effect 0x384 on who: a unit, or with SPAWNF_POINTS two VECTORs (from, to); cdef01's
func_8017C7F8 is the same function
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017C7DC( btlCtx_t *ctx, void *who, s32 arg2, s32 flags )
{
    btlUnit_t *target;
    VECTOR           *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        D_80180548.from = &pos[0];
        D_80180548.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180548.flags = flags | 1;
    D_80180548.kind = 0x384;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x50;
    D_80180548.arg = arg2;
    D_80180548.count = 0x10;
    D_80180548.records = 0x10;
    D_80180548.left = 0;
    D_80180548.frames = 0;
    D_80180548.arg2 = 0;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    func_8017C070( ctx, target, target );
}

/*
================
func_8017C8AC

Spawns effect 0x385 on who, as func_8017C7DC; cdef01's func_8017C8C8 is the same function
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017C8AC( btlCtx_t *ctx, void *who, s32 flags, s32 arg3, s32 arg4 )
{
    btlUnit_t *target;
    VECTOR           *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        D_80180548.from = &pos[0];
        D_80180548.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180548.flags = flags;
    D_80180548.kind = 0x385;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x5F;
    D_80180548.count = 1;
    D_80180548.records = 1;
    D_80180548.left = 0x20;
    D_80180548.frames = 0x20;
    D_80180548.arg = arg3;
    D_80180548.arg2 = arg4;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    func_8017C070( ctx, target, target );
}

/*
================
func_8017C980

Spawns effect 0x386 from pos[0] to pos[1]; returns the spawner's result (cdef01's
func_80180490 tests it, and retail leaves $v0 alone after the call). cdef01's func_8017C99C is
the same function (effect 0x57A)
================
*/
s32 func_8017C980( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 flags )
{
    D_80180548.kind = 0x386;
    D_80180548.entryFlags = 0;
    D_80180548.unk_7 = arg3;
    D_80180548.records = 1;
    D_80180548.from = pos;
    D_80180548.to = pos + 1;
    D_80180548.arg = 0;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    D_80180548.flags = flags | 0x1000001;
    D_80180548.count = arg4;
    D_80180548.left = arg5;
    D_80180548.frames = arg5;
    D_80180548.arg2 = arg6;
    return func_8017C070( ctx, unit, unit );
}

/*
================
func_8017CA40

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x2000), then spawns effect 0x387
from unit's place (plus its offset and muzzlePos) to target's place plus its offset
================
*/
void func_8017CA40( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    pos[0].vx += muzzlePos.vx;
    pos[0].vy += muzzlePos.vy;
    pos[0].vz += muzzlePos.vz;
    pos[1] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( target ) );
    func_8017C610( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180548.flags = 0x9000201;
    D_80180548.kind = 0x387;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x60;
    D_80180548.count = 1;
    D_80180548.records = 1;
    D_80180548.left = 0x10;
    D_80180548.frames = 0x10;
    D_80180548.arg = 0x7F;
    D_80180548.arg2 = 5;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    D_80180548.from = &pos[0];
    D_80180548.to = &pos[1];
    func_8017C070( ctx, unit, target );
}

/*
================
func_8017CC10
================
*/
void func_8017CC10( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
}

/*
================
func_8017CC70

Shows Btl_StartPlainEffect's kind 4, 0x49 for 0x46 frames at unit's place plus its offset and
muzzlePos
================
*/
void func_8017CC70( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entry;
    // EU (cdk) keeps the same 0x20 above entry (make eucheck: source); func_8017CA40 and
    // func_8017CD4C use their pos[2]. R36: declared, unused
    VECTOR                  pos[2];

    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vx += muzzlePos.vx;
    entry.move.from.vy += muzzlePos.vy;
    entry.move.from.vz += muzzlePos.vz;
    Btl_StartPlainEffect( ctx, 4, 0x49, entry.move.from, 0x46 );
}

/*
================
func_8017CD4C

Command callback: white colour matrix, light vectors D_801804D0 (0x1000, 0x1000, 0x2000), then
spawns effect 0x387
from unit's place (plus its offset and muzzlePos) to target's place plus its offset
================
*/
void func_8017CD4C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    pos[0].vx += muzzlePos.vx;
    pos[0].vy += muzzlePos.vy;
    pos[0].vz += muzzlePos.vz;
    pos[1] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( target ) );
    func_8017C598( 0, 0, 0 );
    func_8017C610( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180548.flags = 0x4B000041;
    D_80180548.kind = 0x387;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x56;
    D_80180548.count = 0xE;
    D_80180548.records = 1;
    D_80180548.left = 5;
    D_80180548.frames = 9;
    D_80180548.arg = 0;
    D_80180548.arg2 = 3;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    D_80180548.from = &pos[0];
    D_80180548.to = &pos[1];
    func_8017C070( ctx, unit, target );
}

/*
================
func_8017CF30

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x2000), then spawns effect 0x387
from unit's place (plus its offset and muzzlePos) to target's place plus its offset, its unk_C
arg3 and unk_B arg3 * 5
================
*/
void func_8017CF30( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    s32 arg3 )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    pos[0].vx += muzzlePos.vx;
    pos[0].vy += muzzlePos.vy;
    pos[0].vz += muzzlePos.vz;
    pos[1] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( target ) );
    func_8017C610( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180548.flags = 0x9000001;
    D_80180548.kind = 0x387;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x60;
    D_80180548.count = 1;
    D_80180548.records = 1;
    D_80180548.left = 0x10;
    D_80180548.frames = 0x10;
    D_80180548.arg = arg3;
    D_80180548.arg2 = 4;
    D_80180548.timer = arg3 * 5;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    D_80180548.from = &pos[0];
    D_80180548.to = &pos[1];
    func_8017C070( ctx, unit, target );
}

/*
================
func_8017D110

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x1000), then spawns effect 0x387
from unit to target
================
*/
void func_8017D110( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C610( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180548.flags = 0xC000201;
    D_80180548.kind = 0x387;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x66;
    D_80180548.count = 2;
    D_80180548.records = 1;
    D_80180548.left = 0x10;
    D_80180548.frames = 0x10;
    D_80180548.arg = 0x5E;
    D_80180548.arg2 = 1;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    func_8017C070( ctx, unit, target );
}

/*
================
func_8017D204

Command callback: light vectors D_801804D0 (0x1000, 0x1000, 0x1000), then spawns effect 0x387
on unit
================
*/
void func_8017D204( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C610( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180548.flags = 0xC000201;
    D_80180548.kind = 0x387;
    D_80180548.entryFlags = 2;
    D_80180548.unk_7 = 0x66;
    D_80180548.count = 2;
    D_80180548.records = 1;
    D_80180548.left = 0x20;
    D_80180548.frames = 0x20;
    D_80180548.arg = 0x5E;
    D_80180548.arg2 = 2;
    D_80180548.timer = 0;
    D_80180548.fromLift = 0;
    D_80180548.toLift = 0;
    func_8017C070( ctx, unit, unit );
}

/*
================
func_8017D2EC

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017D2EC( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017D4B0

func_8017D2EC with the pitch the other way
================
*/
void func_8017D4B0( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017D674

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 4 or 1 (by mode) further on to the start point unk_1C.
================
*/
void func_8017D674( btlEffectEntry_t *entry, VECTOR pos, s32 mode )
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

/*
================
func_8017D7F0

Effect handler. Step 1, after the record's delay: the record moves on, and each entry with an
object turns on its model (Btl_SetModel, flags 0x1, 0x4, 0x20, the colour of the record's
btlEffectArgs word unk_C, scale 0x600), scatters its move around its place (func_8017D674, mode
bit 0x20 of the btlEffectArgs flags unk_8) and, with flag 0x10, makes the start its end and the
end its start, each height the lower or (flag 0x8) the higher of the two, or with flag 0x8 alone
swaps start and end; then 20 frames for the move and the record's timer. Step 2: each entry
steps and places its move and turns its model; once the timer is out the models are dropped.
The record ends when no model is left, and takes one from btlEffectsLeft
================
*/
void func_8017D7F0( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  pos;
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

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
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                model->flags |= 0x4;
                model->flags |= 0x20;
                model->unk_2 = btlEffectArgs[rec - btlEffects].arg;
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x600;
                func_8017D674( entry, entry->move.pos,
                               ( btlEffectArgs[rec - btlEffects].flags & 0x20 ) != 0 );
                if ( btlEffectArgs[rec - btlEffects].flags & 0x10 ) {
                    entry->move.pos = entry->move.from;
                    entry->move.from = entry->move.to;
                    if ( btlEffectArgs[rec - btlEffects].flags & 0x8 ) {
                        entry->move.from.vy = MIN( entry->move.pos.vy, entry->move.to.vy );
                        entry->move.to.vy = MAX( entry->move.pos.vy, entry->move.to.vy );
                    } else {
                        entry->move.from.vy = MAX( entry->move.pos.vy, entry->move.to.vy );
                        entry->move.to.vy = MIN( entry->move.pos.vy, entry->move.to.vy );
                    }
                } else if ( btlEffectArgs[rec - btlEffects].flags & 0x8 ) {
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
func_8017DCDC

Effect handler. Step 1, after the record's delay: with flag 0x4 colours the unit's object
(Btl_SetObjLight, D_801804A8, D_801804C8); each entry with an object turns on its model
(Btl_SetModel, flag 0x1 sets its bit 0x1), the first sets the colour D_801804CC to the
record's btlEffectArgs word unk_10 in red, and the last moves the record on; with flag 0x2 the
screen fades from grey, the light goes to D_801804CC and the camera looks at the last entry.
Step 2: each entry places its model; on the first the colour's nonzero parts below 0x80 grow by
unk_10; once btlEffectsLeft is down to 1 the models are dropped, the record ends and the colours
go back
cdef01 func_8017DBC8 is the same function
================
*/
void func_8017DCDC( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 16 bytes below model (make eucheck: the frame matches EU's with it; the
    // rest of the US gap is 2.7.2's own); a VECTOR, as the place its sibling func_8017D7F0
    // copies. R36: declared, unused
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     live;
    s32                     n = rec - btlEffects;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    s32                     flags = btlEffectArgs[n].flags;
    s32                     step = btlEffectArgs[n].arg2;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;

    move = NULL;
    switch ( rec->step ) {
    case 1:
        if ( rec->timer != 0 ) {
            rec->timer--;
            break;
        }
        entry = rec->entries;
        if ( flags & 0x4 ) {
            Btl_SetObjLight( Btl_GetUnitObj( unit ), D_801804A8, D_801804C8 );
        }
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                if ( flags & 0x1 ) {
                    model->flags |= 0x1;
                }
                if ( i == 0 ) {
                    D_801804CC.r = step;
                    D_801804CC.g = 0;
                    D_801804CC.b = 0;
                }
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
            }
        }
        if ( ( flags & 0x2 ) && move != NULL ) {
            Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
            Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
            Btl_SetLightColor( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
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
                    if ( D_801804CC.r != 0 && D_801804CC.r < 0x80 ) {
                        D_801804CC.r += step;
                    }
                    if ( D_801804CC.g != 0 && D_801804CC.g < 0x80 ) {
                        D_801804CC.g += step;
                    }
                    if ( D_801804CC.b != 0 && D_801804CC.b < 0x80 ) {
                        D_801804CC.b += step;
                    }
                }
                if ( btlEffectsLeft == 1 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( ( flags & 0x2 ) && move != NULL ) {
            Btl_SetLightColor( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
            Btl_PlaceLight( ctx, move->pos );
        }
        if ( btlEffectsLeft == 1 ) {
            btlEffectsLeft--;
            rec->step = 0;
            if ( ( flags & 0x2 ) && move != NULL ) {
                Btl_ReturnLightColor( ctx, 0x20, 6 );
                Btl_ReturnLight( ctx, 0x20 );
                Btl_ReturnFieldColor( ctx, 0x20 );
            }
            if ( flags & 0x4 ) {
                Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
            }
        }
        break;
    }
}

/*
================
func_8017E1FC

Sets the entry's move to start at its place (with bit 0x40000 of the record's btlEffectArgs word
unk_8, at the unit's place) and end moved by the record's btlEffectArgs flags (unk_10), as cdef02's
func_8017E32C; with bit 0x200000 a y distance below 0 moves the start along and the end twice
as far, and one above 0 moves the end the other way. Returns 1
================
*/
s32 func_8017E1FC( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry,
                   s32 i )
{
    s32 n = rec - btlEffects;
    s32 flags = btlEffectArgs[n].arg2;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    s32 nx;
    s32 ny;
    s32 nz;
    s32 d;

    if ( btlEffectArgs[n].flags & 0x40000 ) {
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
func_8017E4E0

Effect handler. Step 1, after the record's delay: shows each entry's object, its frames left
its count plus its index, and the last entry moves the record on. Step 2: each entry counts
down; once under its count it shows its object (and runs func_8017E1FC) on the first frame,
moves (func_8017C6DC) and places it, and drops it when its frames or the object's unk_66 run
out. The record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017E4E0( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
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
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                        func_8017E1FC( ctx, rec, entry, i );
                    }
                    func_8017C6DC( move );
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

/*
================
func_8017E758

Entry step: at step 1 places the model (func_8017D2EC, half a turn), white, in a random one of
eight colour slots (flags 0x4, 0x8), and the last entry sets bit 0x80 of the record's flags
and moves the record on; at step 2 drops the entry and shows Btl_StartPlainEffect's kind 0, 0x50 at
its place, every fourth entry runs Btl_FlinchTargetBy on target, the first colours target's
Btl_GetUnitObj object (D_801804A8, D_801804C8) and the last drops that colour. Returns 1 while
the entry lives
================
*/
s32 func_8017E758( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 *flags = &btlEffectArgs[n].flags;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        func_8017D2EC( entry, model, 0, 0x800, 0 );
        model->unk_2 = rand() % 8;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->flags |= 0xC;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
            Btl_SetObjLight( Btl_GetUnitObj( target ), D_801804A8, D_801804C8 );
        } else if ( i == rec->count - 1 ) {
            Btl_ClearObjLight( Btl_GetUnitObj( target ) );
        }
        break;
    }
    return live;
}

/*
================
func_8017E9D8
================
*/
void func_8017E9D8( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        func_8017C6DC( move );
        model->view.rot.vz += 0x100;
    }
}

/*
================
func_8017EA28

Entry step: at step 1 the last entry sets bit 0x80 of the record's flags and moves the record
on; at step 2 drops the entry, plays sound 9, runs Btl_FlinchTargetBy on target from unit and
Btl_StartBurst's hit on target, and the last entry moves the record on. Returns 1 while the
entry lives (nothing for other steps)
================
*/
s32 func_8017EA28( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
            *flags |= 0x80;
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
func_8017EB90

Entry step: at step 2 moves the entry, places its model, sways it along the sine of its frames
left (by the record's btlEffectArgs word unk_C, scaled from D_80180508 and D_80180520), turns it
0x100 and on even frames shows Btl_StartPlainEffect's kind 0, 0x7F at its place
================
*/
void func_8017EB90( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                    btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = btlEffectArgs[rec - btlEffects].arg;

    if ( rec->step - 1 == 1 ) {
        func_8017C6DC( move );
        func_8017D4B0( entry, model, 0, 0, 0 );
        move->pos.vx += rsin( move->left << 7 ) * D_80180508[n] / 4096 << 8;
        move->pos.vy -= rsin( move->left << 7 ) * D_80180520[n] / 4096 << 8;
        model->view.rot.vz += 0x100;
        if ( !( move->left & 1 ) ) {
            Btl_StartPlainEffect( ctx, 0, 0x7F, move->pos, 0x7D00 );
        }
    }
}

/*
================
func_8017ED20

Entry step for a two-entry swing between unit and target (dx, dy: target's Btl_GetUnitRadius and
Btl_GetUnitHeight offsets), white in colour slot 7 (flags 0x4, 0x8). Step 1 starts each entry at
unit's place plus its offset over 8 frames; step 2 moves it to unit's side (+/- unit's
Btl_GetUnitRadius, raised by its Btl_GetUnitHeight) over 32 frames; step 3 aims at target's side
over 16 frames (21, 24 frames left); steps 4 to 6 swing between target's sides crosswise in 13-frame
legs, step 4 and step 6 with sound 0x1E and Btl_FlinchTargetBy on target, setting bit 0x400 of the
record's flags (step 5 clears it), and step 6 goes back to step 4 while Btl_ArmChance hits and
D_8012D860[0] (counted up) is below 9; step 7 returns to unit's side; step 8 starts again from
unit's place (8 or 11 frames left); step 9 drops the entry. The last entry moves the record on
(steps 1 and 8 also set bit 0x80 of the flags, step 3 clears it). The model is placed half a turn
round (func_8017D2EC) every frame. Returns 1 while the entry lives
================
*/
s32 func_8017ED20( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = 7;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->flags |= 0xC;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
            *flags &= ~0x80;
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
            *flags |= 0x400;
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
            *flags &= ~0x400;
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
            *flags |= 0x400;
            if ( Btl_ArmChance( ctx, 100, 50 ) && D_8012D860[0] < 9 ) {
                D_8012D860[0]++;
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
            *flags &= ~0x400;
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
            *flags |= 0x80;
            rec->step++;
        }
        break;
    case 9:
        entry->flags &= ~0x1;
        model->used = 0;
        live = 0;
        break;
    }
    func_8017D2EC( entry, model, 0x800, 0x800, 0 );
    return live;
}

/*
================
func_8017F4D8

Entry step: sways the entry about its end unk_C by unit's height (Btl_GetUnitHeight) along its
frames left: at step 2 x by the cosine (the other way for entries after the first), y against
the cosine and z against the sine; at step 3 only y, by the sine times 10; at step 9 x by the
sine (the other way after the first), y against the sine and z against the cosine
================
*/
void func_8017F4D8( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                    btlModel_t *model )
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
func_8017F7A0

Entry step: at step 1 places the entry at unit's place plus its Btl_GetUnitAim offset as a
0x20-frame move, and the last entry sets bit 0x80 of the record's flags and moves the record
on; at step 2 drops the entry. Then, at any step, moves the entry's start to where it is and
turns its model (func_8017D2EC, 0x800, 0x800, 0). Returns 1 while the entry lives (nothing for
other steps)
================
*/
s32 func_8017F7A0( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
            *flags |= 0x80;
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
    func_8017D2EC( entry, model, 0x800, 0x800, 0 );
    return live;
}

/*
================
func_8017F940

Entry step: at step 2 sways the entry about its end unk_C on a circle of radius unit's height
(Btl_GetUnitHeight): x by the sine of its frames left (the other way for entries after the first),
y by the sine two frames on, z by the cosine. Then, at any step, moves the entry's start to
where it is and turns its model (func_8017D2EC, 0x800, 0x800, 0)
================
*/
void func_8017F940( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                    btlModel_t *model )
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
    func_8017D2EC( entry, model, 0x800, 0x800, 0 );
}

/*
================
func_8017FAF4

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0-5; mode 5 places its model with func_8017D4B0 and sets bit 0x80 of the record's
flags at the last entry, and ends like mode 0), func_8017C6DC as the plain step and the light
D_801804CC
================
*/
void func_8017FAF4( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_8018056C++;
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
            Btl_SetModel( entry->unk_2, entry->unk_1 );
            move = &entry->move;
            switch ( mode ) {
            case 0:
                func_8017D2EC( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                break;
            case 1:
                live += func_8017ED20( ctx, rec, i, entry, model );
                break;
            case 2:
                live += func_8017F7A0( ctx, rec, i, entry, model );
                break;
            case 3:
                live += func_8017E758( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017EA28( ctx, rec, i, entry, model );
                break;
            case 5:
                func_8017D4B0( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    btlEffectArgs[rec - btlEffects].flags |= 0x80;
                    rec->step++;
                }
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 && !( flags & 0x1000 ) ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_801804CC.r < 0x80 ) {
                            D_801804CC.r += 8;
                        }
                    } else {
                        if ( D_801804CC.r ) {
                            D_801804CC.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_801804CC.g < 0x80 ) {
                            D_801804CC.g += 8;
                        }
                    } else {
                        if ( D_801804CC.g ) {
                            D_801804CC.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_801804CC.b < 0x80 ) {
                            D_801804CC.b += 8;
                        }
                    } else {
                        if ( D_801804CC.b ) {
                            D_801804CC.b -= 8;
                        }
                    }
                } else {
                    D_801804CC.r = D_801804CC.g = D_801804CC.b = 0x20;
                }
                Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                Btl_SetLightColor( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
                Btl_StopLight( ctx );
                Btl_PlaceLight( ctx, move->pos );
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        } else if ( flags & 0x800 ) {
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
            if ( flags & 0x1 ) {
                model->flags |= 0x1;
            }
            if ( flags & 0x80 ) {
                switch ( mode ) {
                case 0:
                    break;
                case 1:
                    func_8017F4D8( rec, i, entry, model );
                    break;
                case 2:
                    func_8017F940( rec, i, entry, model );
                    break;
                case 3:
                    func_8017E9D8( rec, i, entry, model );
                    break;
                case 4:
                    func_8017EB90( ctx, rec, i, entry, model );
                    break;
                case 5:
                    func_8017C6DC( move );
                    func_8017D4B0( entry, model, 0, 0, 0 );
                    break;
                }
            } else {
                func_8017C6DC( move );
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( flags & 0x200 ) {
                Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos, 0x7D00 );
            }
            if ( ( flags & 0x400 ) && move->left == 3 ) {
                Btl_StartPlainEffect( ctx, 0, 0x50, move->pos, 0x7D00 );
            }
            if ( move->left > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case 1:
                    live += func_8017ED20( ctx, rec, i, entry, model );
                    break;
                case 2:
                    live += func_8017F7A0( ctx, rec, i, entry, model );
                    break;
                case 3:
                    live += func_8017E758( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017EA28( ctx, rec, i, entry, model );
                    break;
                case 0:
                case 5:
                    entry->flags &= ~0x1;
                    model->used = 0;
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_801804CC.r < 0x80 ) {
                            D_801804CC.r += 8;
                        }
                    } else {
                        if ( D_801804CC.r ) {
                            D_801804CC.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_801804CC.g < 0x80 ) {
                            D_801804CC.g += 8;
                        }
                    } else {
                        if ( D_801804CC.g ) {
                            D_801804CC.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_801804CC.b < 0x80 ) {
                            D_801804CC.b += 8;
                        }
                    } else {
                        if ( D_801804CC.b ) {
                            D_801804CC.b -= 8;
                        }
                    }
                }
                Btl_SetLightColor( ctx, D_801804CC.r, D_801804CC.g, D_801804CC.b, 0, 0, 4 );
                Btl_PlaceLight( ctx, move->pos );
            }
        }
        if ( !live ) {
            if ( flags & 0x800 ) {
                Btl_StepLineRing( 2 );
            }
            if ( ( flags & 0x2002 ) == 0x2 ) {
                Btl_ReturnLightColor( ctx, 0x20, 6 );
                Btl_ReturnLight( ctx, 0x20 );
                Btl_ReturnFieldColor( ctx, 0x20 );
            }
            rec->step = 0;
            btlEffectsLeft--;
        } else if ( flags & 0x800 ) {
            Btl_StepLineRing( 1 );
        }
    }
}

