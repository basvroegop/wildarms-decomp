// hpbars.c -- a small bar at each enemy in a battle, with the HP it has left. An option that is off at first (enemyBars)
//
// The bars are drawn over the picture on its way to the screen, like the small map (minimap.c): the game does not know of them, and neither
// the console's memory nor its video memory has them. Where the enemies are and what lies over them comes from port/game/enemies.c.
//
// The game is one picture ahead of the screen, so what is read waits for its picture. A picture between two of the game's
// (port/psyq/middle.c) has the bars between their places in those two.
//
// The bar must not tell a blow before the game does. The game takes the HP off one picture after its number appears, and the number then
// still grows for some pictures. So the bar goes by the HP of a few pictures ago, and glides there.
//
// "After Analyze": the monsters whose HP that spell has told the player once, in this game. seen.c keeps them, beside the save. It is noted
// whatever the option is set to. Of a boss the spell only says "?????", so a boss has no bar then.
#include <string.h>
#include "port.h"
#include "seen.h"
#include "../include/enemies.h"
#include "../include/state.h"
#include "../psyq/middle.h"

int                 enemyBars;                  // BARS_OFF, BARS_ANALYZED or BARS_ALWAYS

enum { BARS_OFF, BARS_ANALYZED, BARS_ALWAYS };

#define BEHIND          8                       // pictures that the bar is later than the HP: then the number stands there
#define GLIDE           5                       // it goes a fifth of the rest in each picture,
#define GLIDE_LEAST     0.01f                   // and at least so much of the whole bar

#define BAR_H           4                       // of the console's dots: a dark edge, two rows, a dark edge
#define BAR_ABOVE       2                       // free dots between it and the enemy's head
#define TOP_LEAST       18                      // the rows of the picture between which it stays. Most televisions hid what is beyond,
#define BOTTOM_MOST     222                     // and the game leaves some of it black

#define EDGE            0x101018
#define EMPTY           0x383840

typedef struct {
    int     w;                                  // across, with its edges; 0: there is none
    float   x, y;                               // its upper left corner, in the console's dots from the corner of the game's picture
    float   part;                               // of the HP that is left; 1 only when all of it is
} bar_t;

typedef struct {
    bar_t   bars[ENEMIES_MOST];
    cover_t covers[COVERS_MOST];
    int     coverCount;
    fade_t  fade;
} picture_t;

static picture_t    pictures[4];
// of the game's picture, of the one before, on the screen, and of the one that was there before that
static picture_t    *next = &pictures[0], *ready = &pictures[1], *shown = &pictures[2], *gone = &pictures[3];

/* ===== How much is left ===== */

typedef struct {
    int     isThere, kind, maxHp;
    int     hp[BEHIND];                         // of the last pictures, the newest first
    float   part;                               // that the bar shows
} left_t;

static left_t       lefts[ENEMIES_MOST];

static float Follow( left_t *left, const enemy_t *enemy )
{
    float   to, step;
    int     i;

    if ( !left->isThere || left->kind != enemy->kind || left->maxHp != enemy->maxHp ) {     // another one stands there now
        left->isThere = 1;
        left->kind = enemy->kind;
        left->maxHp = enemy->maxHp;
        for ( i = 0; i < BEHIND; i++ ) {
            left->hp[i] = enemy->hp;
        }
        left->part = enemy->maxHp > 0 ? (float)enemy->hp / enemy->maxHp : 0;
    }
    to = left->maxHp > 0 ? (float)left->hp[BEHIND - 1] / left->maxHp : 0;
    memmove( &left->hp[1], &left->hp[0], ( BEHIND - 1 ) * sizeof( left->hp[0] ) );
    left->hp[0] = enemy->hp;
    step = ( to > left->part ? to - left->part : left->part - to ) / GLIDE;
    step = step > GLIDE_LEAST ? step : GLIDE_LEAST;
    if ( to > left->part ) {
        left->part = left->part + step < to ? left->part + step : to;
    } else {
        left->part = left->part - step > to ? left->part - step : to;
    }
    return left->part;
}

/* ===== At each picture of the game ===== */

// Three lengths, and the same one for a monster all through the battle, near or far.
static int WidthOf( const enemy_t *enemy )
{
    return enemy->isBoss || enemy->size > 700 ? 50 : enemy->size > 350 ? 38 : 26;
}

static void PlaceBar( bar_t *bar, const enemy_t *enemy, int beside )
{
    float   half;

    if ( !enemy->isSeen || enemy->x < -beside || enemy->x > 320 + beside || enemy->bodyY < TOP_LEAST || enemy->y > BOTTOM_MOST ) {
        return;                                 // it stands beside the picture
    }
    bar->w = WidthOf( enemy );
    half = bar->w / 2.0f;
    bar->x = enemy->x - half;
    bar->x = bar->x > 4 - beside ? bar->x : 4 - beside;
    bar->x = bar->x < 316 + beside - bar->w ? bar->x : 316 + beside - bar->w;
    bar->y = enemy->y - BAR_ABOVE - BAR_H;
    bar->y = bar->y > TOP_LEAST ? bar->y : TOP_LEAST;
}

static void Frame( void )
{
    enemy_t     enemies[ENEMIES_MOST];
    picture_t   *old = ready;
    int         kind, i;

    ready = next;
    next = old;
    memset( next, 0, sizeof( *next ) );
    if ( !Program_IsPlayed() ) {
        return;
    }
    kind = Enemies_Analyzed();
    if ( kind >= 0 && !Seen_HasAnalyzed( kind ) ) {
        Seen_NoteAnalyzed( kind );
        Log_Print( LOG_SYS, "bars: enemy %d is analyzed", kind );
    }
    if ( enemyBars == BARS_OFF || !Enemies_Read( enemies ) ) {
        memset( lefts, 0, sizeof( lefts ) );
        return;
    }
    for ( i = 0; i < ENEMIES_MOST; i++ ) {
        bar_t *bar = &next->bars[i];

        if ( !enemies[i].isThere ) {
            lefts[i].isThere = 0;
            continue;
        }
        bar->part = Follow( &lefts[i], &enemies[i] );
        if ( enemyBars == BARS_ALWAYS || Seen_HasAnalyzed( enemies[i].kind ) ) {
            PlaceBar( bar, &enemies[i], wideBy );
        }
    }
    next->coverCount = Enemies_Covers( next->covers, wideBy );
    Enemies_Fade( &next->fade );
}

void HpBars_Frame( void )
{
    Port_Apart( Frame );
}

void HpBars_NextPicture( void )
{
    picture_t *old = gone;

    gone = shown;
    shown = ready;
    ready = old;
    memset( ready, 0, sizeof( *ready ) );
}

/* ===== On the screen ===== */

static unsigned ColourOf( const bar_t *bar, int isUpper )
{
    if ( bar->part > 0.5f ) {
        return isUpper ? 0x60E868 : 0x20A840;
    }
    if ( bar->part > 0.25f ) {
        return isUpper ? 0xF8E060 : 0xD0A020;
    }
    return isUpper ? 0xF87858 : 0xC83020;
}

static int IsCovered( const picture_t *in, float x, float y )
{
    int i;

    for ( i = 0; i < in->coverCount; i++ ) {
        const cover_t *cover = &in->covers[i];

        if ( x >= cover->x0 && x < cover->x1 && y >= cover->y0 && y < cover->y1 ) {
            return 1;
        }
    }
    return 0;
}

// A bar goes white or dark with the scene behind it.
static unsigned Faded( const fade_t *fade, unsigned colour )
{
    unsigned    result = 0;
    int         i;

    for ( i = 0; i < 3; i++ ) {
        int shift = 16 - 8 * i, part = colour >> shift & 0xFF;

        part += fade->how == 1 ? fade->colour[i] : fade->how == 2 ? -fade->colour[i] : 0;
        result |= (unsigned)( part < 0 ? 0 : part > 0xFF ? 0xFF : part ) << shift;
    }
    return result;
}

static int Round( float value )
{
    return (int)( value + 1000.5f ) - 1000;
}

// bar's row y of the finer picture, counted from its upper edge.
static void DrawRow( const picture_t *in, const bar_t *bar, unsigned *dots, int row, int y, int w, int beside, int by )
{
    int inside = ( bar->w - 2 ) * by, filled = Round( bar->part * inside ), left = Round( ( bar->x + beside ) * by ), x;

    filled = bar->part <= 0 ? 0 : filled < by ? by : bar->part < 1 && filled > inside - by ? inside - by : filled;     // a dot tells apart
    for ( x = 0; x < bar->w * by; x++ ) {
        int isEdge = y < by || y >= ( BAR_H - 1 ) * by || x < by || x >= ( bar->w - 1 ) * by;

        if ( left + x < 0 || left + x >= w || IsCovered( in, (float)( left + x ) / by - beside, (float)row / by ) ) {
            continue;
        }
        dots[left + x] = Faded( &in->fade, isEdge ? EDGE : x - by < filled ? ColourOf( bar, y < 2 * by ) : EMPTY );
    }
}

// Into one row of a picture for the screen, of w x h of the console's dots, by times as many across and down. more: so many of w are beside
// the game's own picture. isBetween: it is a picture between two of the game's.
void HpBars_Draw( unsigned *dots, int row, int w, int h, int more, int by, int isBetween )
{
    const picture_t *other = !isBetween ? shown : middleLate ? gone : ready;
    int             i;

    if ( enemyBars == BARS_OFF || w - more != 320 || h > 256 ) {
        return;
    }
    for ( i = 0; i < ENEMIES_MOST; i++ ) {
        bar_t       bar = shown->bars[i];
        const bar_t *to = &other->bars[i];
        int         y;

        if ( isBetween && bar.w && to->w == bar.w ) {
            bar.x = ( bar.x + to->x ) / 2;
            bar.y = ( bar.y + to->y ) / 2;
            bar.part = ( bar.part + to->part ) / 2;
        }
        y = row - Round( bar.y * by );
        if ( bar.w && y >= 0 && y < BAR_H * by ) {
            DrawRow( shown, &bar, dots, row, y, w * by, more / 2, by );
        }
    }
}

/* ===== Save states (state.h) ===== */

// Another game is taken up. Its next picture has bars again, with the HP of now.
void HpBars_TakenUp( void )
{
    memset( pictures, 0, sizeof( pictures ) );
    memset( lefts, 0, sizeof( lefts ) );
    Enemies_Forget();
}

STATE_OUT( "a setting", enemyBars );
STATE_OUT( "made again for each picture", pictures, next, ready, shown, gone );
STATE_OUT( "the bars begin with the HP of that moment (HpBars_TakenUp)", lefts );
