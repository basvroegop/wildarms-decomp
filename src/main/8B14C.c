// 8B14C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

/*
================
Btl_CeciliaCast
================
*/
s32 Btl_CeciliaCast( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 group,
                   s32 target, s32 id )
{
    s32 ret = 0;
    s32 found;
    s32 bits;

    found = func_80098D48( id );
    if ( found >= 0 ) {
        bits = spellDefs[id].unk_6_2;
        if ( bits & 0x1 ) {
            target = -1;
        }
        if ( bits & 0x2 ) {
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
================
*/
s32 Btl_AutoDefendMember( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 ward, s32 which )
{
    s32 plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( ward );

    if ( target == NULL || ceciliaDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * ceciliaDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( func_80098E9C( ITEM_MEGA_BERRY ) >= 0 || func_80098E9C( ITEM_POTION_BERRY ) >= 0
         || func_80098E9C( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp >= spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    func_8007EF14( ctx, member );
    return 1;
}

/*
================
Btl_CeciliaAutoDefend
================
*/
s32 Btl_CeciliaAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 plan = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 2 );

    if ( target == NULL || ceciliaDefendPcts[plan] == 0 ) {
        return 0;
    }
    if ( target->maxHp * ceciliaDefendPcts[plan] / 100 < target->hp ) {
        return 0;
    }
    if ( func_80098E9C( ITEM_MEGA_BERRY ) >= 0 || func_80098E9C( ITEM_POTION_BERRY ) >= 0
         || func_80098E9C( ITEM_HEAL_BERRY ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp >= spellDefs[SPELL_HEAL].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, member, which );
    func_8007EF14( ctx, member );
    return 1;
}

/*
================
Btl_CeciliaAutoRecover
================
*/
s32 Btl_CeciliaAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s32 lowCount = 0;
    s32 ret = 0;
    s32 plan;
    s32 i;
    s32 id;
    s32 pct;
    s32 n;
    btlUnit_t *target;

    plan = unit->chr->autoBattle - 1;

    for ( i = 0; i < 3; i++ ) {
        id = ceciliaHealOrder[i];
        if ( !func_8003050C( id ) ) {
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
            n = func_80098F48( unit, gameState.unk_414[member].unk_0, 3 );
            if ( n != 0 ) {
                Btl_SetGuardianCmd( ctx, member, which, 0x25 );
                Btl_SetForce( ctx, member, n - 1 );
                ret = 2;
            }
        }
        if ( plan != 4 && ret == 0 && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_REVIVE ) ) {
            ret = 3;
        }
        if ( plan != 4 && ret == 0 && func_80098F78( ctx, member, which, GROUP_PARTY, id, ITEM_REVIVE_FRUIT ) ) {
            ret = 1;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = ceciliaHealOrder[i];
        if ( !func_8003050C( id ) ) {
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
            ret = func_80099430( ctx, unit, member, id, which, plan, ret );
            if ( ret == 0 && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_RESTORE ) ) {
                ret = 3;
            }
            if ( ret == 0 && func_80098F78( ctx, member, which, GROUP_PARTY, id, ITEM_MEDICINE ) ) {
                ret = 1;
            }
        } else {
            ret = func_8009953C( ctx, unit, member, id, which, plan, ret );
            if ( lowCount >= 2 && func_80098F48( unit, gameState.unk_414[member].unk_0, 1 ) ) {
                ret = func_800992A8( ctx, target, member, id, which, plan, ret );
                if ( plan != 4 && ret == 0 && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_HEAL ) ) {
                    ret = 3;
                }
            } else {
                if ( plan != 4 && ret == 0 && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, id, SPELL_HEAL ) ) {
                    ret = 3;
                }
                ret = func_800992A8( ctx, target, member, id, which, plan, ret );
            }
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret == 1 && lowCount >= 2 ) {
        n = func_80098F48( unit, gameState.unk_414[member].unk_0, 1 );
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

    count = func_80098BBC( mask );
    if ( count > 0 ) {
        for ( i = 0; i < count; i++ ) {
            id = D_8010E6C0[i];
            if ( Btl_PickWeakUnit( ctx, &group, &slot, spellDefs[id].mask ) ) {
                ok = Btl_GroupIgnores( ctx, group, spellDefs[id].mask );
            } else {
                ok = func_80072460( ctx, spellDefs[id].mask, 4 );
            }
            if ( !ok ) {
                return id;
            }
            id = -1;
        }
    }
    return id;
}

/*
================
Btl_CeciliaAllOut

Handler 1 of Btl_CeciliaAutoCmd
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

    key = gameState.unk_414[member].unk_0;
    idx = Btl_GetRuneIndex( unit );
    if ( idx >= 0 && !func_80072460( ctx, guardianDefs[idx].element, 4 ) ) {
        n = func_80098F48( unit, key, 3 );
        if ( n != 0 ) {
            uses = n;
            item = idx + 0x15;
        } else {
            n = func_80098F48( unit, key, 2 );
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
        bits = spellDefs[spell].unk_6_2;
        mask = spellDefs[spell].mask;
        if ( bits & 0x2 ) {
            if ( !func_80072460( ctx, mask, 4 ) ) {
                slot = -1;
                group = -1;
            } else {
                spell = -1;
            }
        } else if ( bits & 0x1 ) {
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
        Btl_SetSkillCmd( ctx, member, which, group, slot, spell, func_80098D48( spell ) );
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
// Lane 102: EU (cdk) reads the unk_6_2 bits with no `& 0x1F` and tests 2 and 1 on one shifted
// value: two direct field tests (now in place; US unchanged, EU exact there, the extra spell
// reference is cse'd, so its priority does not move). EU's remaining differences are all in the
// search loops (+0x100..+0x198; before, they ran to the end): cdk hoists &spellDefs out of the outer loop here, EU only to the inner loop's
// preheader (so EU's outer loop differs; a separate count local is worse in US and EU)
/*
================
Btl_CeciliaBalanced

Handler 2 of Btl_CeciliaAutoCmd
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

    key = gameState.unk_414[member].unk_0;
    idx = Btl_GetRuneIndex( unit );
    if ( idx >= 0 && !func_80072460( ctx, guardianDefs[idx].element, 4 ) ) {
        i = func_80098F48( unit, key, 3 );
        if ( i != 0 ) {
            uses = i;
            item = idx + 0x15;
        } else {
            i = func_80098F48( unit, key, 2 );
            if ( i != 0 ) {
                uses = i;
                item = idx;
            }
        }
    }

    if ( item < 0 ) {
        for ( j = 0; j < 3; j++ ) {
            idx = func_80098BBC( ceciliaBalancedKinds[j] );
            for ( i = 0; i < idx; i++ ) {
                spell = D_8010E6C0[i];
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
        if ( spellDefs[spell].unk_6_2 & 0x2 ) {
            if ( !func_80072460( ctx, mask, 3 ) ) {
                slot = -1;
                group = -1;
            } else {
                spell = -1;
            }
        } else if ( spellDefs[spell].unk_6_2 & 0x1 ) {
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
        Btl_SetSkillCmd( ctx, member, which, group, slot, spell, func_80098D48( spell ) );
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
INCLUDE_ASM("asm/main/nonmatchings/8B14C", Btl_CeciliaBalanced);
#endif

/*
================
Btl_CeciliaDefense

Handler 3 of Btl_CeciliaAutoCmd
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

Handler 4 of Btl_CeciliaAutoCmd: tries six options in random order
================
*/
s32 Btl_CeciliaSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    u8 tried[6];
    s16 group;
    s16 slot;
    s32 i;
    s32 j;
    s32 r;
    s32 found;
    s16 known;
    s16 total;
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
                known = func_80098D48( SPELL_HI_SHIELD );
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
                    if ( !found && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, -1, SPELL_HI_SHIELD ) ) {
                        return 1;
                    }
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0 && Btl_GetStateValue( target, UST_SHIELD ) <= 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 0, SPELL_SHIELD ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 2 );
                if ( target != NULL && target->hp != 0 && Btl_GetStateValue( target, UST_SHIELD ) <= 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 2, SPELL_SHIELD ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0 && Btl_GetStateValue( target, UST_SHIELD ) <= 0
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 1, SPELL_SHIELD ) ) {
                    return 1;
                }
                break;

            case 1:
                if ( !func_80072438( ctx, 2 ) ) {
                    break;
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_DARK_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 0, SPELL_DARK_BLOW ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_DARK_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 1, SPELL_DARK_BLOW ) ) {
                    return 1;
                }
                break;

            case 2:
                if ( !func_80072438( ctx, 4 ) ) {
                    break;
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_LIGHT_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 0, SPELL_LIGHT_BLOW ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_LIGHT_BLOW )
                     && Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, 1, SPELL_LIGHT_BLOW ) ) {
                    return 1;
                }
                break;

            case 3:
                if ( Btl_PickOpenUnit( ctx, &group, &slot, 8 ) && ctx->groups.group[group].count >= 2
                     && Btl_CeciliaCast( ctx, unit, member, which, group, slot, SPELL_SLEEP ) ) {
                    return 1;
                }
                break;

            case 4:
                if ( Btl_PickOpenUnit( ctx, &group, &slot, 4 ) && ctx->groups.group[group].count == 1
                     && Btl_CeciliaCast( ctx, unit, member, which, group, slot, SPELL_CONFUSION ) ) {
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
                    if ( Btl_CeciliaCast( ctx, unit, member, which, GROUP_PARTY, j, SPELL_HYPER ) ) {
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

Handler 5 of Btl_CeciliaAutoCmd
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
================
*/
void Btl_CeciliaAutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_CeciliaAutoDefend( ctx, unit, 2, 0, 1 );
}

/*
================
Btl_CeciliaAutoCmd
================
*/
void Btl_CeciliaAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == 2 ) {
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

/*
================
Btl_GetArmDef
================
*/
armDef_t *Btl_GetArmDef( s32 id )
{
    return &armDefs[id];
}

/*
================
Game_IsArmUsable
================
*/
s32 Game_IsArmUsable( s32 id )
{
    u16 flags = Btl_GetArmDef( id )->unk_4_0;

    return ( D_800D2C50 & 0x40000000 ) ? ( flags & 0x1 ) : ( flags & 0x2 );
}

/*
================
Game_GetArmTarget
================
*/
s32 Game_GetArmTarget( s32 id )
{
    return Btl_GetArmDef( id )->unk_4_2;
}

/*
================
func_8009D8B4
================
*/
u8 func_8009D8B4( s32 id )
{
    return Btl_GetArmDef( id )->unk_8;
}
