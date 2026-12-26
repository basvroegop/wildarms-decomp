// lowerlist.c -- the second screen while a window of a battle's menu or of the main menu is open: a page for a finger
//
// The items, ARMs, Fast Draws, spells, Forces, the equipment, the plans of Auto Battle and the order of the party; outside a battle the game's Options too. The game's own windows are made for a cursor, with
// rows of 3 mm on the AYN Thor. Here each thing to choose is a button of its own, 8 to 10 mm high there, as the user wished (2026-12-26). At the top, or beside a list of six, is
// whose turn it is, with HP and MP; at the bottom "Back", what the game has to say about the one with the cursor, and "OK" when it needs a second tap (lowertouch.c). The
// monsters and the rest of the party are away meanwhile, and come back when somebody is to be chosen (lowerbattle.c).
//
// What there is to choose and where the cursor is comes from the game each time (port/game/lowerlist.c): it has as many columns as the game's window, and its
// empty places, so the directions on the controller do what one sees. The game knows nothing of how far the list here has been moved. It follows the cursor
// when that moves; a finger moves it dot by dot, and the cursor stays where it is.
//
// A button is drawn once and then kept until something else is on it, for a list that moves is another picture thirty times a second.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "lowertouch.h"
#include "setmenu.h"

// All sizes are the console's dots
#define GAP             2
#define HEAD_H          18
#define HEAD_SWITCH_H   32                      // with a button at each end, for the member before and the next one
#define SWITCH_W        42
#define SIDE_W          96                      // whose turn it is stands beside the equipment and the plans instead, so that all six are there at once
#define SIDE_SWITCH_H   36
#define FOOT_H          32
#define BACK_W          50
#define YES_W           40
#define TRADE_W         50
#define NOTES_W         112                     // what stands beside a list
#define VALUE_MOST      24                      // from one value there to the next, and from one member
#define ORDER_MOST      72
#define BAR_W           5
#define ROW_LEAST       34                      // when that is enough for all rows to be there at once,
#define ROW_BESIDE      30                      // or this beside the member
#define ROW_USUAL       40                      // and of a longer list
#define ROW_MOST        48
#define CHOSEN          0xFFE070
#define HELD            0x60B8F8
#define PRESSED         0xF8F8F8
#define BETTER          3                       // colours of letters, as in the game's own list
#define WORSE           7
#define SLOWER          0.94f                   // of a list that runs on, in each vertical blank
#define STILL           0.6f                    // dots of the screen in one
#define STEP_AT_MOST    1500                    // microseconds: then the next button waits for the next frame

static lowerList_t      list;                   // now
static lowerNotes_t     notes;
static lowerAsked_t     asked;
static int              offset;                 // how far it has been moved up, in the screen's dots
static float            speed, rest;            // of one that runs on, and what is left of a dot
static int              ranAt;
static int              lastWhich, lastChosen;  // of the list, when it was last looked at
static int              hasBeenAway;

/* ===== Where all of it is ===== */

typedef struct {
    lowerList_t     list;
    int             offset;
    int             x, y, w, h;                 // of the part with the buttons; all of this in the screen's dots
    int             rowH, cellW;                // from one to the next
    int             rows;                       // of the whole list
    int             isTrading;
    lowerButton_t   buttons[5];
    int             buttonCount;
} layout_t;

static layout_t         making, layout;         // of the picture that is made: a finger may go on meanwhile; and of the one that is shown

static int IsBeside( void )
{
    return list.kind == LIST_EQUIP || list.kind == LIST_PLANS;
}

// 0: there is none
static int HeadH( void )
{
    return IsBeside() ? 0 : asked.canSwitch ? HEAD_SWITCH_H : HEAD_H;
}

static int HasYes( void )
{
    return list.isLast && !asked.isTrading;
}

// How wide the help is, between the buttons.
static int HelpW( const lowerSheet_t *to )
{
    return to->w / to->by - BACK_W - 3 * GAP - ( HasYes() ? YES_W + GAP : 0 ) - ( asked.canTrade ? TRADE_W + GAP : 0 );
}

static void PutButton( layout_t *how, const lowerSheet_t *to, lowerOn_t what, int x, int y, int w, int h )
{
    const lowerButton_t button = { what, x * to->by, y, w * to->by, h * to->by, NULL, 0 };

    how->buttons[how->buttonCount++] = button;
}

static layout_t LayOut( const lowerSheet_t *to )
{
    layout_t        how = { .list = list };
    int             by = to->by, used = ( list.used + list.cols - 1 ) / list.cols, row = list.chosen / list.cols + 1, most;
    int             foot = to->h - ( FOOT_H + 1 ) * by, hasNotes = list.kind == LIST_GEAR || list.kind == LIST_ORDER;

    how.y = ( HeadH() ? HeadH() + 1 + GAP : 1 ) * by;
    how.h = foot - GAP * by - how.y;
    how.isTrading = asked.isTrading;
    how.rows = used > row ? used : row;         // the cursor may go on into the empty places
    how.x = ( hasNotes ? NOTES_W + 2 * GAP : IsBeside() ? SIDE_W + 2 * GAP : GAP ) * by;
    how.w = to->w - how.x - GAP * by;
    how.rowH = how.h / ( used ? used : 1 );
    how.rowH = how.rowH < ( IsBeside() ? ROW_BESIDE : ROW_LEAST ) * by ? ROW_USUAL * by : how.rowH > ROW_MOST * by ? ROW_MOST * by : how.rowH;
    if ( how.rows * how.rowH > how.h ) {
        how.w -= ( BAR_W + 1 ) * by;
    }
    how.cellW = ( how.w + GAP * by ) / list.cols;
    most = how.rows * how.rowH - GAP * by - how.h;
    how.offset = offset > most ? most : offset;
    how.offset = how.offset < 0 ? 0 : how.offset;
    PutButton( &how, to, ON_BACK, GAP, foot, BACK_W, FOOT_H );
    if ( asked.canTrade ) {
        PutButton( &how, to, ON_TRADE, BACK_W + 3 * GAP + HelpW( to ), foot, TRADE_W, FOOT_H );
    }
    if ( HasYes() ) {
        PutButton( &how, to, ON_YES, to->w / by - YES_W - GAP, foot, YES_W, FOOT_H );
    }
    if ( asked.canSwitch == 1 && IsBeside() ) {
        PutButton( &how, to, ON_PREVIOUS, GAP, by, ( SIDE_W - GAP ) / 2, SIDE_SWITCH_H );
        PutButton( &how, to, ON_NEXT, GAP + ( SIDE_W + GAP ) / 2, by, ( SIDE_W - GAP ) / 2, SIDE_SWITCH_H );
    } else if ( asked.canSwitch == 1 ) {
        PutButton( &how, to, ON_PREVIOUS, GAP, by, SWITCH_W, HEAD_SWITCH_H );
        PutButton( &how, to, ON_NEXT, to->w / by - SWITCH_W - GAP, by, SWITCH_W, HEAD_SWITCH_H );
    }
    return how;
}

/* ===== How far the list has been moved ===== */

void LowerList_Drag( int by )
{
    offset -= by;
}

void LowerList_LetGo( float with )
{
    speed = with;
    rest = 0;
    ranAt = Clock_HostVBlanks();
}

int LowerList_Stop( void )
{
    int was = speed != 0;

    speed = 0;
    return was;
}

static void RunOn( void )
{
    int now = Clock_HostVBlanks();

    for ( ; speed != 0 && ranAt < now; ranAt++ ) {
        rest += speed;
        offset -= (int)rest;
        rest -= (int)rest;
        speed *= SLOWER;
        speed = speed > -STILL && speed < STILL ? 0 : speed;
    }
}

// The list goes along with the cursor when that can no longer be seen: by as many rows when it goes from page to page, and at least until all of it can be
// seen. So it stays under a finger that has brought the cursor there.
static void Follow( const lowerSheet_t *to )
{
    layout_t    how = LayOut( to );
    int         row = list.chosen / list.cols, moved = row - lastChosen / list.cols, isNew = list.which != lastWhich, isSeen, top;

    if ( isNew ) {                              // as the game's own window begins
        offset = list.top / list.cols * how.rowH;
        speed = 0;
    } else if ( list.chosen != lastChosen ) {
        isSeen = row * how.rowH >= how.offset && ( row + 1 ) * how.rowH - GAP * to->by <= how.offset + how.h;
        offset = how.offset + ( isSeen || ( moved >= -1 && moved <= 1 ) ? 0 : moved * how.rowH );
        speed = 0;
    }
    if ( isNew || hasBeenAway || list.chosen != lastChosen ) {
        top = row * how.rowH;
        offset = offset > top ? top : offset;
        offset = offset < top + how.rowH - GAP * to->by - how.h ? top + how.rowH - GAP * to->by - how.h : offset;
    }
    lastWhich = list.which;
    lastChosen = list.chosen;
    hasBeenAway = 0;
    how = LayOut( to );
    speed = how.offset != offset ? 0 : speed;   // the end of it
    offset = how.offset;
}

/* ===== The buttons ===== */

#define CELLS           64                      // more than any screen shows at once

typedef struct {
    unsigned    key;                            // of what is on it; 0: nothing
    unsigned    *dots;
    int         room;
} cell_t;

static cell_t           cells[CELLS];           // the place n of the list is on number n % CELLS
static lowerOption_t    options[CELLS];         // of those that can be seen now
static unsigned         optionKeys[CELLS];

static int CellW( const layout_t *how, const lowerSheet_t *to )
{
    return how->cellW - GAP * to->by;
}

static int CellH( const layout_t *how, const lowerSheet_t *to )
{
    return how->rowH - GAP * to->by;
}

static int FirstSeen( const layout_t *how )
{
    return how->offset / how->rowH * how->list.cols;
}

static int EndSeen( const layout_t *how )
{
    int end = ( ( how->offset + how->h - 1 ) / how->rowH + 1 ) * how->list.cols, all = how->rows * how->list.cols, first = FirstSeen( how );

    end = end > all ? all : end;
    end = end > how->list.count ? how->list.count : end;
    return end > first + CELLS ? first + CELLS : end;
}

static int WidthOfPart( const lowerOption_t *of, int i )
{
    int label = of->parts[i].label.w, text = (int)strlen( of->parts[i].text ) * MENU_LETTER_STEP;

    return text ? ( label ? label + 2 : 0 ) + text + 6 : 0;
}

// The name, and behind it or, where there are two columns and each has a label, below it what it costs.
static void DrawOption( const lowerSheet_t *to, const lowerOption_t *of, int w, int h, int areBelow )
{
    int     by = to->by, x = 7 * by, y = ( h - MENU_LETTER_H * by ) / 2, all = 0, i;
    int     large = ( h / by - 6 ) / 12 * by;   // of an icon

    if ( !of->isThere ) {
        Lower_Fill( to, 0, 0, w, h, LOWER_BACK );
        Lower_Edge( to, 0, 0, w, h, by, 0x282830 );
        return;
    }
    SetMenu_WriteWindow( to->dots, to->w, to->h, 0, 0, by, w / by, h / by );
    if ( of->label.w ) {
        Lower_Sprite( to, x, ( h - of->label.h * by ) / 2, by, &of->label );
        x += 40 * by;
    }
    if ( of->icon.w ) {
        large = large < by ? by : large > 2 * by ? 2 * by : large;
        Lower_Sprite( to, x, ( h - of->icon.h * large ) / 2, large, &of->icon );
        x += of->icon.w * large + 4 * by;
    }
    if ( of->look >= 0 ) {
        SetMenu_WriteFace( to->dots, to->w, to->h - 2 * by, x, h > FACE_H * by ? ( h - FACE_H * by ) / 2 : 3 * by, by, of->look );
        x += ( FACE_W + 5 ) * by;
    }
    if ( areBelow && h >= ( 2 * MENU_LETTER_H + 6 ) * by ) {
        y = ( h - 2 * MENU_LETTER_H * by ) / 2;
    }
    Lower_Write( to, x, y, LETTERS_WHITE, of->name );
    for ( i = 0; i < LOWER_PARTS; i++ ) {
        all += WidthOfPart( of, i );
    }
    x = areBelow ? x : w - ( all + 1 ) * by;
    y += areBelow ? MENU_LETTER_H * by : 0;
    for ( i = 0; i < LOWER_PARTS; i++ ) {
        int labelW = of->parts[i].label.w ? of->parts[i].label.w + 2 : 0;

        if ( of->parts[i].text[0] ) {
            Lower_Sprite( to, x, y + 2 * by, by, &of->parts[i].label );
            Lower_Write( to, x + labelW * by, y, LETTERS_WHITE, of->parts[i].text );
            x += WidthOfPart( of, i ) * by;
        }
    }
    if ( of->isGrey ) {
        Lower_Dim( to, 0, 0, w, h );
    }
}

// 1: it has been drawn; 0: it was as it should be; -1: there is no memory for it.
static int MakeCell( const layout_t *how, const lowerSheet_t *to, int number )
{
    cell_t          *cell = &cells[number % CELLS];
    int             w = CellW( how, to ), h = CellH( how, to );
    lowerSheet_t    on = { cell->dots, w, h, to->by };

    if ( cell->key == optionKeys[number % CELLS] ) {
        return 0;
    }
    if ( cell->room < w * h ) {
        free( cell->dots );
        cell->dots = malloc( w * h * sizeof( *cell->dots ) );
        cell->room = cell->dots ? w * h : 0;
    }
    if ( !cell->dots ) {
        cell->key = 0;
        return -1;
    }
    on.dots = cell->dots;
    Lower_Fill( &on, 0, 0, w, h, LOWER_BACK );
    DrawOption( &on, &options[number % CELLS], w, h, how->list.kind == LIST_SKILLS && how->list.cols == 2 );
    cell->key = optionKeys[number % CELLS];
    return 1;
}

static void ReadOptions( const layout_t *how, const lowerSheet_t *to )
{
    int size[] = { CellW( how, to ), CellH( how, to ) }, i;

    for ( i = FirstSeen( how ); i < EndSeen( how ); i++ ) {
        LowerList_ReadOption( i, &options[i % CELLS] );
        optionKeys[i % CELLS] = Lower_Sum( Lower_Sum( LOWER_SUM, size, sizeof( size ) ), &options[i % CELLS], sizeof( *options ) ) | 1;
    }
}

unsigned LowerList_Sum( int number )
{
    lowerOption_t option;

    LowerList_ReadOption( number, &option );
    return Lower_Sum( LOWER_SUM, &option, sizeof( option ) );
}

/* ===== What is around them ===== */

static unsigned     *board;                     // w x h of the screen; the place of the buttons is empty
static int          boardW, boardH;
static unsigned     boardKey;
static char         awayName[LOWER_NAME];       // of the one with the cursor, while it cannot be seen

static void LookAway( const layout_t *how, const lowerSheet_t *to )
{
    int             y = list.chosen / list.cols * how->rowH - how->offset;
    lowerOption_t   option;

    awayName[0] = 0;
    if ( y + CellH( how, to ) <= 0 || y >= how->h ) {
        LowerList_ReadOption( list.chosen, &option );
        memcpy( awayName, option.name, sizeof( awayName ) );
    }
}

static unsigned BoardKey( void )
{
    unsigned sums[] = { list.kind, HasYes(), asked.canSwitch << 1 | asked.canTrade, asked.isTrading ? list.held + 2 : 0, Lower_Sum( LOWER_SUM, awayName, sizeof( awayName ) ), Lower_Sum( LOWER_SUM, list.title, sizeof( list.title ) ), Lower_Sum( LOWER_SUM, &list.who, sizeof( list.who ) ), Lower_Sum( LOWER_SUM, list.help, sizeof( list.help ) ),
                        Lower_Sum( LOWER_SUM, &notes, sizeof( notes ) ) };

    return Lower_Sum( LOWER_SUM, sums, sizeof( sums ) ) | 1;
}

static void DrawSide( const lowerSheet_t *to )
{
    const lowerMember_t *who = &list.who;
    int                 by = to->by, x = GAP * by, y = ( asked.canSwitch ? SIDE_SWITCH_H + 1 + GAP : 1 ) * by, right = x + ( SIDE_W - 6 ) * by;
    char                text[16];

    SetMenu_WriteWindow( to->dots, to->w, to->h, x, y, by, SIDE_W, to->h / by - FOOT_H - 1 - GAP - y / by );
    SetMenu_WriteFace( to->dots, to->w, to->h, x + 7 * by, y + 8 * by, by, who->look );
    Lower_Write( to, x + 36 * by, y + 11 * by, LETTERS_WHITE, who->name );
    snprintf( text, sizeof( text ), "Lv %d", who->level );
    Lower_Write( to, x + 36 * by, y + 25 * by, LETTERS_WHITE, text );
    Lower_Write( to, x + 7 * by, y + 48 * by, LETTERS_WHITE, "HP" );
    Lower_WriteHp( to, right, y + 48 * by, who->hp, who->maxHp );
    Lower_Bar( to, x + 7 * by, y + 62 * by, ( SIDE_W - 13 ) * by, 5 * by, who->maxHp > 0 ? (float)who->hp / who->maxHp : 0 );
    Lower_Write( to, x + 7 * by, y + 72 * by, LETTERS_WHITE, "MP" );
    Lower_WriteHp( to, right, y + 72 * by, who->mp, who->maxMp );
    Lower_States( to, x + 7 * by, y + 90 * by, who->states, 8 );
}

static void DrawHead( const lowerSheet_t *to )
{
    const lowerMember_t *who = &list.who;
    int                 by = to->by, y = 4 * by, left = asked.canSwitch ? SWITCH_W + 2 * GAP : GAP;
    char                text[32];

    SetMenu_WriteWindow( to->dots, to->w, to->h, left * by, by, by, to->w / by - 2 * left, HeadH() );
    if ( asked.canSwitch && !list.title[0] ) {          // in two lines
        left = ( left + 7 ) * by;
        Lower_Write( to, left, y + by, LETTERS_WHITE, who->name );
        snprintf( text, sizeof( text ), "Lv %d", who->level );
        Lower_Write( to, left + 76 * by, y + by, LETTERS_WHITE, text );
        Lower_States( to, left + 122 * by, y + 3 * by, who->states, 8 );
        snprintf( text, sizeof( text ), "HP %d/%d", who->hp, who->maxHp );
        Lower_Write( to, left, y + ( MENU_LETTER_H + 1 ) * by, LETTERS_WHITE, text );
        snprintf( text, sizeof( text ), "MP %d/%d", who->mp, who->maxMp );
        Lower_Write( to, left + 98 * by, y + ( MENU_LETTER_H + 1 ) * by, LETTERS_WHITE, text );
        return;
    }
    if ( list.title[0] ) {
        Lower_Write( to, 9 * by, y, LETTERS_WHITE, list.title );
        return;
    }
    Lower_Write( to, 9 * by, y, LETTERS_WHITE, who->name );
    snprintf( text, sizeof( text ), "HP %d/%d", who->hp, who->maxHp );
    Lower_Write( to, 72 * by, y, LETTERS_WHITE, text );
    snprintf( text, sizeof( text ), "MP %d/%d", who->mp, who->maxMp );
    Lower_Write( to, 164 * by, y, LETTERS_WHITE, text );
    if ( list.kind == LIST_FORCES ) {
        LowerBattle_DrawForce( to, who, 238 * by, y + 4 * by );
    } else {
        Lower_States( to, 238 * by, y + 2 * by, who->states, 7 );
    }
}

// What the game says of the one with the cursor, and its name before it when a finger has moved the list away from it.
static void DrawHelp( const lowerSheet_t *to )
{
    int     by = to->by, x = ( BACK_W + 2 * GAP ) * by, y = to->h - ( FOOT_H + 1 ) * by, w = HelpW( to );
    char    text[LOWER_NAME + 2 + LOWER_HELP];

    if ( asked.isTrading ) {
        snprintf( text, sizeof( text ), "%s", list.held < 0 ? "Tap the first one to move." : "Which one does it change places with?" );
    } else {
        snprintf( text, sizeof( text ), "%s%s%s", awayName, awayName[0] ? ": " : "", list.help );
    }
    SetMenu_WriteWindow( to->dots, to->w, to->h, x, y, by, w, FOOT_H );
    Lower_WriteLines( to, x + 8 * by, y, w - 14, FOOT_H, text );
}

static void DrawNotes( const lowerSheet_t *to )
{
    int by = to->by, x = GAP * by, top = ( HeadH() + 1 + GAP ) * by, h = to->h / by - HeadH() - FOOT_H - 2 - 2 * GAP, step, i;

    if ( !notes.count ) {
        return;
    }
    SetMenu_WriteWindow( to->dots, to->w, to->h, x, top, by, NOTES_W, h );
    if ( list.kind == LIST_ORDER ) {
        for ( step = ( h - 12 ) / notes.count, step = step > ORDER_MOST ? ORDER_MOST : step, i = 0; i < notes.count; i++ ) {
            int y = top + ( 6 + i * step + step / 2 ) * by;

            Lower_Write( to, x + 8 * by, y - MENU_LETTER_H * by / 2, LETTERS_WHITE, notes.notes[i].next );
            if ( notes.notes[i].look >= 0 ) {
                SetMenu_WriteFace( to->dots, to->w, to->h, x + 18 * by, y - FACE_H * by / 2, by, notes.notes[i].look );
            }
            Lower_Write( to, x + 46 * by, y - MENU_LETTER_H * by / 2, LETTERS_WHITE, notes.notes[i].text );
        }
        return;
    }
    Lower_Sprite( to, x + 8 * by, top + 9 * by, by, &notes.notes[0].label );       // what the slot has now
    Lower_Write( to, x + 8 * by, top + 19 * by, LETTERS_WHITE, notes.notes[0].text );
    for ( step = ( h - 42 ) / ( notes.count - 1 ), step = step > VALUE_MOST ? VALUE_MOST : step, i = 1; i < notes.count; i++ ) {
        int y = top + ( 36 + ( i - 1 ) * step ) * by;

        Lower_Sprite( to, x + 8 * by, y + 2 * by, by, &notes.notes[i].label );
        Lower_Write( to, x + 36 * by, y, LETTERS_WHITE, notes.notes[i].text );
        Lower_Write( to, x + ( NOTES_W - 7 - (int)strlen( notes.notes[i].next ) * MENU_LETTER_STEP ) * by, y, notes.notes[i].isBetter ? BETTER : WORSE, notes.notes[i].next );
    }
}

static int MakeBoard( const lowerSheet_t *to )
{
    lowerSheet_t on = *to;

    if ( boardW != to->w || boardH != to->h || !board ) {
        free( board );
        board = malloc( to->w * to->h * sizeof( *board ) );
        boardW = to->w;
        boardH = to->h;
        boardKey = 0;
    }
    if ( !board ) {
        return -1;
    }
    if ( boardKey == BoardKey() ) {
        return 0;
    }
    on.dots = board;
    Lower_Fill( &on, 0, 0, on.w, on.h, LOWER_BACK );
    if ( IsBeside() ) {
        DrawSide( &on );
    } else {
        DrawHead( &on );
    }
    DrawNotes( &on );
    DrawHelp( &on );
    boardKey = BoardKey();
    return 1;
}

/* ===== The page ===== */

// It is there again, perhaps after a target was asked for: as it was, as far as the cursor can be seen then.
void LowerList_Return( void )
{
    hasBeenAway = 1;
    speed = 0;
}

int LowerList_IsShown( void )
{
    return LowerList_Kind() != LIST_NONE;
}

static unsigned Key( const lowerSheet_t *to )
{
    layout_t    how;
    unsigned    sums[6];
    int         i;

    LowerList_Read( &list );
    if ( list.kind == LIST_NONE ) {
        return 0;
    }
    LowerList_ReadNotes( &notes );
    LowerMenu_Read( &asked );
    RunOn();
    Follow( to );
    how = making = LayOut( to );
    ReadOptions( &how, to );
    LookAway( &how, to );
    sums[0] = BoardKey();
    sums[1] = how.offset;
    sums[2] = list.chosen << 16 | ( list.held & 0xFFFF );
    sums[3] = LowerTouch_Key();
    sums[4] = LowerTouch_PressedLine();
    for ( sums[5] = LOWER_SUM, i = FirstSeen( &how ); i < EndSeen( &how ); i++ ) {
        sums[5] = Lower_Sum( sums[5], &optionKeys[i % CELLS], sizeof( *optionKeys ) );
    }
    return Lower_Sum( LOWER_SUM, sums, sizeof( sums ) );
}

static void Begin( const lowerSheet_t *to )
{
    (void)to;
}

static void JoinShare( const void *on, int who, int row, int end )
{
    const lowerSheet_t  *to = on;
    int                 w = CellW( &layout, to ), h = CellH( &layout, to ), first = FirstSeen( &layout ), last = EndSeen( &layout ), i;

    (void)who;
    for ( ; row < end; row++ ) {
        unsigned    *line = &to->dots[row * to->w];
        int         y = row - layout.y + layout.offset, number = y / layout.rowH * layout.list.cols;

        memcpy( line, &board[row * to->w], to->w * sizeof( *line ) );
        if ( row < layout.y || row >= layout.y + layout.h || y % layout.rowH >= h ) {
            continue;
        }
        for ( i = number; i < number + layout.list.cols && i < last; i++ ) {
            if ( i >= first && cells[i % CELLS].key ) {
                memcpy( &line[layout.x + ( i - number ) * layout.cellW], &cells[i % CELLS].dots[y % layout.rowH * w], w * sizeof( *line ) );
            }
        }
    }
}

static void Mark( const lowerSheet_t *to, int number, int line, unsigned colour )
{
    lowerSheet_t    on = *to;
    int             y;

    if ( number < 0 || number >= layout.rows * layout.list.cols ) {
        return;
    }
    // only within the place of the list: a sheet of that part of the picture
    on.dots += layout.y * to->w;
    on.h = layout.h;
    y = number / layout.list.cols * layout.rowH - layout.offset;
    Lower_Edge( &on, layout.x + number % layout.list.cols * layout.cellW, y, CellW( &layout, to ), CellH( &layout, to ), line, colour );
}

static void DrawBar( const lowerSheet_t *to )
{
    int by = to->by, all = layout.rows * layout.rowH - GAP * by, x = layout.x + layout.w + by, h, y;

    if ( all <= layout.h ) {
        return;
    }
    h = layout.h * layout.h / all;
    h = h < 8 * by ? 8 * by : h;
    y = layout.y + ( layout.h - h ) * layout.offset / ( all - layout.h );
    Lower_Fill( to, x, layout.y, BAR_W * by, layout.h, 0x000000 );
    Lower_Fill( to, x + by, y + by, ( BAR_W - 2 ) * by, h - 2 * by, 0xB0A070 );
}

static void Join( const lowerSheet_t *to )
{
    int by = to->by, i;

    layout = making;
    Rows_Do( JoinShare, to, to->h, 64 );
    Mark( to, layout.list.held, 4 * by, HELD );      // both can be seen when it is the same one
    Mark( to, layout.list.chosen, 2 * by, CHOSEN );
    Mark( to, LowerTouch_PressedLine(), by, PRESSED );
    DrawBar( to );
    for ( i = 0; i < layout.buttonCount; i++ ) {
        const lowerButton_t *b = &layout.buttons[i];

        LowerTouch_DrawButton( to, b );
        if ( b->what == ON_TRADE && layout.isTrading ) {
            Lower_Edge( to, b->x, b->y, b->w, b->h, 3 * by, HELD );
        }
    }
}

static lowerStep_t Step( const lowerSheet_t *to )
{
    unsigned    began = Clock_Microseconds();
    int         i, made;

    if ( list.kind == LIST_NONE || ( made = MakeBoard( to ) ) < 0 ) {
        return STEP_GIVEN_UP;
    }
    for ( i = FirstSeen( &making ); i < EndSeen( &making ); i++ ) {
        if ( made && Clock_Microseconds() - began > STEP_AT_MOST ) {
            return STEP_MORE;
        }
        made |= MakeCell( &making, to, i ) > 0;
    }
    if ( made && Clock_Microseconds() - began > STEP_AT_MOST ) {
        return STEP_MORE;
    }
    Join( to );
    return STEP_DONE;
}

static lowerSpot_t At( const lowerSheet_t *to, int x, int y )
{
    lowerSpot_t on = { ON_NOTHING, 0 };
    int         i;

    (void)to;
    for ( i = 0; i < layout.buttonCount; i++ ) {
        const lowerButton_t *b = &layout.buttons[i];

        if ( x >= b->x && x < b->x + b->w && y >= b->y && y < b->y + b->h ) {
            on.what = b->what;
            return on;
        }
    }
    if ( layout.rowH && x >= layout.x && x < layout.x + layout.w && y >= layout.y && y < layout.y + layout.h ) {
        i = ( y - layout.y + layout.offset ) / layout.rowH * layout.list.cols + ( x - layout.x ) / layout.cellW;
        if ( i < layout.rows * layout.list.cols && i < layout.list.count ) {
            on.what = ON_LINE;
            on.number = i;
        }
    }
    return on;
}

const lowerPage_t lowerListPage = { Key, NULL, Begin, Step, 30000, NULL, NULL, At };

void LowerList_Forget( void )
{
    int i;

    for ( i = 0; i < CELLS; i++ ) {
        free( cells[i].dots );
    }
    free( board );
    board = NULL;
    memset( cells, 0, sizeof( cells ) );
    memset( &layout, 0, sizeof( layout ) );
    offset = speed = lastWhich = 0;              // it begins where the game's window is
}
