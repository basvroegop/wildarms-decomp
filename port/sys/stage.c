// stage.c -- the stage: rows of video memory below the console's, where a picture is drawn that shows more than the console's
//
// The game's picture is 320 dots wide and lies in video memory, from row 0 or from row 232: it draws one while the other
// is shown. There is no room for more dots beside it, for the textures are there. And a television has 240 lines, of which the game
// uses rows 8 to 231 and leaves the others black. Nor is there room for those: the two pictures would overlap. So with a wider
// picture (the option "Aspect ratio"), or with those rows filled ("Black strips"), everything that is drawn into the picture is
// drawn a second time into rows of the port's own, below the console's 512, with up to 128 columns more on each side
// (port/psyq/wide.c), and the window shows that. So it is when the field is seen from nearer or farther (port/psyq/zoomed.c), or
// the menu of a battle is only on the second screen (lower.c). The console's video memory stays what it is without the options, dot for dot,
// and the game reads only that.
//
// This file has the stage itself: how wide it is, and how it follows what the game loads into its picture, clears in it and
// copies out of it. What nobody draws there is black.
#include <string.h>
#include "port.h"

#define PICTURE_W       320
#define PICTURE_H       240

int         aspect;
int         wideBy;
int         stripsFilled;
int         tallBy;
int         fieldZoom = ZOOM_USUAL, worldZoom = ZOOM_USUAL;
int         stageOn;
int         windowsNoted;
int         windowsInMiddle;
int         sidesRunning;
unsigned    sidesTook;

static const stageRange_t   usual = { 0, PICTURE_W };       // the console's picture alone

/* ===== How much ===== */

// the dots on each side for a screen of w to h; the console's 320 x 240 dots fill 4:3
static int MoreFor( int w, int h )
{
    int more = h > 0 ? ( ( 2 * PICTURE_H * w + h ) / ( 2 * h ) - PICTURE_W ) / 2 : 0;

    return more < 4 ? 0 : more > WIDE_MOST ? WIDE_MOST : more;
}

static int Wanted( void )
{
    switch ( aspect ) {
    case 1:
        return MoreFor( 16, 10 );
    case 2:
        return MoreFor( 16, 9 );
    case 3:
        return MoreFor( screenW, screenH );
    }
    return 0;
}

int Stage_Follow( void )
{
    int more = Wanted(), taller = stripsFilled ? STRIP : 0, on = more || taller || fieldZoom != ZOOM_USUAL || worldZoom != ZOOM_USUAL || lowerTakes;

    if ( more == wideBy && taller == tallBy && on == stageOn ) {
        return 0;
    }
    Laid_Settle();
    wideBy = more;
    tallBy = taller;
    stageOn = on;
    Log_Print( LOG_SYS, "picture: %d dots wide, %d rows", PICTURE_W + 2 * more, PICTURE_H - 2 * STRIP + 2 * taller );
    Stage_SetRange( 0, &usual );
    Stage_SetRange( 1, &usual );
    memset( vram[VRAM_H], 0, STAGE_H * sizeof( vram[0] ) );
    Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_H - 1 );        // nothing finer is drawn in the console's picture from now on
    Fine_Coarse( 0, VRAM_H, VRAM_W - 1, VRAM_ROWS - 1 );
    Stage_Stale();
    return 1;
}

// Only the usual picture of the game shows more. Films and screens of 640 x 480 stay in the middle as they are.
void Stage_Display( displayArea_t *area )
{
    if ( stageOn && area->on && !area->rgb24 && area->x == 0 && area->w == PICTURE_W && area->h <= PICTURE_H
         && ( area->y == 0 || area->y == SECOND_TOP ) ) {
        area->x = STAGE_X - wideBy;
        area->y += Stage_Down( area->y != 0 );
        area->h = tallBy ? PICTURE_H : area->h;
        area->w += 2 * wideBy;
        area->more = 2 * wideBy;
        area->staged = 1;
    }
}

/* ===== What the two pictures hold ===== */

int Stage_Second( int y0, int y1 )
{
    return ( y0 + y1 ) / 2 >= SECOND_TOP + STRIP / 2;       // the first one may use the rows of the second's upper strip
}

int Stage_Down( int second )
{
    return VRAM_H + ( second ? STAGE_STEP - SECOND_TOP : 0 );
}

static stageRange_t ranges[2] = { { 0, PICTURE_W }, { 0, PICTURE_W } };

static void Put( int x0, int x1, int y, unsigned short colour )
{
    for ( ; x0 < x1; x0++ ) {
        vram[y][x0] = colour;
    }
}

void Stage_SetRange( int second, const stageRange_t *range )
{
    stageRange_t    *r = &ranges[second];
    int             left = range->left, right = range->right, narrower = left > r->left || right < r->right;
    int             top = VRAM_H + second * STAGE_STEP, y;

    *r = *range;
    if ( narrower ) {
        Laid_Settle();
        for ( y = top; y < top + PICTURE_H; y++ ) {
            Put( 0, STAGE_X + left, y, 0 );
            Put( STAGE_X + right, STAGE_W, y, 0 );
        }
        if ( left > -WIDE_MOST ) {
            Fine_Coarse( 0, top, STAGE_X + left - 1, top + PICTURE_H - 1 );
        }
        if ( right < PICTURE_W + WIDE_MOST ) {
            Fine_Coarse( STAGE_X + right, top, STAGE_W - 1, top + PICTURE_H - 1 );
        }
    }
}

const stageRange_t *Stage_Range( int second )
{
    return &ranges[second];
}

/* ===== Following the console's video memory ===== */

// The work is done before the stage is next drawn or read, not in the library function the game has called: that has to leave
// the same on the game's stack as without the option (see fine.c).
#define CHANGES         32

static struct {
    int             x, y, w, h;
    int             filled;                     // with one colour, or loaded
    unsigned short  colour;
} changes[CHANGES];
static int      changeCount;

static void Note( int x, int y, int w, int h, int filled, unsigned short colour )
{
    if ( !stageOn || x >= PICTURE_W || y >= PICTURES_H ) {
        return;
    }
    if ( changeCount == CHANGES ) {
        x = y = filled = changeCount = 0;       // then all of it
        w = PICTURE_W;
        h = PICTURES_H;
    }
    changes[changeCount].x = x;
    changes[changeCount].y = y;
    changes[changeCount].w = w;
    changes[changeCount].h = h;
    changes[changeCount].filled = filled;
    changes[changeCount++].colour = colour;
}

void Stage_Loaded( int x, int y, int w, int h )
{
    Note( x, y, w, h, 0, 0 );
}

void Stage_Filled( int x, int y, int w, int h, unsigned short colour )
{
    Note( x, y, w, h, 1, colour );
}

void Stage_Stale( void )
{
    Note( 0, 0, PICTURE_W, PICTURES_H, 0, 0 );
}

// Another game is taken up: the stage has the console's picture of it, with black at the sides, until the game puts one together.
void Stage_TakenUp( void )
{
    Stage_SetRange( 0, &usual );
    Stage_SetRange( 1, &usual );
    changeCount = 0;
    Stage_Stale();
}

// The rows from y0 to y1 - 1 of the console's are new. Those of them that a picture has, and with a colour over the whole picture (isFilled) the
// last ones as well, which are not in its memory: what comes behind the last one.
static int EndOf( int second, int y0, int y1, int *isFilled )
{
    int top = second ? SECOND_TOP : 0;

    *isFilled = *isFilled && y0 <= top && y1 >= top + SECOND_TOP;
    return *isFilled || y1 > top + PICTURE_H ? top + PICTURE_H : y1;
}

static int IsIn( int second, int y0, int y1 )
{
    return second ? y0 >= SECOND_TOP || y1 > PICTURE_H : y0 < SECOND_TOP;
}

// One colour in these dots of the console's, the last ones included: whether that makes whole rows of the first or second picture on the
// stage new, and which.
int Stage_IsCleared( int second, int x0, int y0, int x1, int y1, int *from, int *to )
{
    int top = second ? SECOND_TOP : 0, isFilled = 1;

    if ( x0 > 0 || x1 < PICTURE_W - 1 || !IsIn( second, y0, y1 + 1 ) ) {
        return 0;
    }
    *from = Stage_Down( second ) + ( y0 < top ? top : y0 );
    *to = Stage_Down( second ) + EndOf( second, y0, y1 + 1, &isFilled ) - 1;
    return 1;
}

// What covers whole rows of the console's picture covers the wider ones too: a colour as far as the picture goes, a picture
// with black beside it. A colour over the console's whole picture covers the last rows as well, which are not in its memory.
static void Settle( int second, int x0, int y0, int x1, int y1, int filled, unsigned short colour )
{
    const stageRange_t  *r = &ranges[second];
    int                 top = second ? SECOND_TOP : 0, down = Stage_Down( second ), whole = x0 <= 0 && x1 >= PICTURE_W;
    int                 end = EndOf( second, y0, y1, &filled ), y;

    x0 = x0 < 0 ? 0 : x0;
    x1 = x1 > PICTURE_W ? PICTURE_W : x1;
    y0 = y0 < top ? top : y0;
    Laid_Read( 0, y0, PICTURE_W - 1, end - 1 );
    Laid_Read( 0, down + y0, VRAM_W - 1, down + end - 1 );
    for ( y = y0; y < end; y++ ) {
        if ( whole ) {
            Put( 0, STAGE_X + r->left, down + y, 0 );
            Put( STAGE_X + r->left, STAGE_X, down + y, colour );
            Put( STAGE_X + PICTURE_W, STAGE_X + r->right, down + y, colour );
            Put( STAGE_X + r->right, STAGE_W, down + y, 0 );
        }
        if ( filled && y >= top + SECOND_TOP ) {
            Put( STAGE_X + x0, STAGE_X + x1, down + y, colour );
        } else {
            memcpy( &vram[down + y][STAGE_X + x0], &vram[y][x0], ( x1 - x0 ) * sizeof( vram[0][0] ) );
        }
    }
    if ( y0 < end ) {
        Fine_Coarse( whole ? 0 : STAGE_X + x0, down + y0, whole ? STAGE_W - 1 : STAGE_X + x1 - 1, down + end - 1 );
    }
}

void Stage_Settle( void )
{
    int i;

    for ( i = 0; i < changeCount; i++ ) {
        int x0 = changes[i].x, y0 = changes[i].y, x1 = x0 + changes[i].w, y1 = y0 + changes[i].h, filled = changes[i].filled;
        int colour = filled ? changes[i].colour : 0;

        if ( IsIn( 0, y0, y1 ) ) {
            Settle( 0, x0, y0, x1, y1, filled, colour );
        }
        if ( IsIn( 1, y0, y1 ) ) {
            Settle( 1, x0, y0, x1, y1, filled, colour );
        }
    }
    changeCount = 0;
}

static int IsInPicture( int x, int y, int w, int h )
{
    return x >= 0 && y >= 0 && x + w <= PICTURE_W && y + h <= PICTURES_H;
}

// Before a copy in the console's video memory. A whole picture that is copied to the other one takes its sides along.
int Stage_Move( int x, int y, int w, int h, int toX, int toY )
{
    int from = IsInPicture( x, y, w, h ), to = IsInPicture( toX, toY, w, h ), whole = from && to && w == PICTURE_W, row;
    int second = Stage_Second( y, y + h ), toSecond = Stage_Second( toY, toY + h );

    if ( !stageOn || !( from || to ) ) {
        return 0;
    }
    Stage_Settle();
    Laid_Settle();
    if ( from ) {
        x += STAGE_X - ranges[second].shift;
    }
    if ( whole ) {
        if ( y == second * SECOND_TOP && toY == toSecond * SECOND_TOP && h >= SECOND_TOP && h <= PICTURE_H ) {
            ranges[toSecond] = ranges[second];
            h = PICTURE_H;
        }
        x = toX = 0;
        w = STAGE_W;
    } else if ( to ) {
        toX += STAGE_X - ranges[toSecond].shift;
    }
    y += from ? Stage_Down( second ) : 0;
    toY += to ? Stage_Down( toSecond ) : 0;
    row = fineBy > 1 && Fine_Move( x, y, w, h, toX, toY );
    if ( !to ) {
        return row;                             // the console's dots are those of its own picture
    }
    if ( !row ) {
        Fine_Coarse( toX, toY, toX + w - 1, toY + h - 1 );
    }
    for ( row = 0; row < h; row++ ) {
        memmove( &vram[toY + row][toX], &vram[y + row][x], w * sizeof( vram[0][0] ) );
    }
    return 0;
}
