// mapshops.c -- the symbols on the maps for an inn, the shops, the Magic Guild, the ARM smith, whoever reloads the ARMs, a healer and a place
// to save
//
// port/game/services.c finds out who has what to offer. A symbol lies on that person, and above each door that one goes through to get there:
// a house with an inn, where somebody at a table reloads, has two of them side by side. All are drawn here, from the letters below, and always
// have the same number of dots on a map of any size, or nobody could tell a hammer from a sword.
//
// They look like nothing else on a map: a coloured square with something white in it. Chests, people, doors and hidden items are plain.
//
// "Visited" shows those that the party has seen, by the same bits as the rest of the map (seen.c): a door gets its symbol once whoever is
// behind it has been in the picture. "All" shows every one, on ground too that nobody has seen yet: that is what one looks for them with.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapshops.h"

#define TILE            16
#define GLYPH           7
#define EDGE            2                       // around it: the dark edge and one dot of the colour
#define ABOVE           1                       // the dots between a door and the symbol above it
#define FARTHEST        24                      // so far one goes aside for others
#define PLACES          64

#define EDGE_COLOUR     0xFF101018
#define WHITE_COLOUR    0xFFF8F8F8

static const struct {
    const char  *name;
    unsigned    colour;
    const char  *glyph[GLYPH];
} kinds[SERVICES] = {
    [SERVICE_INN] = { "Inn", 0xFF2858C8, { "       ", "#      ", "# ##   ", "#######", "#######", "#     #", "#     #" } },
    [SERVICE_ITEMS] = { "Items", 0xFFC82838, { "  ###  ", "   #   ", "  # #  ", " #   # ", "#######", "#######", " ##### " } },
    [SERVICE_GEAR] = { "Weapons", 0xFF485868, { "     ##", "    ###", "#  ### ", " ###   ", "  ##   ", " # ##  ", "#      " } },
    [SERVICE_GUILD] = { "Magic Guild", 0xFF8030B0, { "   #   ", "   #   ", "#######", " ##### ", "  ###  ", " ## ## ", "#     #" } },
    [SERVICE_SMITH] = { "ARM smith", 0xFF885020, { " ##### ", "#######", " ##### ", "   #   ", "   #   ", "   #   ", "   #   " } },
    [SERVICE_RELOAD] = { "Reload", 0xFFD07000, { " #   # ", "### ###", "### ###", "       ", "### ###", "### ###", "### ###" } },
    [SERVICE_HEALER] = { "Healer", 0xFF188848, { "  ###  ", "  ###  ", "#######", "#######", "#######", "  ###  ", "  ###  " } },
    [SERVICE_SAVE] = { "Save", 0xFF107888, { "###### ", "##   ##", "##   ##", "#######", "#     #", "#     #", "#######" } }
};

void MapShops_Symbol( unsigned *dots, int w, int h, service_t service, int x, int z, int by )
{
    int i, j;

    for ( j = z < 0 ? -z : 0; j < SHOP_SYMBOL * by && z + j < h; j++ ) {
        for ( i = x < 0 ? -x : 0; i < SHOP_SYMBOL * by && x + i < w; i++ ) {
            int         col = i / by, row = j / by, across = col - EDGE, down = row - EDGE;
            unsigned    dot = kinds[service].colour;

            if ( col == 0 || row == 0 || col == SHOP_SYMBOL - 1 || row == SHOP_SYMBOL - 1 ) {
                dot = EDGE_COLOUR;
            } else if ( across >= 0 && down >= 0 && across < GLYPH && down < GLYPH && kinds[service].glyph[down][across] == '#' ) {
                dot = WHITE_COLOUR;
            }
            dots[( z + j ) * w + x + i] = dot;
        }
    }
}

/* ===== On the map of a room ===== */

// A person, or a door, with all that is offered there.
typedef struct {
    int         x, z, isDoor;                   // in dots of the game
    unsigned    services;
} place_t;

static int IsSeen( const mapDrawing_t *how, int x, int z )
{
    int tile = z / TILE * how->seenCols + x / TILE;

    return !how->seen || how->seen[tile >> 3] >> ( tile & 7 ) & 1;
}

static int IsInside( const viewRoom_t *part, int x, int z )
{
    return x >= part->x0 * TILE && x < part->x1 * TILE && z >= part->z0 * TILE && z < part->z1 * TILE;
}

static int FindPlaces( const mapDrawing_t *how, const mapView_t *view, const viewRoom_t *part, place_t *places )
{
    int count = 0, i, k;

    for ( i = 0; i < view->serviceCount && how->shops != MAPSHOPS_OFF; i++ ) {
        const viewService_t *service = &view->services[i];
        int                 x = service->isDoor ? service->doorX : service->x, z = service->isDoor ? service->doorZ : service->z;

        if ( !IsInside( part, x, z )
             || ( how->shops == MAPSHOPS_VISITED && !( IsSeen( how, service->x, service->z ) && IsSeen( how, x, z ) ) ) ) {
            continue;
        }
        for ( k = 0; k < count && !( places[k].x == x && places[k].z == z && places[k].isDoor == service->isDoor ); k++ ) {
        }
        if ( k == count ) {
            if ( count == PLACES ) {
                break;
            }
            places[count++] = (place_t){ .x = x, .z = z, .isDoor = service->isDoor };
        }
        places[k].services |= 1u << service->service;
    }
    return count;
}

unsigned MapShops_In( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    place_t     places[PLACES];
    int         count = FindPlaces( to, view, part, places ), i;
    unsigned    services = 0;

    for ( i = 0; i < count; i++ ) {
        services |= places[i].services;
    }
    return services;
}

viewRoom_t MapShops_Widen( const mapDrawing_t *how, const mapView_t *view, const viewRoom_t *room, viewRoom_t part )
{
    place_t places[PLACES];
    int     count = how->shops == MAPSHOPS_ALL && part.x1 > part.x0 ? FindPlaces( how, view, room, places ) : 0, i;

    for ( i = 0; i < count; i++ ) {
        int x = places[i].x / TILE, z = places[i].z / TILE, above = places[i].isDoor ? 3 : 1;

        part.x0 = x - 2 < part.x0 ? x - 2 : part.x0;
        part.x1 = x + 3 > part.x1 ? x + 3 : part.x1;
        part.z0 = z - above < part.z0 ? z - above : part.z0;
        part.z1 = z + 2 > part.z1 ? z + 2 : part.z1;
    }
    part.x0 = part.x0 < room->x0 ? room->x0 : part.x0;
    part.x1 = part.x1 > room->x1 ? room->x1 : part.x1;
    part.z0 = part.z0 < room->z0 ? room->z0 : part.z0;
    part.z1 = part.z1 > room->z1 ? room->z1 : part.z1;
    return part;
}

typedef struct {
    int x, z, w, h;
} box_t;

// How many dots of a box lie on others. Two may share an edge.
static int Covered( const box_t *box, const box_t *others, int count, int edge )
{
    int covered = 0, i;

    for ( i = 0; i < count; i++ ) {
        const box_t *other = &others[i];
        int         right = box->x + box->w < other->x + other->w ? box->x + box->w : other->x + other->w, left = box->x > other->x ? box->x : other->x;
        int         low = box->z + box->h < other->z + other->h ? box->z + box->h : other->z + other->h, high = box->z > other->z ? box->z : other->z;

        if ( right - left > edge && low - high > edge ) {
            covered += ( right - left ) * ( low - high );
        }
    }
    return covered;
}

static int Within( int first, int size, int all )
{
    return size > all ? ( all - size ) / 2 : first + size > all ? all - size : first < 0 ? 0 : first;
}

// Two people behind one counter are nearer to each other than their symbols are wide: the later one goes aside, as little as it can, and in a
// small picture of a small room to where it covers the least.
static box_t FindRoom( const mapDrawing_t *to, box_t box, const box_t *others, int count )
{
    int     by = to->symbol, least, x, z;
    box_t   best;

    box.x = Within( box.x, box.w, to->w );
    box.z = Within( box.z, box.h, to->h );
    best = box;
    least = Covered( &box, others, count, by ) * 2 * FARTHEST;
    for ( z = -FARTHEST; z <= FARTHEST && least; z++ ) {
        for ( x = -FARTHEST; x <= FARTHEST; x++ ) {
            box_t   next = { Within( box.x + x * by, box.w, to->w ), Within( box.z + z * by, box.h, to->h ), box.w, box.h };
            int     far = abs( x ) + abs( z );

            if ( far < least ) {
                far += Covered( &next, others, count, by ) * 2 * FARTHEST;
                if ( far < least ) {
                    least = far;
                    best = next;
                }
            }
        }
    }
    return best;
}

void MapShops_DrawOnto( mapPage_t *page, int left, int top, const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    place_t places[PLACES];
    box_t   boxes[PLACES];
    int     count = FindPlaces( to, view, part, places ), by = to->symbol, drawn = 0, i, k;

    for ( i = 0; i < count; i++ ) {
        int     x = ( places[i].x - part->x0 * TILE ) * to->size / TILE - to->left;
        int     z = ( places[i].z - part->z0 * TILE ) * to->size / TILE - to->top;
        box_t   *box = &boxes[drawn];

        if ( x < 0 || z < 0 || x >= to->w || z >= to->h ) {
            continue;
        }
        box->w = ( __builtin_popcount( places[i].services ) * SYMBOL_STEP + 1 ) * by;
        box->h = SHOP_SYMBOL * by;
        box->x = x - box->w / 2;
        box->z = places[i].isDoor ? z - box->h - ABOVE * by : z - box->h / 2;
        *box = FindRoom( to, *box, boxes, drawn );
        x = box->x;
        for ( k = 0; k < SERVICES; k++ ) {
            if ( places[i].services >> k & 1 ) {
                MapShops_Symbol( page->dots, page->w, page->h, k, left + x, top + box->z, by );
                x += SYMBOL_STEP * by;
            }
        }
        drawn++;
    }
}

void MapShops_Draw( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part )
{
    mapPage_t only = { .dots = to->dots, .w = to->w, .h = to->h };

    MapShops_DrawOnto( &only, 0, 0, to, view, part );
}

/* ===== What they mean ===== */

#define LEGEND_LEFT     8                       // of the console's dots, at both sides
#define LEGEND_GAP      7                       // between two

// Goes through the legend; each entry on the line where it still fits. y: of the first line. Draws when it is told to.
static int GoThrough( mapPage_t *page, unsigned services, int y, int isDrawn )
{
    int by = page->by, x = LEGEND_LEFT * by, lines = 1, k;

    for ( k = 0; k < SERVICES; k++ ) {
        int w = ( SHOP_SYMBOL + 2 + (int)strlen( kinds[k].name ) * MENU_LETTER_STEP ) * by;

        if ( !( services >> k & 1 ) ) {
            continue;
        }
        if ( x + w > page->w - LEGEND_LEFT * by ) {
            x = LEGEND_LEFT * by;
            lines++;
        }
        if ( isDrawn ) {
            int top = y + ( lines - 1 ) * PAGE_LINE * by;

            MapShops_Symbol( page->dots, page->w, page->h, k, x, top + by, by );
            MapPage_Write( page, x + ( SHOP_SYMBOL + 2 ) * by, top + by, kinds[k].name );
        }
        x += w + LEGEND_GAP * by;
    }
    return lines;
}

int MapShops_LegendLines( const mapPage_t *page, unsigned services )
{
    mapPage_t only = *page;

    return services ? GoThrough( &only, services, 0, 0 ) : 0;
}

void MapShops_Legend( mapPage_t *page, unsigned services, int bottom )
{
    int top = bottom - MapShops_LegendLines( page, services ) * PAGE_LINE * page->by, at;

    for ( at = top * page->w; at < bottom * page->w; at++ ) {
        page->dots[at] = page->dots[at] >> 2 & 0x3F3F3F;
    }
    if ( services ) {
        GoThrough( page, services, top, 1 );
    }
}
