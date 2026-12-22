// game_spell.c -- the handlers of the spell table, and casting a spell from the menu or by a battle
// command
// Starts at file offset 0x372C4 of WILDARMS.EXE; split from fld_script.c (formerly 33EE8.c) in lane
// 136. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

/* ===== Spells: the handlers of the spell table and casting ===== */

/* spellFns, by spell id (spellNames): one handler per spell or per family (the attacks share
   one, the states the last ten ids inflict share another), and the casting from the menu and
   from a battle command */

/*
================
Game_GetSpellDef

The spellDefs entry of id
================
*/
spellDef_t *Game_GetSpellDef( s32 id )
{
    return &spellDefs[id];
}

/*
================
Game_IsSpellUsable

Bit 0 (bit 1 when RUNF_BATTLE is clear) of the spellDefs entry of id
================
*/
s32 Game_IsSpellUsable( s32 id )
{
    u32 flags;

    flags = Game_GetSpellDef( id )->usable;
    if ( !( runFlags & RUNF_BATTLE ) ) {
        return flags & USABLE_ON_FIELD;
    }
    return flags & USABLE_IN_BATTLE;
}

/*
================
Game_GetSpellTarget

The 5-bit field at bit 2 of the spellDefs entry of id
================
*/
s32 Game_GetSpellTarget( s32 id )
{
    return Game_GetSpellDef( id )->targets;
}

/*
================
Game_CanCastSpell

1 when CHAR_CECILIA can pay the cost of spell id (spellDefs) from its mp (never while
its flags 0x30 are set)
================
*/
s32 Game_CanCastSpell( s32 id )
{
    s32 ok;

    ok = 0;
    if ( !( gameState.chars[CHAR_CECILIA].states & 0x30 ) ) {
        ok = gameState.chars[CHAR_CECILIA].mp - Game_GetSpellDef( id )->cost >= 0;
    }
    return ok;
}

/*
================
Game_PaySpell

Takes the cost of spell e from CHAR_CECILIA's mp; 1 while enough is left for
another
================
*/
s32 Game_PaySpell( spellDef_t *e )
{
    gameState.chars[CHAR_CECILIA].mp -= e->cost;
    return gameState.chars[CHAR_CECILIA].mp - e->cost >= 0;
}

/*
================
Btl_AddHp

Adds n to unit->hp, at most up to unit->maxHp and at most 9999; returns what was added
================
*/
s32 Btl_AddHp( btlUnit_t *unit, s32 n )
{
    if ( unit->hp + n > unit->maxHp ) {
        n = unit->maxHp - unit->hp;
    }
    if ( n >= 10000 ) {
        n = 9999;
    }
    unit->hp += n;
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/game_spell", Spell_Heal);
#ifdef NON_MATCHING
/*
================
Spell_Heal

spellFns handler, a healing entry: takes the states the entry's masks clear off unit (in battle) or
off the characters from slot (all three when slot < 0). In battle the unit heals by timer times the
acting unit's stats[STAT_SORCERY] (ids 0x24, 0x25, 0x57: fully; not while its state bit UST_DOWN or
UST_DISEASE is set; 0x27, 0x58 do not heal) and its slot is updated; 1. Elsewhere each character
heals hp by timer times Cecilia's STAT_SORCERY (0x25, 0x57: fully; 5, 0x25, 0x26, 0x57 skip a
character with flag 0x40), then the entry is paid (Game_PaySpell); 0 when nothing changed, 2 once
the entry runs out

NON_MATCHING: registers only (call set, CFG and frame match). Retail keeps the heal amount
and the result in one register, as one variable (an R30 case, as in menu_shop); with that, slot and
its clamped copy first sit in s6 and s3 where GCC gives s3 and s6, and the loop's temporaries
shift by one register. Tried: the declaration order, the amount as a ternary or inverted if.
e = ... before first = slot gives retail's prologue (slot s6, first s3: slot stays CSE's canonical
copy), but i loses its a3 preference (26 words)
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
Btl_CanAffordSkill closed with a u8 flag): none closer than the base
Lane 101 (2026-12-17): result = 1 after the clamp instead of before it leaves US at 23 words and
brings EU (cdk) from 33 to 25; US and EU now show the same residue (make why: source spelling):
the slot/first prologue swap and the loop shift (retail: ch a2, ch->hp a1; ours: ch a1). Tried
without effect: first = slot < 0 ? 0 : slot (before or after e), if ( slot < 0 ) first = 0,
if ( ( first = slot ) < 0 ), first/end in one if/else or with defaults and if ( slot >= 0 ) (both
much worse), end as if/else, a separate amount local (R30 split: 63 words), a pointer loop
(69), ch = gameState.chars + i, the compare and clamp operands swapped, -( hp - maxHp ).
US keeps 8 unread frame bytes (artefact; EU 0). Open
Lane 142: about 1400 forms, none below US 23 and EU 25 words. With e set before first = slot the
prologue is retail's, and the whole loop comes out one register lower
================
*/
s32 Spell_Heal( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    spellDef_t *e;
    btlCtx_t *ctx;
    btlUnit_t *actor;
    gameChar_t *ch;
    s32 first;
    s32 end;
    s32 result;
    s32 i;

    first = slot;
    e = &spellDefs[id];
    if ( first < 0 ) {
        first = 0;
    }
    end = slot < 0 ? 3 : slot + 1;
    result = 0;
    if ( runFlags & RUNF_BATTLE ) {
        if ( unit->chr != NULL ) {
            unit->chr->states &= e->mask;
        }
        unit->stateBits[0] &= e->mask;
        unit->stateBits[1] &= e->keepStates;
        ctx = btlCtx;
        actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
        if ( id == SPELL_HI_REVIVE || id == SPELL_HI_HEAL || id == SPELL_HI_REMEDY ) {
            result = unit->maxHp - unit->hp;
        } else {
            result = e->timer * actor->stats[STAT_SORCERY];
        }
        if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            result = 0;
        }
        if ( Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
            result = 0;
        }
        if ( id != 0x27 && id != 0x58 ) {
            unit->hitAmount = Btl_AddHp( unit, result );
            Btl_ShowNum( BTLNUM_HEAL, group, slot );
            Btl_SaveHp( unit );
        }
        if ( unit->chr != NULL ) {
            Btl_ResetPartyPose( ctx, unit->slot );
        } else {
            Btl_SetStateTint( ctx, unit );
        }
        result = 1;
    } else {
        Game_CalcStats( &gameState.chars[CHAR_CECILIA], -1, -1 );
        for ( i = first; i < end; i++ ) {
            ch = &gameState.chars[i];
            if ( ch->states & ~e->mask ) {
                ch->states &= e->mask;
                result = 1;
            }
            if ( ( id == SPELL_HEAL || id == SPELL_HI_HEAL || id == SPELL_REMEDY
                   || id == SPELL_HI_REMEDY )
                 && ( ch->states & 0x40 ) ) {
                continue;
            }
            if ( e->power != 0 && ch->hp < ch->maxHp ) {
                if ( id == SPELL_HI_HEAL || id == SPELL_HI_REMEDY ) {
                    result = ch->maxHp - ch->hp;
                } else {
                    result = e->timer * statTotals[0][2];
                }
                ch->hp += result;
                if ( ch->hp > ch->maxHp ) {
                    ch->hp = ch->maxHp;
                }
                result = 1;
            }
        }
        if ( result != 0 && !Game_PaySpell( e ) ) {
            result = 2;
        }
    }
    return result;
}
#endif

/*
================
Spell_Curse

spellFns handler: Fld_StartCurse on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Curse( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Fld_StartCurse( &gameState, 1 );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Escape

spellFns handler: Fld_StartEscape on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Escape( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Fld_StartEscape( &gameState );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Invisible

spellFns handler: Fld_StartInvisible on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Invisible( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Fld_StartInvisible( &gameState );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Shield

spellFns handler: sets state bit 12 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; Btl_ShowMessage effect 0x2C shows the rise; 1
================
*/
s32 Spell_Shield( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
    old = unit->stateValues[UST_SHIELD];
    unit->stateValues[UST_SHIELD] += e->power;
    if ( unit->stateValues[UST_SHIELD] > 1000 ) {
        unit->stateValues[UST_SHIELD] = 1000;
    }
    Btl_ShowMessage( 0x2C, arg2, arg3, unit->stateValues[UST_SHIELD] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Protect

spellFns handler: sets state bit 16 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; Btl_ShowMessage effect 0x2B shows the rise; 1
================
*/
s32 Spell_Protect( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_PROTECT );
    old = unit->stateValues[UST_PROTECT];
    unit->stateValues[UST_PROTECT] += e->power;
    if ( unit->stateValues[UST_PROTECT] > 1000 ) {
        unit->stateValues[UST_PROTECT] = 1000;
    }
    Btl_ShowMessage( 0x2B, arg2, arg3, unit->stateValues[UST_PROTECT] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Suction

spellFns handler: sets state bit 17 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_Suction( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_SUCTION );
    unit->stateTimers[UST_SUCTION] = e->timer;
    return 1;
}

/*
================
Spell_Hide

spellFns handler: sets state bit 18 of the unit (Btl_SetBit); 1
================
*/
s32 Spell_Hide( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_HIDE );
    return 1;
}

/*
================
Spell_Revive

spellFns handler: clears UST_DOWN of the unit and heals it by three times its
stats[STAT_VITALITY], up to maxHp; shows the amount healed (Btl_ShowNum BTLNUM_HEAL at group,
slot); 1
================
*/
s32 Spell_Revive( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    s32 old;

    ctx = btlCtx;
    Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
    old = unit->hp;
    unit->hp += unit->stats[STAT_VITALITY] * 3;
    if ( unit->hp > unit->maxHp ) {
        unit->hp = unit->maxHp;
    }
    unit->hitAmount = unit->hp - old;
    Btl_ShowNum( BTLNUM_HEAL, group, slot );
    Btl_SaveHp( unit );
    if ( unit->chr != NULL ) {
        Btl_ResetPartyPose( ctx, unit->slot );
    }
    return 1;
}

/*
================
Spell_Awaken

spellFns handler: sets the battle's state bit 0 and clears state bit 8 of every unit of
group 4; 1
================
*/
s32 Spell_Awaken( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;
    btlUnit_t *u;
    s32 i;

    ctx = btlCtx;
    Btl_SetBit( NULL, ctx->states.bits, BST_AWAKEN );
    for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
        u = &ctx->groups.group[GROUP_PARTY].unit[ctx->groups.group[GROUP_PARTY].ids[i]];
        Btl_ClearBit( u, u->stateBits, UST_SLEEP );
    }
    return 1;
}

/*
================
Spell_Field

spellFns handler: sets one of the battle's flag bits 1..7 (value 1 of the battle's state
record): the one of the elements of the unit's accessory (itemDefs use.byte[1]) when the
current unit has a definition and that bit is still clear, else a random clear one;
Btl_ShowMessage effect 0x36 shows it; 1
================
*/
s32 Spell_Field( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    btlCtx_t *ctx;
    btlUnit_t *cur;
    btlStates_t *state;
    s32 i;      // RULE-EXCEPTION: R30, the entry, then the loop counter: retail keeps both in a1
    u16 flags;
    s32 n;

    ctx = btlCtx;
    n = 0;
    cur = &ctx->groups.group[ctx->group].unit[ctx->slot];
    state = &ctx->states;
    if ( cur->chr != NULL ) {
        i = unit->chr->equip[EQUIP_ACCESSORY];
        if ( i >= 0 ) {
            n = itemDefs[i].use.byte[1];
        }
    }
    if ( n == 0 || ( state->values[1] & n ) ) {
        n = rand() % 7;
        flags = state->values[1];
        for ( i = 0; i < 7; i++ ) {
            if ( !( ( flags >> ( n + 1 ) ) & 1 ) ) {
                break;
            }
            n = ( n + 1 ) % 7;
        }
        state->values[1] = flags | ( 1 << ( n + 1 ) );
    } else {
        state->values[1] |= n;
        // RULE-EXCEPTION: R30, retail turns the mask into its bit number in the same register
        for ( i = 0; i < 7; i++ ) {
            if ( ( n >> ( i + 1 ) ) & 1 ) {
                n = i;
                break;
            }
        }
    }
    Btl_ShowMessage( 0x36, arg2, arg3, n + 1, 0, 0 );
    return 1;
}

/*
================
Spell_DarkBlow

spellFns handler: clears state bit 21 of unit, sets bit 20, and starts Btl_ShowMessage effect
0x2E; 1
================
*/
s32 Spell_DarkBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    Btl_ClearBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    Btl_SetBit( unit, unit->stateBits, UST_DARK_BLOW );
    Btl_ShowMessage( 0x2E, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
Spell_LightBlow

spellFns handler: clears state bit 20 of unit, sets bit 21, and starts Btl_ShowMessage effect
0x2D; 1
================
*/
s32 Spell_LightBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    Btl_ClearBit( unit, unit->stateBits, UST_DARK_BLOW );
    Btl_SetBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    Btl_ShowMessage( 0x2D, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
Spell_Rage

spellFns handler: sets state bit 22 of unit and raises its value by the spellDefs entry of
id, to 10000 at most; Btl_ShowMessage effect 0x2F shows the rise; 1
================
*/
s32 Spell_Rage( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_RAGE );
    old = unit->stateValues[UST_RAGE];
    unit->stateValues[UST_RAGE] += e->power;
    if ( unit->stateValues[UST_RAGE] > 10000 ) {
        unit->stateValues[UST_RAGE] = 10000;
    }
    Btl_ShowMessage( 0x2F, arg2, arg3, unit->stateValues[UST_RAGE] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Reflect

spellFns handler: sets state bit 23 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_Reflect( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_REFLECT );
    unit->stateTimers[UST_REFLECT] = e->timer;
    return 1;
}

/*
================
Spell_AirScreen

spellFns handler: sets state bit 24 of unit and raises its value by the spellDefs entry of
id, to 100 at most; Btl_ShowMessage effect 0x31 shows the rise; 1
================
*/
s32 Spell_AirScreen( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_AIR_SCREEN );
    old = unit->stateValues[UST_AIR_SCREEN];
    unit->stateValues[UST_AIR_SCREEN] += e->power;
    if ( unit->stateValues[UST_AIR_SCREEN] > 100 ) {
        unit->stateValues[UST_AIR_SCREEN] = 100;
    }
    Btl_ShowMessage( 0x31, arg2, arg3, unit->stateValues[UST_AIR_SCREEN] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Quick

spellFns handler: sets state bit 14 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; Btl_ShowMessage effect 0x30 shows the rise; 1
================
*/
s32 Spell_Quick( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_QUICK );
    old = unit->stateValues[UST_QUICK];
    unit->stateValues[UST_QUICK] += e->power;
    if ( unit->stateValues[UST_QUICK] > 1000 ) {
        unit->stateValues[UST_QUICK] = 1000;
    }
    Btl_ShowMessage( 0x30, arg2, arg3, unit->stateValues[UST_QUICK] - old, 0, 0 );
    return 1;
}

/*
================
Spell_ArmDown

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 12 of unit and
lowers its value by the entry's amount, to -100 at least; Btl_ShowMessage effect 0x33 shows the
drop; 1
================
*/
s32 Spell_ArmDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
        old = unit->stateValues[UST_SHIELD];
        unit->stateValues[UST_SHIELD] -= e->power;
        if ( unit->stateValues[UST_SHIELD] < -100 ) {
            unit->stateValues[UST_SHIELD] = -100;
        }
        Btl_ShowMessage( 0x33, arg2, arg3, old - unit->stateValues[UST_SHIELD], 0, 0 );
    }
    return 1;
}

/*
================
Spell_SlowDown

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; Btl_ShowMessage effect 0x32 shows the
drop; 1
================
*/
s32 Spell_SlowDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_QUICK );
        old = unit->stateValues[UST_QUICK];
        unit->stateValues[UST_QUICK] -= e->power;
        if ( unit->stateValues[UST_QUICK] < -100 ) {
            unit->stateValues[UST_QUICK] = -100;
        }
        Btl_ShowMessage( 0x32, arg2, arg3, old - unit->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
Spell_Sleep

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 8,
sets its state bit 8 by the chance in the spellDefs entry of id, with the entry's counter, as
Spell_TryState does for mode 8; 1
================
*/
s32 Spell_Sleep( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_ResistsState( unit, UST_SLEEP )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SLEEP );
        unit->stateTimers[UST_SLEEP] = e->timer;
        Btl_ClearCmds( 0, group, slot );
        Btl_CancelForce( 0, group, slot );
        Btl_ClearBit( unit, unit->stateBits, UST_PROTECTOR );
        Btl_PlayAnim( ctx, unit->objId, -1, 1 );
    }
    return 1;
}

/*
================
Spell_Analyze

Returns 1
================
*/
s32 Spell_Analyze( void )
{
    return 1;
}

/*
================
Btl_ClearBoosts

Clears a fixed set of unit's state bits: 11..14, 16, 24 and 28 only while their value is not
negative, 17, 22, 23, 30, 31, 46, 47 with their counter, 40 with its value, 18 with its
model record (Btl_EndHide); and the battle's state bit 1
================
*/
void Btl_ClearBoosts( btlUnit_t *unit )
{
    btlStates_t *state;

    state = &btlCtx->states;
    if ( Btl_TestBit( unit->stateBits, UST_SHIELD ) && unit->stateValues[UST_SHIELD] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_SHIELD );
    }
    if ( Btl_TestBit( unit->stateBits, UST_PROTECT ) && unit->stateValues[UST_PROTECT] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_PROTECT );
    }
    if ( Btl_TestBit( unit->stateBits, UST_HYPER ) && unit->stateValues[UST_HYPER] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_HYPER );
    }
    if ( Btl_TestBit( unit->stateBits, UST_QUICK ) && unit->stateValues[UST_QUICK] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_QUICK );
    }
    if ( Btl_TestBit( unit->stateBits, UST_AIR_SCREEN )
         && unit->stateValues[UST_AIR_SCREEN] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_AIR_SCREEN );
    }
    if ( Btl_TestBit( unit->stateBits, 13 ) && unit->stateValues[13] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, 13 );
    }
    // BUG: clears bit 13 again where the counter is bit 17's
    if ( Btl_TestBit( unit->stateBits, UST_SUCTION ) ) {
        unit->stateTimers[UST_SUCTION] = 0;
        Btl_ClearBit( unit, unit->stateBits, 13 );
    }
    if ( Btl_TestBit( unit->stateBits, UST_DARK_BLOW ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_DARK_BLOW );
    }
    if ( Btl_TestBit( unit->stateBits, UST_LIGHT_BLOW ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    }
    if ( Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        unit->stateTimers[UST_RAGE] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_RAGE );
    }
    if ( Btl_TestBit( unit->stateBits, UST_REFLECT ) ) {
        unit->stateTimers[UST_REFLECT] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_REFLECT );
    }
    if ( Btl_TestBit( unit->stateBits, UST_LIFE_GUARD ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_LIFE_GUARD );
    }
    if ( Btl_TestBit( unit->stateBits, UST_SOUL_GUARD ) ) {
        unit->stateTimers[UST_SOUL_GUARD] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_SOUL_GUARD );
    }
    if ( Btl_TestBit( unit->stateBits, UST_COUNTER_UP )
         && unit->stateValues[UST_COUNTER_UP] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_COUNTER_UP );
    }
    if ( Btl_TestBit( unit->stateBits, UST_BOMB ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_BOMB );
    }
    if ( Btl_TestBit( unit->stateBits, UST_LOCK_STATE ) ) {
        unit->stateTimers[UST_LOCK_STATE] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_LOCK_STATE );
    }
    if ( Btl_TestBit( unit->stateBits, UST_DUMMY_DOLL ) ) {
        unit->stateValues[UST_DUMMY_DOLL] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_DUMMY_DOLL );
    }
    if ( Btl_TestBit( unit->stateBits, UST_HIDE ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_HIDE );
        Btl_EndHide( unit, &btlObjs[unit->objId] );
    }
    if ( Btl_TestBit( state->bits, 1 ) ) {
        Btl_ClearBit( NULL, state->bits, 1 );
    }
    if ( Btl_TestBit( unit->stateBits, 46 ) ) {
        unit->stateTimers[46] = 0;
        Btl_ClearBit( unit, unit->stateBits, 46 );
    }
    if ( Btl_TestBit( unit->stateBits, 47 ) ) {
        unit->stateTimers[47] = 0;
        Btl_ClearBit( unit, unit->stateBits, 47 );
    }
}

/*
================
Spell_Dispell

spellFns handler: by the spellDefs chance of id, clears a set of the unit's states
(Btl_ClearBoosts) and starts Btl_ShowMessage effect 0x35; 1
================
*/
s32 Spell_Dispell( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( Btl_Chance( 100, spellDefs[id].chance ) ) {
        Btl_ClearBoosts( unit );
        Btl_ShowMessage( 0x35, group, slot, 0, 0, 0 );
        Btl_SetStateTint( ctx, unit );
    }
    return 1;
}

/*
================
Spell_Prison

spellFns handler: unless the unit's stats have flag 0x8000 or its abilities bit 25 is set, sets
its state bit 25 by the chance in the spellDefs entry of id, with the entry's counter; 1
================
*/
s32 Spell_Prison( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_TestBit( unit->abilities, ABIL_NO_PRISON )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_PRISON );
        unit->stateTimers[UST_PRISON] = e->timer;
    }
    return 1;
}

/*
================
Spell_Flash

spellFns handler: unless Btl_ResistsState refuses mode 7, sets state bit 7 of unit by the
chance in the spellDefs entry of id, then Btl_ResetPartyPose for its slot when it has a definition
and Btl_ShowMessage effect 0x45; 1
================
*/
s32 Spell_Flash( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !Btl_ResistsState( unit, UST_FLASH ) && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_FLASH );
        if ( unit->chr != NULL ) {
            Btl_ResetPartyPose( ctx, unit->slot );
        }
        Btl_ShowMessage( 0x45, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_Confusion

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 4,
sets its state bit 4 by the chance in the spellDefs entry of id, with the entry's counter, as
Spell_TryState does for mode 4; 1
================
*/
s32 Spell_Confusion( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_ResistsState( unit, UST_CONFUSION )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_CONFUSION );
        unit->stateTimers[UST_CONFUSION] = e->timer;
        if ( Btl_TestBit( unit->stateBits, UST_NULLIFY )
             || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
            Btl_ClearCmds( 0, unit->group, unit->slot );
        } else {
            Btl_SetRandomAttack( ctx, unit->cmds );
        }
        unit->defends = 0;
        Btl_CancelForce( 0, group, slot );
    }
    return 1;
}

/*
================
Spell_Silence

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 2,
sets its state bit 2 by the chance in the spellDefs entry of id and starts Btl_ShowMessage
effect 0x34; 1
================
*/
s32 Spell_Silence( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_ResistsState( unit, UST_SILENCE )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SILENCE );
        Btl_ShowMessage( 0x34, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_LifeGuard

spellFns handler: sets state bit 26 of the unit (Btl_SetBit); 1
================
*/
s32 Spell_LifeGuard( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_LIFE_GUARD );
    return 1;
}

/*
================
Spell_Hyper

spellFns handler: unless state bit 11 of unit is set, sets it, raises its value by the
spellDefs entry of id (to 100 at most), takes its counter from the entry and starts
Btl_ShowMessage effect 0x39; 1
================
*/
s32 Spell_Hyper( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !Btl_TestBit( unit->stateBits, UST_HYPER ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_HYPER );
        unit->stateValues[UST_HYPER] += e->power;
        if ( unit->stateValues[UST_HYPER] > 100 ) {
            unit->stateValues[UST_HYPER] = 100;
        }
        unit->stateTimers[UST_HYPER] = e->timer;
        Btl_ShowMessage( 0x39, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_CounterUp

spellFns handler: sets state bit 28 of unit and raises its value by the spellDefs entry of
id, to 100 at most; Btl_ShowMessage effect 0x3A shows the rise; 1
================
*/
s32 Spell_CounterUp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_COUNTER_UP );
    old = unit->stateValues[UST_COUNTER_UP];
    unit->stateValues[UST_COUNTER_UP] += e->power;
    if ( unit->stateValues[UST_COUNTER_UP] > 100 ) {
        unit->stateValues[UST_COUNTER_UP] = 100;
    }
    Btl_ShowMessage( 0x3A, arg2, arg3, unit->stateValues[UST_COUNTER_UP] - old, 0, 0 );
    return 1;
}

/*
================
Spell_AntiMagic

spellFns handler: sets the battle's state bit 2, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_AntiMagic( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;
    btlCtx_t *ctx;

    e = &spellDefs[id];
    ctx = btlCtx;
    Btl_SetBit( NULL, ctx->states.bits, BST_ANTI_MAGIC );
    ctx->states.timers[BST_ANTI_MAGIC] = e->timer;
    return 1;
}

/*
================
Spell_Bomb

spellFns handler: sets state bit 29 of the unit (Btl_SetBit); 1
================
*/
s32 Spell_Bomb( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_BOMB );
    return 1;
}

/*
================
Spell_SoulGuard

spellFns handler: sets state bit 30 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_SoulGuard( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_SOUL_GUARD );
    unit->stateTimers[UST_SOUL_GUARD] = e->timer;
    return 1;
}

/*
================
Spell_LockState

spellFns handler: sets state bit 31 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_LockState( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_LOCK_STATE );
    unit->stateTimers[UST_LOCK_STATE] = e->timer;
    return 1;
}

/*
================
Spell_DummyDoll

Sets UST_DUMMY_DOLL of unit, with unit->maxHp as its value
================
*/
s32 Spell_DummyDoll( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_DUMMY_DOLL );
    unit->stateValues[UST_DUMMY_DOLL] = unit->maxHp;
    return 1;
}

/*
================
Spell_Eraser

spellFns handler: unless the unit's stats have flag 0x8000, sets its state bit 42 and starts
Btl_ShowMessage effect 0x3E; 1
================
*/
s32 Spell_Eraser( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    if ( !( unit->def->flags & MONF_BOSS ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_ERASER );
        Btl_ShowMessage( 0x3E, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_LifeDrain

spellFns handler: gives unit a share of what the acting unit lacks of its maxHp (half of it
over group's unit count, plus 1, at most unit->hp), kept in both units' hitAmount; 1
================
*/
s32 Spell_LifeDrain( btlUnit_t *unit, s32 id, s32 group )
{
    btlCtx_t *ctx;
    btlGroup_t *grp;
    btlUnit_t *actor;
    s32 lack;
    s32 n;
    s32 share;

    ctx = btlCtx;
    grp = &ctx->groups.group[group];
    actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
    lack = actor->maxHp - actor->hp;
    n = lack / 2 / grp->count + 1;
    share = unit->hp;
    if ( n < share ) {
        share = n;
    }
    if ( actor->hp + actor->hitAmount + share > actor->maxHp ) {
        share = lack - actor->hitAmount;
    }
    unit->hitAmount = share;
    actor->hitAmount += share;
    return 1;
}

/*
================
Spell_Banish

spellFns handler: unless the unit is a MONF_BOSS, has ABIL_NO_BANISH or its state
bit 32 is set, sets state bit 32 by the chance in the spellDefs entry of id and quarters its
mp and hp (hp at least 1); 1
================
*/
s32 Spell_Banish( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_TestBit( unit->abilities, ABIL_NO_BANISH )
         && !Btl_TestBit( unit->stateBits, UST_BANISH ) && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_BANISH );
        unit->mp /= 4;
        unit->hp /= 4;
        if ( unit->hp <= 0 ) {
            unit->hp = 1;
        }
    }
    return 1;
}

/*
================
Spell_MpDrain

spellFns handler: takes from unit's mp a random share (10..30 over group's unit count,
plus 1, at most unit->mp) for the acting unit, up to what it lacks of its maxMp; 1
================
*/
s32 Spell_MpDrain( btlUnit_t *unit, s32 id, s32 group )
{
    btlCtx_t *ctx;
    btlGroup_t *grp;
    btlUnit_t *actor;
    s32 n;
    s32 share;

    ctx = btlCtx;
    grp = &ctx->groups.group[group];
    actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
    n = ( rand() % 21 + 10 ) / grp->count + 1;
    share = unit->mp;
    if ( n < share ) {
        share = n;
    }
    if ( actor->mp + actor->hitAmount + share > actor->maxMp ) {
        share = actor->maxMp - actor->mp - actor->hitAmount;
    }
    unit->hitAmount = share;
    Btl_ShowNum( BTLNUM_DAMAGE, unit->group, unit->slot );
    unit->mp -= unit->hitAmount;
    Btl_SaveMp( unit );
    unit->hitAmount = 0;
    actor->hitAmount += share;
    return 1;
}

/*
================
Spell_Attack

D_800C83xx handler: the unit's hitAmount from Btl_GetSpellAmount with flag 1; 1
================
*/
s32 Spell_Attack( btlUnit_t *unit )
{
    unit->hitAmount = Btl_GetSpellAmount( btlCtx, unit, 1 );
    return 1;
}

/*
================
Spell_TryState

Sets state bit mode of unit by the chance in the spellDefs entry of id (unless Btl_ResistsState
refuses it), with the follow-up of modes 3, 4 and 8; mode 9 fails while unit has state bit 30
or its abilities bit 11. Returns whether the bit is set
================
*/
s32 Spell_TryState( btlUnit_t *unit, s32 id, s32 mode )
{
    spellDef_t *e;
    btlCtx_t *ctx;
    u8 *bits;

    e = &spellDefs[id];
    ctx = btlCtx;
    if ( mode == UST_DOWN && ( Btl_TestBit( unit->stateBits, UST_SOUL_GUARD )
                               || Btl_TestBit( unit->abilities, 11 ) ) ) {
        return 0;
    }
    if ( Btl_Chance( 100, e->chance ) && !Btl_ResistsState( unit, mode ) ) {
        bits = unit->stateBits;
        Btl_SetBit( unit, bits, mode );
        switch ( mode ) {
        case UST_NULLIFY:
            unit->stateTimers[UST_NULLIFY] = -6;
            Btl_ClearCmds( 0, unit->group, unit->slot );
            Btl_CancelForce( 0, unit->group, unit->slot );
            Btl_ClearBit( unit, bits, 0x2B );
            break;
        case UST_CONFUSION:
            unit->stateTimers[UST_CONFUSION] = -4;
            if ( Btl_TestBit( bits, UST_NULLIFY ) || Btl_TestBit( bits, UST_SLEEP ) ) {
                Btl_ClearCmds( 0, unit->group, unit->slot );
            } else {
                Btl_SetRandomAttack( ctx, unit->cmds );
            }
            unit->defends = 0;
            Btl_CancelForce( 0, unit->group, unit->slot );
            break;
        case UST_SLEEP:
            unit->stateTimers[UST_SLEEP] = -3;
            Btl_ClearCmds( 0, unit->group, unit->slot );
            Btl_CancelForce( 0, unit->group, unit->slot );
            Btl_ClearBit( unit, bits, 0x2B );
            Btl_PlayAnim( ctx, unit->objId, -1, 1 );
            break;
        }
    }
    return Btl_TestBit( unit->stateBits, mode );
}

/*
================
Spell_Poison

spellFns handler: Spell_TryState with mode 0, then Btl_ResetPartyPose for the unit's slot when it
has a definition; 1
================
*/
s32 Spell_Poison( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Spell_TryState( unit, id, UST_POISON );
    if ( unit->chr != NULL ) {
        Btl_ResetPartyPose( ctx, unit->slot );
    }
    return 1;
}

/*
================
Spell_Nullify

spellFns handler: Spell_TryState with mode 3
================
*/
s32 Spell_Nullify( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_NULLIFY );
}

/*
================
Spell_SleepState

spellFns handler: Spell_TryState with mode 8
================
*/
s32 Spell_SleepState( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_SLEEP );
}

/*
================
Spell_ConfusionState

spellFns handler: Spell_TryState with mode 4
================
*/
s32 Spell_ConfusionState( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_CONFUSION );
}

/*
================
Spell_Amnesia

spellFns handler: Spell_TryState with mode 5
================
*/
s32 Spell_Amnesia( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_AMNESIA );
}

/*
================
Spell_Disease

spellFns handler: Spell_TryState with mode 1, then Btl_ResetPartyPose for the unit's slot when it
has a definition; 1
================
*/
s32 Spell_Disease( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Spell_TryState( unit, id, UST_DISEASE );
    if ( unit->chr != NULL ) {
        Btl_ResetPartyPose( ctx, unit->slot );
    }
    return 1;
}

/*
================
Spell_SilenceState

spellFns handler: Spell_TryState with mode 2
================
*/
s32 Spell_SilenceState( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_SILENCE );
}

/*
================
Spell_BadOmen

spellFns handler: Spell_TryState with mode 6
================
*/
s32 Spell_BadOmen( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_BAD_OMEN );
}

/*
================
Spell_Heavy

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; Btl_ShowMessage effect 0x32 shows the
drop; 1
================
*/
s32 Spell_Heavy( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_QUICK );
        old = unit->stateValues[UST_QUICK];
        unit->stateValues[UST_QUICK] -= e->power;
        if ( unit->stateValues[UST_QUICK] < -100 ) {
            unit->stateValues[UST_QUICK] = -100;
        }
        Btl_ShowMessage( 0x32, arg2, arg3, old - unit->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
Spell_DownState

Shaped as the spellFns handlers of a single state, for UST_DOWN, but in no table (nothing in the
binary refers to it): when Spell_TryState sets the state, Btl_SpellHitTargets shows it and
hitAmount takes all of the unit's hp, else -1 (invented name, R7)
================
*/
void Spell_DownState( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( Spell_TryState( unit, id, UST_DOWN ) ) {
        Btl_SpellHitTargets( ctx, group, slot );
        unit->hitAmount = unit->hp;
    } else {
        unit->hitAmount = -1;
    }
}

/*
================
Game_CastSpell

Uses entry menuState->skillId[2] from the menu with its spellFns handler (no unit, mode 4) on
the character in party slot menuState->target unless the entry's flags have bit 3 (target
-1); 0 when Game_CanCastSpell refuses it, -1 when the entry has no handler
================
*/
s32 Game_CastSpell( void )
{
    s32 id;
    s32 target;

    id = menuState->skillId[2];
    if ( !Game_CanCastSpell( id ) ) {
        return 0;
    }
    if ( Game_GetSpellTarget( id ) & TARGET_PARTY ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->target];
    }
    if ( spellFns[id] == NULL ) {
        return -1;
    }
    return spellFns[id]( NULL, id, 4, target );
}

/*
================
Btl_IsMagicBlocked

1 while the battle's state bit 2 is set, except for unit 2 with force at 1 in group 4: any unit
of another group counts, and in group 4 every other one
================
*/
s32 Btl_IsMagicBlocked( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 result;

    result = 0;
    if ( Btl_TestBit( ctx->states.bits, BST_ANTI_MAGIC ) ) {
        if ( ctx->group != GROUP_PARTY ) {
            result = 1;
        } else if ( unit->force != 1 || unit->slot != 2 ) {
            result = 1;
        }
    }
    return result;
}

/*
================
Btl_CastSpell

Runs the acting unit's entry command (its cmd) through the spellFns handlers: ids 6, 7 and 0x29
once, on the acting unit; the others on the target (group targetGroup, slot targetSlot), or on every
unit of the target groups when the slot is negative (every group in ctx->groups.ids when the group
is too). A target must be alive (hp) unless the id is 4, 0x24 or 0x47; a target with flag 0x40 only
shows the effect when Btl_AbsorbsSpell lets it through, which otherwise gives Spell_AbsorbMp instead
of the handler. Ids 0x33 and 0x3C then show what the acting unit gained. Nothing while
Btl_IsMagicBlocked holds the battle (1); else the last handler's result
================
*/
s32 Btl_CastSpell( btlCtx_t *ctx )
{
    btlUnit_t *actor;
    btlUnit_t *unit;
    s32 result;
    s32 group;
    s32 slot;
    s32 first;
    s32 end;
    s32 i;
    s32 k;
    s32 id;

    actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
    id = actor->cmd->action;
    if ( Btl_IsMagicBlocked( ctx, actor ) ) {
        return 1;
    }
    if ( id == 0x33 || id == 0x3C ) {
        actor->hitAmount = 0;
    }
    if ( id == 6 || id == 7 || id == 0x29 ) {
        result = spellFns[id]( actor, id, actor->cmd->targetGroup, actor->cmd->targetSlot );
    } else {
        if ( actor->cmd->targetSlot < 0 ) {
            if ( actor->cmd->targetGroup < 0 ) {
                first = 0;
                end = ctx->groups.count;
            } else {
                first = actor->cmd->targetGroup;
                end = first + 1;
            }
            for ( k = first; k < end; k++ ) {
                group = actor->cmd->targetGroup < 0 ? ctx->groups.ids[k] : actor->cmd->targetGroup;
                for ( i = 0; i < ctx->groups.group[group].count; i++ ) {
                    slot = ctx->groups.group[group].ids[i];
                    unit = &ctx->groups.group[group].unit[slot];
                    if ( unit->hp != 0 || id == 4 || id == 0x24 || id == 0x47 ) {
                        if ( !( unit->flags & 0x40 ) ) {
                            if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                                result = Spell_AbsorbMp( unit, id, group, slot );
                            } else {
                                result = spellFns[id]( unit, id, group, slot );
                            }
                        } else if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                            Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
                        }
                    }
                }
            }
        } else {
            slot = actor->cmd->targetSlot;
            group = actor->cmd->targetGroup;
            unit = &ctx->groups.group[group].unit[slot];
            if ( unit->hp != 0 || id == 4 || id == 0x24 || id == 0x47 ) {
                if ( !( unit->flags & 0x40 ) ) {
                    if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                        result = Spell_AbsorbMp( unit, id, group, slot );
                    } else {
                        result = spellFns[id]( unit, id, group, slot );
                    }
                } else if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                    Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
                }
            }
        }
        if ( id == 0x33 ) {
            Btl_ShowNum( BTLNUM_HEAL, actor->group, actor->slot );
            actor->hp += actor->hitAmount;
            actor->hitAmount = 0;
            Btl_SaveHp( actor );
            if ( actor->chr != NULL ) {
                Btl_ResetPartyPose( ctx, actor->slot );
            }
        }
        if ( id == 0x3C ) {
            Btl_ShowNum( BTLNUM_HEAL, actor->group, actor->slot );
            actor->mp += actor->hitAmount;
            actor->hitAmount = 0;
            Btl_SaveMp( actor );
        }
    }
    Btl_RefreshUnits( 1 );
    // BUG: result is unset when no handler ran; every caller drops it
    return result;
}

/*
================
Spell_AbsorbMp

spellFns handler: raises unit's mp by the spellDefs entry of id, to its maxMp at most;
Btl_ShowNum BTLNUM_HEAL shows the rise (hitAmount for the call), then Btl_SaveMp and
Btl_ClearObjLight on its btlObjs record; 1
================
*/
s32 Spell_AbsorbMp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    old = unit->mp;
    unit->mp += e->cost;     // the cost byte doubles as the MP it gives
    if ( unit->mp > unit->maxMp ) {
        unit->mp = unit->maxMp;
    }
    unit->hitAmount = unit->mp - old;
    Btl_ShowNum( BTLNUM_HEAL, arg2, arg3 );
    unit->hitAmount = 0;
    Btl_SaveMp( unit );
    Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
    return 1;
}
