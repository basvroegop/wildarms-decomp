// btl_auto_rudy.c -- Rudy's Auto Battle: his plans, his turn and his pickers
// Starts at file offset 0x88BF0 of WILDARMS.EXE; split from btl_auto.c (formerly 858BC.c) in lane
// 138. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

// the party slots in the order Rudy looks after them (he shuffles the first two each time)
s16 rudyHealOrder[4] = { 2, 1, 0, 0 };

/* ===== Rudy's Auto Battle ===== */

// by plan (autoBattle - 1: "All Out", "Balanced", "Defense", "Survival", "Reserve"): the HP
// percentage under which Rudy defends (Btl_RudyAutoDefend); 0 never
s16 rudyDefendPcts[6] = { 10, 20, 30, 30, 30, 0 };

/*
================
Btl_RudyAutoDefend

Has Rudy (member) defend when he is down to rudyDefendPcts of his plan, the party has no Mega,
Potion or Heal Berry and Cecilia can pay for "Heal" (as btl_auto_cecilia's Btl_CeciliaAutoDefend); 1
when it did
================
*/
s32 Btl_RudyAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 0 );

    if ( target == NULL || rudyDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * rudyDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( Btl_FindAutoItem( ITEM_MEGA_BERRY ) >= 0 || Btl_FindAutoItem( ITEM_POTION_BERRY ) >= 0
         || Btl_FindAutoItem( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 ) == NULL ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp < spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

// by plan and party slot: the HP percentage under which Rudy heals the member (Btl_RudyAutoRecover)
s16 rudyHealPcts[5][3] = {
    { 10, 20, 20 },
    { 25, 25, 25 },
    { 60, 60, 60 },
    { 20, 20, 20 },
    { 10, 20, 20 }
};

/*
================
Btl_RudyAutoRecover

Rudy looks after the party, Jack and Cecilia in a random order before himself (rudyHealOrder).
Under "Defense" a Revive Fruit on the first member that is down; else for the first member at
rudyHealPcts of the plan or less: diseased (UST_DISEASE) the Life Rune (Btl_AutoLifeRune) or
Medicine, else Btl_AutoHealRunes and a berry (Btl_AutoHealBerryByPlan). Returns 1 (an item), 2
(a Guardian) or 0
================
*/
s32 Btl_RudyAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 plan;
    s32 i;
    s32 id;
    s32 pct;
    btlUnit_t *target;

    ret = 0;
    plan = unit->chr->autoBattle - 1;
    // RULE-EXCEPTION: R30, retail keeps the random bit in the loop counter's register ($s3,
    // which only a value live across calls gets), so one variable holds both
    i = rand() & 1;
    rudyHealOrder[0] = i + 1;
    rudyHealOrder[1] = ( i ^ 1 ) + 1;

    for ( i = 0; i < 3; i++ ) {
        id = rudyHealOrder[i];
        if ( plan != 2 || !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( ret == 0
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_REVIVE_FRUIT ) ) {
            ret = 1;
        }
        if ( ret != 0 ) {
            break;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = rudyHealOrder[i];
        if ( !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = rudyHealPcts[plan][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0
                 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEDICINE ) ) {
                ret = 1;
            }
        } else {
            ret = Btl_AutoHealRunes( ctx, unit, member, id, which, plan, ret );
            ret = Btl_AutoHealBerryByPlan( ctx, target, member, id, which, plan, ret );
        }
        if ( ret != 0 ) {
            break;
        }
    }
    return ret;
}

/*
================
Btl_RudyAllOut

"All Out": the first ARM (Btl_ListAutoArms) for one unit, a group, then every group when one
monster is left; else for every group (two groups or more), a group, the rune's Guardian
(Btl_GetRuneIndex, FORCE_SUMMON) and last one unit. The target follows the ARM's target bits and
element (Btl_PickWeakUnit); an ARM without a fitting target is dropped. With an ARM also the Force
Fury Shot or ARM Lock On; else the Guardian, else an attack. Returns 3 (an ARM), 4 (a Guardian),
1 or 2 (an attack on a weak unit or by hp)
================
*/
s32 Btl_RudyAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 n;
    s32 j;
    s16 id;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    s16 list;
    u8  mask;

    id = -1;
    entry = -1;
    list = gameState.forces[member].known;
    cmd = -1;
    if ( Btl_CountMonsters() == 1 ) {
        if ( Btl_ListAutoArms( 4 ) > 0 ) {
            id = menuListIds[0];
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 1 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 2 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
                j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    } else {
        if ( ctx->groups.count >= 2 ) {
            if ( Btl_ListAutoArms( 2 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            if ( Btl_ListAutoArms( 1 ) > 0 ) {
                id = menuListIds[0];
            }
        }
        if ( id < 0 ) {
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY )
                 && ( j = Btl_GetAutoForce( unit, list, FORCE_SUMMON ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                if ( Btl_ListAutoArms( 4 ) > 0 ) {
                    id = menuListIds[0];
                }
            }
        }
    }
    if ( id >= 0 ) {
        mask = armDefs[id].element;
        if ( armDefs[id].targets & TARGET_ENEMIES ) {
            if ( !Btl_CountByElements( ctx, mask, COUNT_NULLIFY ) ) {
                slot = -1;
                group = -1;
            } else {
                id = -1;
            }
        } else if ( armDefs[id].targets & TARGET_GROUP ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) != NULL ) {
                slot = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( !Btl_GroupIgnores( ctx, group, mask ) ) {
                    slot = -1;
                } else {
                    id = -1;
                }
            }
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) == NULL ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) != NULL ) {
                id = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                    id = -1;
                } else {
                    Btl_PickLowestHp( ctx, group, &slot );
                }
            }
        }
    }
    if ( id >= 0 ) {
        entry = Btl_GetAutoForce( unit, list, FORCE_FURY_SHOT );
        if ( entry == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_LOCK_ON );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoArm( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, member, entry - 1 );
    }
    return ret;
}

// the target bits "Balanced" looks for, in turn (Btl_RudyBalanced)
u8 rudyBalancedMasks[] = { 4, 1, 2, 0 };

/*
================
Btl_RudyBalanced

"Balanced": as Btl_RudyAllOut, but the ARM is the first of rudyBalancedMasks' lists whose element
finds a weak unit (Btl_PickWeakUnit), then the first ARM of any list, then the rune's Guardian
================
*/
s32 Btl_RudyBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 i;
    s32 j;
    s32 n;
    s16 id;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    s16 list;
    u8  mask;

    id = -1;
    entry = -1;
    cmd = -1;
    list = gameState.forces[member].known;
    for ( i = 0; i < 3; i++ ) {
        n = Btl_ListAutoArms( rudyBalancedMasks[i] );
        for ( j = 0; j < n; j++ ) {
            id = menuListIds[j];
            if ( Btl_PickWeakUnit( ctx, &group, &slot, armDefs[id].element ) ) {
                i = 3;
                break;
            }
            id = -1;
        }
    }
    if ( id < 0 ) {
        // the first entry of any list (a loop that always stops at its first entry: retail
        // keeps j = 0 in a register and compares it with the count)
        for ( i = 0; i < 3; i++ ) {
            for ( j = 0; j < Btl_ListAutoArms( rudyBalancedMasks[i] ); j++ ) {
                id = menuListIds[j];
                i = 3;
                break;
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as Btl_JackBalanced: the slot in n's register, the entry in j's
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
                j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
                if ( j != 0 ) {
                    entry = j;
                    cmd = n;
                }
            }
        }
    }
    if ( id >= 0 ) {
        mask = armDefs[id].element;
        if ( armDefs[id].targets & TARGET_ENEMIES ) {
            if ( !Btl_CountByElements( ctx, mask, COUNT_RESIST ) ) {
                slot = -1;
                group = -1;
            } else {
                id = -1;
            }
        } else if ( armDefs[id].targets & TARGET_GROUP ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) != NULL ) {
                slot = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( !Btl_GroupIgnores( ctx, group, mask ) ) {
                    slot = -1;
                } else {
                    id = -1;
                }
            }
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) != NULL ) {
            id = -1;
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) == NULL ) {
            Btl_PickGroup( ctx, &group );
            if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                id = -1;
            } else {
                Btl_PickLowestHp( ctx, group, &slot );
            }
        }
    }
    if ( id >= 0 ) {
        entry = Btl_GetAutoForce( unit, list, FORCE_FURY_SHOT );
        if ( entry == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_LOCK_ON );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoArm( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    if ( entry > 0 ) {
        Btl_SetForce( ctx, member, entry - 1 );
    }
    return ret;
}

/*
================
Btl_RudyDefense

"Defense": Btl_RudyAllOut when a monster is 5 levels above Rudy (Btl_PickUnitByLevel), else
Btl_RudyBalanced
================
*/
s32 Btl_RudyDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;
    s32 ret;

    if ( Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 5 ) ) {
        ret = Btl_RudyAllOut( ctx, unit, member, which, 1 );
    } else {
        ret = Btl_RudyBalanced( ctx, unit, member, which, 1 );
    }
    return ret;
}

/*
================
Btl_RudySurvival

"Survival": Btl_RudyBalanced when the monster Btl_PickUnitByHp picks is 5 levels above Rudy;
else an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
================
*/
s32 Btl_RudySurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;
    btlUnit_t *target;

    target = Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    if ( target->def->level >= unit->chr->level + 5 ) {
        return Btl_RudyBalanced( ctx, unit, member, which, 1 );
    }
    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_RudyReserve

"Reserve": an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
================
*/
s32 Btl_RudyReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_RudyAutoTurn

Rudy's early pick at the start of his turn (Btl_AutoTurn): Btl_RudyAutoDefend; under "Defense"
a trial Btl_RudyBalanced (its command cleared again), and when that would attack by hp (2),
Protector unless it is already on
================
*/
void Btl_RudyAutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 n;

    if ( Btl_RudyAutoDefend( ctx, unit, 0, 0, 1 ) ) {
        return;
    }
    plan = unit->chr->autoBattle - 1;
    if ( plan != 2 ) {
        return;
    }
    n = Btl_RudyBalanced( ctx, unit, 0, 0, 0 );
    unit->cmds[0].kind = 0;
    unit->forceCost = 0;
    unit->force = 0;
    if ( n == plan && !Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
        n = Btl_GetAutoForce( unit, gameState.forces[0].known, FORCE_PROTECTOR );
        if ( n != 0 ) {
            Btl_SetForce( ctx, 0, n - 1 );
        }
    }
}

/*
================
Btl_RudyAutoCmd

Rudy's command on Auto Battle (Btl_PickAutoCmd): none while he defends or uses Protector; else
Btl_RudyAutoRecover, then the handler of his plan (autoBattle - 1: Btl_RudyAllOut ..
Btl_RudyReserve)
================
*/
void Btl_RudyAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == CMD_DEFEND || unit->force == FORCE_PROTECTOR ) {
        return;
    }
    member = 0;
    which = 0;
    plan = unit->chr->autoBattle - 1;
    if ( Btl_RudyAutoRecover( ctx, unit, member, which, 1 ) ) {
        return;
    }
    switch ( plan ) {
    case 0:
        Btl_RudyAllOut( ctx, unit, member, which, 1 );
        break;
    case 1:
        Btl_RudyBalanced( ctx, unit, member, which, 1 );
        break;
    case 2:
        Btl_RudyDefense( ctx, unit, member, which, 1 );
        break;
    case 3:
        Btl_RudySurvival( ctx, unit, member, which, 1 );
        break;
    case 4:
        Btl_RudyReserve( ctx, unit, member, which, 1 );
        break;
    }
}
