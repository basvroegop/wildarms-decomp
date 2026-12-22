// btl_uppereffect.c -- the battle effects from kind 100 and the menu screen stack
// Starts at file offset 0x90B58 of WILDARMS.EXE; split in lane 139, which cut btl_armhit.c,
// btl_fastdrawhit.c, btl_enemyhit.c and btl_guardianhit.c from the start of this file (formerly
// 8CCB8.c). The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

// .sdata
RECT    editorTileRect = { 8, 16, 160, 208 };
RECT    editorPickRect = { 168, 16, 144, 208 };
RECT    editorFrameRect = { 192, 36, 96, 48 };
RECT    cardAskRect = { 56, 80, 208, 80 };
RECT    cardOneRect = { 8, 64, 304, 48 };
RECT    cardTwoRect = { 8, 120, 304, 48 };
RECT    cardIconsRect = { 0, 0, 32, 32 };
RECT    saveSlotsRect = { 16, 56, 288, 96 };
RECT    saveInfoRect = { 16, 152, 288, 48 };
RECT    saveAskRect = { 80, 72, 160, 64 };

s16     screenDepth;                /* .sbss commons: this unit reaches them through $gp */
s16     saveSlot;
s16     saveCard;

// .sbss, in retail order (Btl_EffectRing and func_800A5AC4 reach effectLightColor's bytes as $gp +
// 1 and + 2, which aspsx does only in the unit's own section, never in a common)
static CVECTOR effectLightColor;  // a colour, r = g = b (Btl_EffectRing, func_800A5AC4)
// R36: declared, unused; nothing reads or writes these 4 bytes, and EU's .sbss has the same gap
// between the colour and the flag (gp + 0x9E4, make eucheck's counterparts of the users)
static s32     D_800D2B24;
static s16     screenReenter;  // set while Menu_LeaveScreen enters the screen below again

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
(invented name, R7): 100..110 this unit's btlUpperEffectFns, from 200 on the battle overlay's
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

/* ===== Effects from kind 100: the handlers (btlUpperEffectFns) ===== */

/*
================
Btl_EffectPlain

The handler of the effects of kind 100 (invented name, R7): on its first step it shows each entry
in use; then it counts the timer down and frees the entries whose objects are done, ending the
effect when none is left
================
*/
void Btl_EffectPlain( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                Btl_PlaceView( &entry->move, &model->view );
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            } else if ( obj->flags ) {
                if ( rec->timer <= 0 || !obj->anim.shown ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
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
Btl_ScatterEntry

Places an entry at pos, moved by a random step of up to 31 << 8 per axis times spread; its second
point is a further step of 4 (or 0/1 by spread) times that (invented name, R7)
================
*/
void Btl_ScatterEntry( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread )
{
    s32 scale = 4;
    s32 r;
    s32 m;
    s32 d;

    if ( far == 0 ) {
        scale = spread != 0;
    }
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vx = entry->move.pos.vx = pos.vx + d * spread;
    entry->move.to.vx = entry->move.pos.vx + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vy = entry->move.pos.vy = pos.vy + d * spread;
    entry->move.to.vy = entry->move.pos.vy + d * scale;
    r = rand();
    m = r & 0x1F;
    if ( r & 0x20 ) {
        d = m << 8;
    } else {
        d = -( m << 8 );
    }
    entry->move.from.vz = entry->move.pos.vz = pos.vz + d * spread;
    entry->move.to.vz = entry->move.pos.vz + d * scale;
}

/*
================
Btl_EffectBurst

The handler of the effects of kind 101 (the bursts of Btl_StartBurst; invented name, R7): after the
timer, on its first step it shows each entry around the first entry's start (Btl_ScatterEntry; by
fours when the record's btlEffectArgs flags are below 16), the models at three times their size
with a random frame, each starting one frame after the one before; with flags 2 the unit's object
takes Btl_SetObjPlainLight. Then it turns the models (the faster the less time is left), shrinks
them and moves the entries, freeing the done ones; below 16 it also shrinks the unit's object back
================
*/
void Btl_EffectBurst( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlObj_t            *unitObj;
    VECTOR              pos;
    s32                 arg;
    s32                 phase;
    s32                 done;
    s32                 i;
    s32                 live;
    s32                 frame;

    arg = btlEffectArgs[rec - btlEffects].flags;
    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.from;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            phase = i;
            if ( arg < 16 ) {
                phase = i & 3;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags &= ~0x1;
                model->flags |= 0x4;
                frame = rand() % 7;
                model->clutRow = frame;
                model->view.scale.vz = model->view.scale.vy = model->view.scale.vx = 0x3000;
                Btl_ScatterEntry( entry, pos, i, arg < 16 );
                entry->move.ease = i + 1;
                entry->move.frames = 20;
                entry->move.left = 20;
                Btl_PlaceView( &entry->move, &model->view );
                rec->timer = 20;
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                Btl_ScatterEntry( entry, pos, phase, arg < 16 );
                entry->move.ease = i + 1;
                entry->move.left = entry->move.frames = phase ? 16 : 8;
                Btl_PlaceView( &entry->move, &obj->view );
            }
        }
        if ( arg == 2 ) {
            // RULE-EXCEPTION: R25, a callee without a parameter list (btl_target.h)
            Btl_SetObjPlainLight( Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit ) );
        }
        return;
    }
    live = 0;
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
            model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
            if ( model->view.scale.vx != 0 ) {
                model->view.scale.vx -= 0x200;
                model->view.scale.vy -= 0x200;
                model->view.scale.vz -= 0x200;
            }
            if ( entry->move.ease != 0 ) {
                if ( --entry->move.ease == 0 ) {
                    model->flags |= 0x1;
                }
                live++;
            } else {
                done = Btl_StepMove( &entry->move );
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( done ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
            }
        } else if ( entry->move.ease != 0 ) {
            if ( --entry->move.ease == 0 ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
            }
            live++;
        } else {
            Btl_StepMove( &entry->move );
            Btl_PlaceView( &entry->move, &obj->view );
            if ( obj->flags ) {
                if ( !obj->anim.shown ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    live++;
                }
            }
        }
    }
    if ( arg < 16 ) {
        // RULE-EXCEPTION: R25, a callee without a parameter list (btl_target.h)
        unitObj = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].unit );
        if ( unitObj->view.scale.vx > 0 ) {
            live++;
            if ( ( unitObj->view.scale.vy -= 0x80 ) <= 0 ) {
                unitObj->view.scale.vy = 0;
                unitObj->view.scale.vx -= 0x100;
                if ( ( unitObj->view.scale.vz -= 0x100 ) <= 0 ) {
                    live--;
                    unitObj->view.scale.vz = 0;
                    unitObj->view.scale.vx = 0;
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
Btl_EffectModelBurst

The handler of the effects of kind 102 (Btl_StartModelBurst; invented name, R7): after the timer, on
its first step it shows each entry's model at three times its size, turned at random, and places it
around the first entry's end (Btl_ScatterEntry), each 20 frames long; then it turns the models a
little more each frame (the faster the less time is left), shrinks them and moves them, freeing them
at the end
================
*/
void Btl_EffectModelBurst( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    VECTOR              pos;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            Btl_SetModel( entry->objId, entry->gfxId );
            model->flags |= 0x1;
            if ( entry->move.left >= 0 ) {
                model->flags |= 0x4;
                model->clutRow = entry->move.left;
            }
            model->view.scale.vz = model->view.scale.vy = model->view.scale.vx = 0x3000;
            model->view.rot.vx = model->view.rot.vy = model->view.rot.vz = rand() & 0xFFF;
            Btl_ScatterEntry( entry, pos, i, 1 );
            entry->move.frames = 20;
            entry->move.left = 20;
            Btl_PlaceView( &entry->move, &model->view );
            rec->timer = 20;
        }
        return;
    }
    live = 0;
    if ( rec->timer < 0x7D00 ) {
        rec->timer--;
    }
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
            continue;
        }
        model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
        model->view.scale.vx -= 0x266;
        model->view.scale.vy -= 0x266;
        model->view.scale.vz -= 0x266;
        Btl_StepMove( &entry->move );
        Btl_PlaceView( &entry->move, &model->view );
        if ( model->used ) {
            if ( rec->timer <= 0 ) {
                entry->flags &= ~0x1;
                model->used = 0;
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

/*
================
Btl_EffectSpiral

The handler of the effects of kind 103 (Btl_StartSpiral; invented name, R7): from timer 60 down it
waits, then shows the entries 32 frames long, the models stretched in y and the objects on a circle
around the first entry (Btl_CircleMoveXZ), evenly spaced; then it spins the models, and the objects
circle inwards and rise, with a trail of Btl_StartPlainEffect, freeing them at the centre

The unused 0x40 bytes at sp+0x20 are a declared entry (decision B2: its twin Btl_EffectAwaken fills
one at sp+0x10, the same slot among its locals)
================
*/
void Btl_EffectSpiral( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10, the same slot among its locals
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    btlMove_t           *move;
    s32                 step;
    s32                 angle;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 60 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                model->view.scale.vy = 0x800;
                move = &entry->move;
                move->to.vy = 0;
                move->frames = 32;
                move->left = 32;
                move->from.vx = move->pos.vx;
                move->to.vx = move->pos.vx;
                move->from.vy = move->pos.vy;
                move->from.vz = move->pos.vz;
                move->to.vz = move->pos.vz;
                Btl_PlaceView( move, &model->view );
                rec->timer = 32;
            } else {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        return;
    }
    rand();
    live = 0;
    entry = rec->entries;
    for ( i = 0; i < rec->count; i++, entry++ ) {
        if ( !( entry->flags & 0x1 ) ) {
            continue;
        }
        if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
            rec->timer--;
            Btl_StepMove( &entry->move );
            model->view.rot.vy += 0x100;
            Btl_PlaceView( &entry->move, &model->view );
            if ( model->used ) {
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                } else {
                    live++;
                }
            }
        } else {
            obj = &btlAnimObjs[entry->objId];
            if ( obj->anim.shown && obj->flags ) {
                move = &entry->move;
                move->pos.vy -= 0x100;
                move->to.vy += 0x100;
                move->to.vz -= 2;
                if ( move->to.vz > 0 ) {
                    live++;
                    Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                    Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                } else {
                    move->to.vz = 0;
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                }
            }
        }
    }
    if ( !live ) {
        rec->step = 0;
        btlEffectsLeft--;
        Btl_FreeEffectObjs( rec );
    }
}

/*
================
Btl_EffectRing

The handler of the effects of kind 104 (Btl_StartRing; invented name, R7): step 1 shows the entries'
objects (kind gfxId, 1) on a circle around the first entry (Btl_CircleMoveXZ), evenly spaced from a
quarter turn, and sets the colours; later steps turn each shown object further round, with a trail
of Btl_StartPlainEffect (kind timer), until it has gone once round; when none is left the record
ends, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs) and the colours go back. While
the record runs, the camera looks at the first entry's place
================
*/
void Btl_EffectRing( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10, the same slot among its locals
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    btlMove_t           *move;
    s32                 step;
    s32                 angle;
    s32                 i;
    s32                 live;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0x400;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        effectLightColor.r = effectLightColor.g = effectLightColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, effectLightColor.r, effectLightColor.g, effectLightColor.b, 0, 0,
                           4 );
        Btl_StopLight( ctx );
    } else {
        rand();
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->objId];
                if ( obj->anim.shown ) {
                    move = &entry->move;
                    move->to.vy += 0x100;
                    if ( move->to.vy < 0x1400 ) {
                        live++;
                        Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                                       &obj->view );
                        Btl_StartPlainEffect( ctx, 0, rec->timer, move->pos, 0x7D00 );
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
    }
    Btl_PlaceLight( ctx, rec->entries[0].move.pos );
}

/*
================
Btl_EffectAbsorb

The handler of the effects of kind 105 (Btl_StartAbsorbEffect; invented name, R7): shows the model
of each entry in use, turned half a turn about y, in the record's colour: the first at its place on
the ground, the others hidden and scattered at random around it (x -0x40..0x3F, y up to 0x3F higher,
z 0..0x7F, in << 9 units) with a delay of their index and 4..11 << 10 frames. Then each model waits
out its delay and shows; all but the first fall by move.left a frame; the colours fade by the
record's step (its timer): up to 0x80 (step 2), then, with the step negated, down to 0 (step 3),
when the record ends and takes one from btlEffectsLeft. The template of cdgd06 Btl_EffectBlast
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectAbsorb( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t              view;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlMove_t           *move;
    s32                 i;
    s32                 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                move = &entry->move;
                if ( i != 0 ) {
                    model->flags &= ~0x1;
                    move->pos.vx += ( ( rand() & 0x7F ) - 0x40 ) << 9;
                    move->pos.vy -= ( rand() & 0x3F ) << 9;
                    move->pos.vz += ( rand() & 0x7F ) << 9;
                    move->left = ( ( rand() & 7 ) + 4 ) << 10;
                    move->frames = i;
                } else {
                    model->flags |= 0x1;
                    move->pos.vy = 0;
                    move->frames = 0;
                }
                Btl_PlaceView( move, &model->view );
                model->view.rot.vy += 0x800;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->flags |= 0x8;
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
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= 0x1;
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
                    model->flags |= 0x8;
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
Btl_EffectAwaken

The handler of the effects of kind 106 (Btl_StartAwakenEffect; invented name, R7; byte twin of
cdef11 Btl_EffectAwakenCopy). Step 1: the record moves on; an entry with a model shows it
(Btl_SetModel, flag 0x1) at its place, one with an object shows it (kind gfxId, 0) on a circle
around its place at angle i * 0x1000 / n - 0xA66 and the first entry's radius (Btl_CircleMoveXY).
Step 2: the timer counts down (below 0x7D00); each entry falls by 0x4000 a frame down to height
-0x1400. Once it is down, a model shakes by up to 7 units on each axis and an object plays
(anim.shown). When the timer runs out each model is dropped and leaves effect 0x64 (one entry of
kind 0x42 at its place), each object is dropped; until then the objects move round their circle,
their scale flickering between 0x2000 and 0x1000 every two frames. The record ends when no entry is
left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectAwaken( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    btlMove_t           *move;
    s32                 i;
    s32                 angle;
    s32                 step;
    s32                 live;
    s32                 ground;
    s32                 x;
    s32                 y;
    s32                 z;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
                    move = &entry->move;
                    Btl_PlaceView( move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                    move = &entry->move;
                    move->to.vy = angle - 0xA66;
                    move->to.vz = rec->entries[0].move.to.vz;
                    Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                }
            }
        }
    } else {
        live = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) ) {
                continue;
            }
            // RULE-EXCEPTION: R30, one local for the ground height and the "still falling" test:
            // retail keeps -0x1400 in $s3, stores it, and clears that register on landing; a
            // separate flag puts 0 / 1 there and the height in another register
            ground = -0x1400;
            move = &entry->move;
            if ( move->from.vy >= ground ) {
                move->from.vy = ground;
                ground = 0;
            } else {
                move->from.vy += 0x4000;
            }
            if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( !model->used ) {
                    continue;
                }
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                    spawn.flags = 0;
                    spawn.gfxId = 0x42;
                    spawn.move.from = move->pos;
                    Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &spawn );
                } else {
                    x = move->from.vx;
                    if ( !ground ) {
                        x += ( rand() & 7 ) << 8;
                    }
                    move->pos.vx = x;
                    y = move->from.vy;
                    if ( !ground ) {
                        y += ( rand() & 7 ) << 8;
                    }
                    move->pos.vy = y;
                    z = move->from.vz;
                    if ( !ground ) {
                        z += ( rand() & 7 ) << 8;
                    }
                    move->pos.vz = z;
                    Btl_PlaceView( move, &model->view );
                    live++;
                }
            } else {
                if ( !ground ) {
                    obj->anim.shown = 1;
                }
                if ( !obj->flags ) {
                    continue;
                }
                if ( rec->timer <= 0 ) {
                    entry->flags &= ~0x1;
                    obj->flags = 0;
                } else {
                    Btl_PlaceView( Btl_CircleMoveXY( move, move->to.vy, move->to.vz ),
                                   &obj->view );
                    move->left++;
                    if ( move->left & 2 ) {
                        obj->anim.scale.vx = obj->anim.scale.vy = 0x2000;
                    } else {
                        obj->anim.scale.vx = obj->anim.scale.vy = 0x1000;
                    }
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
Btl_EffectReflect

The handler of the effects of kind 107 (Btl_StartReflectEffect; invented name, R7): step 1 sets
up each entry's model, step 2 shows them flat and bright (the third one turned), step 3 turns
the second and third ones opposite ways and grows them to full height, step 4 (after the timer
60) shrinks the first one back and fades the others out, ending the effect when none is left
================
*/
void Btl_EffectReflect( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; Btl_EffectAwaken uses it at sp+0x10
    btlEffectEntry_t    spawn;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlEffectEntry_t    *entry;
    s32                 i;
    s32                 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        // R36: dead here; the head of steps 3 and 4, where live counts (decision O). US and EU
        // (make eucheck) are exact with it; without it US has a fifth dead-pseudo slot (0x98)
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->flags |= 0x1;
                model->view.scale.vy = 0;
                if ( i == 2 ) {
                    model->view.rot.vx = 0x800;
                }
                Btl_PlaceView( &entry->move, &model->view );
                model->color[0] = model->color[1] = model->color[2] = 0x80;
                model->flags |= 0x8;
            }
        }
        rec->step++;
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                switch ( i ) {
                case 1:
                    model->view.rot.vy -= 0x40;
                    break;
                case 2:
                    model->view.rot.vy += 0x40;
                    break;
                }
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vy += 0x80;
                if ( model->view.scale.vy < 0x1000 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->timer = 60;
            rec->step++;
        }
        break;
    case 4:
        entry = rec->entries;
        live = 0;
        rec->timer--;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( !( entry->flags & 0x1 ) || !Btl_GetEntryObj( entry, &model, &obj ) ) {
                continue;
            }
            switch ( i ) {
            case 1:
                model->view.rot.vy -= 0x40;
                break;
            case 2:
                model->view.rot.vy += 0x40;
                break;
            }
            Btl_PlaceView( &entry->move, &model->view );
            if ( !model->used ) {
                continue;
            }
            if ( i == 0 ) {
                model->view.scale.vy -= 0x80;
                if ( model->view.scale.vy > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            } else {
                if ( model->color[0] ) {
                    model->color[0] -= 8;
                }
                if ( model->color[1] ) {
                    model->color[1] -= 8;
                }
                if ( model->color[2] ) {
                    model->color[2] -= 8;
                }
                model->flags |= 0x8;
                if ( model->color[0] ) {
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
Btl_EffectDummyDoll

The handler of the effects of kind 108 (Btl_StartDummyDollEffect; invented name, R7): shows the
model of each entry in use (Btl_SetModel, flags 0x1, 0x4 and 0x8, colour slot 2) at its place at
scale (0x1800, 0x1000, 0x1800), turned half a turn about y, in the record's colour; then fades the
colours by the record's step (its timer): up to 0x80 (step 2), then, with the step negated, down to
0 (step 3), when the record ends, takes one from btlEffectsLeft and, without a unit of its own, hits
the record's target (Btl_StartModelBurst)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectDummyDoll( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t              view;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlMove_t           *move;
    s32                 i;
    s32                 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0x1800;
                model->view.scale.vy = 0x1000;
                model->view.rot.vy += 0x800;
                model->color[0] = model->color[1] = model->color[2] = rec->timer;
                model->clutRow = 2;
                model->flags |= 0x4 | 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                // R36: dead here, left from the template (Btl_EffectAbsorb's steps 2 and 3 start
                // the same way); as a second set of move it keeps &entry->move out of a loop
                // register of its own in step 1 (US and EU exact only with it)
                move = &entry->move;
                if ( model->color[0] != 0 ) {
                    model->color[0] += rec->timer;
                }
                if ( model->color[1] != 0 ) {
                    model->color[1] += rec->timer;
                }
                if ( model->color[2] != 0 ) {
                    model->color[2] += rec->timer;
                }
                model->flags |= 0x8;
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
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
                if ( btlEffectArgs[rec - btlEffects].unit == NULL ) {
                    Btl_StartModelBurst( ctx, btlEffectArgs[rec - btlEffects].target, 2, 2, 10 );
                }
            }
        }
        break;
    }
}

/*
================
func_800A5AC4

The handler of the effects of kind 109 (func_800A32A4), as cdef05's Btl_EffectFireBreath: plays
sound 0xF every third frame. Step 1: the record moves on and each entry with an object shows it
(kind gfxId, 1) as a 32-frame move; the colour effectLightColor starts at 0x20. Step 2: each object
steps and places its move, shows Btl_StartPlainEffect's kind 0, 0x67 at its place every other
frame, and when its frames run out plays sound 9 and hits the record's target (Btl_StartBurst,
Btl_FlinchTargetBy); when none is left the record ends, takes one from btlEffectsLeft, is freed
(Btl_FreeEffectObjs) and the colours go back. After either step, while the record runs, the camera
looks at the first entry's place
================
*/
void func_800A5AC4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdgd13 Btl_EffectShards uses it at sp+0x20
    VECTOR              pos;
    btlEffectEntry_t    *entry;
    btlModel_t          *model;
    btlAnimObj_t        *obj;
    btlMove_t           *move;
    s32                 i;
    s32                 live;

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
        effectLightColor.r = effectLightColor.g = effectLightColor.b = 0x20;
        Btl_SetFieldColor( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, effectLightColor.r, effectLightColor.g, effectLightColor.b, 0, 0,
                           4 );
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
                if ( !( move->left & 1 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x67, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    Snd_Play( 9 );
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 3, 4, 0x68,
                                    0x68 );
                    Btl_FlinchTargetBy( ctx, btlEffectArgs[rec - btlEffects].target,
                                   btlEffectArgs[rec - btlEffects].unit );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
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
Btl_EffectFadeOut

The handler of the effects of kind 110 (Btl_StartFadeOut; invented name, R7): fades the target
unit's two CLUT rows (encounterImageArea's place, down by the unit's slot) through the buffer at
0x8017C000 (rows 0 and 1 saved, rows 2 and 3 the work rows). Step 1 saves the rows (StoreImage).
Step 2 moves each colour's r, g and b by the timer (+2 a frame) toward 0x1F minus itself
until 0x20, with Btl_StartScatteredBurst every 8. Step 3 fades the complement to black by half the
timer (+1 a frame); past 0x3D the record ends, takes one from btlEffectsLeft, fades the screen
(Gfx_SetFade) and clears the unit's scale. The template of cdef05 Btl_EffectInvert
================
*/
// R36: no return value; falls off the end as retail does (implicit int: $v0 is live at the exit,
// so retail leaves case 3's row-loop branch slot empty and moves case 2's back jump, EU the same)
s32 Btl_EffectFadeOut( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlImageArea_t area;
    btlImageArea_t *pa;
    RECT             rect;
    btlUnit_t        *unit;
    btlObj_t         *obj;
    u16              *buf = (u16 *)0x8017C000;
    u16              *src;
    u16              *dst;
    s32              i;
    s32              j;
    s32              r;
    s32              g;
    s32              b;
    s32              tr;
    s32              tg;
    s32              tb;

    area = encounterImageArea;
    pa = &area;
    DrawSync( 0 );
    unit = btlEffectArgs[rec - btlEffects].target;
    pa->clutY += unit->slot;
    switch ( rec->step ) {
    case 1:
        i = 0;
        rec->step++;
        rec->timer = 0;
        for ( ; i < 2; i++ ) {
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            StoreImage( &rect, (u_long *)( buf + i * 0x100 ) );
            DrawSync( 0 );
            pa->clutY += 2;
        }
        break;
    case 2:
        if ( !( rec->timer & 7 ) ) {
            Btl_StartScatteredBurst( ctx, unit, 0x10, 1, 8, 0x84, 0x84 );
        }
        rec->timer += 2;
        if ( rec->timer > 0x20 ) {
            rec->timer = 0;
            rec->step++;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf + i * 0x100;
            dst = buf + ( i + 2 ) * 0x100;
            for ( j = 0; j < 0x100; j++ ) {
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
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            LoadImage( &rect, (u_long *)( buf + ( i + 2 ) * 0x100 ) );
            DrawSync( 0 );
            pa->clutY += 2;
        }
        break;
    case 3:
        if ( !( rec->timer & 7 ) ) {
            Btl_StartScatteredBurst( ctx, unit, 0x10, 1, 8, 0x84, 0x87 );
        }
        rec->timer++;
        if ( ( rec->timer >> 1 ) > 0x1E ) {
            rec->step = 0;
            btlEffectsLeft--;
            Gfx_SetFade( 0x64, 0x64, 0x64, 0, 0, 0, 1, -1 );
            obj = Btl_GetUnitObj( unit );
            obj->view.scale.vx = obj->view.scale.vy = obj->view.scale.vz = 0;
            break;
        }
        for ( i = 0; i < 2; i++ ) {
            src = buf + i * 0x100;
            dst = buf + ( i + 2 ) * 0x100;
            for ( j = 0; j < 0x100; j++ ) {
                r = 0x1F - ( *src & 0x1F );
                g = 0x1F - ( ( *src >> 5 ) & 0x1F );
                b = 0x1F - ( ( *src >> 10 ) & 0x1F );
                tr = 0;
                tg = 0;
                tb = 0;
                if ( tr < r ) {
                    r -= rec->timer >> 1;
                    // the targets are 0 here; retail's clamp tests r against 0, not tr (the
                    // test after it keeps its own branch target, so the two tests differ)
                    if ( r < 0 ) {
                        r = 0;
                    }
                }
                if ( r < tr ) {
                    r += rec->timer >> 1;
                    if ( r > tr ) {
                        r = tr;
                    }
                }
                if ( tg < g ) {
                    g -= rec->timer >> 1;
                    if ( g < tg ) {
                        g = tg;
                    }
                }
                if ( g < tg ) {
                    g += rec->timer >> 1;
                    if ( g > tg ) {
                        g = tg;
                    }
                }
                if ( tb < b ) {
                    b -= rec->timer >> 1;
                    if ( b < tb ) {
                        b = tb;
                    }
                }
                if ( b < tb ) {
                    b += rec->timer >> 1;
                    if ( b > tb ) {
                        b = tb;
                    }
                }
                *dst = r | ( g << 5 ) | ( b << 10 );
                src++;
                dst++;
            }
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            LoadImage( &rect, (u_long *)( buf + ( i + 2 ) * 0x100 ) );
            DrawSync( 0 );
            pa->clutY += 2;
        }
        break;
    }
}

/* ===== Menu screens: the screen stack ===== */

/*
================
Menu_GetScreenImage

Entry i of the buffer Sys_GetResource keeps for -3: a table of the menu screens' images, LZSS data
(Sys_LzLoadImage) or raw (LoadImage; invented name, R7)
================
*/
void *Menu_GetScreenImage( s32 i )
{
    void **table = Sys_GetResource( -3 );

    return table[i];
}

/*
================
Menu_InitScreens

Sets up the menu screens (invented name, R7): their panels (Menu_AddPanel) and those of menu_name
and menu_shop, the file and card of the load and save screens, the colour square cardBackdrops and
the outlines cardFrames of both frames; the screen stack starts empty
================
*/
void Menu_InitScreens( void )
{
    POLY_G4     *poly;
    s32         i;
    s32         j;

    Menu_AddPanel( &cardAskPanel, 0, &cardAskRect, 0 );
    Menu_AddPanel( &cardOnePanel, 0, &cardOneRect, 0 );
    Menu_AddPanel( &cardTwoPanel, 0, &cardTwoRect, 0 );
    Menu_AddPanel( &cardIconsPanel, 0, &cardIconsRect, PANELF_NO_BODY );
    Menu_AddNamePanels();
    Menu_AddShopPanels();
    Menu_AddPanel( &editorTilePanel, 0, &editorTileRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_AddPanel( &editorPickPanel, 0, &editorPickRect, PANELF_NO_SHADOW | PANELF_INSTANT );
    Menu_AddPanel( &editorFramePanel, 0, &editorFrameRect,
                   PANELF_NO_SHADOW | PANELF_INSTANT | PANELF_STYLE( 1 ) );
    Menu_AddPanel( &saveSlotsPanel, 0, &saveSlotsRect, PANELF_INSTANT );
    Menu_AddPanel( &saveInfoPanel, 0, &saveInfoRect, PANELF_INSTANT );
    Menu_AddPanel( &saveAskPanel, 0, &saveAskRect, PANELF_INSTANT );
    for ( i = 0; i < 3; i++ ) {
        Menu_AddPanel( &startCharPanels[i], 0, &startCharRects[i], PANELF_INSTANT );
    }
    saveSlot = 0;
    saveCard = 0;
    for ( i = 0; i < 2; i++ ) {
        poly = &cardBackdrops[i];
        SetPolyG4( poly );
        setRGB0( poly, 0xFF, 0xFF, 0xFF );
        setRGB1( poly, 0, 0, 0xFF );
        setRGB2( poly, 0, 0xFF, 0 );
        setRGB3( poly, 0xFF, 0, 0 );
        for ( j = 0; j < 2; j++ ) {
            setLineF5( &cardFrames[i][j] );
        }
    }
    Menu_AddScreenPanel();
    screenDepth = 0;
    screenReenter = 0;
}

INCLUDE_RODATA("asm/main/nonmatchings/btl_uppereffect", D_8001EFC0);

/*
================
Menu_EnterScreen

Enters menu screen id (MSCREEN_*; invented name, R7): unless screenReenter is set (the screen
below is entered again, Menu_LeaveScreen), pushes it on the screen stack (screenStack,
screenDepth) with arg1 (screenArgs). Then runs the screen's own open function, most after the
screen is set up: the field faded (Sys_LoadUtBin, Fld_ShowLayers) and the screen's images of
Menu_GetScreenImage loaded to VRAM
================
*/
void Menu_EnterScreen( s16 id, u8 arg1, u8 arg2 )
{
    RECT rect;

    runFlags |= RUNF_SCREEN | RUNF_KEY_REPEAT;
    if ( screenReenter == 0 ) {
        screenStack[screenDepth + 1] = id;
        screenArgs[screenDepth + 1] = arg1;
        screenDepth++;
    }
    screenReenter = 0;
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 0 ) );
        DrawSync( 0 );
        Card_OpenFileScreen();
        break;
    case MSCREEN_NAME:
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 3 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 2 ) );
        DrawSync( 0 );
        Fld_Resume( RUNF_SCREEN );
        Menu_OpenNameEntry( arg1, arg2 );
        break;
    case MSCREEN_SHOP_BUY:
        Fld_ShowLayers( 1 );
        Menu_OpenShopBuy();
        break;
    case MSCREEN_SHOP_SELL:
        Fld_ShowLayers( 1 );
        Menu_OpenShopSell();
        break;
    case MSCREEN_ICON_EDITOR:
        runFlags |= RUNF_NO_WINDOWS;
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        setRECT( &rect, 0x190, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 6 ) );
        DrawSync( 0 );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenIconEditor();
        break;
    case MSCREEN_WINDOW_EDITOR:
        runFlags |= RUNF_NO_WINDOWS;
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        DrawSync( 0 );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenWindowEditor();
        break;
    case MSCREEN_ARM_UPGRADE:
        Fld_ShowLayers( 1 );
        Menu_OpenArmUpgrade();
        break;
    case MSCREEN_MAGIC_GUILD:
        Fld_ShowLayers( 1 );
        Menu_OpenMagicGuild( arg1 );
        break;
    case MSCREEN_CARD_SAVE:
        Sys_LoadUtBin( RUNF_SCREEN, 0 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 5 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x10 );
        LoadImage( &rect, Menu_GetScreenImage( 4 ) );
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x138, 0x4, 0x30 );
        if ( demoMode == 0 ) {
            LoadImage( &rect, Menu_GetScreenImage( 7 ) );
        } else {
            LoadImage( &rect, Menu_GetScreenImage( 9 ) );
        }
        DrawSync( 0 );
        setRECT( &rect, 0x180, 0x168, 0x10, 0x1 );
        if ( demoMode == 0 ) {
            LoadImage( &rect, Menu_GetScreenImage( 8 ) );
        } else {
            LoadImage( &rect, Menu_GetScreenImage( 10 ) );
        }
        DrawSync( 0 );
        Card_OpenSaveScreen( arg1 );
        break;
    case MSCREEN_RELOAD:
        Fld_ShowLayers( 1 );
        Menu_OpenReload();
        break;
    case MSCREEN_CONTROLLER:
        Fld_ShowLayers( 1 );
        Menu_OpenController();
        break;
    case MSCREEN_MAGIC_MAP:
        Sys_LoadUtBin( RUNF_SCREEN, arg1 + 1 );
        Fld_ShowLayers( 0x10 );
        setRECT( &rect, 0x180, 0x100, 0x20, 0x80 );
        Sys_LzLoadImage( &rect, Menu_GetScreenImage( 1 ) );
        setRECT( &rect, 0x1A0, 0x1E6, 0x10, 0x1 );
        LoadImage( &rect, Menu_GetScreenImage( 0 ) );
        DrawSync( 0 );
        Fld_Resume( RUNF_SCREEN );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenMagicMap( arg1 );
        break;
    case MSCREEN_SAVER:
        runFlags |= RUNF_NO_WINDOWS;
        Fld_ShowLayers( 0x10 );
        Gfx_SetClearColour( 0, 0, 0 );
        Menu_OpenSaver();
        break;
    case MSCREEN_BEST_RUNNERS:
        Fld_ShowLayers( 1 );
        Menu_OpenBestRunners();
        break;
    }
}

/*
================
Menu_LeaveScreen

Leaves the menu screen on top of the screen stack (invented name, R7): its own close function,
with the screen colour put back (Fld_SetBgColour) for the two editors, the Magic Map and the saver;
then pops it, and either clears the menu flags of runFlags when the stack is empty or enters the
screen below again (Menu_EnterScreen, with screenReenter set); the buttons read are cleared
================
*/
void Menu_LeaveScreen( void )
{
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Card_CloseFileScreen();
        break;
    case MSCREEN_NAME:
        Menu_CloseNameEntry();
        break;
    case MSCREEN_SHOP_BUY:
        Menu_CloseShopBuy();
        break;
    case MSCREEN_SHOP_SELL:
        Menu_CloseShopSell();
        break;
    case MSCREEN_ICON_EDITOR:
        Menu_CloseIconEditor();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_WINDOW_EDITOR:
        Menu_CloseWindowEditor();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_ARM_UPGRADE:
        Menu_CloseArmUpgrade();
        break;
    case MSCREEN_MAGIC_GUILD:
        Menu_CloseMagicGuild();
        break;
    case MSCREEN_CARD_SAVE:
        Card_CloseSaveScreen();
        break;
    case MSCREEN_RELOAD:
        Menu_CloseReload();
        break;
    case MSCREEN_CONTROLLER:
        Menu_CloseController();
        break;
    case MSCREEN_MAGIC_MAP:
        Menu_CloseMagicMap();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_SAVER:
        Menu_CloseSaver();
        Fld_SetBgColour( -1, -1, -1 );
        break;
    case MSCREEN_BEST_RUNNERS:
        Menu_CloseBestRunners();
        break;
    }
    if ( --screenDepth == 0 ) {
        runFlags &= ~( RUNF_SCREEN | RUNF_KEY_REPEAT | RUNF_NO_WINDOWS );
        Fld_ShowLayers( 1 );
    } else {
        screenReenter = 1;
        Menu_EnterScreen( screenStack[screenDepth], screenArgs[screenDepth], 0 );
    }
    padHeld = 0;
    padPressed = 0;
}

/*
================
Menu_ScreenInput

The pad step of the menu screen on top of the screen stack, while RUNF_SCREEN (a screen is
open) is set (invented name, R7): each screen's own input function gets pad; after the UT0.OVR
screens (1, 5, 6, 9) bit 29 is set again if they cleared it (Fld_Resume). Returns pad
================
*/
s32 Menu_ScreenInput( s32 pad )
{
    if ( !( runFlags & RUNF_SCREEN ) ) {
        return pad;
    }
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Card_FileScreenFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_NAME:
        Menu_NameEntryInput( pad );
        return pad;
    case MSCREEN_SHOP_BUY:
        Menu_ShopBuyInput( pad );
        return pad;
    case MSCREEN_SHOP_SELL:
        Menu_ShopSellInput( pad );
        return pad;
    case MSCREEN_ICON_EDITOR:
        Menu_IconEditorFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_WINDOW_EDITOR:
        Menu_WindowEditorFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_ARM_UPGRADE:
        Menu_ArmUpgradeInput( pad );
        return pad;
    case MSCREEN_MAGIC_GUILD:
        Menu_MagicGuildInput( pad );
        return pad;
    case MSCREEN_CARD_SAVE:
        Card_SaveScreenFrame( pad );
        if ( !( runFlags & RUNF_SCREEN ) ) {
            Fld_Resume( RUNF_SCREEN );
        }
        return pad;
    case MSCREEN_RELOAD:
        Menu_ReloadInput( pad );
        return pad;
    case MSCREEN_CONTROLLER:
        Menu_ControllerInput( pad );
        return pad;
    case MSCREEN_MAGIC_MAP:
        Menu_MagicMapInput( pad );
        return pad;
    case MSCREEN_SAVER:
        Menu_SaverInput( pad );
        return pad;
    case MSCREEN_BEST_RUNNERS:
        Menu_BestRunnersInput( pad );
        return pad;
    }
    return pad;
}

/*
================
Menu_DrawScreen

Draws the menu screen on top of the screen stack, while RUNF_SCREEN is set (invented name,
R7): each screen's own draw function into main()'s OT 4 (ot[4] + 1 for screens 1, 5, 6, 9 and
11, else ot[4] + 2) with buf
================
*/
void Menu_DrawScreen( u_long **ot, s32 buf )
{
    u_long  *menuOt;
    s32     id = screenStack[screenDepth];

    menuOt = ot[4] + ( ( id == MSCREEN_CONTROLLER || id == MSCREEN_CARD_FILES || id == MSCREEN_ICON_EDITOR
                         || id == MSCREEN_WINDOW_EDITOR || id == MSCREEN_CARD_SAVE ) ? 1 : 2 );
    if ( !( runFlags & RUNF_SCREEN ) ) {
        return;
    }
    switch ( screenStack[screenDepth] ) {
    case MSCREEN_CARD_FILES:
        Card_DrawFileScreen( menuOt, buf );
        break;
    case MSCREEN_NAME:
        Menu_DrawNameEntry( menuOt, buf );
        break;
    case MSCREEN_SHOP_BUY:
        Menu_DrawShopBuy( menuOt, buf );
        break;
    case MSCREEN_SHOP_SELL:
        Menu_DrawShopSell( menuOt, buf );
        break;
    case MSCREEN_ICON_EDITOR:
        Menu_DrawIconEditor( menuOt, buf );
        break;
    case MSCREEN_WINDOW_EDITOR:
        Menu_DrawWindowEditor( menuOt, buf );
        break;
    case MSCREEN_ARM_UPGRADE:
        Menu_DrawArmUpgrade( menuOt, buf );
        break;
    case MSCREEN_MAGIC_GUILD:
        Menu_DrawMagicGuild( menuOt, buf );
        break;
    case MSCREEN_CARD_SAVE:
        Card_DrawSaveScreen( menuOt, buf );
        break;
    case MSCREEN_RELOAD:
        Menu_DrawReload( menuOt, buf );
        break;
    case MSCREEN_CONTROLLER:
        Menu_DrawController( menuOt, buf );
        break;
    case MSCREEN_MAGIC_MAP:
        Menu_DrawMagicMap( menuOt, buf );
        break;
    case MSCREEN_SAVER:
        Menu_DrawSaver( menuOt, buf );
        break;
    case MSCREEN_BEST_RUNNERS:
        Menu_DrawBestRunners( menuOt );
        break;
    }
}

/*
================
Menu_PrintDebug

With RUNF_SCREEN set, prints the debug text of the menu screens at (12, 16): empty in retail. The
menu screens' side of Btl_PrintCamera (Sys_DrawDebugLine, sys_main)
================
*/
void *Menu_PrintDebug( u_long *ot, void *prim )
{
    if ( !( runFlags & RUNF_SCREEN ) ) {
        return prim;
    }
    return Sys_Print( 12, 16, ot, prim, "" );
}
