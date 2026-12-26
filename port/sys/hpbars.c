// hpbars.c -- a small bar at each enemy in a battle, with the HP it has left, the same for the party, and a small mark for the element an
// enemy is weak against. Three options, off at first (enemyBars, partyBars, enemyWeakness)
//
// All are drawn over the picture on its way to the screen, like the small map (minimap.c): the game does not know of them, and neither
// the console's memory nor its video memory has them. Where the fighters are and what lies over them comes from port/game/enemies.c.
//
// The game is one picture ahead of the screen, so what is read waits for its picture. A picture between two of the game's
// (port/psyq/middle.c) has them between their places in those two.
//
// The bar must not tell a blow before the game does. The game takes the HP off one picture after its number appears, and the number then
// still grows for some pictures. So the bar goes by the HP of a few pictures ago, and glides there.
//
// Somebody of the party who has fallen has no bar while they lie there. When they are revived it comes back empty and fills.
//
// "After Analyze": the monsters whose HP that spell has told the player once, in this game. seen.c keeps them, beside the save. It is noted
// whatever the options are set to. Of a boss the spell only says "?????", so a boss has no bar and no mark then.
//
// A mark says what the game's own arithmetic does now: an element is there when a blow with it alone hits double (enemies.c). No monster of the
// game has more than one; a mod could give it several, so there is room for a row. A mark stands at the left end of the bar. Without a bar it is
// as high, and close to the middle of the head, but left of where the game's arrow comes: it is most wanted when the player chooses whom to hit.
#include <string.h>
#include "port.h"
#include "seen.h"
#include "weakmarks.h"
#include "../include/enemies.h"
#include "../include/state.h"
#include "../psyq/middle.h"

int                 enemyBars;                  // BARS_OFF, BARS_ANALYZED or BARS_ALWAYS
int                 partyBars;                  // on or off: the player knows the party's HP
int                 enemyWeakness;              // the same as enemyBars for the marks
int                 weaknessAsks;               // no setting yet: with BARS_ANALYZED a "?" at those with a weakness that the spell could still tell

enum { BARS_OFF, BARS_ANALYZED, BARS_ALWAYS };

#define BEHIND          8                       // pictures that the bar is later than the HP: then the number stands there
#define GLIDE           5                       // it goes a fifth of the rest in each picture,
#define GLIDE_LEAST     0.01f                   // and at least so much of the whole bar

#define BAR_H           4                       // of the console's dots: a dark edge, two rows, a dark edge
#define PARTY_W         26                      // the length of the party's bars
#define BAR_ABOVE       2                       // free dots between it and the fighter's head
#define TOP_LEAST       18                      // the rows of the picture between which it stays. Most televisions hid what is beyond,
#define BOTTOM_MOST     222                     // and the game leaves some of it black

#define MARK_BESIDE     1                       // free dots between the bar and a mark beside it,
#define MARK_ABOVE_BAR  4                       // and so far the mark begins above the bar

#define ARROW_HALF      6                       // half the width of the arrow at the one that is chosen, which points at the middle of it

#define EDGE            0x101018
#define EMPTY           0x383840

typedef struct {
    int     w;                                  // across, with its edges; 0: there is none
    float   x, y;                               // its upper left corner, in the console's dots from the corner of the game's picture
    float   part;                               // of the HP that is left; 1 only when all of it is
} bar_t;

typedef struct {
    int     which;                              // a bit for each element, as in fighter_t; ASKS: "?"; 0: there is none
    float   x, y;                               // the upper left corner of the first; the others follow to the right
} marks_t;

#define ASKS            ( 1 << MARK_ASKS )

typedef struct {
    bar_t   bars[FIGHTERS_MOST];
    marks_t marks[FIGHTERS_MOST];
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

static left_t       lefts[FIGHTERS_MOST];

// Also when it is not shown: a bar that comes back has to know where it was.
static float Follow( left_t *left, const fighter_t *fighter )
{
    float   to, step;
    int     i;

    if ( !left->isThere || left->kind != fighter->kind || left->maxHp != fighter->maxHp ) {     // another one stands there now
        left->isThere = 1;
        left->kind = fighter->kind;
        left->maxHp = fighter->maxHp;
        for ( i = 0; i < BEHIND; i++ ) {
            left->hp[i] = fighter->hp;
        }
        left->part = fighter->maxHp > 0 ? (float)fighter->hp / fighter->maxHp : 0;
    }
    to = left->maxHp > 0 ? (float)left->hp[BEHIND - 1] / left->maxHp : 0;
    memmove( &left->hp[1], &left->hp[0], ( BEHIND - 1 ) * sizeof( left->hp[0] ) );
    left->hp[0] = fighter->hp;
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

// Three lengths, and the same one for a fighter all through the battle, near or far. The party's are all of one.
static int WidthOf( const fighter_t *fighter )
{
    return fighter->isParty ? PARTY_W : fighter->isBoss || fighter->size > 700 ? 50 : fighter->size > 350 ? 38 : 26;
}

// Where its bar is, or would be.
static void PlaceBar( bar_t *bar, const fighter_t *fighter, int beside )
{
    float   half;

    if ( !fighter->isSeen || fighter->x < -beside || fighter->x > 320 + beside || fighter->bodyY < TOP_LEAST || fighter->y > BOTTOM_MOST ) {
        return;                                 // it stands beside the picture
    }
    bar->w = WidthOf( fighter );
    half = bar->w / 2.0f;
    bar->x = fighter->x - half;
    bar->x = bar->x > 4 - beside ? bar->x : 4 - beside;
    bar->x = bar->x < 316 + beside - bar->w ? bar->x : 316 + beside - bar->w;
    bar->y = fighter->y - BAR_ABOVE - BAR_H;
    bar->y = bar->y > TOP_LEAST ? bar->y : TOP_LEAST;
}

static int CountOf( int which )
{
    int count = 0;

    for ( ; which; which &= which - 1 ) {
        count++;
    }
    return count;
}

// Always on the left, so that nobody has to look which of two bars a mark between them belongs to. At the edge of the picture the bar makes room.
static void PlaceMarks( marks_t *marks, const fighter_t *fighter, bar_t *bar, int hasBar, int beside )
{
    float w = CountOf( marks->which ) * MARK_SIDE, least = 4 - beside;

    if ( !marks->which ) {
        return;
    }
    if ( !bar->w ) {
        marks->which = 0;
        return;
    }
    marks->y = bar->y - MARK_ABOVE_BAR;
    if ( hasBar ) {
        bar->x = bar->x > least + w + MARK_BESIDE ? bar->x : least + w + MARK_BESIDE;
        marks->x = bar->x - MARK_BESIDE - w;
    } else {
        marks->x = fighter->x - ARROW_HALF - MARK_BESIDE - w;
        marks->x = marks->x > least ? marks->x : least;
        marks->x = marks->x < 316 + beside - w ? marks->x : 316 + beside - w;
    }
}

static int          justTold = -1;              // a kind of which Analyze has told the HP and not yet the weakness, for the first time

// What is known of its weaknesses, or shown anyway.
static int WeaknessOf( const fighter_t *fighter )
{
    if ( enemyWeakness == BARS_OFF || !fighter->weak ) {
        return 0;
    }
    if ( enemyWeakness == BARS_ALWAYS || ( Seen_HasAnalyzed( fighter->kind ) && fighter->kind != justTold ) ) {
        return fighter->weak;
    }
    return weaknessAsks && !fighter->isBoss ? ASKS : 0;
}

static int HasBar( const fighter_t *fighter )
{
    if ( fighter->isParty ) {
        return partyBars && !fighter->hasFallen;
    }
    return enemyBars == BARS_ALWAYS || ( enemyBars == BARS_ANALYZED && Seen_HasAnalyzed( fighter->kind ) );
}

static int IsAnyOn( void )
{
    return enemyBars != BARS_OFF || partyBars || enemyWeakness != BARS_OFF;
}

static hpTold_t     told[FIGHTERS_MOST];        // for the second screen

const hpTold_t *HpBars_Told( int figure )
{
    return &told[figure];
}

static void Tell( int i, const fighter_t *fighter )
{
    hpTold_t *to = &told[i];

    to->isThere = 1;
    to->hp = lefts[i].hp[BEHIND - 1];
    to->maxHp = fighter->maxHp;
    to->part = lefts[i].part;
    to->hasFallen = fighter->hasFallen;
    to->hasBar = fighter->isParty || HasBar( fighter );
    to->hasNumber = fighter->isParty || ( enemyBars != BARS_OFF && !fighter->isBoss && Seen_HasAnalyzed( fighter->kind ) );
    to->weak = fighter->isParty ? 0 : WeaknessOf( fighter );
}

static void Frame( void )
{
    fighter_t   fighters[FIGHTERS_MOST];
    picture_t   *old = ready;
    int         kind, i;

    ready = next;
    next = old;
    memset( next, 0, sizeof( *next ) );
    memset( told, 0, sizeof( told ) );
    if ( enemyWeakness != BARS_OFF ) {
        WeakMarks_Make();                       // at the start or when the menu closes: it takes longer than one picture of a battle may
    }
    if ( !Program_IsPlayed() ) {
        return;
    }
    kind = Enemies_Analyzed();
    if ( kind >= 0 && !Seen_HasAnalyzed( kind ) ) {
        Seen_NoteAnalyzed( kind );
        justTold = kind;
        Log_Print( LOG_SYS, "bars: enemy %d is analyzed", kind );
    }
    justTold = kind >= 0 ? justTold : -1;
    if ( !( IsAnyOn() || Lower_IsOn() ) || !Enemies_Read( fighters ) ) {
        memset( lefts, 0, sizeof( lefts ) );
        return;
    }
    for ( i = 0; i < FIGHTERS_MOST; i++ ) {
        bar_t   *bar = &next->bars[i];
        int     hasBar = HasBar( &fighters[i] );

        if ( !fighters[i].isThere ) {
            lefts[i].isThere = 0;
            continue;
        }
        bar->part = Follow( &lefts[i], &fighters[i] );
        PlaceBar( bar, &fighters[i], wideBy );
        Tell( i, &fighters[i] );
        next->marks[i].which = WeaknessOf( &fighters[i] );
        PlaceMarks( &next->marks[i], &fighters[i], bar, hasBar, wideBy );
        bar->w = hasBar ? bar->w : 0;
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

unsigned HpBars_Colour( float part, int isUpper )
{
    if ( part > 0.5f ) {
        return isUpper ? 0x60E868 : 0x20A840;
    }
    if ( part > 0.25f ) {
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
        dots[left + x] = Faded( &in->fade, isEdge ? EDGE : x - by < filled ? HpBars_Colour( bar->part, y < 2 * by ) : EMPTY );
    }
}

// The same of its marks.
static void DrawMarks( const picture_t *in, const marks_t *marks, unsigned *dots, int row, int y, int w, int beside, int by )
{
    int which = marks->which, left = Round( ( marks->x + beside ) * by ), element, x, i;

    for ( element = 0; which >> element; element++ ) {
        if ( !( which >> element & 1 ) ) {
            continue;
        }
        for ( x = 0; x < MARK_SIDE * by; x++, left++ ) {
            const markDot_t *dot = WeakMarks_Dot( element, by, x, y );
            unsigned        colour = Faded( &in->fade, dot->colour ), result = 0;

            if ( !dot->part || left < 0 || left >= w || IsCovered( in, (float)left / by - beside, (float)row / by ) ) {
                continue;
            }
            for ( i = 0; i < 24; i += 8 ) {
                result |= ( ( colour >> i & 0xFF ) * dot->part + ( dots[left] >> i & 0xFF ) * ( 256 - dot->part ) ) >> 8 << i;
            }
            dots[left] = result;
        }
    }
}

// Into one row of a picture for the screen, of w x h of the console's dots, by times as many across and down. more: so many of w are beside
// the game's own picture. isBetween: it is a picture between two of the game's.
void HpBars_Draw( unsigned *dots, int row, int w, int h, int more, int by, int isBetween )
{
    const picture_t *other = !isBetween ? shown : middleLate ? gone : ready;
    int             i, n;

    if ( !IsAnyOn() || w - more != 320 || h > 256 ) {
        return;
    }
    for ( n = 0; n < FIGHTERS_MOST; n++ ) {         // the party's, which are the first, over the enemies'
        int         y, i = ( n + PARTY_MOST ) % FIGHTERS_MOST;
        bar_t       bar = shown->bars[i];
        const bar_t *to = &other->bars[i];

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
    for ( i = 0; i < FIGHTERS_MOST; i++ ) {          // over the bars of all: a mark that is cut off tells nothing
        marks_t         marks = shown->marks[i];
        const marks_t   *to = &other->marks[i];
        int             y;

        if ( isBetween && marks.which && to->which == marks.which ) {
            marks.x = ( marks.x + to->x ) / 2;
            marks.y = ( marks.y + to->y ) / 2;
        }
        y = row - Round( marks.y * by );
        if ( marks.which && y >= 0 && y < MARK_SIDE * by ) {
            DrawMarks( shown, &marks, dots, row, y, w * by, more / 2, by );
        }
    }
}

/* ===== Save states (state.h) ===== */

// Another game is taken up. Its next picture has bars again, with the HP of now.
void HpBars_TakenUp( void )
{
    memset( pictures, 0, sizeof( pictures ) );
    memset( lefts, 0, sizeof( lefts ) );
    justTold = -1;
    Enemies_Forget();
}

STATE_OUT( "settings", enemyBars, partyBars, enemyWeakness, weaknessAsks );
STATE_OUT( "made again for each picture", pictures, next, ready, shown, gone, told );
STATE_OUT( "the bars begin with the HP of that moment (HpBars_TakenUp)", lefts );
STATE_OUT( "for a second or two of a spell", justTold );
