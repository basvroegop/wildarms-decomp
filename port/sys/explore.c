// explore.c -- a player for long tests that finds its way: the command "explore" of the scripted player (play.c)
//
// On the field it walks from tile to tile, each time to the neighbour it has been on least, and remembers where it could
// not go. So it covers a map, goes through its doors and on to the next. What stands in its way it speaks to or searches,
// once. It answers texts and battles with cross, long talks also with circle, and leaves menus.
//
// With a goal (the commands "go" and "talk") it takes the shortest way over the tiles that have not turned out to be
// blocked: it expects every new tile to be free, and learns.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define TILE            size                    // dots: tiles to explore, quarters (some ways are not on a tile) to a goal
#define NEAR_GOAL       4                       // quarters: a person or a chest at the goal is in the way
#define TABLE           65536                   // tiles, a power of two
#define BLOCKED_COST    40

// include/main/game_state.h, sys_main.h
#define STATE_MAP       6                       // gameState.map
#define STATE_LEADER    0x408                   // gameState.leader
#define BODY_X          4
#define BODY_Z          8
#define BODY_MIDDLE     0x18                    // two halfwords: the middle of its box from its place
#define ACTOR_SIZE      0xA0                    // fldActors: fldActor_t.body
#define ACTOR_BODY      0x3C
#define ACTOR_DEF       4                       // fldActor_t.def, into fldMap.actorDefs
#define ACTOR_FLAGS     0x90
#define ACTF_ON_TOUCH   0x00010000
#define MAP_DEFS        0x3C
#define DEF_SIZE        18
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
static int      size = 16;
static unsigned seed;
static unsigned gameState, runFlags, mapChange, currentArea;
static int      way, ahead, still, asking, heldUp, frames;
static int      inMenu;                     // or in a talk or a battle
static int      quiet;                      // frames of a script without a text
static int      lastX, lastZ, map, fromX, fromZ;

#define REACH           80                      // tiles around the goal and the leader that a way may use
#define FIELD           ( 4 * REACH )

static int      hasGoal, goalActor = -1, goalX, goalZ;     // an actor's kind, or -1; tiles
static int      goalMap;                        // the map at the start: leaving it is an arrival
static int      goalArea;
static int      goalTalk;                       // a talk at the goal has begun

typedef struct {
    int left, top, right, bottom;               // dots, for the leader's place
} box_t;

static box_t    exits[64];                      // the doors to keep away from: the one he came through, or (inside) all
static int      goalInside;
static int      exitCount;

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

// How often a way out of a tile failed, without making a new tile.
static int Blocked( int x, int z, int out )
{
    unsigned at = ( x * 73856093u ^ z * 19349663u ^ map * 83492791u ) % TABLE;

    while ( tiles[at].used && ( tiles[at].map != map || tiles[at].x != x || tiles[at].z != z ) ) {
        at = ( at + 1 ) % TABLE;
    }
    return tiles[at].used ? tiles[at].blocked[out] : 0;
}

// Whether the leader in the middle of this tile touches a door to keep away from.
static int IsExit( int x, int z )
{
    int i;

    x = x * TILE + TILE / 2;
    z = z * TILE + TILE / 2;
    for ( i = 0; i < exitCount; i++ ) {
        if ( x > exits[i].left && x < exits[i].right && z > exits[i].top && z < exits[i].bottom ) {
            return 1;
        }
    }
    return 0;
}

// The first step of the shortest way to the goal, -1 when there is none. Searches from the goal to the leader's tile.
static int StepToGoal( int x, int z )
{
    static int  queue[FIELD * FIELD];
    static char seen[FIELD * FIELD];
    int         left = ( x + goalX - FIELD ) / 2, top = ( z + goalZ - FIELD ) / 2;
    int         level, head, tail, i;

    if ( abs( x - goalX ) >= FIELD - 2 || abs( z - goalZ ) >= FIELD - 2 ) {
        return -1;
    }
    for ( level = 0; level < 4; level++ ) {             // first only free ways, then those that failed seldom
        memset( seen, 0, sizeof( seen ) );
        head = tail = 0;
        queue[tail++] = ( goalZ - top ) * FIELD + goalX - left;
        seen[queue[0]] = 1;
        while ( head < tail ) {
            int atX = queue[head] % FIELD, atZ = queue[head] / FIELD;

            head++;
            for ( i = 0; i < 4; i++ ) {                 // from the tile before, by way i, to this one
                int fromX = atX - stepX[i], fromZ = atZ - stepZ[i], n = fromZ * FIELD + fromX;

                if ( fromX < 0 || fromZ < 0 || fromX >= FIELD || fromZ >= FIELD || seen[n]
                     || fromX + left < 0 || fromZ + top < 0
                     || ( Blocked( fromX + left, fromZ + top, i ) > level + ( head == 1 ? 2 : 0 ) ) ) {
                    continue;
                }
                if ( fromX + left == x && fromZ + top == z ) {
                    return i;
                }
                seen[n] = 1;
                if ( level < 3 && IsExit( fromX + left, fromZ + top ) ) {
                    continue;
                }
                queue[tail++] = n;
            }
        }
    }
    return -1;
}

static void Choose( int x, int z )
{
    tile_t  *here = Tile( x, z );
    int     best = 0x7FFFFFFF, i, chosen = 0;

    here->visits++;
    if ( hasGoal ) {
        i = StepToGoal( x, z );
        if ( i >= 0 ) {
            way = i;
            fromX = x;
            fromZ = z;
            still = heldUp = asking = ahead = 0;
            if ( abs( x - goalX ) + abs( z - goalZ ) <= NEAR_GOAL ) {   // what is in the way is what we want
                here->asked[i] = 0;
            }
            return;
        }
    }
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
    still = heldUp = asking = ahead = 0;
}

void Explore_Start( unsigned newSeed )
{
    if ( !tiles ) {
        tiles = calloc( TABLE, sizeof( *tiles ) );
        gameState = Play_Symbol( "gameState" );
        runFlags = Play_Symbol( "runFlags" );
        mapChange = Play_Symbol( "mapChange" );
        currentArea = Play_Symbol( "currentArea" );
        if ( !tiles || !gameState || !runFlags || !mapChange || !currentArea ) {
            Port_Stop( "explore: no memory, or no port/names.txt" );
        }
    }
    seed = newSeed * 7919 + 1;
    fromX = -1;
    frames = 0;
    hasGoal = 0;
    size = 16;
}

// Where the actor of the goal's kind is (the nearest one, for there can be more), and the doors to keep away
// from: at the start those the leader stands at, or all.
static void FindActors( void )
{
    unsigned    actor = Play_Symbol( "fldActors" ), defs = Word32( Play_Symbol( "fldMap" ) + MAP_DEFS );
    unsigned    leader = Word32( gameState + STATE_LEADER );
    int         best = 0x7FFFFFFF, i, first = frames == 1 || goalInside;

    if ( first ) {
        exitCount = 0;
    }
    for ( i = *(short *)Play_Symbol( "actorCount" ); i > 0; i--, actor += ACTOR_SIZE ) {
        int x = Word32( actor + ACTOR_BODY + BODY_X ), z = Word32( actor + ACTOR_BODY + BODY_Z );
        int away = abs( x - Word32( leader + BODY_X ) ) + abs( z - Word32( leader + BODY_Z ) );

        int isGoal = goalActor >= 0 && Word32( actor + ACTOR_DEF ) == (int)defs + goalActor * DEF_SIZE;

        if ( first && !isGoal && ( Word32( actor + ACTOR_FLAGS ) & ACTF_ON_TOUCH ) && ( goalInside || away < 32 ) && exitCount < 64 ) {
            const short *box = (short *)( actor + ACTOR_BODY + BODY_MIDDLE );   // middle x, z, width, depth
            const short *own = (short *)( leader + BODY_MIDDLE );
            int         atX = x + box[0] - own[0], atZ = z + box[1] - own[1];

            exits[exitCount].left = atX - ( box[2] + own[2] ) / 2;
            exits[exitCount].right = atX + ( box[2] + own[2] ) / 2;
            exits[exitCount].top = atZ - ( box[3] + own[3] ) / 2;
            exits[exitCount++].bottom = atZ + ( box[3] + own[3] ) / 2;
        }
        if ( isGoal && away < best ) {
            best = away;
            // the middle of what it touches, seen from the leader's feet
            goalX = ( x + *(short *)( actor + ACTOR_BODY + BODY_MIDDLE ) ) / TILE;
            goalZ = ( z + *(short *)( actor + ACTOR_BODY + BODY_MIDDLE + 2 ) - *(short *)( leader + BODY_MIDDLE + 2 ) ) / TILE;
        }
    }
}

// A place in dots, or the actor of a kind (kind >= 0; the numbers of the maps' scripts).
void Explore_StartGoal( int x, int z, int kind, int inside )
{
    Explore_Start( 1 );
    hasGoal = 1;
    size = 8;
    goalX = x / TILE;
    goalZ = z / TILE;
    goalActor = kind;
    goalMap = *(unsigned short *)( gameState + STATE_MAP );
    goalArea = *(int *)currentArea;
    goalTalk = 0;
    goalInside = inside;
    exitCount = 0;
}

int Explore_Arrived( void )
{
    unsigned    leader = Word32( gameState + STATE_LEADER );
    int         talking = Word32( runFlags ) & ( RUN_BATTLE | RUN_TALKING | RUN_MENU );
    int         x = Word32( leader + BODY_X ) / TILE, z = Word32( leader + BODY_Z ) / TILE;
    int         jumped = fromX >= 0 && abs( x - fromX ) + abs( z - fromZ ) > 8;     // through a door
    int         near = abs( x - goalX ) + abs( z - goalZ ) <= NEAR_GOAL + 2;
    int         area = *(int *)currentArea;

    if ( !near ) {
        goalArea = area;                        // the one the door at the goal leads out of
    }
    if ( talking || *(short *)mapChange ) {
        if ( talking & RUN_TALKING && near ) {
            goalTalk = 1;
        }
        return 0;
    }
    return goalTalk || jumped || goalMap != *(unsigned short *)( gameState + STATE_MAP )
           || ( goalActor < 0 ? x == goalX && z == goalZ : area != goalArea && near );
}

// The buttons for this frame.
unsigned Explore_Buttons( void )
{
    int         flags = Word32( runFlags );
    // the inside of a house lies over the tiles around it: every area has tiles of its own
    int         now = *(unsigned short *)( gameState + STATE_MAP ) | ( *(int *)currentArea + 1 ) << 8 | size << 20;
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
    if ( hasGoal ) {
        FindActors();
    }
    if ( hasGoal && now == map && fromX >= 0 && abs( x / TILE - fromX ) + abs( z / TILE - fromZ ) > 2 ) {
        Tile( fromX, fromZ )->blocked[way]++;
    }
    if ( now != map || fromX < 0 || abs( x / TILE - fromX ) + abs( z / TILE - fromZ ) > 2 ) {   // brought elsewhere
        if ( hasGoal && fromX >= 0 && now != map && ( now & 0xFF ) == ( map & 0xFF ) ) {
            Tile( fromX, fromZ )->blocked[way]++;       // a door on the way to the goal: next time try another way first
        }
        map = now;
        maps[map & 127]++;
        Choose( x / TILE, z / TILE );
    }
    dx = ( fromX + stepX[way] ) * TILE + TILE / 2 - x;
    dz = ( fromZ + stepZ[way] ) * TILE + TILE / 2 - z;
    // the game itself moves the leader aside at a corner or a stair, so to one side less exact
    if ( abs( stepX[way] ? dx : dz ) <= 2 && abs( stepX[way] ? dz : dx ) <= ( hasGoal ? 5 : 2 ) ) {
        if ( x / TILE != fromX + stepX[way] || z / TILE != fromZ + stepZ[way] ) {
            Tile( fromX, fromZ )->blocked[way]++;       // it slid along a wall to another place
        }
        Choose( x / TILE, z / TILE );
        return 0;
    }
    if ( asking ) {
        asking--;
        return asking > 8 ? BUTTON_CROSS : 0;
    }
    // first the way across, to be in the middle of an opening
    if ( abs( stepX[way] ? dz : dx ) > 2 && still < 8 && !ahead ) {
        held = stepX[way] ? ( dz > 0 ? BUTTON_DOWN : BUTTON_UP ) : ( dx > 0 ? BUTTON_RIGHT : BUTTON_LEFT );
    } else {
        ahead = hasGoal;                        // from here the game may move the leader aside
        held = ways[way];
    }
    still = x == lastX && z == lastZ ? still + 1 : 0;
    lastX = x;
    lastZ = z;
    if ( still > 16 || ++heldUp > ( hasGoal ? 24 : 60 ) ) {
        tile_t *here = Tile( fromX, fromZ );

        if ( !here->asked[way] && ( !hasGoal || abs( fromX - goalX ) + abs( fromZ - goalZ ) <= NEAR_GOAL ) ) {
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
