// lowerbattle.c -- the second screen in a battle: the monsters at the top, the party at the bottom, and between them the menu of the battle, as large as it
// fits
//
// The cards are the port's own. Of a monster they have what the player may see by the settings: its name always, for the game shows that too; the
// bar, the number and the mark of its weakness by "Enemy HP bars" and "Enemy weakness" (hpbars.c). Whoever the cursor points at has a bright edge.
//
// The menu is the game's: the ring of commands and the windows that open from it. They are drawn a second time, out of the list the game
// has just drawn, into a copy of the console's video memory (List_DrawInto, port/psyq/libgpu.c), and then enlarged. So it is always what the game has there,
// letter for letter. Its messages, the name of a skill or what a victory brings, are not here but above, where the player looks then (user, 2026-12-26).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "lowertouch.h"
#include "setmenu.h"
#include "weakmarks.h"
#include "../psyq/wide.h"

#define COLS            3                       // cards beside each other. All sizes here are the console's dots
#define CARD_W          101
#define CARD_GAP        2
#define CARD_H          39
#define MEMBER_H        66
#define EDGE            2
#define CHOSEN          0xFFE070
#define FORCE_COLOUR    0x60B8F8
#define FORCE_FULL      0xF8F8F8
#define BACK15          ( 2 | 2 << 5 | 3 << 10 )        // LOWER_BACK in the console's colours

typedef struct {
    lowerMonster_t  of;
    hpTold_t        told;
} foe_t;

typedef struct {
    lowerMember_t   of;
    hpTold_t        told;
} friend_t;

static foe_t        foes[LOWER_MONSTERS];
static friend_t     friends[PARTY_MOST];
static int          foeCount, friendCount;

static unsigned     *board;                     // the cards, w x h of the screen; the menu's place is empty
static int          boardW, boardH, boardRows;
static unsigned     foesDrawn, friendsDrawn;    // the sums of what is on it
static int          step;

/* ===== The menu ===== */

#define MENU_W          320
#define MENU_H          240
#define TAKE_EVERY      2                       // vertical blanks

typedef struct {
    unsigned short  dots[MENU_H][MENU_W];       // what has been taken: w x h
    int             x, y, w, h;                 // on the game's picture; w is 0: there is none
} piece_t;

static unsigned short   ( *copy )[VRAM_W];      // of the console's video memory
static piece_t          menu, help;             // the ring or the windows, and the line that explains
static unsigned         menuSum;
static int              takenAt;

static int Between( int value, int least, int most )
{
    return value < least ? least : value > most ? most : value;
}

static void Clear( int x, int y, const cover_t *of )
{
    int row, i;

    for ( row = y + of->y0; row < y + of->y1; row++ ) {
        for ( i = of->x0; i < of->x1; i++ ) {
            copy[row][x + i] = BACK15;
        }
    }
}

static void TakePiece( int x, int y, const cover_t *of, piece_t *to )
{
    int row;

    to->x = of->x0;
    to->y = of->y0;
    to->w = of->x1 - of->x0;
    to->h = of->y1 - of->y0;
    menuSum = Lower_Sum( menuSum, &to->x, 4 * sizeof( int ) );
    for ( row = 0; row < to->h; row++ ) {
        memcpy( to->dots[row], &copy[y + of->y0 + row][x + of->x0], to->w * sizeof( **to->dots ) );
        menuSum = Lower_Sum( menuSum, to->dots[row], to->w * sizeof( **to->dots ) );
    }
}

static cover_t OnPicture( cover_t c )
{
    c.x0 = Between( c.x0, 0, MENU_W );
    c.x1 = Between( c.x1, 0, MENU_W );
    c.y0 = Between( c.y0, 0, MENU_H );
    c.y1 = Between( c.y1, 0, MENU_H );
    return c;
}

void LowerBattle_Take( void )
{
    cover_t     around, text;
    int         x, y, row, last, now = Clock_HostVBlanks();

    if ( !Lower_ReadMenu( &around, &text ) ) {
        menu.w = help.w = 0;
        return;
    }
    if ( menu.w && (unsigned)( now - takenAt ) < TAKE_EVERY ) {
        return;
    }
    if ( !copy && !( copy = malloc( VRAM_H * sizeof( *copy ) ) ) ) {
        return;
    }
    takenAt = now;
    around = OnPicture( around );
    text = OnPicture( text );
    last = around.y1 > text.y1 ? around.y1 : text.y1;
    List_Origin( &x, &y );
    if ( x < 0 || y < 0 || x + MENU_W > VRAM_W || y + last > VRAM_H ) {
        return;
    }
    Laid_Read( x + MENU_W, 0, VRAM_W - 1, VRAM_H - 1 );         // the letters, the windows and their colours
    Laid_Read( 0, 2 * MENU_H, VRAM_W - 1, VRAM_H - 1 );         // below the game's two pictures: the colours of its small icons
    for ( row = 0; row < VRAM_H; row++ ) {
        int from = row < 2 * MENU_H ? x + MENU_W : 0;

        memcpy( &copy[row][from], &vram[row][from], ( VRAM_W - from ) * sizeof( **copy ) );
    }
    Clear( x, y, &around );
    Clear( x, y, &text );
    List_DrawInto( copy, Lower_IsMenus );
    menuSum = LOWER_SUM;
    TakePiece( x, y, &around, &menu );
    TakePiece( x, y, &text, &help );
}

/* ===== The cards ===== */

static void Dim( const lowerSheet_t *to, int x, int y, int w, int h )
{
    int i, j;

    for ( j = y; j < y + h && j < to->h; j++ ) {
        for ( i = x; i < x + w && i < to->w; i++ ) {
            to->dots[j * to->w + i] = to->dots[j * to->w + i] >> 1 & 0x7F7F7F;
        }
    }
}

static void PutMark( const lowerSheet_t *to, int element, int left, int top )
{
    int by = to->by < FINE_MOST ? to->by : FINE_MOST, x, y, i;

    for ( y = 0; y < MARK_SIDE * by && top + y < to->h; y++ ) {
        for ( x = 0; x < MARK_SIDE * by && left + x < to->w; x++ ) {
            const markDot_t *dot = WeakMarks_Dot( element, by, x, y );
            unsigned        *at = &to->dots[( top + y ) * to->w + left + x], result = 0;

            for ( i = 0; i < 24 && dot->part; i += 8 ) {
                result |= ( ( dot->colour >> i & 0xFF ) * dot->part + ( *at >> i & 0xFF ) * ( 256 - dot->part ) ) >> 8 << i;
            }
            *at = dot->part ? result : *at;
        }
    }
}

static void DrawFoe( const lowerSheet_t *to, const foe_t *foe, int x, int y )
{
    int by = to->by, right = x + ( CARD_W - 7 ) * by, element, at = x + 6 * by;

    SetMenu_WriteWindow( to->dots, to->w, to->h, x, y, by, CARD_W, CARD_H );
    Lower_Write( to, x + 7 * by, y + 5 * by, LETTERS_WHITE, foe->of.name );
    if ( foe->told.isThere && foe->told.hasBar ) {
        Lower_Bar( to, x + 7 * by, y + 18 * by, ( CARD_W - 14 ) * by, 5 * by, foe->told.part );
    }
    if ( foe->told.isThere && foe->told.hasNumber ) {
        Lower_WriteHp( to, right, y + 23 * by, foe->told.hp, foe->told.maxHp );
    }
    for ( element = 0; foe->told.isThere && element < MARKS; element++ ) {
        if ( foe->told.weak >> element & 1 ) {
            PutMark( to, element, at, y + 23 * by );
            at += MARK_SIDE * by;
        }
    }
    if ( foe->of.isPointedAt ) {
        Lower_Edge( to, x, y, CARD_W * by, CARD_H * by, EDGE * by, CHOSEN );
    }
}

static void DrawForce( const lowerSheet_t *to, const lowerMember_t *who, int x, int y )
{
    int by = to->by, w = 15, i;

    for ( i = 0; i < 4; i++ ) {
        int has = Between( who->force - i * 25, 0, 25 );

        Lower_Fill( to, x + i * ( w + 1 ) * by, y, w * by, 4 * by, 0x000000 );
        Lower_Fill( to, x + ( i * ( w + 1 ) + 1 ) * by, y + by, ( w - 2 ) * by, 2 * by, 0x383840 );
        Lower_Fill( to, x + ( i * ( w + 1 ) + 1 ) * by, y + by, ( w - 2 ) * by * has / 25, 2 * by, has == 25 ? FORCE_FULL : FORCE_COLOUR );
    }
}

static void DrawFriend( const lowerSheet_t *to, const friend_t *who, int x, int y )
{
    const lowerMember_t *of = &who->of;
    int                 by = to->by, right = x + ( CARD_W - 6 ) * by, left = x + 32 * by;
    int                 hp = who->told.isThere ? who->told.hp : of->hp;
    float               part = who->told.isThere ? who->told.part : of->maxHp > 0 ? (float)of->hp / of->maxHp : 0;

    SetMenu_WriteWindow( to->dots, to->w, to->h, x, y, by, CARD_W, MEMBER_H );
    SetMenu_WriteFace( to->dots, to->w, to->h, x + 6 * by, y + 6 * by, by, of->look );
    if ( who->told.isThere && who->told.hasFallen ) {
        Dim( to, x + 6 * by, y + 6 * by, FACE_W * by, FACE_H * by );
    }
    Lower_Write( to, left, y + 5 * by, LETTERS_WHITE, of->name );
    Lower_WriteHp( to, right, y + 17 * by, hp, of->maxHp );
    Lower_Bar( to, left, y + 30 * by, ( CARD_W - 38 ) * by, 5 * by, part );
    Lower_Write( to, left, y + 35 * by, LETTERS_WHITE, "MP" );
    Lower_WriteHp( to, right, y + 35 * by, of->mp, of->maxMp );
    DrawForce( to, of, left, y + 49 * by );
    Lower_States( to, x + 7 * by, y + 54 * by, of->states, 8 );
    if ( of->isChoosing || of->isPointedAt ) {
        Lower_Edge( to, x, y, CARD_W * by, MEMBER_H * by, EDGE * by, CHOSEN );
    }
}

/* ===== The page ===== */

static int RowsOf( int count )
{
    return ( count + COLS - 1 ) / COLS;
}

// Where the card number i of count is. Only the first row may not be full, and then it stands in the middle: so the cursor, which begins with the last
// card, goes along the lowest row first.
static int RowOf( int i, int count )
{
    return ( i + RowsOf( count ) * COLS - count ) / COLS;
}

static int LeftOf( const lowerSheet_t *to, int i, int count )       // in the screen's dots
{
    int missing = RowsOf( count ) * COLS - count, isFirst = RowOf( i, count ) == 0, inRow = isFirst ? COLS - missing : COLS;
    int all = inRow * CARD_W + ( inRow - 1 ) * CARD_GAP;

    return ( to->w - all * to->by ) / 2 + ( isFirst ? i : ( i + missing ) % COLS ) * ( CARD_W + CARD_GAP ) * to->by;
}

/* ===== Where all of it is ===== */

#define KEY_W        66                      // of the console's dots: "Speed 4x" fits
#define KEY_H        28
#define BUTTONS         4
#define RING_MOST       3                       // times as large as the letters of the cards: an icon is 12 mm on the AYN Thor

typedef struct {
    int             by, left, top;              // dots of the screen for one of the game's, 0: it is not there; and the corner
} placed_t;

typedef struct {
    lowerAsked_t    asked;
    int             areFoesAway;                // a window of a list needs their place, and nobody is to be chosen
    placed_t        menu, help;
    lowerButton_t   buttons[BUTTONS];
    int             buttonCount;
} layout_t;

static layout_t     layout;                     // of the picture that is shown
static lowerAsked_t asked;                      // now

static int FoesEnd( const lowerSheet_t *to )
{
    return ( RowsOf( foeCount ) * ( CARD_H + CARD_GAP ) + CARD_GAP ) * to->by;
}

static int FriendsTop( const lowerSheet_t *to )
{
    return to->h - ( MEMBER_H + 2 * CARD_GAP ) * to->by;
}

static int LeastOf( int a, int b )
{
    return a < b ? a : b;
}

// The largest size, most at most, with which both pieces are no larger than w x h together; the explaining line stays as small as the cards' letters. 0: none.
static int SizeFor( const lowerSheet_t *to, int w, int h, int most, int hasHelp )
{
    int by;

    for ( by = most; by > 0; by-- ) {
        int helpBy = hasHelp ? LeastOf( by, to->by ) : 0;

        if ( menu.w * by <= w && help.w * helpBy <= to->w && menu.h * by + help.h * helpBy <= h ) {
            return by;
        }
    }
    return 0;
}

static void PutButton( layout_t *how, const lowerSheet_t *to, lowerOn_t what, int isRight, int y )
{
    int             w = KEY_W * to->by;
    lowerButton_t   button = { what, isRight ? to->w - w - CARD_GAP * to->by : CARD_GAP * to->by, y, w, KEY_H * to->by };

    how->buttons[how->buttonCount++] = button;
}

// The ring is in the middle between the monsters and the party, as large as it can be, and the buttons on both sides of it. Below a window of a list, which is
// nearly as wide as the screen, there are only "Back" and "OK". They all hang on the party's cards, which never move.
static layout_t LayOut( const lowerSheet_t *to )
{
    layout_t    how = { .asked = asked };
    int         by = to->by, top = FoesEnd( to ), bottom = FriendsTop( to ), lower = bottom - ( KEY_H + 1 ) * by, upper = lower - ( KEY_H + 2 ) * by;
    int         isList = asked.what == ASKS_LINE, hasMenu = menu.w > 0, hasHelp = help.w > 0, all;

    if ( isList ) {
        PutButton( &how, to, ON_BACK, 0, lower );
        PutButton( &how, to, ON_YES, 1, lower );
        bottom = lower;
        how.menu.by = hasMenu ? SizeFor( to, to->w, bottom - top, by + by / 2, hasHelp ) : 0;
        if ( hasMenu && how.menu.by < by ) {
            how.areFoesAway = 1;
            top = 0;
            how.menu.by = SizeFor( to, to->w, bottom - top, by + by / 2, hasHelp );
        }
    } else {
        PutButton( &how, to, ON_SPEED, 0, upper );
        if ( asked.canGoBack ) {
            PutButton( &how, to, ON_BACK, 0, lower );
        }
        PutButton( &how, to, ON_STATES, 1, upper );
        PutButton( &how, to, ON_QUICK, 1, lower );
        how.menu.by = hasMenu ? SizeFor( to, to->w - 2 * ( KEY_W + 2 * CARD_GAP ) * by, bottom - top, RING_MOST * by, 0 ) : 0;
    }
    if ( hasMenu && !how.menu.by ) {
        return how;                             // so small a screen is none
    }
    how.help.by = hasMenu && hasHelp ? LeastOf( how.menu.by, by ) : 0;
    all = menu.h * how.menu.by + ( isList ? help.h * how.help.by : 0 );
    how.menu.left = ( to->w - menu.w * how.menu.by ) / 2;
    how.menu.top = top + ( bottom - top - all ) / 2;
    how.help.left = ( to->w - help.w * how.help.by ) / 2;
    how.help.top = isList ? how.menu.top + menu.h * how.menu.by : 0;        // for the ring it lies over the monsters: so the ring stays as it is, and no hand covers it
    return how;
}

static unsigned FoesKey( void )
{
    return Lower_Sum( Lower_Sum( LOWER_SUM, &foeCount, sizeof( foeCount ) ), foes, foeCount * sizeof( *foes ) );
}

static unsigned FriendsKey( void )
{
    return Lower_Sum( Lower_Sum( LOWER_SUM, &friendCount, sizeof( friendCount ) ), friends, friendCount * sizeof( *friends ) );
}

static unsigned Key( const lowerSheet_t *to )
{
    static lowerMonster_t   monsters[LOWER_MONSTERS];
    static lowerMember_t    party[PARTY_MOST];
    unsigned                sums[5];
    int                     i;

    (void)to;
    foeCount = Lower_ReadMonsters( monsters );
    friendCount = Lower_ReadParty( party );
    for ( i = 0; i < foeCount; i++ ) {
        foes[i].of = monsters[i];
        foes[i].told = *HpBars_Told( monsters[i].figure );
        if ( !foes[i].told.hasBar && !foes[i].told.hasNumber ) {        // what the player does not see must not count as something new
            foes[i].told.hp = 0;
            foes[i].told.part = 0;
        }
    }
    for ( i = 0; i < friendCount; i++ ) {
        friends[i].of = party[i];
        friends[i].told = *HpBars_Told( party[i].who );
    }
    sums[0] = FoesKey();
    sums[1] = FriendsKey();
    LowerMenu_Read( &asked );
    sums[2] = menu.w ? menuSum : 0;
    sums[3] = asked.what << 1 | asked.canGoBack;
    sums[4] = LowerTouch_Key();
    return Lower_Sum( LOWER_SUM, sums, sizeof( sums ) );
}

static void Begin( const lowerSheet_t *to )
{
    if ( boardW != to->w || boardH != to->h || !board ) {
        free( board );
        board = malloc( to->w * to->h * sizeof( *board ) );
        boardW = to->w;
        boardH = to->h;
        foesDrawn = friendsDrawn = 0;
        if ( board ) {
            lowerSheet_t on = { board, to->w, to->h, to->by };

            Lower_Fill( &on, 0, 0, to->w, to->h, LOWER_BACK );
        }
    }
    step = 0;
}

static unsigned Colour24( unsigned c )
{
    unsigned r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;

    return ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

static void JoinPiece( const lowerSheet_t *to, const piece_t *of, const placed_t *at, int row )
{
    int         from = at->by ? row - at->top : -1, x, i;
    unsigned    *dots = &to->dots[row * to->w + at->left];

    if ( from < 0 || from >= of->h * at->by ) {
        return;
    }
    for ( x = 0; x < of->w; x++ ) {
        unsigned colour = of->dots[from / at->by][x];

        for ( colour = colour == BACK15 ? LOWER_BACK : Colour24( colour ), i = 0; i < at->by; i++ ) {
            *dots++ = colour;
        }
    }
}

static void JoinShare( const void *on, int who, int row, int end )
{
    const lowerSheet_t  *to = on;
    int                 w = to->w, i, below = layout.areFoesAway ? FoesEnd( to ) : 0;

    (void)who;
    for ( ; row < end; row++ ) {
        unsigned *line = &to->dots[row * w];

        memcpy( line, &board[row * w], w * sizeof( *line ) );
        for ( i = 0; i < w && row < below; i++ ) {
            line[i] = LOWER_BACK;
        }
        JoinPiece( to, &menu, &layout.menu, row );
        JoinPiece( to, &help, &layout.help, row );
    }
}

// The cards, the menu and the buttons.
static void Join( const lowerSheet_t *to )
{
    int i;

    layout = LayOut( to );
    Rows_Do( JoinShare, to, to->h, 64 );
    for ( i = 0; i < layout.buttonCount; i++ ) {
        LowerTouch_DrawButton( to, &layout.buttons[i], 0 );
    }
}

static lowerStep_t Step( const lowerSheet_t *to )
{
    lowerSheet_t    on = { board, to->w, to->h, to->by };
    int             i, by = to->by;

    if ( !board ) {
        return STEP_GIVEN_UP;
    }
    if ( step == 0 ) {
        step = 1;
        if ( foesDrawn != FoesKey() ) {
            int rows = RowsOf( foeCount );

            Lower_Fill( &on, 0, 0, to->w, ( rows > boardRows ? rows : boardRows ) * ( CARD_H + CARD_GAP ) * by + CARD_GAP * by, LOWER_BACK );
            for ( i = 0; i < foeCount; i++ ) {
                DrawFoe( &on, &foes[i], LeftOf( to, i, foeCount ), ( CARD_GAP + RowOf( i, foeCount ) * ( CARD_H + CARD_GAP ) ) * by );
            }
            boardRows = rows;
            foesDrawn = FoesKey();
            return STEP_MORE;
        }
    }
    if ( step == 1 ) {
        step = 2;
        if ( friendsDrawn != FriendsKey() ) {
            int top = to->h - ( MEMBER_H + CARD_GAP ) * by;

            Lower_Fill( &on, 0, top, to->w, to->h - top, LOWER_BACK );
            for ( i = 0; i < friendCount; i++ ) {
                DrawFriend( &on, &friends[i], LeftOf( to, i, friendCount ), top );
            }
            friendsDrawn = FriendsKey();
            return STEP_MORE;
        }
    }
    Join( to );
    return STEP_DONE;
}

/* ===== A finger ===== */

static int IsWithin( int x, int y, int left, int top, int w, int h )
{
    return x >= left && x < left + w && y >= top && y < top + h;
}

// The place of the target whose card is there; -1: none.
static int CardAt( const lowerSheet_t *to, int x, int y )
{
    int by = to->by, i;

    for ( i = 0; i < foeCount && layout.asked.what == ASKS_MONSTER; i++ ) {
        if ( IsWithin( x, y, LeftOf( to, i, foeCount ), ( CARD_GAP + RowOf( i, foeCount ) * ( CARD_H + CARD_GAP ) ) * by, CARD_W * by, CARD_H * by ) ) {
            return foes[i].of.place;
        }
    }
    for ( i = 0; i < friendCount && layout.asked.what == ASKS_MEMBER; i++ ) {
        if ( IsWithin( x, y, LeftOf( to, i, friendCount ), to->h - ( MEMBER_H + CARD_GAP ) * by, CARD_W * by, MEMBER_H * by ) ) {
            return friends[i].of.place;
        }
    }
    return -1;
}

static lowerSpot_t At( const lowerSheet_t *to, int x, int y )
{
    const placed_t  *at = &layout.menu;
    lowerSpot_t     on = { ON_NOTHING, 0 };
    int             i;

    for ( i = 0; i < layout.buttonCount; i++ ) {
        const lowerButton_t *b = &layout.buttons[i];

        if ( IsWithin( x, y, b->x, b->y, b->w, b->h ) ) {
            on.what = b->what;
            return on;
        }
    }
    on.number = CardAt( to, x, y );
    if ( on.number >= 0 ) {
        on.what = ON_CARD;
        return on;
    }
    if ( at->by && ( layout.asked.what == ASKS_ICON || layout.asked.what == ASKS_LINE ) ) {
        on.number = LowerMenu_At( menu.x + ( x - at->left + 64 * at->by ) / at->by - 64, menu.y + ( y - at->top + 64 * at->by ) / at->by - 64 );
        on.what = on.number < 0 ? ON_NOTHING : layout.asked.what == ASKS_ICON ? ON_ICON : ON_LINE;
    }
    return on;
}

const lowerPage_t lowerBattlePage = { Key, NULL, Begin, Step, 30000, NULL, NULL, At };

void LowerBattle_Forget( void )
{
    free( board );
    free( copy );
    board = NULL;
    copy = NULL;
    menu.w = help.w = boardRows = 0;
    memset( &layout, 0, sizeof( layout ) );
    memset( &asked, 0, sizeof( asked ) );
}

int LowerBattle_HasMenu( void )
{
    return menu.w != 0 || asked.what != ASKS_NOTHING;
}
