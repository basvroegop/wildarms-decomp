// maplegend.c -- the legend of the large maps: what each sign on them means (largemap.c, maprooms.c, mapworld.c)
//
// Cross opens and closes it. It is closed at first, for it takes room from the map; as it was left it stays, on all three maps, until the
// program ends. It lies below the map and never over it: each map makes itself smaller, or moves, for as long as it is open.
//
// It names the signs that the page has now and no others: a map without chests says nothing about chests, nor does one on which they are not
// marked. The counters at the top are part of the page, and they may count a chest that lies in another room. Each sign is drawn by what
// draws it on the map. One after the other, on as many lines as it takes: columns would take more.
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplegend.h"
#include "../include/state.h"

#define SIDE            8                       // of the console's dots, at both sides
#define GAP             7                       // between two
#define SIGN_WIDE       11                      // as wide as the symbols of the shops; and as high
#define TEXT_GAP        2
#define MARK            7
#define BESIDE          0x101018                // around the signs, as around the marks

static int isOpen;
STATE_OUT( "as the player left it", isOpen );

static const char *const names[SIGN_SHOPS] = {
    [SIGN_PARTY] = "Party", [SIGN_CHOSEN] = "Chosen", [SIGN_PARTYS_ROOM] = "Party's room", [SIGN_WAYS] = "Ways", [SIGN_DOOR] = "Door",
    [SIGN_KNOWN] = "Known", [SIGN_UNKNOWN] = "Unknown", [SIGN_CHEST] = "Chest", [SIGN_OPEN_CHEST] = "Opened",
    [SIGN_HIDDEN] = "Hidden item", [SIGN_FASTDRAW] = "Fast Draw", [SIGN_LOOSE] = "In the open", [SIGN_DONE] = "All found", [SIGN_PERSON] = "Person",
    [SIGN_TRAIL] = "Trail", [SIGN_FAINT] = "Not seen yet", [SIGN_BLUISH] = "Not seen yet", [SIGN_MORE] = "More map"
};

static const char doneText[] = "7/7";           // any place's: only its colour counts

int MapLegend_IsOpen( void )
{
    return isOpen;
}

int MapLegend_Look( const mapPage_t *page )
{
    if ( !( page->pressed & BUTTON_CROSS ) ) {
        return 0;
    }
    isOpen = !isOpen;
    return 1;
}

int MapLegend_Button( mapPage_t *page, int x, int y )
{
    x = MapPage_Button( page, x, y, SYMBOL_CROSS );
    return MapPage_Write( page, x, y, "Legend" );
}

unsigned MapLegend_Of( const mapDrawing_t *how, const mapView_t *view, const viewRoom_t *part )
{
    static const sign_t ofMark[] = { [MARK_CHEST] = SIGN_CHEST, [MARK_OPEN_CHEST] = SIGN_OPEN_CHEST, [MARK_HIDDEN] = SIGN_HIDDEN,
                                     [MARK_FASTDRAW] = SIGN_FASTDRAW, [MARK_PERSON] = SIGN_PERSON, [MARK_TOWN] = SIGN_KNOWN, [MARK_UNKNOWN_TOWN] = SIGN_UNKNOWN };
    int                 x = view->leaderX / 16, z = view->leaderZ / 16, i, unused;
    unsigned            signs = MapShops_In( how, view, part ) << SIGN_SHOPS;

    if ( x >= part->x0 && x < part->x1 && z >= part->z0 && z < part->z1 ) {
        signs |= 1u << SIGN_PARTY;
    }
    if ( MapDraw_HasDoor( how, view, part ) ) {
        signs |= 1u << SIGN_DOOR;
    }
    if ( MapDraw_HasStep( how, part ) ) {
        signs |= 1u << SIGN_TRAIL;
    }
    for ( i = 0; i < view->markCount; i++ ) {
        if ( MapDraw_MarkPlace( how, part, &view->marks[i], &unused, &unused ) ) {
            signs |= 1u << ofMark[view->marks[i].kind];
        }
    }
    return signs;
}

unsigned MapLegend_OfCounters( void )
{
    counter_t   counters[2];
    int         count = MapPage_ReadCounters( counters ), i;
    unsigned    signs = 0;

    for ( i = 0; i < count; i++ ) {
        signs |= 1u << ( counters[i].kind == MARK_CHEST ? SIGN_CHEST : SIGN_HIDDEN );
    }
    return signs;
}

static const char *NameOf( sign_t sign )
{
    return sign < SIGN_SHOPS ? names[sign] : MapShops_Name( sign - SIGN_SHOPS );
}

static int WidthOf( sign_t sign )
{
    return sign == SIGN_DONE ? (int)strlen( doneText ) * MENU_LETTER_STEP + TEXT_GAP : SIGN_WIDE;
}

/* ===== The signs ===== */

static void Fill( mapPage_t *page, int x, int y, int w, int h, unsigned colour )
{
    int i, j;

    for ( j = 0; j < h; j++ ) {
        for ( i = 0; i < w; i++ ) {
            MapPage_PutDot( page, x + i, y + j, colour );
        }
    }
}

static void DrawFrame( mapPage_t *page, int x, int y, int thick, unsigned colour )
{
    int by = page->by, size = SIGN_WIDE * by;

    Fill( page, x, y, size, size, colour );
    Fill( page, x + thick * by, y + thick * by, size - 2 * thick * by, size - 2 * thick * by, BESIDE );
}

// Ground: the upper left half as it is, the other half as it is until somebody has seen it.
static void DrawGround( mapPage_t *page, int x, int y, sign_t sign )
{
    int by = page->by, size = ( SIGN_WIDE - 2 ) * by, i, j;

    for ( j = 0; j < size; j++ ) {
        for ( i = 0; i < size; i++ ) {
            unsigned *dot = &page->dots[( y + by + j ) * page->w + x + by + i];

            *dot = i + j < size ? MAP_FLOOR : sign == SIGN_BLUISH ? MapPage_Unseen( MAP_FLOOR ) : MapPage_Over( (unsigned)MAP_UNSEEN << 24 | MAP_FLOOR, *dot );
        }
    }
}

// x, y: the upper left corner of SIGN_WIDE x SIGN_WIDE of the console's dots.
static void DrawSign( mapPage_t *page, sign_t sign, int x, int y )
{
    static const markKind_t marks[] = { [SIGN_KNOWN] = MARK_TOWN, [SIGN_UNKNOWN] = MARK_UNKNOWN_TOWN, [SIGN_CHEST] = MARK_CHEST,
                                        [SIGN_OPEN_CHEST] = MARK_OPEN_CHEST, [SIGN_HIDDEN] = MARK_HIDDEN, [SIGN_FASTDRAW] = MARK_FASTDRAW,
                                        [SIGN_LOOSE] = MARK_HIDDEN, [SIGN_PERSON] = MARK_PERSON };
    int                     by = page->by, half = SIGN_WIDE * by / 2, i;
    mapDrawing_t            to = { .dots = page->dots, .w = page->w, .h = page->h, .line = by };

    switch ( sign ) {
    case SIGN_PARTY:
        to.mark = 4 * by;
        MapDraw_Leader( &to, x + half, y + half, 0 );
        break;
    case SIGN_CHOSEN:
        DrawFrame( page, x, y, 2, FRAME_CHOSEN );
        break;
    case SIGN_PARTYS_ROOM:
        DrawFrame( page, x, y, 1, FRAME_PARTY );
        break;
    case SIGN_WAYS:                             // of the chosen room, and of the others
        Fill( page, x, y + 2 * by, SIGN_WIDE * by, 3 * by, BESIDE );
        Fill( page, x, y + 3 * by, SIGN_WIDE * by, by, WAY_CHOSEN );
        Fill( page, x, y + 6 * by, SIGN_WIDE * by, 3 * by, BESIDE );
        Fill( page, x, y + 7 * by, SIGN_WIDE * by, by, WAY );
        break;
    case SIGN_DOOR:
        to.mark = 6 * by;
        MapDraw_Door( &to, x + half, y + half, 9 * by, 3 * by );
        break;
    case SIGN_DONE:
        SetMenu_WriteIn( page->dots, page->w, page->h, x, y, by, LETTERS_DONE, doneText );
        break;
    case SIGN_TRAIL:
        for ( i = 0; i < 3; i++ ) {
            MapDraw_Step( &to, x + ( 1 + 4 * i ) * by + by / 2, y + half, 2 * by, ( 2 - i ) * TRAIL_LONG / 3 );
        }
        break;
    case SIGN_FAINT:
    case SIGN_BLUISH:
        DrawGround( page, x, y, sign );
        break;
    case SIGN_MORE:
        MapPage_Arrow( page, x + 8 * by, y + half, 1, 0 );
        break;
    default:
        if ( sign >= SIGN_SHOPS ) {
            MapShops_Symbol( page->dots, page->w, page->h, sign - SIGN_SHOPS, x, y, by );
        } else {
            MapDraw_Mark( page->dots, page->w, page->h, marks[sign], x + 2 * by, y + 2 * by, MARK * by, by );
        }
    }
}

/* ===== The lines ===== */

// Each entry on the line where it still fits. y: of the first line. Draws when it is told to; how many lines.
static int GoThrough( mapPage_t *page, unsigned signs, int y, int isDrawn )
{
    int by = page->by, x = SIDE * by, lines = 1, sign;

    for ( sign = 0; sign < SIGNS; sign++ ) {
        int before = ( WidthOf( sign ) + TEXT_GAP ) * by, w = before + (int)strlen( NameOf( sign ) ) * MENU_LETTER_STEP * by;

        if ( !( signs >> sign & 1 ) ) {
            continue;
        }
        if ( x + w > page->w - SIDE * by ) {
            x = SIDE * by;
            lines++;
        }
        if ( isDrawn ) {
            int top = y + ( ( lines - 1 ) * PAGE_LINE + 1 ) * by;

            DrawSign( page, sign, x, top );
            MapPage_Write( page, x + before, top, NameOf( sign ) );
            Log_Print( LOG_SYS, "legend: %s at %d %d", NameOf( sign ), x, top );
        }
        x += w + GAP * by;
    }
    return lines;
}

int MapLegend_Height( const mapPage_t *page, unsigned signs )
{
    mapPage_t only = *page;

    return isOpen && signs ? GoThrough( &only, signs, 0, 0 ) * PAGE_LINE * page->by : 0;
}

void MapLegend_Draw( mapPage_t *page, unsigned signs, int bottom )
{
    int height = MapLegend_Height( page, signs );

    if ( height ) {
        MapPage_Strip( page, bottom - height, bottom );
        GoThrough( page, signs, bottom - height, 1 );
    }
}
