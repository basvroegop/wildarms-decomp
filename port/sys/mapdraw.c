// mapdraw.c -- draws a map of a place of the game into a picture in memory. It knows nothing of a screen or of the time:
// it gets what port/game/mapview.c has read, and says nothing about where the picture is shown (minimap.c does).
//
// Two looks, of which the player chooses one (settings.c):
//   LOOK_TILES  the game's own tiles, made smaller: what the player sees anyway, so it gives no secret away
//   LOOK_FLAT   only the ground one can walk on, as flat shapes with an edge
// What the party has not seen yet is left out, or see-through: the program that shows the map mixes such dots with what is behind it.
//
// The ground is found by walking: from the doors, the chests, the people, the leader, and where he has come down before.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapdraw.h"
#include "mapshops.h"

#define TILE            16                      // dots of the game
#define MOST            VIEW_TILES
#define HEIGHTS         4

#define OPAQUE          0xFF000000u

/* ===== The ground ===== */

// what a quarter of a tile is
enum { WALL, FREE, SLOPE_1, SLOPE_2, SLOPE_3, SLOPE_4, HOLE };  // a slope is free on one side: wall in the corner at the lower
                                                // right, lower left, upper right, upper left

static unsigned char    ground[MOST * 2][MOST * 2];     // of the part, from its first tile
static int              groundW, groundH;               // in quarters

static int Wrap( int value, int size )
{
    value %= size;
    return value < 0 ? value + size : value;
}

static unsigned CellAt( const viewLayer_t *layer, int x, int z )
{
    int cellX = Wrap( x + layer->shiftX, layer->cols ), cellZ = Wrap( z + layer->shiftZ, layer->rows );
    int underX = cellX - layer->underX, underZ = cellZ - layer->underZ;

    if ( layer->under && underX >= 0 && underZ >= 0 && underX < layer->underCols && underZ < layer->underRows ) {
        return layer->under[underZ * layer->underCols + underX] & 0x7FFF;      // the last bit is the game's: it has to be drawn
    }
    return layer->cells[cellZ * layer->cols + cellX];
}

// x and z in quarters of the map
static int QuarterAt( const mapView_t *view, int height, int x, int z )
{
    const viewLayer_t   *layer = &view->layers[height / 2];
    unsigned            cell, kind, attr;

    if ( !layer->isDrawn && height / 2 ) {
        return WALL;
    }
    cell = CellAt( layer, x >> 1, z >> 1 );
    attr = layer->attrs[( cell & 0xFFF ) + layer->count * ( height % 2 )];
    if ( !view->world && ( ( attr >> 4 & 63 ) == 2 || ( attr >> 4 & 63 ) == 3 ) ) {
        return HOLE;
    }
    kind = attr >> ( 20 + 3 * ( ( x & 1 ) + 2 * ( z & 1 ) ) ) & 7;
    if ( view->world && ( ( cell & 0x7000 ) == 0x1000 || ( cell & 0x7000 ) == 0x7000 ) ) {
        kind = 0;
    }
    return kind == 0 || kind == 5 ? FREE : kind < 5 ? SLOPE_1 + kind - 1 : WALL;
}

typedef struct {
    short x, z;
} quarter_t;

static quarter_t        queue[MOST * 2 * MOST * 2];
static unsigned char    reached[MOST * 2][MOST * 2];    // a bit for each height
static unsigned char    doorway[MOST * 2][MOST * 2];    // under a door: the way does not go on behind it

static void Walk( const mapView_t *view, const viewRoom_t *part, int height, int fromX, int fromZ )
{
    static const signed char    stepX[4] = { 0, 1, 0, -1 }, stepZ[4] = { -1, 0, 1, 0 };
    int                         head = 0, tail = 0, i;

    queue[tail].x = ( fromX >> 3 ) - part->x0 * 2;
    queue[tail++].z = ( fromZ >> 3 ) - part->z0 * 2;
    for ( ; head < tail; head++ ) {
        int kind;

        for ( i = head ? 0 : -1; i < 4; i++ ) {         // first the place itself
            int x = queue[head].x + ( i < 0 ? 0 : stepX[i] ), z = queue[head].z + ( i < 0 ? 0 : stepZ[i] );

            if ( x < 0 || z < 0 || x >= groundW || z >= groundH || reached[z][x] & 1 << height ) {
                continue;
            }
            kind = QuarterAt( view, height, x + part->x0 * 2, z + part->z0 * 2 );
            if ( kind == WALL ) {
                continue;
            }
            reached[z][x] |= 1 << height;
            if ( ground[z][x] != FREE ) {
                ground[z][x] = kind;
            }
            if ( ( kind == FREE || kind == HOLE ) && i >= 0 && !doorway[z][x] ) {     // a slope lies along a wall: nothing is behind it
                queue[tail].x = x;
                queue[tail++].z = z;
            }
        }
    }
}

static int IsInside( const viewRoom_t *part, int x, int z )
{
    return x >= part->x0 * TILE && x < part->x1 * TILE && z >= part->z0 * TILE && z < part->z1 * TILE;
}

static int IsReached( const viewRoom_t *part, int x, int z, int height )
{
    return reached[( z >> 3 ) - part->z0 * 2][( x >> 3 ) - part->x0 * 2] >> ( height & 3 ) & 1;
}

static void WalkFrom( const mapView_t *view, const viewRoom_t *part, int x, int z, int height )
{
    if ( IsInside( part, x, z ) && !IsReached( part, x, z, height ) ) {
        Walk( view, part, height & 3, x, z );
    }
}

// A room where nobody walks on the upper of a layer's two heights says nothing of use there: free ground lies all through its walls.
// Yet a chest that hangs on a wall can have that height.
static int HasDoorAt( const mapView_t *view, const viewRoom_t *part, int height )
{
    int i;

    for ( i = 0; i < view->doorCount; i++ ) {
        if ( view->doors[i].height == height && IsInside( part, view->doors[i].x, view->doors[i].z ) ) {
            return 1;
        }
    }
    return 0;
}

static void FindGround( const mapView_t *view, const viewRoom_t *part, int fromLeader, const mapStart_t *starts, int startCount )
{
    int i, height, x, z;

    groundW = ( part->x1 - part->x0 ) * 2;
    groundH = ( part->z1 - part->z0 ) * 2;
    memset( ground, WALL, sizeof( ground ) );
    memset( reached, 0, sizeof( reached ) );
    if ( view->world ) {                                // all of it: ships and wings go everywhere
        for ( z = 0; z < groundH; z++ ) {
            for ( x = 0; x < groundW; x++ ) {
                ground[z][x] = QuarterAt( view, 0, x + part->x0 * 2, z + part->z0 * 2 );
            }
        }
        return;
    }
    memset( doorway, 0, sizeof( doorway ) );
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t *door = &view->doors[i];

        for ( z = ( door->z - door->h / 2 ) >> 3; z <= ( door->z + door->h / 2 ) >> 3; z++ ) {
            for ( x = ( door->x - door->w / 2 ) >> 3; x <= ( door->x + door->w / 2 - 1 ) >> 3; x++ ) {
                if ( x >= part->x0 * 2 && x < part->x1 * 2 && z >= part->z0 * 2 && z < part->z1 * 2 ) {
                    doorway[z - part->z0 * 2][x - part->x0 * 2] = 1;
                }
            }
        }
    }
    if ( fromLeader && view->leaderStands ) {
        WalkFrom( view, part, view->leaderX, view->leaderZ, view->height );
    }
    for ( i = 0; i < view->doorCount; i++ ) {           // where the doors lead to. The height is one that a door there has
        const viewDoor_t *door = &view->doors[i];

        for ( height = 0; door->map < 0 && height < HEIGHTS; height++ ) {
            int other;

            for ( other = 0; other < view->doorCount && IsInside( part, door->toX, door->toZ ); other++ ) {
                if ( view->doors[other].height == height && IsInside( part, view->doors[other].x, view->doors[other].z ) ) {
                    Walk( view, part, height, door->toX, door->toZ );
                    break;
                }
            }
        }
    }
    for ( i = 0; i < view->doorCount; i++ ) {           // and a door that no way has come to
        WalkFrom( view, part, view->doors[i].x, view->doors[i].z, view->doors[i].height );
    }
    for ( i = 0; i < view->markCount; i++ ) {           // and an island with a chest or somebody on it
        if ( view->marks[i].kind != MARK_HIDDEN && view->marks[i].kind != MARK_FASTDRAW
             && ( view->marks[i].height % 2 == 0 || HasDoorAt( view, part, view->marks[i].height ) ) ) {
            WalkFrom( view, part, view->marks[i].x, view->marks[i].z, view->marks[i].height );
        }
    }
    for ( i = 0; i < startCount; i++ ) {
        WalkFrom( view, part, starts[i].x, starts[i].z, starts[i].height );
    }
}

int MapDraw_IsNewGround( const mapView_t *view, const viewRoom_t *part, const mapStart_t *starts, int startCount )
{
    if ( view->world || !view->leaderStands || !IsInside( part, view->leaderX, view->leaderZ ) || part->x1 - part->x0 > MOST
         || part->z1 - part->z0 > MOST ) {
        return 0;
    }
    FindGround( view, part, 0, starts, startCount );
    return !IsReached( part, view->leaderX, view->leaderZ, view->height )
           && QuarterAt( view, view->height & 3, view->leaderX >> 3, view->leaderZ >> 3 ) == FREE;
}

/* ===== The game's tiles ===== */

typedef struct {
    const viewPicture_t *picture;
    int                 key;                    // the greater one is drawn later
    int                 mixed;
} item_t;

static unsigned Colour15( unsigned dot )
{
    unsigned r = dot & 31, g = dot >> 5 & 31, b = dot >> 10 & 31;

    return OPAQUE | ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

static unsigned Blend( unsigned back, unsigned front, int mode )
{
    unsigned    colour = OPAQUE;
    int         shift;

    for ( shift = 0; shift < 24; shift += 8 ) {
        int b = back >> shift & 255, f = front >> shift & 255;

        b = mode == 0 ? ( b + f ) / 2 : mode == 1 ? b + f : mode == 2 ? b - f : b + f / 4;
        colour |= (unsigned)( b < 0 ? 0 : b > 255 ? 255 : b ) << shift;
    }
    return colour;
}

static void PaintPicture( const viewPicture_t *picture, int mixed, unsigned dots[TILE][TILE] )
{
    const unsigned short    *colours = &vram[picture->clut >> 6 & 511][( picture->clut & 63 ) * 16];
    int                     pageX = ( picture->tpage & 15 ) * 64, pageY = ( picture->tpage & 16 ) * 16;
    int                     depth = picture->tpage >> 7 & 3, x, z;

    for ( z = 0; z < TILE; z++ ) {
        const unsigned short *line = &vram[pageY + ( ( picture->v + z ) & 255 )][pageX];

        for ( x = 0; x < TILE; x++ ) {
            int             u = ( picture->u + x ) & 255;
            unsigned short  dot = depth == 0 ? colours[line[u >> 2] >> ( u & 3 ) * 4 & 15]
                                : depth == 1 ? colours[line[u >> 1] >> ( u & 1 ) * 8 & 255] : line[u];

            if ( dot ) {
                dots[z][x] = mixed && dot & 0x8000 ? Blend( dots[z][x], Colour15( dot ), picture->tpage >> 5 & 3 )
                           : Colour15( dot );
            }
        }
    }
}

// The order is that of the game's lists for drawing (Fld_DrawLayer, Fld_AddLayers).
static void PaintTile( const mapView_t *view, int x, int z, unsigned dots[TILE][TILE] )
{
    item_t  items[4];
    int     count = 0, i, j;

    memset( dots, 0, TILE * TILE * sizeof( **dots ) );
    for ( i = 1; i >= 0; i-- ) {
        const viewLayer_t   *layer = &view->layers[i];
        unsigned            cell, upper;
        int                 list;

        if ( !layer->isDrawn || layer->moves ) {
            continue;
        }
        cell = CellAt( layer, x, z );
        list = layer->order * 2 + ( cell >> 12 & 1 );
        upper = layer->pictures[cell & 0xFFF].upper;
        if ( ( cell & 0xFFF ) && !( upper & 0x1000 ) ) {
            items[count].picture = &layer->pictures[cell & 0xFFF];
            items[count].key = list * 8;
            items[count++].mixed = upper >> 15;
        }
        if ( upper & 0xFFF ) {
            items[count].picture = &layer->pictures[upper & 0xFFF];
            items[count].key = list * 8 + ( upper & 0x4000 ? 1 : upper & 0x2000 ? 2 : 3 );
            items[count++].mixed = layer->pictures[upper & 0xFFF].upper >> 15;
        }
    }
    for ( i = 0; i < count; i++ ) {
        int first = 0;

        for ( j = 1; j < count; j++ ) {                 // of equal ones the first in the list
            if ( items[j].key < items[first].key ) {
                first = j;
            }
        }
        PaintPicture( items[first].picture, items[first].mixed, dots );
        items[first].key = 0x7FFFFFFF;
    }
}

/* ===== The picture ===== */

#define WORTH_IT        100000                  // dots: a smaller picture is drawn at once, without waking the others

// The middle colour of the game's dots from x0 to x1 - 1 and z0 to z1 - 1. Holes count as nothing.
static unsigned Middle( unsigned dots[TILE][TILE], int x0, int z0, int x1, int z1 )
{
    unsigned    r = 0, g = 0, b = 0, count = 0;
    int         x, z;

    for ( z = z0; z < z1; z++ ) {
        for ( x = x0; x < x1; x++ ) {
            unsigned dot = dots[z][x];

            if ( dot ) {
                r += dot >> 16 & 255;
                g += dot >> 8 & 255;
                b += dot & 255;
                count++;
            }
        }
    }
    if ( count == 0 ) {
        return 0;
    }
    return ( count * 255 / ( ( x1 - x0 ) * ( z1 - z0 ) ) ) << 24 | r / count << 16 | g / count << 8 | b / count;
}

// Whether the dot of a map that has size dots for a tile is on ground: x and z from the part's first tile.
static int IsGround( int x, int z, int size )
{
    int quarterX, quarterZ, inX, inZ, half = size;      // in halves of a dot, so an odd size has quarters too

    if ( x < 0 || z < 0 ) {
        return 0;
    }
    quarterX = ( 2 * x + 1 ) / half;
    quarterZ = ( 2 * z + 1 ) / half;
    if ( quarterX >= groundW || quarterZ >= groundH ) {
        return 0;
    }
    inX = ( 2 * x + 1 ) % half;
    inZ = ( 2 * z + 1 ) % half;
    switch ( ground[quarterZ][quarterX] ) {     // one can walk into a hole, but not over it
    case FREE:
        return 1;
    case SLOPE_1:
        return inX + inZ < half;
    case SLOPE_2:
        return inX > inZ;
    case SLOPE_3:
        return inX < inZ;
    case SLOPE_4:
        return inX + inZ > half;
    }
    return 0;
}

// A dot of a tile as it goes into the map. One that is a hole for the greater part is nothing.
static unsigned Covering( unsigned colour, int isSeen )
{
    return colour >> 24 < MAP_COVERS ? 0 : isSeen ? colour : ( colour & 0xFFFFFF ) | (unsigned)MAP_UNSEEN << 24;
}

// x and z in tiles of the map
static int IsSeen( const mapDrawing_t *to, int x, int z )
{
    int at = z * to->seenCols + x;

    return !to->seen || to->seen[at >> 3] >> ( at & 7 ) & 1;
}

static int IsShown( const mapDrawing_t *to, int x, int z )
{
    return to->whole || IsSeen( to, x, z );
}

#define FLOOR_COLOUR    ( 0xE0000000u | MAP_FLOOR )
#define EDGE_COLOUR     0xFFF0F0F8u
#define DOOR_COLOUR     0xFFFFC830u
#define CHEST_COLOUR    0xFFF868E8u
#define OPEN_COLOUR     0xFFC0A8D0u
#define HIDDEN_COLOUR   0xFF40E0F8u
#define PERSON_COLOUR   0xFF48F060u
#define UNKNOWN_COLOUR  0xFFB0A890u
#define TRAIL_COLOUR    0xFFF8F8F8u
#define DARK            0xFF101018u
#define LEADER_COLOUR   0xFFF83020u

// The flat map goes into the picture row by row, over several cores (rows.c). A quarter of a tile is the same all over, so what does not have to be asked
// of each dot is asked once for it: whether there is ground, whether it has been seen, and whether an edge can be near.
typedef struct {
    const mapDrawing_t  *to;
    const viewRoom_t    *part;
    int                 thick;                  // of the edge
} flat_t;

static int IsFree( int x, int z )               // in quarters
{
    return x >= 0 && z >= 0 && x < groundW && z < groundH && ground[z][x] == FREE;
}

static int IsNearEdge( int x, int z, int thick, int size )
{
    int i, j;

    for ( j = -thick; j <= thick; j++ ) {
        for ( i = -thick; i <= thick; i++ ) {
            if ( i * i + j * j <= thick * thick && !IsGround( x + i, z + j, size ) ) {
                return 1;
            }
        }
    }
    return 0;
}

// from and end: rows of the picture. A dot of free ground is asked for an edge only when one of the quarters around it, as far as an edge is thick, is not free.
static void DrawGroundRows( const void *on, int who, int from, int end )
{
    const flat_t        *flat = on;
    const mapDrawing_t  *to = flat->to;
    int                 size = to->size, thick = flat->thick, z, x, next;

    for ( z = to->top + from; z < to->top + end; z++ ) {
        unsigned    *dots = &to->dots[( z - to->top ) * to->w - to->left];      // of column 0 of the map
        int         quarterZ = ( 2 * z + 1 ) / size, above = ( 2 * ( z - thick ) + 1 ) / size, below = ( 2 * ( z + thick ) + 1 ) / size;

        if ( z < 0 || quarterZ >= groundH ) {
            continue;
        }
        above = z < thick ? -1 : above;
        for ( x = to->left < 0 ? 0 : to->left; x < to->left + to->w; x = next ) {
            int         quarterX = ( 2 * x + 1 ) / size, tileX = flat->part->x0 + quarterX / 2, tileZ = flat->part->z0 + quarterZ / 2, kind, isSeen, isInner;
            unsigned    floor, edge;

            if ( quarterX >= groundW ) {
                break;
            }
            next = ( quarterX + 1 ) * size / 2;                   // the first dot of the next quarter
            next = next > to->left + to->w ? to->left + to->w : next;
            kind = ground[quarterZ][quarterX];
            if ( kind == WALL || kind == HOLE || !IsShown( to, tileX, tileZ ) ) {
                continue;
            }
            isSeen = IsSeen( to, tileX, tileZ );
            floor = Covering( FLOOR_COLOUR, isSeen );
            edge = Covering( EDGE_COLOUR, isSeen );
            isInner = kind == FREE && IsFree( quarterX, above ) && IsFree( quarterX, below );
            for ( ; x < next; x++ ) {
                int before = x < thick ? -1 : ( 2 * ( x - thick ) + 1 ) / size, behind = ( 2 * ( x + thick ) + 1 ) / size;

                if ( isInner && ( before == quarterX || ( IsFree( before, quarterZ ) && IsFree( before, above ) && IsFree( before, below ) ) )
                     && ( behind == quarterX || ( IsFree( behind, quarterZ ) && IsFree( behind, above ) && IsFree( behind, below ) ) ) ) {
                    dots[x] = floor;
                } else if ( kind == FREE || IsGround( x, z, size ) ) {
                    dots[x] = IsNearEdge( x, z, thick, size ) ? edge : floor;
                }
            }
        }
    }
}

static void DrawGround( const mapDrawing_t *to, const viewRoom_t *part )
{
    const flat_t flat = { to, part, to->size / 8 > 0 ? to->size / 8 : 1 };

    if ( to->w * to->h >= WORTH_IT ) {
        Rows_Do( DrawGroundRows, &flat, to->h, 16 );
    } else {
        DrawGroundRows( &flat, 0, 0, to->h );
    }
}

// The game's tiles at the size asked for, each kept: there are few kinds in a room, and each comes many times. What a tile looks
// like hangs on its two cells and on what the room makes of the layers.
#define KEPT_DOTS       ( 1 << 20 )

typedef struct {
    const void  *cells;                         // whose they are, what follows too
    int         map, room, size;
    int         light;                          // so much lighter, in 256ths
    int         count;                          // of the places
    unsigned    *dots;                          // made when a map is wanted for the first time
    unsigned    *cellsOf;                       // of each place, 0: nothing is there yet
    unsigned    *usedFor;                       // the number of the last picture that needed it
} kept_t;

static kept_t           keeps[2];               // the second one for the second screen
static kept_t           *kept = &keeps[0];      // of the picture that is drawn now

static unsigned CellsAt( const mapView_t *view, int x, int z )
{
    const viewLayer_t *over = &view->layers[1];

    return ( CellAt( &view->layers[0], x, z ) | ( over->isDrawn && !over->moves ? CellAt( over, x, z ) : 0 ) << 16 ) ^ 0x80000000u;
}

// How much lighter a place has to be: its bright dots, looked at in some of its tiles, come near a middle light.
#define LOOKED_AT       400                     // tiles
#define DARK_DOT        12                      // what is nearly black does not count, it is nothing
#define LIGHT_WANTED    88
#define LIGHTER_MOST    640                     // 2.5 times

static int FindLight( const mapView_t *view, const viewRoom_t *part )
{
    static unsigned dots[TILE][TILE];
    int             w = part->x1 - part->x0, tiles = w * ( part->z1 - part->z0 ), step = tiles / LOOKED_AT + 1, at, i;
    unsigned        sum = 0, count = 0;

    step += step % 2 == 0 || w % step == 0;             // not always the same columns
    for ( at = 0; at < tiles; at += step ) {
        PaintTile( view, part->x0 + at % w, part->z0 + at / w, dots );
        for ( i = 0; i < TILE * TILE; i += 5 ) {
            unsigned    dot = dots[i / TILE][i % TILE];
            int         light = ( ( dot >> 16 & 255 ) * 2 + ( dot >> 8 & 255 ) * 5 + ( dot & 255 ) ) >> 3;

            if ( light > DARK_DOT ) {
                sum += light;
                count++;
            }
        }
    }
    at = sum ? LIGHT_WANTED * 256 / ( sum / count ) : 256;
    return at < 256 ? 256 : at > LIGHTER_MOST ? LIGHTER_MOST : at;
}

static unsigned Lighter( unsigned colour, int by )
{
    unsigned    lighter = colour & OPAQUE;
    int         shift;

    for ( shift = 0; shift < 24; shift += 8 ) {
        int c = ( colour >> shift & 255 ) * by >> 8;

        lighter |= (unsigned)( c > 255 ? 255 : c ) << shift;
    }
    return lighter;
}

// Whether there is room to keep them.
static int KeepFor( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    kept = &keeps[to->apart];
    if ( !kept->dots ) {
        kept->dots = malloc( KEPT_DOTS * sizeof( *kept->dots ) );
    }
    if ( !kept->cellsOf ) {
        kept->cellsOf = malloc( KEPT_DOTS * sizeof( *kept->cellsOf ) );
    }
    if ( !kept->usedFor ) {
        kept->usedFor = calloc( KEPT_DOTS, sizeof( *kept->usedFor ) );
    }
    if ( !kept->dots || !kept->cellsOf || !kept->usedFor ) {
        return 0;
    }
    if ( kept->cells == view->layers[0].cells && kept->map == view->map && kept->room == view->room && kept->size == to->size ) {
        return 1;
    }
    kept->cells = view->layers[0].cells;
    kept->map = view->map;
    kept->room = view->room;
    kept->size = to->size;
    kept->light = to->plain ? 256 : FindLight( view, part );
    kept->count = KEPT_DOTS / ( to->size * to->size );
    memset( kept->cellsOf, 0, kept->count * sizeof( *kept->cellsOf ) );
    return 1;
}

void MapDraw_Forget( void )
{
    keeps[0].cells = keeps[1].cells = NULL;
}

static int PlaceOf( unsigned cells )
{
    return ( cells * 2654435761u >> 8 ) % kept->count;
}

// The tile's size x size dots.
static void MakeDots( const mapView_t *view, int x, int z, unsigned *to )
{
    unsigned    dots[TILE][TILE];
    int         size = kept->size, i, j;

    PaintTile( view, x, z, dots );
    for ( j = 0; j < size; j++ ) {
        for ( i = 0; i < size; i++ ) {
            int x0 = i * TILE / size, z0 = j * TILE / size, x1 = ( i + 1 ) * TILE / size, z1 = ( j + 1 ) * TILE / size;

            to[j * size + i] = Lighter( Middle( dots, x0, z0, x1 > x0 ? x1 : x0 + 1, z1 > z0 ? z1 : z0 + 1 ), kept->light );
        }
    }
}

static int FirstTile( int dot, int size )
{
    return ( dot - ( dot < 0 ? size - 1 : 0 ) ) / size;
}

// The tiles go into the picture over several cores (rows.c): first those that are not kept yet are made, then each row of tiles is
// put into the picture. Two kinds may want the same place among those kept. The second one is made when it is put, by itself.
#define NEW_MOST        2048                    // tiles of one picture that are made that way; what is more is made when it is put

typedef struct {
    const mapDrawing_t  *to;
    const mapView_t     *view;
    const viewRoom_t    *part;
} tiles_t;

static struct { short x, z; } newTiles[NEW_MOST];

static void MakeSome( const void *on, int who, int from, int to )
{
    const mapView_t *view = ( (const tiles_t *)on )->view;

    for ( ; from < to; from++ ) {
        MakeDots( view, newTiles[from].x, newTiles[from].z,
                  &kept->dots[PlaceOf( CellsAt( view, newTiles[from].x, newTiles[from].z ) ) * kept->size * kept->size] );
    }
}

static int IsWanted( const tiles_t *tiles, int x, int z )
{
    const viewRoom_t *part = tiles->part;

    return x >= part->x0 && z >= part->z0 && x < part->x1 && z < part->z1 && IsShown( tiles->to, x, z );
}

// Rows of tiles, from the picture's first one on.
static void PutSome( const void *on, int who, int from, int end )
{
    const tiles_t       *tiles = on;
    const mapDrawing_t  *to = tiles->to;
    unsigned            own[MAP_SIZE_MOST * MAP_SIZE_MOST];
    int                 x, z, i, j, size = to->size, first = FirstTile( to->top, size );

    for ( z = first + from; z < first + end; z++ ) {
        for ( x = FirstTile( to->left, size ); x * size < to->left + to->w; x++ ) {
            const unsigned  *dots;
            unsigned        cells;
            int             isSeen, tileX = tiles->part->x0 + x, tileZ = tiles->part->z0 + z;

            if ( !IsWanted( tiles, tileX, tileZ ) ) {
                continue;
            }
            isSeen = IsSeen( to, tileX, tileZ );
            cells = CellsAt( tiles->view, tileX, tileZ );
            dots = &kept->dots[PlaceOf( cells ) * size * size];
            if ( kept->cellsOf[PlaceOf( cells )] != cells ) {
                MakeDots( tiles->view, tileX, tileZ, own );
                dots = own;
            }
            for ( j = 0; j < size; j++ ) {
                for ( i = 0; i < size; i++, dots++ ) {
                    int toX = x * size + i - to->left, toZ = z * size + j - to->top;

                    if ( toX >= 0 && toZ >= 0 && toX < to->w && toZ < to->h ) {
                        to->dots[toZ * to->w + toX] = Covering( *dots, isSeen );
                    }
                }
            }
        }
    }
}

static void DrawTiles( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    static unsigned number;                     // of the picture
    tiles_t         tiles = { to, view, part };
    int             x, z, size = to->size, count = 0, rows, isLarge = to->w * to->h >= WORTH_IT;

    if ( !KeepFor( to, view, part ) ) {
        return;
    }
    number++;
    for ( z = FirstTile( to->top, size ); z * size < to->top + to->h; z++ ) {
        for ( x = FirstTile( to->left, size ); x * size < to->left + to->w; x++ ) {
            unsigned    cells;
            int         place;

            if ( !IsWanted( &tiles, part->x0 + x, part->z0 + z ) ) {
                continue;
            }
            cells = CellsAt( view, part->x0 + x, part->z0 + z );
            place = PlaceOf( cells );
            if ( kept->cellsOf[place] != cells && kept->usedFor[place] != number && count < NEW_MOST ) {
                kept->cellsOf[place] = cells;
                newTiles[count].x = part->x0 + x;
                newTiles[count++].z = part->z0 + z;
            }
            if ( kept->cellsOf[place] == cells ) {
                kept->usedFor[place] = number;
            }
        }
    }
    rows = z - FirstTile( to->top, size );
    if ( isLarge ) {
        Rows_Do( MakeSome, &tiles, count, 4 );
        Rows_Do( PutSome, &tiles, rows, 1 );
    } else {
        MakeSome( &tiles, 0, 0, count );
        PutSome( &tiles, 0, 0, rows );
    }
}

static void Dot( const mapDrawing_t *to, int x, int z, unsigned colour )
{
    if ( x >= 0 && z >= 0 && x < to->w && z < to->h ) {
        to->dots[z * to->w + x] = colour;
    }
}

// Nearly every way out is a strip that one steps over. A square in the middle of a floor is a pit, a switch or a place that sends one
// elsewhere: what the player finds out by stepping on it.
static int IsMarked( const viewDoor_t *door )
{
    int longer = door->w > door->h ? door->w : door->h, shorter = door->w + door->h - longer;

    return longer >= TILE && longer >= 2 * shorter;
}

static int IsDoorShown( const mapDrawing_t *to, const viewRoom_t *part, const viewDoor_t *door )
{
    return IsMarked( door ) && IsInside( part, door->x, door->z ) && IsShown( to, door->x / TILE, door->z / TILE );
}

void MapDraw_Door( const mapDrawing_t *to, int x, int z, int w, int h )
{
    int least = to->mark / 2 > 0 ? to->mark / 2 : 1, i, j;

    w = w < least ? least : w;
    h = h < least ? least : h;
    x -= w / 2;
    z -= h / 2;
    for ( j = -to->line; j < h + to->line; j++ ) {
        for ( i = -to->line; i < w + to->line; i++ ) {
            Dot( to, x + i, z + j, i < 0 || j < 0 || i >= w || j >= h ? DARK : DOOR_COLOUR );
        }
    }
}

static void Mix( const mapDrawing_t *to, int x, int z, unsigned colour, int part )
{
    unsigned    *dot = &to->dots[z * to->w + x], mixed = 0;
    int         shift;

    if ( x < 0 || z < 0 || x >= to->w || z >= to->h ) {
        return;
    }
    for ( shift = 0; shift < 24; shift += 8 ) {
        mixed |= ( ( colour >> shift & 0xFF ) * part + ( *dot >> shift & 0xFF ) * ( 256 - part ) ) >> 8 << shift;
    }
    *dot = OPAQUE | mixed;
}

void MapDraw_Step( const mapDrawing_t *to, int x, int z, int size, int ago )
{
    int strength = 256 - ago * 160 / TRAIL_LONG, reach = size + 2 * to->line, i, j;

    for ( j = -to->line; j < size + to->line; j++ ) {
        for ( i = -to->line; i < size + to->line; i++ ) {
            int fromX = 2 * i + 1 - size, fromZ = 2 * j + 1 - size, far = fromX * fromX + fromZ * fromZ;

            if ( far < reach * reach ) {
                Mix( to, x - size / 2 + i, z - size / 2 + j, far <= size * size ? TRAIL_COLOUR : DARK, strength );
            }
        }
    }
}

static int IsStepShown( const mapDrawing_t *to, const viewRoom_t *part, const trailStep_t *step )
{
    return IsInside( part, step->x, step->z ) && IsSeen( to, step->x / TILE, step->z / TILE );
}

// A dot for each of the party's last steps, the older the fainter.
static void DrawTrail( const mapDrawing_t *to, const viewRoom_t *part )
{
    const trail_t   *trail = to->trail;
    int             isSmall = to->size < to->mark, size = isSmall ? ( to->mark + 1 ) / 2 : to->mark / 3, i;

    for ( i = 0; i < trail->count; i++ ) {
        const trailStep_t   *step = &trail->steps[i];

        if ( ( isSmall && !step->isMain ) || !IsStepShown( to, part, step ) ) {
            continue;
        }
        MapDraw_Step( to, ( step->x - part->x0 * TILE ) * to->size / TILE - to->left, ( step->z - part->z0 * TILE ) * to->size / TILE - to->top,
                      size, trail->last - step->number );
    }
}

// A dot of a mark of size x size dots, x and z from its upper left corner: 0 where the mark has none, DARK for its edge. A closed chest
// is a box with a lid, an open one the same without its upper side and with nothing in it, a hidden item a diamond, a place
// with a Fast Draw two crossed blades of the same colour, somebody a round dot, a town a square. As with the doors, a dark edge keeps them apart from what is behind.
static unsigned MarkDot( markKind_t kind, int x, int z, int size, int line )
{
    int fromX = abs( 2 * x + 1 - size ), fromZ = abs( 2 * z + 1 - size );       // from the middle, in halves
    int far = fromX * fromX + fromZ * fromZ, reach = size + 2 * line, side = size / 3;
    int isInside = x >= 0 && z >= 0 && x < size && z < size;
    int blade = abs( fromX - fromZ ), broad = size / 3;             // from the middle of the nearer of the two

    switch ( kind ) {
    case MARK_CHEST:
        return !isInside || ( size > 4 && z >= side && z < side + line ) ? DARK : CHEST_COLOUR;
    case MARK_OPEN_CHEST:
        return isInside && ( x < side || x >= size - side || z >= size - side ) ? OPEN_COLOUR : DARK;
    case MARK_HIDDEN:
        return fromX + fromZ <= size ? HIDDEN_COLOUR : fromX + fromZ <= size + 2 * line ? DARK : 0;
    case MARK_FASTDRAW:
        return isInside && blade <= broad ? HIDDEN_COLOUR : blade <= broad + 2 * line ? DARK : 0;
    case MARK_PERSON:
        return far < size * size ? PERSON_COLOUR : far < reach * reach ? DARK : 0;
    case MARK_TOWN:
        return isInside ? DOOR_COLOUR : DARK;
    case MARK_UNKNOWN_TOWN:
        return isInside ? UNKNOWN_COLOUR : DARK;
    }
    return 0;
}

void MapDraw_Mark( unsigned *dots, int w, int h, markKind_t kind, int x, int z, int size, int line )
{
    int i, j;

    for ( j = -line; j < size + line; j++ ) {
        for ( i = -line; i < size + line; i++ ) {
            unsigned dot = MarkDot( kind, i, j, size, line );

            if ( dot && x + i >= 0 && z + j >= 0 && x + i < w && z + j < h ) {
                dots[( z + j ) * w + x + i] = dot;
            }
        }
    }
}

int MapDraw_MarkPlace( const mapDrawing_t *to, const viewRoom_t *part, const viewMark_t *mark, int *x, int *z )
{
    int isWanted = mark->kind == MARK_PERSON ? to->people : mark->kind == MARK_HIDDEN || mark->kind == MARK_FASTDRAW ? to->hidden : to->chests;

    *x = ( mark->x - part->x0 * TILE ) * to->size / TILE - to->left;
    *z = ( mark->z - part->z0 * TILE ) * to->size / TILE - to->top;
    return isWanted && IsInside( part, mark->x, mark->z ) && IsShown( to, mark->x / TILE, mark->z / TILE );
}

static void DrawMark( const mapDrawing_t *to, const viewRoom_t *part, const viewMark_t *mark )
{
    int x, z;

    if ( MapDraw_MarkPlace( to, part, mark, &x, &z ) ) {
        MapDraw_Mark( to->dots, to->w, to->h, mark->kind, x - to->mark / 2, z - to->mark / 2, to->mark, to->line );
    }
}

// An arrow head that points where the leader looks.
void MapDraw_Leader( const mapDrawing_t *to, int x, int z, int direction )
{
    static const short  sine[8] = { 0, 181, 256, 181, 0, -181, -256, -181 };
    int                 sin = sine[direction], cos = sine[( direction + 2 ) & 7];
    int                 reach = to->mark * 2, i, j;

    for ( j = -reach; j <= reach; j++ ) {
        for ( i = -reach; i <= reach; i++ ) {
            int ahead = ( i * sin - j * cos ) * 2, side = abs( i * cos + j * sin ) * 2;     // in 512ths
            int tip = to->mark * 512 * 5 / 4, back = -to->mark * 512 * 3 / 4, edge = to->line * 512;
            int inside = ahead > back && side < ( tip - ahead ) / 2;
            int near = ahead > back - edge && side < ( tip - ahead ) / 2 + edge * 5 / 4 && ahead < tip + edge;

            if ( near ) {
                Dot( to, x + i, z + j, inside ? LEADER_COLOUR : EDGE_COLOUR );
            }
        }
    }
}

// The same two for the second screen, where they may stand between two dots: their edges are smooth, so that they glide.

static void Cover( unsigned *dot, unsigned colour, float part )
{
    int covers = part <= 0 ? 0 : part >= 1 ? 256 : (int)( part * 256 ), i;
    unsigned result = 0;

    for ( i = 0; i < 24 && covers; i += 8 ) {
        result |= ( ( colour >> i & 0xFF ) * covers + ( *dot >> i & 0xFF ) * ( 256 - covers ) ) >> 8 << i;
    }
    *dot = covers ? result : *dot;
}

static float Least( float a, float b )
{
    return a < b ? a : b;
}

void MapDraw_LeaderAt( const mapDrawing_t *to, float x, float z, int direction )
{
    static const float  sine[8] = { 0, 0.7071f, 1, 0.7071f, 0, -0.7071f, -1, -0.7071f };
    float               sin = sine[direction & 7], cos = sine[( direction + 2 ) & 7], tip = to->mark * 1.25f, back = to->mark * 0.75f, line = to->line;
    int                 reach = to->mark * 2, i, j;

    for ( j = (int)z - reach; j <= (int)z + reach; j++ ) {
        for ( i = (int)x - reach; i <= (int)x + reach; i++ ) {
            if ( i >= 0 && j >= 0 && i < to->w && j < to->h ) {
                float dx = i + 0.5f - x, dz = j + 0.5f - z, ahead = dx * sin - dz * cos, side = dx * cos + dz * sin;
                float slant = ( ( tip - ahead ) / 2 - ( side < 0 ? -side : side ) ) * 0.8944f;        // how far inside the two long edges
                float inside = Least( ahead + back, slant ), near = Least( Least( ahead + back, tip - ahead ), slant + line * 0.118f ) + line;

                Cover( &to->dots[j * to->w + i], EDGE_COLOUR, near + 0.5f );
                Cover( &to->dots[j * to->w + i], LEADER_COLOUR, inside + 0.5f );
            }
        }
    }
}

void MapDraw_PersonAt( const mapDrawing_t *to, float x, float z )
{
    float   half = to->mark / 2.0f;
    int     reach = to->mark / 2 + to->line + 2, i, j;

    for ( j = (int)z - reach; j <= (int)z + reach; j++ ) {
        for ( i = (int)x - reach; i <= (int)x + reach; i++ ) {
            if ( i >= 0 && j >= 0 && i < to->w && j < to->h ) {
                float dx = i + 0.5f - x, dz = j + 0.5f - z, far = sqrtf( dx * dx + dz * dz );

                Cover( &to->dots[j * to->w + i], DARK, half + to->line - far + 0.5f );
                Cover( &to->dots[j * to->w + i], PERSON_COLOUR, half - far + 0.5f );
            }
        }
    }
}

static int CanDraw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    return part->x0 >= 0 && part->z0 >= 0 && part->x1 > part->x0 && part->z1 > part->z0 && part->x1 - part->x0 <= MOST
           && part->z1 - part->z0 <= MOST && to->size >= 1 && to->size <= MAP_SIZE_MOST && view->layers[0].cells != NULL;
}

void MapDraw_Ground( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    memset( to->dots, 0, to->w * to->h * sizeof( *to->dots ) );
    if ( !CanDraw( to, view, part ) ) {
        return;
    }
    if ( to->look == LOOK_FLAT ) {
        FindGround( view, part, 1, to->starts, to->startCount );
        DrawGround( to, part );
    } else {
        DrawTiles( to, view, part );
    }
}

void MapDraw_Signs( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    int i;

    if ( !to->mark || !CanDraw( to, view, part ) ) {
        return;
    }
    if ( to->trail ) {
        DrawTrail( to, part );
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t *door = &view->doors[i];

        if ( IsDoorShown( to, part, door ) ) {
            MapDraw_Door( to, ( door->x - part->x0 * TILE ) * to->size / TILE - to->left, ( door->z - part->z0 * TILE ) * to->size / TILE - to->top,
                          door->w * to->size / TILE, door->h * to->size / TILE );
        }
    }
    for ( i = 0; i < view->markCount; i++ ) {
        if ( !to->apart || view->marks[i].kind != MARK_PERSON ) {
            DrawMark( to, part, &view->marks[i] );
        }
    }
    if ( to->shops != MAPSHOPS_OFF ) {
        MapShops_Draw( to, view, part );
    }
    if ( !to->apart && IsInside( part, view->leaderX, view->leaderZ ) ) {
        MapDraw_Leader( to, ( view->leaderX - part->x0 * TILE ) * to->size / TILE - to->left,
                        ( view->leaderZ - part->z0 * TILE ) * to->size / TILE - to->top, view->direction );
    }
}

void MapDraw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    MapDraw_Ground( to, view, part );
    MapDraw_Signs( to, view, part );
}

/* ===== What a map has ===== */

int MapDraw_HasDoor( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    int i;

    for ( i = 0; i < view->doorCount && !IsDoorShown( to, part, &view->doors[i] ); i++ ) {
    }
    return i < view->doorCount;
}

int MapDraw_HasStep( const mapDrawing_t *to, const viewRoom_t *part )
{
    int i;

    for ( i = 0; to->trail && i < to->trail->count; i++ ) {
        if ( IsStepShown( to, part, &to->trail->steps[i] ) ) {
            return 1;
        }
    }
    return 0;
}

int MapDraw_HasUnseen( const mapDrawing_t *to, const viewRoom_t *part )
{
    int x, z;

    for ( z = part->z0; to->whole && z < part->z1; z++ ) {
        for ( x = part->x0; x < part->x1; x++ ) {
            if ( !IsSeen( to, x, z ) ) {
                return 1;
            }
        }
    }
    return 0;
}
