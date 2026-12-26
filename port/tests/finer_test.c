// finer_test.c -- the finer picture without the game: raster.c, finer.c, corners.c, fine.c, laid.c and stage.c with primitives made here.
// Built and run by port/tests/resolution.py. It prints a line for each check and ends with 1 when one of them fails.
//
//   blocks   flat things of every kind, blending, texture window and mask: each of the console's dots is a block
//   seams    nets of polygons that share corners, on whole dots and between them: every dot is drawn once, none twice
//   place    a polygon covers with more dots what it covers on the console: only its edge differs
//   notes    the fractions of corners anywhere in the game's memory are kept apart (one that is lost tears a model open)
//   any      any words at all: the console's video memory is the same at every resolution, and nothing is written elsewhere
//   laid     pictures with loads, copies, clears and textures taken from pictures between their shapes: drawn in bands, or as late as in fast
//            forward, every dot that somebody looks at is what it is when each shape is drawn at once; at 1 to 4 x, with and without a stage
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "port.h"
#include "raster.h"
#include "corners.h"
#include "middle.h"
#include "zoomed.h"
#include "../game/idle.h"

unsigned short  vram[VRAM_ALL][VRAM_W];
drawState_t     draw;
int             noDither, clockFast = 1;

static int      speed = 1, threads = 1;

const void *Idle_Home( const void *at )
{
    return at;                              // no battle, no copies
}

unsigned short  (*keptVram)[VRAM_W];
volatile int    screenW, screenH;

int Clock_Speed( void )
{
    return speed;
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

int middleTakes;                            // there is no picture between two of the game's
int lowerTakes;                             // there is no second screen

void Middle_Take( const unsigned long *word, int length )
{
}

void Middle_TakePicture( int y0, int y1, int *pageX, int *pageY )
{
}

void Rows_Do( rowsWork_t todo, const void *on, int rows, int atOnce )
{
    while ( rows-- ) {                      // the last one first: none may need another
        todo( on, rows % threads, rows, rows + 1 );
    }
}

void Zoomed_Paint( int second, int row0, int row1 )     // nor a zoom (zoom.py)
{
}

int Rows_Threads( void )
{
    return threads;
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
    Laid_Settle();
    Fine_Follow();
    Stage_Follow();
    memset( vram, 0, sizeof( vram ) );
    Stage_TakenUp();
    Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_ROWS - 1 );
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
    Laid_Settle();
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
    Laid_Settle();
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
    Laid_Settle();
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
    Laid_Settle();
    for ( y = 0; y < VRAM_H; y++ ) {
        for ( x = 0; x < VRAM_W; x++ ) {
            sum = ( sum ^ vram[y][x] ) * 16777619u;
        }
    }
    return sum;
}

/* ===== laid ===== */

// What the window would show of a picture, or a copy of all video memory.
static unsigned SumOf( unsigned sum, int x, int y, int w, int h )
{
    static unsigned short   row[VRAM_W * FINE_MOST];
    int                     i, j;

    Stage_Settle();
    Laid_Read( x, y, x + w - 1, y + h - 1 );
    Fine_Settle();
    for ( i = 0; i < h; i++ ) {
        for ( j = 0; j < w; j++ ) {
            sum = ( sum ^ vram[y + i][x + j] ) * 16777619u;
        }
    }
    for ( i = 0; i < h * fineBy && fineBy > 1; i++ ) {
        Fine_ReadRow( x, y, i, w, row );
        for ( j = 0; j < w * fineBy; j++ ) {
            sum = ( sum ^ row[j] ) * 16777619u;
        }
    }
    return sum;
}

// As libgpu.c does it.
static void ClearOrLoad( int x, int y, int w, int h, int isClear )
{
    int             i, j;
    unsigned short  colour = Random( 0x10000 );

    if ( isClear ) {
        Laid_Clear( x, y, x + w - 1, y + h - 1 );
    }
    Laid_Change( x, y, x + w - 1, y + h - 1 );
    for ( i = y; i < y + h; i++ ) {
        for ( j = x; j < x + w; j++ ) {
            vram[i][j] = isClear ? colour : Random( 0x10000 );
        }
    }
    Fine_Coarse( x, y, x + w - 1, y + h - 1 );
    if ( isClear ) {
        Stage_Filled( x, y, w, h, colour );
    } else {
        Stage_Loaded( x, y, w, h );
    }
}

static void Shape( void )
{
    drawState_t     usual;
    unsigned long   word[16];
    int             k, x = Random( 360 ) - 20, y = Random( 260 ) - 10, texture = Random( 12 );

    // a page of textures; now and then one that is a picture, or colours that lie in one
    draw.mode = ( texture == 0 ? Random( 0x800 ) : 5 + Random( 11 ) + Random( 2 ) * 16 + Random( 4 ) * 32 + Random( 3 ) * 128 + Random( 2 ) * 512 );
    draw.window = Random( 9 ) ? 0 : Random( 0x100000 );
    draw.mask = Random( 9 ) ? 0 : Random( 4 );
    word[0] = ( Word() & 0xFFFFFF ) | ( 0x20 + Random( 0x60 ) ) << 24;
    for ( k = 1; k < 16; k++ ) {
        int isRectangle = word[0] >> 24 >= 0x60;

        word[k] = PLACE( x + Random( 60 ), y + Random( 60 ) );
        if ( ( word[0] >> 26 & 1 ) && ( isRectangle ? k == 2 : ( word[0] >> 28 & 1 ? k % 3 == 2 : k % 2 == 0 ) ) ) {
            word[k] = Random( 0x10000 ) | ( k == ( isRectangle ? 0 : word[0] >> 28 & 1 ? 5 : 4 ) ? draw.mode
                                            : ( texture == 1 ? Random( 512 ) : 480 + Random( 32 ) ) << 6
                                              | ( texture == 1 ? Random( 64 ) : 20 + Random( 44 ) ) ) << 16;
        } else if ( isRectangle && k > 1 ) {
            word[k] = PLACE( 1 + Random( 60 ), 1 + Random( 60 ) );
        }
        Corner_Note( &word[k], Random( 0x10000 ), Random( 0x10000 ) );
    }
    k = word[0] >> 29 == 2 ? 3 + ( word[0] >> 28 & 1 ) : 0;
    if ( !stageOn || draw.clipX1 >= PICTURES_W ) {
        Raster_Draw( word, k );
        return;
    }
    usual = draw;
    draw.part = DRAW_CONSOLE;
    Raster_Draw( word, k );
    draw = usual;
    draw.part = DRAW_STAGE;
    draw.stageX = STAGE_X;
    draw.stageY = Stage_Down( Stage_Second( draw.clipY0, draw.clipY1 ) );
    draw.ofsX += draw.stageX;
    draw.ofsY += draw.stageY;
    draw.clipX0 = STAGE_X - wideBy;
    draw.clipX1 = STAGE_X + PICTURES_W + wideBy - 1;
    draw.clipY0 += draw.stageY;
    draw.clipY1 += draw.stageY;
    Raster_Draw( word, k );
    draw = usual;
}

static unsigned Pictures( int factor, int number, int withThreads, int atSpeed )
{
    unsigned    sum = 2166136261u;
    int         frame, i, x, y;

    threads = withThreads;
    speed = atSpeed;
    aspect = number % 3;
    stripsFilled = number / 3 % 2;
    Start( factor, number );
    for ( y = 0; y < VRAM_H; y++ ) {
        for ( x = 0; x < VRAM_W; x++ ) {
            vram[y][x] = Random( 3 ) ? Random( 0x10000 ) : 0;
        }
    }
    for ( frame = 0; frame < 12; frame++ ) {
        const stageRange_t  range = { -wideBy, PICTURES_W + wideBy, 0, 0 };
        int                 second = frame % 2, whole = Random( 2 ), top = second * SECOND_TOP;

        if ( frame % 3 == 1 ) {
            ClearOrLoad( 320 + Random( 600 ), Random( 440 ), 1 + Random( 64 ), 1 + Random( 64 ), Random( 2 ) );         // a texture
        }
        if ( Random( 8 ) ) {
            ClearOrLoad( 0, whole ? top : top + 8, 320, whole ? 232 : 224, 1 );
        }
        draw.clipX0 = 0;
        draw.clipX1 = 319;
        draw.clipY0 = draw.ofsY = whole ? top : top + 8;
        draw.clipY1 = top + 231;
        if ( stageOn ) {
            Stage_SetRange( second, &range );
            Stage_Settle();
        }
        Corner_NextFrame();
        for ( i = Random( 120 ); i >= 0; i-- ) {
            if ( Random( 100 ) == 0 ) {                         // a texture is made, or something is loaded or cleared in the middle of it
                drawState_t usual = draw;

                draw.clipX0 = draw.ofsX = 320 + Random( 400 );
                draw.clipX1 = 1023;
                draw.clipY0 = draw.ofsY = Random( 200 );
                draw.clipY1 = 511;
                Shape();
                draw = usual;
            } else if ( Random( 200 ) == 0 ) {
                ClearOrLoad( Random( 900 ), Random( 440 ), 1 + Random( 64 ), 1 + Random( 64 ), Random( 2 ) );
            } else {
                Shape();
            }
        }
        Laid_EndList();
        if ( frame % 4 == 3 ) {                                 // the window looks at the one that is ready, or at that of the frame before
            y = ( Random( 2 ) ? second : !second );
            sum = stageOn ? SumOf( sum, STAGE_X - wideBy, VRAM_H + y * STAGE_STEP, PICTURES_W + 2 * wideBy, 240 )
                  : SumOf( sum, 0, y * SECOND_TOP, 320, 240 );
        }
    }
    sum = SumOf( sum, 0, 0, VRAM_W, VRAM_ROWS );
    threads = speed = 1;
    aspect = stripsFilled = 0;
    return sum;
}

static int Laid( int number )
{
    int factor;

    for ( factor = 1; factor <= FINE_MOST; factor++ ) {
        unsigned sum = Pictures( factor, number, 1, 1 );

        if ( Pictures( factor, number, 3, 1 ) != sum ) {
            return Fail( "laid, in bands", factor, number, 0, 0 );
        }
        if ( Pictures( factor, number, 1, 4 ) != sum || Pictures( factor, number, 3, 2 ) != sum ) {
            return Fail( "laid, later", factor, number, 0, 0 );
        }
    }
    return 1;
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
    int rounds = argc > 1 ? atoi( argv[1] ) : 20, good[6] = { 1, 1, 1, 1, Notes(), 1 }, factor, n, kind;

    for ( n = 0; n < rounds; n++ ) {
        unsigned sum = AnyThing( 1, n );

        for ( kind = 0; kind < 10; kind++ ) {
            good[5] = good[5] && Laid( n * 10 + kind );
        }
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
    printf( "blocks %s, seams %s, place %s, any %s, notes %s, laid %s; %d rounds\n", good[0] ? "ok" : "FAILS", good[1] ? "ok" : "FAILS",
            good[2] ? "ok" : "FAILS", good[3] ? "ok" : "FAILS",
            good[4] ? "ok" : "FAILS", good[5] ? "ok" : "FAILS", rounds );
    return !( good[0] && good[1] && good[2] && good[3] && good[4] && good[5] );
}
