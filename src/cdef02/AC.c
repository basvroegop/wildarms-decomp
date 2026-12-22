// AC.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/AC.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C0AC

The spawner: starts D_80180B7C.records effect records of kind `kind`, each of `count` entries
(entryFlags, unk_7) moving from unit's place to target's (plus their offsets and, with
SPAWNF_LIFT_FROM / SPAWNF_LIFT_TO, fromLift / toLift times their heights), or with SPAWNF_POINTS
from *from to *to; SPAWNF_SCATTER scatters the end, SPAWNF_STAGGER staggers the frames left
(frames + left * i + a random part); each record's timer is `timer` (times the entry count with
SPAWNF_TIMER_STEP), its btlEffectArgs record gets unit, target, flags, arg and arg2, and
SPAWNF_TURN / SPAWNF_SCALE set its models' turn and scale (the overlay's rotation and scale
vectors). Returns 0 if a record could not be started, else 1
================
*/
s32 func_8017C0AC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlEffect_t             *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80180B7C.count; i++ ) {
        entries[i].flags = D_80180B7C.entryFlags;
        entries[i].unk_1 = D_80180B7C.unk_7;
        if ( !( D_80180B7C.flags & SPAWNF_POINTS ) ) {
            entries[i].move.from = Btl_GetUnitMove( unit )->pos;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            if ( D_80180B7C.flags & SPAWNF_LIFT_FROM ) {
                entries[i].move.from.vy += Btl_GetUnitHeight( unit ) * D_80180B7C.fromLift;
            }
            if ( D_80180B7C.flags & SPAWNF_LIFT_TO ) {
                entries[i].move.to.vy += Btl_GetUnitHeight( target ) * D_80180B7C.toLift;
            }
        } else {
            entries[i].move.from = *D_80180B7C.from;
            entries[i].move.to = *D_80180B7C.to;
            entries[i].move.pos = *D_80180B7C.from;
        }
        if ( D_80180B7C.flags & SPAWNF_SCATTER ) {
            entries[i].move.to.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].move.to.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80180B7C.flags & SPAWNF_STAGGER ) {
            entries[i].move.left = D_80180B7C.frames + D_80180B7C.left * i +
                                 rand() % ( D_80180B7C.left >> 2 );
        } else {
            entries[i].move.left = D_80180B7C.left;
        }
        entries[i].move.frames = D_80180B7C.frames;
        entries[i].move.ease = D_80180B7C.ease;
    }
    for ( j = 0; j < D_80180B7C.records; j++ ) {
        id = Btl_StartUpperEffect( ctx, D_80180B7C.kind, D_80180B7C.count, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            if ( D_80180B7C.flags & SPAWNF_TIMER_STEP ) {
                effect->timer = D_80180B7C.timer * i;
            } else {
                effect->timer = D_80180B7C.timer;
            }
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].flags = D_80180B7C.flags;
            btlEffectArgs[id].arg = D_80180B7C.arg;
            btlEffectArgs[id].arg2 = D_80180B7C.arg2;
            entry = effect->entries;
            if ( D_80180B7C.flags & ( SPAWNF_TURN | SPAWNF_SCALE ) ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->count; j++, entry++ ) {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        if ( D_80180B7C.flags & SPAWNF_TURN ) {
                            model->view.rot.vx = D_80180B34.vx;
                            model->view.rot.vy = D_80180B34.vy;
                            model->view.rot.vz = D_80180B34.vz;
                        }
                        if ( D_80180B7C.flags & SPAWNF_SCALE ) {
                            model->view.scale.vx = D_80180B24.vx;
                            model->view.scale.vy = D_80180B24.vy;
                            model->view.scale.vz = D_80180B24.vz;
                        }
                    } else if ( D_80180B7C.flags & SPAWNF_SCALE ) {
                        obj->anim.scale.vx = D_80180B24.vx;
                        obj->anim.scale.vy = D_80180B24.vy;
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
func_8017C608

Sets the colour matrix D_80180AFC: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C608( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_80180AFC.m[0][0] = D_80180AFC.m[1][1] = D_80180AFC.m[2][2] = ONE;
        D_80180AFC.m[1][0] = D_80180AFC.m[2][0] = 0;
    } else {
        D_80180AFC.m[1][1] = D_80180AFC.m[2][2] = 0;
        D_80180AFC.m[0][0] = r;
        D_80180AFC.m[1][0] = g;
        D_80180AFC.m[2][0] = b;
    }
}

/*
================
func_8017C680
================
*/
void func_8017C680( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B24.vx = arg0;
    D_80180B24.vy = arg1;
    D_80180B24.vz = arg2;
    D_80180B2C.vx = arg3;
    D_80180B2C.vy = arg4;
    D_80180B2C.vz = arg5;
}

/*
================
func_8017C6C0
================
*/
void func_8017C6C0( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80180B34.vx = arg0;
    D_80180B34.vy = arg1;
    D_80180B34.vz = arg2;
    D_80180B3C.vx = arg3;
    D_80180B3C.vy = arg4;
    D_80180B3C.vz = arg5;
}

/*
================
func_8017C700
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
func_8017C74C

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017C74C( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017C910

Places a move between its start unk_1C and its end unk_C, by the frames left: what
Btl_StepMove (55710) does, without the step
================
*/
void func_8017C910( btlMove_t *move )
{
    move->pos.vx = move->to.vx + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz + ( move->from.vz - move->to.vz ) * move->left / move->frames;
}

/*
================
func_8017CA10

Spawns effect 0x3E8 on unit
================
*/
void func_8017CA10( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 flags )
{
    D_80180B7C.flags = flags | 1;
    D_80180B7C.kind = 0x3E8;
    D_80180B7C.entryFlags = 2;
    D_80180B7C.unk_7 = 0x50;
    D_80180B7C.arg = arg2;
    D_80180B7C.count = 0x10;
    D_80180B7C.records = 0x10;
    D_80180B7C.left = 0;
    D_80180B7C.frames = 0;
    D_80180B7C.arg2 = 0;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    func_8017C0AC( ctx, unit, unit );
}

/*
================
func_8017CAAC

Spawns effect 0x3E9 on who: a unit, or with SPAWNF_POINTS two VECTORs (from, to); cdef00's
func_8017C8AC is the same shape
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017CAAC( btlCtx_t *ctx, void *who, s32 arg2, s32 arg3, s32 flags )
{
    btlUnit_t *target;
    VECTOR           *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        D_80180B7C.from = &pos[0];
        D_80180B7C.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80180B7C.flags = flags;
    D_80180B7C.kind = 0x3E9;
    D_80180B7C.entryFlags = 2;
    D_80180B7C.unk_7 = 0x5F;
    D_80180B7C.count = 1;
    D_80180B7C.records = 1;
    D_80180B7C.arg = arg2;
    D_80180B7C.left = 0x20;
    D_80180B7C.frames = 0x20;
    D_80180B7C.arg2 = arg3;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    func_8017C0AC( ctx, target, target );
}

/*
================
func_8017CB80

Spawns effect 0x3EA from pos[0] to pos[1]
================
*/
void func_8017CB80( btlCtx_t *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags )
{
    D_80180B7C.kind = 0x3EA;
    D_80180B7C.entryFlags = 4;
    D_80180B7C.unk_7 = kind;
    D_80180B7C.count = arg3;
    D_80180B7C.records = 1;
    D_80180B7C.arg = 0;
    D_80180B7C.from = pos;
    D_80180B7C.to = pos + 1;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    D_80180B7C.flags = flags | 0x1000001;
    D_80180B7C.left = arg4;
    D_80180B7C.frames = arg4;
    D_80180B7C.arg2 = arg5;
    func_8017C0AC( ctx, NULL, NULL );
}

/*
================
func_8017CC44

Command callback: sound 0x1F, effect 0x3EE on target (one entry of kind 0x61 at its place plus
its offset; the record keeps target), Gfx_SetFade (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA),
D_80180B20 set to (0x20, 0x20, 0x20), the context's colours moved (Btl_SetFieldColor,
Btl_SetLightColor), and the view turned to that place (Btl_StopLight, Btl_PlaceLight)
================
*/
void func_8017CC44( btlCtx_t *ctx, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    Snd_Play( 0x1F );
    entry.flags = 2;
    entry.unk_1 = 0x61;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x3EE, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
    Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
    Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
    Btl_SetLightColor( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
    Btl_StopLight( ctx );
    Btl_PlaceLight( ctx, entry.move.from );
}

/*
================
func_8017CDE4

Command callback
================
*/
void func_8017CDE4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 0x10, 0x66, 0x66 );
    Btl_ReturnLightColor( ctx, 0x20, 6 );
    Btl_ReturnLight( ctx, 0x20 );
    Btl_ReturnFieldColor( ctx, 0x20 );
}

/*
================
func_8017CE6C

Command callback: light vectors D_80180B24 (0x2000, 0x2000, 0x2000), then spawns effect 0x3EB
from unit's place to the place of its command's target
================
*/
s32 func_8017CE6C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR from;
    VECTOR to;

    from = Btl_GetUnitMove( unit )->pos;
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &to );
    func_8017C680( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80180B7C.flags = 0x9020003;
    D_80180B7C.kind = 0x3EB;
    D_80180B7C.entryFlags = 2;
    D_80180B7C.unk_7 = 0x62;
    D_80180B7C.count = 3;
    D_80180B7C.records = 1;
    D_80180B7C.left = 8;
    D_80180B7C.frames = 8;
    D_80180B7C.arg = 0;
    D_80180B7C.arg2 = 2;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    D_80180B7C.from = &from;
    D_80180B7C.to = &to;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017CFC8

Command callback: light 0 at (0x1000, 0, 0), then effects 0x3E9 and 0x3E8 on unit
================
*/
s32 func_8017CFC8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, unit, 0, 0, 0x44006 );
    func_8017CA10( ctx, unit, 5, 8 );
    return 0;
}

/*
================
func_8017D040

Command callback: light 0 at (0x1000, 0, 0), effects 0x3E9 and 0x3E8 on target
================
*/
s32 func_8017D040( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 9 );
    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, target, 0, 0, 4 );
    Btl_StartBurst( ctx, target, 0x10, 1, 5, 0x50, 0x51 );
    func_8017CA10( ctx, target, 5, 0 );
    Btl_FlinchTargetBy( ctx, target, unit );
    return 0;
}

/*
================
func_8017D104

Command callback: light vectors D_80180B24 (0x2000, 0x2000, 0x2000), spawns effect 0x3EB from
unit to target, Btl_FlinchTargetBy, sound 0x1F
================
*/
void func_8017D104( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C680( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80180B7C.flags = 0xC000001;
    D_80180B7C.kind = 0x3EB;
    D_80180B7C.entryFlags = 2;
    D_80180B7C.unk_7 = 0x63;
    D_80180B7C.count = 5;
    D_80180B7C.records = 1;
    D_80180B7C.left = 0x20;
    D_80180B7C.frames = 0x20;
    D_80180B7C.arg = 0x14;
    D_80180B7C.arg2 = 4;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    func_8017C0AC( ctx, unit, target );
    Btl_FlinchTargetBy( ctx, target, unit );
    Snd_Play( 0x1F );
}

/*
================
func_8017D214

Command callback: spawns effect 0x3EB from the spawn record
================
*/
s32 func_8017D214( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    D_80180B7C.flags = 0xC003;
    D_80180B7C.kind = 0x3EB;
    D_80180B7C.entryFlags = 2;
    D_80180B7C.unk_7 = 0x5A;
    D_80180B7C.count = 1;
    D_80180B7C.records = 1;
    D_80180B7C.left = 0x20;
    D_80180B7C.frames = 0x20;
    D_80180B7C.arg = 0;
    D_80180B7C.arg2 = 5;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    D_80180B7C.from = NULL;
    D_80180B7C.to = NULL;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017D2C8

Command callback: effect 0x3EC from unit to target (8 entries of kind 0x4F at target's place on
the ground, 4 frames left; the effect's timer 2), then effect 0x3E8 on target
================
*/
s32 func_8017D2C8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 4;
    }
    id = Btl_StartUpperEffect( ctx, 0x3EC, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 2;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    func_8017CA10( ctx, target, 7, 0x30 );
    return 0;
}

/*
================
func_8017D408

Command callback: light 0 at (0x1000, 0, 0), effect 0x3E9 on target, then effect 0x3ED on it: 8
entries of kind 0x4F at its place plus its offset, on the ground, 0x100 frames left; the
effect's timer 3
================
*/
s32 func_8017D408( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    func_8017C608( 0x1000, 0, 0 );
    func_8017CAAC( ctx, target, 0, 0, 0x4006 );
    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x4F;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x100;
    }
    id = Btl_StartUpperEffect( ctx, 0x3ED, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 3;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

void func_8017D54C(void) {
}

/*
================
func_8017D554

Spawns effect 0x3EB from the spawn record
================
*/
s32 func_8017D554( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    D_80180B7C.flags = 0x400C003;
    D_80180B7C.kind = 0x3EB;
    D_80180B7C.entryFlags = 2;
    D_80180B7C.unk_7 = 0x45;
    D_80180B7C.count = 2;
    D_80180B7C.arg = 0;
    D_80180B7C.records = 1;
    D_80180B7C.left = 0x10;
    D_80180B7C.frames = 0x10;
    D_80180B7C.arg2 = 7;
    D_80180B7C.timer = 0;
    D_80180B7C.fromLift = 0;
    D_80180B7C.toLift = 0;
    func_8017C0AC( ctx, unit, target );
    return 0;
}

/*
================
func_8017D5FC

Command callback
================
*/
s32 func_8017D5FC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    Btl_StartModelBurst( ctx, target, 0, 2, 0xA );
    return 0;
}

/*
================
func_8017D674

Scatters the entry's move around pos: on each axis a random offset of up to 31 units, times
mode at the start and end and times 6 or 1 (by mode) further on to the start point unk_1C.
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

Effect handler, cdef01's func_8017DBC8 with the light steered by flags. Step 1, after the
record's delay: with flag 0x4 colours the unit's object (Btl_SetObjLight, D_80180AFC, D_80180B1C);
each entry with an object shows its model (Btl_SetModel, flag 0x1 sets its bit 0x1) and the
last moves the record on; with flag 0x2 the first entry steers the light D_80180B20 (flag
0x20000 grey 0x20, else each of r, g, b up by 8 below 0x80 with flags 0x4000, 0x8000, 0x10000,
or down by 8 to 0), sets the colour matrix and looks at its place. Step 2: each entry places its
model and steers the light the same way (not with 0x20000); once btlEffectsLeft is down to 1 the
models are dropped, the record ends and (without flag 0x40000) the colours go back
================
*/
void func_8017DCDC( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 16 bytes below model (make eucheck: source): a VECTOR, as in
    // cdef01's func_8017DBC8. R36: declared, unused
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     live;
    s32                     n = rec - btlEffects;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    s32                     flags = btlEffectArgs[n].flags;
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
            Btl_SetObjLight( Btl_GetUnitObj( unit ), D_80180AFC, D_80180B1C );
        }
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                move = &entry->move;
                if ( flags & 0x1 ) {
                    model->flags |= 0x1;
                }
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                if ( ( flags & 0x2 ) && i == 0 ) {
                    if ( !( flags & 0x20000 ) ) {
                        if ( flags & 0x4000 ) {
                            if ( D_80180B20.r < 0x80 ) {
                                D_80180B20.r += 8;
                            }
                        } else {
                            if ( D_80180B20.r ) {
                                D_80180B20.r -= 8;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80180B20.g < 0x80 ) {
                                D_80180B20.g += 8;
                            }
                        } else {
                            if ( D_80180B20.g ) {
                                D_80180B20.g -= 8;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80180B20.b < 0x80 ) {
                                D_80180B20.b += 8;
                            }
                        } else {
                            if ( D_80180B20.b ) {
                                D_80180B20.b -= 8;
                            }
                        }
                    } else {
                        D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
                    }
                    Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                    Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                    Btl_SetLightColor( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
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
                if ( ( flags & 0x2 ) && i == 0 ) {
                    if ( !( flags & 0x20000 ) ) {
                        if ( flags & 0x4000 ) {
                            if ( D_80180B20.r < 0x80 ) {
                                D_80180B20.r += 8;
                            }
                        } else {
                            if ( D_80180B20.r ) {
                                D_80180B20.r -= 8;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80180B20.g < 0x80 ) {
                                D_80180B20.g += 8;
                            }
                        } else {
                            if ( D_80180B20.g ) {
                                D_80180B20.g -= 8;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80180B20.b < 0x80 ) {
                                D_80180B20.b += 8;
                            }
                        } else {
                            if ( D_80180B20.b ) {
                                D_80180B20.b -= 8;
                            }
                        }
                    }
                    Btl_SetLightColor( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                    Btl_PlaceLight( ctx, move->pos );
                }
            }
        }
        if ( btlEffectsLeft == 1 ) {
            btlEffectsLeft--;
            rec->step = 0;
            if ( !( flags & 0x40000 ) ) {
                if ( ( flags & 0x2 ) && move != NULL ) {
                    Btl_ReturnLightColor( ctx, 0x20, 6 );
                    Btl_ReturnLight( ctx, 0x20 );
                    Btl_ReturnFieldColor( ctx, 0x20 );
                }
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
func_8017E32C

Sets the entry's move to start at its place and end moved by the record's btlEffectArgs flags
(unk_10), per axis x, y, z in bits 8-11, 4-7 and 0-3: a distance in units of 0x40, negative
with the top bit; bits 0x4000, 0x2000, 0x1000 take a random part of up to twice that off, and
bits 0x40000, 0x20000, 0x10000 move the start along. Its frames left are its frames plus i, and
the last entry moves the record on. Returns 1
================
*/
s32 func_8017E32C( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry,
                   s32 i )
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
func_8017E5C8

Effect handler: waits out the record's timer, then shows the obj of each entry in use (0) and
sets its move (func_8017E32C). After that it counts each entry's frames down: once they are
below the move's frames it steps the move (func_8017C910), showing the obj (1) on the first of
them, until the frames or the obj run out. Every twelfth frame, sound 0x1B while an obj of
kind 0x50, 0x51, 0x5E or 0x66 is shown; the record ends when no entry is left, and takes one
from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017E5C8( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     loud;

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
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                live += func_8017E32C( ctx, rec, entry, i );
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
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    }
                    func_8017C910( move );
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
            D_80180B5C++;
            if ( loud && D_80180B5C % 12 == 0 ) {
                Snd_Play( 0x1B );
            }
        } else {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
func_8017E8B8

Entry step: at step 1 makes the entry an 8-frame move starting i * 8 + 8 frames on, raised by
i * 0x3200, scaled by 0x200, and the last entry moves the record on; at step 2 drops the
entry. Then places the model, turned 0x800. Returns 1 while the entry lives (nothing for other
steps)
================
*/
s32 func_8017E8B8( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
    func_8017C74C( entry, model, 0, 0x800, 0 );
    return live;
}

/*
================
func_8017E9D0

Entry step: at step 1 makes the entry a 16-frame move (i + 16 left) from unit's place (plus its
Btl_GetUnitAim offset) to target's place (plus its offset) at target's height; the first entry's
model gets bit 0x10, and the last entry sets bit 0x80 of the record's flags and moves the record
on. Steps 2-4 chain 16-frame moves from where the last one ended: to target's place, shifted by
its Btl_GetUnitRadius width (step 2; after the last entry the light vectors (func_8017C680) and
func_8017CB80 kind 0x14 at the move's start), then to unit's place shifted by twice unit's
width in z (step 3), then to unit's Btl_GetUnitAim point (step 4); the last entry moves the
record on. Step 5 drops the entry. Then places the model, turned 0x800. Returns 1 while the
entry lives (nothing for other steps)
================
*/
s32 func_8017E9D0( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
            model->flags |= 0x10;
        }
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
            func_8017C680( 0x800, 0x800, 0, 0, 0, 0 );
            func_8017CB80( ctx, &move->from, 0x14, 1, 0xC, 0x90, 0x08000000 );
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
    func_8017C74C( entry, model, 0, 0, 0x800 );
    return live;
}

/*
================
func_8017EDCC

Entry step: at steps 2 and 3 moves the entry and lifts it along a sine of its frames left by
the target's height; at step 4 by the unit's height, on a sine of twice the rate; at step 5 by
the unit's height. Each entry's model darkens by 32 per entry from 0xF0
================
*/
void func_8017EDCC( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    btlMove_t *move = &entry->move;
    s32 n = rec - btlEffects;
    btlUnit_t *target = btlEffectArgs[n].target;
    s32 rise = Btl_GetUnitHeight( btlEffectArgs[n].unit );
    s32 fall = Btl_GetUnitHeight( target );

    switch ( rec->step - 1 ) {
    case 1:
    case 2:
        func_8017C910( move );
        move->pos.vy -= rsin( move->left << 7 ) * fall / 4096;
        break;
    case 3:
        func_8017C910( move );
        move->pos.vy -= rsin( ( move->left << 8 ) % 0x800 ) * rise / 4096;
        break;
    case 4:
        func_8017C910( move );
        move->pos.vy -= rsin( move->left << 7 ) * rise / 4096;
        break;
    }
    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = -0x10 - i * 32;
    model->flags |= 0x8;
}

/*
================
func_8017EF64

Entry step: at step 1 places the entry at target's place on the ground, still, for 16 frames
that start 8 frames per entry later (16 + i * 8 left), and the last entry sets bit 0x80 of the
record's flags and moves the record on; at step 2 drops the entry, runs func_8017CB80 (kinds
0x66 and 0x5E) at that place plus target's offset, and after the last entry light 0 red
(func_8017C608) and func_8017CAAC on target. Returns 1 while the entry lives (nothing for
other steps)
================
*/
s32 func_8017EF64( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
            *flags |= 0x80;
            rec->step++;
        }
        break;
    case 2:
        live = 0;
        entry->flags &= ~0x1;
        model->used = 0;
        Btl_AddPos( &entry->move.from, Btl_GetUnitOffset( target ) );
        func_8017CB80( ctx, &entry->move.from, 0x66, 0x10, 0x20, 0x7717, 0 );
        func_8017CB80( ctx, &entry->move.from, 0x5E, 0x10, 0x20, 0x7717, 0 );
        if ( i == rec->count - 1 ) {
            func_8017C608( 0x1000, 0, 0 );
            func_8017CAAC( ctx, target, 0, 0, 0x4006 );
        }
        break;
    }
    return live;
}

/*
================
func_8017F198

The two Btl_GetUnitHeight calls are kept for nothing: their results are never used
================
*/
void func_8017F198( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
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
    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->move.left * 15;
    model->flags |= 8;
}

/*
================
func_8017F280

Entry step: at step 1 places the entry at its target's place plus its offset, standing, as a
12-frame move that starts 12 frames per entry later, white, with model kinds[k] (k the
record's btlEffectArgs word unk_C), and the last entry sets bit 0x80 of the record's flags and
moves the record on; at step 2 drops the entry. Returns 1 while the entry lives (nothing for
other steps)
================
*/
s32 func_8017F280( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = kinds[k];
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->flags |= 0x2C;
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
    return live;
}

/*
================
func_8017F4A0

Entry step: at step 1 places the entry at the unit's place plus its offset (Btl_GetUnitAim),
moving 0x64 up over 24 frames, turned half a turn and black, and the last entry sets bit 0x80
of the record's flags and moves the record on; at step 2 the entry moves back down over 48
frames, and the last one shows Btl_StartPlainEffect's kind 4, 0x49 at its place, runs
func_8017D2C8 and moves the record on; at step 3 drops the entry. Returns 1 while the entry
lives (nothing for other steps, and for step 2)
================
*/
s32 func_8017F4A0( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        func_8017C74C( entry, model, 0x800, 0, 0 );
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
        model->flags |= 0x8;
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
            rec->step++;
        }
        break;
    case 2:
        entry->move.frames = 0x30;
        entry->move.left = 0x30;
        entry->move.from = entry->move.to;
        if ( i == rec->count - 1 ) {
            Btl_StartPlainEffect( ctx, 4, 0x49, entry->move.pos, 0x2D );
            func_8017D2C8( ctx, unit, target );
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
func_8017F718
================
*/
void func_8017F718( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    switch ( rec->step - 1 ) {
    case 1:
        model->view.rot.vz += 0x100;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80 - move->left * 5;
        model->flags |= 8;
        func_8017C910( move );
        break;
    case 2:
        model->view.rot.vx += 0x80;
        model->view.rot.vy = rsin( model->view.rot.vx ) / 8;
        break;
    }
}

/*
================
func_8017F7E0

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0, 2, 4, 5, 7; step 2 with flag 0x80: modes 4, 5, 7), func_8017C910 as the plain
step, the light D_80180B20, no flag 0x1000, flag 0x400 showing the record's unk_C, and flag 0x2
alone returning the colours
================
*/
void func_8017F7E0( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_80180BA0++;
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
                func_8017C74C( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                break;
            case 2:
                live += func_8017E8B8( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017E9D0( ctx, rec, i, entry, model );
                break;
            case 5:
                live += func_8017F4A0( ctx, rec, i, entry, model );
                break;
            case 7:
                live += func_8017EF64( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180B20.r < 0x80 ) {
                            D_80180B20.r += 8;
                        }
                    } else {
                        if ( D_80180B20.r ) {
                            D_80180B20.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180B20.g < 0x80 ) {
                            D_80180B20.g += 8;
                        }
                    } else {
                        if ( D_80180B20.g ) {
                            D_80180B20.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180B20.b < 0x80 ) {
                            D_80180B20.b += 8;
                        }
                    } else {
                        if ( D_80180B20.b ) {
                            D_80180B20.b -= 8;
                        }
                    }
                } else {
                    D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
                }
                Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                Btl_SetLightColor( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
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
                case 4:
                    func_8017EDCC( rec, i, entry, model );
                    break;
                case 5:
                    func_8017F718( rec, i, entry, model );
                    break;
                case 7:
                    func_8017F198( rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            } else {
                func_8017C910( move );
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( flags & 0x200 ) {
                Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos, 0x7D00 );
            }
            if ( ( flags & 0x400 ) && move->left == 3 ) {
                Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos, 0x7D00 );
            }
            if ( move->left > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case 0:
                    entry->flags &= ~0x1;
                    model->used = 0;
                    break;
                case 2:
                    live += func_8017E8B8( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017E9D0( ctx, rec, i, entry, model );
                    break;
                case 5:
                    live += func_8017F4A0( ctx, rec, i, entry, model );
                    break;
                case 7:
                    live += func_8017EF64( ctx, rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180B20.r < 0x80 ) {
                            D_80180B20.r += 8;
                        }
                    } else {
                        if ( D_80180B20.r ) {
                            D_80180B20.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180B20.g < 0x80 ) {
                            D_80180B20.g += 8;
                        }
                    } else {
                        if ( D_80180B20.g ) {
                            D_80180B20.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180B20.b < 0x80 ) {
                            D_80180B20.b += 8;
                        }
                    } else {
                        if ( D_80180B20.b ) {
                            D_80180B20.b -= 8;
                        }
                    }
                }
                Btl_SetLightColor( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                Btl_PlaceLight( ctx, move->pos );
            }
        }
        if ( !live ) {
            if ( flags & 0x800 ) {
                Btl_StepLineRing( 2 );
            }
            if ( flags & 0x2 ) {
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
func_801800EC

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4) on a circle around its place, angle i * 0x1000 / n
(unk_4.unk_1C.vy) at radius 0x37 (unk_1C.vz), facing out, at scale (0x2000, 0), colour slot the
record's unk_6 and grey unk_4.unk_4. Steps 2 and 3: each entry turns by -0x80 on its circle and
its model grows by 0x80 in height; its lit colours move by unk_4.unk_4. In step 2 a red of 0x80
turns the fade around; in step 3 a model whose red is 0 goes. When nothing is left step 2 moves
on to step 3, and step 3 ends the record and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_801800EC( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                entry->move.to.vy = angle;
                entry->move.to.vx = 0;
                entry->move.to.vz = 0x37;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = 0;
                model->view.scale.vx = 0x2000;
                model->unk_2 = rec->timer;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->move.left;
                model->flags |= 0x1 | 0x4;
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
                                              entry->move.to.vz ),
                               &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy += 0x80;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += entry->move.left;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] += entry->move.left;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] += entry->move.left;
                }
                model->flags |= 0x8;
                if ( rec->step == 2 ) {
                    if ( model->unk_6C[0] == 0x80 ) {
                        entry->move.left = -entry->move.left;
                    } else {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    if ( model->unk_6C[0] == 0 ) {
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
func_80180484

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1, 0x4) on a circle around its place, angle i * 0x1000 / n
(unk_4.unk_1C.vy) at radius 0 (unk_1C.vz), facing out, flat (scale x and y 0), colour slot the
record's unk_6; the record target's model plays (Btl_SetAnimDone, 1). Steps 2 and 3: each entry
turns by 0xAA on its circle while the radius grows by 4, its model rises with the radius
(<< 7) and widens by unk_4.unk_4; in step 2 a width of 0x2000 turns the widening around, in
step 3 a model whose width is gone goes. When nothing is left step 2 moves on to step 3, and
step 3 stops the target's model (Btl_SetAnimDone, 0), ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_80180484( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                entry->move.to.vy = angle;
                entry->move.to.vx = 0;
                entry->move.to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &model->view );
                model->view.rot.vy = -entry->move.to.vy + 0x400;
                model->view.scale.vy = 0;
                model->view.scale.vx = 0;
                model->unk_2 = rec->timer;
                model->flags |= 0x1 | 0x4;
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
                                              entry->move.to.vz ),
                               &model->view );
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
                Btl_SetAnimDone( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), 0 );
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/*
================
func_8018082C

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x20), placed, white, for 64
frames, and runs Btl_PlayAnim on the record target's Btl_GetUnitObjId id. Step 2: each model,
coloured (0x8), spins by 0x10 a frame and fades by two a frame until its frames run out, then
is dropped; the record ends when no entry is left, and takes one from btlEffectsLeft (as cdgd20's
func_8017CBDC)
================
*/
void func_8018082C( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                model->flags |= 0x20;
                Btl_PlaceView( &entry->move, &model->view );
                model->unk_6C[0] = 0x80;
                model->unk_6C[1] = 0x80;
                model->unk_6C[2] = 0x80;
                entry->move.left = 0x40;
                Btl_PlayAnim( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ),
                               -1, 1 );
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
                    model->flags |= 0x8;
                    model->unk_6C[0] -= 2;
                    model->unk_6C[1] -= 2;
                    model->unk_6C[2] -= 2;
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
