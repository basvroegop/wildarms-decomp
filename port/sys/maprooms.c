// maprooms.c -- all rooms of the place beside each other, over the whole picture (from the large map of a room, largemap.c)
//
// roomplan.c says where each goes, this draws them and lets the player go from one to the next. Lines lead from door to door. The room
// that is chosen has a white frame and bright ways, the one the party is in a red one. Of what is shown the same holds as for the
// room itself: only what has been seen, or whole rooms, see-through where nobody has been yet; then also those of which there is
// nothing seen, as far as a door leads to them.
//
// A room drawn once is kept as long as the size stays. Thirty rooms are too much for one frame, though: each frame draws for a few
// milliseconds, and what is not ready yet is an empty frame. The sound needs its turn sixty times a second.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplegend.h"
#include "roomplan.h"

#define TILE            16
#define MARGIN          16                      // of the console's dots, at the sides and above
#define POOL_DOTS       ( 6 << 20 )             // for all rooms at one size
#define SIZES           4
#define TILE_MOST       8                       // of the console's dots
#define DRAW_FOR        5000                    // microseconds in a frame
#define REPEAT_AFTER    18                      // frames that the direction is held, then every
#define REPEAT_EVERY    6
#define CONTENTS_MOST   160

#define EMPTY           0x101018
#define FRAME           0x686878

typedef struct {
    int         room;
    viewRoom_t  part;                           // that is shown, in tiles of the map
    int         x, z;                           // where that goes, in tiles from the upper left corner of all of them
    unsigned    *dots;
    int         isDrawn;
} shown_t;

static roomPlan_t       plan;
static shown_t          rooms[VIEW_ROOMS];
static int              roomCount, wide, high;  // all of them, in tiles
static int              chosen;                 // of rooms[]
static unsigned         *pool;
static int              sizes[SIZES], sizeCount, at;    // dots of the screen for a tile
static int              left, top;              // the picture's first dot in the plan
static const mapView_t  *view;
static const mapDrawing_t *how;
static unsigned         signs;                  // for the legend

/* ===== Which rooms ===== */

static int IsSeen( int x, int z )
{
    int tile = z / TILE * how->seenCols + x / TILE;

    return !how->seen || how->whole || how->seen[tile >> 3] >> ( tile & 7 ) & 1;
}

static int HasBeenIn( int room )
{
    mapDrawing_t    seen = *how;
    viewRoom_t      part;

    if ( room == view->room ) {
        return 1;
    }
    seen.whole = 0;
    part = LargeMap_PartOf( &view->rooms[room], &seen );
    return seen.seen && part.x1 > part.x0;
}

int MapRooms_HasMore( const mapView_t *of, const mapDrawing_t *as )
{
    int i;

    view = of;
    how = as;
    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        if ( i != view->room && view->rooms[i].x1 > view->rooms[i].x0
             && ( HasBeenIn( i ) || ( ( how->whole || !how->seen ) && RoomPlan_HasDoor( view, i ) ) ) ) {
            return 1;
        }
    }
    return 0;
}

// The page shows what it showed before for as long as it takes.
static pageEnd_t MakePlan( mapPage_t *page )
{
    int         isKnown[VIEW_ROOMS], i;
    unsigned    began = Clock_Microseconds();

    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        isKnown[i] = view->rooms[i].x1 > view->rooms[i].x0 && HasBeenIn( i );
    }
    RoomPlan_Begin( &plan, view, isKnown );
    while ( RoomPlan_Step() ) {
        if ( Clock_Microseconds() - began > DRAW_FOR ) {
            pageEnd_t end = MapPage_Show( page );

            if ( end != PAGE_STAYS ) {
                return end;
            }
            began = Clock_Microseconds();
        }
    }
    return PAGE_STAYS;
}

static void FindRooms( void )
{
    int x0 = 1 << 20, z0 = 1 << 20, i;

    roomCount = wide = high = chosen = 0;
    for ( i = 0; i < plan.count; i++ ) {
        int         room = plan.rooms[i];
        shown_t     *to = &rooms[roomCount];

        *to = (shown_t){ .room = room, .part = MapShops_Widen( how, view, &view->rooms[room], LargeMap_PartOf( &view->rooms[room], how ) ) };
        if ( to->part.x1 <= to->part.x0 ) {
            continue;
        }
        to->x = plan.x[room] + to->part.x0 - view->rooms[room].x0;
        to->z = plan.z[room] + to->part.z0 - view->rooms[room].z0;
        x0 = to->x < x0 ? to->x : x0;
        z0 = to->z < z0 ? to->z : z0;
        chosen = room == view->room ? roomCount : chosen;
        roomCount++;
    }
    for ( i = 0; i < roomCount; i++ ) {
        rooms[i].x -= x0;
        rooms[i].z -= z0;
        wide = rooms[i].x + rooms[i].part.x1 - rooms[i].part.x0 > wide ? rooms[i].x + rooms[i].part.x1 - rooms[i].part.x0 : wide;
        high = rooms[i].z + rooms[i].part.z1 - rooms[i].part.z0 > high ? rooms[i].z + rooms[i].part.z1 - rooms[i].part.z0 : high;
    }
}

static const shown_t *Shown( int room )
{
    int i;

    for ( i = 0; i < roomCount; i++ ) {
        if ( rooms[i].room == room ) {
            return &rooms[i];
        }
    }
    return NULL;
}

// A door that has not been in the picture yet is not told.
static int IsWayShown( const roomLink_t *link )
{
    return Shown( link->from ) && Shown( link->to ) && IsSeen( link->fromX, link->fromZ ) && IsSeen( link->toX, link->toZ );
}

/* ===== The size, and the rooms drawn at it ===== */

static int DotsAt( int size )
{
    int count = 0, i;

    for ( i = 0; i < roomCount; i++ ) {
        count += ( rooms[i].part.x1 - rooms[i].part.x0 ) * ( rooms[i].part.z1 - rooms[i].part.z0 ) * size * size;
    }
    return count;
}

// The height that is left for the plan: the counters are above it, the lines and the legend below.
static int Top( const mapPage_t *page )
{
    return ( MARGIN + 2 ) * page->by;
}

static int Bottom( const mapPage_t *page )
{
    return page->h - ( mapContents ? 2 : 1 ) * PAGE_LINE * page->by - page->below - 4 * page->by;
}

// The smallest shows all of them, then follow one of the console's dots for a tile, two, four, .. It begins with all of them, unless
// they are so small that one does not know a room by its picture: then with those around the party, and L1 shows the rest.
static void FindSizes( const mapPage_t *page )
{
    int across = ( page->w - 2 * MARGIN * page->by ) / wide, down = ( Bottom( page ) - Top( page ) ) / high;
    int size = across < down ? across : down, most = TILE_MOST * page->by;

    size = size < 1 ? 1 : size > most ? most : size;
    sizes[0] = size;
    sizeCount = 1;
    for ( size = page->by; sizeCount < SIZES && size <= most && DotsAt( size ) <= POOL_DOTS; size *= 2 ) {
        if ( size > sizes[0] ) {
            sizes[sizeCount++] = size;
        }
    }
    at = sizeCount > 1 && sizes[0] * 3 < page->by * 2;
}

// What the legend has to say about all of the rooms. And with the sizes, which depend on the room it takes, whether the plan has to move.
static void ReadSigns( void )
{
    int i;

    signs = 1u << SIGN_CHOSEN | MapLegend_OfCounters();
    for ( i = 0; i < roomCount; i++ ) {
        signs |= MapLegend_Of( how, view, &rooms[i].part ) | (unsigned)MapDraw_HasUnseen( how, &rooms[i].part ) << SIGN_BLUISH;
    }
    if ( roomCount > 1 ) {
        signs |= 1u << SIGN_PARTYS_ROOM;
    }
    for ( i = 0; i < plan.linkCount; i++ ) {
        if ( IsWayShown( &plan.links[i] ) ) {
            signs |= 1u << SIGN_WAYS;
        }
    }
}

static int Moves( const mapPage_t *page, int size )
{
    return wide * size > page->w - 2 * MARGIN * page->by || high * size > Bottom( page ) - Top( page );
}

static void Fit( mapPage_t *page )
{
    signs |= 1u << SIGN_MORE;
    page->below = MapLegend_Height( page, signs );
    FindSizes( page );
    if ( !Moves( page, sizes[sizeCount - 1] ) ) {
        signs &= ~( 1u << SIGN_MORE );
        page->below = MapLegend_Height( page, signs );
        FindSizes( page );
    }
}

static void SetSize( void )
{
    unsigned    *next = pool;
    int         i;

    for ( i = 0; i < roomCount; i++ ) {
        const viewRoom_t *part = &rooms[i].part;

        rooms[i].dots = next;
        rooms[i].isDrawn = 0;
        next += ( part->x1 - part->x0 ) * ( part->z1 - part->z0 ) * sizes[at] * sizes[at];
    }
}

static const mapView_t *ViewOf( int room )
{
    static mapView_t other;

    other = *view;
    if ( room != view->room ) {
        other.room = room;
        other.bounds = view->rooms[room];
        MapView_ReadLayers( &other, room );
    }
    return &other;
}

static int MarkSize( int by )
{
    return ( sizes[at] > 5 * by ? 6 : sizes[at] > 2 * by ? 4 : 3 ) * by;
}

static void DrawRoom( shown_t *room, int by )
{
    mapDrawing_t    to = *how;
    int             size = sizes[at];

    to.dots = room->dots;
    to.size = size;
    to.w = ( room->part.x1 - room->part.x0 ) * size;
    to.h = ( room->part.z1 - room->part.z0 ) * size;
    to.mark = MarkSize( by );
    to.line = by > 1 ? by / 2 : 1;
    to.shops = MAPSHOPS_OFF;                        // later, over the ways
    MapDraw( &to, ViewOf( room->room ), &room->part );
    room->isDrawn = 1;
}

// Some of those that are still to be drawn, the chosen one first; how many.
static int DrawSome( int by )
{
    unsigned    began = Clock_Microseconds();
    int         count = 0, i;

    if ( !rooms[chosen].isDrawn ) {
        DrawRoom( &rooms[chosen], by );
        count++;
    }
    for ( i = 0; i < roomCount && Clock_Microseconds() - began < DRAW_FOR; i++ ) {
        if ( !rooms[i].isDrawn ) {
            DrawRoom( &rooms[i], by );
            count++;
        }
    }
    return count;
}

/* ===== The picture ===== */

static void Aim( const mapPage_t *page )
{
    const shown_t   *to = &rooms[chosen];
    int             size = sizes[at], w = page->w - 2 * MARGIN * page->by, h = Bottom( page ) - Top( page );
    int             x = ( 2 * to->x + to->part.x1 - to->part.x0 ) * size / 2, z = ( 2 * to->z + to->part.z1 - to->part.z0 ) * size / 2;

    left = ( wide * size <= w ? ( wide * size - w ) / 2 : LargeMap_First( x, w, wide * size ) ) - MARGIN * page->by;
    top = ( high * size <= h ? ( high * size - h ) / 2 : LargeMap_First( z, h, high * size ) ) - Top( page );
}

static void PutRoom( mapPage_t *page, const shown_t *room, int isChosen )
{
    int size = sizes[at], w = ( room->part.x1 - room->part.x0 ) * size, h = ( room->part.z1 - room->part.z0 ) * size, by = page->by;
    int x0 = room->x * size - left, y0 = room->z * size - top, thick = isChosen ? 2 * by : by, x, y;
    unsigned frame = isChosen ? FRAME_CHOSEN : room->room == view->room ? FRAME_PARTY : FRAME;

    for ( y = -thick; y < h + thick; y++ ) {
        if ( y0 + y < 0 || y0 + y >= page->h ) {
            continue;
        }
        for ( x = x0 < 0 && y >= 0 && y < h ? -x0 : -thick; x < w + thick && x0 + x < page->w; x++ ) {
            unsigned *to, dot;

            if ( x0 + x < 0 ) {
                continue;
            }
            to = &page->dots[( y0 + y ) * page->w + x0 + x];
            if ( x < 0 || y < 0 || x >= w || y >= h ) {
                *to = frame;
                continue;
            }
            dot = room->isDrawn ? room->dots[y * w + x] : 0;
            *to = dot >> 24 >= MAP_COVERS ? dot & 0xFFFFFF : dot >> 24 ? MapPage_Unseen( dot ) : EMPTY;
        }
    }
}

static void DrawWay( mapPage_t *page, int x0, int y0, int x1, int y1, unsigned colour )
{
    int by = page->by, most = abs( x1 - x0 ) > abs( y1 - y0 ) ? abs( x1 - x0 ) : abs( y1 - y0 ), dark, i, x, y;

    for ( dark = 1; dark >= 0; dark-- ) {
        int half = dark ? by : by / 2, width = dark ? 2 * by + by % 2 : by;

        for ( i = 0; i <= most; i++ ) {
            int atX = x0 + ( x1 - x0 ) * i / ( most ? most : 1 ) - half, atY = y0 + ( y1 - y0 ) * i / ( most ? most : 1 ) - half;

            for ( y = 0; y < width; y++ ) {
                for ( x = 0; x < width; x++ ) {
                    MapPage_PutDot( page, atX + x, atY + y, dark ? EMPTY : colour );
                }
            }
        }
    }
}

static int DotX( const shown_t *room, int x )
{
    return ( x - room->part.x0 * TILE + room->x * TILE ) * sizes[at] / TILE - left;
}

static int DotZ( const shown_t *room, int z )
{
    return ( z - room->part.z0 * TILE + room->z * TILE ) * sizes[at] / TILE - top;
}

// The ways, those of the chosen room last.
static void DrawWays( mapPage_t *page )
{
    int round, i;

    for ( round = 0; round < 2; round++ ) {
        for ( i = 0; i < plan.linkCount; i++ ) {
            const roomLink_t    *link = &plan.links[i];
            const shown_t       *from = Shown( link->from ), *to = Shown( link->to );
            int                 isOwn = link->from == rooms[chosen].room || link->to == rooms[chosen].room;

            if ( isOwn == round && IsWayShown( link ) ) {
                DrawWay( page, DotX( from, link->fromX ), DotZ( from, link->fromZ ), DotX( to, link->toX ), DotZ( to, link->toZ ),
                         isOwn ? WAY_CHOSEN : WAY );
            }
        }
    }
}

// What the houses offer, which a way would cross.
static void DrawSymbols( mapPage_t *page )
{
    mapDrawing_t    to = *how;
    int             i;

    to.size = sizes[at];
    to.symbol = page->by;
    MapShops_Forget();
    for ( i = 0; i < roomCount && how->shops != MAPSHOPS_OFF; i++ ) {
        const viewRoom_t *part = &rooms[i].part;

        if ( rooms[i].isDrawn ) {
            to.w = ( part->x1 - part->x0 ) * to.size;
            to.h = ( part->z1 - part->z0 ) * to.size;
            MapShops_DrawOnto( page, rooms[i].x * to.size - left, rooms[i].z * to.size - top, &to, view, part );
        }
    }
}

// On top of all: a way can lead over the place.
static void DrawLeader( mapPage_t *page )
{
    const shown_t   *room = Shown( view->room );
    mapDrawing_t    to = *how;

    if ( room && room->isDrawn ) {
        to.dots = page->dots;
        to.w = page->w;
        to.h = page->h;
        to.mark = MarkSize( page->by );
        to.line = page->by > 1 ? page->by / 2 : 1;
        MapDraw_Leader( &to, DotX( room, view->leaderX ), DotZ( room, view->leaderZ ), view->direction );
    }
}

// What is still in the chosen room, as far as it goes into the line.
static void ListContents( char *text, int most )
{
    const viewRoom_t    *part = &rooms[chosen].part;
    char                name[40];
    int                 length = 0, i;

    text[0] = 0;
    for ( i = 0; i < view->markCount; i++ ) {
        const viewMark_t *mark = &view->marks[i];

        if ( mark->x < part->x0 * TILE || mark->z < part->z0 * TILE || mark->x >= part->x1 * TILE || mark->z >= part->z1 * TILE
             || !( mark->kind == MARK_CHEST ? how->chests : ( mark->kind == MARK_HIDDEN || mark->kind == MARK_FASTDRAW ) && how->hidden ) || !IsSeen( mark->x, mark->z ) ) {
            continue;
        }
        MapView_ReadContents( mark, name, sizeof( name ) );
        if ( !name[0] ) {
            continue;
        }
        if ( length + 2 + (int)strlen( name ) + 4 > most ) {
            strcpy( &text[length], " ..." );
            return;
        }
        strcpy( &text[length], length ? ", " : "" );
        strcat( &text[length], name );
        length += strlen( &text[length] );
    }
}

static void WriteLines( mapPage_t *page )
{
    char    text[CONTENTS_MOST];
    int     by = page->by, y = MapPage_LineTop( page ), x = 8 * by, letters = ( page->w / by - 16 ) / MENU_LETTER_STEP;

    MapPage_Line( page );
    x = MapPage_Button( page, x, y, SYMBOL_TRIANGLE );
    x = MapPage_Write( page, x, y, "Room" ) + 6 * by;                       // the chosen one
    if ( sizeCount > 1 ) {
        x = MapPage_Button( page, x, y, SYMBOL_L1 );
        x = MapPage_Button( page, x, y, SYMBOL_R1 );
        x = MapPage_Write( page, x, y, "Zoom" ) + 6 * by;
    }
    x = MapLegend_Button( page, x, y ) + 6 * by;
    MapPage_CloseButton( page, x, y );
    if ( mapContents ) {
        ListContents( text, letters < CONTENTS_MOST ? letters : CONTENTS_MOST - 1 );
        MapPage_Write( page, 8 * by, y - PAGE_LINE * by, text );
    }
}

static void Draw( mapPage_t *page )
{
    int i;

    MapPage_Clear( page );
    for ( i = 0; i < page->w * page->h; i++ ) {
        page->dots[i] = page->dots[i] >> 2 & 0x3F3F3F;          // darker still: lines are hard to follow over a picture
    }
    for ( i = 0; i < roomCount; i++ ) {
        if ( i != chosen ) {
            PutRoom( page, &rooms[i], 0 );
        }
    }
    PutRoom( page, &rooms[chosen], 1 );
    DrawWays( page );
    DrawSymbols( page );
    DrawLeader( page );
    if ( mapCount ) {
        for ( i = 0; i < ( Top( page ) - 2 * page->by ) * page->w; i++ ) {
            page->dots[i] = page->dots[i] >> 2 & 0x3F3F3F;      // behind the counters
        }
    }
    MapLegend_Draw( page, signs, Bottom( page ) + 4 * page->by + page->below );
    WriteLines( page );
    MapPage_Counters( page, MARGIN * page->by );
    MapPage_Arrows( page, Bottom( page ), left > 0, left + page->w < wide * sizes[at],
                    top > 0, top + Bottom( page ) < high * sizes[at], MapShops_Covers );
}

/* ===== The player ===== */

// The room that lies in a direction from the chosen one: near, and rather straight ahead than far to the side.
static int RoomTowards( int dx, int dz )
{
    const shown_t   *from = &rooms[chosen];
    int             fromX = 2 * from->x + from->part.x1 - from->part.x0, fromZ = 2 * from->z + from->part.z1 - from->part.z0;
    int             best = chosen, least = 1 << 30, i;

    for ( i = 0; i < roomCount; i++ ) {
        const shown_t   *to = &rooms[i];
        int             w = to->part.x1 - to->part.x0, h = to->part.z1 - to->part.z0;
        int             x = 2 * to->x + w - fromX, z = 2 * to->z + h - fromZ, ahead = x * dx + z * dz, aside = abs( dx ? z : x );
        int             beside = aside - ( dx ? h + from->part.z1 - from->part.z0 : w + from->part.x1 - from->part.x0 );      // 0: they overlap

        if ( i != chosen && ahead > 0 && ( beside < 0 || ahead * 2 > aside ) && ahead + aside + ( beside > 0 ? 3 * beside : 0 ) < least ) {
            least = ahead + aside + ( beside > 0 ? 3 * beside : 0 );
            best = i;
        }
    }
    return best;
}

static void Choose( const mapPage_t *page )
{
    static int  heldFor;
    int         dx = !!( page->held & BUTTON_RIGHT ) - !!( page->held & BUTTON_LEFT );
    int         dz = !!( page->held & BUTTON_DOWN ) - !!( page->held & BUTTON_UP );

    heldFor = dx || dz ? heldFor + 1 : 0;
    if ( heldFor != 1 && ( heldFor < REPEAT_AFTER || heldFor % REPEAT_EVERY ) ) {
        return;
    }
    chosen = RoomTowards( dz ? 0 : dx, dz );
}

static void LogRooms( void )
{
    int i;

    for ( i = 0; i < roomCount; i++ ) {
        Log_Print( LOG_SYS, "rooms: %d at %d %d, %d x %d tiles", rooms[i].room, rooms[i].x, rooms[i].z,
                   rooms[i].part.x1 - rooms[i].part.x0, rooms[i].part.z1 - rooms[i].part.z0 );
    }
}

pageEnd_t MapRooms_Show( mapPage_t *page, const mapView_t *of, const mapDrawing_t *as )
{
    unsigned    began = Clock_Microseconds();
    int         isNew = 1, isLegendNew = 0, oldAt, oldChosen, oldSize, count;
    pageEnd_t   end;

    view = of;
    how = as;
    pool = pool ? pool : malloc( POOL_DOTS * sizeof( *pool ) );
    if ( !pool ) {
        return PAGE_BACK;
    }
    end = MakePlan( page );
    if ( end != PAGE_STAYS ) {
        return end;
    }
    FindRooms();
    ReadSigns();
    Fit( page );
    if ( !roomCount || DotsAt( sizes[0] ) > POOL_DOTS ) {
        return PAGE_BACK;
    }
    SetSize();
    Log_Print( LOG_SYS, "rooms: %d of %d, %d ways, %d x %d tiles, at %d dots, in %d us", roomCount, plan.count, plan.linkCount, wide,
               high, sizes[at], (int)( Clock_Microseconds() - began ) );
    LogRooms();
    for ( ;; ) {
        if ( isLegendNew ) {
            oldSize = sizes[at];
            oldAt = at;
            Fit( page );
            for ( at = 0; oldAt && at < sizeCount - 1 && sizes[at] < oldSize; at++ ) {       // all of them stay all of them, a larger size stays that
            }
            if ( sizes[at] != oldSize ) {
                SetSize();
            }
        }
        page->uses = BUTTON_CIRCLE | BUTTON_TRIANGLE | BUTTON_CROSS | ( sizeCount > 1 ? BUTTON_L1 | BUTTON_R1 : 0 );
        began = Clock_Microseconds();
        count = DrawSome( page->by );
        if ( count || isNew ) {
            Aim( page );
            Draw( page );
            Log_Print( LOG_SYS, "rooms: %d chosen, at %d dots, from %d %d, %d drawn, in %d us", rooms[chosen].room, sizes[at], left, top, count,
                       (int)( Clock_Microseconds() - began ) );
        }
        end = MapPage_Show( page );
        if ( end != PAGE_STAYS ) {
            return end;
        }
        if ( page->pressed & BUTTON_CIRCLE ) {
            return PAGE_BACK;
        }
        oldAt = at;
        oldChosen = chosen;
        isLegendNew = MapLegend_Look( page );
        if ( page->pressed & BUTTON_TRIANGLE ) {
            MapDraw_Forget();
            end = LargeMap_ShowRoom( page, ViewOf( rooms[chosen].room ), how, rooms[chosen].room == view->room );
            MapDraw_Forget();
            if ( end != PAGE_BACK && end != PAGE_ON ) {
                return end;
            }
            isLegendNew = 1;                    // the room's page had a legend of another height
            isNew = 1;
            continue;
        }
        at += ( page->pressed & BUTTON_R1 && at < sizeCount - 1 ) - ( page->pressed & BUTTON_L1 && at > 0 );
        if ( at != oldAt ) {
            SetSize();
        }
        Choose( page );
        isNew = at != oldAt || chosen != oldChosen || isLegendNew;
    }
}
