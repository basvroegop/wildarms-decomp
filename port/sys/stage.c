// stage.c -- the stage: rows of video memory below the console's, where a wider picture is drawn
//
// The game's picture is 320 dots wide and lies in video memory, in rows 0 to 239 or 240 to 479: it draws one while the other
// is shown. There is no room for more dots beside it, for the textures are there. So with a wider picture (the
// option "Picture shape") everything that is drawn into those rows is drawn a second time into rows of the port's own, 512
// further down, with up to 128 columns more on each side (port/psyq/wide.c), and the window shows that. The console's video
// memory stays what it is without the option, dot for dot, and the game reads only that.
//
// This file has the stage itself: how wide it is, and how it follows what the game loads into its picture, clears in it and
// copies out of it. What nobody draws there is black.
#include <string.h>
#include "port.h"

#define PICTURE_W       320
#define PICTURE_H       240

int         aspect;
int         wideBy;
int         sidesRunning;
unsigned    sidesTook;

/* ===== How wide ===== */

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
    int more = Wanted();

    if ( more == wideBy ) {
        return 0;
    }
    wideBy = more;
    Log_Print( LOG_SYS, "picture: %d dots wide", PICTURE_W + 2 * more );
    Stage_SetRange( 0, 0, PICTURE_W, 0 );
    Stage_SetRange( PICTURE_H, 0, PICTURE_W, 0 );
    memset( vram[VRAM_H], 0, STAGE_H * sizeof( vram[0] ) );
    Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_H - 1 );        // nothing finer is drawn in the console's picture from now on
    Fine_Coarse( 0, VRAM_H, VRAM_W - 1, VRAM_ROWS - 1 );
    Stage_Stale();
    return 1;
}

// Only the usual picture of the game becomes wider. Films and screens of 640 x 480 stay in the middle as they are.
void Stage_Display( displayArea_t *area )
{
    if ( wideBy && area->on && !area->rgb24 && area->x == 0 && area->w == PICTURE_W && area->h <= PICTURE_H
         && area->y >= 0 && area->y + area->h <= STAGE_H ) {
        area->x = STAGE_X - wideBy;
        area->y += VRAM_H;
        area->w += 2 * wideBy;
        area->more = 2 * wideBy;
        area->staged = 1;
    }
}

/* ===== What the two pictures hold ===== */

typedef struct {
    int     left, right, shift;                 // Stage_SetRange
} range_t;

static range_t  ranges[2] = { { 0, PICTURE_W, 0 }, { 0, PICTURE_W, 0 } };

static void Put( int x0, int x1, int y, unsigned short colour )
{
    for ( ; x0 < x1; x0++ ) {
        vram[VRAM_H + y][x0] = colour;
    }
}

void Stage_SetRange( int top, int left, int right, int shift )
{
    range_t *r = &ranges[top >= PICTURE_H];
    int     y, narrower = left > r->left || right < r->right;

    top = top >= PICTURE_H ? PICTURE_H : 0;
    r->left = left;
    r->right = right;
    r->shift = shift;
    if ( narrower ) {
        for ( y = top; y < top + PICTURE_H; y++ ) {
            Put( 0, STAGE_X + left, y, 0 );
            Put( STAGE_X + right, STAGE_W, y, 0 );
        }
        if ( left > -WIDE_MOST ) {
            Fine_Coarse( 0, VRAM_H + top, STAGE_X + left - 1, VRAM_H + top + PICTURE_H - 1 );
        }
        if ( right < PICTURE_W + WIDE_MOST ) {
            Fine_Coarse( STAGE_X + right, VRAM_H + top, STAGE_W - 1, VRAM_H + top + PICTURE_H - 1 );
        }
    }
}

void Stage_Range( int top, int *left, int *right, int *shift )
{
    const range_t *r = &ranges[top >= PICTURE_H];

    *left = r->left;
    *right = r->right;
    *shift = r->shift;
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
    if ( !wideBy || x >= PICTURE_W || y >= STAGE_H ) {
        return;
    }
    if ( changeCount == CHANGES ) {
        x = y = filled = changeCount = 0;       // then all of it
        w = PICTURE_W;
        h = STAGE_H;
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
    Note( 0, 0, PICTURE_W, STAGE_H, 0, 0 );
}

// What covers whole rows of the console's picture covers the wider ones too: a colour as far as the picture goes, a picture
// with black beside it.
void Stage_Settle( void )
{
    int i, y;

    for ( i = 0; i < changeCount; i++ ) {
        int x0 = changes[i].x, x1 = x0 + changes[i].w, y1 = changes[i].y + changes[i].h, whole;

        whole = x0 <= 0 && x1 >= PICTURE_W;
        x0 = x0 < 0 ? 0 : x0;
        x1 = x1 > PICTURE_W ? PICTURE_W : x1;
        y1 = y1 > STAGE_H ? STAGE_H : y1;
        for ( y = changes[i].y < 0 ? 0 : changes[i].y; y < y1; y++ ) {
            const range_t   *r = &ranges[y >= PICTURE_H];
            unsigned short  colour = changes[i].filled ? changes[i].colour : 0;

            if ( whole ) {
                Put( 0, STAGE_X + r->left, y, 0 );
                Put( STAGE_X + r->left, STAGE_X, y, colour );
                Put( STAGE_X + PICTURE_W, STAGE_X + r->right, y, colour );
                Put( STAGE_X + r->right, STAGE_W, y, 0 );
            }
            memcpy( &vram[VRAM_H + y][STAGE_X + x0], &vram[y][x0], ( x1 - x0 ) * sizeof( vram[0][0] ) );
        }
        if ( changes[i].y < y1 ) {
            Fine_Coarse( whole ? 0 : STAGE_X + x0, VRAM_H + changes[i].y, whole ? STAGE_W - 1 : STAGE_X + x1 - 1,
                         VRAM_H + y1 - 1 );
        }
    }
    changeCount = 0;
}

static int IsInPicture( int x, int y, int w, int h )
{
    return x >= 0 && y >= 0 && x + w <= PICTURE_W && y + h <= STAGE_H;
}

// Before a copy in the console's video memory. A whole picture that is copied to the other one takes its sides along.
int Stage_Move( int x, int y, int w, int h, int toX, int toY )
{
    int from = IsInPicture( x, y, w, h ), to = IsInPicture( toX, toY, w, h ), row;

    if ( !wideBy || !( from || to ) ) {
        return 0;
    }
    Stage_Settle();
    if ( from ) {
        x += STAGE_X - ranges[y >= PICTURE_H].shift;
    }
    if ( from && to && w == PICTURE_W ) {
        if ( y % PICTURE_H == 0 && toY % PICTURE_H == 0 && h <= PICTURE_H ) {
            ranges[toY >= PICTURE_H] = ranges[y >= PICTURE_H];
        }
        x = toX = 0;
        w = STAGE_W;
    } else if ( to ) {
        toX += STAGE_X - ranges[toY >= PICTURE_H].shift;
    }
    y += from ? VRAM_H : 0;
    toY += to ? VRAM_H : 0;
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
