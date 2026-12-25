// finer_test.c -- the finer picture without the game: raster.c, finer.c, corners.c and fine.c with primitives made here.
// Built and run by port/tests/resolution.py. It prints a line for each check and ends with 1 when one of them fails.
//
//   blocks   flat things of every kind, blending, texture window and mask: each of the console's dots is a block
//   seams    nets of polygons that share corners, on whole dots and between them: every dot is drawn once, none twice
//   place    a polygon covers with more dots what it covers on the console: only its edge differs
//   notes    the fractions of corners anywhere in the game's memory are kept apart (one that is lost tears a model open)
//   any      any words at all: the console's video memory is the same at every resolution, and nothing is written elsewhere
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "port.h"
#include "raster.h"
#include "corners.h"
#include "middle.h"

unsigned short  vram[VRAM_ROWS][VRAM_W];
drawState_t     draw;
int             noDither, clockFast = 1;

int Clock_Speed( void )
{
    return 1;
}

void Log_Always( const char *format, ... )
{
}

void Log_Print( logKind_t kind, const char *format, ... )
{
}

void *Program_Memory( unsigned size )
{
    return calloc( 1, size );
}

int Stage_Second( int y0, int y1 )          // there is no stage here
{
    return 0;
}

int Stage_Down( int second )
{
    return 0;
}

int middleTakes;                            // nor a picture between two of the game's

void Middle_Take( const unsigned long *word, int length )
{
}

void Middle_TakePicture( int y0, int y1, int *pageX, int *pageY )
{
}

void Rows_Do( rowsWork_t todo, const void *on, int rows, int atOnce )
{
    todo( on, 0, 0, rows );
}

static unsigned seed;

static int Random( int n )
{
    seed = seed * 1664525 + 1013904223;
    return ( seed >> 8 ) % n;
}

static unsigned long Word( void )
{
    return (unsigned long)Random( 0x10000 ) << 16 | Random( 0x10000 );
}

static void Start( int factor, unsigned number )
{
    seed = number * 7919 + 1;
    resolution = factor - 1;
    Fine_Follow();
    Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_H - 1 );
    Corner_NextFrame();
    memset( &draw, 0, sizeof( draw ) );
    draw.clipX1 = 319;
    draw.clipY1 = 239;
}

static int Fail( const char *check, int factor, int number, int x, int y )
{
    printf( "%s: number %d at %d x: dot %d, %d\n", check, number, factor, x, y );
    return 0;
}

#define PLACE( x, y )       ( ( (y) & 0xFFFF ) << 16 | ( (x) & 0xFFFF ) )

/* ===== blocks ===== */

static void FlatThing( void )
{
    unsigned long   word[12], *to = word;
    int             x = Random( 340 ) - 10, y = Random( 260 ) - 10, w = 1 + Random( 60 ), h = 1 + Random( 60 );
    int             u = Random( 256 - w ), v = Random( 256 - h ), semi = Random( 2 ) * 2, i;
    int             less = Random( 2 );                 // the last texel left over, as in tiles at the end of a page

    draw.mode = 8 + Random( 7 ) + Random( 2 ) * 16 + Random( 4 ) * 32 + Random( 3 ) * 128 + Random( 2 ) * 512;
    draw.window = Random( 3 ) ? 0 : Random( 0x100000 );
    draw.mask = Random( 3 ) ? 0 : Random( 4 );
    switch ( Random( 4 ) ) {
    case 0:                                             // a rectangle of one colour
        *to++ = ( 0x60 + semi ) << 24 | ( Word() & 0xFFFFFF );
        *to++ = PLACE( x, y );
        *to++ = PLACE( w, h );
        Raster_Draw( word, 0 );
        break;
    case 1:                                             // with a texture
        *to++ = ( 0x64 + semi + Random( 2 ) ) << 24 | ( Word() & 0xFFFFFF );
        *to++ = PLACE( x, y );
        *to++ = ( Word() & 0x7FFF0000 ) | v << 8 | u;
        *to++ = PLACE( w, h );
        Raster_Draw( word, 0 );
        break;
    case 2:                                             // the same as polygons
        *to++ = ( 0x28 + semi ) << 24 | ( Word() & 0xFFFFFF );
        for ( i = 0; i < 4; i++ ) {
            *to++ = PLACE( x + i % 2 * w, y + i / 2 * h );
        }
        Raster_Draw( word, 0 );
        break;
    default:
        *to++ = ( 0x2C + semi + Random( 2 ) ) << 24 | ( Word() & 0xFFFFFF );
        for ( i = 0; i < 4; i++ ) {
            *to++ = PLACE( x + i % 2 * w, y + i / 2 * h );
            *to++ = ( i == 1 ? draw.mode : Word() & 0x7FFF ) << 16 | ( v + i / 2 * ( h - less ) ) << 8 | ( u + i % 2 * ( w - less ) );
        }
        Raster_Draw( word, 0 );
        break;
    }
}

static int Blocks( int factor, int number )
{
    static unsigned short   row[VRAM_W * FINE_MOST];
    int                     x, y, i;

    Start( factor, number );
    for ( y = 0; y < VRAM_H; y++ ) {
        for ( x = 0; x < VRAM_W; x++ ) {
            vram[y][x] = Random( 4 ) ? Random( 0x10000 ) : 0;
        }
    }
    for ( i = 0; i < 300; i++ ) {
        FlatThing();
    }
    Fine_Settle();
    for ( y = 0; y < 240 * factor; y++ ) {
        Fine_ReadRow( 0, 0, y, 320, row );
        for ( x = 0; x < 320 * factor; x++ ) {
            if ( row[x] != vram[y / factor][x / factor] ) {
                return Fail( "blocks", factor, number, x, y );
            }
        }
    }
    return 1;
}

/* ===== seams ===== */

#define NET         8

// Each dot gets one more of 31 with every polygon that covers it.
static int Seams( int factor, int number, int kind )
{
    static unsigned short   row[VRAM_W * FINE_MOST];
    static unsigned long    corner[NET + 1][NET + 1];
    int                     fx[NET + 1][NET + 1], fy[NET + 1][NET + 1], cell = 26, i, j, x, y;

    Start( factor, number );
    memset( vram, 0, sizeof( vram ) );
    for ( y = 0; y < 16; y++ ) {
        for ( x = 0; x < 16; x++ ) {
            vram[y][512 + x] = 0x8421;                  // a texture of one colour that blends: also in every light
        }
    }
    draw.mode = 1 << 5;                                 // back + front
    for ( j = 0; j <= NET; j++ ) {
        for ( i = 0; i <= NET; i++ ) {
            int inX = i > 0 && i < NET, inY = j > 0 && j < NET;

            // 0: slanted, 1: slanted and between whole dots, 2: upright with columns of any width, 3: hardly moved, so that
            // some polygons are upright and their neighbours are not
            x = 40 + i * cell + ( inX ? kind == 2 ? i * 5 % 7 : kind == 3 ? Random( 2 ) : Random( 12 ) : 0 );
            y = 10 + j * cell + ( inY ? kind == 2 ? j * 3 % 5 : kind == 3 ? Random( 2 ) : Random( 12 ) : 0 );
            corner[j][i] = PLACE( x, y );
            fx[j][i] = inX && ( kind == 1 || kind == 3 ) ? Random( 0x10000 ) : 0;
            fy[j][i] = inY && ( kind == 1 || kind == 3 ) ? Random( 0x10000 ) : 0;
        }
    }
    for ( j = 0; j < NET; j++ ) {
        for ( i = 0; i < NET; i++ ) {
            unsigned long   word[16], *to = word;
            int             k, type = Random( 4 );      // F4, FT4, G4, GT4

            for ( k = 0; k < 4; k++ ) {
                if ( k == 0 || type >= 2 ) {
                    *to++ = ( type == 0 ? 0x2A080808 : type == 1 ? 0x2F808080 : type == 2 ? 0x3A080808 : 0x3E808080 );
                }
                *to = corner[j + k / 2][i + k % 2];
                Corner_Note( to++, fx[j + k / 2][i + k % 2], fy[j + k / 2][i + k % 2] );
                if ( type & 1 ) {
                    *to++ = ( k == 1 ? 0x128 : 0 ) << 16 | k / 2 * 15 << 8 | k % 2 * 15;
                }
            }
            Raster_Draw( word, 0 );
        }
    }
    Fine_Settle();
    for ( y = 0; y < 240 * factor; y++ ) {
        Fine_ReadRow( 0, 0, y, 320, row );
        for ( x = 0; x < 320 * factor; x++ ) {
            int in = x >= 40 * factor && x < ( 40 + NET * cell ) * factor && y >= 10 * factor && y < ( 10 + NET * cell ) * factor;

            if ( ( row[x] & 0x7FFF ) != ( in ? 0x0421 : 0 ) ) {
                printf( "%04X ", row[x] );
                return Fail( "seams", factor, number * 10 + kind, x, y );
            }
        }
    }
    return 1;
}

/* ===== place ===== */

static int Place( int factor, int number )
{
    static unsigned short   row[VRAM_W * FINE_MOST];
    unsigned long           word[4] = { 0x20FFFFFF };
    int                     i, x, y, near, x0 = 999, y0 = 999, x1 = -999, y1 = -999;

    Start( factor, number );
    memset( vram, 0, sizeof( vram ) );
    for ( i = 1; i < 4; i++ ) {
        x = Random( 420 ) - 50;
        y = Random( 340 ) - 50;
        x0 = x < x0 ? x : x0;
        y0 = y < y0 ? y : y0;
        x1 = x > x1 ? x : x1;
        y1 = y > y1 ? y : y1;
        word[i] = PLACE( x, y );
    }
    Raster_Draw( word, 0 );
    Fine_Settle();
    for ( y = factor; y < 239 * factor; y++ ) {
        Fine_ReadRow( 0, 0, y, 320, row );
        for ( x = factor; x < 319 * factor; x++ ) {
            const unsigned short *dot = &vram[y / factor][x / factor];

            for ( near = i = 0; i < 9; i++ ) {
                near += dot[( i / 3 - 1 ) * VRAM_W + i % 3 - 1] != 0;
            }
            // (a thin one may show where the console has no dot of it, but not outside its corners)
            if ( ( near == 9 && !row[x] ) || ( row[x] && ( x < x0 * factor || x > x1 * factor || y < y0 * factor || y > y1 * factor ) ) ) {
                return Fail( "place", factor, number, x, y );
            }
        }
    }
    return 1;
}

/* ===== any ===== */

static unsigned AnyThing( int factor, int number )
{
    unsigned    sum = 2166136261u;
    int         i, k, x, y;

    Start( 1, number );
    for ( y = 0; y < VRAM_H; y++ ) {
        for ( x = 0; x < VRAM_W; x++ ) {
            vram[y][x] = Random( 0x10000 );
        }
    }
    Start( factor, number );
    for ( i = 0; i < 400; i++ ) {
        unsigned long word[16];

        if ( i % 10 == 0 ) {
            draw.clipX0 = Random( 1024 );
            draw.clipX1 = Random( 1024 );
            draw.clipY0 = Random( 512 );
            draw.clipY1 = Random( 512 );
            draw.ofsX = Random( 1024 );
            draw.ofsY = Random( 512 );
            draw.mode = Random( 0x800 );
            draw.window = Random( 3 ) ? 0 : Random( 0x100000 );
            draw.mask = Random( 3 ) ? 0 : Random( 4 );
        }
        for ( k = 0; k < 16; k++ ) {
            word[k] = Word();
            if ( Random( 2 ) ) {
                word[k] &= 0x01FF01FF;                      // most places are near the screen
            }
            Corner_Note( &word[k], Random( 0x10000 ), Random( 0x10000 ) );
        }
        word[0] = ( word[0] & 0xFFFFFF ) | ( 0x20 + Random( 0x60 ) ) << 24;
        switch ( word[0] >> 29 ) {
        case 1:
            Raster_Draw( word, 0 );
            break;
        case 2:
            Raster_Draw( word, 2 + ( word[0] >> 28 & 1 ) + 2 );
            break;
        default:
            Raster_Draw( word, 0 );
            break;
        }
    }
    for ( y = 0; y < VRAM_H; y++ ) {
        for ( x = 0; x < VRAM_W; x++ ) {
            sum = ( sum ^ vram[y][x] ) * 16777619u;
        }
    }
    return sum;
}

/* ===== notes ===== */

static int Notes( void )
{
    unsigned    *ram = mmap( (void *)RAM_BASE, RAM_SIZE, PROT_READ | PROT_WRITE,
                             MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0 );
    int         i, x, y;

    if ( ram != (unsigned *)RAM_BASE ) {
        return Fail( "notes: no memory at its place", 1, 0, 0, 0 );
    }
    for ( i = 0; i < RAM_SIZE / 4; i++ ) {
        ram[i] = i % 7;
        Corner_Note( &ram[i], i & 0xFFFF, i >> 8 );
    }
    for ( i = 0; i < RAM_SIZE / 4; i++ ) {
        x = y = -1;
        Corner_Find( &ram[i], &x, &y );
        if ( x != ( i & 0xFFFF ) || y != i >> 8 ) {
            return Fail( "notes", 1, i, x, y );
        }
    }
    ram[5]++;                                               // the game has moved it
    x = y = 0;
    Corner_Find( &ram[5], &x, &y );
    return !x && !y;
}

int main( int argc, char **argv )
{
    int rounds = argc > 1 ? atoi( argv[1] ) : 20, good[5] = { 1, 1, 1, 1, Notes() }, factor, n, kind;

    for ( n = 0; n < rounds; n++ ) {
        unsigned sum = AnyThing( 1, n );

        for ( factor = 2; factor <= FINE_MOST; factor++ ) {
            good[0] = good[0] && Blocks( factor, n );
            for ( kind = 0; kind < 4; kind++ ) {
                good[1] = good[1] && Seams( factor, n, kind );
            }
            for ( kind = 0; kind < 10; kind++ ) {
                good[2] = good[2] && Place( factor, n * 10 + kind );
            }
            if ( AnyThing( factor, n ) != sum ) {
                good[3] = Fail( "any", factor, n, 0, 0 );
            }
        }
    }
    printf( "blocks %s, seams %s, place %s, any %s, notes %s; %d rounds\n", good[0] ? "ok" : "FAILS", good[1] ? "ok" : "FAILS",
            good[2] ? "ok" : "FAILS", good[3] ? "ok" : "FAILS",
            good[4] ? "ok" : "FAILS", rounds );
    return !( good[0] && good[1] && good[2] && good[3] && good[4] );
}
