// btl_upperstart.c -- the battle effects from kind 100: their entries and helpers, the runner
// (btlUpperEffectFns, the overlays' tables) and the starters
// Starts at file offset 0x90B58 of WILDARMS.EXE; split from btl_uppereffect.c (formerly 8CCB8.c)
// in lane 139. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

/* ===== Effects from kind 100: entries, helpers and the runner ===== */

/*
================
Btl_GetEntryObj

The btlModels model (flag 0x2) or the btlAnimObjs object an effect entry names (invented name,
R7); 1 for a model
================
*/
s32 Btl_GetEntryObj( btlEffectEntry_t *entry, btlModel_t **model,
                   btlAnimObj_t **obj )
{
    s32 isModel;

    if ( entry->flags & 0x2 ) {
        isModel = 1;
        *model = &btlModels[entry->objId];
        *obj = NULL;
    } else {
        *model = NULL;
        isModel = 0;
        *obj = &btlAnimObjs[entry->objId];
    }
    return isModel;
}

/*
================
Btl_StartEntryAnim

Starts the animation of obj for an effect entry: entry arg2, shown arg3, loops by the entry's
flags (invented name, R7)
================
*/
void Btl_StartEntryAnim( btlEffectEntry_t *entry, btlAnimObj_t *obj, s32 arg2, s32 arg3 )
{
    obj->anim.entry = arg2;
    obj->anim.entrySet = -1;
    obj->anim.shown = arg3;
    if ( entry->flags & 0x4 ) {
        obj->anim.loops = entry->arg + 1;
    } else {
        obj->anim.loops = 2;
    }
    if ( entry->flags & 0x8 ) {
        obj->flags |= 0x2;
    }
    if ( entry->flags & 0x10 ) {
        obj->flags |= 0x4;
    }
    if ( entry->flags & 0x20 ) {
        obj->flags |= 0x8;
    }
}

/*
================
Btl_FreeEffectObjs

Frees the btlAnimObjs objects of an effect's entries in use (invented name, R7)
================
*/
void Btl_FreeEffectObjs( btlEffect_t *effect )
{
    btlEffectEntry_t    *entry = effect->entries;
    s32                 i;

    for ( i = 0; i < effect->count; i++, entry++ ) {
        if ( entry->flags & 0x1 ) {
            entry->flags &= ~0x1;
            btlAnimObjs[entry->objId].flags = 0;
        }
    }
}

/*
================
Btl_CircleMoveXZ

The x and z of the move's current point: its start plus a radius r at angle, in 24.8 (invented
name, R7)
================
*/
btlMove_t *Btl_CircleMoveXZ( btlMove_t *move, s32 angle, s32 r )
{
    move->pos.vx = move->from.vx + ( ( rcos( angle ) * r / 4096 ) << 8 );
    move->pos.vz = move->from.vz + ( ( rsin( angle ) * r / 4096 ) << 8 );
    return move;
}

/*
================
Btl_CircleMoveXY

The same in x and y, z kept
================
*/
btlMove_t *Btl_CircleMoveXY( btlMove_t *move, s32 angle, s32 r )
{
    move->pos.vx = move->from.vx + ( ( rcos( angle ) * r / 4096 ) << 8 );
    move->pos.vy = move->from.vy + ( ( rsin( angle ) * r / 4096 ) << 8 );
    move->pos.vz = move->from.vz;
    return move;
}

/*
================
Btl_AngleToPoint

The angle from (x0, y0) to (x1, y1), by catan (the form of btl_model's Btl_AngleTo; invented name,
R7). Nothing calls it
================
*/
s32 Btl_AngleToPoint( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    s32 dx;
    s32 dy;

    dx = x1 - x0;
    dy = y1 - y0;
    if ( dx == 0 ) {
        return 0;
    }
    if ( dy == 0 ) {
        return dx > 0 ? 0x400 : -0x400;
    }
    if ( dy < 0 ) {
        dy = -dy;
        return catan( ( dy << 12 ) / dx ) & 0xFFF;
    }
    return catan( ( dx << 12 ) / dy ) & 0xFFF;
}

/*
================
Btl_Bezier

The quadratic Bezier of p0, p1 and p2 at t (0..512; invented name, R7)
================
*/
s32 Btl_Bezier( s32 p0, s32 p1, s32 p2, s32 t )
{
    s32 u = 512 - t;
    s32 a;
    s32 b;
    s32 c;

    a = u * u * p0 / 0x40000;
    b = u * ( t << 1 ) * p1 / 0x40000;
    c = t * t * p2 / 0x40000;
    return a + b + c;
}

/*
================
Btl_StartPlainEffect

Starts a one-entry effect of kind 100 (Btl_EffectPlain) at pos, its timer set to time (invented
name, R7)
================
*/
void Btl_StartPlainEffect( btlCtx_t *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time )
{
    btlEffectEntry_t    entry;
    s32                 i;

    entry.flags = arg1;
    entry.gfxId = arg2;
    entry.move.from = pos;
    i = Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &entry );
    if ( i >= 0 ) {
        btlEffects[i].timer = time;
    }
}

/*
================
Btl_FlinchTargetBy

Btl_FlinchTargetsBy on target alone, with the unit it comes from (invented name, R7)
================
*/
void Btl_FlinchTargetBy( btlCtx_t *ctx, btlUnit_t *target, btlUnit_t *unit )
{
    Btl_FlinchTargetsBy( ctx, target->group, target->slot, unit );
}

/*
================
Btl_StartUpperEffect

Starts an effect of kind (from 100: btlUpperEffectFns and the battle overlays' tables) with the
n entries (invented name, R7): takes the first free one of the 32 effect records (btlEffects),
copies the entries in (marked in use, each with its place from Btl_FindFreeObjUp, its move
starting where it starts) and resets their models or objects (Btl_GetEntryObj); returns the
record's index, or -1 when none is free or Btl_FindFreeObjUp has no place. The counterpart of
btl_effect's Btl_StartEffect
================
*/
s32 Btl_StartUpperEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries )
{
    btlEffect_t         *rec = btlEffects;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    s32                 i;
    s32                 j;

    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->step != 0 ) {
            continue;
        }
        rec->kind = kind;
        rec->count = n;
        for ( j = 0, entry = rec->entries; j < rec->count; j++, entry++, entries++ ) {
            entry->flags = entries->flags | 0x1;
            entry->gfxId = entries->gfxId;
            entry->arg = entries->arg;
            if ( j != 0 ) {
                if ( ( entry->objId = Btl_FindFreeObjUp( ctx, rec->entries[j - 1].objId + 1, rec,
                                                         j ) ) == 0xFF ) {
                    return -1;
                }
            } else {
                if ( ( entry->objId = Btl_FindFreeObjUp( ctx, 0, rec, 0 ) ) == 0xFF ) {
                    return -1;
                }
            }
            entry->move = entries->move;
            entry->move.pos = entry->move.from;
        }
        for ( j = 0, entry = rec->entries; j < rec->count; j++, entry++ ) {
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->used = 1;
                model->flags &= ~0x1;
                model->flags &= ~0x4;
                Gfx_ResetView( &model->view );
            } else {
                obj->flags = 1;
                obj->anim.shown = 0;
                obj->anim.scale.vy = 0x1000;
                obj->anim.scale.vx = 0x1000;
            }
        }
        rec->step = 1;
        btlEffectsLeft++;
        return i;
    }
    return -1;
}

/*
================
Btl_RunUpperEffects

Runs the handler of each effect record in the list btlEffectList (up to 32, -1 ends) by its kind
(invented name, R7): 100..110 btlUpperEffectFns (btl_uppereffect), from 200 on the battle overlay's
table of its hundred, from 1500 btlOverlayEffectFns; kinds below 100 are btl_effect's
(Btl_RunEffects)
================
*/
// R36: falls off the end, as retail ($v0 is live at the exit), like btl_effect's Btl_RunEffects
s32 Btl_RunUpperEffects( btlCtx_t *ctx )
{
    btlEffect_t         *rec;
    s32                 i;

    for ( i = 0; i < 32; i++ ) {
        if ( btlEffectList[i] == -1 ) {
            break;
        }
        rec = &btlEffects[btlEffectList[i]];
        if ( rec->kind >= FXKIND_OVERLAY ) {
            btlOverlayEffectFns[rec->kind - FXKIND_OVERLAY]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF01 ) {
            cdef01EffectFns[rec->kind - FXKIND_CDEF01]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF03 ) {
            cdef03EffectFns[rec->kind - FXKIND_CDEF03]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF12 ) {
            cdef12EffectFns[rec->kind - FXKIND_CDEF12]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF09 ) {
            cdef09EffectFns[rec->kind - FXKIND_CDEF09]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF02 ) {
            cdef02EffectFns[rec->kind - FXKIND_CDEF02]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF00 ) {
            cdef00EffectFns[rec->kind - FXKIND_CDEF00]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF05 ) {
            cdef05EffectFns[rec->kind - FXKIND_CDEF05]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF11 ) {
            cdef11EffectFns[rec->kind - FXKIND_CDEF11]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF10 ) {
            cdef10EffectFns[rec->kind - FXKIND_CDEF10]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF08 ) {
            cdef08EffectFns[rec->kind - FXKIND_CDEF08]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF07 ) {
            cdef07EffectFns[rec->kind - FXKIND_CDEF07]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF04 ) {
            cdef04EffectFns[rec->kind - FXKIND_CDEF04]( ctx, rec );
        } else if ( rec->kind >= FXKIND_CDEF06 ) {
            cdef06EffectFns[rec->kind - FXKIND_CDEF06]( ctx, rec );
        } else if ( rec->kind >= FXKIND_PLAIN ) {
            btlUpperEffectFns[rec->kind - FXKIND_PLAIN]( ctx, rec );
        }
    }
}

/* ===== Effects from kind 100: their starters ===== */

/*
================
Btl_StartBurst

Starts count effects of kind 101 (Btl_EffectBurst), n entries each at unit (arg5 on every fourth
below kind 16, arg6 on the rest), four frames apart (invented name, R7)
================
*/
s32 Btl_StartBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5, s32 arg6 )
{
    btlEffectEntry_t    entries[16];
    s32                 i;
    s32                 phase;
    s32                 k;
    btlEffect_t         *effect;

    for ( i = 0; i < n; i++ ) {
        phase = i;
        if ( arg2 < 16 ) {
            phase = i & 3;
        }
        entries[i].flags = 0;
        entries[i].gfxId = phase == 0 ? arg5 : arg6;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, FXKIND_BURST, n, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 4;
            btlEffectArgs[k].unit = unit;
            btlEffectArgs[k].flags = arg2;
        }
    }
    return 0;
}

/*
================
Btl_StartFadingBurst

Starts count effects of kind 101 (Btl_EffectBurst) at unit, the first with n entries and each
later one with one less, five frames apart (invented name, R7)
================
*/
s32 Btl_StartFadingBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5 )
{
    btlEffectEntry_t    entries[16];
    s32                 i;
    s32                 k;
    btlEffect_t         *effect;

    for ( i = 0; i < n; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = arg5;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, FXKIND_BURST, n - i, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 5;
            btlEffectArgs[k].unit = unit;
            btlEffectArgs[k].flags = arg2;
        }
    }
    return 0;
}

/*
================
Btl_StartModelBurst

Starts count effects of kind 102 (Btl_EffectModelBurst), n entries each at unit with model frame
arg2, five frames apart (invented name, R7)
================
*/
s32 Btl_StartModelBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n )
{
    btlEffectEntry_t    entries[10];
    s32                 i;
    s32                 k;
    btlEffect_t         *effect;

    for ( i = 0; i < n; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.left = arg2;
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, FXKIND_MODEL_BURST, n, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 5;
        }
    }
    return 0;
}

/*
================
Btl_StartScatteredBurst

Starts count effects of kind 101 (Btl_EffectBurst), n entries each, scattered at random around
unit's start position plus slot 3 of the battle file's first group (by the size of the unit's
Btl_SizeKindRadius, and up by its Btl_GetUnitHeight over 4); entries alternate arg6 and arg5. With
one started, sound 9 (Snd_Play; invented name, R7)
================
*/
s32 Btl_StartScatteredBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                   s32 arg5, s32 arg6 )
{
    btlEffectEntry_t     entries[16];
    btlFileSlot_t *slot = &btlFile->groups[0].slots[3];
    s32                  size;
    s32                  depth;
    s32                  i;
    s32                  k;
    btlEffect_t          *effect;
    s32                  sound = -1;

    size = Btl_SizeKindRadius( Btl_GetUnitSizeKind( unit ) );
    depth = Btl_GetUnitHeight( unit ) / 4;
    for ( i = 0; i < n; i++ ) {
        entries[i].flags = 0;
        if ( i & 1 ) {
            entries[i].gfxId = arg5;
        } else {
            entries[i].gfxId = arg6;
        }
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        entries[i].move.from.vx = ( unit->home.vx + slot->x ) << 8;
        entries[i].move.from.vy = ( unit->home.vy + slot->y ) << 8;
        entries[i].move.from.vz = ( unit->home.vz + slot->z ) << 8;
        entries[i].move.from.vx += rand() % size - size / 2;
        entries[i].move.from.vz += rand() % size - size / 2;
        entries[i].move.from.vy -= rand() % depth;
    }
    for ( i = 0; i < count; i++ ) {
        k = Btl_StartUpperEffect( ctx, FXKIND_BURST, n, entries );
        if ( k >= 0 ) {
            effect = &btlEffects[k];
            effect->timer = i * 4;
            btlEffectArgs[k].unit = unit;
            btlEffectArgs[k].flags = arg2;
            sound = 9;
        }
    }
    if ( sound >= 0 ) {
        Snd_Play( 9 );     // the constant: retail loads 9 here, not sound
    }
    return 0;
}

/*
================
Btl_StartRudyFinish

The burst on a monster beaten by Rudy's ARM (invented name, R7)
================
*/
void Btl_StartRudyFinish( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, unit, 0, 2, 7, 0x51, 0x50 );
}

/*
================
Btl_StartJackFinish

The burst on a monster beaten by Jack's Fast Draw (invented name, R7)
================
*/
void Btl_StartJackFinish( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x34 );
    Btl_StartBurst( ctx, unit, 1, 2, 7, 0x6B, 0x24 );
    Btl_StartFadingBurst( ctx, unit, 1, 1, 10, 0x50 );
}

/*
================
Btl_StartCeciliaFinish

The burst on a monster beaten by Cecilia's spell, or a Guardian (invented name, R7)
================
*/
void Btl_StartCeciliaFinish( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x34 );
    Btl_StartBurst( ctx, unit, 2, 2, 7, 0x52, 0x27 );
    Btl_StartFadingBurst( ctx, unit, 2, 2, 7, 0x50 );
}

/*
================
Btl_StartRunFailedMark

Starts a one-entry effect of kind 100 above unit, for 30 frames: a party unit that failed to run
away (Btl_StateRunFailed; invented name, R7)

R36: falls off the end, like retail
================
*/
s32 Btl_StartRunFailedMark( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t    entry;
    s32                 i;
    btlEffect_t         *effect;

    entry.flags = 0;
    entry.gfxId = 0x12;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vy -= 0x1800 + Btl_GetUnitHeight( unit );
    i = Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 30;
    }
}

/*
================
Btl_StartRing

Starts a one-entry effect of kind 104 (Btl_EffectRing) at unit (invented name, R7)
================
*/
s32 Btl_StartRing( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 time )
{
    btlEffectEntry_t    entry;
    s32                 i;
    btlEffect_t         *effect;

    entry.flags = 4;
    entry.gfxId = arg2;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.left = 0;
    i = Btl_StartUpperEffect( ctx, FXKIND_RING, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = time;
        effect->entries[0].move.to.vz = Btl_SizeKindRadius( Btl_GetUnitSizeKind( unit ) ) / 256;
    }
    return 0;
}

/*
================
Btl_StartCastRing

The ring around unit as it casts a spell (invented name, R7)
================
*/
void Btl_StartCastRing( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, unit, 0x48, 0x49 );
}

/*
================
Btl_StartAbsorbableCastRing

The same ring for a spell that can be absorbed (spellDef_t.absorbable), in other colours (invented
name, R7)
================
*/
void Btl_StartAbsorbableCastRing( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 0x27 );
    Btl_StartRing( ctx, unit, 0x4A, 0x4B );
}

/*
================
func_800A2C54

Empty
================
*/
void func_800A2C54( void )
{
}

/*
================
Btl_StartSpiral

Starts a one-entry effect of kind 103 (Btl_EffectSpiral) at unit's top, with sound 0x31 (invented
name, R7)
================
*/
s32 Btl_StartSpiral( btlCtx_t *ctx, btlUnit_t *unit, s32 id )
{
    btlEffectEntry_t    entry;
    // decision B2: cdef06 Btl_SpawnHeal is the same template (entries at the unit's top, then
    // the record's timer and Btl_GetUnitRadius / 256)
    // R36: declared, unused; cdef06 Btl_SpawnHeal uses its entries[1] at sp+0x50
    btlEffectEntry_t    next;
    s32                 i;
    btlEffect_t         *effect;

    Snd_Play( 0x31 );
    entry.flags = 4;
    entry.gfxId = 0x3B;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.from.vy -= Btl_GetUnitHeight( unit );
    entry.move.left = 0;
    i = Btl_StartUpperEffect( ctx, FXKIND_SPIRAL, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 60;
        effect->entries[0].move.to.vz = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
Btl_StartHitBurst

The burst on a unit hit (UNITH_REACT; invented name, R7)
================
*/
void Btl_StartHitBurst( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_StartBurst( ctx, unit, 0x11, 1, 8, 10, 60 );
}

/*
================
Btl_StartElementBurst

Btl_StartModelBurst with the elementBurstFrames entry of the lowest element bit set in bits (the
attackElements of the unit that hit; invented name, R7)

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartElementBurst( btlCtx_t *ctx, btlUnit_t *unit, u8 bits )
{
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        if ( ( bits >> i ) & 1 ) {
            break;
        }
    }
    if ( i < 8 ) {
        Btl_StartModelBurst( ctx, unit, elementBurstFrames[i], 2, 10 );
    }
}

/*
================
Btl_StartCriticalBurst

The larger one of a critical hit, with Btl_FlashCritical (invented name, R7)
================
*/
void Btl_StartCriticalBurst( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_StartBurst( ctx, unit, 0x11, 1, 10, 11, 60 );
    Btl_StartFadingBurst( ctx, unit, 0x12, 1, 10, 0x50 );
}

/*
================
Btl_StartEnterEffect

Starts a one-entry effect of kind 100 at unit, for 0x7D00 frames: a party unit as it lands at the
start of a battle (Btl_StatePartyEnter; invented name, R7)

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartEnterEffect( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t    entry;
    s32                 i;
    btlEffect_t         *effect;

    entry.flags = 8;
    entry.gfxId = 12;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    i = Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 0x7D00;
    }
}

/*
================
Btl_StartAbsorbEffect

Starts an effect of kind 105 (Btl_EffectAbsorb) with 16 entries at target, the first nearer
(invented name, R7): btl_unit's Btl_TryAbsorbMagic (ABIL_ABSORB_MAGIC) and UST_SUCTION
================
*/
s32 Btl_StartAbsorbEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t    entries[16];
    s32                 i;
    btlEffect_t         *effect;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = i == 0 ? 0x55 : 0x56;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        entries[i].move.from.vz += i == 0 ? 0x8000 : 0xA000;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    i = Btl_StartUpperEffect( ctx, FXKIND_ABSORB, 16, entries );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 16;
        btlEffectArgs[i].unit = target;
    }
    return 0;
}

/*
================
Btl_StartReflectEffect

Starts a three-entry effect of kind 107 (Btl_EffectReflect) at target: its centre, above and
below (invented name, R7): btl_spellcmd's spells show it once per unit under UST_REFLECT
================
*/
s32 Btl_StartReflectEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t    entries[3];
    s32                 i;

    for ( i = 0; i < 3; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = i != 0 ? 0x40 : 0x41;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        switch ( i ) {
        case 1:
            entries[1].move.from.vy -= 0x2800;
            break;
        case 2:
            entries[2].move.from.vy += 0x2800;
            break;
        }
    }
    Btl_StartUpperEffect( ctx, FXKIND_REFLECT, 3, entries );
    return 0;
}

/*
================
Btl_StartAwakenEffect

Starts two effects of kind 106 (Btl_EffectAwaken): one entry high above, then five (invented
name, R7): the act of btl_spellcmd's Btl_SpellCmdAwaken

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartAwakenEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t    entry;
    btlEffectEntry_t    entries[5];
    s32                 i;
    s32                 k;
    btlEffect_t         *effect;

    entry.flags = 2;
    entry.gfxId = 0x52;
    entry.move.from.vz = 0;
    entry.move.from.vx = 0;
    entry.move.from.vy = -0x20000;
    k = Btl_StartUpperEffect( ctx, FXKIND_AWAKEN, 1, &entry );
    if ( k >= 0 ) {
        effect = &btlEffects[k];
        effect->timer = 60;
    }
    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = i + 0x43;
        entries[i].arg = 0;
        entries[i].move.from.vz = 0;
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = entry.move.from.vy;
        entries[i].move.left = rand() & 3;
    }
    k = Btl_StartUpperEffect( ctx, FXKIND_AWAKEN, 5, entries );
    if ( k >= 0 ) {
        effect = &btlEffects[k];
        effect->timer = 60;
        effect->entries[0].move.to.vz = 0x30;
    }
}

/*
================
func_800A32A4

Starts a one-entry effect of kind 109 (func_800A5AC4) from unit to target, at ground level

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 func_800A32A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t    entry;
    s32                 i;
    btlEffect_t         *effect;

    entry.flags = 4;
    entry.gfxId = 0x68;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.from.vy = 0;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    i = Btl_StartUpperEffect( ctx, 0x6D, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 0;
        btlEffectArgs[i].unit = unit;
        btlEffectArgs[i].target = target;
    }
}

/*
================
Btl_StartDummyDollEffect

Starts a one-entry effect of kind 108 (Btl_EffectDummyDoll) above target, for 12 frames, from unit
(invented name, R7): the act of btl_spellcmd's Btl_SpellCmdDummyDoll, and btl_party's Btl_PartyReact
each time the doll takes a hit (unit NULL once its UST_DUMMY_DOLL value is used up)
================
*/
s32 Btl_StartDummyDollEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t    entry;
    s32                 i;
    btlEffect_t         *effect;

    entry.flags = 2;
    entry.gfxId = 0x42;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy -= 0x1400;
    i = Btl_StartUpperEffect( ctx, FXKIND_DUMMY_DOLL, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 12;
        btlEffectArgs[i].unit = unit;
        btlEffectArgs[i].target = target;
    }
    return 0;
}

/*
================
func_800A34B0

Sound 9 and a burst on unit; no caller
================
*/
void func_800A34B0( btlCtx_t *ctx, btlUnit_t *unit )
{
    Snd_Play( 9 );
    Btl_StartBurst( ctx, unit, 0, 1, 16, 0x8D, 0x84 );
}

/*
================
Btl_StartFadeOut

Starts a one-entry effect of kind 110 (Btl_EffectFadeOut) from unit to target, at ground level
(invented name, R7): btl_monster's Btl_MonsterBeaten for a unit whose def->flags has MONF_BOSS

R36: falls off the end, like retail ($v0 stays live at the exit)
================
*/
s32 Btl_StartFadeOut( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t    entry;
    s32                 i;
    btlEffect_t         *effect;

    entry.flags = 4;
    entry.gfxId = 0x68;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    entry.move.from.vy = 0;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    entry.move.to.vy = 0;
    i = Btl_StartUpperEffect( ctx, FXKIND_FADE_OUT, 1, &entry );
    if ( i >= 0 ) {
        effect = &btlEffects[i];
        effect->timer = 0;
        btlEffectArgs[i].unit = unit;
        btlEffectArgs[i].target = target;
    }
}
