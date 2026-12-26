// lower.c -- a second screen below the first, as the AYN Thor has it: what is on it, and how it gets there. An option, off at first
//
// The game knows nothing of it. While the party walks about it has the map, large (lowermap.c); in a battle the monsters, the menu of the battle and the
// party (lowerbattle.c), or what one of its windows has to choose from (lowerlist.c); the main menu and the tools have pages too (lowermain.c), and what has to stay above
// gets a pad below (lowerpad.c). On the title and while a film runs there is only the name. Above each of them, at the same place, is the bar with the buttons for the speed and the
// save states and with the battery (lowerbar.c); a page has the rest of the screen, and its own sheet begins below the bar. In a shop the last map stays, darker, and in a talk as it is. It never shows more than the player may know by the settings for the maps, the bars and the marks.
//
// The picture above must not lose its pace by it. So a new one is made only when there is something new on it, and then in small steps, one while the game
// waits for the screen (VSync, port/psyq/libetc.c): the field has up to ten a second and a battle thirty. Only whoever walks about on the map is there anew in
// every frame, and of such a picture only the spots are drawn that change. A complete one goes to whoever shows it, on a
// thread of theirs: a window of its own on a desktop (window.c), Android's second display (port/wasm/outside/android.c), or a test's file.
//
// Its page in the settings menu is there only where there is a second screen, and only Android tells of one. So nothing of it gets into anybody else's file, and
// one that has it does nothing there. --second=1240x1080 says that there is one, for tests and for a look at it on a desktop.
//
// lowerTakes: the menu of a battle, with the party's names and HP, is there alone and no longer above, as long as there is one and the player has it so ("Battle
// menus"); the main menu likewise. That is decided here, before each picture, and done in port/psyq/wide.c; so when the screen goes, or the player
// decides otherwise in the middle of a menu, all of it is above again with the next picture. The menus that stay above take no finger below either.
//
// Nobody looks at the same map for long, and the screen may be one that burns in: after a minute without a button and without anything new it is half as
// light, and after ten it is black, until there is one. Tiles that move and people that walk about do not count. It is never black while a battle's menu waits there, for that is nowhere else.
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "lowerbar.h"
#include "lowertouch.h"

int                     secondScreen;           // the settings
int                     secondBattles = 1, secondMenus = 1, secondButtons = 1;
int                     lowerTakes;

#define SIDE_LEAST      320                     // smaller ones cannot be read
#define SIDE_MOST       2160
#define UNITS_W         310                     // of the console's dots that the pages need, across and down
#define UNITS_H         270
#define LIGHT_FOR       ( 60 * 60 )             // vertical blanks
#define HALF_FOR        ( 600 * 60 )
#define MOVE_LEAST      6000                    // microseconds from one place of whoever moves to the next: with fast forward the game has more frames than can be shown

static volatile int     wantedW, wantedH;       // of the screen, 0: there is none

int Lower_IsPossible( void )
{
    return wantedW >= SIDE_LEAST && wantedH >= SIDE_LEAST;
}

int Lower_IsOn( void )
{
    return secondScreen && Lower_IsPossible();
}

void Lower_SetSize( int w, int h )
{
    wantedW = w > SIDE_MOST ? SIDE_MOST : w;
    wantedH = h > SIDE_MOST ? SIDE_MOST : h;
}

void Lower_GetSize( int *w, int *h )
{
    *w = wantedW;
    *h = wantedH;
}

int Lower_ParseSize( const char *text )
{
    int w, h;

    if ( sscanf( text, "%dx%d", &w, &h ) != 2 || w < SIDE_LEAST || h < SIDE_LEAST || w > SIDE_MOST || h > SIDE_MOST ) {
        return 0;
    }
    Lower_SetSize( w, h );
    return 1;
}

/* ===== What the pages draw with ===== */

unsigned Lower_Sum( unsigned sum, const void *of, int size )
{
    const unsigned char *bytes = of;

    while ( size-- > 0 ) {
        sum = ( sum ^ *bytes++ ) * 16777619u;
    }
    return sum;
}

void Lower_Fill( const lowerSheet_t *to, int x, int y, int w, int h, unsigned colour )
{
    int i, j;

    for ( j = y < 0 ? 0 : y; j < y + h && j < to->h; j++ ) {
        for ( i = x < 0 ? 0 : x; i < x + w && i < to->w; i++ ) {
            to->dots[j * to->w + i] = colour;
        }
    }
}

void Lower_Edge( const lowerSheet_t *to, int x, int y, int w, int h, int line, unsigned colour )
{
    Lower_Fill( to, x, y, w, line, colour );
    Lower_Fill( to, x, y + h - line, w, line, colour );
    Lower_Fill( to, x, y, line, h, colour );
    Lower_Fill( to, x + w - line, y, line, h, colour );
}

void Lower_Write( const lowerSheet_t *to, int x, int y, int letters, const char *text )
{
    SetMenu_WriteIn( to->dots, to->w, to->h, x, y, to->by, letters, text );
}

void Lower_WriteLines( const lowerSheet_t *to, int x, int y, int w, int h, const char *text )
{
    int     room = w / MENU_LETTER_STEP, cut = strlen( text );
    char    line[96];

    if ( cut > room ) {
        for ( cut = room; cut > 0 && text[cut] != ' '; cut-- ) {
        }
        cut = cut ? cut : room;
    }
    snprintf( line, sizeof( line ), "%.*s", cut, text );
    y += ( h - ( text[cut] ? 2 : 1 ) * MENU_LETTER_H ) * to->by / 2;
    Lower_Write( to, x, y, LETTERS_WHITE, line );
    snprintf( line, sizeof( line ), "%.*s", room, &text[text[cut] == ' ' ? cut + 1 : cut] );
    Lower_Write( to, x, y + MENU_LETTER_H * to->by, LETTERS_WHITE, line );
}

void Lower_Arrow( const lowerSheet_t *to, int x, int y, int size, lowerArrow_t way )
{
    int i;

    for ( i = 0; i < size; i++ ) {              // from the point on
        int at = i - size / 2, wide = 2 * i + 1;

        switch ( way ) {
        case ARROW_UP:
            Lower_Fill( to, x - i, y + at, wide, 1, 0xF8F8F8 );
            break;
        case ARROW_DOWN:
            Lower_Fill( to, x - i, y - at, wide, 1, 0xF8F8F8 );
            break;
        case ARROW_LEFT:
            Lower_Fill( to, x + at, y - i, 1, wide, 0xF8F8F8 );
            break;
        case ARROW_RIGHT:
            Lower_Fill( to, x - at, y - i, 1, wide, 0xF8F8F8 );
            break;
        }
    }
}

void Lower_WriteHp( const lowerSheet_t *to, int right, int y, int hp, int most )
{
    char text[32];

    snprintf( text, sizeof( text ), "%d/%d", hp, most );
    Lower_Write( to, right - (int)strlen( text ) * MENU_LETTER_STEP * to->by, y, LETTERS_WHITE, text );
}

void Lower_Bar( const lowerSheet_t *to, int x, int y, int w, int h, float part )
{
    int line = to->by, full = w - 2 * line, has = part >= 1 ? full : part <= 0 ? 0 : (int)( part * full );

    has = part > 0 && has < line ? line : has;          // as long as there is any left
    Lower_Fill( to, x, y, w, h, 0x101018 );
    Lower_Fill( to, x + line, y + line, full, h - 2 * line, 0x383840 );
    Lower_Fill( to, x + line, y + line, has, h - 2 * line, HpBars_Colour( part, 0 ) );
    Lower_Fill( to, x + line, y + line, has, ( h - 2 * line ) / 2, HpBars_Colour( part, 1 ) );
}

static unsigned Colour24( unsigned c )
{
    return ( c & 31 ) << 19 | ( c >> 5 & 31 ) << 11 | ( c >> 10 & 31 ) << 3;
}

#define SHEETS_Y        256                     // in video memory: the menus' small pictures

void Lower_Sprite( const lowerSheet_t *to, int x, int y, int by, const lowerSprite_t *sprite )
{
    const unsigned short    *colours = &vram[sprite->coloursY][sprite->coloursX];
    int                     i, j;

    for ( j = 0; j < sprite->h; j++ ) {
        for ( i = 0; i < sprite->w; i++ ) {
            int         u = sprite->u + i;
            unsigned    colour = colours[vram[SHEETS_Y + sprite->v + j][sprite->page + u / 4] >> u % 4 * 4 & 15];

            if ( colour ) {
                Lower_Fill( to, x + i * by, y + j * by, by, by, Colour24( colour ) );
            }
        }
    }
}

void Lower_Dim( const lowerSheet_t *to, int x, int y, int w, int h )
{
    int i, j;

    for ( j = y; j < y + h && j < to->h; j++ ) {
        for ( i = x; i < x + w && i < to->w; i++ ) {
            to->dots[j * to->w + i] = to->dots[j * to->w + i] >> 1 & 0x7F7F7F;
        }
    }
}

#define STATES          9

void Lower_States( const lowerSheet_t *to, int x, int y, int states, int most )
{
    lowerSprite_t   symbol = { 896, 0, 56, 8, 8, 976, 257 };
    int             i;

    for ( i = 0; i < STATES && most; i++ ) {
        if ( states & 1 << ( STATES - 1 ) >> i ) {
            symbol.u = i * 8;
            Lower_Sprite( to, x, y, to->by, &symbol );
            x += 9 * to->by;
            most--;
        }
    }
}

/* ===== The title: only the name ===== */

#define NAME            "Wild Arms"

static unsigned TitleKey( const lowerSheet_t *to )
{
    (void)to;
    return 1;
}

static void TitleBegin( const lowerSheet_t *to )
{
    (void)to;
}

static lowerStep_t TitleStep( const lowerSheet_t *to )
{
    lowerSheet_t large = *to;

    large.by *= 2;
    Lower_Fill( to, 0, 0, to->w, to->h, LOWER_BACK );
    Lower_Write( &large, ( to->w - (int)strlen( NAME ) * MENU_LETTER_STEP * large.by ) / 2, ( to->h - MENU_LETTER_H * large.by ) / 2,
                 LETTERS_WHITE, NAME );
    return STEP_DONE;
}

const lowerPage_t lowerTitlePage = { TitleKey, NULL, TitleBegin, TitleStep, 100000, NULL, NULL, NULL };

/* ===== From the game's thread to the one that shows it ===== */

typedef struct {
    unsigned    *dots;
    int         w, h, room;
    lowerHas_t  has;
    int         dark;                           // 0, 1 half, 2 black
    unsigned    bar;                            // the number of the bar that it has; 0: none
    lowerPart_t changed;                        // since the one that was taken before
} made_t;

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   isReady = PTHREAD_COND_INITIALIZER;
static made_t           pictures[3];
static made_t           *making = &pictures[0], *ready = &pictures[1], *taken = &pictures[2];
static int              hasReady;
static made_t           *last;                  // that has been handed over: nobody draws on it until the next one is. NULL: there is none

static int MakeRoom( made_t *p, int w, int h )
{
    if ( p->room < w * h ) {
        free( p->dots );
        p->dots = malloc( w * h * sizeof( *p->dots ) );
        p->room = p->dots ? w * h : 0;
    }
    p->w = w;
    p->h = h;
    p->has.number = 0;
    p->bar = 0;
    return p->room != 0;
}

static lowerPart_t Both( lowerPart_t a, lowerPart_t b )
{
    a.x0 = a.x0 < b.x0 ? a.x0 : b.x0;
    a.y0 = a.y0 < b.y0 ? a.y0 : b.y0;
    a.x1 = a.x1 > b.x1 ? a.x1 : b.x1;
    a.y1 = a.y1 > b.y1 ? a.y1 : b.y1;
    return a;
}

// What is other in the picture that has just been made than in the one before it; barH: the height of the bar.
static lowerPart_t Changed( int barH )
{
    const lowerHas_t    *now = &making->has, *was = last ? &last->has : NULL, *lists[] = { now, was };
    lowerPart_t         all = { 0, 0, making->w, making->h }, some = { making->w, making->h, 0, 0 }, bar = { 0, 0, making->w, barH };
    int                 i, k;

    if ( !was || !now->number || now->number != was->number || now->left != was->left || now->top != was->top ) {
        return all;
    }
    for ( k = 0; k < 2; k++ ) {
        for ( i = 0; i < lists[k]->count; i++ ) {
            lowerPart_t spot = lists[k]->spots[i];

            spot.y0 += now->down + barH;
            spot.y1 += now->down + barH;
            some = spot.x0 < spot.x1 && spot.y0 < spot.y1 ? Both( some, spot ) : some;
        }
    }
    return barH && making->bar != last->bar ? Both( some, bar ) : some;
}

static void HandOver( lowerPart_t changed )
{
    made_t *t;

    making->changed = changed;
    last = making;
    pthread_mutex_lock( &lock );
    if ( hasReady && ready->w == making->w && ready->h == making->h ) {     // that one is never shown
        making->changed = Both( making->changed, ready->changed );
    }
    t = making;
    making = ready;
    ready = t;
    hasReady = 1;
    pthread_cond_signal( &isReady );
    pthread_mutex_unlock( &lock );
}

const unsigned *Lower_Take( int *w, int *h, int part[4] )
{
    made_t  *t;
    int     has;

    pthread_mutex_lock( &lock );
    has = hasReady;
    if ( has ) {
        t = taken;
        taken = ready;
        ready = t;
        hasReady = 0;
    }
    pthread_mutex_unlock( &lock );
    *w = taken->w;
    *h = taken->h;
    part[0] = taken->changed.x0;
    part[1] = taken->changed.y0;
    part[2] = taken->changed.x1 - taken->changed.x0;
    part[3] = taken->changed.y1 - taken->changed.y0;
    return has ? taken->dots : NULL;
}

const unsigned *Lower_Last( int *w, int *h )
{
    *w = ready->w;
    *h = ready->h;
    return hasReady ? ready->dots : NULL;
}

int Lower_Wait( unsigned milliseconds )
{
    struct timespec until;
    int             has;

    clock_gettime( CLOCK_REALTIME, &until );
    until.tv_sec += milliseconds / 1000;
    until.tv_nsec += milliseconds % 1000 * 1000000;
    until.tv_sec += until.tv_nsec / 1000000000;
    until.tv_nsec %= 1000000000;
    pthread_mutex_lock( &lock );
    if ( !hasReady ) {
        pthread_cond_timedwait( &isReady, &lock, &until );
    }
    has = hasReady;
    pthread_mutex_unlock( &lock );
    return has;
}

/* ===== At each picture of the game ===== */

static const lowerPage_t    *page;              // that is being made, or has been
static int                  isMaking, isShown;  // steps are left; there is a complete picture
static unsigned             madeKey;            // of the one being made or the last
static unsigned             doneAt;             // when that was complete, or found to be as it should be
static unsigned             placed;             // the number of whoever moves on it, as it was handed over
static unsigned             placedAt;           // when that was
static unsigned             stir;
static int                  stirredAt;          // the vertical blank since when there has been nothing new
static int                  darker;             // 0, 1 half, 2 black
static const char           *shotPath;
static int                  shotIsNow;          // of what goes to the screen in this frame, without completing the page for it
static lowerSheet_t         sheet;              // of the whole screen in the last frame, its dots not to be drawn on
static int                  barH;               // of its rows are the bar's
static unsigned             *barDots;           // these rows, as they are when it is not dark
static int                  barSpace;           // of those, that is
static unsigned             barKey;             // what is on them
static unsigned             longest, steps, all;        // of the steps, in microseconds: for the log

static const lowerPage_t *WantedPage( void )
{
    if ( setMenuOpen ) {                        // one of the port's own pages is above
        return secondMenus || page == &lowerPadPage ? &lowerPadPage : page;
    }
    if ( !Program_IsPlayed() || Screen_ShowsFilm() ) {
        return &lowerTitlePage;
    }
    if ( Lower_Scene() == LOWER_BATTLE ) {
        return LowerList_IsShown() ? &lowerListPage : &lowerBattlePage;
    }
    switch ( LowerMain_Kind() ) {
    case MAIN_NONE:
        return &lowerFieldPage;
    case MAIN_WAITS:
        return page == &lowerListPage ? page : &lowerMainPage;
    case MAIN_LIST:
        return &lowerListPage;
    case MAIN_ABOVE:
        return &lowerPadPage;
    default:
        return &lowerMainPage;
    }
}

static void DarkenShare( const void *on, int who, int row, int end )
{
    int     at;

    (void)on;
    (void)who;
    for ( at = ( barH + row ) * making->w; at < ( barH + end ) * making->w; at++ ) {
        making->dots[at] = darker == 2 ? 0 : making->dots[at] >> 1 & 0x7F7F7F;
    }
}

// The number of the bar as it is to be on a picture that is so dark.
static unsigned BarNumber( int dark )
{
    return !barH ? 0 : dark == 2 ? 2 : LowerBar_Key( &sheet ) ^ ( dark ? 2 : 0 );
}

// It is drawn when something on it is new, and copied to each picture that has another one.
static void PutBar( int dark )
{
    lowerSheet_t    on = { barDots, sheet.w, barH, sheet.by };
    unsigned        key = LowerBar_Key( &sheet );
    int             i;

    making->dark = dark;
    if ( making->bar == BarNumber( dark ) ) {
        return;
    }
    making->bar = BarNumber( dark );
    if ( barSpace < sheet.w * barH ) {
        free( barDots );
        barDots = malloc( sheet.w * barH * sizeof( *barDots ) );
        barSpace = barDots ? sheet.w * barH : 0;
        barKey = 0;
    }
    if ( barKey != key && barDots ) {
        on.dots = barDots;
        LowerBar_Draw( &on );
        barKey = key;
    }
    for ( i = 0; i < sheet.w * barH; i++ ) {
        making->dots[i] = dark == 2 || !barDots ? 0 : dark ? barDots[i] >> 1 & 0x7F7F7F : barDots[i];
    }
}

static void WriteShot( void )
{
    if ( shotPath && *shotPath ) {
        Screen_WritePicture( shotPath, making->dots, making->w, making->h );
    }
    shotPath = NULL;
}

static void Show( void )
{
    static unsigned count;

    if ( darker ) {
        Rows_Do( DarkenShare, NULL, making->h - barH, 64 );
        making->has.number = 0;
    }
    PutBar( darker );
    WriteShot();
    HandOver( Changed( barH ) );
    if ( ++count % 256 == 0 ) {
        Log_Print( LOG_SYS, "second screen, picture %u: of the last 256 a step took %u us, the longest %u", count, all / steps, longest );
        longest = steps = all = 0;
    }
}

static void Finish( void )
{
    if ( !page->Put ) {
        making->has.number = 0;
        Show();
    }
    isMaking = 0;
    isShown = 1;
    doneAt = Clock_Microseconds();
}

static void CopyShare( const void *on, int who, int row, int end )
{
    (void)on;
    (void)who;
    memcpy( &making->dots[( barH + row ) * making->w], &last->dots[( barH + row ) * making->w], ( end - row ) * making->w * sizeof( *making->dots ) );
}

// Only the bar is another one: the last picture once more, with that. Also while the page has to stay as it is, below an open menu of the port.
static void ShowBar( int isForced )
{
    const lowerPart_t bar = { 0, 0, making->w, barH };

    if ( !last || last->w != making->w || last->h != making->h || ( last->bar == BarNumber( last->dark ) && !isForced ) ) {
        return;
    }
    Rows_Do( CopyShare, NULL, making->h - barH, 64 );
    making->has = last->has;
    PutBar( last->dark );
    WriteShot();
    HandOver( bar );
}

static void Count( unsigned began )
{
    unsigned took = Clock_Microseconds() - began;

    longest = took > longest ? took : longest;
    all += took;
    steps++;
}

static void Step( const lowerSheet_t *to )
{
    unsigned    began = Clock_Microseconds();
    lowerStep_t result = page->Step( to );

    if ( result == STEP_DONE ) {
        Finish();
    } else if ( result == STEP_GIVEN_UP ) {
        isMaking = 0;
        madeKey = 0;
    }
    Count( began );
}

// Whoever moves on it, in every frame.
static void Move( const lowerSheet_t *to, unsigned now )
{
    unsigned sum, began = Clock_Microseconds();

    if ( !page->Put || !isShown || ( now - placedAt < MOVE_LEAST && !shotPath && !Record_HasLower() ) ) {
        return;
    }
    sum = Lower_Sum( page->Place( to ), &darker, sizeof( darker ) );
    if ( sum != placed || shotPath ) {
        placed = sum;
        placedAt = now;
        page->Put( to, &making->has );
        Show();
        Count( began );
    }
}

// A menu waits there that is nowhere else, or the buttons for one.
static int IsNeeded( void )
{
    return page == &lowerListPage || page == &lowerMainPage || page == &lowerPadPage || ( page == &lowerBattlePage && LowerBattle_HasMenu() );
}

// One step of the page, or a look whether there is to be another one.
static void Make( const lowerSheet_t *to, unsigned now, int blank )
{
    int         isAll = shotPath && !( shotIsNow && page->Put );
    unsigned    key, stirs;

    isMaking = isMaking && !isAll;              // the picture for a test begins anew: the one that is half made is of a moment before
    if ( !isMaking ) {
        if ( !isAll && !Record_HasLower() && isShown && now - doneAt < page->pause ) {
            return;
        }
        key = Lower_Sum( page->Key( to ), &to->w, 2 * sizeof( int ) );
        stirs = page->Stir ? page->Stir() : key;
        if ( stirs != stir ) {
            stir = stirs;
            stirredAt = blank;
            darker = 0;
        }
        darker = blank - stirredAt > HALF_FOR && !IsNeeded() ? 2 : blank - stirredAt > LIGHT_FOR && !darker ? 1 : darker;
        key += page->Put ? 0 : darker;
        doneAt = now;
        if ( !isAll && isShown && key == madeKey ) {
            return;
        }
        madeKey = key;
        isMaking = 1;
        page->Begin( to );
    }
    do {
        Step( to );
    } while ( ( isAll || Record_HasLower() ) && isMaking );   // a film has no clock of a player's
}

static void ForgetPages( void )
{
    LowerMap_Forget();
    LowerBattle_Forget();
    LowerList_Forget();
    LowerMain_Forget();
    isMaking = isShown = 0;
}

static void ForgetBar( void )
{
    LowerBar_Disarm();
    free( barDots );
    barDots = NULL;
    barSpace = barKey = 0;
}

static void Frame( void )
{
    static int          wasOn, lastW, lastH;
    const lowerPage_t   *wanted;
    lowerSheet_t        to;
    int                 stays, h;
    unsigned            now = Clock_Microseconds();
    int                 blank = Clock_HostVBlanks();

    lowerTakes = !Lower_IsOn() ? 0 : ( secondBattles ? TAKES_BATTLE : 0 ) | ( secondMenus ? TAKES_MENU : 0 );
    if ( Input_IsHeld() ) {
        stirredAt = blank;
        darker = 0;
    }
    if ( !Lower_IsOn() ) {
        if ( wasOn ) {
            wasOn = 0;
            last = NULL;
            ForgetPages();
            ForgetBar();
            LowerTouch_Forget();
        }
        return;
    }
    wasOn = 1;
    to.w = wantedW;
    to.h = wantedH;
    if ( to.w != lastW || to.h != lastH ) {     // another screen
        lastW = to.w;
        lastH = to.h;
        ForgetPages();
    }
    if ( to.w < SIDE_LEAST || to.h < SIDE_LEAST || ( making->w != to.w || making->h != to.h || !making->room ) ) {
        isMaking = 0;
        if ( to.w < SIDE_LEAST || to.h < SIDE_LEAST || !MakeRoom( making, to.w, to.h ) ) {
            return;
        }
    }
    to.dots = making->dots;
    to.by = to.w / UNITS_W < to.h / UNITS_H ? to.w / UNITS_W : to.h / UNITS_H;
    to.by = to.by < 1 ? 1 : to.by;
    wanted = WantedPage();
    if ( wanted != page ) {
        page = wanted;
        isMaking = isShown = 0;
        LowerBar_Disarm();
        if ( page == &lowerListPage ) {
            LowerList_Return();
        }
    }
    sheet = to;
    stays = setMenuOpen && page != &lowerPadPage;       // what is there, until it closes
    h = stays ? barH : LowerBar_Choose( &to );
    if ( h != barH ) {                          // the setting is another one, or the battery is known now
        barH = h;
        making->bar = 0;
        last = NULL;
        ForgetPages();
    }
    LowerBar_Frame();
    if ( stays ) {
        ShowBar( shotPath != NULL );
        return;
    }
    if ( LowerTouch_Frame( &to, page, darker == 2 ) ) {
        stirredAt = blank;
        darker = 0;
    }
    to.dots += barH * to.w;
    to.h -= barH;
    Make( &to, now, blank );
    to.dots = making->dots + barH * to.w;       // that may have been handed over
    Move( &to, now );
    ShowBar( 0 );
}

void Lower_Frame( void )
{
    Port_Apart( Frame );
    LowerMap_EndFrame();
}

lowerSpot_t Lower_At( const lowerPage_t *of, int x, int y )
{
    static const lowerSpot_t    nothing;
    lowerSheet_t                to = sheet;

    if ( y < barH ) {
        return LowerBar_At( &sheet, x, y );
    }
    to.h -= barH;
    return of->At ? of->At( &to, x, y - barH ) : nothing;
}

// By looking everywhere, as a finger would: so a test presses what is shown and where it is shown.
int Lower_FindSpot( const char *what, int number, int *x, int *y )
{
    static const char *const    names[] = { "", "icon", "line", "card", "back", "yes", "speed", "states", "save", "load", "previous", "next", "trade", "tool", "menu", "tools", "key" };
    int                         kind = 0, count = 0, sumX = 0, sumY = 0, i, atX, atY;

    for ( i = 1; i < sizeof( names ) / sizeof( *names ); i++ ) {
        kind = strcmp( what, names[i] ) ? kind : i;
    }
    for ( atY = 0; Lower_IsOn() && page && isShown && atY < sheet.h; atY += 3 ) {
        for ( atX = 0; atX < sheet.w; atX += 3 ) {
            lowerSpot_t spot = Lower_At( page, atX, atY );

            if ( spot.what == kind && kind && spot.number == number ) {
                sumX += atX;
                sumY += atY;
                count++;
            }
        }
    }
    *x = count ? sumX / count : 0;
    *y = count ? sumY / count : 0;
    return count;
}

void Lower_WriteShot( const char *path, int isNow )
{
    shotPath = Lower_IsOn() ? path : NULL;
    shotIsNow = isNow;
}

int Lower_HasShot( void )
{
    return !shotPath;
}

void Lower_TakenUp( void )
{
    page = NULL;
    LowerMap_Forget();
    LowerBattle_Forget();
    LowerList_Forget();
    LowerMain_Forget();
    LowerTouch_Forget();
    LowerBar_Disarm();
}

/* ===== The menu of a battle ===== */

int Lower_WantsList( void )
{
    return Lower_IsOn() && Program_IsPlayed() && Lower_Scene() == LOWER_BATTLE;
}

void Lower_TakeList( void )
{
    if ( windowsNoted && Lower_WantsList() ) {
        unsigned began = Clock_Microseconds();

        Port_Apart( LowerBattle_Take );
        Count( began );
    }
}
