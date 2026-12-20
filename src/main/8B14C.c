// 8B14C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

/*
================
func_8009BD6C
================
*/
s32 func_8009BD6C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 id )
{
    s32 ret = 0;
    s32 found;
    s32 bits;

    found = func_80098D48( id );
    if ( found >= 0 ) {
        bits = spellDefs[id].unk_6_2;
        if ( bits & 0x1 ) {
            arg5 = -1;
        }
        if ( bits & 0x2 ) {
            arg5 = -1;
            arg4 = -1;
        }
        Btl_SetSkillCmd( ctx, arg2, arg3, arg4, arg5, id, found );
        ret = 1;
    }
    return ret;
}

/*
================
func_8009BE4C
================
*/
s32 func_8009BE4C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 kind = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( arg3 );

    if ( target == NULL || D_800CA658[kind] == 0 ) {
        return 0;
    }
    if ( target->maxHp * D_800CA658[kind] / 100 < target->hp ) {
        return 0;
    }
    if ( func_80098E9C( 2 ) >= 0 || func_80098E9C( 1 ) >= 0 || func_80098E9C( 0 ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp >= spellDefs[5].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, arg2, arg4 );
    func_8007EF14( ctx, arg2 );
    return 1;
}

/*
================
func_8009BF70
================
*/
s32 func_8009BF70( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 kind = unit->chr->autoBattle - 1;
    btlUnit_t *target = Btl_GetCharUnit( 2 );

    if ( target == NULL || D_800CA658[kind] == 0 ) {
        return 0;
    }
    if ( target->maxHp * D_800CA658[kind] / 100 < target->hp ) {
        return 0;
    }
    if ( func_80098E9C( 2 ) >= 0 || func_80098E9C( 1 ) >= 0 || func_80098E9C( 0 ) >= 0 ) {
        return 0;
    }
    if ( Btl_GetCharUnit( 2 )->mp >= spellDefs[5].cost ) {
        return 0;
    }
    Btl_SetDefendCmd( ctx, arg2, arg3 );
    func_8007EF14( ctx, arg2 );
    return 1;
}

/*
================
func_8009C0A0
================
*/
s32 func_8009C0A0( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 lowCount = 0;
    s32 ret = 0;
    s32 kind;
    s32 i;
    s32 id;
    s32 pct;
    s32 n;
    btlUnit_t *target;

    kind = unit->chr->autoBattle - 1;

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28D0[i];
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
            n = func_80098F48( unit, gameState.unk_414[arg2].unk_0, 3 );
            if ( n != 0 ) {
                Btl_SetGuardianCmd( ctx, arg2, arg3, 0x25 );
                Btl_SetForce( ctx, arg2, n - 1 );
                ret = 2;
            }
        }
        if ( kind != 4 && ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 4 ) ) {
            ret = 3;
        }
        if ( kind != 4 && ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 4 ) ) {
            ret = 1;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28D0[i];
        if ( !func_8003050C( id ) ) {
            continue;
        }
        target = Btl_GetCharUnit( id );
        if ( target == NULL ) {
            continue;
        }
        pct = D_800CA664[kind][id];
        if ( pct == 0 || target->hp == 0 || target->maxHp * pct / 100 < target->hp ) {
            continue;
        }
        if ( Btl_TestBit( target->stateBits, UST_DISEASE ) ) {
            ret = func_80099430( ctx, unit, arg2, id, arg3, kind, ret );
            if ( ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 0x27 ) ) {
                ret = 3;
            }
            if ( ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 7 ) ) {
                ret = 1;
            }
        } else {
            ret = func_8009953C( ctx, unit, arg2, id, arg3, kind, ret );
            if ( lowCount >= 2 && func_80098F48( unit, gameState.unk_414[arg2].unk_0, 1 ) ) {
                ret = func_800992A8( ctx, target, arg2, id, arg3, kind, ret );
                if ( kind != 4 && ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 5 ) ) {
                    ret = 3;
                }
            } else {
                if ( kind != 4 && ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 5 ) ) {
                    ret = 3;
                }
                ret = func_800992A8( ctx, target, arg2, id, arg3, kind, ret );
            }
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret == 1 && lowCount >= 2 ) {
        n = func_80098F48( unit, gameState.unk_414[arg2].unk_0, 1 );
        if ( n != 0 ) {
            Btl_SetForce( ctx, arg2, n - 1 );
            unit->cmds[0].targetSlot = -1;
        }
    }
    return ret;
}

/*
================
func_8009C564
================
*/
s32 func_8009C564( btlCtx_t *ctx, s32 arg1 )
{
    s16 group;
    s16 slot;
    s32 i;
    s32 count;
    s32 ok;
    s32 id = -1;

    count = func_80098BBC( arg1 );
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
func_8009C654

Handler 1 of func_8009D6CC
================
*/
s32 func_8009C654( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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

    key = gameState.unk_414[arg2].unk_0;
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
            spell = func_8009C564( ctx, 4 );
            if ( spell < 0 ) {
                spell = func_8009C564( ctx, 1 );
                if ( spell < 0 ) {
                    spell = func_8009C564( ctx, 2 );
                }
            }
        } else {
            if ( ctx->groups.count >= 2 ) {
                spell = func_8009C564( ctx, 2 );
            }
            if ( spell < 0 ) {
                spell = func_8009C564( ctx, 1 );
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
        Btl_SetSkillCmd( ctx, arg2, arg3, group, slot, spell, func_80098D48( spell ) );
        ret = 3;
    } else if ( item >= 0 ) {
        Btl_SetGuardianCmd( ctx, arg2, arg3, item );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    if ( uses > 0 ) {
        Btl_SetForce( ctx, arg2, uses - 1 );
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
func_8009CA04

Handler 2 of func_8009D6CC
================
*/
s32 func_8009CA04( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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

    key = gameState.unk_414[arg2].unk_0;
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
            idx = func_80098BBC( D_800CA684[j] );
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
        Btl_SetSkillCmd( ctx, arg2, arg3, group, slot, spell, func_80098D48( spell ) );
        ret = 3;
    } else if ( item >= 0 ) {
        Btl_SetGuardianCmd( ctx, arg2, arg3, item );
        ret = 4;
    } else {
        if ( Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            ret = 1;
        } else {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            ret = 2;
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    if ( uses > 0 ) {
        Btl_SetForce( ctx, arg2, uses - 1 );
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/8B14C", func_8009CA04);
#endif

/*
================
func_8009CDD0

Handler 3 of func_8009D6CC
================
*/
s32 func_8009CDD0( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickUnitByLevel( ctx, &group, &slot, unit->chr->level + 5 ) ) {
        func_8009CA04( ctx, unit, arg2, arg3, 1 );
        return 1;
    }
    func_8009C654( ctx, unit, arg2, arg3, 1 );
    return 1;
}

/*
================
func_8009CE78

Handler 4 of func_8009D6CC: tries six options in random order
================
*/
s32 func_8009CE78( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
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
                known = func_80098D48( 0x20 );
                if ( known >= 0 ) {
                    found = 0;
                    target = Btl_GetCharUnit( 0 );
                    if ( target != NULL ) {
                        found = Btl_GetStateValue( target, 0xC ) > 0;
                    }
                    target = Btl_GetCharUnit( 1 );
                    if ( target != NULL && Btl_GetStateValue( target, 0xC ) > 0 ) {
                        found |= 1;
                    }
                    target = Btl_GetCharUnit( 2 );
                    if ( target != NULL && Btl_GetStateValue( target, 0xC ) > 0 ) {
                        found |= 1;
                    }
                    if ( !found && func_8009BD6C( ctx, unit, arg2, arg3, 4, -1, 0x20 ) ) {
                        return 1;
                    }
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0 && Btl_GetStateValue( target, 0xC ) <= 0
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 0, 0 ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 2 );
                if ( target != NULL && target->hp != 0 && Btl_GetStateValue( target, 0xC ) <= 0
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 2, 0 ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0 && Btl_GetStateValue( target, 0xC ) <= 0
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 1, 0 ) ) {
                    return 1;
                }
                break;

            case 1:
                if ( !func_80072438( ctx, 2 ) ) {
                    break;
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_DARK_BLOW )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 0, 9 ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_DARK_BLOW )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 1, 9 ) ) {
                    return 1;
                }
                break;

            case 2:
                if ( !func_80072438( ctx, 4 ) ) {
                    break;
                }
                target = Btl_GetCharUnit( 0 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_LIGHT_BLOW )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 0, 0xA ) ) {
                    return 1;
                }
                target = Btl_GetCharUnit( 1 );
                if ( target != NULL && target->hp != 0 && !Btl_TestBit( target->stateBits, UST_LIGHT_BLOW )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 1, 0xA ) ) {
                    return 1;
                }
                break;

            case 3:
                if ( Btl_PickOpenUnit( ctx, &group, &slot, 8 ) && ctx->groups.group[group].count >= 2
                     && func_8009BD6C( ctx, unit, arg2, arg3, group, slot, 0x13 ) ) {
                    return 1;
                }
                break;

            case 4:
                if ( Btl_PickOpenUnit( ctx, &group, &slot, 4 ) && ctx->groups.group[group].count == 1
                     && func_8009BD6C( ctx, unit, arg2, arg3, group, slot, 0x1B ) ) {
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
                    if ( func_8009BD6C( ctx, unit, arg2, arg3, 4, j, 0x22 ) ) {
                        return 1;
                    }
                }
                break;
            }
        }
    }

    if ( Btl_PickUnitByHp( ctx, &group, &slot, 0 )->def->level >= unit->chr->level + 5 ) {
        func_8009CA04( ctx, unit, arg2, arg3, 1 );
    } else {
        if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
        }
        Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    }
    return 1;
}

/*
================
func_8009D60C

Handler 5 of func_8009D6CC
================
*/
s32 func_8009D60C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009D6A0
================
*/
void func_8009D6A0( btlCtx_t *ctx, btlUnit_t *unit )
{
    func_8009BF70( ctx, unit, 2, 0, 1 );
}

/*
================
func_8009D6CC
================
*/
void func_8009D6CC( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 kind;
    s32 var2;
    s32 var3;

    if ( unit->cmd->kind == 2 ) {
        return;
    }
    var2 = 2;
    var3 = 0;
    kind = unit->chr->autoBattle - 1;
    if ( func_8009C0A0( ctx, unit, var2, var3, 1 ) ) {
        return;
    }
    switch ( kind ) {
    case 0:
        func_8009C654( ctx, unit, var2, var3, 1 );
        break;
    case 1:
        func_8009CA04( ctx, unit, var2, var3, 1 );
        break;
    case 2:
        func_8009CDD0( ctx, unit, var2, var3, 1 );
        break;
    case 3:
        func_8009CE78( ctx, unit, var2, var3, 1 );
        break;
    case 4:
        func_8009D60C( ctx, unit, var2, var3, 1 );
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
func_8009D840
================
*/
s32 func_8009D840( s32 id )
{
    u16 flags = Btl_GetArmDef( id )->unk_4_0;

    return ( D_800D2C50 & 0x40000000 ) ? ( flags & 0x1 ) : ( flags & 0x2 );
}

/*
================
func_8009D888
================
*/
s32 func_8009D888( s32 id )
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
