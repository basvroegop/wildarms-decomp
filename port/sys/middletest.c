// middletest.c -- for tests of the pictures between (middle.c; port/tests/sixty.py): whether each lies between its neighbours, and all three as a
// picture
//
// With --log=mid each dot of a picture between is looked for around its place in the picture before it and in the one after it, as far
// as half of what things usually move. One that is in neither has come from somewhere else. A few are where edges cross each other.
// What counts is a spot full of them: a tile of 16 x 16 dots.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../psyq/middle.h"

#define PICTURE_W       320
#define PICTURE_H       240
#define TILE            16
#define NEAR            6                       // dots
#define FAR             40
#define ALIKE           3                       // of 31 steps of a colour
#define SHOTS           16

static struct { int from, to; char path[200]; } shots[SHOTS];
static int      shotCount;
static int      pictures, strange;
static int      full[4];                        // pictures whose worst tile has 32, 64, 128, 192 strange dots or more
static int      worst, worstAt;

int MiddleTest_Wants( void )
{
    return shotCount > 0 || Log_On( LOG_MID );
}

int MiddleTest_ParseShots( const char *text )
{
    int length, n;

    if ( shotCount == SHOTS ) {
        return 0;
    }
    n = sscanf( text, "%d-%d:%n", &shots[shotCount].from, &shots[shotCount].to, &length );
    if ( n < 2 ) {
        if ( sscanf( text, "%d:%n", &shots[shotCount].from, &length ) < 1 ) {
            return 0;
        }
        shots[shotCount].to = shots[shotCount].from;
    }
    snprintf( shots[shotCount++].path, sizeof( shots[0].path ), "%s", text + length );
    return 1;
}

/* ===== The three as a picture ===== */

static unsigned Colour24( unsigned dot )
{
    unsigned r = dot & 31, g = dot >> 5 & 31, b = dot >> 10 & 31;

    return ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

static void Write( const char *path, const middleRows_t *rows )
{
    int             w = PICTURE_W + 2 * wideBy, by = fineBy, i, row, x;
    int             top[3] = { rows->before, rows->middle, rows->after };
    int             left[3] = { rows->x - wideBy, STAGE_X - wideBy, rows->x - wideBy };
    unsigned        *to = malloc( ( w * 3 + 8 ) * by * PICTURE_H * by * sizeof( *to ) ), *at = to;
    unsigned short  *line = malloc( w * by * sizeof( *line ) );
    char            name[260];

    if ( !to || !line ) {
        Port_Stop( "no memory for a picture" );
    }
    Fine_Settle();
    for ( row = 0; row < PICTURE_H * by; row++ ) {
        for ( i = 0; i < 3; i++ ) {
            if ( by > 1 ) {
                Fine_ReadRow( left[i], top[i], row, w, line );
            } else {
                memcpy( line, &vram[top[i] + row][left[i]], w * sizeof( *line ) );
            }
            for ( x = 0; x < w * by; x++ ) {
                *at++ = Colour24( line[x] );
            }
            for ( x = 0; i < 2 && x < 4 * by; x++ ) {
                *at++ = 0xFFFFFF;
            }
        }
    }
    snprintf( name, sizeof( name ), "%s_%05d.png", path, frameCount );
    Screen_WritePicture( name, to, ( w * 3 + 8 ) * by, PICTURE_H * by );
    free( to );
    free( line );
}

/* ===== Whether it lies between ===== */

static int IsAlike( unsigned a, unsigned b )
{
    int i, off;

    for ( i = 0; i < 15; i += 5 ) {
        off = (int)( a >> i & 31 ) - (int)( b >> i & 31 );
        if ( off > ALIKE || off < -ALIKE ) {
            return 0;
        }
    }
    return 1;
}

// Whether something like the dot is within so many dots of its place, from the middle outwards.
static int IsNear( unsigned dot, const middleRows_t *rows, int x, int y, int from, int to )
{
    int r, i, k, m;

    for ( r = from; r <= to; r++ ) {
        for ( i = -r; i <= r; i++ ) {
            const int px[4] = { x + i, x + i, x - r, x + r }, py[4] = { y - r, y + r, y + i, y + i };

            for ( k = 0; k < 4; k++ ) {
                if ( px[k] < -wideBy || px[k] >= PICTURE_W + wideBy || py[k] < 0 || py[k] >= PICTURE_H ) {
                    continue;
                }
                for ( m = 0; m < 2; m++ ) {
                    if ( IsAlike( dot, m ? vram[rows->after + py[k]][rows->x + px[k]] : vram[rows->before + py[k]][rows->x + px[k]] ) ) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

static void Compare( const middleRows_t *rows )
{
    static unsigned char    odd[PICTURE_H][STAGE_W];
    int                     x, y, tx, ty, most = 0, count = 0, w = PICTURE_W + 2 * wideBy;

    memset( odd, 0, sizeof( odd ) );
    for ( y = 0; y < PICTURE_H; y++ ) {
        for ( x = 0; x < w; x++ ) {
            odd[y][x] = !IsNear( vram[rows->middle + y][STAGE_X - wideBy + x], rows, x - wideBy, y, 0, NEAR );
        }
    }
    for ( ty = 0; ty < PICTURE_H; ty += TILE ) {
        for ( tx = 0; tx < w; tx += TILE ) {
            int in = 0;

            for ( y = ty; y < ty + TILE; y++ ) {
                for ( x = tx; x < tx + TILE && x < w; x++ ) {
                    in += odd[y][x];
                }
            }
            if ( in < 32 ) {
                continue;                       // a few: not worth a wider look
            }
            for ( in = 0, y = ty; y < ty + TILE; y++ ) {
                for ( x = tx; x < tx + TILE && x < w; x++ ) {
                    in += odd[y][x] && !IsNear( vram[rows->middle + y][STAGE_X - wideBy + x], rows, x - wideBy, y, NEAR + 1, FAR );
                }
            }
            count += in;
            most = in > most ? in : most;
        }
    }
    pictures++;
    strange += count;
    for ( x = 0; x < 4; x++ ) {
        full[x] += most >= ( x < 3 ? 32 << x : 192 );
    }
    if ( most > worst ) {
        worst = most;
        worstAt = frameCount;
    }
    if ( most >= 32 ) {
        Log_Print( LOG_MID, "strange %d: %d dots, %d in a tile", frameCount, count, most );
    }
}

void MiddleTest_Look( const middleRows_t *rows )
{
    int i;

    for ( i = 0; i < shotCount; i++ ) {
        if ( frameCount >= shots[i].from && frameCount <= shots[i].to ) {
            Write( shots[i].path, rows );
        }
    }
    if ( Log_On( LOG_MID ) ) {
        Compare( rows );
    }
}

void MiddleTest_Report( void )
{
    if ( pictures ) {
        Log_Always( "middle: %d pictures, %d strange dots; pictures with 32, 64, 128, 192 in a tile: %d %d %d %d; most %d at frame %d",
                    pictures, strange, full[0], full[1], full[2], full[3], worst, worstAt );
    }
}
