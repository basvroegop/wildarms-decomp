// D4.c -- BIN\CDEF.BIN entry 3, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef03/D4.h"

#include <abs.h>
#include <rand.h>

/*
================
func_8017C0D4

The spawner: starts D_80182458.records effect records of kind `kind`, each of `count` entries
(entryFlags, unk_7) moving from unit's place to target's (plus their offsets and, with
SPAWNF_LIFT_FROM / SPAWNF_LIFT_TO, fromLift / toLift times their heights), or with SPAWNF_POINTS
from *from to *to; SPAWNF_SCATTER scatters the end, SPAWNF_STAGGER staggers the frames left
(frames + left * i + a random part); each record's timer is `timer` (times the entry count with
SPAWNF_TIMER_STEP), its btlEffectArgs record gets unit, target, flags, arg and arg2, and
SPAWNF_TURN / SPAWNF_SCALE set its models' turn and scale (the overlay's rotation and scale
vectors). Returns 0 if a record could not be started, else 1
================
*/
s32 func_8017C0D4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlEffect_t             *effect;
    s32                     i;
    s32                     j;
    s32                     id;

    for ( i = 0; i < D_80182458.count; i++ ) {
        entries[i].flags = D_80182458.entryFlags;
        entries[i].unk_1 = D_80182458.unk_7;
        if ( !( D_80182458.flags & SPAWNF_POINTS ) ) {
            entries[i].move.from = Btl_GetUnitMove( unit )->pos;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            if ( D_80182458.flags & SPAWNF_LIFT_FROM ) {
                entries[i].move.from.vy += Btl_GetUnitHeight( unit ) * D_80182458.fromLift;
            }
            if ( D_80182458.flags & SPAWNF_LIFT_TO ) {
                entries[i].move.to.vy += Btl_GetUnitHeight( target ) * D_80182458.toLift;
            }
        } else {
            entries[i].move.from = *D_80182458.from;
            entries[i].move.to = *D_80182458.to;
            entries[i].move.pos = *D_80182458.from;
        }
        if ( D_80182458.flags & SPAWNF_SCATTER ) {
            entries[i].move.to.vx += ( 0x40 - ( rand() & 0x7F ) ) << 8;
            entries[i].move.to.vy += ( 0x40 - ( rand() & 0x7F ) ) << 8;
        }
        if ( D_80182458.flags & SPAWNF_STAGGER ) {
            entries[i].move.left = D_80182458.frames + D_80182458.left * i +
                                 rand() % ( D_80182458.left >> 2 );
        } else {
            entries[i].move.left = D_80182458.left;
        }
        entries[i].move.frames = D_80182458.frames;
        entries[i].move.ease = D_80182458.ease;
    }
    for ( j = 0; j < D_80182458.records; j++ ) {
        id = Btl_StartUpperEffect( ctx, D_80182458.kind, D_80182458.count, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            if ( D_80182458.flags & SPAWNF_TIMER_STEP ) {
                effect->timer = D_80182458.timer * i;
            } else {
                effect->timer = D_80182458.timer;
            }
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
            btlEffectArgs[id].flags = D_80182458.flags;
            btlEffectArgs[id].arg = D_80182458.arg;
            btlEffectArgs[id].arg2 = D_80182458.arg2;
            entry = effect->entries;
            if ( D_80182458.flags & ( SPAWNF_TURN | SPAWNF_SCALE ) ) {
                // BUG: j, the record counter, is also the counter of this loop (R36: retail keeps
                // both in one register, so after a record with models the loop goes on from its
                // entry count)
                for ( j = 0; j < effect->count; j++, entry++ ) {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        if ( D_80182458.flags & SPAWNF_TURN ) {
                            model->view.rot.vx = D_80182384.vx;
                            model->view.rot.vy = D_80182384.vy;
                            model->view.rot.vz = D_80182384.vz;
                        }
                        if ( D_80182458.flags & SPAWNF_SCALE ) {
                            model->view.scale.vx = D_80182374.vx;
                            model->view.scale.vy = D_80182374.vy;
                            model->view.scale.vz = D_80182374.vz;
                        }
                    } else if ( D_80182458.flags & SPAWNF_SCALE ) {
                        obj->anim.scale.vx = D_80182374.vx;
                        obj->anim.scale.vy = D_80182374.vy;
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
func_8017C630

Sets the colour matrix D_8018234C: white for all three lights when r, g and b are 0, otherwise
light 0 in (r, g, b) and the others off
================
*/
void func_8017C630( s32 r, s32 g, s32 b )
{
    if ( r == 0 && g == 0 && b == 0 ) {
        D_8018234C.m[0][0] = D_8018234C.m[1][1] = D_8018234C.m[2][2] = ONE;
        D_8018234C.m[1][0] = D_8018234C.m[2][0] = 0;
    } else {
        D_8018234C.m[1][1] = D_8018234C.m[2][2] = 0;
        D_8018234C.m[0][0] = r;
        D_8018234C.m[1][0] = g;
        D_8018234C.m[2][0] = b;
    }
}

/*
================
func_8017C6A8
================
*/
void func_8017C6A8( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 )
{
    D_80182374.vx = arg0;
    D_80182374.vy = arg1;
    D_80182374.vz = arg2;
    D_8018237C.vx = arg3;
    D_8018237C.vy = arg4;
    D_8018237C.vz = arg5;
}

/*
================
func_8017C6E8

Turns model to face along the entry's move, from its start unk_1C to its end unk_C, plus the
offsets rx, ry and rz (4096 to the turn)
================
*/
void func_8017C6E8( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017C8AC

func_8017C6E8 with the pitch the other way
================
*/
void func_8017C8AC( btlEffectEntry_t *entry, btlModel_t *model, s32 rx, s32 ry, s32 rz )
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
func_8017CA70

Places a move between its start unk_1C and its end unk_C, by the frames left: what
Btl_StepMove (55710) does, without the step
================
*/
void func_8017CA70( btlMove_t *move )
{
    move->pos.vx = move->to.vx + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz + ( move->from.vz - move->to.vz ) * move->left / move->frames;
}

/*
================
func_8017CB70

Spawns effect 0x515 on who: a unit, or with SPAWNF_POINTS two VECTORs (from, to); cdef02's
func_8017CAAC is the same function
decision Y: pos = who; who = NULL: who is not a unit here, so the target is NULL
(US and EU exact; no other form is)
================
*/
void func_8017CB70( btlCtx_t *ctx, void *who, s32 arg2, s32 arg3, s32 flags )
{
    btlUnit_t *target;
    VECTOR           *pos;

    if ( flags & SPAWNF_POINTS ) {
        pos = who;
        who = NULL;
        D_80182458.from = &pos[0];
        D_80182458.to = &pos[1];
        target = who;
    } else {
        target = who;
    }
    D_80182458.flags = flags;
    D_80182458.kind = 0x515;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x5F;
    D_80182458.count = 1;
    D_80182458.records = 1;
    D_80182458.arg = arg2;
    D_80182458.left = 0x20;
    D_80182458.frames = 0x20;
    D_80182458.arg2 = arg3;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, target, target );
}

/*
================
func_8017CC44

Spawns effect 0x516 from pos[0] to pos[1]
================
*/
void func_8017CC44( btlCtx_t *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags )
{
    D_80182458.kind = 0x516;
    D_80182458.entryFlags = 4;
    D_80182458.records = 1;
    D_80182458.unk_7 = kind;
    D_80182458.count = arg3;
    D_80182458.arg = 0x200;
    D_80182458.from = pos;
    D_80182458.to = pos + 1;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    D_80182458.flags = flags | 0x1000001;
    D_80182458.left = arg4;
    D_80182458.frames = arg4;
    D_80182458.arg2 = arg5;
    func_8017C0D4( ctx, NULL, NULL );
}

/*
================
func_8017CD0C

Command callback: light 0 at (0x800, 0x800, 0x800), effect 0x515 on target, then spawns effect
0x517 from unit to target. It also works out both places (each plus its offset) but never uses
them: the spawn record's flags do not ask for positions
================
*/
s32 func_8017CD0C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR to;
    VECTOR from;

    to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &to, Btl_GetUnitOffset( target ) );
    from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &from, Btl_GetUnitOffset( unit ) );
    func_8017C630( 0x800, 0x800, 0x800 );
    func_8017CB70( ctx, target, 0, 0, 4 );
    D_80182458.flags = 0x4020003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x50;
    D_80182458.count = 8;
    D_80182458.records = 1;
    D_80182458.left = 0x10;
    D_80182458.frames = 0x10;
    D_80182458.arg = 0;
    D_80182458.arg2 = 1;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017CE8C

Runs func_8017CC44 at target's place plus its offset (pos[0]; pos[1] is unit's): kind 0x74,
1, 0x20, its arg5 8 plus the depth from target to unit in steps of 64 units (0 to 7), flags
0x1000
================
*/
s32 func_8017CE8C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];
    s32 n;

    pos[0] = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( target ) );
    pos[1] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[1], Btl_GetUnitOffset( unit ) );
    n = MAX( MIN( ( pos[0].vz / 256 - pos[1].vz / 256 + 0x40 ) / 64, 7 ), 0 );
    func_8017CC44( ctx, pos, 0x74, 1, 0x20, n + 8, 0x1000 );
    return 0;
}

/*
================
func_8017D024

Command callback: light vectors D_80182374 (0x2000, 0x2000, 0x2000), then spawns effect 0x517
from unit's place plus its offset to (0, -0xFA00, 0)
================
*/
s32 func_8017D024( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR from;
    VECTOR to;

    from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &from, Btl_GetUnitOffset( unit ) );
    to.vx = 0;
    to.vy = -0xFA00;
    to.vz = 0;
    func_8017C6A8( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80182458.flags = 0x9000001;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x5A;
    D_80182458.count = 1;
    D_80182458.records = 1;
    D_80182458.left = 0x10;
    D_80182458.frames = 0x10;
    D_80182458.arg = 0x3D;
    D_80182458.arg2 = 2;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    D_80182458.from = &from;
    D_80182458.to = &to;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D18C

Command callback: effects of kinds 0x6C and 0x59 from a fixed place (pos[0]); pos[1], their
"to", is never set
================
*/
void func_8017D18C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];

    pos[0].vx = 0;
    pos[0].vy = -0x3200;
    pos[0].vz = -0xFA00;
    func_8017CC44( ctx, pos, 0x6C, 0x10, 0x20, 0x7717, 0 );
    func_8017CC44( ctx, pos, 0x59, 0x10, 0x20, 0x7717, 0 );
}

/*
================
func_8017D21C

Command callback
================
*/
void func_8017D21C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartModelBurst( ctx, target, 0, 2, 0xA );
}

/*
================
func_8017D24C

Command callback: func_8017D21C, then Btl_FlinchTargetBy
================
*/
void func_8017D24C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017D21C( ctx, unit, target );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017D29C

Command callback: Gfx_SetFade (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA), light vectors D_80182374
(0x800, 0x800, 0x800), then spawns effect 0x517 from unit to target
================
*/
s32 func_8017D29C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    func_8017C6A8( 0x800, 0x800, 0x800, 0, 0, 0 );
    D_80182458.flags = 0x8000001;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x5E;
    D_80182458.count = 0xC;
    D_80182458.records = 1;
    D_80182458.left = 0x10;
    D_80182458.frames = 0x10;
    D_80182458.arg = 0;
    D_80182458.arg2 = 4;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D3C4

Command callback
================
*/
void func_8017D3C4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6B, 0x24 );
    Btl_StartFadingBurst( ctx, target, 0x10, 2, 0xA, 0x50 );
}

/*
================
func_8017D44C

Command callback: func_8017D3C4, then Btl_FlinchTargetBy
================
*/
void func_8017D44C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017D3C4( ctx, unit, target );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017D49C

Command callback: light vectors D_80182374 (0x2000, 0x2000, 0x2000), then spawns effect 0x517
from unit to target, of kind 0x5B when target has state bit 3, else 0x3D
================
*/
s32 func_8017D49C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C6A8( 0x2000, 0x2000, 0x2000, 0, 0, 0 );
    D_80182458.flags = 0x8040001;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x5A;
    D_80182458.count = 1;
    D_80182458.records = 1;
    D_80182458.left = 0x10;
    D_80182458.frames = 0x10;
    if ( Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
        D_80182458.arg = 0x5B;
    } else {
        D_80182458.arg = 0x3D;
    }
    D_80182458.arg2 = 5;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D5A8

Command callback: twice, the pair of effects of kinds k and k + 1 at unit's place plus its
offset (pos[0]; pos[1], their "to", is never set), k picked by the highest bit set in
unit->attackElements
================
*/
void func_8017D5A8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    VECTOR pos[2];
    s32 kind;
    s32 i;

    if ( unit->attackElements & 0x80 ) {
        kind = 0x35;
    } else if ( unit->attackElements & 0x40 ) {
        kind = 0x30;
    } else if ( unit->attackElements & 0x20 ) {
        kind = 0x26;
    } else if ( unit->attackElements & 0x10 ) {
        kind = 0x23;
    } else if ( unit->attackElements & 0x8 ) {
        kind = 0x29;
    } else if ( unit->attackElements & 0x4 ) {
        kind = 0x2C;
    } else if ( unit->attackElements & 0x2 ) {
        kind = 0x38;
    } else {
        kind = 0x32;
    }
    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    for ( i = 0; i < 2; i++ ) {
        func_8017CC44( ctx, pos, kind, 0x10, 0x20, 0x7212, 0 );
        func_8017CC44( ctx, pos, kind + 1, 0x10, 0x20, 0x7212, 0 );
    }
}

/*
================
func_8017D6F0

Command callback: sound 0x1F, Gfx_SetFade (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA), light
vectors D_80182374 (0, 0, 0), then spawns effect 0x517 from unit to target, its unk_C the
lowest bit set in unit->attackElements (8 when none is)
================
*/
s32 func_8017D6F0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    s32 bit;

    for ( bit = 0; bit < 8; bit++ ) {
        if ( ( unit->attackElements >> bit ) & 1 ) {
            break;
        }
    }
    Snd_Play( 0x1F );
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    func_8017C6A8( 0, 0, 0, 0, 0, 0 );
    D_80182458.flags = 0x800C003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x61;
    D_80182458.count = 1;
    D_80182458.records = 1;
    D_80182458.left = 0x10;
    D_80182458.frames = 0x10;
    D_80182458.arg = bit;
    D_80182458.arg2 = 6;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

/*
================
func_8017D850

Command callback: runs the callback of the highest bit set in unit->attackElements
================
*/
void func_8017D850( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    if ( unit->attackElements & 0x80 ) {
        func_8017D924( ctx, unit, target );
    } else if ( unit->attackElements & 0x40 ) {
        func_8017DA54( ctx, unit, target );
    } else if ( unit->attackElements & 0x20 ) {
        func_8017DBF0( ctx, unit, target );
    } else if ( unit->attackElements & 0x10 ) {
        func_8017DC6C( ctx, unit, target );
    } else if ( unit->attackElements & 0x8 ) {
        func_8017DD94( ctx, unit, target );
    } else if ( unit->attackElements & 0x4 ) {
        func_8017DEBC( ctx, unit, target );
    } else if ( unit->attackElements & 0x2 ) {
        func_8017DF38( ctx, unit, target );
    } else {
        func_8017DFB4( ctx, unit, target );
    }
}

/*
================
func_8017D924

Command callback: light vectors D_80182374 (0x1000, 0x1000, 0x1000), spawns effect 0x517 from unit to target,
then Btl_StartBurst and Btl_FlinchTargetBy on target
================
*/
void func_8017D924( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C6A8( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80182458.flags = 0x800C003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x5E;
    D_80182458.count = 8;
    D_80182458.records = 1;
    D_80182458.left = 0xA0;
    D_80182458.frames = 0xA0;
    D_80182458.arg = 0;
    D_80182458.arg2 = 0xA;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0xA, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DA54

Starts effect 0x518 from unit on target: one entry of kind 0x5F at target's place plus its
offset, for 16 frames; the record keeps both units and target's Btl_SizeKindRadius value
================
*/
s32 func_8017DA54( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.unk_1 = 0x5F;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    entry.move.left = 0x10;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x518, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 256;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
    return 0;
}

/*
================
func_8017DB58

Command callback
================
*/
void func_8017DB58( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 3, 4, 0x6C, 0x6C );
    Btl_StartModelBurst( ctx, target, 6, 2, 0xA );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DBF0

Command callback
================
*/
void func_8017DBF0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x50, 0x50 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DC6C

Command callback: light vectors D_80182374 (0, 0, 0), spawns effect 0x517 from unit to target,
then Btl_StartBurst and Btl_FlinchTargetBy on target
================
*/
void func_8017DC6C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C6A8( 0, 0, 0, 0, 0, 0 );
    D_80182458.flags = 0x800C003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x47;
    D_80182458.count = 1;
    D_80182458.records = 1;
    D_80182458.left = 0x40;
    D_80182458.frames = 0x40;
    D_80182458.arg = 0;
    D_80182458.arg2 = 0xB;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x67, 0x67 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DD94

Command callback: light vectors D_80182374 (0x1000, 0x2000, 0x1000), spawns effect 0x517 from unit to target,
then Btl_StartBurst and Btl_FlinchTargetBy on target
================
*/
void func_8017DD94( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C6A8( 0x1000, 0x2000, 0x1000, 0, 0, 0 );
    D_80182458.flags = 0x800C003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x5D;
    D_80182458.count = 2;
    D_80182458.records = 1;
    D_80182458.left = 0x10;
    D_80182458.frames = 0x10;
    D_80182458.arg = 0;
    D_80182458.arg2 = 0xC;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    Btl_StartBurst( ctx, target, 0x10, 1, 8, 0x6D, 0x6D );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DEBC

Command callback
================
*/
void func_8017DEBC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x91, 0x91 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DF38

Command callback
================
*/
void func_8017DF38( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x10, 4, 8, 0x90, 0x90 );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017DFB4

Command callback
================
*/
void func_8017DFB4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Snd_Play( 0x1D );
    Btl_StartBurst( ctx, target, 0x11, 4, 8, 0xA, 0x3C );
    Btl_FlinchTargetBy( ctx, target, unit );
}

/*
================
func_8017E034

Command callback: light vectors D_80182374 (0x1000, 0x1000, 0x1000), then spawns effect 0x517
from unit to target
================
*/
void func_8017E034( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    func_8017C6A8( 0x1000, 0x1000, 0x1000, 0, 0, 0 );
    D_80182458.flags = 0x800C003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x62;
    D_80182458.count = 0xA;
    D_80182458.records = 1;
    D_80182458.left = 0x40;
    D_80182458.frames = 0x40;
    D_80182458.arg = 0;
    D_80182458.arg2 = 7;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
}

/*
================
func_8017E128

Starts effect 0x519 from unit on target three times, once from each place of D_801823AC:
eight entries of kind 0x4F there, for 0x100 frames; each record keeps both units, timer 3
================
*/
s32 func_8017E128( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 j;
    s32 id;

    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 8; j++ ) {
            entries[j].flags = 2;
            entries[j].unk_1 = 0x4F;
            entries[j].move.from = D_801823AC[i];
            entries[j].move.left = 0x100;
        }
        id = Btl_StartUpperEffect( ctx, 0x519, 8, entries );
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
func_8017E264

Spawns two effect 0x516 pairs, twice, at unit's place plus its offset, of the kinds
D_801823DC and D_801823E4 give for trumpCardLevel, with colour scale (func_8017C6A8). arg2 is not
read
================
*/
void func_8017E264( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 scale )
{
    VECTOR pos[2];
    s32 i;

    pos[0] = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos[0], Btl_GetUnitOffset( unit ) );
    func_8017C6A8( scale, scale, 0, 0, 0, 0 );
    for ( i = 0; i < 2; i++ ) {
        func_8017CC44( ctx, pos, D_801823DC[trumpCardLevel], 0x10, arg3, 0x7212, 0x08000000 );
        func_8017CC44( ctx, pos, D_801823E4[trumpCardLevel], 0x10, arg3, 0x7212, 0x08000000 );
    }
}

/*
================
func_8017E390

Command callback: func_8017E264 on unit, 16 frames at colour scale 0x1000
================
*/
s32 func_8017E390( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   s32 arg3 )
{
    func_8017E264( ctx, unit, arg3, 0x10, 0x1000 );
    return 0;
}

/*
================
func_8017E3BC

Command callback: Gfx_SetFade (0xFF, 0xFF, 0xFF to 0xFA, 0xFA, 0xFA), then spawns effect 0x517
from unit to target
================
*/
s32 func_8017E3BC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
    D_80182458.flags = 0x400C003;
    D_80182458.kind = 0x517;
    D_80182458.entryFlags = 2;
    D_80182458.unk_7 = 0x61;
    D_80182458.count = 2;
    D_80182458.records = 1;
    D_80182458.left = 0x40;
    D_80182458.frames = 0x40;
    D_80182458.arg = 0;
    D_80182458.arg2 = 9;
    D_80182458.timer = 0;
    D_80182458.fromLift = 0;
    D_80182458.toLift = 0;
    func_8017C0D4( ctx, unit, target );
    return 0;
}

void func_8017E4C4(void) {
}

/*
================
func_8017E4CC

Effect handler, cdef02's func_8017DCDC with steps of 0x10. Step 1, after the record's delay:
with flag 0x4 colours the unit's object (Btl_SetObjLight, D_8018234C, D_8018236C); each entry with
an object shows its model (Btl_SetModel, flag 0x1 sets its bit 0x1) and the last moves the
record on; with flag 0x2 the first entry steers the light D_80182370 (each of r, g, b up by 0x10
below 0x80 with flags 0x4000, 0x8000, 0x10000, or down by 0x10 to 0; flag 0x20000 sets grey
0x20 with a dark screen and colour matrix 0x800), and looks at its place. Step 2: each entry
places its model and steers the light the same way (not with 0x20000); once btlEffectsLeft is down
to 1 the models are dropped, the record ends and the colours go back
================
*/
void func_8017E4CC( btlCtx_t *ctx, btlEffect_t *rec )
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
            Btl_SetObjLight( Btl_GetUnitObj( unit ), D_8018234C, D_8018236C );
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
                            if ( D_80182370.r < 0x80 ) {
                                D_80182370.r += 0x10;
                            }
                        } else {
                            if ( D_80182370.r ) {
                                D_80182370.r -= 0x10;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80182370.g < 0x80 ) {
                                D_80182370.g += 0x10;
                            }
                        } else {
                            if ( D_80182370.g ) {
                                D_80182370.g -= 0x10;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80182370.b < 0x80 ) {
                                D_80182370.b += 0x10;
                            }
                        } else {
                            if ( D_80182370.b ) {
                                D_80182370.b -= 0x10;
                            }
                        }
                        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                    } else {
                        D_80182370.r = D_80182370.g = D_80182370.b = 0x20;
                        Btl_SetFieldColor( ctx, 0, 0, 0, 0x10, 0 );
                        Btl_SetLightColor( ctx, 0x800, 0x800, 0x800, 0, 0, 2 );
                    }
                    Btl_SetLightColor( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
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
                            if ( D_80182370.r < 0x80 ) {
                                D_80182370.r += 0x10;
                            }
                        } else {
                            if ( D_80182370.r ) {
                                D_80182370.r -= 0x10;
                            }
                        }
                        if ( flags & 0x8000 ) {
                            if ( D_80182370.g < 0x80 ) {
                                D_80182370.g += 0x10;
                            }
                        } else {
                            if ( D_80182370.g ) {
                                D_80182370.g -= 0x10;
                            }
                        }
                        if ( flags & 0x10000 ) {
                            if ( D_80182370.b < 0x80 ) {
                                D_80182370.b += 0x10;
                            }
                        } else {
                            if ( D_80182370.b ) {
                                D_80182370.b -= 0x10;
                            }
                        }
                    }
                    Btl_SetLightColor( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
                    Btl_PlaceLight( ctx, move->pos );
                }
            }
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
func_8017EB3C

Sets the entry's move to start at its place and end moved by the record's btlEffectArgs flags
(unk_10), per axis x, y, z in bits 8-11, 4-7 and 0-3: a distance in units of 0x40, negative
with the top bit; bits 0x4000, 0x2000, 0x1000 take a random part of up to twice that off, and
bits 0x40000, 0x20000, 0x10000 move the start along. Its frames left are its frames plus i, and
the last entry moves the record on. Returns 1
================
*/
s32 func_8017EB3C( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry,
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
func_8017EDD8

Effect handler for objs. Step 1: waits out the record's delay unk_6, then shows each obj entry
and adds what func_8017EB3C returns for it; the record ends when that is 0. Then: each obj
counts down its frames; once inside its move it is shown again on the first frame, pushed by
the record's btlEffectArgs word unk_C (when the flags word has bit 0x1000), moved (func_8017CA70)
and placed, and dropped when its frames or its animation run out. While entries are left the
counter D_801823EC runs, and every 12th count plays sound 0x1B if an obj shows animation 0x50,
0x51, 0x6C, 0x59 or 0x90; else the record ends and takes one from btlEffectsLeft. R36: an
implicit-int definition that falls off its end, as retail does (the branch past the sound test
leaves its delay slot empty), so it is written s32 with no return value
================
*/
s32 func_8017EDD8( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     sound;
    s32                     n;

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
                Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                live += func_8017EB3C( ctx, rec, entry, i );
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
                    n = rec - btlEffects;
                    if ( btlEffectArgs[n].flags & 0x1000 ) {
                        obj->anim.scale.vx += btlEffectArgs[n].arg;
                        obj->anim.scale.vy += btlEffectArgs[n].arg;
                    }
                    func_8017CA70( move );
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
            D_801823EC++;
            if ( sound && D_801823EC % 12 == 0 ) {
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
func_8017F158

Entry step: at step 1 (64 frames) starts the entry still at target's place (plus its offset),
its model in colour slot 2 for the first entry, else 6 (flags 0x4, 0x20), and the last entry
sets bit 0x80 of the record's flags and moves the record on; steps 2-4 (16 frames each) run
func_8017E264 on target with kinds 0, 1, 2 (step 2 first clears flag bit 0x1 and model bit
0x1 and sets the colour scale 0x2000) and Btl_FlinchTargetBy from the unit, which also ends the
entry at step 2 or 3 when trumpCardLevel allows no more steps (0 more at kind 0, 1 at 4, else 2);
step 5 drops the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017F158( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
{
    s32                     n = rec - btlEffects;
    btlMove_t        *move = &entry->move;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    btlUnit_t               *target = btlEffectArgs[n].target;
    s32                     *flags = &btlEffectArgs[n].flags;
    s32                     steps;
    s32                     live;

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
            model->unk_2 = 2;
        } else {
            model->unk_2 = 6;
        }
        model->flags |= 0x24;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
            rec->step++;
        }
        break;
    case 2:
        *flags &= ~0x1;
        model->flags &= ~0x1;
        func_8017C6A8( 0x2000, 0x2000, 0, 0, 0, 0 );
        move->frames = 16;
        move->left = 16;
        func_8017E264( ctx, target, 0, move->left, 0x2000 );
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
        func_8017E264( ctx, target, 1, move->left, 0x2000 );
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
        func_8017E264( ctx, target, 2, move->left, 0x2000 );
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
func_8017F4F8
================
*/
void func_8017F4F8( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        if ( arg1 == 0 ) {
            model->view.rot.vz += 0x64;
        } else {
            model->view.rot.vz -= 0x64;
        }
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = move->left * 2;
        model->flags |= 8;
    }
}

/*
================
func_8017F558

Entry step: at step 1 places the entry still at target's place plus its offset for 32 frames,
the model turned by i * 0x200 in colour slot 2 (flags 0x4, 0x10), and the last entry runs
Btl_SetAnimDone on target's Btl_GetUnitObjId id (1), sets bit 0x80 of the record's flags and moves
the record on; at step 2 drops the entry, and the last one runs Btl_SetAnimDone again (0).
Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017F558( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = 2;
        model->flags |= 0x14;
        live = 1;
        if ( i == rec->count - 1 ) {
            Btl_SetAnimDone( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ), 1 );
            *flags |= 0x80;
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
func_8017F7D8
================
*/
void func_8017F7D8( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    s32 r;

    if ( rec->step - 1 == 1 ) {
        model->view.scale.vy += 0x300;
        r = model->view.scale.vy / 200;
        entry->move.pos.vx = entry->move.from.vx
                               + ( rcos( model->view.rot.vz + 0x400 ) * r / 4096 << 8 );
        entry->move.pos.vy = entry->move.from.vy
                               + ( rsin( model->view.rot.vz + 0x400 ) * r / 4096 << 8 );
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->move.left * 2;
        model->flags |= 8;
    }
}

/*
================
func_8017F8D4

Entry step: at step 1 (12 frames) turns the model (func_8017C8AC), and the last entry sets bit
0x80 of the record's flags and moves the record on; at step 2 (16 frames) the last entry shows
Btl_StartPlainEffect's kind 0, 0x49 at its place and moves the record on; at step 3 (12 frames) the
entry starts from its end toward the place Btl_GetTargetPos gives for unit's command (at height
0), turns the model, and the last sets bit 0x200 and moves the record on; at step 4 (8 frames)
the entry starts from its end, and the last moves its start to that place, spawns kinds 0x6C
and 0x59 there (func_8017CC44) and moves the record on; then (and at step 5) drops the entry.
Returns 1 while the entry lives
================
*/
s32 func_8017F8D4( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
{
    s32                     n = rec - btlEffects;
    btlMove_t        *move = &entry->move;
    s32                     *flags = &btlEffectArgs[n].flags;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    VECTOR                  *pos;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        move->frames = 12;
        move->left = 12;
        func_8017C8AC( entry, model, 0, 0, 0 );
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
        func_8017C8AC( entry, model, 0, 0, 0 );
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags |= 0x200;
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
            func_8017CC44( ctx, pos, 0x6C, 0x10, 0x20, 0x7717, 0 );
            func_8017CC44( ctx, pos, 0x59, 0x10, 0x20, 0x7717, 0 );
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
func_8017FBC8
================
*/
void func_8017FBC8( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    switch ( rec->step - 1 ) {
    case 1:
    case 3:
    case 4:
        model->view.rot.vz += 0x100;
        func_8017CA70( move );
        break;
    case 2:
        model->view.rot.vx -= 0x80;
        model->view.rot.vy = rsin( model->view.rot.vx ) / 8;
        break;
    }
}

/*
================
func_8017FC78

Entry step: at step 1 places the entry on a sphere around target (its place plus its offset,
radius four times its Btl_GetUnitRadius value; turn D_801823F0[i] and pitch D_80182408[i]),
moving in to the centre over 3 frames after i * 3 + 3, the model turned half a turn, white, in
colour slot 6 (flags 0x4, 0x8, 0x10), and the last entry sets bit 0x80 of the record's flags
and moves the record on; at step 2 the last entry clears the bit and moves the record on; at
step 3 drops the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_8017FC78( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        entry->move.from.vx = entry->move.to.vx + rsin( D_801823F0[i] + 0x400 ) * r / 4096;
        entry->move.from.vz = entry->move.to.vz + rcos( D_801823F0[i] + 0x400 ) * r / 4096;
        entry->move.from.vy = entry->move.to.vy - rsin( D_80182408[i] ) * r / 4096;
        func_8017C6E8( entry, model, 0, 0x800, 0 );
        model->unk_2 = 6;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->flags |= 0x1C;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
            rec->step++;
        }
        break;
    case 2:
        live = 1;
        if ( i == rec->count - 1 ) {
            *flags &= ~0x80;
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
func_8017FF10
================
*/
void func_8017FF10( btlCtx_t *ctx, btlEffect_t *rec, s32 arg2,
                    btlEffectEntry_t *entry, btlModel_t *model )
{
    s32 n = rec - btlEffects;
    btlUnit_t *unit = btlEffectArgs[n].unit;
    btlUnit_t *target = btlEffectArgs[n].target;
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        if ( move->left == move->frames - 1 && ( arg2 & 3 ) ) {
            Btl_FlinchTargetBy( ctx, target, unit );
        }
        if ( move->left != 0 ) {
            model->view.scale.vz += 0x2A55;
        }
        func_8017CA70( move );
    }
}

/*
================
func_8017FFE8

Entry step: at step 1 places the entry at its target's place plus its offset as a 12-frame
move that starts 3 frames per entry later, white, with model D_80182420[k] (k the record's
btlEffectArgs word unk_C), and the last entry sets bit 0x80 of the record's flags and moves the
record on; at step 2 drops the entry. Returns 1 while the entry lives (nothing for other
steps)
================
*/
s32 func_8017FFE8( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = D_80182420[k];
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
func_80180194
================
*/
void func_80180194( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    if ( rec->step - 1 == 1 ) {
        model->view.scale.vx += 0x155;
        model->view.scale.vy += 0x155;
    }
}

/*
================
func_801801C8

Entry step: at step 1 places the entry at a random point of a circle around target's place
(radius twice its Btl_GetUnitRadius value, on the ground, rec->unk_4 points), rising by twice its
height over 16 frames after i * 4 + 16, the model white in colour slot 0 (flags 0x4, 0x8), and
the last entry sets bit 0x80 of the record's flags and moves the record on; at step 2 drops
the entry. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_801801C8( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = 0;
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
        break;
    }
    return live;
}

/*
================
func_801804B8
================
*/
void func_801804B8( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    btlMove_t *move = &entry->move;

    if ( rec->step - 1 == 1 ) {
        if ( move->left == 4 ) {
            Snd_Play( 6 );
        }
        func_8017C6E8( entry, model, 0, 0, 0 );
        func_8017CA70( move );
    }
}

/*
================
func_8018053C

Entry step: at step 1 places the model at its target's place on the ground, white, as a
64-frame move, and the last entry plays sound 0x23, sets bit 0x80 of the record's btlEffectArgs
word and moves the record on; at step 2 drops the entry. Returns 1 while the entry lives
(nothing for other steps)
================
*/
s32 func_8018053C( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_2 = 1;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->flags |= 0xC;
        live = 1;
        if ( i == rec->count - 1 ) {
            Snd_Play( 0x23 );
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
func_801806BC
================
*/
void func_801806BC( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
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
func_80180708

Entry step: at step 1 places the model at its target's place on the ground, white, upright
and turned 0x800, as a 16-frame move, and the last entry sets bit 0x80 of the record's
btlEffectArgs word and moves the record on; at step 2 drops the entry. Returns 1 while the entry
lives (nothing for other steps)
================
*/
s32 func_80180708( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
        model->unk_2 = 0;
        model->view.rot.vx = 0x800;
        model->view.rot.vy = 0;
        model->view.rot.vz = 0;
        model->flags |= 0xC;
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
        break;
    }
    return live;
}

/*
================
func_8018088C

At step 2, sound 0x25 when the move has 1 or 4 frames left; entry 0 turns its model to a
random yaw and keeps it in the record's btlEffectArgs word unk_C, the others turn 0x400 past it
================
*/
void func_8018088C( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                    btlModel_t *model )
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
func_80180974

Entry step: at step 1 starts the entry as a 16-frame move from its place (func_8017C8AC, no
turn), and the last entry sets bit 0x80 of the record's flags and moves the record on; at step
2 puts the entry back at its start and drops it, and the last one plays sound 0x1F, starts two
func_8017CC44 bursts at it (kinds 0x3D, or 0x86 and 0x90 with sound 9 when target has state 3)
and runs Btl_FlinchTargetBy on target. Returns 1 while the entry lives (nothing for other steps)
================
*/
s32 func_80180974( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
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
        func_8017C8AC( entry, model, 0, 0, 0 );
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
            rec->step++;
        }
        break;
    case 2:
        entry->move.from = entry->move.to;
        pos = &entry->move.from;
        if ( i == rec->count - 1 ) {
            Snd_Play( 0x1F );
            if ( !Btl_TestBit( target->stateBits, UST_NULLIFY ) ) {
                func_8017CC44( ctx, pos, 0x3D, 6, 0x20, 0x7222, 0 );
                func_8017CC44( ctx, pos, 0x3D, 4, 0x20, 0x7222, 0 );
            } else {
                func_8017CC44( ctx, pos, 0x86, 6, 0x20, 0x7222, 0 );
                func_8017CC44( ctx, pos, 0x90, 4, 0x20, 0x7222, 0 );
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
func_80180BC4
================
*/
void func_80180BC4( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    btlModel_t *model )
{
    if ( rec->step - 1 == 1 ) {
        model->view.rot.vz += 0x100;
        func_8017CA70( &entry->move );
    }
}

INCLUDE_ASM("asm/cdef03/nonmatchings/D4", func_80180C04);
#ifdef NON_MATCHING
/*
================
func_80180C04

Entry step: at step 1 starts the entry at unit's place, moving over i + 16 frames toward the
place Btl_GetTargetPos gives for unit's command, with z i * 0x1400 at the start and that much
further at the end; the model at scale 0x2000 turned by i * 64 + 0x800 (func_8017C6E8), grey
i * 8, in colour slot 7 (flags 0x4, 0x8), and the last entry sets bit 0x80 of the record's
flags and moves the record on; at step 2 the last entry runs Btl_FlinchTargetBy from the unit on
every unit of every group, moves its end to the command's place and spawns kinds 0x50 and 0x51
there (func_8017CC44); then drops the entry. Returns 1 while the entry lives (nothing for other
steps)
NON_MATCHING: first draft, register allocation (159 words, same calls and CFG; built 4 bytes
short). Retail holds ctx $s5, rec $s2, i $s1, entry $s4, the flags pointer $s3, unit $s6 and
live $s7 (set to 1 right after Btl_GetTargetPos, so it lives across the calls); this build sinks
live = 1 and colours the rest differently. Tried: the orders of the initialisers
Lane 67: a target local for the hit unit (lane 57), case 2's locals in its own block, live = 1
first in case 1: all byte-identical to this draft
Lane 104: unit before flags gives EU's prologue (EU 78 -> 45 words, US unchanged). The wall is
sched1: combine leaves live = 1 right after Btl_GetTargetPos, and sched1 sinks it past the
func_8017C6E8 call to the bne (live crosses calls, so nothing ties it); retail keeps it there.
Every placement of live = 1 gives the same bytes. Only a loop note after it holds it (permuter:
every state under 935 is a do { } while ( 0 ); one right after live = 1 gives US 30, EU worse).
Best pointer: a one-pass loop around "move->unk_1C = move->unk_C; move->unk_1C.vz += ..." (with
or without the unk_C.vz store) gives every register in US and EU (6 / 7 words left: live = 1
rises above Btl_GetTargetPos, the 0x2000 store sits before the arguments). A static inline helper or
a plain block there changes nothing; a do-while macro is the only C that gives that loop note,
and nothing else in the overlays shows such a macro: open, not a fakematch to take
================
*/
s32 func_80180C04( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                   btlEffectEntry_t *entry, btlModel_t *model )
{
    btlMove_t        *move = &entry->move;
    s32                     n = rec - btlEffects;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    s32                     *flags = &btlEffectArgs[n].flags;
    btlGroup_t              *group;
    VECTOR                  *pos;
    s32                     live;
    s32                     j;
    s32                     k;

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
        func_8017C6E8( entry, model, ( i << 6 ) + 0x800, 0, 0 );
        model->unk_2 = 7;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = i * 8;
        model->flags |= 0xC;
        if ( i == rec->count - 1 ) {
            *flags |= 0x80;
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
            func_8017CC44( ctx, pos, 0x50, 0x10, 0x20, 0x7525, 0 );
            func_8017CC44( ctx, pos, 0x51, 0x10, 0x20, 0x7525, 0 );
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
func_80180F30
================
*/
void func_80180F30( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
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
        func_8017CA70( move );
    }
}

/*
================
func_80180FC0

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0-2, 4-7, 9-12), func_8017CA70 as the plain step and the light D_80182370; in
step 1 flag 0x20000 also turns the colour matrix down (0x800 instead of 0x2000), flag 0x40000
shows the record's unk_C every third frame, flag 0x400 shows it, and flag 0x2 alone returns the
colours
================
*/
void func_80180FC0( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_8018247C++;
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
                func_8017C6E8( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->count - 1 ) {
                    rec->step++;
                }
                break;
            case 1:
                live += func_8017F558( ctx, rec, i, entry, model );
                break;
            case 2:
                live += func_8017F8D4( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017FC78( ctx, rec, i, entry, model );
                break;
            case 5:
                live += func_80180974( ctx, rec, i, entry, model );
                break;
            case 6:
                live += func_8017FFE8( ctx, rec, i, entry, model );
                break;
            case 7:
                live += func_80180C04( ctx, rec, i, entry, model );
                break;
            case 9:
                live += func_8017F158( ctx, rec, i, entry, model );
                break;
            case 10:
                live += func_801801C8( ctx, rec, i, entry, model );
                break;
            case 11:
                live += func_8018053C( ctx, rec, i, entry, model );
                break;
            case 12:
                live += func_80180708( ctx, rec, i, entry, model );
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80182370.r < 0x80 ) {
                            D_80182370.r += 8;
                        }
                    } else {
                        if ( D_80182370.r ) {
                            D_80182370.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80182370.g < 0x80 ) {
                            D_80182370.g += 8;
                        }
                    } else {
                        if ( D_80182370.g ) {
                            D_80182370.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80182370.b < 0x80 ) {
                            D_80182370.b += 8;
                        }
                    } else {
                        if ( D_80182370.b ) {
                            D_80182370.b -= 8;
                        }
                    }
                    Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                    Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                } else {
                    D_80182370.r = D_80182370.g = D_80182370.b = 0x20;
                    Btl_SetFieldColor( ctx, 0, 0, 0, 0x10, 0 );
                    Btl_SetLightColor( ctx, 0x800, 0x800, 0x800, 0, 0, 2 );
                }
                Btl_SetLightColor( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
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
                    func_8017F7D8( rec, i, entry, model );
                    break;
                case 2:
                    func_8017FBC8( rec, i, entry, model );
                    break;
                case 4:
                    func_8017FF10( ctx, rec, i, entry, model );
                    break;
                case 5:
                    func_80180BC4( rec, i, entry, model );
                    break;
                case 6:
                    func_80180194( rec, i, entry, model );
                    break;
                case 7:
                    func_80180F30( rec, i, entry, model );
                    break;
                case 9:
                    func_8017F4F8( rec, i, entry, model );
                    break;
                case 10:
                    func_801804B8( rec, i, entry, model );
                    break;
                case 11:
                    func_801806BC( rec, i, entry, model );
                    break;
                case 12:
                    func_8018088C( rec, i, entry, model );
                    break;
                }
            } else {
                func_8017CA70( move );
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( flags & ( 0x200 | 0x40000 ) ) {
                if ( ( flags & 0x200 ) || !( move->left % 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, btlEffectArgs[rec - btlEffects].arg, move->pos,
                                   0x7D00 );
                }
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
                case 1:
                    live += func_8017F558( ctx, rec, i, entry, model );
                    break;
                case 2:
                    live += func_8017F8D4( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017FC78( ctx, rec, i, entry, model );
                    break;
                case 5:
                    live += func_80180974( ctx, rec, i, entry, model );
                    break;
                case 6:
                    live += func_8017FFE8( ctx, rec, i, entry, model );
                    break;
                case 7:
                    live += func_80180C04( ctx, rec, i, entry, model );
                    break;
                case 9:
                    live += func_8017F158( ctx, rec, i, entry, model );
                    break;
                case 10:
                    live += func_801801C8( ctx, rec, i, entry, model );
                    break;
                case 11:
                    live += func_8018053C( ctx, rec, i, entry, model );
                    break;
                case 12:
                    live += func_80180708( ctx, rec, i, entry, model );
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80182370.r < 0x80 ) {
                            D_80182370.r += 8;
                        }
                    } else {
                        if ( D_80182370.r ) {
                            D_80182370.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80182370.g < 0x80 ) {
                            D_80182370.g += 8;
                        }
                    } else {
                        if ( D_80182370.g ) {
                            D_80182370.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80182370.b < 0x80 ) {
                            D_80182370.b += 8;
                        }
                    } else {
                        if ( D_80182370.b ) {
                            D_80182370.b -= 8;
                        }
                    }
                }
                Btl_SetLightColor( ctx, D_80182370.r, D_80182370.g, D_80182370.b, 0, 0, 4 );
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
func_80181BB8

Effect handler. Step 1: at 16 frames left shows each entry's model (0x1) at a scale of the
record's btlEffectArgs word unk_C / 60, a quarter of it as the shrink step, and runs
Btl_PlayAnim on the record target's Btl_GetUnitObjId id; counts the frames down, and when they
run out moves the record on with 4 more. Step 2: each model shrinks by its step while its
frames last, then is dropped; when no entry is left, runs func_8017DB58 on the record's units,
ends the record and takes one from btlEffectsLeft (cdgd11's func_8017D490)
================
*/
void func_80181BB8( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    s32                     i;
    s32                     live;
    // RULE-EXCEPTION: R30, scale also holds the shrink step in step 2; a second local for it
    // moves the registers of step 1 (tested)
    s32                     scale;
    s32                     n = rec - btlEffects;
    btlUnit_t               *unit = btlEffectArgs[n].unit;
    btlUnit_t               *target = btlEffectArgs[n].target;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 16 ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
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
            func_8017DB58( ctx, unit, target );
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_80181EE4

Effect handler. Step 1: the record moves on and each entry's model shows (Btl_SetModel, flags
0x1, 0x4, 0x8, model 8, colour 0x80) on a circle around its place: angle i * 0x1000 / n
(unk_1C.vy) at radius 0, Btl_CircleMoveXZ, turned 0x400 - angle, with no width or height scale.
Steps 2 and 3: each model turns on by 0xAA and out by 4 a frame, its height scale is the radius
times 0x80 and its width grows by the move's unk_4; at step 2 an entry reaching 0x2000 turns its
growth round, at step 3 one reaching 0 goes. When none counts as left, step 2 hits each unit of
the groups in ctx->groups.ids (Btl_FlinchTargetBy), runs func_8017CC44 kinds 0x50 and 0x51 at the
place Btl_GetTargetPos gives for the unit's command target and moves on to 3; step 3 ends the record
and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_80181EE4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t burst;
    // R36: declared, unused; cdef07 func_8017D59C uses it at sp+0x60
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlUnit_t               *unit = btlEffectArgs[rec - btlEffects].unit;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    btlGroup_t              *group;
    s32                     i;
    s32                     j;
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
                move = &entry->move;
                move->to.vy = angle;
                move->to.vx = 0;
                move->to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &model->view );
                model->view.rot.vy = -move->to.vy + 0x400;
                model->view.scale.vx = model->view.scale.vy = 0;
                model->unk_2 = 8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                model->flags |= 0xC;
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
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &model->view );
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
                Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &move->from );
                func_8017CC44( ctx, &move->from, 0x50, 0x10, 0x20, 0x7717, 0 );
                func_8017CC44( ctx, &move->from, 0x51, 0x10, 0x20, 0x7717, 0 );
                rec->step = 3;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}
