// middle.c -- the picture between two of a battle's: 60 a second where the game has 30 (option "Battles at 60")
//
// The game draws a picture into the hidden half of its display and shows it two vertical blanks later. By then the other half, the
// picture before it, has been on the screen for as long. So when the game has drawn, both pictures are there, and one that lies
// between them can still be drawn and shown at the vertical blank in the middle. The game's own come when they always come: nothing
// is delayed.
//
// What it consists of is written down while the game's list is drawn, just as it goes into the picture that the window shows (after
// wide.c). It is that same list with every corner half the way back to where it was (between.c). What has no place to go back to stays
// as it is in the new picture: letters, windows, flashes. When the camera has been put elsewhere there is no picture between.
//
// It is drawn into rows of video memory of the port's own, below the stage. The game reads nothing from there, and its lists run only once:
// a list that makes a texture or copies one is not repeated.
//
// It gives way. It is drawn when the game's work for the next picture is done, and only if it should be ready by its vertical blank.
// If not, the port leaves it alone for a while: 30 pictures a second look better than now 60 and then 30. So it does, for longer, on a
// screen that shows fewer than 60: the pictures would wait for it, and the game's would come later than without this.
#include <string.h>
#include "port.h"
#include "raster.h"
#include "corners.h"
#include "between.h"
#include "middle.h"

extern int VSync_Room( void );                  // libetc.c

#define PICTURE_W       320
#define PICTURE_H       240
#define SHAPES          6000
#define WORDS           ( SHAPES * 9 )

#define SPARE           1000                    // microseconds
#define REST            15                      // pictures without one after one that did not fit; twice as many each time
#define REST_MOST       240
#define SCREEN_REST     120                     // the same for a screen that is too slow
#define SCREEN_REST_MOST 3600
#define CALM            120                     // so many in a row that did, and a rest is short again
#define SCREEN_CALM     1200

int                     middleTakes;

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
static unsigned         share = 1024;           // what a picture between takes of what the game's took, in 1024ths
static int              rest, nextRest = REST, nextScreenRest = SCREEN_REST, calm;
static int              drawnCount, leftCount;
static unsigned long long tookTotal, listTotal;
static unsigned         tookMost;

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

void Middle_BeginList( void )
{
    state = NOTHING;
    took = 0;
    top = background.y0 >= SECOND_TOP ? SECOND_TOP : 0;
    if ( !sixty || !Between_IsKnown() || rushing || Clock_Speed() > 1 || !background.isCleared
         || !IsPicture( background.x0, background.y0, background.x1, background.y1 ) ) {
        return;
    }
    if ( rest == 0 && IsScreenSlow() ) {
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

static void DrawBackground( void )
{
    int x, y, last = background.y0 <= top && background.y1 >= top + SECOND_TOP - 1 ? top + PICTURE_H - 1 : background.y1;

    for ( y = 0; y < PICTURE_H; y++ ) {
        unsigned short *row = vram[MIDDLE_TOP + y];
        unsigned short colour = top + y >= background.y0 && top + y <= last ? background.colour : 0;

        for ( x = STAGE_X - wideBy; x < STAGE_X + PICTURE_W + wideBy; x++ ) {
            row[x] = colour;
        }
    }
    Fine_Coarse( 0, MIDDLE_TOP, VRAM_W - 1, MIDDLE_TOP + PICTURE_H - 1 );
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
    draw = usual;
}

static void LeaveOut( void )
{
    share = share > 1024 ? ( share + 1024 ) / 2 : share;        // one that took long, for whatever reason, is forgotten in time
    rest = nextRest;
    nextRest = nextRest * 2 < REST_MOST ? nextRest * 2 : REST_MOST;
    calm = 0;
    leftCount++;
    Log_Print( LOG_SYS, "no time for a picture between: the game's took %u microseconds", listTook );
}

void Middle_Draw( void )
{
    unsigned    start = Clock_Microseconds(), part;
    int         isTest = MiddleTest_Wants();

    if ( state != TAKEN ) {
        return;
    }
    state = NOTHING;
    if ( !isTest && !clockFast && VSync_Room() < (int)( listTook / 1024 * share + SPARE ) ) {
        LeaveOut();
        return;
    }
    Stage_Settle();
    DrawBackground();
    DrawShapes();
    took = Clock_Microseconds() - start;
    if ( drawCost > 1 ) {
        while ( Clock_Microseconds() - start < took * drawCost ) {
        }
        took *= drawCost;
    }
    state = DRAWN;
    drawnCount++;
    tookTotal += took;
    listTotal += listTook;
    tookMost = took > tookMost ? took : tookMost;
    part = listTook ? took * 1024ULL / listTook : 1024;
    share = part > share ? part : ( share * 15 + part ) / 16;
    if ( ++calm == CALM ) {
        nextRest = REST;
    }
    if ( calm == SCREEN_CALM ) {
        nextScreenRest = SCREEN_REST;
    }
    if ( isTest ) {
        middleRows_t rows = { FirstRow( 1 ), MIDDLE_TOP, FirstRow( 0 ), stageOn ? STAGE_X : 0 };

        MiddleTest_Look( &rows );
    }
}

unsigned Middle_Took( void )
{
    return took;
}

int Middle_Show( void )
{
    if ( state != DRAWN ) {
        return 0;
    }
    state = NOTHING;
    if ( !clockFast && VSync_Room() < -BLANK_TIME / 4 ) {
        return 0;                               // too late: the next one of the game's is close
    }
    Log_Print( LOG_WIN, "blank %d: a picture between", Clock_HostVBlanks() );
    Screen_ShowBetween( STAGE_X, MIDDLE_TOP - FirstRow( 1 ) );
    return 1;
}

void Middle_LogTimes( void )
{
    if ( drawnCount || leftCount ) {
        Log_Always( "between: %d pictures, %.2f ms each, %.2f ms at most, beside %.2f ms for the game's own; %d left out", drawnCount,
                    drawnCount ? tookTotal / 1000.0 / drawnCount : 0, tookMost / 1000.0, drawnCount ? listTotal / 1000.0 / drawnCount : 0,
                    leftCount );
    }
}
