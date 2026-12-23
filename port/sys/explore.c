// explore.c -- a player for long tests that finds its way: the command "explore" of the scripted player (play.c)
//
// On the field it walks from tile to tile, each time to the neighbour it has been on least, and remembers where it could
// not go. So it covers a map, goes through its doors and on to the next. What stands in its way it speaks to or searches,
// once. It answers texts and battles with cross, long talks also with circle, and leaves menus.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define TILE            16
#define TABLE           65536                   // tiles, a power of two
#define BLOCKED_COST    40

// include/main/game_state.h, sys_main.h
#define STATE_MAP       6                       // gameState.map
#define STATE_LEADER    0x408                   // gameState.leader
#define BODY_X          4
#define BODY_Z          8
#define RUN_TALKING     0x00000003              // RUNF_TEXTBOX, RUNF_SCRIPT
#define RUN_TEXT        0x00000001              // RUNF_TEXTBOX
#define RUN_MENU        0x20000004              // RUNF_SCREEN, RUNF_MENU
#define RUN_BATTLE      0x44000000              // RUNF_BATTLE, RUNF_WIPE

#define CANCEL          BUTTON_CIRCLE

typedef struct {
    int             used, map, x, z;
    int             visits;
    unsigned short  blocked[4];                 // how often each way out failed
    unsigned char   asked[4];                   // cross was pressed that way
} tile_t;

static const int        stepX[4] = { 0, 1, 0, -1 }, stepZ[4] = { -1, 0, 1, 0 };
static const unsigned   ways[4] = { BUTTON_UP, BUTTON_RIGHT, BUTTON_DOWN, BUTTON_LEFT };

static tile_t   *tiles;
static unsigned seed;
static unsigned gameState, runFlags, mapChange;
static int      way, still, asking, heldUp, frames;
static int      inMenu;                     // or in a talk or a battle
static int      quiet;                      // frames of a script without a text
static int      lastX, lastZ, map, fromX, fromZ;

static int      maps[128], tileCount, battles, talks, wasBattle, wasTalk;

static int Word32( unsigned addr )
{
    return *(int *)addr;
}

static int Random( int n )
{
    seed = seed * 1664525 + 1013904223;
    return ( seed >> 16 ) % n;
}

static tile_t *Tile( int x, int z )
{
    unsigned at = ( x * 73856093u ^ z * 19349663u ^ map * 83492791u ) % TABLE;

    while ( tiles[at].used && ( tiles[at].map != map || tiles[at].x != x || tiles[at].z != z ) ) {
        at = ( at + 1 ) % TABLE;
    }
    if ( !tiles[at].used ) {
        if ( ++tileCount > TABLE * 3 / 4 ) {    // start over
            memset( tiles, 0, TABLE * sizeof( *tiles ) );
            tileCount = 1;
        }
        tiles[at].used = 1;
        tiles[at].map = map;
        tiles[at].x = x;
        tiles[at].z = z;
    }
    return &tiles[at];
}

static void Choose( int x, int z )
{
    tile_t  *here = Tile( x, z );
    int     best = 0x7FFFFFFF, i, chosen = 0;

    here->visits++;
    for ( i = 0; i < 4; i++ ) {
        int cost = Tile( x + stepX[i], z + stepZ[i] )->visits * 4 + here->blocked[i] * BLOCKED_COST
                 + Random( 4 ) - ( i == way ? 2 : 0 );

        if ( cost < best ) {
            best = cost;
            chosen = i;
        }
    }
    way = chosen;
    fromX = x;
    fromZ = z;
    still = heldUp = asking = 0;
}

void Explore_Start( unsigned newSeed )
{
    if ( !tiles ) {
        tiles = calloc( TABLE, sizeof( *tiles ) );
        gameState = Play_Symbol( "gameState" );
        runFlags = Play_Symbol( "runFlags" );
        mapChange = Play_Symbol( "mapChange" );
        if ( !tiles || !gameState || !runFlags || !mapChange ) {
            Port_Stop( "explore: no memory, or no build/main.elf" );
        }
    }
    seed = newSeed * 7919 + 1;
    fromX = -1;
    frames = 0;
}

// The buttons for this frame.
unsigned Explore_Buttons( void )
{
    int         flags = Word32( runFlags );
    int         now = *(unsigned short *)( gameState + STATE_MAP );
    unsigned    leader = Word32( gameState + STATE_LEADER );
    int         x, z, dx, dz;
    unsigned    held = 0;

    frames++;
    battles += ( flags & RUN_BATTLE ) && !wasBattle;
    wasBattle = ( flags & RUN_BATTLE ) != 0;
    talks += ( flags & RUN_TALKING ) && !wasTalk;
    wasTalk = ( flags & RUN_TALKING ) != 0;
    if ( flags & ( RUN_BATTLE | RUN_TALKING | RUN_MENU ) ) {
        inMenu = 1;
        // cross, or CANCEL to leave a menu; after half a minute anything, for an answer that is asked
        int waited = ++heldUp;

        quiet = flags & RUN_TEXT ? 0 : quiet;
        if ( asking ) {                         // it was heard: do not ask again
            asking = 0;
            Tile( fromX, fromZ )->blocked[way]++;
        }

        if ( waited % 12 >= 4 ) {
            return 0;
        }
        if ( waited > 1800 && !( flags & RUN_BATTLE ) ) {
            return waited / 12 % 3 ? 1 << ( 4 + waited / 12 * 7 % 12 ) : BUTTON_CROSS;
        }
        // (a menu's help is a text as well)
        if ( ( flags & RUN_MENU ) && !( flags & RUN_BATTLE ) ) {
            return CANCEL;
        }
        // a press at the end of a script would start it again
        if ( !( flags & ( RUN_BATTLE | RUN_TEXT ) ) && ++quiet < 120 ) {
            return 0;
        }
        // a question that comes back is over with CANCEL
        return waited > 300 && waited / 12 % 8 < 3 && !( flags & RUN_BATTLE ) ? CANCEL : BUTTON_CROSS;
    }
    if ( inMenu ) {
        inMenu = heldUp = still = 0;
        fromX = -1;
    }
    if ( *(short *)mapChange || !Mem_IsRam( (void *)leader, 16 ) ) {
        return 0;
    }
    x = Word32( leader + BODY_X );
    z = Word32( leader + BODY_Z );
    if ( now != map || fromX < 0 || abs( x / TILE - fromX ) + abs( z / TILE - fromZ ) > 2 ) {   // brought elsewhere
        map = now;
        maps[map & 127]++;
        Choose( x / TILE, z / TILE );
    }
    dx = ( fromX + stepX[way] ) * TILE + TILE / 2 - x;
    dz = ( fromZ + stepZ[way] ) * TILE + TILE / 2 - z;
    if ( abs( dx ) <= 2 && abs( dz ) <= 2 ) {
        Choose( x / TILE, z / TILE );
        return 0;
    }
    if ( asking ) {
        asking--;
        return asking > 8 ? BUTTON_CROSS : 0;
    }
    // first the way across, to be in the middle of an opening
    if ( abs( stepX[way] ? dz : dx ) > 2 && still < 8 ) {
        held = stepX[way] ? ( dz > 0 ? BUTTON_DOWN : BUTTON_UP ) : ( dx > 0 ? BUTTON_RIGHT : BUTTON_LEFT );
    } else {
        held = ways[way];
    }
    still = x == lastX && z == lastZ ? still + 1 : 0;
    lastX = x;
    lastZ = z;
    if ( still > 16 || ++heldUp > 60 ) {
        tile_t *here = Tile( fromX, fromZ );

        if ( !here->asked[way] ) {
            here->asked[way] = 1;
            asking = 12;
            still = 0;
            heldUp = 0;
            return ways[way];
        }
        here->blocked[way]++;
        Choose( x / TILE, z / TILE );
    }
    return held;
}

void Explore_Report( void )
{
    int     i, count = 0, n = 0;
    char    list[400] = "";

    for ( i = 0; i < 128; i++ ) {
        if ( maps[i] ) {
            count++;
            if ( n < (int)sizeof( list ) - 8 ) {
                n += sprintf( list + n, " %d", i );
            }
        }
    }
    Log_Always( "explore: %d frames, %d tiles, %d battles, %d talks, %d maps:%s", frames, tileCount, battles, talks, count,
                list );
}
