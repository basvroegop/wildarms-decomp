// btl_auto_jack.c -- Jack's Auto Battle: his plans, his turn and his pickers
// Starts at file offset 0x89CC8 of WILDARMS.EXE; lane 138 put the first half, the end of btl_auto.c
// (formerly 858BC.c), before the second, the whole of this file until then (formerly 8ACEC.c, from
// 0x8ACEC). That a boundary lies in or at the start of Jack's functions is proven, its place is a
// choice, see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// the party slots in the order Jack looks after them
s16 jackHealOrder[4] = { 1, 2, 0, 0 };

/* ===== Jack's Auto Battle ===== */

// by plan: the HP percentage under which Jack defends (Btl_JackAutoDefend); 0 never
s16 jackDefendPcts[6] = { 0, 0, 30, 0, 0, 0 };

/*
================
Btl_JackAutoDefend

Has Jack (member) defend when he is down to jackDefendPcts of his plan, the party has no Mega,
Potion or Heal Berry and Cecilia can pay for "Heal" (as Btl_RudyAutoDefend); 1 when it did
================
*/
s32 Btl_JackAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 1 );

    if ( target == NULL || jackDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * jackDefendPcts[plan] / 100 < target->hp ) {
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

// by plan and party slot: the HP percentage under which Jack heals the member (Btl_JackAutoRecover)
s16 jackHealPcts[5][3] = {
    { 10, 20, 10 },
    { 10, 25, 10 },
    { 20, 60, 20 },
    { 10, 25, 10 },
    { 0, 20, 0 }
};

/*
================
Btl_JackAutoRecover

Jack looks after the party in the order jackHealOrder, as Btl_RudyAutoRecover, with Heal Blade
(FASTDRAW_HEAL_BLADE, Btl_ListAutoFastDraws mask 16) before Medicine or a berry. After a pick,
unless he has a Force or arg4 is set, also Accelerator. Returns 1 (an item), 2 (a Guardian), 3
(Heal Blade) or 0
================
*/
s32 Btl_JackAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 i;
    s32 plan;
    s32 j;
    s32 n;
    s32 id;
    s32 pct;
    s32 listId;
    s32 entry;
    btlUnit_t *target;

    ret = 0;
    plan = unit->chr->autoBattle - 1;

    for ( i = 0; i < 3; i++ ) {
        id = jackHealOrder[i];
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
        id = jackHealOrder[i];
        if ( !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = jackHealPcts[plan][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
            if ( ret != 0 ) {
                break;
            }
            n = Btl_ListAutoFastDraws( 16 );
            for ( j = 0; j < n; j++ ) {
                if ( menuListIds[j] == FASTDRAW_HEAL_BLADE ) {
                    Btl_SetSkillCmd( ctx, member, which, GROUP_PARTY, id, FASTDRAW_HEAL_BLADE,
                                     Btl_FindAutoFastDraw( FASTDRAW_HEAL_BLADE ) );
                    ret = 3;
                }
            }
            if ( ret == 0
                 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEDICINE ) ) {
                ret = 1;
            }
        } else {
            ret = Btl_AutoHealRunes( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0 ) {
                n = Btl_ListAutoFastDraws( 16 );
                for ( j = 0; j < n; j++ ) {
                    listId = menuListIds[j];
                    if ( listId == FASTDRAW_HEAL_BLADE ) {
                        Btl_SetSkillCmd( ctx, member, which, GROUP_PARTY, id, listId,
                                         Btl_FindAutoFastDraw( FASTDRAW_HEAL_BLADE ) );
                        ret = 3;
                    }
                }
            }
            ret = Btl_AutoHealBerryByPlan( ctx, target, member, id, which, plan, ret );
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret != 0 && unit->force == 0 && arg4 == 0 ) {
        entry = Btl_GetAutoForce( unit, gameState.forces[member].known, FORCE_ACCELERATOR );
        if ( entry != 0 ) {
            Btl_SetForce( ctx, member, entry - 1 );
        }
    }
    return ret;
}

/*
================
Btl_CheckFastDrawTarget

Fast Draw id, or -1 by its kind (id % 16): kinds 14, 8 and 5 ("Void", "Soul Breaker", "Divide
Shot") when Btl_PickOpenUnit finds a unit open to mode 9, kind 11 ("Shadow Bind") to mode 3, kind
12 ("Phazer Zapp") when the group Btl_PickGroup picks ignores Jack's attackElements
(Btl_GroupIgnores)
================
*/
s16 Btl_CheckFastDrawTarget( btlCtx_t *ctx, btlUnit_t *unit, s16 id )
{
    s16 group;
    s16 slot;
    s16 kind;

    kind = id % 16;
    if ( kind == 14 || kind == 8 || kind == 5 ) {
        if ( Btl_PickOpenUnit( ctx, &group, &slot, 9 ) ) {
            id = -1;
        }
    } else if ( kind == 11 ) {
        if ( Btl_PickOpenUnit( ctx, &group, &slot, 3 ) ) {
            id = -1;
        }
    } else if ( kind == 12 ) {
        Btl_PickGroup( ctx, &group );
        if ( Btl_GroupIgnores( ctx, group, unit->attackElements ) ) {
            id = -1;
        }
    }
    return id;
}

/*
================
Btl_JackAllOut

"All Out": as Btl_RudyAllOut with Jack's Fast Draws (Btl_ListAutoFastDraws), in each list the
first that Btl_CheckFastDrawTarget allows (else the list's last). The target follows the Fast
Draw's target bits; with a Fast Draw also Accelerator, with an attack Sonic Vision (unless
arg4)
================
*/
s32 Btl_JackAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 ret;
    s32 j;
    s32 n;
    s16 id;
    s16 kind;
    s16 entry;
    s16 cmd;
    s16 group;
    s16 slot;
    u8  list;

    id = -1;
    entry = -1;
    cmd = -1;
    list = gameState.forces[member].known;
    if ( Btl_CountMonsters() == 1 ) {
        n = Btl_ListAutoFastDraws( 4 );
        if ( n > 0 ) {
            for ( j = 0; j < n; j++ ) {
                id = menuListIds[j];
                if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                    break;
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 2 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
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
    } else {
        if ( ctx->groups.count >= 2 ) {
            n = Btl_ListAutoFastDraws( 2 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            n = Btl_ListAutoFastDraws( 1 );
            if ( n > 0 ) {
                for ( j = 0; j < n; j++ ) {
                    id = menuListIds[j];
                    if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                        break;
                    }
                }
            }
        }
        if ( id < 0 ) {
            // RULE-EXCEPTION: R30, as above
            n = Btl_GetRuneIndex( unit );
            if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY )
                 && ( j = Btl_GetAutoForce( unit, list, FORCE_SUMMON ) ) != 0 ) {
                entry = j;
                cmd = n;
            } else {
                n = Btl_ListAutoFastDraws( 4 );
                if ( n > 0 ) {
                    for ( j = 0; j < n; j++ ) {
                        id = menuListIds[j];
                        if ( Btl_CheckFastDrawTarget( ctx, unit, id ) != -1 ) {
                            break;
                        }
                    }
                }
            }
        }
    }
    if ( id >= 0 ) {
        kind = id % 16;
        if ( fastDrawDefs[kind].targets & TARGET_ENEMIES ) {
            slot = -1;
            group = -1;
        } else if ( fastDrawDefs[kind].targets & TARGET_GROUP ) {
            Btl_PickGroup( ctx, &group );
            slot = -1;
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            if ( kind != 12 ) {
                id = -1;
            }
        } else {
            Btl_PickGroup( ctx, &group );
            Btl_PickLowestHp( ctx, group, &slot );
        }
    }
    if ( id >= 0 ) {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_ACCELERATOR );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoFastDraw( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_SONIC_VISION );
        }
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

// the target bits "Balanced" looks for, in turn (Btl_JackBalanced)
u8 jackBalancedMasks[] = { 4, 1, 2, 0 };

/*
================
Btl_JackBalanced

"Balanced": the first Fast Draw of jackBalancedMasks' lists that Btl_CheckFastDrawTarget
allows, its target by its fastDrawDefs bits; else the rune's Guardian (Btl_GetRuneIndex,
FORCE_SUMMON), else an attack. Unless arg4 is set, also Accelerator with a Fast Draw and Sonic
Vision with an attack. Returns 3, 4, or 1 or 2 by how it found the target
================
*/
s32 Btl_JackBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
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
    u8  list;

    id = -1;
    entry = -1;
    cmd = -1;
    list = gameState.forces[member].known;
    for ( i = 0; i < 3; i++ ) {
        n = Btl_ListAutoFastDraws( jackBalancedMasks[i] );
        for ( j = 0; j < n; j++ ) {
            if ( menuListIds[j] < 16
                 && Btl_CheckFastDrawTarget( ctx, unit, id = menuListIds[j] ) != -1 ) {
                i = 3;
                break;
            }
        }
    }
    if ( id < 0 ) {
        // RULE-EXCEPTION: R30, retail keeps the slot in the register of n ($s2) and the entry in
        // that of j ($s0); separate locals take other registers and change the code
        n = Btl_GetRuneIndex( unit );
        if ( n >= 0 && !Btl_CountByElements( ctx, guardianDefs[n].element, COUNT_NULLIFY ) ) {
            j = Btl_GetAutoForce( unit, list, FORCE_SUMMON );
            if ( j != 0 ) {
                entry = j;
                cmd = n;
            }
        }
    }
    if ( id >= 0 ) {
        if ( fastDrawDefs[id].targets & TARGET_ENEMIES ) {
            slot = -1;
            group = -1;
        } else if ( fastDrawDefs[id].targets & TARGET_GROUP ) {
            Btl_PickGroup( ctx, &group );
            slot = -1;
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            if ( id != 12 ) {
                id = -1;
            }
        } else {
            Btl_PickGroup( ctx, &group );
            Btl_PickLowestHp( ctx, group, &slot );
        }
    }
    if ( id >= 0 ) {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_ACCELERATOR );
        }
        Btl_SetSkillCmd( ctx, member, which, group, slot, id, Btl_FindAutoFastDraw( id ) );
        ret = 3;
    } else if ( cmd >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, cmd );
        ret = 4;
    } else {
        if ( arg4 == 0 ) {
            entry = Btl_GetAutoForce( unit, list, FORCE_SONIC_VISION );
        }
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
Btl_JackDefense

"Defense": Btl_JackAllOut when a monster is 3 levels above Jack (Btl_PickUnitByLevel), else
Btl_JackBalanced
================
*/
void Btl_JackDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 3 ) ) {
        Btl_JackAllOut( ctx, unit, member, which, 1 );
    } else {
        Btl_JackBalanced( ctx, unit, member, which, 1 );
    }
}

/*
================
Btl_JackSurvival

"Survival": Btl_JackBalanced when the monster Btl_PickUnitByHp picks is 3 levels above Jack;
else an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
================
*/
s32 Btl_JackSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( Btl_PickUnitByHp( ctx, &group, &slot, 0 )->def->level >= unit->chr->level + 3 ) {
        Btl_JackBalanced( ctx, unit, member, which, 1 );
        return 1;
    }
    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_JackReserve

"Reserve": an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
================
*/
s32 Btl_JackReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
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
Btl_JackAutoTurn

Jack's early pick at the start of his turn (btl_auto's Btl_AutoTurn): Btl_JackAutoDefend, else
Btl_JackAutoRecover or the handler of his plan (autoBattle: 1 "All Out" .. 5 "Reserve"); the
pick is cleared again unless it set Accelerator or Sonic Vision
================
*/
void Btl_JackAutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 member = 1;
    s32 which = 0;

    if ( Btl_JackAutoDefend( ctx, unit, member, which, 1 ) ) {
        return;
    }
    if ( !Btl_JackAutoRecover( ctx, unit, member, which, 0 ) ) {
        switch ( unit->chr->autoBattle ) {
        case 1:
            Btl_JackAllOut( ctx, unit, member, which, 0 );
            break;
        case 2:
            Btl_JackBalanced( ctx, unit, member, which, 0 );
            break;
        case 3:
            Btl_JackDefense( ctx, unit, member, which, 0 );
            break;
        case 4:
            Btl_JackSurvival( ctx, unit, member, which, 0 );
            break;
        case 5:
            Btl_JackReserve( ctx, unit, member, which, 0 );
            break;
        }
    }
    if ( unit->force != FORCE_ACCELERATOR && unit->force != FORCE_SONIC_VISION ) {
        unit->cmds[0].kind = 0;
        unit->forceCost = 0;
        unit->force = 0;
    }
}

/*
================
Btl_JackAutoCmd

Jack's command on Auto Battle (btl_auto's Btl_PickAutoCmd): none while he defends, uses Accelerator
or is in step 3; else Btl_JackAutoRecover, then the handler of his plan (autoBattle - 1:
Btl_JackAllOut .. Btl_JackReserve)
================
*/
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == CMD_DEFEND || unit->force == FORCE_ACCELERATOR || unit->step == 3 ) {
        return;
    }
    member = 1;
    which = 0;
    plan = unit->chr->autoBattle - 1;
    if ( Btl_JackAutoRecover( ctx, unit, member, which, 1 ) ) {
        return;
    }
    switch ( plan ) {
    case 0:
        Btl_JackAllOut( ctx, unit, member, which, 1 );
        break;
    case 1:
        Btl_JackBalanced( ctx, unit, member, which, 1 );
        break;
    case 2:
        Btl_JackDefense( ctx, unit, member, which, 1 );
        break;
    case 3:
        Btl_JackSurvival( ctx, unit, member, which, 1 );
        break;
    case 4:
        Btl_JackReserve( ctx, unit, member, which, 1 );
        break;
    }
}
