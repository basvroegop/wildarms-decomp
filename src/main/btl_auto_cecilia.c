// btl_auto_cecilia.c -- Cecilia's Auto Battle (her plans by autoBattleNames) and the ARM accessors
// Starts at file offset 0x8B14C of WILDARMS.EXE, formerly 8B14C.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

/* ===== Cecilia's Auto Battle: helpers ===== */

/*
================
Btl_CeciliaCast

Sets Cecilia's command which of party member member to spell id at the unit of group and target,
when she knows it and can pay for it (btl_auto's Btl_FindAutoSpell); a spell whose target bits
(spellDef_t.targets) have TARGET_GROUP takes the whole group, TARGET_ENEMIES every group. 1 when
set, else 0 (invented name, R7)
================
*/
s32 Btl_CeciliaCast( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 group,
                   s32 target, s32 id )
{
    s32 ret = 0;
    s32 found;
    s32 bits;

    found = Btl_FindAutoSpell( id );
    if ( found >= 0 ) {
        bits = spellDefs[id].targets;
        if ( bits & TARGET_GROUP ) {
            target = -1;
        }
        if ( bits & TARGET_ENEMIES ) {
            target = -1;
            group = -1;
        }
        Btl_SetSkillCmd( ctx, member, which, group, target, id, found );
        ret = 1;
    }
    return ret;
}

/*
================
Btl_AutoDefendMember

Btl_CeciliaAutoDefend for the party member ward and command which: has member defend when ward
is down to ceciliaDefendPcts of the plan, the party has no Mega, Potion or Heal Berry and
Cecilia cannot pay for "Heal". No caller (invented name, R7)
================
*/
s32 Btl_AutoDefendMember( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 ward, s32 which )
{
    s32       plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( ward );

    if ( target == NULL || ceciliaDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * ceciliaDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( Btl_FindAutoItem( ITEM_MEGA_BERRY ) >= 0 || Btl_FindAutoItem( ITEM_POTION_BERRY ) >= 0
         || Btl_FindAutoItem( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp >= spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

/*
================
Btl_CeciliaAutoDefend

Has Cecilia (member) defend when she is down to ceciliaDefendPcts of her plan, the party has no
Mega, Potion or Heal Berry and she cannot pay for "Heal" herself; 1 when it did. Btl_RudyAutoDefend
(btl_auto_rudy) and Btl_JackAutoDefend (btl_auto_jack) are Rudy's and Jack's: they defend while
Cecilia can heal them (invented name, R7)
================
*/
s32 Btl_CeciliaAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32       plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 2 );

    if ( target == NULL || ceciliaDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * ceciliaDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( Btl_FindAutoItem( ITEM_MEGA_BERRY ) >= 0 || Btl_FindAutoItem( ITEM_POTION_BERRY ) >= 0
         || Btl_FindAutoItem( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp >= spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    Btl_CountDefends( ctx, member );
    return 1;
}

/*
================
Btl_CeciliaAutoRecover

Cecilia looks after the party, in the order ceciliaHealOrder, counting the members at 3/4 of their
HP or less. A member that is down: the Life Rune's Guardian at Force level 3, else (not under
"Reserve") "Revive" or a Revive Fruit. A member at ceciliaHealPcts of the plan or less: diseased
(UST_DISEASE) the Life Rune (btl_auto's Btl_AutoLifeRune), "Restore" or Medicine; else
Btl_AutoHealRunes and "Heal" or an item (Btl_AutoHealBerryByPlan), the item first when two or more
are low. With an item and two or more low, the Force at level 1 for every target. Returns 1 (an
item), 2 (a Guardian), 3 (a spell) or 0 (invented name, R7)
================
*/
s32 Btl_CeciliaAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32       lowCount = 0;
    s32       ret = 0;
    s32       plan;
    s32       i;
    s32       id;
    s32       pct;
    s32       n;
    btlUnit_t *target;

    plan = unit->chr->autoBattle - 1;

    for ( i = 0; i < 3; i++ ) {
        id = ceciliaHealOrder[i];
        if ( !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target->maxHp * 3 / 4 >= target->hp ) {
            lowCount++;
        }
        if ( target == NULL || target->hp != 0 ) {
            continue;
        }
        if ( unit->chr->equip[EQUIP_RUNE] == ITEM_LIFE_RUNE ) {
            n = Btl_GetAutoForce( unit, gameState.forces[member].known, 3 );
            if ( n != 0 ) {
                Btl_SetGuardianCmd( ctx, member, which,
                                    RUNE_COUNT + ITEM_LIFE_RUNE - ITEM_FIRST_RUNE );
                Btl_SetForce( ctx, member, n - 1 );
                ret = 2;
            }
        }
        if ( plan != 4 && ret == 0
             && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_REVIVE ) ) {
            ret = 3;
        }
        if ( plan != 4 && ret == 0
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_REVIVE_FRUIT ) ) {
            ret = 1;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = ceciliaHealOrder[i];
        if ( !Game_FindInParty( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = ceciliaHealPcts[plan][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0
                 && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_RESTORE ) ) {
                ret = 3;
            }
            if ( ret == 0
                 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEDICINE ) ) {
                ret = 1;
            }
        } else {
            ret = Btl_AutoHealRunes( ctx, unit, member, id, which, plan, ret );
            if ( lowCount >= 2 && Btl_GetAutoForce( unit, gameState.forces[member].known, 1 ) ) {
                ret = Btl_AutoHealBerryByPlan( ctx, target, member, id, which, plan, ret );
                if ( plan != 4 && ret == 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_HEAL ) ) {
                    ret = 3;
                }
            } else {
                if ( plan != 4 && ret == 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_HEAL ) ) {
                    ret = 3;
                }
                ret = Btl_AutoHealBerryByPlan( ctx, target, member, id, which, plan, ret );
            }
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret == 1 && lowCount >= 2 ) {
        n = Btl_GetAutoForce( unit, gameState.forces[member].known, 1 );
        if ( n != 0 ) {
            Btl_SetForce( ctx, member, n - 1 );
            unit->cmds[0].targetSlot = -1;
        }
    }
    return ret;
}

/*
================
Btl_CeciliaPickSpell

The first spell of Cecilia's list with target bits mask (btl_auto's Btl_ListAutoSpells: those she
can pay for, in a random order) that the group of a unit weak to its element does not shrug off
(Btl_GroupIgnores), or, when no unit is weak to it, that no unit nullifies or absorbs
(Btl_CountByElements); -1 for none (invented name, R7)
================
*/
s32 Btl_CeciliaPickSpell( btlCtx_t *ctx, s32 mask )
{
    s16 group;
    s16 slot;
    s32 i;
    s32 count;
    s32 ok;
    s32 id = -1;

    count = Btl_ListAutoSpells( mask );
    if ( count > 0 ) {
        for ( i = 0; i < count; i++ ) {
            id = menuListIds[i];
            if ( Btl_PickWeakUnit( ctx, &group, &slot, spellDefs[id].mask ) ) {
                ok = Btl_GroupIgnores( ctx, group, spellDefs[id].mask );
            } else {
                ok = Btl_CountByElements( ctx, spellDefs[id].mask, COUNT_NULLIFY );
            }
            if ( !ok ) {
                return id;
            }
            id = -1;
        }
    }
    return id;
}

/* ===== Cecilia's Auto Battle: the plans (autoBattleNames) ===== */

/*
================
Btl_CeciliaAllOut

Plan 0, "All Out" ("Fight with maximum power."): the Guardian of her rune at Force level 3 (the
id from RUNE_COUNT on) or 2, unless a unit nullifies or absorbs its element; else an attack spell
(Btl_CeciliaPickSpell: against one monster the kinds 4, 1, 2, else 2 with two groups or more,
then 1) aimed by its target bits; else a plain attack on a weak unit or the one Btl_PickUnitByHp
picks. Returns 1 or 2 (an attack), 3 (a spell) or 4 (a Guardian) (invented name, R7)
================
*/
s32 Btl_CeciliaAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;
    s16 key;
    s16 spell = -1;
    s16 uses = -1;
    s16 item = -1;
    s32 idx;
    s32 n;
    s32 bits;
    s32 mask;
    s32 ret;

    key = gameState.forces[member].known;
    idx = Btl_GetRuneIndex( unit );
    if ( idx >= 0 && !Btl_CountByElements( ctx, guardianDefs[idx].element, COUNT_NULLIFY ) ) {
        n = Btl_GetAutoForce( unit, key, 3 );
        if ( n != 0 ) {
            uses = n;
            item = idx + RUNE_COUNT;
        } else {
            n = Btl_GetAutoForce( unit, key, 2 );
            if ( n != 0 ) {
                uses = n;
                item = idx;
            }
        }
    }

    if ( item < 0 ) {
        if ( Btl_CountMonsters() == 1 ) {
            spell = Btl_CeciliaPickSpell( ctx, 4 );
            if ( spell < 0 ) {
                spell = Btl_CeciliaPickSpell( ctx, 1 );
                if ( spell < 0 ) {
                    spell = Btl_CeciliaPickSpell( ctx, 2 );
                }
            }
        } else {
            if ( ctx->groups.count >= 2 ) {
                spell = Btl_CeciliaPickSpell( ctx, 2 );
            }
            if ( spell < 0 ) {
                spell = Btl_CeciliaPickSpell( ctx, 1 );
            }
        }
    }

    if ( spell >= 0 ) {
        bits = spellDefs[spell].targets;
        mask = spellDefs[spell].mask;
        if ( bits & TARGET_ENEMIES ) {
            if ( !Btl_CountByElements( ctx, mask, COUNT_NULLIFY ) ) {
                slot = -1;
                group = -1;
            } else {
                spell = -1;
            }
        } else if ( bits & TARGET_GROUP ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) ) {
                slot = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                    spell = -1;
                } else {
                    slot = -1;
                }
            }
        } else if ( !Btl_PickWeakUnit( ctx, &group, &slot, mask ) ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
                spell = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                    spell = -1;
                } else {
                    Btl_PickLowestHp( ctx, group, &slot );
                }
            }
        }
    }

    if ( spell >= 0 ) {
        Btl_SetSkillCmd( ctx, member, which, group, slot, spell, Btl_FindAutoSpell( spell ) );
        ret = 3;
    } else if ( item >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, item );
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
    if ( uses > 0 ) {
        Btl_SetForce( ctx, member, uses - 1 );
    }
    return ret;
}

#ifdef NON_MATCHING
// NON_MATCHING: same code and CFG as retail; register allocation swaps ctx (retail $s5) and
// spell (retail $s4). The reuse of `i` and `idx` is what brings the other locals onto retail's
// registers; it stays open until the swap is explained. Global-alloc priority (greg dump):
// ctx 4*23/199 = 0.462, spell 4*16/145 = 0.441, so ctx is allocated first; retail needs spell
// first (one more spell ref, or two fewer ctx refs). Declaration order and if-nesting are flat.
// Permuter (default, decl, temps, control, types): every exact state adds loop depth around
// spell's refs (a do/while (0) round a `spell = -1`, or round the search loops), the one weight
// that tips the priority; none is source. Starting spell's life after the first call gives
// retail's registers but moves the -1 out of the prologue. Wall: register (priority), open.
// Sweep 2 (2026-12-02): forms that add one spell reference outside the loops (the bits 0x2 test
// inverted, the last search arm inverted, spell != -1 for the tests, an early exit of the outer
// search loop on spell >= 0, the bits 0x1 arm with one slot = -1 under a spell test): flat or worse
// (153..1470 against 145)
// Lane 20 (2026-12-05): ret as `i`, the search test as two nested ifs, a separate count local:
// flat (29 words) or worse
// Lane 102: EU (cdk) reads the targets bits with no `& 0x1F` and tests 2 and 1 on one shifted
// value: two direct field tests (now in place; US unchanged, EU exact there, the extra spell
// reference is cse'd, so its priority does not move). EU's remaining differences are all in the
// search loops (+0x100..+0x198; before, they ran to the end): cdk hoists &spellDefs out of the
// outer loop here, EU only to the inner loop's preheader (so EU's outer loop differs; a separate
// count local is worse in US and EU)
/*
================
Btl_CeciliaBalanced

Plan 1, "Balanced" ("Balanced offense and defense."): as Btl_CeciliaAllOut, with the first spell
of the kinds ceciliaBalancedKinds (4, 1, 2) that a weak unit's group does not shrug off (invented
name, R7)
================
*/
s32 Btl_CeciliaBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;
    s16 key;
    s16 spell = -1;
    s16 uses = -1;
    s16 item = -1;
    s32 idx;
    s32 i;
    s32 j;
    s32 mask;
    s32 ret;

    key = gameState.forces[member].known;
    idx = Btl_GetRuneIndex( unit );
    if ( idx >= 0 && !Btl_CountByElements( ctx, guardianDefs[idx].element, COUNT_NULLIFY ) ) {
        i = Btl_GetAutoForce( unit, key, 3 );
        if ( i != 0 ) {
            uses = i;
            item = idx + RUNE_COUNT;
        } else {
            i = Btl_GetAutoForce( unit, key, 2 );
            if ( i != 0 ) {
                uses = i;
                item = idx;
            }
        }
    }

    if ( item < 0 ) {
        for ( j = 0; j < 3; j++ ) {
            idx = Btl_ListAutoSpells( ceciliaBalancedKinds[j] );
            for ( i = 0; i < idx; i++ ) {
                spell = menuListIds[i];
                if ( Btl_PickWeakUnit( ctx, &group, &slot, spellDefs[spell].mask )
                     && !Btl_GroupIgnores( ctx, group, spellDefs[spell].mask ) ) {
                    j = 3;
                    break;
                }
                spell = -1;
            }
        }
    }

    if ( spell >= 0 ) {
        mask = spellDefs[spell].mask;
        if ( spellDefs[spell].targets & TARGET_ENEMIES ) {
            if ( !Btl_CountByElements( ctx, mask, COUNT_RESIST ) ) {
                slot = -1;
                group = -1;
            } else {
                spell = -1;
            }
        } else if ( spellDefs[spell].targets & TARGET_GROUP ) {
            if ( Btl_PickWeakUnit( ctx, &group, &slot, mask ) ) {
                slot = -1;
            } else {
                Btl_PickGroup( ctx, &group );
                if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                    spell = -1;
                } else {
                    slot = -1;
                }
            }
        } else if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            spell = -1;
        } else if ( !Btl_PickWeakUnit( ctx, &group, &slot, mask ) ) {
            Btl_PickGroup( ctx, &group );
            if ( Btl_GroupIgnores( ctx, group, mask ) ) {
                spell = -1;
            } else {
                Btl_PickLowestHp( ctx, group, &slot );
            }
        }
    }

    if ( spell >= 0 ) {
        Btl_SetSkillCmd( ctx, member, which, group, slot, spell, Btl_FindAutoSpell( spell ) );
        ret = 3;
    } else if ( item >= 0 ) {
        Btl_SetGuardianCmd( ctx, member, which, item );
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
    if ( uses > 0 ) {
        Btl_SetForce( ctx, member, uses - 1 );
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/btl_auto_cecilia", Btl_CeciliaBalanced);
#endif

/*
================
Btl_CeciliaDefense

Plan 2, "Defense": "Balanced" when no monster is five levels or more above Cecilia, else "All
Out". The help lines give this as "Survival" ("Combines All Out and Balanced."); Rudy's plan 2
(btl_auto_rudy's Btl_RudyDefense) does the same (invented name, R7)
================
*/
s32 Btl_CeciliaDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 5 ) ) {
        Btl_CeciliaBalanced( ctx, unit, member, which, 1 );
        return 1;
    }
    Btl_CeciliaAllOut( ctx, unit, member, which, 1 );
    return 1;
}

/*
================
Btl_CeciliaSurvival

Plan 3, "Survival": with more than half her MP, six support spells in a random order:
"Hi-Shield" (or "Shield" per member) when the strongest hit reaches a third of the HP, "Dark
Blow" and "Light Blow" on Rudy and Jack when monsters are weak to evil or holy, "Sleep" on a
unit of a group of two or more, "Confusion" on a lone one, "Hyper" when a monster has as much HP
as the whole party. Else "Balanced" against a monster five levels above her, or a plain attack.
The help lines give this as "Defense" ("Focus on defense and recovery.") (invented name, R7)
================
*/
s32 Btl_CeciliaSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    u8        tried[6];
    s16       group;
    s16       slot;
    s32       i;
    s32       j;
    s32       r;
    s32       found;
    s16       known;
    s16       total;
    btlUnit_t *target;

    for ( i = 5; i >= 0; i-- ) {
        tried[i] = 0;
    }

    if ( unit->maxMp / 2 < unit->mp ) {
        for ( i = 0; i < 6; i++ ) {
            r = rand() % 6;
            while ( tried[r] ) {
                r = ( r + 1 ) % 6;
            }
            tried[r] = 1;

            switch ( r ) {
            case 0:
                if ( Btl_CalcStrongestHit( ctx, unit ) < unit->def->maxHp / 3 ) {
                    break;
                }
                known = Btl_FindAutoSpell( SPELL_HI_SHIELD );
                if ( known >= 0 ) {
                    found = 0;
                    target = Btl_GetCharUnit( 0 );
                    if ( target != NULL ) {
                        found = Btl_GetStateValue( target, UST_SHIELD ) > 0;
                    }
                    target = Btl_GetCharUnit( 1 );
                    if ( target != NULL && Btl_GetStateValue( target, UST_SHIELD ) > 0 ) {
                        found |= 1;
                    }
                    target = Btl_GetCharUnit( 2 );
                    if ( target != NULL && Btl_GetStateValue( target, UST_SHIELD ) > 0 ) {
                        found |= 1;
                    }
                    if ( !found
                         && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, -1,
                                             SPELL_HI_SHIELD ) ) {
                        return 1;
                    }
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0
                     && Btl_GetStateValue( target, UST_SHIELD ) <= 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 0,
                                         SPELL_SHIELD ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 2 );
                if ( target != NULL && target->hp != 0
                     && Btl_GetStateValue( target, UST_SHIELD ) <= 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 2,
                                         SPELL_SHIELD ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0
                     && Btl_GetStateValue( target, UST_SHIELD ) <= 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 1,
                                         SPELL_SHIELD ) ) {
                    return 1;
                }
                break;

            case 1:
                if ( !Btl_CountWeakTo( ctx, ELEM_EVIL ) ) {
                    break;
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0
                     && !Btl_TestBit( target->stateBits, UST_DARK_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 0,
                                         SPELL_DARK_BLOW ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0
                     && !Btl_TestBit( target->stateBits, UST_DARK_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 1,
                                         SPELL_DARK_BLOW ) ) {
                    return 1;
                }
                break;

            case 2:
                if ( !Btl_CountWeakTo( ctx, ELEM_HOLY ) ) {
                    break;
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0
                     && !Btl_TestBit( target->stateBits, UST_LIGHT_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 0,
                                         SPELL_LIGHT_BLOW ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0
                     && !Btl_TestBit( target->stateBits, UST_LIGHT_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 1,
                                         SPELL_LIGHT_BLOW ) ) {
                    return 1;
                }
                break;

            case 3:
                if ( Btl_PickOpenUnit( ctx, &group, &slot, UST_SLEEP )
                     && ctx->groups.group[group].count >= 2
                     && Btl_CeciliaCast( ctx, unit, member, which, group, slot, SPELL_SLEEP ) ) {
                    return 1;
                }
                break;

            case 4:
                if ( Btl_PickOpenUnit( ctx, &group, &slot, UST_CONFUSION )
                     && ctx->groups.group[group].count == 1
                     && Btl_CeciliaCast( ctx, unit, member, which, group, slot,
                                         SPELL_CONFUSION ) ) {
                    return 1;
                }
                break;

            case 5:
                total = 0;
                for ( j = 0; j < 3; j++ ) {
                    if ( partyList.ids[j] >= 0 ) {
                        total += gameState.chars[partyList.ids[j]].maxHp;
                    }
                }
                if ( Btl_PickUnitByHp( ctx, &group, &slot, 1 )->def->maxHp < total ) {
                    break;
                }
                for ( j = 0; j < 3; j++ ) {
                    target = Btl_GetCharUnit( j );
                    if ( target == NULL ) {
                        continue;
                    }
                    if ( Btl_TestBit( target->stateBits, UST_HYPER )
                         && target->stateValues[UST_HYPER] >= 100 ) {
                        continue;
                    }
                    if ( Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, j,
                                          SPELL_HYPER ) ) {
                        return 1;
                    }
                }
                break;
            }
        }
    }

    if ( Btl_PickUnitByHp( ctx, &group, &slot, 0 )->def->level >= unit->chr->level + 5 ) {
        Btl_CeciliaBalanced( ctx, unit, member, which, 1 );
    } else {
        if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
        }
        Btl_SetAttackCmd( ctx, member, which, group, slot );
    }
    return 1;
}

/*
================
Btl_CeciliaReserve

Plan 4, "Reserve" ("Don't use magic or force."): a plain attack on a weak unit or the one
Btl_PickUnitByHp picks (invented name, R7)
================
*/
s32 Btl_CeciliaReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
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
Btl_CeciliaAutoTurn

Cecilia's early pick at the start of her turn (btl_auto's Btl_AutoTurn): Btl_CeciliaAutoDefend
(invented name, R7)
================
*/
void Btl_CeciliaAutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_CeciliaAutoDefend( ctx, unit, 2, 0, 1 );
}

/*
================
Btl_CeciliaAutoCmd

Cecilia's command on Auto Battle (btl_auto's Btl_PickAutoCmd, by party slot): none while she
defends; else Btl_CeciliaAutoRecover, then the handler of her plan (autoBattle - 1:
Btl_CeciliaAllOut .. Btl_CeciliaReserve) (invented name, R7)
================
*/
void Btl_CeciliaAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == CMD_DEFEND ) {
        return;
    }
    member = 2;
    which = 0;
    plan = unit->chr->autoBattle - 1;
    if ( Btl_CeciliaAutoRecover( ctx, unit, member, which, 1 ) ) {
        return;
    }
    switch ( plan ) {
    case 0:
        Btl_CeciliaAllOut( ctx, unit, member, which, 1 );
        break;
    case 1:
        Btl_CeciliaBalanced( ctx, unit, member, which, 1 );
        break;
    case 2:
        Btl_CeciliaDefense( ctx, unit, member, which, 1 );
        break;
    case 3:
        Btl_CeciliaSurvival( ctx, unit, member, which, 1 );
        break;
    case 4:
        Btl_CeciliaReserve( ctx, unit, member, which, 1 );
        break;
    }
}

/* ===== The ARM accessors (armDefs) ===== */

/*
================
Btl_GetArmDef

The armDefs record of ARM id
================
*/
armDef_t *Btl_GetArmDef( s32 id )
{
    return &armDefs[id];
}

/*
================
Game_IsArmUsable

Flag 0x1 (RUNF_BATTLE set) or 0x2 of ARM id's armDefs record (invented name, R7: the ARM counterpart
of btl_uppereffect's Game_IsFastDrawUsable and game_spell's Game_IsSpellUsable; btl_unit picks one
of the three by party slot)
================
*/
s32 Game_IsArmUsable( s32 id )
{
    u16 flags = Btl_GetArmDef( id )->usable;

    return ( runFlags & RUNF_BATTLE ) ? ( flags & USABLE_IN_BATTLE ) : ( flags & USABLE_ON_FIELD );
}

/*
================
Game_GetArmTarget

The 5-bit target field of ARM id's armDefs record (invented name, R7: the ARM counterpart of
Game_GetFastDrawTarget and Game_GetSpellTarget; btl_uppereffect tests its bit 3)
================
*/
s32 Game_GetArmTarget( s32 id )
{
    return Btl_GetArmDef( id )->targets;
}

/*
================
func_8009D8B4

The unk_8 of ARM id's armDefs record (as btl_uppereffect's Btl_GetFastDrawHitChance for the Fast
Draws; btl_monster's Btl_MonsterReact reads it for nothing)
================
*/
u8 func_8009D8B4( s32 id )
{
    return Btl_GetArmDef( id )->unk_8;
}
