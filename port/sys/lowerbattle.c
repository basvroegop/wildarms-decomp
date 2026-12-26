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
#include "lowerpage.h"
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

static unsigned short   ( *copy )[VRAM_W];      // of the console's video memory
static unsigned short   menuDots[MENU_H][MENU_W];       // what has been taken: menuW x menuH
static int              menuW, menuH;           // 0: there is none
static unsigned         menuSum;
static int              takenAt;

static int Between( int value, int least, int most )
{
    return value < least ? least : value > most ? most : value;
}

void LowerBattle_Take( void )
{
    cover_t     around;
    int         x, y, row, now = Clock_HostVBlanks();

    if ( !Lower_ReadMenu( &around ) ) {
        menuW = 0;
        return;
    }
    if ( menuW && (unsigned)( now - takenAt ) < TAKE_EVERY ) {
        return;
    }
    if ( !copy && !( copy = malloc( VRAM_H * sizeof( *copy ) ) ) ) {
        return;
    }
    takenAt = now;
    around.x0 = Between( around.x0, 0, MENU_W );
    around.x1 = Between( around.x1, 0, MENU_W );
    around.y0 = Between( around.y0, 0, MENU_H );
    around.y1 = Between( around.y1, 0, MENU_H );
    List_Origin( &x, &y );
    if ( x < 0 || y < 0 || x + MENU_W > VRAM_W || y + around.y1 > VRAM_H ) {
        return;
    }
    Laid_Read( x + MENU_W, 0, VRAM_W - 1, VRAM_H - 1 );         // the letters, the windows and their colours
    Laid_Read( 0, 2 * MENU_H, VRAM_W - 1, VRAM_H - 1 );         // below the game's two pictures: the colours of its small icons
    for ( row = 0; row < VRAM_H; row++ ) {
        int from = row < 2 * MENU_H ? x + MENU_W : 0;

        memcpy( &copy[row][from], &vram[row][from], ( VRAM_W - from ) * sizeof( **copy ) );
    }
    for ( row = y + around.y0; row < y + around.y1; row++ ) {
        int i;

        for ( i = around.x0; i < around.x1; i++ ) {
            copy[row][x + i] = BACK15;
        }
    }
    List_DrawInto( copy, Lower_IsMenus );
    menuW = around.x1 - around.x0;
    menuH = around.y1 - around.y0;
    menuSum = Lower_Sum( LOWER_SUM, &around, sizeof( around ) );
    for ( row = 0; row < menuH; row++ ) {
        memcpy( menuDots[row], &copy[y + around.y0 + row][x + around.x0], menuW * sizeof( **menuDots ) );
        menuSum = Lower_Sum( menuSum, menuDots[row], menuW * sizeof( **menuDots ) );
    }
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
    unsigned                sums[3];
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
    sums[2] = menuW ? menuSum : 0;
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

typedef struct {
    const lowerSheet_t  *to;
    int                 left, top, by;          // of the menu, by dots for one of its
} joining_t;

static unsigned Colour24( unsigned c )
{
    unsigned r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;

    return ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

static void JoinShare( const void *on, int who, int row, int end )
{
    const joining_t *in = on;
    int             w = in->to->w, x, i;

    (void)who;
    for ( ; row < end; row++ ) {
        unsigned    *to = &in->to->dots[row * w];
        int         from = in->by ? row - in->top : -1;

        memcpy( to, &board[row * w], w * sizeof( *to ) );
        if ( from < 0 || from >= menuH * in->by ) {
            continue;
        }
        to += in->left;
        for ( x = 0; x < menuW; x++ ) {
            unsigned colour = menuDots[from / in->by][x];

            for ( colour = colour == BACK15 ? LOWER_BACK : Colour24( colour ), i = 0; i < in->by; i++ ) {
                *to++ = colour;
            }
        }
    }
}

// The cards and the menu, as large as it can be without covering one. It keeps its size as long as it can: a window of a list has as many dots as it has
// rows, and the ring fewer than all of them.
static void Join( const lowerSheet_t *to )
{
    joining_t   in = { .to = to };
    int         top = ( RowsOf( foeCount ) * ( CARD_H + CARD_GAP ) + CARD_GAP ) * to->by, bottom = to->h - ( MEMBER_H + 2 * CARD_GAP ) * to->by;

    if ( menuW ) {
        int across = to->w / menuW, down = ( bottom - top ) / menuH;

        in.by = Between( across < down ? across : down, 1, to->by + to->by / 2 );
        in.left = ( to->w - menuW * in.by ) / 2;
        in.top = top + ( bottom - top - menuH * in.by ) / 2;
        in.by = in.left < 0 || in.top < 0 || in.top + menuH * in.by > to->h ? 0 : in.by;
    }
    Rows_Do( JoinShare, &in, to->h, 64 );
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

const lowerPage_t lowerBattlePage = { Key, NULL, Begin, Step, 30000 };

void LowerBattle_Forget( void )
{
    free( board );
    free( copy );
    board = NULL;
    copy = NULL;
    menuW = boardRows = 0;
}

int LowerBattle_HasMenu( void )
{
    return menuW != 0;
}
