// fine.c -- the finer picture: video memory once more, with two to four times as many dots across and down
//
// The game's video memory (screen.c) stays what it is on the console, whatever the resolution: everything is drawn and
// loaded there first of all, and the game reads only that. This is a second one beside it for the eye. finer.c
// (port/psyq/) draws the same primitives into it with more dots; the window shows it instead of the first.
//
// Most of video memory is never drawn, only loaded: textures, colour tables, films. There the finer picture would hold
// nothing new. So it is kept in tiles of 16 x 16 dots: a tile that is not fine stands for the console's dots, each as
// a block. Loading a picture makes its tiles coarse, drawing into one makes it fine, and then its dots are copied first.
// A flat picture, such as the tiles of the field, would only be the console's dots as blocks: it leaves a coarse tile as it
// is, and the tile just remembers that it was drawn (FLAT). That saves most of the work in the field.
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define TILE            16
#define TILES_W         ( VRAM_W / TILE )
#define TILES_H         ( VRAM_ROWS / TILE )
#define EDGE            64                      // dots between two rows, so that they do not share places in the cache

int                     resolution;             // the setting: 0 is the console's, 1 twice as many dots, ...
int                     coarseCorners;
int                     zoomFiner;
int                     fineBy = 1;
unsigned short          *fineDots;
int                     fineStride;

enum { LOADED, FLAT, FINE };                   // of a tile: only a FINE one has dots of its own in fineDots

static unsigned char    tiles[TILES_H][TILES_W];

// Fine_Coarse only notes the place; the work is done before the next look at the finer picture. (So a loading function leaves
// the same on the game's stack at every resolution. Some functions of the game read what was left there, and the
// game's memory would not be the same to the byte.)
#define PLACES          64

static struct {
    int     x0, y0, x1, y1;
} coarse[PLACES];
static int              coarseCount;

/* ===== A machine that is too slow ===== */

// The game waits for nothing but its own clock. When drawing does not fit in the time of a frame the resolution goes
// down a step, and up again when there is room. A frame is late when the game's work and the drawing took longer than
// the vertical blanks it wants to wait for.
#define FRAMES          16                      // looked at together
#define LATE            5                       // so many of them
#define PATIENCE        600                     // frames before going up again; twice as many each time that fails

static int              lowered;                // the steps in force
static unsigned         drawn;                  // microseconds since the last wait
static int              seen, late, calm, wait = PATIENCE;

static void ForgetPace( void )
{
    lowered = 0;
    seen = late = calm = 0;
    wait = PATIENCE;
}

void Fine_Drawn( unsigned microseconds )
{
    drawn += microseconds;
}

// The game waits for so many vertical blanks, so long after it went on from the last wait.
void Fine_Pace( unsigned microseconds, int blanks )
{
    unsigned    room = blanks * BLANK_TIME, drawing = drawn, finer;

    drawn = 0;
    if ( ( resolution == 0 && zoomFiner == 0 ) || drawing == 0 || clockFast || Clock_Speed() > 1 ) {
        return;                         // drew nothing: loading, or a film. And fast forward may well be as fast as it can
    }
    late += microseconds > room && drawing > microseconds / 2;
    // what it would take a step up, with some to spare
    finer = microseconds - drawing + drawing / ( fineBy * fineBy ) * ( fineBy + 1 ) * ( fineBy + 1 );
    calm = finer < room / 4 * 3 ? calm + 1 : 0;
    if ( ++seen == FRAMES ) {
        if ( late >= LATE && fineBy > 1 ) {
            lowered++;
            calm = 0;
            wait = wait < PATIENCE * 16 ? wait * 2 : wait;
            Log_Print( LOG_SYS, "drawing takes too long: %u of %u microseconds", drawing, room );
        }
        seen = late = 0;
    }
    if ( lowered && calm >= wait ) {
        lowered--;
        calm = 0;
    }
}

/* ===== The factor in force ===== */

// The setting may change at any moment. The new picture begins coarse and is fine with the next frame drawn.
void Fine_Follow( void )
{
    static int  asked;
    int         by;

    if ( asked != resolution ) {
        asked = resolution;
        ForgetPace();
    }
    by = ( zoomFiner ? zoomFiner : resolution + 1 ) - lowered;
    by = by < 1 ? 1 : by;
    if ( by == fineBy ) {
        return;
    }
    Laid_Settle();
    free( fineDots );
    fineDots = NULL;
    fineBy = 1;
    coarseCount = 0;
    memset( tiles, LOADED, sizeof( tiles ) );
    if ( by > 1 ) {
        fineStride = VRAM_W * by + EDGE;
        fineDots = malloc( fineStride * VRAM_ROWS * by * sizeof( *fineDots ) );
        if ( !fineDots ) {
            Log_Always( "no memory for a finer picture" );
            resolution = asked = lowered = 0;
            return;
        }
        fineBy = by;
    }
    Log_Print( LOG_SYS, "resolution: %d x", fineBy );
}

/* ===== Copying from the console's video memory ===== */

// Dots x0 to x1 of the console's row y, each fineBy times, into the rows that belong to it. The switch makes loops of a
// fixed length.
static void CopyRow( int x0, int x1, int y )
{
    unsigned short          *row = fineDots + y * fineBy * fineStride + x0 * fineBy, *to = row;
    const unsigned short    *from = &vram[y][x0], *end = &vram[y][x1 + 1];
    int                     i;

    switch ( fineBy ) {
    case 2:
        for ( ; from < end; from++, to += 2 ) {
            to[0] = to[1] = *from;
        }
        break;
    case 3:
        for ( ; from < end; from++, to += 3 ) {
            to[0] = to[1] = to[2] = *from;
        }
        break;
    default:
        for ( ; from < end; from++, to += 4 ) {
            to[0] = to[1] = to[2] = to[3] = *from;
        }
        break;
    }
    for ( i = 1; i < fineBy; i++ ) {
        memcpy( row + i * fineStride, row, ( to - row ) * sizeof( *row ) );
    }
}

static void MakeCoarse( int x0, int y0, int x1, int y1 );

static void Settle( void )
{
    int i;

    for ( i = 0; i < coarseCount; i++ ) {
        MakeCoarse( coarse[i].x0, coarse[i].y0, coarse[i].x1, coarse[i].y1 );
    }
    coarseCount = 0;
}

// Something will be drawn into these dots, the last ones included. Tiles that are not fine yet begin with the console's dots; the caller
// copies those (Fine_Copy), maybe later. before: what tiles beside each other have been, for Fine_TakeBack.
void Fine_NeedLater( int x0, int y0, int x1, int y1, void (*copy)( int x0, int y0, int x1, int y1, int before ) )
{
    int x, y;

    Settle();
    for ( y = y0 / TILE; y <= y1 / TILE; y++ ) {
        for ( x = x0 / TILE; x <= x1 / TILE; x++ ) {
            int before = tiles[y][x], first = x;

            if ( before == FINE ) {
                continue;
            }
            for ( ; x <= x1 / TILE && tiles[y][x] == before; x++ ) {
                tiles[y][x] = FINE;
            }
            copy( first * TILE, y * TILE, x * TILE - 1, y * TILE + TILE - 1, before );
            x--;
        }
    }
}

void Fine_Copy( int x0, int y0, int x1, int y1 )
{
    for ( ; y0 <= y1; y0++ ) {
        CopyRow( x0, x1, y0 );
    }
}

static void CopyNow( int x0, int y0, int x1, int y1, int before )
{
    (void)before;
    Fine_Copy( x0, y0, x1, y1 );
}

void Fine_Need( int x0, int y0, int x1, int y1 )
{
    Fine_NeedLater( x0, y0, x1, y1, CopyNow );
}

// What was to be drawn there never will be, nor were the console's dots copied.
void Fine_TakeBack( int x0, int y0, int x1, int y1, int before )
{
    int y;

    for ( y = y0 / TILE; y <= y1 / TILE; y++ ) {
        memset( &tiles[y][x0 / TILE], before, x1 / TILE - x0 / TILE + 1 );
    }
}

// Everything in these tiles will be drawn anew, in the finer picture alone.
void Fine_Fill( int x0, int y0, int x1, int y1 )
{
    int y;

    Settle();
    for ( y = y0 / TILE; y <= y1 / TILE; y++ ) {
        memset( &tiles[y][x0 / TILE], FINE, x1 / TILE - x0 / TILE + 1 );
    }
}

// Flat things will be drawn into these dots of the console's. 1: some of the tiles are fine, so they are to be drawn there as
// blocks as well. (In a tile that is not, that does no harm: before its finer dots count they are copied.)
int Fine_Flat( int x0, int y0, int x1, int y1 )
{
    int x, y, any = 0;

    Settle();
    for ( y = y0 / TILE; y <= y1 / TILE; y++ ) {
        for ( x = x0 / TILE; x <= x1 / TILE; x++ ) {
            if ( tiles[y][x] == FINE ) {
                any = 1;
            } else {
                tiles[y][x] = FLAT;
            }
        }
    }
    return any;
}

// whether something was drawn there since the last picture that was loaded
int Fine_Any( int x0, int y0, int x1, int y1 )
{
    int x, y;

    Settle();
    for ( y = y0 / TILE; y <= y1 / TILE; y++ ) {
        for ( x = x0 / TILE; x <= x1 / TILE; x++ ) {
            if ( tiles[y][x] != LOADED ) {
                return 1;
            }
        }
    }
    return 0;
}

// These dots of the console's video memory have new contents that came without finer ones.
void Fine_Coarse( int x0, int y0, int x1, int y1 )
{
    if ( coarseCount == PLACES ) {
        x0 = y0 = coarseCount = 0;                          // more than the game ever loads at once: then all of it
        x1 = VRAM_W - 1;
        y1 = VRAM_ROWS - 1;
    }
    coarse[coarseCount].x0 = x0;
    coarse[coarseCount].y0 = y0;
    coarse[coarseCount].x1 = x1;
    coarse[coarseCount++].y1 = y1;
}

// Whole tiles become coarse; of others only the dots.
static void MakeCoarse( int x0, int y0, int x1, int y1 )
{
    int x, y, row;

    for ( y = y0 / TILE; y <= y1 / TILE; y++ ) {
        for ( x = x0 / TILE; x <= x1 / TILE; x++ ) {
            int left = x * TILE, top = y * TILE, right = left + TILE - 1, bottom = top + TILE - 1;

            if ( tiles[y][x] == LOADED ) {
                continue;
            }
            if ( left >= x0 && right <= x1 && top >= y0 && bottom <= y1 ) {
                tiles[y][x] = LOADED;
                continue;
            }
            if ( tiles[y][x] == FLAT ) {
                continue;
            }
            left = left < x0 ? x0 : left;
            right = right > x1 ? x1 : right;
            for ( row = top < y0 ? y0 : top; row <= bottom && row <= y1; row++ ) {
                CopyRow( left, right, row );
            }
        }
    }
}

// A copy within video memory, before it is done in the console's; the rows go from the top, as there. 0: there is nothing
// fine in it, and the caller says Fine_Coarse afterwards.
int Fine_Move( int x, int y, int w, int h, int toX, int toY )
{
    int row;

    if ( !Fine_Any( x, y, x + w - 1, y + h - 1 ) ) {
        return 0;
    }
    Fine_Need( x, y, x + w - 1, y + h - 1 );
    Fine_Need( toX, toY, toX + w - 1, toY + h - 1 );
    for ( row = 0; row < h * fineBy; row++ ) {
        memmove( fineDots + ( toY * fineBy + row ) * fineStride + toX * fineBy,
                 fineDots + ( y * fineBy + row ) * fineStride + x * fineBy, w * fineBy * sizeof( *fineDots ) );
    }
    return 1;
}

/* ===== Showing ===== */

// Before Fine_ReadRow, which several threads may do at once.
void Fine_Settle( void )
{
    Settle();
}

// Finer row "row" of the picture that begins at x, y, w of the console's dots wide, in 16 bits.
void Fine_ReadRow( int x, int y, int row, int w, unsigned short *to )
{
    int line = y + row / fineBy, end = x + w, i;

    while ( x < end ) {
        int next = ( x / TILE + 1 ) * TILE;

        next = next < end ? next : end;
        if ( tiles[line / TILE][x / TILE] == FINE ) {
            memcpy( to, fineDots + ( y * fineBy + row ) * fineStride + x * fineBy, ( next - x ) * fineBy * sizeof( *to ) );
            to += ( next - x ) * fineBy;
            x = next;
        } else {
            for ( ; x < next; x++ ) {
                for ( i = 0; i < fineBy; i++ ) {
                    *to++ = vram[line][x];
                }
            }
        }
    }
}
