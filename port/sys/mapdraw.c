// mapdraw.c -- draws a map of a place of the game into a picture in memory. It knows nothing of a screen or of the time:
// it gets what port/game/mapview.c has read, and says nothing about where the picture is shown (minimap.c does).
//
// Three looks:
//   LOOK_TILES  the game's own tiles, made smaller: what the player sees anyway, so it gives no secret away
//   LOOK_FLAT   only the ground one can walk on, as flat shapes with an edge; it is found by walking from all doors at once
//   LOOK_MIXED  the tiles, and what one cannot walk on darker
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapdraw.h"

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
    return layer->cells[Wrap( z + layer->shiftZ, layer->rows ) * layer->cols + Wrap( x + layer->shiftX, layer->cols )];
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

static void FindGround( const mapView_t *view, const viewRoom_t *part )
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
    if ( IsInside( part, view->leaderX, view->leaderZ ) ) {
        Walk( view, part, view->height & 3, view->leaderX, view->leaderZ );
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
        const viewDoor_t *door = &view->doors[i];

        if ( IsInside( part, door->x, door->z )
             && !( reached[( door->z >> 3 ) - part->z0 * 2][( door->x >> 3 ) - part->x0 * 2] & 1 << ( door->height & 3 ) ) ) {
            Walk( view, part, door->height & 3, door->x, door->z );
        }
    }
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

static unsigned Darker( unsigned colour, int of256 )
{
    unsigned rb = ( colour & 0xFF00FF ) * of256 >> 8 & 0xFF00FF, g = ( colour & 0xFF00 ) * of256 >> 8 & 0xFF00;

    return ( colour & OPAQUE ) | rb | g;
}

static int IsSeen( const mapDrawing_t *to, const viewRoom_t *part, int x, int z )
{
    int at = ( z - part->z0 ) * ( part->x1 - part->x0 ) + x - part->x0;

    return !to->seen || to->seen[at >> 3] >> ( at & 7 ) & 1;
}

#define FLOOR_COLOUR    0xE05070A8u
#define EDGE_COLOUR     0xFFF0F0F8u
#define DOOR_COLOUR     0xFFFFC830u
#define DARK            0xFF101018u
#define LEADER_COLOUR   0xFFF83020u

static void DrawGround( const mapDrawing_t *to, const viewRoom_t *part )
{
    int x, z, i, j, thick = to->size / 8 > 0 ? to->size / 8 : 1;

    for ( z = 0; z < to->h; z++ ) {
        for ( x = 0; x < to->w; x++ ) {
            int mapX = to->left + x, mapZ = to->top + z, edge = 0;

            if ( !IsGround( mapX, mapZ, to->size )
                 || !IsSeen( to, part, part->x0 + mapX / to->size, part->z0 + mapZ / to->size ) ) {
                continue;
            }
            for ( j = -thick; j <= thick && !edge; j++ ) {
                for ( i = -thick; i <= thick && !edge; i++ ) {
                    edge = i * i + j * j <= thick * thick && !IsGround( mapX + i, mapZ + j, to->size );
                }
            }
            to->dots[z * to->w + x] = edge ? EDGE_COLOUR : FLOOR_COLOUR;
        }
    }
}

static void DrawTiles( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    static unsigned dots[TILE][TILE];
    int             x, z, i, j, size = to->size;

    for ( z = to->top / size; z * size < to->top + to->h; z++ ) {
        for ( x = to->left / size; x * size < to->left + to->w; x++ ) {
            if ( x < 0 || z < 0 || x >= part->x1 - part->x0 || z >= part->z1 - part->z0
                 || !IsSeen( to, part, part->x0 + x, part->z0 + z ) ) {
                continue;
            }
            PaintTile( view, part->x0 + x, part->z0 + z, dots );
            for ( j = 0; j < size; j++ ) {
                for ( i = 0; i < size; i++ ) {
                    int         toX = x * size + i - to->left, toZ = z * size + j - to->top;
                    unsigned    colour;

                    if ( toX < 0 || toZ < 0 || toX >= to->w || toZ >= to->h ) {
                        continue;
                    }
                    colour = Middle( dots, i * TILE / size, j * TILE / size, ( i + 1 ) * TILE / size, ( j + 1 ) * TILE / size );
                    if ( to->look == LOOK_MIXED && !IsGround( x * size + i, z * size + j, size ) ) {
                        colour = Darker( colour, 96 );
                    }
                    to->dots[toZ * to->w + toX] = colour;
                }
            }
        }
    }
}

static void Dot( const mapDrawing_t *to, int x, int z, unsigned colour )
{
    if ( x >= 0 && z >= 0 && x < to->w && z < to->h ) {
        to->dots[z * to->w + x] = colour;
    }
}

static void DrawDoor( const mapDrawing_t *to, const viewRoom_t *part, const viewDoor_t *door )
{
    int least = to->mark, w = door->w * to->size / TILE, h = door->h * to->size / TILE, x, z, i, j;

    w = w < least ? least : w;
    h = h < least ? least : h;
    x = ( door->x - part->x0 * TILE ) * to->size / TILE - to->left - w / 2;
    z = ( door->z - part->z0 * TILE ) * to->size / TILE - to->top - h / 2;
    for ( j = -to->line; j < h + to->line; j++ ) {
        for ( i = -to->line; i < w + to->line; i++ ) {
            Dot( to, x + i, z + j, i < 0 || j < 0 || i >= w || j >= h ? DARK : DOOR_COLOUR );
        }
    }
}

// An arrow head that points where the leader looks.
static void DrawLeader( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    static const short  sine[8] = { 0, 181, 256, 181, 0, -181, -256, -181 };
    int                 sin = sine[view->direction], cos = sine[( view->direction + 2 ) & 7];
    int                 x = ( view->leaderX - part->x0 * TILE ) * to->size / TILE - to->left;
    int                 z = ( view->leaderZ - part->z0 * TILE ) * to->size / TILE - to->top;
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

void MapDraw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    int i;

    memset( to->dots, 0, to->w * to->h * sizeof( *to->dots ) );
    if ( part->x0 < 0 || part->z0 < 0 || part->x1 <= part->x0 || part->z1 <= part->z0 || part->x1 - part->x0 > MOST
         || part->z1 - part->z0 > MOST || to->size < 1 || to->size > TILE ) {
        return;
    }
    if ( to->look != LOOK_TILES ) {
        FindGround( view, part );
    }
    if ( to->look == LOOK_FLAT ) {
        DrawGround( to, part );
    } else {
        DrawTiles( to, view, part );
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t *door = &view->doors[i];

        if ( IsInside( part, door->x, door->z ) && IsSeen( to, part, door->x / TILE, door->z / TILE ) ) {
            DrawDoor( to, part, door );
        }
    }
    if ( IsInside( part, view->leaderX, view->leaderZ ) ) {
        DrawLeader( to, view, part );
    }
}
