// lowermain.c -- what the main menu and the party menu show, for the pages that the second screen makes of them (port/sys/lowermain.c): the icons, the party,
// who gets an item or a spell, somebody's status, and everybody's tools. What else opens there is a list (lowerlist.c)
//
// Everything here only reads. The numbers and words are those that the game's own windows show (Menu_PartyWinDraw, Menu_StatusWinDraw, Menu_ToolsWinDraw); these go on being
// drawn meanwhile, only not put on the screen, and what they count for themselves is taken as it is (statTotals).
//
// Three pages of the game's Options stay above, for there one has to see the picture that they change, or its developers' list of maps: IsAbove.
#include "common.h"
#include "main/main.h"
#include "main/menu_main.h"
#include "main/menu_optionpage.h"
#include "main/menu_party.h"
#include "main/menu_status.h"
#include "main/menu_tools.h"
#include "../include/lower.h"
#include "../include/mapview.h"
#include "../include/option.h"
#include "words.h"

#define PICKS_MEMBER    900                     // modes of the window with the party (menu_party.c)
#define PICKS_TARGET    902
#define MAIN_WINDOWS    9                       // the others are the party menu's, and the pages of the Options
#define OWN_FIRST       5                       // the port's two icons are before the last one of the game (mainmenu.c),
#define OWN_END         7
#define SETTINGS        8                       // and its settings behind it
#define ICONS_PAGE      832                     // the sheets of the small pictures in video memory
#define WORDS_PAGE      896
#define NO_TOOL         0xFF
#define NOT_LEADER      0x1F4                   // flags of the game: + who, and everybody can be chosen, not only the party
#define ANYBODY         0x1F7
#define FRAMES_MINUTE   3600

extern int snprintf( char *text, unsigned size, const char *format, ... );

/* ===== Which window ===== */

int LowerMain_IsAbove( int window )
{
    s32 page = mainMenuWindows[MAINWIN_OPTION_PAGE].mode;

    if ( sysFlags & SYSF_DEBUG ) {
        return window == MENU_OPTIONS || window == MAINWIN_OPTION_PAGE;
    }
    return window == MAINWIN_OPTION_PAGE && page != OPTION_MVS && page != OPTION_SOUND && page != OPTION_CURSOR && page != OPTION_TELEPORT;
}

// The one that asks now; -1: none does.
static s32 Focus( void )
{
    s32 i;

    for ( i = 0; i <= MAINWIN_OPTION_PAGE; i++ ) {
        const menuWindow_t *win = &mainMenuWindows[i];

        if ( ( win->flags & WINF_FOCUS ) && ( win->flags & WINF_SHOWN ) && win->panel.state == PANEL_OPEN ) {
            return i;
        }
    }
    return -1;
}

// A whole screen that was opened from the main menu, which itself may have closed: for the buttons, the icons and the windows, the Magic Map, and "Load".
static s32 IsScreen( void )
{
    if ( !( runFlags & RUNF_SCREEN ) || ( runFlags & RUNF_BATTLE ) || screenDepth < 1 ) {
        return 0;
    }
    return mainMenuRing.state != 0 || screenStack[1] == MSCREEN_MAGIC_MAP || ( screenStack[1] == MSCREEN_CARD_SAVE && saveScreenMode == SAVEMODE_LOAD );
}

lowerMainKind_t LowerMain_Kind( void )
{
    s32 which;

    if ( ( lowerTakes & TAKES_MENU ) && IsScreen() ) {
        return MAIN_ABOVE;
    }
    switch ( LowerMenu_Now() ) {
    case MENU_OF_PARTY:
        return MAIN_TOOLS;
    case MENU_OF_FIELD:
        break;
    default:
        return MAIN_NONE;
    }
    if ( mainMenuRing.state == 1 ) {
        return MAIN_ICONS;
    }
    which = Focus();
    if ( which < 0 ) {
        return MAIN_WAITS;
    }
    if ( which == MAINWIN_PARTY ) {
        return mainMenuWindows[which].mode == PICKS_MEMBER ? MAIN_MEMBER : mainMenuWindows[which].mode == PICKS_TARGET ? MAIN_TARGET : MAIN_WAITS;
    }
    return LowerMain_IsAbove( which ) ? MAIN_ABOVE : which == MENU_STATUS ? MAIN_STATUS : MAIN_LIST;
}

/* ===== Words and small pictures ===== */

static lowerSprite_t Word( s32 u, s32 v, s32 w )
{
    lowerSprite_t word = { WORDS_PAGE, u, v, w, 8, 960, 263 };

    return word;
}

static lowerSprite_t Small( s32 number, s32 palette )
{
    lowerSprite_t icon = { ICONS_PAGE, number % 20 * 12, number / 20 * 12, 12, 12, palette * 16, 499 };

    return icon;
}

static lowerSprite_t Tool( s32 id )
{
    lowerSprite_t none = { 0 }, tool = { WORDS_PAGE, id * 16, 104, 16, 16, 1008, 256 + id };

    return id == NO_TOOL ? none : tool;
}

static void Copy( char *to, const char *text, s32 size )
{
    s32 end;

    strncpy( to, text, size - 1 );
    to[size - 1] = 0;
    for ( end = strlen( to ); end > 0 && to[end - 1] == ' '; end-- ) {
        to[end - 1] = 0;
    }
}

// "Item: Use item", with a colour before each of the two.
static void Split( const char *caption, char name[LOWER_NAME], char help[LOWER_HELP] )
{
    s32 at = 0, isHelp = 0;

    name[0] = 0;
    if ( help ) {
        help[0] = 0;
    }
    for ( caption = Words_Shown( caption ); *caption; caption++ ) {
        if ( *caption == 0x11 && caption[1] ) {
            caption++;
        } else if ( !isHelp && *caption == ':' ) {
            isHelp = 1;
            at = 0;
        } else if ( ( isHelp || at < LOWER_NAME - 1 ) && ( !isHelp || ( help && at < LOWER_HELP - 1 && ( at || *caption != ' ' ) ) ) ) {
            ( isHelp ? help : name )[at++] = *caption;
            ( isHelp ? help : name )[at] = 0;
        }
    }
}

/* ===== The icons ===== */

static void PutIcon( s32 place, lowerIcon_t *to, char help[LOWER_HELP] )
{
    static const lowerSprite_t  settings = { ICONS_PAGE, 3 * 12, 13 * 12, 12, 12, 16, 499 };
    const char                  *caption = MainMenu_ReadOwn( place, to );

    if ( caption == NULL && place != SETTINGS ) {
        const menuIconDesc_t    *icon = &mainMenuIcons[place < OWN_FIRST ? place : place - ( OWN_END - OWN_FIRST )];
        lowerSprite_t           sprite = { WORDS_PAGE, icon->tex[0], icon->tex[1], 16, 16, icon->tex[2], icon->tex[3] };

        to->side = 16;
        to->pieces[0].sprite = sprite;
        caption = menuCaptions[icon->help];
    } else if ( caption == NULL ) {
        to->side = 12;
        to->pieces[0].sprite = settings;
        caption = "Settings: All that the port adds";
    }
    Split( caption, to->name, help );
}

/* ===== The party ===== */

static void PutTitle( lowerMain_t *to, const menuWindow_t *win )
{
    static const char *const    questions[] = { [MENU_SKILL] = "Whose skills?", [MENU_EQUIP] = "Whose equipment?", [MENU_AUTO_BATTLE] = "Whose plan?", [MENU_STATUS] = "Whose status?" };
    s32                         slot = mainMenuState.itemSlot, id;
    char                        what[LOWER_NAME];

    if ( to->kind == MAIN_MEMBER ) {
        Copy( to->title, win->menu <= MENU_STATUS && questions[win->menu] ? questions[win->menu] : "Who?", LOWER_HELP );
    } else if ( win->menu == MENU_ITEM ) {
        id = gameState.items[slot];
        Copy( what, gameState.itemCounts[slot] ? Words_Shown( itemNames[id]->name ) : "", LOWER_NAME );
        snprintf( to->title, LOWER_HELP, "%s: %s", what, to->isAll ? "for everybody" : "for whom?" );
        snprintf( to->help, LOWER_HELP, "%d left", (int)gameState.itemCounts[slot] );
        if ( gameState.itemCounts[slot] ) {
            to->gift = Small( id, itemNames[id]->palette );
            LowerList_CopyHelp( to->about, itemHelp[id] );
        }
    } else {
        id = mainMenuState.skillId[CHAR_CECILIA];
        Copy( what, id >= 0 && id < 0xFF ? Words_Shown( skillNameTables[CHAR_CECILIA][id] + 1 ) : "", LOWER_NAME );
        snprintf( to->title, LOWER_HELP, "%s: %s", what, to->isAll ? "for everybody" : "for whom?" );
        snprintf( to->help, LOWER_HELP, "It costs %d MP", id >= 0 && id < 0xFF ? (int)Game_GetSpellDef( id )->cost : 0 );
        if ( id >= 0 && id < 0xFF ) {
            to->gift = id >> 4 & 1 ? Small( 0x107, 11 ) : Small( 0x106, 1 );
            LowerList_CopyHelp( to->about, skillHelpTables[CHAR_CECILIA][id] );
        }
    }
}

// What an apple or a flower can raise. The game has just counted it for its own window.
static void PutNotes( lowerMain_t *to )
{
    s32 item = gameState.itemCounts[mainMenuState.itemSlot] ? gameState.items[mainMenuState.itemSlot] : -1, i;

    if ( item == ITEM_SMALL_FLOWER ) {
        to->notes.notes[0].label = Word( 56, 0, 24 );
        to->notes.notes[0].isBetter = statTotals[0][STAT_LUCK] < 4;
        Copy( to->notes.notes[0].text, conditionNames[statTotals[0][STAT_LUCK]], 7 );
        to->notes.count = 1;
    } else if ( item >= ITEM_POWER_APPLE && item < ITEM_POWER_APPLE + 4 ) {
        for ( i = 0; i < 4; i++ ) {
            to->notes.notes[i].label = Word( 112, i * 8 + 8, 24 );
            to->notes.notes[i].isBetter = i == item - ITEM_POWER_APPLE && statTotals[0][i] < 999;
            snprintf( to->notes.notes[i].text, LOWER_NAME, "%d", (int)statTotals[0][i] );
        }
        to->notes.count = 4;
    }
}

void LowerMain_Read( lowerMain_t *to )
{
    const menuWindow_t  *win = &mainMenuWindows[MAINWIN_PARTY];
    const gameChar_t    *leader = &gameState.chars[gameState.party.ids[0]];
    s32                 minutes = gameState.playTime / FRAMES_MINUTE, i;

    memset( to, 0, sizeof( *to ) );
    to->kind = LowerMain_Kind();
    to->count = Lower_ReadParty( to->party );
    to->chosen = MainMenu_Place();
    for ( i = 0; i < LOWER_ICONS; i++ ) {
        PutIcon( i, &to->icons[i], i == to->chosen ? to->help : NULL );
    }
    Copy( to->place, MapView_PlaceName( gameState.map ), LOWER_NAME );
    snprintf( to->time, sizeof( to->time ), "%d:%02d", (int)minutes / 60, (int)minutes % 60 );
    snprintf( to->gella, sizeof( to->gella ), "%d", (int)gameState.gella );
    to->tool = Tool( leader->tools[leader->tool] );
    if ( to->kind == MAIN_MEMBER || to->kind == MAIN_TARGET ) {
        to->isAll = ( win->flags & WINF_SELECT_ALL ) != 0;
        to->help[0] = 0;
        PutTitle( to, win );
        for ( i = 0; i < to->count; i++ ) {
            to->party[i].isPointedAt = to->isAll || win->cursor[to->kind == MAIN_TARGET] == i;
            to->party[i].isChoosing = to->kind == MAIN_TARGET && win->menu != MENU_ITEM && mainMenuState.slot == i;
        }
        if ( to->kind == MAIN_TARGET && win->menu == MENU_ITEM ) {
            PutNotes( to );
        }
    }
}

/* ===== The status ===== */

void LowerMain_ReadStatus( lowerStatus_t *to )
{
    s32                 id = gameState.party.ids[mainMenuState.slot], i, tool;
    const gameChar_t    *ch = &gameState.chars[id];

    memset( to, 0, sizeof( *to ) );
    Lower_PutMember( &to->who, id );
    Copy( to->job, Words_Shown( classNames[id] ), LOWER_NAME );
    for ( i = 0; i < EQUIP_SLOTS; i++ ) {
        LowerList_PutEquipped( id, i, &to->equip[i] );
    }
    LowerList_PutStats( &to->stats, 0 );
    snprintf( to->exp, sizeof( to->exp ), "%d", (int)ch->exp );
    if ( ch->level == levelCap ) {
        Copy( to->next, noneTexts[0], sizeof( to->next ) );
    } else {
        snprintf( to->next, sizeof( to->next ), "%d", (int)( charLevels[id][ch->level + 1].exp - ch->exp ) );
    }
    tool = ch->tools[ch->tool];
    to->tool = Tool( tool );
    Copy( to->toolName, tool != NO_TOOL ? Words_Shown( toolNames[tool] ) : "", LOWER_NAME );
}

/* ===== The tools ===== */

void LowerMain_ReadTools( lowerTools_t *to )
{
    s32 isAnybody = ( partyMenuRing.sound & 0xFF ) != 0 || Game_TestFlag( ANYBODY ) != 0, i, k;

    memset( to, 0, sizeof( *to ) );
    to->count = isAnybody ? PARTY_MOST : partySize;
    to->chosen = partyMenuRing.icon;
    for ( i = 0; i < to->count; i++ ) {
        const menuWindow_t  *win = &mainMenuWindows[MAINWIN_TOOLS + i];
        s32                 id = partyMenuChars[i];
        const gameChar_t    *ch = &gameState.chars[id];

        if ( id < 0 || id > CHAR_CECILIA ) {
            to->count = i;
            break;
        }
        Lower_PutMember( &to->rows[i].who, id );
        to->rows[i].isThere = Game_FindInParty( id ) != 0;
        to->rows[i].isLeader = gameState.party.ids[0] == id;
        to->rows[i].isRefused = Game_TestFlag( NOT_LEADER + id ) != 0;
        if ( !to->rows[i].isThere ) {
            Copy( to->rows[i].text, Words_Shown( to->rows[i].isRefused ? noneTexts[1] : placeNames[gameState.charMaps[id]] ), LOWER_NAME );
            continue;
        }
        for ( k = 0; k < LOWER_TOOLS - 1 && ch->tools[k] != NO_TOOL; k++ ) {
            to->rows[i].sprites[k] = Tool( ch->tools[k] );
        }
        to->rows[i].tools = k;
        to->rows[i].chosen = win->cursor[0];
        if ( win->cursor[0] >= 0 && win->cursor[0] < k ) {
            Copy( to->rows[i].text, Words_Shown( toolNames[ch->tools[win->cursor[0]]] ), LOWER_NAME );
            if ( i == to->chosen ) {
                Copy( to->help, Words_Shown( toolHelp[ch->tools[win->cursor[0]]] ), LOWER_HELP );
            }
        }
    }
}
