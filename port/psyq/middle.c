// middle.c -- the picture between two of a battle's: 60 a second where the game has 30 (option "Battles at 60")
//
// The game draws a picture into the hidden half of its display and shows it two vertical blanks later. By then the other half, the
// picture before it, has been on the screen for as long. So when the game has drawn, both pictures are there, and one that lies
// between them can still be drawn and shown at the vertical blank in the middle: "in time". The game's own come when they always come:
// nothing is delayed.
//
// A machine that needs most of a vertical blank for the game's own picture cannot do that. There they come late, from the moment on that
// "in time" has failed more than now and then: the one between when the game wants to show its next picture, and that one a vertical
// blank after it. So there are two vertical blanks to draw both, and everything is seen 16.7 ms later. The game knows nothing
// of it, for only the window's queue does (screen.c, window.c): both pictures are made ready for it at once, before the game draws the next one.
//
// What it consists of is written down while the game's list is drawn, just as it goes into the picture that the window shows (after
// wide.c). It is that same list with every corner half the way back to where it was (between.c). What has no place to go back to stays
// as it is in the new picture: letters, windows, flashes. When the camera has been put elsewhere there is no picture between.
//
// It is drawn into rows of video memory of the port's own, below the stage. The game reads nothing from there, and its lists run only once:
// a list that makes a texture or copies one is not repeated.
//
// It gives way. It is drawn when the game's work for the next picture is done, and only if it should be ready by its vertical blank.
// If that fails more than now and then, also when they come late, the port leaves it alone for a while: 30 pictures a second look better than
// now 60 and then 30. So it does, for longer, on a screen that shows fewer than 60: the pictures would wait for it, and the game's would
// come later than without this.
#include <string.h>
#include "port.h"
#include "raster.h"
#include "corners.h"
#include "between.h"
#include "middle.h"

extern int VSync_Room( int isLate );            // libetc.c

#define PICTURE_W       320
#define PICTURE_H       240
#define SHAPES          6000
#define WORDS           ( SHAPES * 9 )

#define SPARE           1000                    // microseconds
#define SPARE_LATE      3000                    // more, for one that is not ready then makes the game's own late
#define MISS            15                      // one that does not fit weighs as much as so many that do. Now and then one is only left out itself:
#define TOO_OFTEN       40                      // something was loaded. Three close to each other, or one in 15 for a while, are too much
#define REST            15                      // pictures without one after another that did not fit; twice as many each time
#define REST_MOST       120
#define SCREEN_REST     120                     // the same for a screen that is too slow
#define SCREEN_REST_MOST 3600
#define CALM            120                     // so many in a row that did, and a rest is short again
#define SCREEN_CALM     1200
#define ENOUGH          100                     // late pictures that tell whether the next battle can do without

int                     middleTakes;
int                     middleLate;

typedef struct {
    drawState_t     state;
    int             first, length;              // in words
    int             places;
    middle_t        place[PLACES];              // corners between whole dots
} shape_t;

static shape_t          *shapes;
static unsigned long    *words;
static int              shapeCount, wordCount, isFull;
static enum { NOTHING, TAKEN, DRAWN } state;
static int              top;                    // the row of the console's video memory where the game's picture begins

static struct {
    int             isCleared, x0, y0, x1, y1;  // the last ones included
    unsigned short  colour;
} background;

static unsigned         listTook, took;         // microseconds
static unsigned         showTook;               // to bring a late one into the window
static unsigned         expected;               // what a picture between should take, going by the last ones; 0: there were none
static int              rest, nextRest = REST, nextScreenRest = SCREEN_REST, calm;
static int              isRestForScreen;
static int              misses;                 // what they weigh now
static int              drawnCount, leftCount, lateCount;
static unsigned long long tookTotal, listTotal;
static unsigned         tookMost;

static int              isLate;                 // they come late; also in the battles to come, see BeginBattle
static int              isBattles;              // the picture that the game shows next
static int              lateSeen, inTimeToo;    // of the late ones: those that were looked at, and that could have come in time
static int              wentBack;               // a battle has begun in time again, with this resolution

/* ===== Taking down ===== */

void Middle_Background( int isCleared, int x, int y, int w, int h, unsigned short colour )
{
    background.isCleared = isCleared;
    background.x0 = x;
    background.y0 = y;
    background.x1 = x + w - 1;
    background.y1 = y + h - 1;
    background.colour = colour;
}

static int IsPicture( int x0, int y0, int x1, int y1 )
{
    return x0 >= 0 && x1 < PICTURE_W && y0 >= top && y1 < top + PICTURE_H;
}

// The window leaves out more than the one picture in many seconds that a screen of 59.9 Hz has no turn for.
static int IsScreenSlow( void )
{
    static int  seen, last;
    int         isSoon;

    if ( windowSkipped == seen ) {
        return 0;
    }
    isSoon = Clock_HostVBlanks() - last < 60;
    seen = windowSkipped;
    last = Clock_HostVBlanks();
    return isSoon;
}

// Late once is late for the rest of the battle, and for the next ones: that a machine is slow does not change from one to the other, and
// each change would hold a picture or leave one out. But it may have been busy with something else for a while. So when nearly all
// of them could have come in time after all, the next battle begins that way; once, for if they are late again it was not that.
static void BeginBattle( void )
{
    if ( !isLate || lateSeen < ENOUGH ) {
        return;
    }
    if ( !wentBack && inTimeToo >= lateSeen - lateSeen / 50 ) {
        isLate = 0;
        wentBack = 1;
        misses = 0;
        Log_Print( LOG_SYS, "pictures between come in time again: %d of %d would have", inTimeToo, lateSeen );
    }
    lateSeen = inTimeToo = 0;
}

// Another resolution is another machine: what is known of the times counts no more.
static void FollowResolution( void )
{
    static int by = 1;

    if ( by != fineBy ) {
        by = fineBy;
        expected = 0;
        misses = lateSeen = inTimeToo = wentBack = 0;
    }
}

void Middle_BeginList( void )
{
    static int wasBattle;

    state = NOTHING;
    took = 0;
    top = background.y0 >= SECOND_TOP ? SECOND_TOP : 0;
    FollowResolution();
    if ( betweenOn && !wasBattle ) {
        BeginBattle();
    }
    isBattles = wasBattle = betweenOn;
    if ( !sixty || !Between_IsKnown() || rushing || Clock_Speed() > 1 || !background.isCleared
         || !IsPicture( background.x0, background.y0, background.x1, background.y1 ) ) {
        return;
    }
    if ( isLate && !Rush_IsLight() && !MiddleTest_Wants() ) {
        return;                                 // the window takes a picture at each vertical blank then (screen.c)
    }
    if ( rest == 0 && IsScreenSlow() ) {
        isRestForScreen = 1;
        rest = nextScreenRest;
        nextScreenRest = nextScreenRest * 2 < SCREEN_REST_MOST ? nextScreenRest * 2 : SCREEN_REST_MOST;
        calm = 0;
        Log_Print( LOG_SYS, "the screen has no room for pictures between: none for %d of the game's", rest );
    }
    if ( rest > 0 && !MiddleTest_Wants() ) {
        rest--;
        leftCount++;
        return;
    }
    if ( !shapes ) {
        shapes = Program_Memory( SHAPES * sizeof( *shapes ) );
        words = Program_Memory( WORDS * sizeof( *words ) );
        Corner_Passing( words, WORDS * sizeof( *words ) );
    }
    shapeCount = wordCount = isFull = 0;
    middleTakes = 1;
}

// The first row of the picture that is drawn, or of the one before it, as the window shows them: the console's, or the stage's when
// more is shown than the console has.
static int FirstRow( int before )
{
    int second = before ? top == 0 : top != 0, row = second ? SECOND_TOP : 0;

    return stageOn ? row + Stage_Down( second ) : row;
}

void Middle_Take( const unsigned long *word, int length )
{
    shape_t *s = &shapes[shapeCount];
    int     i, down = MIDDLE_TOP - FirstRow( 0 ), right = 0;

    if ( draw.part != DRAW_STAGE ) {
        if ( draw.part != DRAW_USUAL || stageOn || draw.clipX1 >= PICTURE_W ) {
            return;                             // a texture
        }
        right = STAGE_X;
    }
    if ( draw.clipY0 + down < MIDDLE_TOP || draw.clipY1 + down >= MIDDLE_TOP + PICTURE_H ) {
        return;
    }
    if ( shapeCount == SHAPES || wordCount + length > WORDS ) {
        isFull = 1;
        return;
    }
    shapeCount++;
    s->state = draw;
    s->state.part = DRAW_MIDDLE;
    s->state.clipX0 += right;
    s->state.clipX1 += right;
    s->state.clipY0 += down;
    s->state.clipY1 += down;
    s->state.ofsX += right;
    s->state.ofsY += down;
    s->state.stageX += right;
    s->state.stageY += down;
    s->first = wordCount;
    s->length = length;
    memcpy( &words[wordCount], word, length * sizeof( *word ) );
    s->places = Between_Middle( word, s->place );
    for ( i = 0; i < s->places; i++ ) {
        words[wordCount + s->place[i].at] = s->place[i].word;
    }
    if ( s->places == 0 && *word >> 24 < 0x60 ) {
        s->places = Between_Corners( word, s->place );
    }
    wordCount += length;
}

void Middle_EndList( unsigned microseconds )
{
    if ( middleTakes ) {
        middleTakes = 0;
        listTook = microseconds;
        state = isFull ? NOTHING : TAKEN;
    }
}

/* ===== Drawing ===== */

void Middle_TakePicture( int y0, int y1, int *pageX, int *pageY )
{
    if ( y0 >= top && y1 < top + PICTURE_H ) {
        *pageX += STAGE_X;
        *pageY += MIDDLE_TOP - top;
    } else if ( stageOn && y1 < PICTURES_H ) {
        *pageX += STAGE_X;
        *pageY += Stage_Down( Stage_Second( y0, y1 ) );
    }
}

// Rows of one colour, as wide as the picture is shown.
static void DrawRows( int from, int to, unsigned short colour )
{
    drawState_t     usual = draw;
    unsigned long   word[3];

    word[0] = 0x60000000 | ( colour >> 10 & 31 ) << 19 | ( colour >> 5 & 31 ) << 11 | ( colour & 31 ) << 3;
    word[1] = from << 16;
    word[2] = ( to - from + 1 ) << 16 | ( PICTURE_W + 2 * wideBy );
    memset( &draw, 0, sizeof( draw ) );
    draw.part = DRAW_MIDDLE;
    draw.ofsX = draw.stageX = STAGE_X - wideBy;
    draw.ofsY = draw.stageY = MIDDLE_TOP;
    draw.clipX0 = draw.ofsX;
    draw.clipY0 = MIDDLE_TOP;
    draw.clipX1 = draw.ofsX + PICTURE_W + 2 * wideBy - 1;
    draw.clipY1 = MIDDLE_TOP + PICTURE_H - 1;
    Raster_Draw( word, 3 );
    draw = usual;
}

// The game's colour, and black where it leaves something of the 240 rows.
static void DrawBackground( void )
{
    int last = background.y0 <= top && background.y1 >= top + SECOND_TOP - 1 ? top + PICTURE_H - 1 : background.y1;

    if ( fineBy > 1 ) {
        Fine_Fill( 0, MIDDLE_TOP, VRAM_W - 1, MIDDLE_TOP + PICTURE_H - 1 );
    }
    DrawRows( 0, PICTURE_H - 1, 0 );
    DrawRows( background.y0 - top, last - top, background.colour );
}

static void DrawShapes( void )
{
    drawState_t usual = draw;
    int         i, j;

    for ( i = 0; i < shapeCount; i++ ) {
        const shape_t   *s = &shapes[i];

        draw = s->state;
        for ( j = 0; j < s->places; j++ ) {
            Corner_Note( &words[s->first + s->place[j].at], s->place[j].x, s->place[j].y );
        }
        Raster_Draw( &words[s->first], s->length );
    }
    Laid_Settle();
    draw = usual;
}

// It takes a half of what the game's own does, and a quarter at a higher resolution, where several cores draw it. But from one picture to the
// next its time changes less than that of the game's, so what the last ones took tells more.
static unsigned Expected( void )
{
    return expected ? expected : fineBy > 1 ? listTook / 4 : listTook / 2;
}

// There was no time for one. 1: from now on they come late, and this one is the first.
static int IsFirstLate( void )
{
    int isOften;

    if ( !isLate && !Rush_IsLight() ) {
        leftCount++;                            // a battle's first pictures say nothing of the others
        return 0;
    }
    Log_Print( LOG_SYS, "no time for a picture between%s: %d microseconds left, the game's took %u, this one should take %u", isLate ? ", late" : "",
               VSync_Room( isLate ), listTook, Expected() );
    misses += MISS;
    isOften = misses >= TOO_OFTEN;
    if ( isOften && !isLate ) {
        Log_Print( LOG_SYS, "pictures between come late from now on, and the game's a vertical blank after their time" );
        isLate = 1;
        misses = 0;
        lateSeen = inTimeToo = calm = 0;
        return 1;
    }
    expected -= expected / 4;                   // one that took long, for whatever reason, is forgotten in time
    leftCount++;
    if ( isOften ) {
        isRestForScreen = 0;
        rest = nextRest;
        nextRest = nextRest * 2 < REST_MOST ? nextRest * 2 : REST_MOST;
        misses = TOO_OFTEN - MISS;              // the first one after it tells
        calm = 0;
    }
    return 0;
}

static int HasTime( int late )
{
    int needed = Expected();

    return VSync_Room( late ) >= ( late ? needed + needed / 4 + SPARE_LATE : needed + SPARE );
}

void Middle_Draw( void )
{
    unsigned    start = Clock_Microseconds(), worked = Clock_Worked(), thought = Expected();
    int         isTest = MiddleTest_Wants();

    if ( state != TAKEN ) {
        return;
    }
    state = NOTHING;
    if ( !isTest && !clockFast && !HasTime( isLate ) && !( IsFirstLate() && HasTime( 1 ) ) ) {
        return;
    }
    lateSeen += isLate;
    inTimeToo += isLate && HasTime( 0 );
    Stage_Settle();
    DrawBackground();
    DrawShapes();
    Clock_Drag( worked );
    took = Clock_Microseconds() - start;
    state = DRAWN;
    drawnCount++;
    tookTotal += took;
    listTotal += listTook;
    tookMost = took > tookMost ? took : tookMost;
    Log_Print( LOG_WIN, "between: %u microseconds, the game's took %u, thought %u, %d left", took, listTook, thought, VSync_Room( isLate ) );
    expected = !expected ? took : took > expected ? ( expected + took ) / 2 : ( expected * 7 + took ) / 8;
    misses -= misses > 0;
    if ( ++calm == CALM ) {
        nextRest = REST;
    }
    if ( calm == SCREEN_CALM ) {
        nextScreenRest = SCREEN_REST;
    }
    if ( Log_On( LOG_DOTS ) ) {
        Screen_LogMiddle( STAGE_X, MIDDLE_TOP );
    }
    if ( isTest ) {
        middleRows_t rows = { FirstRow( 1 ), MIDDLE_TOP, FirstRow( 0 ), stageOn ? STAGE_X : 0 };

        MiddleTest_Look( &rows );
    }
}

// Another game is taken up: a picture between that waits to be drawn or shown is of the one before.
void Middle_Forget( void )
{
    state = NOTHING;
    middleTakes = 0;
    took = 0;
    middleLate = isBattles = 0;
    Between_Forget();
}

unsigned Middle_Took( void )
{
    return took + showTook;
}

/* ===== Showing ===== */

// The game goes on, and shows the picture that it has drawn. Only pictures of a battle that keeps its pace come late; when that ends, for
// whatever reason, the next one of the game's comes at its own time again.
void Middle_NextFrame( int blanks )
{
    int isSteady = isBattles && sixty && blanks > 1 && !clockFast && Clock_Speed() == 1 && !rushing && Rush_IsLight();

    showTook = 0;
    if ( state == DRAWN && isSteady && !isLate && !IsFirstLate() ) {
        state = NOTHING;                        // it was ready too late for its vertical blank
        drawnCount--;
    }
    middleLate = isSteady && isLate && !( rest > 0 && isRestForScreen );
    isBattles = 0;
}

int Middle_ShowLate( int y )
{
    if ( state != DRAWN || ( y >= SECOND_TOP ) != ( top != 0 ) ) {
        return 0;
    }
    state = NOTHING;
    lateCount++;
    Log_Print( LOG_WIN, "blank %d: a picture between, late", Clock_HostVBlanks() );
    Screen_ShowBetween( STAGE_X, MIDDLE_TOP - FirstRow( 0 ) );
    return 1;
}

void Middle_ShowTook( unsigned microseconds )
{
    showTook = microseconds;
}

int Middle_Show( void )
{
    if ( state != DRAWN || isLate ) {
        return 0;
    }
    state = NOTHING;
    if ( !clockFast && VSync_Room( 0 ) < -BLANK_TIME / 4 ) {
        return 0;                               // too late: the next one of the game's is close
    }
    Log_Print( LOG_WIN, "blank %d: a picture between", Clock_HostVBlanks() );
    Screen_ShowBetween( STAGE_X, MIDDLE_TOP - FirstRow( 1 ) );
    return 1;
}

void Middle_LogTimes( void )
{
    if ( drawnCount || leftCount ) {
        Log_Always( "between: %d pictures, %.2f ms each, %.2f ms at most, beside %.2f ms for the game's own; %d left out, %d came late", drawnCount,
                    drawnCount ? tookTotal / 1000.0 / drawnCount : 0, tookMost / 1000.0, drawnCount ? listTotal / 1000.0 / drawnCount : 0,
                    leftCount, lateCount );
    }
}
