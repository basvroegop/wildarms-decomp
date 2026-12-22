// btl_stateeffect.c -- the effects that show a battle unit's states (invented names, R7;
// reports/units.md section 5)
// Starts at file offset 0x7F258 of WILDARMS.EXE; split from btl_menu.c (formerly 7EDCC.c) in lane
// 138; the cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== The effects of a unit's states ===== */

/*
================
Btl_ShowStateEffect

Starts an effect of kind for the unit in its effect slot slot, with n entries placed at the unit
(mode 0: at its place, 1: 0x1400 above its aim place, 2: 0x1000 and its height above its
place); when the slot already holds one, moves its entries to the unit instead. Returns the
slot's effect, NULL when none could start
================
*/
btlEffect_t *Btl_ShowStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot, s32 n,
                                  s32 flags, s32 arg5, s32 arg6, s32 kind, s32 mode )
{
    btlEffectEntry_t entries[2];
    VECTOR                  pos;
    btlEffect_t             *rec;
    s32                     idx;
    s32                     i;

    flags &= ~0x8;
    if ( unit->effects[slot] == NULL ) {
        for ( i = 0; i < n; i++ ) {
            entries[i].flags = flags;
            entries[i].gfxId = arg5;
            entries[i].arg = arg6;
            if ( mode == 0 ) {
                Btl_GetUnitPos( &entries[i].move.from, unit, 0 );
            } else if ( mode == 1 ) {
                Btl_GetUnitAimPos( &entries[i].move.from, unit, -0x1400 );
            } else {
                Btl_GetUnitPos( &entries[i].move.from, unit, 0 );
                entries[i].move.from.vy -= 0x1000 + Btl_GetUnitHeight( unit );
            }
            entries[i].move.left = ( i << 11 ) + ( slot << 8 );
            entries[i].move.frames = 20;
            entries[i].move.ease = 0x60;
        }
        idx = Btl_StartEffect( ctx, kind, n, entries );
        if ( idx >= 0 ) {
            rec = &ctx->effects[idx];
            rec->timer = 0x7D00;
            rec->unit = unit;
        } else {
            rec = NULL;
        }
    } else {
        rec = unit->effects[slot];
        for ( i = 0; i < n; i++ ) {
            Btl_GetUnitAimPos( &pos, unit, 0 );
            rec->entries[i].move.pos.vx = pos.vx;
            rec->entries[i].move.pos.vz = pos.vz;
        }
    }
    return rec;
}

/*
================
Btl_EndStateEffect

Ends the effect in the unit's effect slot slot (its timer to 1); returns NULL for the slot
================
*/
btlEffect_t *Btl_EndStateEffect( btlCtx_t *ctx, btlUnit_t *unit, s32 slot )
{
    if ( unit->effects[slot] != NULL ) {
        unit->effects[slot]->timer = 1;
    }
    return NULL;
}

/*
================
Btl_UpdateStateEffects

Keeps the effects of a unit's states (btlUnit_t effects) in step with its state bits: Silence,
Nullify, Confusion, Amnesia and Bad Omen in the slots 2-6 of their bits, Sleep in 0 and Prison
in 1. Starts or moves the effect of each state that is set, ends the others; all end while the
unit's object is hidden (flag 0x1 clear)
================
*/
void Btl_UpdateStateEffects( btlCtx_t *ctx, btlUnit_t *unit )
{
    // decision Q: 2 effect entries (0x80, the type Btl_ShowStateEffect fills); without them the
    // frame is 0x38. EU (cdk) keeps the same 0x80 (make eucheck: source)
    btlEffectEntry_t entries[2];            // R36: declared, unused
    s32 shown;

    shown = btlObjs[unit->objId].flags & 0x1;
    if ( shown && Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
        unit->effects[2] = Btl_ShowStateEffect( ctx, unit, 2, 1, 0xC, 0x4F, 0, 0, 2 );
    } else {
        unit->effects[2] = Btl_EndStateEffect( ctx, unit, 2 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        unit->effects[3] = Btl_ShowStateEffect( ctx, unit, 3, 1, 0xC, 0xD, 0, 0, 2 );
    } else {
        unit->effects[3] = Btl_EndStateEffect( ctx, unit, 3 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        unit->effects[4] = Btl_ShowStateEffect( ctx, unit, 4, 2, 0xC, 0xE, 0, 3, 1 );
    } else {
        unit->effects[4] = Btl_EndStateEffect( ctx, unit, 4 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_AMNESIA ) ) {
        unit->effects[5] = Btl_ShowStateEffect( ctx, unit, 5, 1, 0x8, 0xF, 0, 1, 1 );
    } else {
        unit->effects[5] = Btl_EndStateEffect( ctx, unit, 5 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_BAD_OMEN ) ) {
        unit->effects[6] = Btl_ShowStateEffect( ctx, unit, 6, 1, 0xC, 0x10, 0, 3, 2 );
    } else {
        unit->effects[6] = Btl_EndStateEffect( ctx, unit, 6 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
        unit->effects[0] = Btl_ShowStateEffect( ctx, unit, 0, 1, 0x8, 0x11, 0, 1, 1 );
    } else {
        unit->effects[0] = Btl_EndStateEffect( ctx, unit, 0 );
    }
    if ( shown && Btl_TestBit( unit->stateBits, UST_PRISON ) ) {
        unit->effects[1] = Btl_ShowStateEffect( ctx, unit, 1, 1, 0x2, 0x5C, 0x10, 4, 0 );
    } else {
        unit->effects[1] = Btl_EndStateEffect( ctx, unit, 1 );
    }
}

/*
================
Btl_RunStateEffects

Keeps the state effects of every party member and every monster up to date
(Btl_UpdateStateEffects), in a battle (RUNF_BATTLE) whose field file is in (btlLoadState -1),
from BTL_STATE_ENCOUNTER on
================
*/
void Btl_RunStateEffects( u_long **ot, s32 buf )
{
    btlCtx_t *ctx;
    btlGroup_t *group;
    s32 i;
    s32 j;

    ctx = btlCtx;
    if ( ( runFlags & RUNF_BATTLE ) && btlLoadState == -1 && ctx->state >= BTL_STATE_ENCOUNTER ) {
        for ( i = 0; i < partySize; i++ ) {
            Btl_UpdateStateEffects( ctx, &ctx->party->unit[partyList.ids[i]] );
        }
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                Btl_UpdateStateEffects( ctx, &group->unit[group->ids[j]] );
            }
        }
    }
}
