// btl_auto.c -- the party's Auto Battle: its lists of ARMs, Fast Draws and spells, its Forces,
// items and runes, and the turn (Rudy's plans in btl_auto_rudy.c, Jack's in btl_auto_jack.c,
// Cecilia's in btl_auto_cecilia.c) (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x87B98 of WILDARMS.EXE; split in lane 138, which cut btl_forcewin.c,
// btl_tmd.c and btl_ai.c from the start of this file (formerly 858BC.c) and btl_auto_rudy.c and the
// first half of btl_auto_jack.c from its end. The cuts are group boundaries, see reports/units.md,
// section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

/* ===== Auto Battle: the lists ===== */

// Rudy's ARMs in the order he tries them (armNames): Arch Smash, Bazooka, Prism Ray, Rocket
// Launcher, Wild Bunch, Phaser, Twin Orbs, Hand Cannon
u8 autoArmOrder[] = { 7, 4, 1, 2, 6, 5, 3, 0, 0xFF };

/*
================
Btl_ListAutoArms

Lists in menuListIds (bullets in menuListCounts) Rudy's ARMs (gameState.arms) that have bullets and
whose target bits (armDef_t.targets, TARGET_*) match mask, in the order of autoArmOrder, ARMs of a
kind by their attack (Game_GetArmAttack, menu_shop), highest first; returns how many
================
*/
s32 Btl_ListAutoArms( s32 mask )
{
    s32 n;
    s32 k;
    s32 i;
    s32 j;
    s32 value;
    u8  id;

    n = 0;
    for ( k = 0; autoArmOrder[k] != 0xFF; k++ ) {
        for ( i = 0; i < 8; i++ ) {
            id = gameState.arms[i].id;
            if ( id == 0xFF || id != autoArmOrder[k] ) {
                continue;
            }
            menuListIds[n] = id;
            menuListCounts[n] = gameState.arms[i].bullets;
            if ( menuListCounts[n] == 0 || !( armDefs[menuListIds[n]].targets & mask ) ) {
                continue;
            }
            // RULE-EXCEPTION: R25, undeclared: retail uses the s16 result unextended (menu_shop.h)
            value = Game_GetArmAttack( i );
            for ( j = n; j > 0; j-- ) {
                if ( Game_GetArmAttack( Btl_FindAutoArm( menuListIds[j - 1] ) ) >= value ) {
                    break;
                }
                menuListIds[j] = menuListIds[j - 1];
                menuListCounts[j] = menuListCounts[j - 1];
            }
            menuListIds[j] = gameState.arms[i].id;
            menuListCounts[j] = gameState.arms[i].bullets;
            n++;
        }
    }
    return n;
}

/*
================
Btl_FindAutoArm

The last slot of Rudy's ARMs (gameState.arms) that holds ARM id with bullets left; -1 for none
================
*/
s32 Btl_FindAutoArm( s32 id )
{
    s32 i;
    s32 slot;

    slot = -1;
    for ( i = 0; i < 8; i++ ) {
        if ( gameState.arms[i].id == id && gameState.arms[i].bullets != 0 ) {
            slot = i;
        }
    }
    return slot;
}

// Jack's Fast Draws in the order he tries them: two columns of kinds (fastDrawNames; one picked at
// random), and the target bits the row serves (4 one unit, 1 a group, 2 every group, 0x10 a heal)
u8 autoFastDrawOrder[][3] = {
    { 13, 13, 0x02 },
    { 6, 6, 0x02 },
    { 14, 14, 0x02 },
    { 9, 9, 0x01 },
    { 1, 1, 0x01 },
    { 6, 6, 0x01 },
    { 11, 11, 0x01 },
    { 15, 10, 0x04 },
    { 10, 15, 0x04 },
    { 12, 12, 0x04 },
    { 2, 2, 0x04 },
    { 6, 6, 0x04 },
    { 7, 7, 0x04 },
    { 0, 0, 0x04 },
    { 3, 3, 0x04 },
    { 8, 8, 0x04 },
    { 5, 5, 0x04 },
    { 4, 4, 0x10 },
    { 0xFF, 0xFF, 0x00 }
};

INCLUDE_ASM("asm/main/nonmatchings/btl_auto", Btl_ListAutoFastDraws);
#ifdef NON_MATCHING
/*
================
Btl_ListAutoFastDraws

Lists in menuListIds (costs in menuListCounts) Jack's Fast Draws (gameState.fastDraws) that he can
pay for, in the order of a random column of autoFastDrawOrder, the rows whose target bits match
mask; returns how many. None with his flag 0x20

NON_MATCHING: one difference: retail masks id with 0xFF again (andi) before the 0xFF and 0xF
tests, so id is an unpromoted QImode value there; a u8 local, an s32 local with (u8) casts and
an assignment in the condition all lose the andi. Exact only when id comes from an inline
function returning u8 (a probe); no evidence of such a helper, so open
Decision W lane (2026-12-12): EU does not confirm the helper. Under cdk the u8 helper, this draft
and plain field reads (no id local) are all 9 words off EU (r0.83): EU loads fastDraws[i].id a
second time after the 0xFF test (lbu v0, then lbu a0), which none of the three gives. Stays parked
Lane 107: this draft (the test reads the field, id = the field again in the condition, s32 id, no
helper) is EU exact under cdk; US (2.7.2) lacks only retail's redundant andi 0xFF before the 0xFF
test (one word). US's andi needs the value in a QImode pseudo first: a u8 inline helper gives it in
any placement (US exact), but every u8-helper form is 6 or 9 words off EU, and every EU-exact form
(helper returning u16/s16/s32, or a 16/32-bit id) loses the andi in US. Tried: u8/s8/u16/s16/s32/u32
id, the test, the id or both through the helper, id before the test, continue: no form exact in
both. Perhaps US's source differed here (EU is the later build); W does not apply
================
*/
s32 Btl_ListAutoFastDraws( s32 mask )
{
    s32 n;
    s32 col;
    s32 row;
    s32 i;
    s32 id;

    if ( gameState.chars[CHAR_JACK].states & 0x20 ) {
        return 0;
    }
    col = rand() & 1;
    n = 0;
    for ( row = 0; autoFastDrawOrder[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id != 0xFF
                 && ( ( id = gameState.fastDraws[i].id ) & 0xF ) == autoFastDrawOrder[row][col] ) {
                menuListIds[n] = id;
                menuListCounts[n] = gameState.fastDraws[i].cost;
                if ( menuListCounts[n] <= gameState.chars[CHAR_JACK].mp
                     && ( autoFastDrawOrder[row][2] & mask ) ) {
                    n++;
                }
            }
        }
    }
    return n;
}
#endif

/*
================
Btl_FindAutoFastDraw

The last slot of Jack's Fast Draws (gameState.fastDraws) that holds kind id (low four bits) at
a cost within his mp; -1 for none
================
*/
s32 Btl_FindAutoFastDraw( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    for ( i = 0; i < 16; i++ ) {
        if ( gameState.fastDraws[i].id != 0xFF
             && ( gameState.fastDraws[i].id & 0xF ) == id % 16
             && gameState.fastDraws[i].cost <= gameState.chars[CHAR_JACK].mp ) {
            slot = i;
        }
    }
    return slot;
}

// Cecilia's spells in the order she tries them (spellNames), four columns (one picked at random)
u8 autoSpellOrder[][4] = {
    { 0x3D, 0x39, 0x3D, 0x39 },
    { 0x39, 0x3D, 0x39, 0x3D },
    { 0x3F, 0x3A, 0x35, 0x30 },
    { 0x3A, 0x35, 0x30, 0x3F },
    { 0x35, 0x30, 0x3F, 0x3A },
    { 0x30, 0x3F, 0x3A, 0x35 },
    { 0x1D, 0x19, 0x1D, 0x19 },
    { 0x19, 0x1D, 0x19, 0x1D },
    { 0x38, 0x38, 0x38, 0x38 },
    { 0x3B, 0x31, 0x3B, 0x31 },
    { 0x31, 0x3B, 0x31, 0x3B },
    { 0x1F, 0x1A, 0x15, 0x10 },
    { 0x1A, 0x15, 0x10, 0x1F },
    { 0x15, 0x10, 0x1F, 0x1A },
    { 0x10, 0x1F, 0x1A, 0x15 },
    { 0x1C, 0x1C, 0x1C, 0x1C },
    { 0x3E, 0x3E, 0x3E, 0x3E },
    { 0xFF, 0xFF, 0xFF, 0xFF }
};

// more spell ids in the shape of an autoSpellOrder column; nothing reads it
u8 D_800CA5E8[] = {
    0x3C, 0x37, 0x36, 0x34, 0x33, 0x32, 0x1E, 0x1B, 0x18, 0x17, 0x16, 0x14, 0x13, 0x12, 0x11, 0xFF
};

/*
================
Btl_ListAutoSpells

Lists in menuListIds (costs in menuListCounts) Cecilia's spells (gameState.spells) that she can pay
for and whose target bits (spellDef_t.targets) match mask, in the order of a random column of
autoSpellOrder; returns how many. None under "Reserve" or with her flag 0x20
================
*/
s32 Btl_ListAutoSpells( s32 mask )
{
    s32 n;
    s32 col;
    s32 row;
    s32 i;
    u8  id;

    if ( gameState.chars[CHAR_CECILIA].autoBattle - 1 == 4
         || ( gameState.chars[CHAR_CECILIA].states & 0x20 ) ) {
        return 0;
    }
    col = rand() & 3;
    n = 0;
    for ( row = 0; autoSpellOrder[row][col] != 0xFF; row++ ) {
        for ( i = 0; i < 64; i++ ) {
            id = gameState.spells[i];
            if ( id != 0xFF && id == autoSpellOrder[row][col] ) {
                menuListIds[n] = id;
                menuListCounts[n] = spellDefs[gameState.spells[i]].cost;
                if ( menuListCounts[n] <= gameState.chars[CHAR_CECILIA].mp
                     && ( spellDefs[menuListIds[n]].targets & mask ) ) {
                    n++;
                }
            }
        }
    }
    return n;
}

/*
================
Btl_FindAutoSpell

The last slot of Cecilia's spells (gameState.spells) that holds spell id at a cost
(spellDefs[id].cost) within her mp; -1 for none, and under "Reserve" or with her flag 0x20
================
*/
s32 Btl_FindAutoSpell( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    if ( gameState.chars[CHAR_CECILIA].autoBattle - 1 == 4
         || ( gameState.chars[CHAR_CECILIA].states & 0x20 ) ) {
        return -1;
    }
    for ( i = 0; i < 64; i++ ) {
        if ( gameState.spells[i] == id
             && spellDefs[gameState.spells[i]].cost <= gameState.chars[CHAR_CECILIA].mp ) {
            slot = i;
        }
    }
    return slot;
}

/*
================
Btl_GetRuneIndex

The unit's Guardian rune (equip[EQUIP_RUNE]) as a rune index, less ITEM_FIRST_RUNE; -1 for none
and for the Castle, Life and Love runes, and for the Death rune while Btl_CountInstantUnits holds
================
*/
s32 Btl_GetRuneIndex( btlUnit_t *unit )
{
    s32 ret;

    ret = -1;
    switch ( unit->chr->equip[EQUIP_RUNE] ) {
    case -1:
    case ITEM_CASTLE_RUNE:
    case ITEM_LIFE_RUNE:
    case ITEM_LOVE_RUNE:
        break;
    case ITEM_DEATH_RUNE:
        if ( Btl_CountInstantUnits( btlCtx ) ) {
            break;
        }
        // fall through
    default:
        ret = unit->chr->equip[EQUIP_RUNE] - ITEM_FIRST_RUNE;
        break;
    }
    return ret;
}

/*
================
Btl_FindAutoItem

Copies the item lists gameState.items and itemCounts to menuListIds and menuListCounts, and returns
the last slot that holds item id with a count, or -1 (also when Btl_GetItemCountLeft has none
left for it)
================
*/
s32 Btl_FindAutoItem( s32 id )
{
    s32 slot;
    s32 i;

    slot = -1;
    for ( i = 0; i < 0x100; i++ ) {
        menuListIds[i] = gameState.items[i];
        menuListCounts[i] = gameState.itemCounts[i];
        if ( menuListIds[i] == id && menuListCounts[i] != 0 ) {
            slot = i;
        }
    }
    if ( slot >= 0 && Btl_GetItemCountLeft( slot ) <= 0 ) {
        slot = -1;
    }
    return slot;
}

/* ===== Auto Battle: Forces, items and runes ===== */

/*
================
Btl_GetAutoForce

Force level when the unit's forceLevel reaches it and the member knows it (bit level - 1 of
known, its forceRecord_t), else 0
================
*/
s32 Btl_GetAutoForce( btlUnit_t *unit, s32 known, s32 level )
{
    s32 ret;

    ret = 0;
    if ( unit->forceLevel >= level ) {
        ret = ( known >> ( level - 1 ) ) & 1 ? level : 0;
    }
    return ret;
}

/*
================
Btl_AutoUseItem

Has member's command which use item on the unit at group, id when the party has one
(Btl_FindAutoItem); 1 when it does
================
*/
s32 Btl_AutoUseItem( btlCtx_t *ctx, s32 member, s32 which, s32 group, s32 id, s32 item )
{
    s32 ok;
    s32 slot;

    ok = 0;
    slot = Btl_FindAutoItem( item );
    if ( slot >= 0 ) {
        Btl_SetItemCmd( ctx, member, which, group, id, item, slot, 0 );
        ok = 1;
    }
    return ok;
}

/*
================
Btl_AutoHealBerry

Unless ret is set: a Potion Berry on target when it misses 1000 hp or more, else a Heal Berry
================
*/
s32 Btl_AutoHealBerry( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 1000
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_POTION_BERRY ) ) {
            ret = 1;
        }
        if ( ret == 0 && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_HEAL_BERRY ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealBerryDefense

Unless ret is set: a Mega Berry on target when it misses 3000 hp or more, a Heal Berry when it
misses less than 500, else a Potion Berry ("Defense")
================
*/
s32 Btl_AutoHealBerryDefense( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( ret == 0 ) {
        if ( target->maxHp - target->hp >= 3000
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_MEGA_BERRY ) ) {
            ret = 1;
        }
        if ( ret == 0 && target->maxHp - target->hp < 500
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_HEAL_BERRY ) ) {
            ret = 1;
        }
        if ( ret == 0
             && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_POTION_BERRY ) ) {
            ret = 1;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealBerryReserve

Btl_AutoHealBerry when Cecilia (member 2) heals; else, unless ret is set, a Heal Berry when the
target misses less than 500 hp ("Reserve")
================
*/
s32 Btl_AutoHealBerryReserve( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( member == 2 ) {
        ret = Btl_AutoHealBerry( ctx, target, 2, id, which, plan, ret );
    } else if ( ret == 0 && target->maxHp - target->hp < 500
                && Btl_AutoUseItem( ctx, member, which, GROUP_PARTY, id, ITEM_HEAL_BERRY ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
Btl_AutoHealBerryByPlan

The berry of the plan: Btl_AutoHealBerryDefense under "Defense", Btl_AutoHealBerryReserve under
"Reserve", else Btl_AutoHealBerry
================
*/
s32 Btl_AutoHealBerryByPlan( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    if ( plan == 2 ) {
        ret = Btl_AutoHealBerryDefense( ctx, target, member, id, which, plan, ret );
    } else if ( plan == 4 ) {
        ret = Btl_AutoHealBerryReserve( ctx, target, member, id, which, plan, ret );
    } else {
        ret = Btl_AutoHealBerry( ctx, target, member, id, which, plan, ret );
    }
    return ret;
}

/*
================
Btl_AutoLoveRune

Unless ret is set, for a unit that wears the Love Rune: its Guardian through Cecilia's High
Guardian (Force 3) when she knows and reaches it, else through Summon Guardian (FORCE_SUMMON);
then 2
================
*/
s32 Btl_AutoLoveRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LOVE_RUNE ) {
        if ( member == 2 && ( n = Btl_GetAutoForce( unit, gameState.forces[2].known, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, which, RUNE_COUNT + ITEM_LOVE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = Btl_GetAutoForce( unit, gameState.forces[member].known,
                                            FORCE_SUMMON ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, member, which, ITEM_LOVE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, member, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
Btl_AutoLifeRune

Unless ret is set, for a unit that wears the Life Rune: its Guardian through Cecilia's High
Guardian (Force 3) when she knows and reaches it, else through Summon Guardian (FORCE_SUMMON);
then 2
================
*/
s32 Btl_AutoLifeRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    s32 n;

    if ( ret == 0 && unit->chr->equip[EQUIP_RUNE] == ITEM_LIFE_RUNE ) {
        if ( member == 2 && ( n = Btl_GetAutoForce( unit, gameState.forces[2].known, 3 ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, 2, which, RUNE_COUNT + ITEM_LIFE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, 2, n - 1 );
            ret = 2;
        } else if ( ( n = Btl_GetAutoForce( unit, gameState.forces[member].known,
                                            FORCE_SUMMON ) ) != 0 ) {
            Btl_SetGuardianCmd( ctx, member, which, ITEM_LIFE_RUNE - ITEM_FIRST_RUNE );
            Btl_SetForce( ctx, member, n - 1 );
            ret = 2;
        }
    }
    return ret;
}

/*
================
Btl_AutoHealRunes

The healing runes' Guardians: Btl_AutoLoveRune, then Btl_AutoLifeRune
================
*/
s32 Btl_AutoHealRunes( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which,
                   s32 plan, s32 ret )
{
    ret = Btl_AutoLoveRune( ctx, unit, member, id, which, plan, ret );
    return Btl_AutoLifeRune( ctx, unit, member, id, which, plan, ret );
}

/* ===== Auto Battle: the turn ===== */

/*
================
func_800995D0

Empty; btl_main calls it
================
*/
void func_800995D0(void) {
}

/*
================
func_800995D8

Empty; btl_main and btl_state call it with arguments, so its prototype is open
================
*/
void func_800995D8(void) {
}

/*
================
Btl_AutoTurn

A party member's early pick at the start of its turn on Auto Battle (Btl_ClearCmds first): none
while nullified, asleep, confused or raging; else by party slot Btl_RudyAutoTurn, Btl_JackAutoTurn
(btl_auto_jack) or Btl_CeciliaAutoTurn (btl_auto_cecilia). R36: an implicit-int definition that
falls off its end, as retail does: it keeps $v0 live at the exits (the early-out branch leaves its
delay slot empty), so it is written s32 with no return value
================
*/
s32 Btl_AutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearCmds( 0, 4, unit->slot );
    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) || Btl_TestBit( unit->stateBits, UST_SLEEP )
         || Btl_TestBit( unit->stateBits, UST_CONFUSION )
         || Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        return;
    }
    switch ( unit->slot ) {
    case 0:
        Btl_RudyAutoTurn( ctx, unit );
        break;
    case 1:
        Btl_JackAutoTurn( ctx, unit );
        break;
    case 2:
        Btl_CeciliaAutoTurn( ctx, unit );
        break;
    }
}

/*
================
Btl_PickAutoCmd

A party member's command on Auto Battle (Btl_AutoCmd, btl_turn): none while nullified or asleep;
confused, or raging without a command yet, an attack on the unit Btl_PickUnitByHp picks; else by
party slot Btl_RudyAutoCmd, Btl_JackAutoCmd (btl_auto_jack) or Btl_CeciliaAutoCmd
(btl_auto_cecilia). R36: an implicit-int definition that falls off its end, as retail does:
Btl_AutoCmd returns what is left in $v0
================
*/
s32 Btl_PickAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s16 group;
    s16 slot;

    if ( Btl_TestBit( unit->stateBits, UST_NULLIFY )
         || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
        return;
    }
    if ( Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
        Btl_SetAttackCmd( ctx, unit->slot, 0, group, slot );
        return;
    }
    if ( Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        if ( unit->cmd->kind == 0 ) {
            Btl_PickUnitByHp( ctx, &group, &slot, 0 );
            Btl_SetAttackCmd( ctx, unit->slot, 0, group, slot );
        }
        return;
    }
    switch ( unit->slot ) {
    case 0:
        Btl_RudyAutoCmd( ctx, unit );
        break;
    case 1:
        Btl_JackAutoCmd( ctx, unit );
        break;
    case 2:
        Btl_CeciliaAutoCmd( ctx, unit );
        break;
    }
}
