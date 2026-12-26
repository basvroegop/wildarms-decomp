// lowermain.c -- the second screen while the main menu is open: its icons with the party, who gets an item or a spell, somebody's status, and the tools
//
// What there is comes from the game each time (port/game/lowermain.c), and the cursor is the game's: the icons stand in three columns, and the directions on the
// controller do what one sees. A window with something to choose from has a page of its own (lowerlist.c). Everything is large enough for a finger, 10 mm high and more on
// the AYN Thor; the game's own icons are 4 mm.
//
// A page is a list of parts, each a rectangle with what is drawn in it and what a finger on it means. They are drawn on a board that is kept, and only those that have
// changed, a few in each frame. What the cursor points at, the pressed one and the buttons come on it when it is copied to the picture.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "lowertouch.h"
#include "setmenu.h"

// All sizes are the console's dots
#define GAP             2
#define HEAD_H          18
#define STATUS_HEAD_H   36
#define FOOT_H          32
#define BACK_W          50
#define SWITCH_W        44
#define CARD_H          72
#define ALL_W           122                     // "The whole party"
#define ALL_H           40
#define TILE_MOST       90
#define ROW_MOST        92
#define WHO_W           92                      // of a row with tools
#define LEADER_W        58
#define TOOL_MOST       64
#define COLS            3
#define CHOSEN          0xFFE070
#define HELD            0x60B8F8
#define PRESSED         0xF8F8F8
#define BETTER          3                       // a colour of letters, as in the game's own windows
#define STEP_AT_MOST    1500                    // microseconds: then the next part waits for the next frame

typedef struct part_s {
    int         x, y, w, h;                     // in the console's dots
    void        (*draw)( const lowerSheet_t *to, const struct part_s *part, int x, int y );         // from that dot of the screen on
    int         number, isDim;
    unsigned    edge;                           // around it; 0: none
    lowerSpot_t on;                             // what a finger there means
    unsigned    key;                            // of what is on it
} part_t;

#define PARTS           32
#define BUTTONS         4

typedef struct {
    int             count, buttonCount;
    part_t          parts[PARTS];
    lowerButton_t   buttons[BUTTONS];
    unsigned        places;                     // a number for where they are
} layout_t;

static lowerMain_t      menu;                   // now
static lowerStatus_t    status;
static lowerTools_t     tools;
static lowerAsked_t     asked;
static layout_t         making, layout;         // of the picture that is made, and of the one that is shown

static unsigned         *board;                 // w x h of the screen
static int              boardW, boardH;
static unsigned         boardPlaces, drawn[PARTS];      // the numbers of what is on it

/* ===== What is drawn ===== */

static void WriteRight( const lowerSheet_t *to, int right, int y, int letters, const char *text )
{
    int length = strlen( text );

    while ( length > 0 && text[length - 1] == ' ' ) {
        length--;
    }
    Lower_Write( to, right - length * MENU_LETTER_STEP * to->by, y, letters, text );
}

static void Window( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    SetMenu_WriteWindow( to->dots, to->w, to->h, x, y, to->by, part->w, part->h );
}

// The place, how long the game has been played, and the money; or what the page is about.
static void DrawHead( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    int     by = to->by, right = x + ( part->w - 7 ) * by;
    char    text[24];

    Window( to, part, x, y );
    if ( menu.kind == MAIN_TOOLS ) {
        Lower_Write( to, x + 7 * by, y + 3 * by, LETTERS_WHITE, "Who leads, and with which tool?" );
        return;
    }
    Lower_Write( to, x + 7 * by, y + 3 * by, LETTERS_WHITE, menu.place );
    snprintf( text, sizeof( text ), "%s Gella", menu.gella );
    WriteRight( to, right, y + 3 * by, LETTERS_WHITE, text );
    WriteRight( to, right - ( (int)strlen( text ) + 2 ) * MENU_LETTER_STEP * by, y + 3 * by, LETTERS_WHITE, menu.time );
}

static void DrawMember( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    const lowerMember_t *of = &menu.party[part->number];
    int                 by = to->by, right = x + ( part->w - 6 ) * by, left = x + 32 * by;
    char                text[16];

    Window( to, part, x, y );
    SetMenu_WriteFace( to->dots, to->w, to->h, x + 6 * by, y + 5 * by, by, of->look );
    if ( of->hp <= 0 ) {
        Lower_Dim( to, x + 6 * by, y + 5 * by, FACE_W * by, FACE_H * by );
    }
    if ( part->number == 0 && menu.tool.w ) {
        Lower_Sprite( to, x + 10 * by, y + 39 * by, by, &menu.tool );
    }
    Lower_Write( to, left, y + 5 * by, LETTERS_WHITE, of->name );
    Lower_WriteHp( to, right, y + 16 * by, of->hp, of->maxHp );
    Lower_Bar( to, left, y + 28 * by, ( part->w - 38 ) * by, 5 * by, of->maxHp > 0 ? (float)of->hp / of->maxHp : 0 );
    Lower_Write( to, left - 3 * by, y + 33 * by, LETTERS_WHITE, "MP" );      // three figures and three of them fit behind it
    Lower_WriteHp( to, right, y + 33 * by, of->mp, of->maxMp );
    snprintf( text, sizeof( text ), "Lv %d", of->level );
    Lower_Write( to, left, y + 45 * by, LETTERS_WHITE, text );
    Lower_Write( to, x + 7 * by, y + 57 * by, LETTERS_WHITE, of->plan );
    Lower_States( to, x + 7 * by, y + 59 * by, of->states, 8 );
}

static void DrawIcon( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    const lowerIcon_t   *icon = &menu.icons[part->number];
    int                 by = to->by, large = ( part->h - MENU_LETTER_H - 8 ) * by / 16, i;
    int                 left, top;

    large = large > 3 * by ? 3 * by : large < by ? by : large;
    left = x + ( part->w * by - icon->side * large ) / 2;
    top = y + ( part->h * by - ( MENU_LETTER_H + 1 ) * by - 16 * large ) / 2 + ( 16 - icon->side ) * large / 2;
    Window( to, part, x, y );
    for ( i = 0; i < LOWER_PIECES && icon->pieces[i].sprite.w; i++ ) {
        Lower_Sprite( to, left + icon->pieces[i].x * large, top + icon->pieces[i].y * large, large, &icon->pieces[i].sprite );
    }
    Lower_Write( to, x + ( part->w - (int)strlen( icon->name ) * MENU_LETTER_STEP ) * by / 2, y + ( part->h - MENU_LETTER_H - 3 ) * by, LETTERS_WHITE, icon->name );
}

static void DrawHelp( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    const char *text = menu.kind == MAIN_TOOLS ? tools.help : menu.kind == MAIN_MEMBER ? menu.title : menu.help;

    Window( to, part, x, y );
    if ( menu.kind == MAIN_STATUS ) {
        Lower_Write( to, x + 8 * to->by, y + 4 * to->by, LETTERS_WHITE, "Auto Battle" );
        Lower_Write( to, x + 8 * to->by, y + ( 4 + MENU_LETTER_H ) * to->by, LETTERS_WHITE, status.who.plan[0] ? status.who.plan : "-" );
        return;
    }
    Lower_WriteLines( to, x + 8 * to->by, y, part->w - 14, part->h, text );
}

// What is given, and what it can raise.
static void DrawGift( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    int by = to->by, i;

    Window( to, part, x, y );
    if ( menu.gift.w ) {
        Lower_Sprite( to, x + 9 * by, y + 8 * by, 3 * by, &menu.gift );
    }
    Lower_Write( to, x + 54 * by, y + 10 * by, LETTERS_WHITE, menu.title );
    Lower_WriteLines( to, x + 54 * by, y + 24 * by, part->w - 62, 2 * MENU_LETTER_H, menu.about );
    for ( i = 0; i < menu.notes.count; i++ ) {
        int left = x + ( 12 + i % 2 * ( part->w / 2 ) ) * by, top = y + ( 58 + i / 2 * 18 ) * by;

        Lower_Sprite( to, left, top + 2 * by, by, &menu.notes.notes[i].label );
        Lower_Write( to, left + 30 * by, top, menu.notes.notes[i].isBetter ? BETTER : LETTERS_WHITE, menu.notes.notes[i].text );
    }
}

static void DrawWho( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    const lowerMember_t *of = &status.who;
    int                 by = to->by, left = x + 38 * by;
    char                text[16];

    Window( to, part, x, y );
    SetMenu_WriteFace( to->dots, to->w, to->h, x + 8 * by, y + 2 * by, by, of->look );
    Lower_Write( to, left, y + 6 * by, LETTERS_WHITE, of->name );
    snprintf( text, sizeof( text ), "Lv %d", of->level );
    Lower_Write( to, left + 70 * by, y + 6 * by, LETTERS_WHITE, text );
    Lower_Write( to, left, y + 19 * by, LETTERS_WHITE, status.job );
    Lower_States( to, x + ( part->w - 78 ) * by, y + 21 * by, of->states, 8 );
}

// What they wear, and the tool they have in their hand.
static void DrawWorn( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    int by = to->by, step = ( part->h - 8 ) / 6, i;

    Window( to, part, x, y );
    for ( i = 0; i < 6; i++ ) {
        int                 top = y + ( 5 + i * step + ( step - 22 ) / 2 ) * by;
        const lowerOption_t *worn = &status.equip[i];

        if ( i == 5 ) {
            Lower_Write( to, x + 8 * by, top - 2 * by, LETTERS_WHITE, "Tool" );
            Lower_Sprite( to, x + 9 * by, top + 8 * by, by, &status.tool );
            Lower_Write( to, x + 27 * by, top + 10 * by, LETTERS_WHITE, status.toolName );
            break;
        }
        Lower_Sprite( to, x + 8 * by, top, by, &worn->label );
        if ( worn->isThere ) {
            Lower_Sprite( to, x + 12 * by, top + 10 * by, by, &worn->icon );
            Lower_Write( to, x + 27 * by, top + 10 * by, LETTERS_WHITE, worn->name );
        }
    }
}

static void DrawValues( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    static const char *const    words[] = { "HP", "MP", "Exp.", "Next" };
    int                         by = to->by, rows = status.stats.count + 4, step = ( part->h - 10 ) / rows, right = x + ( part->w - 8 ) * by, i;

    Window( to, part, x, y );
    step = step > 24 ? 24 : step;
    for ( i = 0; i < rows; i++ ) {
        int top = y + ( 5 + i * step + ( step - MENU_LETTER_H ) / 2 ) * by, word = i < 2 ? i : i - status.stats.count;

        if ( i >= 2 && word < 2 ) {
            Lower_Sprite( to, x + 8 * by, top + 2 * by, by, &status.stats.notes[i - 2].label );
            WriteRight( to, right, top, LETTERS_WHITE, status.stats.notes[i - 2].text );
            continue;
        }
        Lower_Write( to, x + 8 * by, top, LETTERS_WHITE, words[word] );
        if ( word < 2 ) {
            Lower_WriteHp( to, right, top, word ? status.who.mp : status.who.hp, word ? status.who.maxMp : status.who.maxHp );
        } else {
            WriteRight( to, right, top, LETTERS_WHITE, word == 2 ? status.exp : status.next );
        }
    }
}

static void DrawOwner( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    int by = to->by, i = part->number, top = ( part->h - FACE_H - 4 - MENU_LETTER_H ) / 2;

    Window( to, part, x, y );
    top = top < 4 ? 4 : top;
    SetMenu_WriteFace( to->dots, to->w, to->h, x + 7 * by, y + top * by, by, tools.rows[i].who.look );
    Lower_Write( to, x + 35 * by, y + ( top + 9 ) * by, LETTERS_WHITE, tools.rows[i].who.name );
    Lower_Write( to, x + 7 * by, y + ( top + FACE_H + 3 ) * by, LETTERS_WHITE, tools.rows[i].text );
}

static void DrawTool( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    const lowerSprite_t *tool = &tools.rows[part->number / LOWER_TOOLS].sprites[part->number % LOWER_TOOLS];
    int                 by = to->by, room = ( part->w < part->h ? part->w : part->h ) - 10, large = room * by / 16;

    large = large > 2 * by ? 2 * by : large;
    Window( to, part, x, y );
    Lower_Sprite( to, x + ( part->w * by - 16 * large ) / 2, y + ( part->h * by - 16 * large ) / 2, large, tool );
}

static void DrawLeader( const lowerSheet_t *to, const part_t *part, int x, int y )
{
    const char *text = tools.rows[part->number / LOWER_TOOLS].isThere ? "Leader" : "Go to";

    Window( to, part, x, y );
    Lower_Write( to, x + ( part->w - (int)strlen( text ) * MENU_LETTER_STEP ) * to->by / 2, y + ( part->h - MENU_LETTER_H ) * to->by / 2, LETTERS_WHITE, text );
}

/* ===== Where it is ===== */

typedef void draw_t( const lowerSheet_t *to, const part_t *part, int x, int y );

static part_t *Add( layout_t *how, draw_t *draw, int number, int x, int y, int w, int h, const void *of, int size )
{
    const part_t    none = { 0 };
    int             place[] = { x, y, w, h };
    part_t          *part = &how->parts[how->count < PARTS ? how->count++ : PARTS - 1];

    *part = none;
    part->draw = draw;
    part->number = number;
    part->x = x;
    part->y = y;
    part->w = w;
    part->h = h;
    part->key = Lower_Sum( Lower_Sum( LOWER_SUM, &menu.kind, sizeof( menu.kind ) ), of, size );
    how->places = Lower_Sum( how->places, place, sizeof( place ) );
    return part;
}

static part_t *Means( part_t *part, lowerOn_t what, int number )
{
    part->on.what = what;
    part->on.number = number;
    return part;
}

static void PutButton( layout_t *how, const lowerSheet_t *to, lowerOn_t what, int x, int y, int w, int h, const char *name )
{
    int             by = to->by;
    lowerButton_t   button = { what, x * by, y * by, w * by, h * by, name, 0 };

    how->buttons[how->buttonCount++] = button;
}

static void PutCards( layout_t *how, int w, int y )
{
    int cardW = ( w - 2 * GAP - ( COLS - 1 ) * GAP ) / COLS, i;

    for ( i = 0; i < menu.count; i++ ) {
        lowerMember_t   *of = &menu.party[i];
        unsigned        edge = of->isPointedAt ? CHOSEN : of->isChoosing ? HELD : 0;
        part_t          *part;

        of->isPointedAt = of->isChoosing = 0;       // that is not on the board
        part = Add( how, DrawMember, i, GAP + i * ( cardW + GAP ), y, cardW, CARD_H, of, sizeof( *of ) );
        part->edge = edge;
        part->key += i == 0 ? Lower_Sum( LOWER_SUM, &menu.tool, sizeof( menu.tool ) ) : 0;
        if ( menu.kind == MAIN_MEMBER || menu.kind == MAIN_TARGET ) {
            Means( part, ON_CARD, i );
        }
    }
}

static void PutIcons( layout_t *how, int w, int y, int end )
{
    int rows = LOWER_ICONS / COLS, tileW = ( w - 2 * GAP - ( COLS - 1 ) * GAP ) / COLS, tileH = ( end - y + GAP ) / rows, i;

    tileH = tileH > TILE_MOST ? TILE_MOST : tileH;
    y += ( end - y + GAP - rows * tileH ) / 2;
    for ( i = 0; i < LOWER_ICONS; i++ ) {
        part_t *part = Add( how, DrawIcon, i, GAP + i / rows * ( tileW + GAP ), y + i % rows * tileH, tileW, tileH - GAP, &menu.icons[i], sizeof( menu.icons[i] ) );

        part->edge = i == menu.chosen ? CHOSEN : 0;
        if ( menu.kind == MAIN_ICONS ) {
            Means( part, ON_ICON, i );
        } else {
            part->isDim = 1;
            part->key++;
        }
    }
}

static void PutStatus( layout_t *how, const lowerSheet_t *to, int w, int end )
{
    int left = asked.canSwitch ? SWITCH_W + 2 * GAP : GAP, y = 1 + STATUS_HEAD_H + GAP, half = ( w - 3 * GAP ) / 2;

    Add( how, DrawWho, 0, left, 1, w - 2 * left, STATUS_HEAD_H, &status, sizeof( status ) );
    Add( how, DrawWorn, 0, GAP, y, half, end - y, &status, sizeof( status ) );
    Add( how, DrawValues, 0, 2 * GAP + half, y, w - 3 * GAP - half, end - y, &status, sizeof( status ) );
    if ( asked.canSwitch ) {
        PutButton( how, to, ON_PREVIOUS, GAP, 1, SWITCH_W, STATUS_HEAD_H, NULL );
        PutButton( how, to, ON_NEXT, w - GAP - SWITCH_W, 1, SWITCH_W, STATUS_HEAD_H, NULL );
    }
}

static void PutTools( layout_t *how, int w, int y, int end )
{
    int rowH = ( end - y + GAP ) / ( tools.count ? tools.count : 1 ), most = 2, toolW, i, k;

    for ( i = 0; i < tools.count; i++ ) {
        most = tools.rows[i].tools > most ? tools.rows[i].tools : most;
    }
    toolW = ( w - WHO_W - LEADER_W - 3 * GAP ) / most;
    rowH = rowH > ROW_MOST ? ROW_MOST : rowH;
    toolW = toolW > TOOL_MOST ? TOOL_MOST : toolW;
    for ( i = 0; i < tools.count; i++, y += rowH ) {
        part_t *part = Add( how, DrawOwner, i, GAP, y, WHO_W, rowH - GAP, &tools.rows[i], sizeof( tools.rows[i] ) );

        part->isDim = !tools.rows[i].isThere;
        part->edge = i == tools.chosen ? CHOSEN : 0;
        for ( k = 0; k < tools.rows[i].tools; k++ ) {
            part = Add( how, DrawTool, i * LOWER_TOOLS + k, WHO_W + 2 * GAP + k * toolW, y, toolW - GAP, rowH - GAP, &tools.rows[i].sprites[k], sizeof( lowerSprite_t ) );
            part->edge = k == tools.rows[i].chosen ? i == tools.chosen ? CHOSEN : HELD : 0;
            Means( part, ON_TOOL, i * LOWER_TOOLS + k );
        }
        if ( !tools.rows[i].isRefused ) {
            part = Add( how, DrawLeader, i * LOWER_TOOLS + LOWER_TOOLS - 1, w - GAP - LEADER_W, y, LEADER_W, rowH - GAP, &tools.rows[i].isThere, sizeof( int ) );
            part->edge = tools.rows[i].isLeader ? HELD : 0;
            Means( part, ON_TOOL, i * LOWER_TOOLS + LOWER_TOOLS - 1 );
        }
    }
}

static layout_t LayOut( const lowerSheet_t *to )
{
    layout_t    how = { .places = LOWER_SUM };
    int         w = to->w / to->by, h = to->h / to->by, foot = h - FOOT_H - 1, y = 1 + HEAD_H + GAP, below = y + CARD_H + GAP;
    unsigned    key;

    if ( menu.kind == MAIN_STATUS ) {
        PutStatus( &how, to, w, foot - GAP );
    } else {
        Add( &how, DrawHead, 0, GAP, 1, w - 2 * GAP, HEAD_H, menu.place, sizeof( menu.place ) + sizeof( menu.time ) + sizeof( menu.gella ) );
        if ( menu.kind == MAIN_TOOLS ) {
            PutTools( &how, w, y, foot - GAP );
        } else {
            PutCards( &how, w, y );
            if ( menu.kind == MAIN_TARGET ) {
                key = Lower_Sum( Lower_Sum( LOWER_SUM, menu.title, sizeof( menu.title ) ), &menu.notes, sizeof( menu.notes ) );
                key = Lower_Sum( Lower_Sum( key, menu.about, sizeof( menu.about ) ), &menu.gift, sizeof( menu.gift ) );
                Add( &how, DrawGift, 0, GAP, below, w - 2 * GAP, foot - GAP - below, &key, sizeof( key ) );
            } else {
                PutIcons( &how, w, below, foot - GAP );
            }
        }
    }
    PutButton( &how, to, ON_BACK, GAP, foot, BACK_W, FOOT_H, NULL );
    if ( menu.kind == MAIN_TARGET && menu.isAll ) {
        PutButton( &how, to, ON_YES, ( w - ALL_W ) / 2, below + ( foot - below ) * 2 / 3 - ALL_H / 2, ALL_W, ALL_H, "The whole party" );
    }
    key = Lower_Sum( Lower_Sum( Lower_Sum( LOWER_SUM, menu.title, sizeof( menu.title ) ), menu.help, sizeof( menu.help ) ), tools.help, sizeof( tools.help ) );
    key = Lower_Sum( key, status.who.plan, sizeof( status.who.plan ) );
    Add( &how, DrawHelp, 0, BACK_W + 2 * GAP, foot, w - BACK_W - 3 * GAP, FOOT_H, &key, sizeof( key ) );
    return how;
}

/* ===== The page ===== */

static unsigned Key( const lowerSheet_t *to )
{
    unsigned    sum;
    int         i;

    memset( &tools, 0, sizeof( tools ) );
    memset( &status, 0, sizeof( status ) );
    LowerMain_Read( &menu );
    if ( menu.kind == MAIN_WAITS || menu.kind == MAIN_NONE || menu.kind == MAIN_LIST || menu.kind == MAIN_ABOVE ) {
        menu.kind = MAIN_NONE;                  // what is there stays
        return 0;
    }
    LowerMenu_Read( &asked );
    if ( menu.kind == MAIN_TOOLS ) {
        LowerMain_ReadTools( &tools );
    } else if ( menu.kind == MAIN_STATUS ) {
        LowerMain_ReadStatus( &status );
    }
    making = LayOut( to );
    for ( sum = LowerTouch_Key(), i = 0; i < making.count; i++ ) {
        sum = Lower_Sum( Lower_Sum( sum, &making.parts[i].key, sizeof( unsigned ) ), &making.parts[i].edge, sizeof( unsigned ) );
    }
    return Lower_Sum( Lower_Sum( sum, &making.places, sizeof( unsigned ) ), &making.buttonCount, sizeof( int ) );
}

static void Begin( const lowerSheet_t *to )
{
    if ( boardW != to->w || boardH != to->h || !board ) {
        free( board );
        board = malloc( to->w * to->h * sizeof( *board ) );
        boardW = to->w;
        boardH = to->h;
        boardPlaces = 0;
    }
}

static void CopyShare( const void *on, int who, int row, int end )
{
    const lowerSheet_t *to = on;

    (void)who;
    memcpy( &to->dots[row * to->w], &board[row * to->w], ( end - row ) * to->w * sizeof( *board ) );
}

static void Join( const lowerSheet_t *to )
{
    lowerSpot_t pressed = LowerTouch_Pressed();
    int         by = to->by, i;

    layout = making;
    Rows_Do( CopyShare, to, to->h, 64 );
    for ( i = 0; i < layout.count; i++ ) {
        const part_t *part = &layout.parts[i];

        if ( part->edge ) {
            Lower_Edge( to, part->x * by, part->y * by, part->w * by, part->h * by, 2 * by, part->edge );
        }
        if ( part->on.what && part->on.what == pressed.what && part->on.number == pressed.number ) {
            Lower_Edge( to, part->x * by, part->y * by, part->w * by, part->h * by, by, PRESSED );
        }
    }
    for ( i = 0; i < layout.buttonCount; i++ ) {
        LowerTouch_DrawButton( to, &layout.buttons[i], 0 );
    }
}

static lowerStep_t Step( const lowerSheet_t *to )
{
    lowerSheet_t    on = { board, to->w, to->h, to->by };
    unsigned        began = Clock_Microseconds();
    int             by = to->by, i;

    if ( !board || menu.kind == MAIN_NONE ) {
        return STEP_GIVEN_UP;
    }
    if ( boardPlaces != making.places ) {
        Lower_Fill( &on, 0, 0, to->w, to->h, LOWER_BACK );
        memset( drawn, 0, sizeof( drawn ) );
        boardPlaces = making.places;
        return STEP_MORE;
    }
    for ( i = 0; i < making.count; i++ ) {
        const part_t *part = &making.parts[i];

        if ( drawn[i] == part->key ) {
            continue;
        }
        if ( Clock_Microseconds() - began > STEP_AT_MOST ) {
            return STEP_MORE;
        }
        part->draw( &on, part, part->x * by, part->y * by );
        if ( part->isDim ) {
            Lower_Dim( &on, part->x * by, part->y * by, part->w * by, part->h * by );
        }
        drawn[i] = part->key;
    }
    Join( to );
    return STEP_DONE;
}

static lowerSpot_t At( const lowerSheet_t *to, int x, int y )
{
    lowerSpot_t on = { ON_NOTHING, 0 };
    int         by = to->by, i;

    for ( i = 0; i < layout.buttonCount; i++ ) {
        const lowerButton_t *b = &layout.buttons[i];

        if ( x >= b->x && x < b->x + b->w && y >= b->y && y < b->y + b->h ) {
            on.what = b->what;
            return on;
        }
    }
    for ( i = 0; i < layout.count; i++ ) {
        const part_t *p = &layout.parts[i];

        if ( p->on.what && x >= p->x * by && x < ( p->x + p->w ) * by && y >= p->y * by && y < ( p->y + p->h ) * by ) {
            return p->on;
        }
    }
    return on;
}

const lowerPage_t lowerMainPage = { Key, NULL, Begin, Step, 30000, NULL, NULL, At };

void LowerMain_Forget( void )
{
    free( board );
    board = NULL;
    memset( &layout, 0, sizeof( layout ) );
}
