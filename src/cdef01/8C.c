// 8C.c -- BIN\CDEF.BIN entry 1, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef01/8C.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C08C

The spawner: starts D_80180CE8.records effect records of kind `kind`, each of `count` entries
(entryFlags, unk_7) moving from unit's place to target's (plus their offsets and, with
SPAWNF_LIFT_FROM / SPAWNF_LIFT_TO, fromLift / toLift times their heights), or with SPAWNF_POINTS
from *from to *to; SPAWNF_SCATTER scatters the end, SPAWNF_STAGGER staggers the frames left
(frames + left * i + a random part); each record's timer is `timer` (times the entry count with
SPAWNF_TIMER_STEP), its btlEffectArgs record gets unit, target, flags, arg and arg2, and
SPAWNF_TURN / SPAWNF_SCALE set its models' turn and scale (the overlay's rotation and scale
vectors). Returns 0 if a record could not be started, else 1
================
*/
s32 func_8017C08C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlEffect_t             *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80180CE8.count; i++ ) {
        entries[i].flags = D_80180CE8.entryFlags;
        entries[i].unk_1 = D_80180CE8.unk_7;
        if ( !( D_80180CE8.flags & SPAWNF_POINTS ) ) {
            entries[i].move.from = Btl_GetUnitMove( unit )->pos;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            if ( D_80180CE8.flags & SPAWNF_LIFT_FROM ) {
                entries[i].move.from.vy += Btl_GetUnitHeight( unit ) * D_80180CE8.fromLift;
            }
            if ( D_80180CE8.flags & SPAWNF_LIFT_TO ) {
                entries[i].move.to.vy += Btl_GetUnitHeight( target ) * D_80180CE8.toLift;
            }
        } else {
            entries[i].move.from = *D_80180CE8.from;
            entries[i].move.to = *D_80180CE8.to;
            entries[i].move.pos = *D_80180CE8.from;
        }
        if ( D_80180CE8.flags & SPAWNF_SCATTER ) {
            entries[i].move.to.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].move.to.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80180CE8.flags & SPAWNF_STAGGER ) {
            entries[i].move.left = D_80180CE8.frames + D_80180CE8.left * i +
                                 rand() % ( D_80180CE8.left >> 2 );
        } else {
            entries[i].move.left = D_80180CE8.left;
        }
        entries[i].move.frames = D_80180CE8.frames;
        entries[i].move.ease = D_80180CE8.ease;
    }
    for ( j = 0; j < D_80180CE8.records; j++ ) {
        id = Btl_StartUpperEffect( ctx, D_80180CE8.kind, D_80180CE8.count, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            if ( D_80180CE8.flags & SPAWNF_TIMER_STEP ) {
                effect->timer = D_80180CE8.timer * i;
            } else {
                effect->timer = D_80180CE8.timer;
            }
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].flags = D_80180CE8.flags;
            btlEffectArgs[id].arg = D_80180CE8.arg;
            btlEffectArgs[id].arg2 = D_80180CE8.arg2;
            entry = effect->entries;
            if ( D_80180CE8.flags & ( SPAWNF_TURN | SPAWNF_SCALE ) ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->count; j++, entry++ ) {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        if ( D_80180CE8.flags & SPAWNF_TURN ) {
                            model->view.rot.vx = D_80180CA4.vx;
                            model->view.rot.vy = D_80180CA4.vy;
                            model->view.rot.vz = D_80180CA4.vz;
                        }
                        if ( D_80180CE8.flags & SPAWNF_SCALE ) {
                            model->view.scale.vx = D_80180C94.vx;
                            model->view.scale.vy = D_80180C94.vy;
                            model->view.scale.vz = D_80180C94.vz;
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
func_8017C5B4

Sets the colour matrix D_80180C68: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C5B4( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_80180C68.m[0][0] = D_80180C68.m[1][1] = D_80180C68.m[2][2] = ONE;
        D_80180C68.m[1][0] = D_80180C68.m[2][0] = 0;
    } else {
        D_80180C68.m[1][1] = D_80180C68.m[2][2] = 0;
        D_80180C68.m[0][0] = r;
        D_80180C68.m[1][0] = g;
        D_80180C68.m[2][0] = b;
    }
}

/*
================
func_8017C62C
================
*/
void func_8017C62C( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180C94.vx = arg0;
    D_80180C94.vy = arg1;
    D_80180C94.vz = arg2;
    D_80180C9C.vx = arg3;
    D_80180C9C.vy = arg4;
    D_80180C9C.vz = arg5;
}

/*
================
func_8017C66C
================
*/
void func_8017C66C( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180CA4.vx = arg0;
    D_80180CA4.vy = arg1;
    D_80180CA4.vz = arg2;
    D_80180CAC.vx = arg3;
    D_80180CAC.vy = arg4;
    D_80180CAC.vz = arg5;
}

/*
================
func_8017C6AC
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
func_8017C6F8

Places a move between its start unk_1C and its end unk_C, by the frames left: what
Btl_StepMove (55710) does, without the step
================
*/
void func_8017C6F8( btlMove_t *move )
{
    move->pos.vx = move->to.vx + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz + ( move->from.vz - move->to.vz ) * move->left / move->frames;
}

/*
================
func_8017C7F8

Spawns effect 0x578 on who: a unit, or with SPAWNF_POINTS two VECTORs (from, to); cdef00's
func_8017C7DC is the same function
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017C7F8( btlCtx_t *ctx, void *who, s32 arg2, s32 flags )
{
    btlUnit_t *target;
    VECTOR           *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        D_80180CE8.from = &pos[0];
        D_80180CE8.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180CE8.flags = flags | 1;
    D_80180CE8.kind = 0x578;
    D_80180CE8.entryFlags = 2;
    D_80180CE8.unk_7 = 0x50;
    D_80180CE8.arg = arg2;
    D_80180CE8.count = 0x10;
    D_80180CE8.records = 0x10;
    D_80180CE8.left = 0;
    D_80180CE8.frames = 0;
    D_80180CE8.arg2 = 0;
    D_80180CE8.timer = 0;
    D_80180CE8.fromLift = 0;
    D_80180CE8.toLift = 0;
    func_8017C08C( ctx, target, target );
}

/*
================
func_8017C8C8

Spawns effect 0x579 on who, as func_8017C7F8; cdef00's func_8017C8AC is the same function
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017C8C8( btlCtx_t *ctx, void *who, s32 flags, s32 arg3, s32 arg4 )
{
    btlUnit_t *target;
    VECTOR           *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        D_80180CE8.from = &pos[0];
        D_80180CE8.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180CE8.flags = flags;
    D_80180CE8.kind = 0x579;
    D_80180CE8.entryFlags = 2;
    D_80180CE8.unk_7 = 0x5F;
    D_80180CE8.count = 1;
    D_80180CE8.records = 1;
    D_80180CE8.left = 0x20;
    D_80180CE8.frames = 0x20;
    D_80180CE8.arg = arg3;
    D_80180CE8.arg2 = arg4;
    D_80180CE8.timer = 0;
    D_80180CE8.fromLift = 0;
    D_80180CE8.toLift = 0;
    func_8017C08C( ctx, target, target );
}

/*
================
func_8017C99C

Spawns effect 0x57A from pos[0] to pos[1]; cdef00's func_8017C980 is the same function
================
*/
s32 func_8017C99C( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 flags )
{
    D_80180CE8.kind = 0x57A;
    D_80180CE8.entryFlags = 0;
    D_80180CE8.unk_7 = arg3;
    D_80180CE8.records = 1;
    D_80180CE8.from = pos;
    D_80180CE8.to = pos + 1;
    D_80180CE8.arg = 0;
    D_80180CE8.timer = 0;
    D_80180CE8.fromLift = 0;
    D_80180CE8.toLift = 0;
    D_80180CE8.flags = flags | 0x1000001;
    D_80180CE8.count = arg4;
    D_80180CE8.left = arg5;
    D_80180CE8.frames = arg5;
    D_80180CE8.arg2 = arg6;
    return func_8017C08C( ctx, unit, unit );
}

/*
================
func_8017CA5C

Command callback: light vectors D_80180C94 (0x1000, 0x1000, 0x2000), then effect 0x57B from
unit's place plus its offset (raised by 0x13600, 0x2800 further in z) to the ground at the
place Btl_GetTargetPos gives for unit's command target; unk_C 0x50 for a kind-4 command, else
0x7A, and for other kinds a fade of the context's colour to black over 0x20 frames. The
offset is the SDK's applyVector: retail loads vx and stores it back with its zero added
================
*/
void func_8017CA5C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    applyVector( &pos[0], 0, -0x13600, 0x2800, += );
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &pos[1] );
    pos[1].vy = 0;
    func_8017C62C( 0x1000, 0x1000, 0x2000, 0, 0, 0 );
    D_80180CE8.flags = 0xD000201;
    D_80180CE8.kind = 0x57B;
    D_80180CE8.entryFlags = 2;
    D_80180CE8.unk_7 = 0x60;
    D_80180CE8.count = 1;
    D_80180CE8.records = 1;
    D_80180CE8.left = 0x10;
    D_80180CE8.frames = 0x10;
    D_80180CE8.arg = ( unit->cmd->action == 4 ) ? 0x50 : 0x7A;
    D_80180CE8.arg2 = 1;
    D_80180CE8.timer = 0;
    D_80180CE8.fromLift = 0;
    D_80180CE8.toLift = 0;
    D_80180CE8.from = &pos[0];
    D_80180CE8.to = &pos[1];
    func_8017C08C( ctx, unit, target );
    if ( unit->cmd->action != 4 ) {
        Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
    }
}

/*
================
func_8017CC50

Follow-up of a kind-4 command: at the place Btl_GetTargetPos gives for unit's command target, on
the ground, effect 0x384 (func_8017C8C8, from that place to itself), then light vectors
D_80180C94 (0x1000, 0x1000, 0x1000) and effect 0x57B from unit to target
================
*/
void func_8017CC50( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &pos[0] );
    pos[0].vy = 0;
    pos[1] = pos[0];
    func_8017C8C8( ctx, pos, 0x1000002, 0, 8 );
    func_8017C62C( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180CE8.flags = 0xD000041;
    D_80180CE8.kind = 0x57B;
    D_80180CE8.entryFlags = 2;
    D_80180CE8.unk_7 = 0x51;
    D_80180CE8.count = 1;
    D_80180CE8.records = 1;
    D_80180CE8.left = 0x10;
    D_80180CE8.frames = 0x10;
    D_80180CE8.arg = 0x50;
    D_80180CE8.arg2 = 2;
    D_80180CE8.timer = 0;
    D_80180CE8.fromLift = 0;
    D_80180CE8.toLift = 0;
    D_80180CE8.from = &pos[0];
    D_80180CE8.to = &pos[1];
    func_8017C08C( ctx, unit, target );
}

/*
================
func_8017CDC0
================
*/
void func_8017CDC0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
}

/*
================
func_8017CE20

Command callback: func_8017C99C from unit's place (pos[0]); pos[1], its "to", is never set
================
*/
void func_8017CE20( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    func_8017C99C( ctx, unit, pos, 0x50, 0x10, 0x20, 0x20411B, 0x40000 );
}

/*
================
func_8017CEB0

Command callback: light 0 at (0x1000, 0, 0), effect 0x579 on target, light vectors D_80180C94
(0x4000, 0x1000, 0x1000), then spawns effect 0x57B from unit to target
================
*/
void func_8017CEB0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C5B4( 0x1000, 0, 0 );
    func_8017C8C8( ctx, target, 6, 0, 8 );
    func_8017C62C( 0x4000, 0x1000, 0x1000, 0, 0, 0 );
    D_80180CE8.flags = 0xC000001;
    D_80180CE8.kind = 0x57B;
    D_80180CE8.entryFlags = 2;
    D_80180CE8.unk_7 = 0x4F;
    D_80180CE8.count = 0x10;
    D_80180CE8.records = 1;
    D_80180CE8.left = 0x40;
    D_80180CE8.frames = 0x40;
    D_80180CE8.arg = 0;
    D_80180CE8.arg2 = 3;
    D_80180CE8.timer = 0;
    D_80180CE8.fromLift = 0;
    D_80180CE8.toLift = 0;
    func_8017C08C( ctx, unit, target );
}

/*
================
func_8017CFD0

Command callback: func_8017C99C from unit's place (pos[0]); pos[1], its "to", is never set
================
*/
void func_8017CFD0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0] = Btl_GetUnitMove( unit )->pos;
    func_8017C99C( ctx, unit, pos, 0x50, 0x10, 0x20, 0x5212, 0x40000 );
}

/*
================
func_8017D05C

Starts effect 0x57C from unit's place plus its offset to (0, -0xFA00, 0): two entries, the
first of kind 0x60, the second of kind 0x4F; sound 0x1A
================
*/
s32 func_8017D05C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[2];
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].unk_1 = 0x60;
        } else {
            entries[i].flags = 2;
            entries[i].unk_1 = 0x4F;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.to.vx = 0;
        entries[i].move.to.vy = -0xFA00;
        entries[i].move.to.vz = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0x57C, 2, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Snd_Play( 0x1A );
    return 0;
}

/*
================
func_8017D178

Command callback
================
*/
void func_8017D178( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, unit, 0x10, 1, 5, 0x50, 0x50 );
}

/*
================
func_8017D1D8

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017D1D8( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017D39C

func_8017D1D8 with the pitch the other way
================
*/
void func_8017D39C( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017D560

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 4 or 1 (by mode) further on to the start point unk_1C.
================
*/
void func_8017D560( btlEffectEntry_t *entry, VECTOR pos, s32 mode )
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
func_8017D6DC

Effect handler. Step 1, after the record's delay: the record moves on, and each entry with an
object turns on its model (Btl_SetModel, flags 0x1, 0x4, 0x20, the colour of the record's
btlEffectArgs word unk_C, scale 0x600), scatters its move around its place (func_8017D560, mode
bit 0x20 of the btlEffectArgs flags unk_8) and, with flag 0x10, makes the start its end and the
end its start, each height the lower or (flag 0x8) the higher of the two, or with flag 0x8 alone
swaps start and end; then 20 frames for the move and the record's timer. Step 2: each entry
steps and places its move and turns its model; once the timer is out the models are dropped.
The record ends when no model is left, and takes one from btlEffectsLeft
================
*/
void func_8017D6DC( btlCtx_t *ctx, btlEffect_t *rec )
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
                func_8017D560( entry, entry->move.pos,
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
func_8017DBC8

Effect handler. Step 1, after the record's delay: with flag 0x4 colours the unit's object
(Btl_SetObjLight, D_80180C68, D_80180C8C); each entry with an object turns on its model
(Btl_SetModel, flag 0x1 sets its bit 0x1), the first sets the colour D_80180C90 to the
record's btlEffectArgs word unk_10 in red, and the last moves the record on; with flag 0x2 the
screen fades from grey, the light goes to D_80180C90 and the camera looks at the last entry.
Step 2: each entry places its model; on the first the colour's nonzero parts below 0x80 grow by
unk_10; once btlEffectsLeft is down to 1 the models are dropped, the record ends and the colours
go back
cdef01 func_8017DBC8 is the same function
================
*/
void func_8017DBC8( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 16 bytes below model (make eucheck: the frame matches EU's with it; the
    // rest of the US gap is 2.7.2's own); a VECTOR, as the place its sibling func_8017D6DC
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
            Btl_SetObjLight( Btl_GetUnitObj( unit ), D_80180C68, D_80180C8C );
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
                    D_80180C90.r = step;
                    D_80180C90.g = 0;
                    D_80180C90.b = 0;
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
            Btl_SetLightColor( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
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
                    if ( D_80180C90.r != 0 && D_80180C90.r < 0x80 ) {
                        D_80180C90.r += step;
                    }
                    if ( D_80180C90.g != 0 && D_80180C90.g < 0x80 ) {
                        D_80180C90.g += step;
                    }
                    if ( D_80180C90.b != 0 && D_80180C90.b < 0x80 ) {
                        D_80180C90.b += step;
                    }
                }
                if ( btlEffectsLeft == 1 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( ( flags & 0x2 ) && move != NULL ) {
            Btl_SetLightColor( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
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
func_8017E0E8

Sets the entry's move to start at its place (with bit 0x40000 of the record's btlEffectArgs word
unk_8, at the unit's place) and end moved by the record's btlEffectArgs flags (unk_10), as cdef02's
func_8017E32C; with bit 0x200000 a y distance below 0 moves the start along and the end twice
as far, and one above 0 moves the end the other way. Returns 1
================
*/
s32 func_8017E0E8( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry,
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
func_8017E3CC

Effect handler: waits out the record's timer, then shows the obj of each entry in use (0)
after a delay of its frames plus i, and moves the record on with the last one. After that it
counts each entry's frames down: once they are below the move's frames it steps the move
(func_8017C6F8), showing the obj (1) and setting the move (func_8017E0E8) on the first of
them, until the frames or the obj run out. With bit 0x80000 of the record's btlEffectArgs flags
an entry that runs out starts over, up to rec->unk_4 * 12 times in all (D_80180D10); the record
ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017E3CC( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     flags = btlEffectArgs[rec - btlEffects].flags;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        entry = rec->entries;
        live = 0;
        D_80180D10 = 0;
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
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                        func_8017E0E8( ctx, rec, entry, i );
                    }
                    func_8017C6F8( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->flags ) {
                        if ( move->left <= 0 || !obj->anim.shown ) {
                            if ( ( flags & 0x80000 ) && rec->count * 12 >= D_80180D10 ) {
                                live++;
                                D_80180D10++;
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

/*
================
func_8017E6D0

Entry step: at step 1 places the model, and the last entry moves the record on; at step 2 runs
the follow-up callback (func_8017CC50 when the unit's command is of kind 4, else
func_80180490) and drops the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017E6D0( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 live;

    switch ( rec->step ) {
    case 1:
        live = 1;
        func_8017D39C( entry, model, 0, 0, 0 );
        if ( i == rec->count - 1 ) {
            rec->step++;
        }
        break;
    case 2:
        if ( unit->cmd->action == 4 ) {
            func_8017CC50( ctx, unit, target );
        } else {
            func_80180490( ctx, unit, target );
        }
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        break;
    }
    return live;
}

INCLUDE_ASM("asm/cdef01/nonmatchings/8C", func_8017E80C);
#ifdef NON_MATCHING
/*
================
func_8017E80C

Entry step: at step 1 gives the entry 32 frames, colour slot 5 and model flags 0x4, 0x8, and
the last entry sets bit 0x80 of the record's flags and moves the record on; at step 3 (32
frames) the last entry runs Btl_FlinchTargetBy from the unit on every unit of its target group and
spawns effects 0x51 and 0x50 (func_8017C99C) at the entry's start until one fails or 16 pairs
are out; steps 2 and 4 give 8 frames; step 5 drops the entry. Returns 1 while the entry lives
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
s32 func_8017E80C( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
{
    s32                     n = rec - btlEffects;
    btlMove_t        *move = &entry->move;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    s32                     *flags = &btlEffectArgs[n].flags;
    btlGroup_t              *group;
    s32                     live;
    s32                     j;

    switch ( rec->step ) {
    case 1:
        move->frames = 32;
        move->left = 32;
        model->unk_2 = 5;
        model->flags |= 0xC;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
                if ( !func_8017C99C( ctx, unit, &move->from, 0x51, 0x10, 0x20, 0x257434, 0 ) ||
                     !func_8017C99C( ctx, unit, &move->from, 0x50, 0x10, 0x20, 0x257434, 0 ) ) {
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
func_8017EAA8

Entry step: turns the model by 0x100 a frame and keeps the entry at its place, raised by the
model's height scale / 128 in whole units. Step 2 widens the model by 0x200, step 3 makes it
taller by 0x1000 (with a sound every sixth frame at step 4); at steps 2 and 3 the colour rises
by 4 to 0x80, at steps 4 and 5 it falls by 3 to 0
================
*/
void func_8017EAA8( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                    btlEffectEntry_t *entry, btlModel_t *model )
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
        if ( model->unk_6C[0] < 0x80 ) {
            model->unk_6C[0] += 4;
        }
        if ( model->unk_6C[1] < 0x80 ) {
            model->unk_6C[1] += 4;
        }
        if ( model->unk_6C[2] < 0x80 ) {
            model->unk_6C[2] += 4;
        }
        break;
    case 3:
    case 4:
        if ( model->unk_6C[0] != 0 ) {
            model->unk_6C[0] -= 3;
        }
        if ( model->unk_6C[1] != 0 ) {
            model->unk_6C[1] -= 3;
        }
        if ( model->unk_6C[2] != 0 ) {
            model->unk_6C[2] -= 3;
        }
        break;
    }
}

/*
================
func_8017ECC4

Entry step: at step 1 starts the entry at unit's place, moving toward unit's unk_158 over
i + 16 frames, both ends moved i * 10 further along the line from there to the place, the
model turned to face along it, white, in colour slot 5 (flags 0x4, 0x8), and the last entry
sets bit 0x80 of the record's flags and moves the record on; at step 2 drops the entry, and the
first one plays sound 9 and runs Btl_StartBurst and Btl_FlinchTargetBy on target. Returns 1 while
the entry lives (nothing for other steps) The offsets are rsin( angle ) * 10 * i: GCC 2.7 moves the
constant across the product (rsin( angle ) * ( i * 10 )) and computes i * 10 once, after the first
rsin, as retail does
================
*/
s32 func_8017ECC4( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = 5;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->flags |= 0xC;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
func_8017EFF4
================
*/
void func_8017EFF4( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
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
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = c;
        model->flags |= 0xC;
        scale = ( 0x10 - move->left ) << 10;
        if ( scale < 0 ) {
            scale = 0;
        }
        model->view.scale.vy = scale;
        func_8017C6F8( move );
    }
}

/*
================
func_8017F084

Effect handler that runs the entry steps by mode: the record's btlEffectArgs word unk_10 picks the
entry step (0 a plain model, 1 func_8017E6D0, 2 func_8017E80C, 3 func_8017ECC4; 8 none), unk_8
holds the flags. Counts the frames in D_80180D0C. Step 1, after the record's delay: shows each
entry's model (Btl_SetModel) and runs the mode's first step (mode 0 places the model, and the
last entry moves the record on). Step 2: each entry waits until its frames left drop below its
frame count, then (flag 0x1) shows its model, steps it (with flag 0x80 by modes 2 and 3, else
func_8017C6F8) and places it; flag 0x200 shows Btl_StartPlainEffect's kind 0, the record's unk_C at the
entry's place every frame, flag 0x400 kind 0, 0x50 on its third frame from the end; when its
frames run out the mode ends it (mode 0 drops it). In both steps, with flag 0x2 the first entry
steers the light D_80180C90 (flag 0x20000 grey 0x20 in step 1, else each of r, g, b up by 8 below
0x80 with flags 0x4000, 0x8000, 0x10000, or down by 8 to 0), sets the colour matrix and looks at
the entry's place; step 1 skips this with flag 0x1000. With nothing left the record ends and
takes one from btlEffectsLeft (after step 2, flag 0x800 runs Btl_StepLineRing 2, and flags 0x2 without
0x2000 return the colours); otherwise flag 0x800 runs Btl_StepLineRing with the step (0 or 1)
================
*/
void func_8017F084( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_80180D0C++;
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
                func_8017D1D8( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                break;
            case 1:
                live += func_8017E6D0( ctx, rec, i, entry, model );
                break;
            case 2:
                live += func_8017E80C( ctx, rec, i, entry, model );
                break;
            case 3:
                live += func_8017ECC4( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 && !( flags & 0x1000 ) ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180C90.r < 0x80 ) {
                            D_80180C90.r += 8;
                        }
                    } else {
                        if ( D_80180C90.r ) {
                            D_80180C90.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180C90.g < 0x80 ) {
                            D_80180C90.g += 8;
                        }
                    } else {
                        if ( D_80180C90.g ) {
                            D_80180C90.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180C90.b < 0x80 ) {
                            D_80180C90.b += 8;
                        }
                    } else {
                        if ( D_80180C90.b ) {
                            D_80180C90.b -= 8;
                        }
                    }
                } else {
                    D_80180C90.r = D_80180C90.g = D_80180C90.b = 0x20;
                }
                Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                Btl_SetLightColor( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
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
                case 1:
                    break;
                case 2:
                    func_8017EAA8( ctx, rec, i, entry, model );
                    break;
                case 3:
                    func_8017EFF4( rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            } else {
                func_8017C6F8( move );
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
                case 0:
                    entry->flags &= ~0x1;
                    model->used = 0;
                    break;
                case 1:
                    live += func_8017E6D0( ctx, rec, i, entry, model );
                    break;
                case 2:
                    live += func_8017E80C( ctx, rec, i, entry, model );
                    break;
                case 3:
                    live += func_8017ECC4( ctx, rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180C90.r < 0x80 ) {
                            D_80180C90.r += 8;
                        }
                    } else {
                        if ( D_80180C90.r ) {
                            D_80180C90.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180C90.g < 0x80 ) {
                            D_80180C90.g += 8;
                        }
                    } else {
                        if ( D_80180C90.g ) {
                            D_80180C90.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180C90.b < 0x80 ) {
                            D_80180C90.b += 8;
                        }
                    } else {
                        if ( D_80180C90.b ) {
                            D_80180C90.b -= 8;
                        }
                    }
                }
                Btl_SetLightColor( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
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

/*
================
func_8017F90C

Effect handler. Step 1: the record moves on; each entry with a model turns it on (Btl_SetModel,
flags 0x1 and 0x4, unk_2 = 6) facing along its move (Btl_AngleTo, pitched by Btl_NegAngleTo),
flat (unk_1C.vy 0); an entry without one shows its object (kind unk_1, 1); both over 16 frames.
The light D_80180C90 starts at 0x20. Step 2: each model steps its move but stays at the place
before the step and stretches to the length of the step (from its start's height,
Btl_MoveLength); each object steps and shows Btl_StartPlainEffect's kind 0, 0x69 at its place every
fourth frame; both go once their frames run out. When nothing is left, the screen fades
(Gfx_SetFade), the record ends, takes one from btlEffectsLeft, is freed and the colours go back.
While the record runs the camera looks at the first entry's place
================
*/
void func_8017F90C( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     dy;
    s32                     dxz;
    s32                     dist;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->unk_2 = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    model->view.rot.vy = Btl_AngleTo( entry->move.from.vz,
                                                           entry->move.from.vx,
                                                           entry->move.to.vz,
                                                           entry->move.to.vx );
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                           entry->move.from.vz,
                                                           entry->move.to.vy,
                                                           entry->move.to.vz );
                    model->view.scale.vy = 0;
                    entry->move.frames = 16;
                    entry->move.left = 16;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        D_80180C90.r = D_80180C90.g = D_80180C90.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_80180C90.r, D_80180C90.g, D_80180C90.b, 0, 0, 4 );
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
            Btl_ReturnLightColor( ctx, 0x20, 6 );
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
func_8017FE20

Starts effect 0x57D five times from unit to target, four frames apart: two entries from unit's
place (plus its offset and muzzlePos) to target's place plus its offset, the first of kind
0x7A, the second of kind 0x65
================
*/
s32 func_8017FE20( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].unk_1 = 0x7A;
        } else {
            entries[i].flags = 2;
            entries[i].unk_1 = 0x65;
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
        id = Btl_StartUpperEffect( ctx, 0x57D, 2, entries );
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
func_8017FFEC

Effect handler. Step 1 waits out the record's timer unk_6, then moves on; each entry with a model
turns it on (Btl_SetModel, flags 0x1 and 0x4, unk_2 = 6) facing along its move (Btl_AngleTo;
pitched by Btl_NegAngleTo less a quarter) at scale 0x1000, 0x1000, 0, over 4 frames; an entry
without one shows its object (kind unk_1, 1) over 16. Step 2: each model steps its move but stays
at the place before the step and spins (unk_1C.vz += 0xAAA); once its frames are out it shrinks
by 0x200 a frame and goes at 0. Each object steps, shows Btl_StartPlainEffect's kind 0, 0x7A at its
place every fourth frame and runs Btl_FlinchTargetBy on the record target from the unit when its
frames run out. When nothing is left the record ends, takes one from btlEffectsLeft and is freed
================
*/
void func_8017FFEC( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    btlUnit_t               *unit;
    btlUnit_t               *target;
    s32                     i;
    s32                     live;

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
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->unk_2 = 6;
                    Btl_PlaceView( move, &model->view );
                    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                    // (5BA18.h)
                    model->view.rot.vy = Btl_AngleTo( entry->move.from.vz,
                                                           entry->move.from.vx,
                                                           entry->move.to.vz,
                                                           entry->move.to.vx );
                    model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                           entry->move.from.vz,
                                                           entry->move.to.vy,
                                                           entry->move.to.vz ) - 0x400;
                    model->view.scale.vx = model->view.scale.vy = 0x1000;
                    model->view.scale.vz = 0;
                    entry->move.frames = 4;
                    entry->move.left = 4;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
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
                    // stretch the model along it use it: func_8017F90C)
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
func_80180490

Command callback: effect 0x57E on the first unit of the first target group, 16 entries (flags
0x2, kind 0x45) at its place plus its offset with x and z cleared, entry i on i * 4 frames,
its record's timer 8; light 0 at (0, 0, 0x4000); then up to 16 times func_8017C99C from the
place Btl_GetTargetPos gives for unit's command (at height 0) with kinds 0x70 and 0x66, until
one of them fails
================
*/
s32 func_80180490( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    VECTOR                  pos;
    btlGroup_t              *group;
    btlUnit_t               *who;
    btlEffect_t             *effect;
    s32                     i;
    s32                     id;

    group = &ctx->groups.group[ctx->groups.ids[0]];
    who = &group->unit[group->ids[0]];
    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x45;
        entries[i].move.from = Btl_GetUnitMove( who )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( who ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.left = i * 4;
    }
    id = Btl_StartUpperEffect( ctx, 0x57E, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    func_8017C5B4( 0, 0, 0x4000 );
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &pos );
    pos.vy = 0;
    for ( i = 0; i < 16; i++ ) {
        if ( !func_8017C99C( ctx, unit, &pos, 0x70, 0x10, 0x20, 0x257424, 0x80000 ) ) {
            break;
        }
        if ( !func_8017C99C( ctx, unit, &pos, 0x66, 0x10, 0x20, 0x257424, 0x80000 ) ) {
            break;
        }
    }
    return 0;
}

/*
================
func_80180698

Effect handler. Step 1: colours every unit of every target group (Btl_SetObjLight, D_80180C68,
D_80180C88); each entry with an object shows its model (Btl_SetModel, flags 0x1 and 0x8) at
its place with no scale and colour (0, 0, 8), and starts its move's unk_0 at the record's
unk_6 with phase 0. Step 2: after the entry's frames left (move unk_4), each model turns and
grows; in phase 0 unk_0 and the model's nonzero colours grow by unk_6 until 0x80 (phase 1),
then shrink by it until the model is dropped. When none is left the record ends, takes one
from btlEffectsLeft and the units' colours go back (Btl_ClearObjLight)
================
*/
void func_80180698( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    btlGroup_t              *group;
    s32                     live;
    s32                     i;
    s32                     j;
    s32                     k;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            k = ctx->groups.ids[i];
            group = &ctx->groups.group[k];
            for ( j = 0; j < group->count; j++ ) {
                Btl_SetObjLight( Btl_GetUnitObj( &group->unit[group->ids[j]] ), D_80180C68,
                               D_80180C88 );
            }
        }
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = 0;
                model->unk_6C[2] = 8;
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
                    model->flags |= 0x8;
                    if ( move->ease == 0 ) {
                        move->frames += rec->timer;
                        if ( model->unk_6C[0] != 0 ) {
                            model->unk_6C[0] += rec->timer;
                        }
                        if ( model->unk_6C[1] != 0 ) {
                            model->unk_6C[1] += rec->timer;
                        }
                        if ( model->unk_6C[2] != 0 ) {
                            model->unk_6C[2] += rec->timer;
                        }
                        if ( move->frames >= 0x80 ) {
                            if ( model->unk_6C[0] != 0 ) {
                                model->unk_6C[0] = 0x80;
                            }
                            if ( model->unk_6C[1] != 0 ) {
                                model->unk_6C[1] = 0x80;
                            }
                            if ( model->unk_6C[2] != 0 ) {
                                model->unk_6C[2] = 0x80;
                            }
                            move->ease = 1;
                        }
                        live++;
                    } else {
                        move->frames -= rec->timer;
                        if ( model->unk_6C[0] != 0 ) {
                            model->unk_6C[0] -= rec->timer;
                        }
                        if ( model->unk_6C[1] != 0 ) {
                            model->unk_6C[1] -= rec->timer;
                        }
                        if ( model->unk_6C[2] != 0 ) {
                            model->unk_6C[2] -= rec->timer;
                        }
                        if ( move->frames <= 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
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
            Btl_ReturnLightColor( ctx, 0x20, 6 );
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
