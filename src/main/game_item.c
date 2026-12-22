// game_item.c -- the item list, equipment and the stats it adds, levels and experience, the party's
// steps on the field, and the handlers of the item table
// Starts at file offset 0x35438 of WILDARMS.EXE; split from fld_script.c (formerly 33EE8.c) in lane
// 136. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#define GROUND_AHEAD_AS_ARRAY     /* decision R: see fld_ground.h */
#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>

// BUG: fld_ground's ground value, declared here as a larger object of unknown size (decision R):
// this unit keeps its address in a register over the probes (Game_UseOcarina), which GCC 2.7 does
// only for an object that is not small data; fld_ground reaches the same u16 through $gp. US and EU
// exact with this view
extern u16              groundAhead[];   // RULE-EXCEPTION: R2, decision R

// .sdata: this unit reaches it through $gp
s16 stateWalkX = 0;
s16 stateWalkZ = 0;
s16 stateWalkSteps = 0;

// .sbss commons: defined here, so this unit reaches them through $gp
s16 partySize;
s16 levelCap;

/* ===== Items, equipment, levels and walking ===== */

/* The item list, equipment and the stats it adds, levels and experience, and what each step of
   walking does to the party */

/*
================
Game_FindItemSlot

The slot of entry id in gameState.items, or the first free one (-1 for none)
================
*/
s32 Game_FindItemSlot( s32 id )
{
    s32 slot;
    s32 i;
    s32 free;

    for ( i = 0, free = -1; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] == 0 ) {
            if ( free < 0 ) {
                free = i;
            }
        } else if ( id == gameState.items[i] ) {
            slot = i;
            break;
        }
    }
    if ( i == 0x100 ) {
        slot = free;
    }
    return slot;
}

/*
================
Game_CountItem

How many of entry id the list gameState.items holds (its itemCounts), 0 when none
================
*/
s32 Game_CountItem( s32 id )
{
    s32 n;
    s32 i;

    n = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 && id == gameState.items[i] ) {
            n = gameState.itemCounts[i];
            break;
        }
    }
    return n;
}

/*
================
Game_CountEquipped

How many equipment slots of the three characters hold entry id
================
*/
s32 Game_CountEquipped( s32 id )
{
    s32 n;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 5; j++ ) {
            if ( id == gameState.chars[i].equip[j] ) {
                n++;
            }
        }
    }
    return n;
}

/*
================
Game_CanEquip

Whether the entry in list slot i of gameState.items is for character ch (chars)
and slot slot (EQUIP_BIT of its slots)
================
*/
s32 Game_CanEquip( s32 ch, s32 slot, s32 i )
{
    s32 id;
    s32 result;

    id = gameState.items[i];
    result = 0;
    if ( ( itemDefs[id].chars >> ch ) & 1 ) {
        result = ( itemDefs[id].slots & EQUIP_BIT( slot ) ) != 0;
    }
    return result;
}

/*
================
Game_GetEquipStat

Stat i that entry id adds to rec: its stats[i], or with slots bit 0 set that percentage of
rec's own stat (at least 1; 0 when the percentage is 0)
================
*/
s32 Game_GetEquipStat( charEquip_t *rec, s32 i, s32 id )
{
    itemDef_t *e;
    s32 n;
    s32 result;

    e = &itemDefs[id];
    if ( e->slots & EQUIP_BIT( EQUIP_RUNE ) ) {
        if ( e->stats[i] != 0 ) {
            n = rec->stats[i] * e->stats[i] / 100;
            result = 1;
            if ( n != 0 ) {
                result = n;
            }
        } else {
            result = 0;
        }
    } else {
        result = e->stats[i];
    }
    return result;
}

/*
================
Game_CalcStats

Sums ch's nine stats with what its equipment adds into statTotals: row 0 as equipped, row 1
with the list entry of item window slot list in equipment slot slot (none when its count is
0); the derived stats 4..7 add half or a tenth of 0..3, 7 is kept within 0..99, 8 within 0..4,
the others below 1000. The twin of menu_shop's Menu_CalcBuyStats
================
*/
void Game_CalcStats( gameChar_t *ch, s32 slot, s32 list )
{
    s32 i;
    s32 j;
    s32 k;

    // ch is read as the charEquip_t Game_GetEquipStat takes: the same offsets, and whether
    // they are one type is the open R1 question of game_state.h
    for ( i = 0; i < 9; i++ ) {
        statTotals[0][i] = statTotals[1][i] = 0;
    }
    for ( j = 0; j < 5; j++ ) {
        for ( i = 0; i < 9; i++ ) {
            if ( ch->equip[j] >= 0 ) {
                statTotals[0][i] += Game_GetEquipStat( (charEquip_t *)ch, i, ch->equip[j] );
            }
            if ( slot == j ) {
                if ( menuListCounts[list] ) {
                    statTotals[1][i] += Game_GetEquipStat( (charEquip_t *)ch, i,
                                                       gameState.items[menuListIds[list]] );
                }
            } else if ( ch->equip[j] >= 0 ) {
                statTotals[1][i] += Game_GetEquipStat( (charEquip_t *)ch, i, ch->equip[j] );
            }
        }
    }
    for ( i = 0; i < STAT_COUNT; i++ ) {
        for ( k = 0; k < 2; k++ ) {
            switch ( i ) {
            case STAT_ATTACK:
                statTotals[k][i] += statTotals[k][STAT_STRENGTH];
                break;
            case STAT_DEFENCE:
                statTotals[k][i] += statTotals[k][STAT_VITALITY] / 2;
                break;
            case STAT_RESISTANCE:
                statTotals[k][i] += statTotals[k][STAT_SORCERY] / 2;
                break;
            case STAT_PARRY:
                statTotals[k][i] += statTotals[k][STAT_RESPONSE] / 10;
                break;
            default:
                statTotals[k][i] += ( (charEquip_t *)ch )->stats[i];
                break;
            }
            switch ( i ) {
            case STAT_LUCK:
                if ( statTotals[k][i] < 0 ) {
                    statTotals[k][i] = 0;
                }
                if ( statTotals[k][i] >= 5 ) {
                    statTotals[k][i] = 4;
                }
                break;
            case STAT_PARRY:
                if ( statTotals[k][i] < 0 ) {
                    statTotals[k][i] = 0;
                }
                if ( statTotals[k][i] >= 100 ) {
                    statTotals[k][i] = 99;
                }
                break;
            default:
                if ( statTotals[k][i] >= 1000 ) {
                    statTotals[k][i] = 999;
                }
                break;
            }
        }
    }
}

/*
================
Game_RaiseLevelStats

Raises character id's stats by its level record: strength..response grow by the record's fields,
attack..parry follow from them (strength, half of vitality and sorcery, a tenth of response), and
condition moves by a random step of conditionSteps, kept within 0..4
================
*/
void Game_RaiseLevelStats( s32 id, s32 level )
{
    gameChar_t *ch;
    charLevel_t *levels;
    s32 row;

    ch = &gameState.chars[id];
    levels = charLevels[id];
    ch->hp += levels[level].hp;
    ch->maxHp += levels[level].hp;
    ch->mp += levels[level].mp;
    ch->maxMp += levels[level].mp;
    ch->strength += levels[level].strength;
    ch->vitality += levels[level].vitality;
    ch->sorcery += levels[level].sorcery;
    ch->response += levels[level].response;
    ch->attack = ch->strength;
    ch->defence = ch->vitality / 2;
    ch->resistance = ch->sorcery / 2;
    ch->parry = ch->response / 10;
    row = ch->condition == 4 ? 0 : ch->condition == 0 ? 1 : 2;
    ch->condition += conditionSteps[row][rand() & 0xF];
    if ( ch->condition > 4 ) {
        ch->condition = 4;
    }
    if ( ch->condition < 0 ) {
        ch->condition = 0;
    }
}

/*
================
Game_AddExp

Adds exp to character id's exp (at most 9999999) and raises its level while it reaches the
next level's exp, up to levelCap (Snd_Play sound 5, Game_RaiseLevelStats each); then
recomputes its stats for the entry in its slot 1. How many levels it gained
================
*/
s32 Game_AddExp( s32 id, s32 exp )
{
    gameChar_t *ch;
    charLevel_t *levels;
    s32 n;

    ch = &gameState.chars[id];
    ch->exp += exp;
    n = 0;
    if ( ch->exp > 9999999 ) {
        ch->exp = 9999999;
    }
    levels = charLevels[id];
    while ( ch->level < levelCap && ch->exp >= levels[ch->level + 1].exp ) {
        Snd_Play( 5 );
        n++;
        ch->level++;
        Game_RaiseLevelStats( id, ch->level );
    }
    if ( ch->equip[EQUIP_ACCESSORY] >= 0 ) {
        Game_CalcMaxHpMp( ch, ch->equip[EQUIP_ACCESSORY], 0 );
        Game_AddHpMpBonus( ch, ch->equip[EQUIP_ACCESSORY] );
    }
    return n;
}

/*
================
Fld_ResetSteps

Clears the distance walked since the last step (stateWalkX, stateWalkZ)
================
*/
void Fld_ResetSteps( void )
{
    stateWalkZ = 0;
    stateWalkX = 0;
}

/*
================
Fld_CountSteps

Per frame of walking: adds the player's step to the distance stateWalkX, stateWalkZ; each 32 of it
is a step (stateWalkSteps counts four). Each step a party member may lose its flags 8 (1 in 8) and
0x10 (1 in 16), gains 1 of hp up to maxHp or, each fourth step, of mp up to maxMp by its equipment
(ABIL_REGEN_HP, ABIL_REGEN_MP), and with flag 0x80 loses floorDamage[0] of hp (to 1) with a screen
flash
================
*/
void Fld_CountSteps( void )
{
    gameState_t *game = &gameState;
    fldPlayer_t *player = gameState.player;
    gameChar_t *ch;
    s32 dz;
    s32 dx;
    s32 i;

    if ( runFlags & RUNF_SCRIPT ) {
        Fld_ResetSteps();
        stateWalkSteps = 0;
    } else {
        dx = abs( player->stepX );
        dz = abs( player->stepZ );
        if ( dx | dz ) {
            stateWalkX += dx;
            stateWalkZ += dz;
            if ( ( stateWalkX + stateWalkZ ) / 32 != 0 ) {
                stateWalkSteps++;
                if ( scriptBlock.walkOnly == 0 ) {
                    for ( i = 0; i < partySize; i++ ) {
                        ch = &game->chars[game->party.ids[i]];
                        if ( ( ch->states & 8 ) && !( rand() & 7 ) ) {
                            ch->states &= ~8;
                        }
                        if ( ( ch->states & 0x10 ) && !( rand() & 0xF ) ) {
                            ch->states &= ~0x10;
                        }
                        if ( ( itemDefs[ch->equip[EQUIP_ACCESSORY]].abilities[1] & 0x40 )
                             && ch->hp < ch->maxHp ) {
                            ch->hp++;
                        }
                        if ( ( itemDefs[ch->equip[EQUIP_ACCESSORY]].abilities[2] & 0x80 )
                             && stateWalkSteps >= 4 && ch->mp < ch->maxMp ) {
                            ch->mp++;
                        }
                        if ( ch->states & 0x80 ) {
                            ch->hp -= floorDamage[0];
                            if ( ch->hp <= 0 ) {
                                ch->hp = 1;
                            }
                            if ( !Gfx_IsFading() ) {
                                Gfx_SetFade( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                            }
                        }
                    }
                }
                Fld_ResetSteps();
                if ( stateWalkSteps >= 4 ) {
                    stateWalkSteps = 0;
                }
            }
        }
    }
}

/*
================
Game_AddHpMpBonus

Raises ch's maxHp (ABIL_MAX_HP_25, _50: 0x60 of abilities[2]) and maxMp (ABIL_MAX_MP_25, _50: 0x18)
by the percentage of entry id, at most 9999
================
*/
void Game_AddHpMpBonus( gameChar_t *ch, s32 id )
{
    itemDef_t *e;
    u8 flags;

    e = &itemDefs[id];
    flags = e->abilities[2];
    if ( flags & 0x60 ) {
        ch->maxHp += ch->maxHp * e->mysticUse.byte[0] / 100;
        if ( ch->maxHp > 9999 ) {
            ch->maxHp = 9999;
        }
    }
    if ( flags & 0x18 ) {
        ch->maxMp += ch->maxMp * e->mysticUse.byte[0] / 100;
        if ( ch->maxMp > 9999 ) {
            ch->maxMp = 9999;
        }
    }
}

/*
================
Game_CalcMaxHpMp

Recomputes ch's maxHp (entry id's abilities[2] flags 0x60) and maxMp (flags 0x18) from its level
records up to its level; with clamp, hp and mp are cut down to them. Each column is
walked with a byte pointer from the member's address, stepping one record at a time
================
*/
void Game_CalcMaxHpMp( gameChar_t *ch, s32 id, s32 clamp )
{
    u8 flags;
    charLevel_t *levels;
    s16 *stat;
    u8 *gain;
    s32 i;

    levels = charLevels[ch - gameState.chars];
    flags = itemDefs[id].abilities[2];
    if ( flags & 0x60 ) {
        stat = &ch->hp;
        ch->maxHp = 0;
        for ( gain = &levels->hp, i = 0; i <= ch->level; i++, gain += sizeof( charLevel_t ) ) {
            stat[1] += *gain;
        }
        if ( clamp && stat[1] < stat[0] ) {
            stat[0] = stat[1];
        }
    }
    if ( flags & 0x18 ) {
        stat = &ch->mp;
        ch->maxMp = 0;
        for ( gain = &levels->mp, i = 0; i <= ch->level; i++, gain += sizeof( charLevel_t ) ) {
            stat[1] += *gain;
        }
        if ( clamp && stat[1] < stat[0] ) {
            stat[0] = stat[1];
        }
    }
}

/*
================
Btl_SyncCharUnit

With RUNF_BATTLE set: copies ch's hp..maxMp to hp..maxMp of the party unit that
ch belongs to
================
*/
void Btl_SyncCharUnit( gameChar_t *ch )
{
    btlCtx_t *ctx;
    s32 i;
    s32 id;

    if ( runFlags & RUNF_BATTLE ) {
        ctx = btlCtx;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            if ( ctx->party->unit[id].chr == ch ) {
                ctx->party->unit[id].hp = ch->hp;
                ctx->party->unit[id].maxHp = ch->maxHp;
                ctx->party->unit[id].mp = ch->mp;
                ctx->party->unit[id].maxMp = ch->maxMp;
                break;
            }
        }
    }
}

/*
================
Game_Equip

Equips ch's slot from list slot list (gameState.items/itemCounts; -1 or an empty list slot
empties it): what the slot held goes back to the list first. Slot 1 recomputes the stats and
updates the battle unit
================
*/
void Game_Equip( gameChar_t *ch, s32 slot, s32 list )
{
    s32 i;

    if ( ch->equip[slot] >= 0 ) {
        i = Game_FindItemSlot( ch->equip[slot] );
        gameState.items[i] = ch->equip[slot];
        gameState.itemCounts[i]++;
        if ( slot == 1 ) {
            Game_CalcMaxHpMp( ch, gameState.items[i], 1 );
            Btl_SyncCharUnit( ch );
        }
    }
    if ( list >= 0 && gameState.itemCounts[list] != 0 ) {
        ch->equip[slot] = gameState.items[list];
        gameState.itemCounts[list]--;
        if ( slot == 1 ) {
            Game_AddHpMpBonus( ch, gameState.items[list] );
            Btl_SyncCharUnit( ch );
        }
    } else {
        ch->equip[slot] = -1;
    }
}

/*
================
Game_GetItemDef

The itemDefs record of id
================
*/
itemDef_t *Game_GetItemDef( s32 id )
{
    return &itemDefs[id];
}

/*
================
Game_IsItemUsable

Flag bit 1 (bit 2 when RUNF_BATTLE is clear) of entry id's itemDefs record
================
*/
s32 Game_IsItemUsable( s32 id )
{
    u32 flags;

    flags = Game_GetItemDef( id )->use.half >> 1;
    if ( runFlags & RUNF_BATTLE ) {
        return flags & USABLE_IN_BATTLE;
    }
    return flags & USABLE_ON_FIELD;
}

/*
================
Game_GetItemTarget

The 5-bit field at bit 3 of entry id's itemDefs flags
================
*/
s32 Game_GetItemTarget( s32 id )
{
    return ( Game_GetItemDef( id )->use.half >> 3 ) & 0x1F;
}

/*
================
Game_UseUpItem

Takes one of the current list slot (menuState->itemSlot) when rec's flag bit 0 is set; returns
how many are left
================
*/
s32 Game_UseUpItem( itemDef_t *rec )
{
    gameState.itemCounts[menuState->itemSlot] -= rec->use.half & ITEMF_USED_UP;
    return gameState.itemCounts[menuState->itemSlot];
}

/* ===== Item use: the handlers of the item table ===== */

/* itemUseFns, by item id (itemNames): the berries and cures, the apples, the Bullet Clip, the
   Secret Sign, the Magic Map, the Gella Coin, the Ocarina, the Lucky Card and the equipment that
   casts a spell */

/*
================
Game_UseCureItem

itemUseFns handler, a healing entry used on character target (all three when target < 0): takes the
states its masks clear off (ids 0x48..0x4F, the charms: the bits of abilities[0] and [1] are cleared
instead), then heals hp by stats[0] (0xFFFF: three times the unit's stats[STAT_VITALITY], clearing
UST_DOWN) and mp by stats[1], up to maxHp and maxMp. In battle the party units follow and show it
(not while UST_DOWN, or UST_DISEASE for hp, is set); elsewhere ids 0..2 skip a character with flag
0x40. Then the entry is used up (2 once none are left) and the item list redone; 0 when nothing
changed. oldHp/oldMp: invented names
================
*/
s32 Game_UseCureItem( s32 id, s32 mode, s32 target )
{
    btlCtx_t *ctx;
    itemDef_t *e;
    btlUnit_t *unit;
    gameChar_t *ch;
    s32 result;
    s32 first;
    s32 end;
    s32 n;
    s32 oldHp;
    s32 oldMp;
    s32 i;

    ctx = btlCtx;
    e = Game_GetItemDef( id );
    first = target;
    if ( first < 0 ) {
        first = 0;
    }
    end = target < 0 ? 3 : target + 1;
    if ( runFlags & RUNF_BATTLE ) {
        result = 1;
        for ( i = first; i < end; i++ ) {
            unit = &ctx->party->unit[i];
            if ( id >= 0x48 && id < 0x50 ) {
                unit->chr->states &= ~e->abilities[0];
                unit->stateBits[0] &= ~e->abilities[0];
                unit->stateBits[1] &= ~e->abilities[1];
            } else {
                unit->chr->states &= e->use.byte[1];
                unit->stateBits[0] &= e->use.byte[1];
                unit->stateBits[1] &= e->weakElements;
            }
            oldHp = unit->chr->hp;
            if ( e->stats[0] != 0 ) {
                if ( e->stats[0] == 0xFFFF ) {
                    n = unit->stats[STAT_VITALITY] * 3;
                    Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
                } else {
                    n = e->stats[0];
                }
                if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
                    n = 0;
                }
                if ( Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
                    n = 0;
                }
                if ( ( unit->chr->hp += n ) > unit->chr->maxHp ) {
                    unit->chr->hp = unit->chr->maxHp;
                }
                Btl_LoadHp( unit );
                ctx->party->unit[i].hitAmount = unit->chr->hp - oldHp;
                Btl_ShowNum( BTLNUM_HEAL, 4, i );
            }
            oldMp = unit->chr->mp;
            if ( e->stats[1] != 0 ) {
                n = e->stats[1];
                if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
                    n = 0;
                }
                if ( ( unit->chr->mp += n ) > unit->chr->maxMp ) {
                    unit->chr->mp = unit->chr->maxMp;
                }
                Btl_LoadMp( unit );
                if ( e->stats[0] == 0 ) {
                    ctx->party->unit[i].hitAmount = unit->chr->mp - oldMp;
                    Btl_ShowNum( BTLNUM_HEAL, 4, i );
                }
            }
            Btl_ResetPartyPose( ctx, i );
        }
    } else {
        result = 0;
        for ( i = first; i < end; i++ ) {
            ch = &gameState.chars[i];
            if ( ch->states & ~e->use.byte[1] ) {
                ch->states &= e->use.byte[1];
                result = 1;
            }
            if ( ( id == ITEM_HEAL_BERRY || id == ITEM_POTION_BERRY || id == ITEM_MEGA_BERRY )
                 && ( ch->states & 0x40 ) ) {
                continue;
            }
            if ( e->stats[0] != 0 && ch->hp < ch->maxHp ) {
                ch->hp += e->stats[0];
                result = 1;
                if ( ch->hp > ch->maxHp ) {
                    ch->hp = ch->maxHp;
                }
            }
            if ( e->stats[1] != 0 && ch->mp < ch->maxMp ) {
                ch->mp += e->stats[1];
                result = 1;
                if ( ch->mp > ch->maxMp ) {
                    ch->mp = ch->maxMp;
                }
            }
        }
    }
    if ( result != 0 ) {
        if ( !Game_UseUpItem( e ) ) {
            result = 2;
        }
        Menu_FillItemList( NULL );
    }
    return result;
}

/*
================
Game_UseStatItem

itemUseFns handler: adds item id's stats to character target (strength .. response, and
STAT_LUCK to condition, which stops at 4), and derives attack .. parry from them; uses up the item
then (2 once none are left). 0 when condition was already full
================
*/
s32 Game_UseStatItem( s32 id, s32 mode, s32 target )
{
    gameChar_t *ch;
    itemDef_t *rec;
    s32 result;

    ch = &gameState.chars[target];
    rec = Game_GetItemDef( id );
    ch->strength += rec->stats[STAT_STRENGTH];
    ch->vitality += rec->stats[STAT_VITALITY];
    ch->sorcery += rec->stats[STAT_SORCERY];
    ch->response += rec->stats[STAT_RESPONSE];
    ch->attack = ch->strength;
    ch->defence = ch->vitality / 2;
    ch->resistance = ch->sorcery / 2;
    ch->parry = ch->response / 10;
    ch->condition += rec->stats[STAT_LUCK];
    result = 1;
    if ( ch->condition > 4 ) {
        ch->condition = 4;
        result = 0;
    }
    if ( result != 0 ) {
        if ( Game_UseUpItem( rec ) == 0 ) {
            result = 2;
        }
        Menu_FillItemList( NULL );
    }
    return result;
}

/*
================
Game_UseBulletClip

itemUseFns handler: Game_UpdateArmBullets for the menu's choice (skillId[0], or skillSlot[0] when
RUNF_BATTLE is clear); when that succeeds, uses up the entry and returns 2 once none are
left
================
*/
s32 Game_UseBulletClip( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    s32 result;

    rec = Game_GetItemDef( id );
    if ( runFlags & RUNF_BATTLE ) {
        result = Game_UpdateArmBullets( menuState->skillId[0] );
    } else {
        result = Game_UpdateArmBullets( menuState->skillSlot[0] );
    }
    if ( result != 0 && Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseSecretSign

itemUseFns handler: takes one from the cost of Jack's Fast Draw chosen in the menu
(skillId[1], or skillSlot[1] when RUNF_BATTLE is clear; low four bits) while more than one is
left; then uses up the entry, 2 once none are left. 0 when nothing was taken
================
*/
s32 Game_UseSecretSign( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    fastDrawSlot_t *e;
    s32 slot;
    s32 result;

    rec = Game_GetItemDef( id );
    if ( runFlags & RUNF_BATTLE ) {
        slot = menuState->skillId[1];
    } else {
        slot = menuState->skillSlot[1];
    }
    e = &gameState.fastDraws[slot & 0xF];
    result = 0;
    if ( e->cost > 1 ) {
        e->cost--;
        result = 1;
    }
    if ( result != 0 && Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseMagicMap
================
*/
s32 Game_UseMagicMap( s32 arg0, s32 arg1, s32 arg2 )
{
    Menu_EnterScreen( MSCREEN_MAGIC_MAP, ( worldMode & WORLD_MAP_MASK ) - 1, 0 );
    return 1;
}

/*
================
Game_UseGellaCoin

itemUseFns handler: in battle (RUNF_BATTLE) caps the battle's state value 5 at 3 and
sets its state bit 5 once it gets there; elsewhere starts script 7 or 8 at random; 1
================
*/
s32 Game_UseGellaCoin( void )
{
    btlCtx_t *ctx;
    u8 *bits;

    ctx = btlCtx;
    if ( runFlags & RUNF_BATTLE ) {
        bits = ctx->states.bits;
        if ( ctx->states.values[BST_GELLA_COIN] >= 3 ) {
            ctx->states.values[BST_GELLA_COIN] = 3;
            Btl_SetBit( NULL, bits, BST_GELLA_COIN );
        }
    } else {
        Fld_StartCommonScript( ( rand() & 1 ) + 7 );
    }
    return 1;
}

/*
================
Game_UseOcarina

itemUseFns handler: probes the ground (Fld_ReadTileAhead) at four points in front of the party
leader (x +- 7, z - 8 and z - 24); flag 0x1ED is cleared when one is ground 0x1000, 0x3000 or
0x4000 or an actor stands 16 ahead, else set. Flag 0x1EE follows flag 1 of the Fld_FindVehicle
actor of kind 2, if there is one; then starts the map's script 1; 1

================
*/
s32 Game_UseOcarina( void )
{
    gameState_t *game;
    fldPlace_t *leader;
    s32 ground[4];
    s32 x;
    s32 z;
    s32 right;
    s32 left;
    s32 n;

    game = &gameState;
    leader = gameState.leader;
    z = leader->body.z;
    x = leader->body.x;
    right = x + 7;
    leader->body.z = z - 8;
    leader->body.x = right;
    Fld_ReadTileAhead( game, 0, 0 );
    left = x - 7;
    ground[0] = groundAhead[0];
    leader->body.x = left;
    Fld_ReadTileAhead( game, 0, 0 );
    ground[1] = groundAhead[0];
    leader->body.z = z - 24;
    leader->body.x = right;
    Fld_ReadTileAhead( game, 0, 0 );
    ground[2] = groundAhead[0];
    leader->body.x = left;
    Fld_ReadTileAhead( game, 0, 0 );
    ground[3] = groundAhead[0];
    leader->body.x = x;
    leader->body.z = z;
    if ( ground[0] == 0x1000 || ground[0] == 0x3000 || ground[0] == 0x4000
         || ground[1] == 0x1000 || ground[1] == 0x3000 || ground[1] == 0x4000
         || ground[2] == 0x1000 || ground[2] == 0x3000 || ground[2] == 0x4000
         || ground[3] == 0x1000 || ground[3] == 0x3000 || ground[3] == 0x4000
         || Fld_LeaderHitsActor( 0, -16 ) ) {
        Game_ClearFlag( 0x1ED );
    } else {
        Game_SetFlag( 0x1ED );
    }
    n = Fld_FindVehicle( 2 );
    if ( n != 0 ) {
        if ( Fld_GetActor( n - 1 )->body.flags & BODYF_IN_VIEW ) {
            Game_SetFlag( 0x1EE );
        } else {
            Game_ClearFlag( 0x1EE );
        }
    }
    Fld_StartMapScript( 1 );
    return 1;
}

/*
================
Game_UseLuckyCard

itemUseFns handler: sets the battle's state bit 6, then uses up the entry; 1, or 2 when none
are left
================
*/
s32 Game_UseLuckyCard( s32 id, s32 arg1, s32 arg2 )
{
    itemDef_t *rec;
    s32 result;

    rec = Game_GetItemDef( id );
    result = 1;
    Btl_SetBit( NULL, btlCtx->states.bits, BST_LUCKY_CARD );
    if ( Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseSpellItem

itemUseFns handler: when the battle's current party unit is Cecilia using FORCE_MYSTIC, its command
becomes CMD_SKILL with the item's spell (Btl_StartCmd) and message 0x26 shows it, else message
0x25; uses up the entry; how many are left
================
*/
s32 Game_UseSpellItem( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    btlCtx_t *ctx;
    btlUnit_t *unit;

    rec = Game_GetItemDef( id );
    ctx = btlCtx;
    unit = &ctx->party->unit[ctx->slot];
    if ( unit->force == FORCE_MYSTIC && unit->slot == CHAR_CECILIA ) {
        unit->cmd->kind = CMD_SKILL;
        unit->cmd->action = rec->spell;
        Btl_StartCmd( ctx, unit, CMD_SKILL );
        // RULE-EXCEPTION: R25, seven arguments here and six below, in one function (btl_unit.h)
        Btl_ShowMessage( 0x26, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
    } else {
        Btl_ShowMessage( 0x25, 0, 0, 0, 0, 0 );
    }
    return Game_UseUpItem( rec );
}

/*
================
func_80047C88

Shaped as an item handler, but in no table (nothing in the binary refers to it): when the battle's
current party unit is Cecilia using FORCE_MYSTIC, clears its state bit 0 (UST_POISON) and runs
Btl_RefreshUnits( 1 ). Looks item id up first (Game_GetItemDef) and drops it
================
*/
s32 func_80047C88( s32 id )
{
    btlCtx_t *ctx;
    btlUnit_t *unit;

    Game_GetItemDef( id );
    ctx = btlCtx;
    unit = &ctx->party->unit[ctx->slot];
    if ( unit->force == 1 && unit->slot == 2 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_POISON );
        Btl_RefreshUnits( 1 );
    }
    // R36: no return; it falls off the end with $v0 live, as retail (a K&R implicit int)
}

/*
================
Game_UseSheriffWhop

itemUseFns handler: starts Btl_ShowMessage effect 0x25 and uses up the entry; how many are left
================
*/
s32 Game_UseSheriffWhop( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;

    rec = Game_GetItemDef( id );
    Btl_ShowMessage( 0x25, 0, 0, 0, 0, 0 );
    return Game_UseUpItem( rec );
}

/*
================
Game_UseItem

Uses the entry of the current list slot (menuState->itemSlot): runs its itemUseFns handler in
mode 4, on the character in party slot menuState->target unless the entry's flags have bit 3
(target -1); 0 when the slot is empty, -1 when the entry has no handler
================
*/
s32 Game_UseItem( void )
{
    s32 id;
    s32 target;

    if ( gameState.itemCounts[menuState->itemSlot] == 0 ) {
        return 0;
    }
    id = menuState->itemId;
    if ( Game_GetItemTarget( id ) & TARGET_PARTY ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->target];
    }
    if ( itemUseFns[id] == NULL ) {
        return -1;
    }
    return itemUseFns[id]( id, 4, target );
}

INCLUDE_ASM("asm/main/nonmatchings/game_item", Btl_UseItem);
#ifdef NON_MATCHING
/*
================
Btl_UseItem

Uses the entry of unit's command from battle: runs its itemUseFns handler with the command's
list slot and character in the menu state, which is restored after; ctx is not read

NON_MATCHING: only the frame: retail reserves 0x20 more bytes below the saved registers
that nothing reads or writes (an unused stack area, AGENTS.md deferred decisions). make eucheck:
source (EU the same 0x20), but no type of the function or its family fills 0x20 as one type or
an array of one (the itemUseFns handlers declare only s32 ground[4]), so decision Q does not apply
================
*/
s32 Btl_UseItem( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 id;
    s32 group;
    s32 slot;
    s32 savedSlot;
    s32 savedChar;
    s32 result;

    id = unit->cmd->action;
    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    savedSlot = menuState->itemSlot;
    menuState->itemSlot = unit->cmd->entry;
    savedChar = menuState->skillId[0];
    menuState->skillId[0] = unit->cmd->arg;
    if ( group == -3 ) {
        result = itemUseFns[id]( id, -3, 0 );
    } else if ( group == 4 ) {
        result = itemUseFns[id]( id, 4, slot );
    } else {
        result = itemUseFns[id]( id, group, slot );
    }
    menuState->itemSlot = savedSlot;
    menuState->skillId[0] = savedChar;
    return result;
}
#endif
