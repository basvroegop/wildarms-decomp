// lowerlist.c -- what a window of a battle's menu has to choose from, for the page that the second screen makes of it (port/sys/lowerlist.c)
//
// The items, the ARMs, Fast Draws and spells, the Forces, the equipment and the list for one slot of it, the plans of Auto Battle and the order of the party.
// Everything here only reads: the lists and the cursor are the game's, what can be used is asked of the game's own functions, and the words and small pictures are
// those that its windows show (Btl_ItemWinDraw and the others).
#include "common.h"
#include "main/main.h"
#include "main/btl_armhit.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_memberwin.h"
#include "main/btl_menu.h"
#include "main/btl_unit.h"
#include "../include/lower.h"
#include "words.h"

#define ITEM_IS_HELD    101                     // the windows' modes (btl_memberwin.c): the first item of two has been chosen,
#define FIRST_SPELL     200                     // the first spell of two is asked for,
#define SECOND_CURSOR   201                     // and a skill by the second cursor
#define SKILL_IS_CHOSEN 203
#define ORDER_IS_MADE   3
#define FOR_BULLETS     0x8000                  // flags of the window of the skills: a Bullet Clip asks for an ARM,
#define SECOND_SPELL    0x1000                  // and Dual Cast for its second spell
#define UNIT_CAPTION    2                       // of btlCmdCaptions
#define NOBODY          0xFF                    // an empty place of the skills
#define SKILLS_MOST     64
#define FORCES          4
#define PLANS           6
#define IS_LOCKED       0x10                    // gameChar_t.states: Nullify, no other equipment and no other plan
#define ICONS_PAGE      832                     // the sheets of the small pictures in video memory
#define WORDS_PAGE      896
#define WORDS_COLOURS   960, 263

extern int snprintf( char *text, unsigned size, const char *format, ... );

static const u8 kinds[11] = {
    [MENU_ITEM] = LIST_ITEMS, [MENU_SKILL] = LIST_SKILLS, [MENU_EQUIP] = LIST_EQUIP, [BTLWIN_EQUIP_LIST] = LIST_GEAR, [MENU_AUTO_BATTLE] = LIST_PLANS, [MENU_UNIT] = LIST_ORDER,
    [MENU_FORCE] = LIST_FORCES
};

/* ===== Which window ===== */

// The one that asks now: it has the focus, and the ring of commands is away.
static const menuWindow_t *Window( lowerListKind_t *kind )
{
    s32 i;

    *kind = LIST_NONE;
    if ( !( lowerTakes & TAKES_BATTLE ) || !( runFlags & RUNF_BATTLE ) || btlLoadState != -1 || !( runFlags & RUNF_MENU ) || ( runFlags & RUNF_NO_WINDOWS )
         || ( battleMenuRing.state != 2 && battleMenuRing.state != 4 ) ) {
        return NULL;
    }
    for ( i = 0; i < 11; i++ ) {
        const menuWindow_t *win = &battleMenuWindows[i];

        if ( kinds[i] != LIST_NONE && ( win->flags & WINF_FOCUS ) && ( win->flags & WINF_SHOWN ) && win->panel.state == PANEL_OPEN ) {
            *kind = kinds[i];
            return win;
        }
    }
    return NULL;
}

lowerListKind_t LowerList_Kind( void )
{
    lowerListKind_t kind;

    Window( &kind );
    return kind;
}

static s32 Member( void )
{
    return partyList.ids[menuState->slot];
}

// Whose skills they are.
static s32 SkillsOf( const menuWindow_t *win )
{
    return win->flags & FOR_BULLETS ? CHAR_RUDY : Member();
}

static s32 IsSecond( lowerListKind_t kind, const menuWindow_t *win )
{
    return kind == LIST_ITEMS ? win->mode == ITEM_IS_HELD : kind == LIST_SKILLS && ( win->mode == SECOND_CURSOR || win->mode == SKILL_IS_CHOSEN );
}

/* ===== Its options ===== */

static lowerSprite_t Icon( s32 number, s32 palette )
{
    lowerSprite_t icon = { ICONS_PAGE, number % 20 * 12, number / 20 * 12, 12, 12, palette * 16, 499 };

    return icon;
}

static lowerSprite_t Word( s32 u, s32 v, s32 w )
{
    lowerSprite_t word = { WORDS_PAGE, u, v, w, 8, WORDS_COLOURS };

    return word;
}

static void Name( lowerOption_t *to, const char *name )
{
    while ( *name == ' ' ) {
        name++;                                 // the game sets some of them to the right
    }
    strncpy( to->name, Words_Shown( name ), LOWER_NAME - 1 );
}

static void PutItem( lowerOption_t *to, s32 id )
{
    to->isThere = 1;
    to->icon = Icon( id, itemNames[id]->palette );
    Name( to, itemNames[id]->name );
}

static void PutListed( s32 number, lowerOption_t *to )
{
    s32 id = menuListIds[number];

    if ( menuListCounts[number] == 0 ) {
        return;
    }
    PutItem( to, id );
    to->isGrey = Btl_GetItemCountLeft( number ) == 0 || Menu_CanUseItem( id ) == 0;
    snprintf( to->parts[0].text, sizeof( to->parts[0].text ), "%d", (int)Btl_GetItemCountLeft( number ) );
}

static s32 CanUseSkill( const menuWindow_t *win, s32 number )
{
    s32 id = menuListIds[number], who = Member();

    return id != NOBODY && ( ( win->flags & FOR_BULLETS ) || ( Btl_IsSkillUsable( id, who ) != 0 && Btl_CanAffordSkill( number, id, who ) != 0 ) );
}

static void PutSkill( const menuWindow_t *win, s32 number, lowerOption_t *to )
{
    s32 id = menuListIds[number], who = SkillsOf( win );

    if ( number >= SKILLS_MOST || id == NOBODY ) {
        return;
    }
    to->isThere = 1;
    to->isGrey = !CanUseSkill( win, number );
    to->icon = who == CHAR_RUDY ? Icon( 0x104, 2 ) : who == CHAR_JACK ? Icon( 0x105, 0 ) : id >> 4 & 1 ? Icon( 0x107, 11 ) : Icon( 0x106, 1 );
    Name( to, skillNameTables[who][id] + 1 );
    if ( who == CHAR_RUDY ) {
        const armSlot_t *arm = &gameState.arms[number];
        const armDef_t  *def = &armDefs[arm->id];

        to->parts[0].label = Word( 144, 0, 24 );
        snprintf( to->parts[0].text, sizeof( to->parts[0].text ), "%3d", def->attack + armAttackUps[arm->id][arm->levels[0]] );        // as Game_GetArmAttack and the two after it have them
        to->parts[1].label = Word( 112, 48, 24 );
        snprintf( to->parts[1].text, sizeof( to->parts[1].text ), "%3d%%", def->hit + arm->levels[1] * 2 );
        snprintf( to->parts[2].text, sizeof( to->parts[2].text ), "%2d/%2d", arm->bullets, def->bullets + arm->levels[2] );
    } else {
        to->parts[0].label = Word( 40, 8, 16 );
        snprintf( to->parts[0].text, sizeof( to->parts[0].text ), "%d", menuListCounts[number] );
    }
}

static s32 IsForceKnown( s32 number )
{
    return gameState.forces[Member()].known >> number & 1;
}

static s32 CanUseForce( s32 number )
{
    const btlUnit_t *unit = &btlCtx->party->unit[Member()];
    s32             needsRune = number == 1 || ( number == 2 && Member() == CHAR_CECILIA );

    return IsForceKnown( number ) && number < unit->forceLevel && !( needsRune && unit->chr->equip[EQUIP_RUNE] < 0 );
}

static void PutForce( s32 number, lowerOption_t *to )
{
    static const u8 palettes[FORCES] = { 8, 1, 6, 6 };

    to->isThere = 1;
    to->isGrey = !CanUseForce( number );
    to->icon = Icon( 264 + number, palettes[number] );
    Name( to, forceNames[IsForceKnown( number ) ? Member() * 4 + number : 12] );
}

static void PutSlot( s32 number, lowerOption_t *to )
{
    const gameChar_t *ch = &gameState.chars[Member()];

    to->isThere = 1;
    to->isGrey = ( ch->states & IS_LOCKED ) != 0;
    if ( number == EQUIP_SLOTS ) {
        to->label = Word( 176, 0, 72 );         // "Optimum"
        return;
    }
    if ( ch->equip[number] >= 0 ) {
        PutItem( to, ch->equip[number] );
    }
    to->label = Word( 80, number * 8, 32 );
}

static void PutGear( s32 number, lowerOption_t *to )
{
    to->isThere = 1;
    if ( menuListCounts[number] == 0 ) {
        Name( to, "Nothing" );                  // the empty line at the end takes off what is there
        return;
    }
    PutItem( to, gameState.items[menuListIds[number]] );
    snprintf( to->parts[0].text, sizeof( to->parts[0].text ), "%d", menuListCounts[number] );
}

static void PutPlan( s32 number, lowerOption_t *to )
{
    const gameChar_t *ch = &gameState.chars[Member()];

    to->isThere = 1;
    to->isGrey = ( ch->states & IS_LOCKED ) || ( demoMode != 0 && number != 0 );
    to->icon = ch->autoBattle == number ? Icon( 300, 2 ) : Icon( 301, 3 );
    Name( to, autoBattleNames[Member() * PLANS + number] );
}

static void PutMember( const menuWindow_t *win, s32 number, lowerOption_t *to )
{
    s32 i;

    to->isThere = 1;
    if ( win->mode == ORDER_IS_MADE ) {
        Name( to, "OK?" );
        return;
    }
    for ( i = 0; i < partySize; i++ ) {
        if ( formationOld[i] != -1 && number-- == 0 ) {
            Name( to, charNames[formationOld[i]] );
            to->look = Game_GetCharLook( formationOld[i] );
        }
    }
}

// Whether the game asks nothing more when it is chosen: no target, no second spell, and no "OK?".
static s32 IsLast( lowerListKind_t kind, const menuWindow_t *win, s32 number )
{
    s32 who = Member(), id = menuListIds[number];

    switch ( kind ) {
    case LIST_ITEMS:
        return menuListCounts[number] != 0 && id != ITEM_BULLET_CLIP && Btl_GetItemCountLeft( number ) != 0 && Menu_CanUseItem( id ) != 0 && Menu_GetItemTarget( id ) == 0;
    case LIST_SKILLS:
        if ( number >= SKILLS_MOST || !CanUseSkill( win, number ) ) {
            return 0;
        }
        return ( win->flags & FOR_BULLETS ) || ( Btl_GetSkillTarget( id, who ) == 0 && win->mode != FIRST_SPELL );
    case LIST_FORCES:
        return CanUseForce( number ) && ( number == 1 || ( number == 2 && who != CHAR_JACK ) );
    case LIST_EQUIP:
        return number == EQUIP_SLOTS && !( gameState.chars[who].states & IS_LOCKED );       // it puts on three things at once
    default:
        return 0;
    }
}

int LowerList_IsLast( int number )
{
    lowerListKind_t     kind;
    const menuWindow_t  *win = Window( &kind );

    return win != NULL && number >= 0 && IsLast( kind, win, number );
}

void LowerList_ReadOption( int number, lowerOption_t *to )
{
    lowerListKind_t     kind;
    const menuWindow_t  *win = Window( &kind );

    memset( to, 0, sizeof( *to ) );
    to->look = -1;
    switch ( kind ) {
    case LIST_NONE:
        return;
    case LIST_ITEMS:
        PutListed( number, to );
        break;
    case LIST_SKILLS:
        PutSkill( win, number, to );
        break;
    case LIST_FORCES:
        PutForce( number, to );
        break;
    case LIST_EQUIP:
        PutSlot( number, to );
        break;
    case LIST_GEAR:
        PutGear( number, to );
        break;
    case LIST_PLANS:
        PutPlan( number, to );
        break;
    case LIST_ORDER:
        PutMember( win, number, to );
        break;
    }
    to->isLast = IsLast( kind, win, number );
}

/* ===== The list ===== */

// The help of the game is one line. In that of a plan code 1 puts in what the member's skills are called; code 0x11 is another colour.
// '~' and '^' are brackets round a name. The game draws its help with the letters of the program (fontGlyphs), where '~' is the one that opens; the page has those
// of the font page, where it is the one that closes. So the two change places here.
static void Copy( char to[LOWER_HELP], const char *text )
{
    s32 at = 0;

    for ( text = text ? Words_Shown( text ) : ""; *text && at < LOWER_HELP - 1; text++ ) {
        if ( ( *text == 1 || *text == 0x11 ) && text[1] ) {
            const char *in = *text == 1 ? (const char *)skillNames[Member()] : "";

            while ( *in && at < LOWER_HELP - 1 ) {
                to[at++] = *in++;
            }
            text++;
        } else {
            to[at++] = *text == '~' ? '^' : *text == '^' ? '~' : *text;
        }
    }
}

static const char *HelpOf( lowerListKind_t kind, const menuWindow_t *win, s32 number )
{
    static const char *const    places[] = { "Who comes first?", "Who comes second?", "Who comes third?" };
    const gameChar_t            *ch = &gameState.chars[Member()];

    switch ( kind ) {
    case LIST_ITEMS:
        return menuListCounts[number] != 0 ? itemHelp[menuListIds[number]] : NULL;
    case LIST_SKILLS:
        return menuListIds[number] != NOBODY ? skillHelpTables[SkillsOf( win )][menuListIds[number]] : NULL;
    case LIST_FORCES:
        return IsForceKnown( number ) ? forceHelp[Member() * 4 + number] : NULL;
    case LIST_EQUIP:
        return number == EQUIP_SLOTS || ch->equip[number] < 0 ? equipTexts[number] : itemHelp[ch->equip[number]];
    case LIST_GEAR:
        return menuListCounts[number] != 0 ? itemHelp[gameState.items[menuListIds[number]]] : NULL;
    case LIST_PLANS:
        return autoBattleHelp[Member() * PLANS + number];
    case LIST_ORDER:
        return win->mode < ORDER_IS_MADE ? places[win->mode] : NULL;
    default:
        return NULL;
    }
}

static s32 Used( lowerListKind_t kind, s32 count )
{
    while ( count > 0 && ( ( kind == LIST_ITEMS && menuListCounts[count - 1] == 0 ) || ( kind == LIST_SKILLS && menuListIds[count - 1] == NOBODY ) ) ) {
        count--;
    }
    return count;
}

void LowerList_Read( lowerList_t *to )
{
    const menuWindow_t  *win;
    lowerMember_t       party[PARTY_MOST];
    s32                 slot = menuState != NULL ? menuState->slot : -1, count;

    memset( to, 0, sizeof( *to ) );
    win = Window( &to->kind );
    if ( win == NULL || slot < 0 || slot >= partySize ) {
        to->kind = LIST_NONE;
        return;
    }
    to->which = to->kind | slot << 3 | ( win->flags & ( FOR_BULLETS | SECOND_SPELL ) ) << 3 | ( to->kind == LIST_GEAR ? menuState->equipSlot : 0 ) << 5;
    to->cols = to->kind == LIST_ITEMS || ( to->kind == LIST_SKILLS && SkillsOf( win ) != CHAR_RUDY ) ? 2 : 1;
    switch ( to->kind ) {
    case LIST_FORCES:
        to->count = FORCES;
        break;
    case LIST_EQUIP:
        to->count = EQUIP_SLOTS + 1;
        break;
    case LIST_ORDER:
        to->count = win->mode == ORDER_IS_MADE ? 1 : formationLeft;
        break;
    default:
        to->count = menuListLen;
    }
    to->used = Used( to->kind, to->count );
    to->top = win->top;
    to->chosen = win->cursor[IsSecond( to->kind, win )];
    to->held = IsSecond( to->kind, win ) && ( to->kind == LIST_ITEMS || ( win->flags & SECOND_SPELL ) ) ? win->cursor[0] : -1;
    if ( to->chosen < 0 || to->chosen >= to->count ) {
        to->chosen = 0;
    }
    to->isLast = IsLast( to->kind, win, to->chosen );
    Copy( to->help, HelpOf( to->kind, win, to->chosen ) );
    Copy( to->title, to->kind == LIST_ORDER ? btlCmdCaptions[UNIT_CAPTION] : NULL );
    count = Lower_ReadParty( party );           // from left to right, the first at the right
    if ( slot < count ) {
        to->who = party[count - 1 - slot];
    }
}

/* ===== Beside it ===== */

static void ReadValues( lowerNotes_t *to )
{
    const gameChar_t    *ch = &gameState.chars[Member()];
    s32                 slot = menuState->equipSlot, i;

    to->notes[0].label = Word( 80, slot * 8, 32 );
    to->notes[0].look = -1;
    if ( ch->equip[slot] >= 0 ) {
        strncpy( to->notes[0].text, Words_Shown( itemNames[ch->equip[slot]]->name ), LOWER_NAME - 1 );
    }
    for ( i = 0; i < STAT_COUNT; i++ ) {        // the game has just counted them for its own window
        s32 now = statTotals[0][i], next = statTotals[1][i], n = i + 1;

        to->notes[n].look = -1;
        to->notes[n].isBetter = next > now;
        to->notes[n].label = i < 4 ? Word( 112, i * 8 + 8, 24 ) : i < STAT_LUCK ? Word( 144, i * 8 - 32, 24 ) : Word( 56, 0, 24 );
        if ( i == STAT_LUCK ) {
            strncpy( to->notes[n].text, conditionNames[now], 7 );
            strncpy( to->notes[n].next, next != now ? conditionNames[next] : "", 7 );
        } else {
            snprintf( to->notes[n].text, sizeof( to->notes[n].text ), i == STAT_PARRY ? "%d%%" : "%d", (int)now );
            if ( next != now ) {
                snprintf( to->notes[n].next, sizeof( to->notes[n].next ), i == STAT_PARRY ? "%d%%" : "%d", (int)next );
            }
        }
    }
    to->count = STAT_COUNT + 1;
}

void LowerList_ReadNotes( lowerNotes_t *to )
{
    lowerListKind_t kind = LowerList_Kind();
    s32             i;

    memset( to, 0, sizeof( *to ) );
    if ( kind == LIST_GEAR ) {
        ReadValues( to );
    } else if ( kind == LIST_ORDER ) {
        for ( i = 0; i < partySize && i < PARTY_MOST; i++ ) {
            s32 id = formationNew[i];

            snprintf( to->notes[i].next, sizeof( to->notes[i].next ), "%d", (int)i + 1 );
            to->notes[i].look = id < 0 ? -1 : Game_GetCharLook( id );
            strncpy( to->notes[i].text, id < 0 ? "" : charNames[id], LOWER_NAME - 1 );
        }
        to->count = i;
    }
}
