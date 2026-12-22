// btl_target.c -- the accessors of a unit, picking and counting targets, the setters of the party's
// commands, the queries of the states and of the monsters' commands
// Starts at file offset 0x60D5C of WILDARMS.EXE; split from btl_turn.c (formerly 5BA18.c) in lane
// 137. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include <rand.h>
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== Unit accessors ===== */

/*
================
Btl_GetUnitAimPos

The unit's position plus camOffset, raised by dy (invented name, R7)
================
*/
void Btl_GetUnitAimPos( VECTOR *pos, btlUnit_t *unit, s32 dy )
{
    *pos = unit->move.pos;
    Btl_AddPos( pos, &unit->camOffset );
    pos->vy += dy;
}

/*
================
Btl_GetUnitPos

The unit's position plus its offset, raised by dy (invented name, R7)
================
*/
void Btl_GetUnitPos( VECTOR *pos, btlUnit_t *unit, s32 dy )
{
    *pos = unit->move.pos;
    Btl_AddPos( pos, &unit->offset );
    pos->vy += dy;
}

/*
================
Btl_LoadDefaultEffects

Starts the read of effect overlay 7 (cdef07, the effects of most spells and of the end of a
state), which stays loaded between the actions: when a battle starts, and after a Guardian took its
place (invented name, R7)
================
*/
void Btl_LoadDefaultEffects( void )
{
    effectBin = 0;
    effectOverlay = 7;
    Btl_LoadFile( 7, 0 );
}

/*
================
Btl_GetUnitMove

The unit's move (invented name, R7)
================
*/
btlMove_t *Btl_GetUnitMove( btlUnit_t *unit )
{
    return &unit->move;
}

/*
================
Btl_GetUnitOffset

The unit's offset (invented name, R7)
================
*/
VECTOR *Btl_GetUnitOffset( btlUnit_t *unit )
{
    return &unit->offset;
}

/*
================
Btl_GetUnitHome

The unit's home (invented name, R7)
================
*/
VECTOR *Btl_GetUnitHome( btlUnit_t *unit )
{
    return &unit->home;
}

/*
================
Btl_GetUnitAim

The unit's camOffset (invented name, R7)
================
*/
VECTOR *Btl_GetUnitAim( btlUnit_t *unit )
{
    return &unit->camOffset;
}

/*
================
Btl_GetUnitObj

The btlObjs record of unit (invented name, R7)
================
*/
btlObj_t *Btl_GetUnitObj( btlUnit_t *unit )
{
    return &btlObjs[unit->objId];
}

/*
================
Btl_GetUnitRadius

The radius of unit, in 1/256 (invented name, R7)
================
*/
s32 Btl_GetUnitRadius( btlUnit_t *unit )
{
    return unit->radius << 8;
}

/*
================
Btl_GetUnitHeight

The height of unit, in 1/256 (invented name, R7)
================
*/
s32 Btl_GetUnitHeight( btlUnit_t *unit )
{
    return unit->height << 8;
}

/*
================
Btl_GetUnitSizeKind

The size kind of unit, 0..7 (invented name, R7)
================
*/
s32 Btl_GetUnitSizeKind( btlUnit_t *unit )
{
    return unit->sizeKind;
}


/*
================
Btl_SizeKindRadius

The extent of an effect around a unit of size kind (Btl_GetUnitSizeKind), in 1/256 (invented name,
R7)
================
*/
s32 Btl_SizeKindRadius( u8 kind )
{
    s32 table[8] = { 40, 50, 60, 80, 100, 150, 200, 300 };

    return table[kind] << 8;
}


/*
================
Btl_SizeKindShotDist

How far the camera's eye stands from a unit of size kind (Btl_PosAround), in 1/256 (invented name,
R7)
================
*/
s32 Btl_SizeKindShotDist( u8 kind )
{
    s32 table[8] = { 400, 400, 400, 500, 550, 600, 700, 800 };

    return table[kind] << 8;
}

/*
================
Btl_GetUnitGroup

The unit's group (invented name, R7)
================
*/
s32 Btl_GetUnitGroup( btlUnit_t *unit )
{
    return unit->group;
}

/*
================
Btl_GetUnitSlot

The unit's slot (invented name, R7)
================
*/
s16 Btl_GetUnitSlot( btlUnit_t *unit )
{
    return unit->slot;
}

/*
================
Btl_GetUnitObjId

The unit's model id (invented name, R7)
================
*/
s16 Btl_GetUnitObjId( btlUnit_t *unit )
{
    return unit->objId;
}

/*
================
Btl_GetWeakElements

The weakElements of the unit at group, slot (invented name, R7)
================
*/
s32 Btl_GetWeakElements( btlCtx_t *ctx, s32 group, s32 slot )
{
    btlGroup_t *grp;
    btlUnit_t *unit;

    grp = &ctx->groups.group[group];
    unit = &grp->unit[slot];
    return unit->weakElements;
}

/* ===== Targeting: picking and counting units ===== */

/*
================
Btl_PickUnitByHp

One of the units in the groups in use with the least HP (the most when highest is set), at
random; its group and slot go to *group and *slot (invented name, R7)
================
*/
btlUnit_t *Btl_PickUnitByHp( btlCtx_t *ctx, s16 *group, s16 *slot, s32 highest )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 groups[8];
    s16 slots[8];
    s16 n;
    s32 best;
    s32 c;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    best = highest ? 0 : 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        for ( j = 0; j < grp->count; j++ ) {
            s = grp->ids[j];
            unit = &grp->unit[s];
            c = unit->hp;
            if ( c == best ) {
                groups[n] = id;
                slots[n] = s;
                n++;
            } else if ( highest ) {
                if ( best < c ) {
                    best = c;
                    n = 1;
                    groups[0] = id;
                    slots[0] = s;
                }
            } else if ( c < best ) {
                best = c;
                n = 1;
                groups[0] = id;
                slots[0] = s;
            }
        }
    }
    i = rand() % n;
    *group = groups[i];
    *slot = slots[i];
    return &ctx->groups.group[*group].unit[*slot];
}

/*
================
Btl_GetGroupMeanHp

The mean HP of the units of group (invented name, R7)
================
*/
s32 Btl_GetGroupMeanHp( btlCtx_t *ctx, btlGroup_t *group )
{
    btlUnit_t *unit;
    s32 i;
    s32 sum;

    sum = 0;
    for ( i = 0; i < group->count; i++ ) {
        unit = &group->unit[group->ids[i]];
        sum += unit->hp;
    }
    return sum / group->count;
}

/*
================
Btl_PickGroup

One of the groups in use with the most units and, among those, the least mean HP, at random;
its index goes to *group (invented name, R7)
================
*/
btlGroup_t *Btl_PickGroup( btlCtx_t *ctx, s16 *group )
{
    btlGroup_t *grp;
    s16 found[5];
    s16 n;
    s32 most;
    s32 low;
    s32 mean;
    s32 id;
    s32 i;

    most = 0;
    low = 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        mean = Btl_GetGroupMeanHp( ctx, grp );
        if ( grp->count == most ) {
            if ( mean == low ) {
                found[n] = id;
                n++;
                continue;
            }
            if ( mean < low ) {
                low = mean;
                found[0] = id;
                n = 1;
            }
        }
        if ( most < grp->count ) {
            most = grp->count;
            low = mean;
            found[0] = id;
            n = 1;
        }
    }
    i = rand() % n;
    *group = found[i];
    return &ctx->groups.group[*group];
}

/*
================
Btl_PickUnitByLevel

One of the units in the groups in use with a level of at least min, at random; its group and
slot go to *group and *slot. NULL when there is none (invented name, R7)
================
*/
btlUnit_t *Btl_PickUnitByLevel( btlCtx_t *ctx, s16 *group, s16 *slot, u8 min )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 groups[8];
    s16 slots[8];
    s16 n;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        for ( j = 0; j < grp->count; j++ ) {
            s = grp->ids[j];
            unit = &grp->unit[s];
            if ( unit->level >= min ) {
                groups[n] = id;
                slots[n] = s;
                n++;
            }
        }
    }
    if ( n != 0 ) {
        i = rand() % n;
        *group = groups[i];
        *slot = slots[i];
        return &ctx->groups.group[*group].unit[*slot];
    }
    return NULL;
}

/*
================
Btl_CountUnits

Counts the units of all groups that pass test kind: COUNT_ATTACK an attack of at least value,
COUNT_WEAK a weakness to mask, COUNT_OPEN open to mode value (Btl_ResistsState), COUNT_RESIST
resisting, nullifying or absorbing mask, COUNT_NULLIFY nullifying or absorbing it (invented name,
R7)
================
*/
s32 Btl_CountUnits( btlCtx_t *ctx, s16 value, u8 mask, s32 kind )
{
    btlGroup_t          *grp;
    btlUnit_t           *unit;
    s16                 level;
    s16                 mode;
    u8                  bits;
    u8                  states;
    s16                 n;
    s32                 i;
    s32                 j;

    switch ( kind ) {
    case COUNT_ATTACK:
        level = value;
        break;
    case COUNT_WEAK:
        bits = mask;
        break;
    case COUNT_OPEN:
        mode = value;
        break;
    case COUNT_RESIST:
    case COUNT_NULLIFY:
        states = mask;
        break;
    }
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        grp = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < grp->count; j++ ) {
            unit = &grp->unit[grp->ids[j]];
            switch ( kind ) {
            case COUNT_ATTACK:
                if ( unit->stats[STAT_ATTACK] >= level ) {
                    n++;
                }
                break;
            case COUNT_WEAK:
                if ( unit->weakElements & bits ) {
                    n++;
                }
                break;
            case COUNT_OPEN:
                if ( !Btl_ResistsState( unit, mode ) ) {
                    n++;
                }
                break;
            case COUNT_RESIST:
                if ( ( unit->resistElements & states ) || ( unit->nullElements & states )
                     || ( unit->absorbElements & states ) ) {
                    n++;
                }
                break;
            case COUNT_NULLIFY:
                if ( ( unit->nullElements & states ) || ( unit->absorbElements & states ) ) {
                    n++;
                }
                break;
            }
        }
    }
    return n;
}

/*
================
Btl_CountByAttack

Btl_CountUnits: the units with an attack of at least level (invented name, R7)
================
*/
s32 Btl_CountByAttack( btlCtx_t *ctx, s32 level )
{
    return Btl_CountUnits( ctx, level, 0, COUNT_ATTACK );
}

/*
================
Btl_CountWeakTo

Btl_CountUnits: the units weak to one of elements (ELEM_*; invented name, R7)
================
*/
s32 Btl_CountWeakTo( btlCtx_t *ctx, u8 elements )
{
    return Btl_CountUnits( ctx, 0, elements, COUNT_WEAK );
}

/*
================
Btl_CountByElements

Btl_CountUnits: the units that resist one of elements (kind COUNT_RESIST or COUNT_NULLIFY; invented
name, R7)
================
*/
s32 Btl_CountByElements( btlCtx_t *ctx, s32 elements, s32 kind )
{
    return Btl_CountUnits( ctx, 0, elements, kind );
}

/*
================
Btl_GroupIgnores

True when the first unit of group nullifies or absorbs the elements mask (invented name, R7)
================
*/
s32 Btl_GroupIgnores( btlCtx_t *ctx, s16 group, u8 mask )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 slot;

    grp = &ctx->groups.group[group];
    slot = grp->ids[0];
    unit = &grp->unit[slot];
    return ( unit->nullElements & mask ) || ( unit->absorbElements & mask );
}

/*
================
Btl_PickWeakUnit

One of the units weak to mask, at random: from one of the groups with the most such units and,
among those, the least mean HP; in it, one of those with the least HP. Its group and slot go to
*group and *slot. NULL when there is none (invented name, R7)
================
*/
btlUnit_t *Btl_PickWeakUnit( btlCtx_t *ctx, s16 *group, s16 *slot, u8 mask )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s32 groups[4];
    s32 slots[4];
    s32 most;
    s32 low;
    s32 n;
    s32 count;
    s32 mean;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    most = 0;
    low = 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        count = 0;
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        mean = Btl_GetGroupMeanHp( ctx, grp );
        for ( j = 0; j < grp->count; j++ ) {
            s = grp->ids[j];
            unit = &grp->unit[s];
            if ( unit->weakElements & mask ) {
                count++;
            }
        }
        if ( most == count ) {
            if ( low == mean ) {
                groups[n] = id;
                n++;
            } else if ( mean < low ) {
                low = mean;
                groups[0] = id;
                n = 1;
            }
        } else if ( most < count ) {
            most = count;
            low = mean;
            groups[0] = id;
            n = 1;
        }
    }
    if ( most == 0 ) {
        return NULL;
    }
    low = 0xFFFF;
    i = rand() % n;
    *group = groups[i];
    grp = &ctx->groups.group[*group];
    n = 0;
    for ( j = 0; j < grp->count; j++ ) {
        s = grp->ids[j];
        unit = &grp->unit[s];
        if ( unit->weakElements & mask ) {
            if ( low == unit->hp ) {
                slots[n] = s;
                n++;
            } else if ( unit->hp < low ) {
                low = unit->hp;
                slots[0] = s;
                n = 1;
            }
        }
    }
    i = rand() % n;
    *slot = slots[i];
    return &ctx->groups.group[*group].unit[*slot];
}

/*
================
Btl_PickOpenUnit

One of the units of all groups open to mode (Btl_ResistsState), at random; its group and slot go
to *group and *slot. NULL when there is none (invented name, R7)
================
*/
btlUnit_t *Btl_PickOpenUnit( btlCtx_t *ctx, s16 *group, s16 *slot, s16 mode )
{
    btlGroup_t          *grp;
    s16                 groups[8];
    s16                 slots[8];
    s16                 n;
    s32                 g;
    s32                 k;
    s32                 i;
    s32                 j;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        g = ctx->groups.ids[i];
        grp = &ctx->groups.group[g];
        for ( j = 0; j < grp->count; j++ ) {
            k = grp->ids[j];
            if ( !Btl_ResistsState( &grp->unit[k], mode ) ) {
                groups[n] = g;
                slots[n] = k;
                n++;
            }
        }
    }
    if ( n != 0 ) {
        i = rand() % n;
        *group = groups[i];
        *slot = slots[i];
        return &ctx->groups.group[*group].unit[*slot];
    }
    return NULL;
}

/*
================
Btl_GetCharUnit

The party unit of character id, NULL when id is not in the party (invented name, R7)
================
*/
btlUnit_t *Btl_GetCharUnit( s32 id )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        if ( partyList.ids[i] == id ) {
            return &ctx->party->unit[id];
        }
    }
    return NULL;
}

/* ===== The party's command setters ===== */

/*
================
Btl_SetPartyCmd

Sets command which (1: the second; 2: the first, with CMD_SECOND) of party unit slot: its kind,
action, entry, target and arg (invented name, R7)
================
*/
void Btl_SetPartyCmd( btlCtx_t *ctx, s32 slot, s32 which, s32 kind, s32 arg4, s32 arg5,
                    s32 group, s32 target, s32 arg8 )
{
    btlCmd_t *cmd;
    btlUnit_t *unit;

    unit = &ctx->party->unit[slot];
    if ( which == 1 ) {
        cmd = &unit->cmds[1];
    } else {
        cmd = &unit->cmds[0];
    }
    cmd->kind = kind;
    cmd->action = arg4;
    cmd->entry = arg5;
    cmd->targetGroup = group;
    cmd->targetSlot = target;
    cmd->arg = arg8;
    if ( which == 2 ) {
        cmd->kind += 0x10;
    }
}

/*
================
Btl_SetAttackCmd

Btl_SetPartyCmd with CMD_ATTACK at the unit at group, slot (invented name, R7)
================
*/
void Btl_SetAttackCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 group, s32 slot )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 1, 0, 0, group, slot, 0 );
}

/*
================
Btl_SetDefendCmd

Btl_SetPartyCmd with CMD_DEFEND (invented name, R7)
================
*/
void Btl_SetDefendCmd( btlCtx_t *ctx, s32 arg1, s32 arg2 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 2, 0, 0, 0, 0, 0 );
}

/*
================
Btl_SetSkillCmd

Btl_SetPartyCmd with CMD_SKILL: the ARM, Fast Draw or spell id (and its entry) at the unit at
group, slot (invented name, R7)
================
*/
void Btl_SetSkillCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 3, arg5, arg6, arg3, arg4, 0 );
}

/*
================
Btl_SetItemCmd

Btl_SetPartyCmd with CMD_ITEM (invented name, R7)
================
*/
void Btl_SetItemCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6, s32 arg7 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 4, arg5, arg6, arg3, arg4, arg7 );
}

/*
================
Btl_SetGuardianCmd

Btl_SetPartyCmd with CMD_GUARDIAN: Guardian id, no target (invented name, R7)
================
*/
void Btl_SetGuardianCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 5, arg3, 0, -1, -1, 0 );
}

/*
================
Btl_SetForce

Sets the Force command level + 1 of party unit slot, at 25 gauge points a level (invented name,
R7)
================
*/
void Btl_SetForce( btlCtx_t *ctx, s32 slot, s32 arg2 )
{
    btlUnit_t *unit;

    unit = &ctx->party->unit[slot];
    arg2++;
    unit->force = arg2;
    unit->forceCost = arg2 * 25;
}

/* ===== Queries for the states and the monsters' commands ===== */

/*
================
Btl_CountInstantUnits

The units in the groups in use whose kind has flag 0x8000 (they appear without growing,
Btl_StateLoadMonsters; invented name, R7)
================
*/
s32 Btl_CountInstantUnits( btlCtx_t *ctx )
{
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 i;
    s32 j;
    s32 n;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < group->count; j++ ) {
            unit = &group->unit[group->ids[j]];
            if ( unit->def->flags & MONF_BOSS ) {
                n++;
            }
        }
    }
    return n;
}

/*
================
Btl_PickLowestHp

One of the units of group with the least HP, at random; its slot goes to *slot (invented name,
R7)
================
*/
btlUnit_t *Btl_PickLowestHp( btlCtx_t *ctx, s16 group, s16 *slot )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 found[4];
    s16 n;
    s32 low;
    s32 i;

    low = 0xFFFF;
    n = 0;
    grp = &ctx->groups.group[group];
    for ( i = 0; i < grp->count; i++ ) {
        unit = &grp->unit[grp->ids[i]];
        if ( unit->hp == low ) {
            found[n] = grp->ids[i];
            n++;
        } else if ( unit->hp < low ) {
            low = unit->hp;
            found[0] = grp->ids[i];
            n = 1;
        }
    }
    *slot = found[rand() % n];
    return &ctx->groups.group[group].unit[*slot];
}

/*
================
Btl_CalcStrongestHit

Of the units of all groups with the highest attack, one at random: twice its attack less unit's
defence, spread by 10 percent (Btl_Vary), then lowered by the forceLevelPcts percentage of unit's
forceLevel (invented name, R7)
================
*/
s32 Btl_CalcStrongestHit( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlGroup_t          *grp;
    btlUnit_t           *cand;
    s16                 groups[8];
    s16                 slots[8];
    s16                 n;
    s32                 high;
    s32                 g;
    s32                 k;
    s32                 i;
    s32                 j;

    high = 0;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        g = ctx->groups.ids[i];
        grp = &ctx->groups.group[g];
        for ( j = 0; j < grp->count; j++ ) {
            k = grp->ids[j];
            cand = &grp->unit[k];
            if ( cand->stats[STAT_ATTACK] == high ) {
                groups[n] = g;
                slots[n] = k;
                n++;
            } else if ( high < cand->stats[STAT_ATTACK] ) {
                high = cand->stats[STAT_ATTACK];
                n = 1;
                groups[0] = g;
                slots[0] = k;
            }
        }
    }
    i = rand() % n;
    g = groups[i];
    k = slots[i];
    cand = &ctx->groups.group[g].unit[k];
    return Btl_Vary( Btl_Vary( cand->stats[STAT_ATTACK] * 2 - unit->stats[STAT_DEFENCE], 10,
                                         0 ),
                          forceLevelPcts[unit->forceLevel], -1 );
}

/*
================
Btl_GetStateValue

stateValues[bit] while state bit bit is set, else 0 (invented name, R7)
================
*/
s16 Btl_GetStateValue( btlUnit_t *unit, s16 bit )
{
    return Btl_TestBit( unit->stateBits, bit ) ? unit->stateValues[bit] : 0;
}

/*
================
Btl_IsAllAuto

True when every party unit's character is on Auto Battle (invented name, R7)
================
*/
s32 Btl_IsAllAuto( btlCtx_t *ctx )
{
    btlUnit_t *unit;
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        unit = &ctx->party->unit[partyList.ids[i]];
        if ( unit->chr->autoBattle ) {
            n++;
        }
    }
    return n == partySize;
}
