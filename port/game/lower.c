// lower.c -- what the second screen shows of the game (port/sys/lower.c), read out of the console's memory: who is in the party and in the battle,
// whom the player points at, and where a battle has its menu
//
// Everything here only reads.
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_menu.h"
#include "main/btl_monsterwin.h"
#include "main/btl_unit.h"
#include "main/menu_main.h"
#include "sides.h"
#include "words.h"
#include "../include/lower.h"
#include "../include/option.h"
#include "../psyq/wide.h"

#define NUMBERS         50              // sprites for them in one picture
#define ONE_GROUP       0x800           // a flag of the window with the monsters: the cursor goes from group to group
#define PICKS_TARGET    802             // its modes, and those of the party's (btl_monsterwin.c, btl_partywin.c)
#define PICKS_MEMBER    900
#define HAS_MEMBER      901
#define PICKS_ALLY      902
#define PLANS           6

lowerScene_t Lower_Scene( void )
{
    return runFlags & RUNF_BATTLE ? LOWER_BATTLE : runFlags & ( RUNF_MENU | RUNF_SCREEN ) ? LOWER_MENU : LOWER_FIELD;
}

// The window, when it is there and the player can see it.
static const menuWindow_t *ShownWindow( s32 which )
{
    const menuWindow_t *win = &battleMenuWindows[which];

    return ( win->flags & WINF_SHOWN ) && win->panel.state == PANEL_OPEN ? win : NULL;
}

static s32 IsInBattle( void )
{
    return ( runFlags & RUNF_BATTLE ) != 0 && btlLoadState == -1;
}

static s32 HasMenu( void )
{
    return IsInBattle() && ( runFlags & RUNF_MENU ) && !( runFlags & RUNF_NO_WINDOWS );
}

// The game's lists of a battle begin with who stands furthest to the right while the player chooses, and a cursor over the figures goes on in the list with the
// left button (Menu_MoveCursor, RUNF_TARGET_KEYS). So the cards stand in the other order: the mark on them goes to the same side as the arrow above.
static void TurnRound( void *list, s32 count, s32 size )
{
    u8  *first = list, *last = first + ( count - 1 ) * size, t;
    s32 i;

    for ( ; first < last; first += size, last -= size ) {
        for ( i = 0; i < size; i++ ) {
            t = first[i];
            first[i] = last[i];
            last[i] = t;
        }
    }
}

/* ===== The party ===== */

static s32 IsMemberPointedAt( s32 place )
{
    const menuWindow_t *win = HasMenu() ? ShownWindow( BTLWIN_PARTY ) : NULL;

    if ( win == NULL || ( win->mode != PICKS_MEMBER && win->mode != HAS_MEMBER && win->mode != PICKS_ALLY ) ) {
        return 0;
    }
    return ( win->mode != HAS_MEMBER && ( win->flags & WINF_SELECT_ALL ) ) || win->cursor[win->mode == PICKS_ALLY] == place;
}

void Lower_PutMember( lowerMember_t *to, int who )
{
    const gameChar_t *ch = &gameState.chars[who];

    strncpy( to->name, charNames[who], LOWER_NAME - 1 );
    to->who = who;
    to->look = Game_GetCharLook( who );
    to->hp = ch->hp;
    to->maxHp = ch->maxHp;
    to->mp = ch->mp;
    to->maxMp = ch->maxMp;
    to->states = ch->states << 1;
    to->level = ch->level + 1;
    if ( ch->states == 0 ) {
        strncpy( to->plan, Words_Shown( autoBattleNames[who * PLANS + ch->autoBattle] ), LOWER_NAME - 1 );
    }
}

int Lower_ReadParty( lowerMember_t to[PARTY_MOST] )
{
    s32 isAny = 0, count, i;

    memset( to, 0, PARTY_MOST * sizeof( *to ) );
    for ( i = 0; i < partySize && i < PARTY_MOST; i++ ) {
        s32 id = ( IsInBattle() ? &partyList : &gameState.party )->ids[i];

        if ( id < 0 || id > CHAR_CECILIA ) {
            break;
        }
        Lower_PutMember( &to[i], id );
        to[i].place = i;
        if ( IsInBattle() ) {
            const btlUnit_t *unit = &btlCtx->groups.group[GROUP_PARTY].unit[id];

            to[i].force = unit->gauge;
            to[i].forceLevel = unit->forceLevel;
            to[i].states = unit->stateBits[0] << 1 | unit->stateBits[1] >> 7;       // as Btl_DrawPartyStatus has them
            to[i].isChoosing = HasMenu() && ShownWindow( MENU_STATUS ) && menuState != NULL && menuState->slot == i;
            to[i].isPointedAt = IsMemberPointedAt( i );
            isAny |= to[i].isPointedAt;
        }
    }
    count = i;
    if ( IsInBattle() ) {
        TurnRound( to, count, sizeof( *to ) );
    }
    for ( i = 0; i < count && isAny; i++ ) {
        to[i].isChoosing = 0;           // one mark among them
    }
    return count;
}

/* ===== The monsters ===== */

// group and member as the window counts them: their places among those that are left.
static s32 IsMonsterPointedAt( s32 group, s32 member )
{
    const menuWindow_t *win = HasMenu() ? ShownWindow( BTLWIN_MONSTERS ) : NULL;

    if ( win == NULL || win->mode != PICKS_TARGET ) {
        return 0;
    }
    if ( win->flags & WINF_SELECT_ALL ) {
        return 1;
    }
    if ( win->flags & ONE_GROUP ) {
        return win->cursor[1] == group;
    }
    return monsterWinGroups[win->cursor[1]] == group && monsterWinSlots[win->cursor[1]] == member;
}

// Where it is in the list that the cursor goes through.
static s32 PlaceOf( s32 group, s32 member )
{
    const menuWindow_t  *win = HasMenu() ? ShownWindow( BTLWIN_MONSTERS ) : NULL;
    s32                 i;

    if ( win == NULL || win->mode != PICKS_TARGET ) {
        return -1;
    }
    if ( win->flags & ONE_GROUP ) {
        return group;
    }
    for ( i = 0; i < monsterWinCount; i++ ) {
        if ( monsterWinGroups[i] == group && monsterWinSlots[i] == member ) {
            return i;
        }
    }
    return -1;
}

int Lower_ReadMonsters( lowerMonster_t to[LOWER_MONSTERS] )
{
    const btlGroups_t   *groups;
    s32                 count = 0, i, j;

    memset( to, 0, LOWER_MONSTERS * sizeof( *to ) );
    if ( !IsInBattle() ) {
        return 0;
    }
    groups = &btlCtx->groups;
    for ( i = 0; i < groups->count; i++ ) {
        const btlGroup_t *group = &groups->group[groups->ids[i]];

        for ( j = 0; j < group->count && count < LOWER_MONSTERS; j++ ) {
            const btlUnit_t *unit = &group->unit[group->ids[j]];

            if ( unit->handler == UNITH_DOWN && unit->step > 0 ) {
                continue;               // it falls, as in enemies.c
            }
            strncpy( to[count].name, monsterNames[unit->def->name], LOWER_NAME - 1 );
            to[count].figure = unit->objId;
            to[count].place = PlaceOf( i, j );
            to[count++].isPointedAt = IsMonsterPointedAt( i, j );
        }
    }
    TurnRound( to, count, sizeof( *to ) );
    return count;
}

/* ===== The ring and the windows ===== */

static s32 IsIn( const void *p, const void *from, u32 size )
{
    return (u32)p - (u32)from < size;
}

static s32 IsOfBattle( const menuPanel_t *panel )
{
    return IsIn( panel, battleMenuWindows, 11 * sizeof( menuWindow_t ) );
}

// One of the three that the second screen has in a way of its own.
static s32 IsOwn( const menuPanel_t *panel )
{
    s32 which = (const menuWindow_t *)panel - battleMenuWindows;

    return which == BTLWIN_PARTY || which == BTLWIN_MONSTERS || which == MENU_STATUS;
}

static void Widen( cover_t *around, s32 *any, s32 x, s32 y, s32 w, s32 h )
{
    if ( w <= 0 || h <= 0 || x >= PICTURE_W || y >= PICTURE_H || x + w <= 0 || y + h <= 0 ) {
        return;                         // the game puts a window that is not wanted now beside the picture
    }
    around->x0 = *any && around->x0 < x ? around->x0 : x;
    around->y0 = *any && around->y0 < y ? around->y0 : y;
    around->x1 = *any && around->x1 > x + w ? around->x1 : x + w;
    around->y1 = *any && around->y1 > y + h ? around->y1 : y + h;
    *any = 1;
}

int Lower_ReadMenu( cover_t *around, cover_t *help )
{
    s32 any = 0, isHelp = 0, i;

    memset( help, 0, sizeof( *help ) );
    if ( !HasMenu() || !( lowerTakes & TAKES_BATTLE ) ) {
        return 0;
    }
    for ( i = 0; i < windowCount; i++ ) {
        const menuPanel_t *panel = &windowList[i]->panel;

        if ( ( windowList[i]->flags & WINF_SHOWN ) && panel->state != PANEL_CLOSED && IsOfBattle( panel ) && !IsOwn( panel ) ) {
            // the sign for more pages stands a little over the edge
            Widen( around, &any, gameSettings.screenX + panel->rect.x - 6, gameSettings.screenY + panel->rect.y, panel->rect.w + 12, panel->rect.h );
        }
    }
    for ( i = 0; i < spriteCount; i++ ) {
        const menuSprite_t *sprite = spriteList[i];

        if ( sprite && ( sprite->flags & SPRF_SHOWN ) && !( sprite->flags & SPRF_NO_ICON ) ) {     // as large as it gets
            Widen( around, &any, gameSettings.screenX + sprite->x - 2, gameSettings.screenY + sprite->y - 2, 20, 20 );
        }
    }
    if ( any && menuHelp != NULL && menuHelp->panel.state != PANEL_CLOSED && menuHelp->panel.state != 0 ) {
        const RECT *rect = &menuHelp->panel.rect;

        Widen( help, &isHelp, gameSettings.screenX + rect->x, gameSettings.screenY + rect->y, rect->w, rect->h );
    }
    return any;
}

// The numbers of the hits come behind the two boxes in the same entry of the list, without a note of their own (Btl_DrawNums): they stay at the figures.
static s32 IsNumber( const unsigned long *word )
{
    return IsIn( word, btlNumPrims[0], NUMBERS * sizeof( POLY_FT4 ) ) || IsIn( word, btlNumPrims[1], NUMBERS * sizeof( POLY_FT4 ) );
}

int Lower_IsBattles( const unsigned long *word )
{
    const menuPanel_t *panel;

    if ( !IsInBattle() || ( runFlags & RUNF_WIPE ) ) {
        return 0;
    }
    if ( IsIn( word, battleMenuSpritePrims, sizeof( battleMenuSpritePrims ) ) ) {
        return 1;
    }
    panel = Windows_PanelOf( word );
    return panel != NULL && ( IsOfBattle( panel ) || Windows_IsHelp( panel )
                              || ( panel == &btlStatusBox.panel && !IsNumber( word ) ) );
}

int Lower_IsMenus( const unsigned long *word )
{
    const menuPanel_t *panel = Windows_PanelOf( word );

    return Lower_IsBattles( word ) && panel != &btlStatusBox.panel && !( panel != NULL && IsOfBattle( panel ) && IsOwn( panel ) && !IsIn( word, battleMenuSpritePrims, sizeof( battleMenuSpritePrims ) ) );
}

// The main menu, the party menu and their line of help. Not in every state of theirs is there something below; but then they have just opened or are about to
// close, and are not to be above for that one picture either.
static s32 IsOfField( const unsigned long *word )
{
    const menuPanel_t *panel;

    if ( runFlags & RUNF_BATTLE ) {
        return 0;
    }
    if ( IsIn( word, mainMenuSpritePrims, 6 * sizeof( menuSpritePrims_t ) ) || MainMenu_HasDrawn( word ) ) {
        return 1;
    }
    panel = Windows_PanelOf( word );
    if ( panel == NULL ) {
        return 0;
    }
    if ( Windows_IsHelp( panel ) ) {
        return !( runFlags & RUNF_SCREEN ) && LowerMain_Kind() != MAIN_ABOVE;
    }
    return IsIn( panel, mainMenuWindows, ( MAINWIN_OPTION_PAGE + 1 ) * sizeof( menuWindow_t ) ) && !LowerMain_IsAbove( (const menuWindow_t *)panel - mainMenuWindows );
}

int Lower_IsTaken( const unsigned long *word )
{
    return ( ( lowerTakes & TAKES_BATTLE ) && Lower_IsBattles( word ) ) || ( ( lowerTakes & TAKES_MENU ) && IsOfField( word ) );
}
