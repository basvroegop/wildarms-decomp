// menu_list.c -- the list the item, skill and equipment windows show, and the text colours of a
// character's values
// Starts at file offset 0x34C9C of WILDARMS.EXE; split from fld_script.c (formerly 33EE8.c) in lane
// 136. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

/* ===== Menus: the item windows' list and the text colours ===== */

/* The list the item, skill and equipment windows show (menuListIds with its counts menuListCounts),
   filled from the character's ARMs, Fast Draws or spells or from the item list */

/*
================
Menu_SetAutoBattleListLen

Sets the list length menuListLen to 6, the settings of Auto Battle each member has
(autoBattleHelp); slot, the member's, is not read. The Force window calls it too, with four Forces
to show (invented name, R7: from the length and the callers)
================
*/
void Menu_SetAutoBattleListLen( s32 slot )
{
    menuListLen = 6;
}

/*
================
Menu_DrawCharName

Draws the name of the character in party slot slot, coloured by its state
================
*/
void Menu_DrawCharName( s32 slot )
{
    s32 id;

    id = gameState.party.ids[slot];
    Menu_DrawText( charNames[id], 0, 500, 12, 0, Menu_CharColour( &gameState.chars[id] ) | 0x300 );
}

/*
================
Menu_FillSkillList

Fills the list the item windows show with the list of the character in party slot: character
0's eight arms records, character 1's sixteen fastDraws records or character 2's 64 spells
entries (counts from spellDefs), then 0xFF up to 64; moves win's cursor and first row back
into it. R36: an implicit-int definition that falls off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: menu_skill's Menu_SkillWinOpen schedules its
// Menu_GetSkillWinChar call and the scale stores only as GCC does when a later callee returns a
// value (exact in US and EU only then). guess: this callee (decision T); func_8005C054 or
// Menu_OpenWindow as s32 gives the same bytes everywhere. Chosen because it builds the list and
// its count menuListLen, which its callers read, the most likely of the three to have returned one
s32 Menu_FillSkillList( menuWindow_t *win, s32 slot )
{
    s32 i;

    menuListLen = 0;
    switch ( gameState.party.ids[slot] ) {
    case CHAR_RUDY:
        for ( i = 0; i < 8; i++ ) {
            menuListIds[i] = gameState.arms[i].id;
            menuListCounts[i] = gameState.arms[i].bullets;
            menuListLen++;
        }
        break;
    case CHAR_JACK:
        for ( i = 0; i < 16; i++ ) {
            menuListIds[i] = gameState.fastDraws[i].id;
            menuListCounts[i] = gameState.fastDraws[i].cost;
            menuListLen++;
        }
        break;
    case CHAR_CECILIA:
        for ( i = 0; i < 64; i++ ) {
            menuListIds[i] = gameState.spells[i];
            menuListCounts[i] = spellDefs[gameState.spells[i]].cost;
            menuListLen++;
        }
        break;
    }
    // BUG: i is not set for any other character id
    for ( ; i < 64; i++ ) {
        menuListIds[i] = 0xFF;
    }
    while ( menuListLen <= win->cursor[0] ) {
        win->cursor[0]--;
        if ( win->top != 0 ) {
            win->top--;
        }
    }
}

/*
================
Menu_FillItemList

Copies the entry list gameState.items and its counts into the list the item windows show;
win is not read
================
*/
void Menu_FillItemList( menuWindow_t *win )
{
    s32 i;

    menuListLen = 0;
    for ( i = 0; i < 0x100; i++ ) {
        menuListIds[i] = gameState.items[i];
        menuListCounts[i] = gameState.itemCounts[i];
        menuListLen++;
    }
}

/*
================
Menu_FillEquipList

Fills the list the item windows show with the entries of gameState.items that character ch
can put in slot (Game_CanEquip), plus one empty row, and moves win's cursor and first row
back into it
================
*/
void Menu_FillEquipList( menuWindow_t *win, s32 ch, s32 slot )
{
    s32 i;

    menuListLen = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 && Game_CanEquip( ch, slot, i ) ) {
            menuListIds[menuListLen] = i;
            menuListCounts[menuListLen] = gameState.itemCounts[i];
            menuListLen++;
        }
    }
    for ( i = menuListLen; i < 0x100; i++ ) {
        menuListCounts[i] = 0;
    }
    if ( menuListLen < 0x100 ) {
        menuListLen++;
    }
    while ( menuListLen <= win->cursor[0] ) {
        win->cursor[0]--;
        if ( win->top != 0 ) {
            win->top--;
        }
    }
}

/*
================
Menu_FillHeldItems

Copies the entries of gameState.items that are held (count not 0) and their counts into the
list the item windows show
================
*/
void Menu_FillHeldItems( void )
{
    s32 i;

    menuListLen = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 ) {
            menuListIds[menuListLen] = gameState.items[i];
            menuListCounts[menuListLen] = gameState.itemCounts[i];
            menuListLen++;
        }
    }
}

/*
================
Menu_StoreItemList

Copies the item windows' list back into gameState.items and its counts, clearing the counts
past its end
================
*/
void Menu_StoreItemList( void )
{
    s32 i;

    for ( i = 0; i < menuListLen; i++ ) {
        gameState.items[i] = menuListIds[i];
        gameState.itemCounts[i] = menuListCounts[i];
    }
    for ( i = menuListLen; i < 0x100; i++ ) {
        gameState.itemCounts[i] = 0;
        menuListCounts[i] = 0;
    }
}

/*
================
Menu_SortItems

Sorts the item windows' list (and its counts) by the entries' sortKey
================
*/
void Menu_SortItems( void )
{
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 n;
    s32 m;

    for ( i = 0; i < menuListLen - 1; i++ ) {
        for ( j = i + 1; j < menuListLen; j++ ) {
            a = menuListIds[i];
            b = menuListIds[j];
            if ( itemDefs[a].sortKey > itemDefs[b].sortKey ) {
                menuListIds[i] = b;
                menuListIds[j] = a;
                n = menuListCounts[i];
                m = menuListCounts[j];
                menuListCounts[i] = m;
                menuListCounts[j] = n;
            }
        }
    }
}

/*
================
Game_GetCharLook

Returns the look of character n, the index of their face and their sprites: n, but 3 for Cecilia
while script variable 19 is 0
================
*/
s32 Game_GetCharLook( s32 n )
{
    if ( n == CHAR_CECILIA && scriptBlock.vars[19].n == 0 ) {
        n = 3;
    }
    return n;
}

/*
================
Menu_WarnColour

Text colour of a value out of max: 2 at or below a tenth of max or when status is set, else 0
================
*/
s32 Menu_WarnColour( s32 value, s32 max, s32 status )
{
    if ( value <= max / 10 ) {
        return 2;
    }
    return ( status != 0 ) << 1;
}

/*
================
Menu_CharColour

Text colour for ch: 3, or textColour when its autoBattle plan is 0 ("Manual")
================
*/
s32 Menu_CharColour( gameChar_t *ch )
{
    s32 colour;

    colour = 3;
    if ( ch->autoBattle == 0 ) {
        colour = textColour;
    }
    return colour;
}

/*
================
Menu_ValueColour

Text colour of value out of max: 6 at 0, 5 at max, 2 at or below a tenth of max, else the
text colour
================
*/
s32 Menu_ValueColour( s32 value, s32 max )
{
    if ( value == 0 ) {
        return 6;
    }
    if ( value == max ) {
        return 5;
    }
    if ( value > max / 10 ) {
        return textColour;
    }
    return 2;
}
