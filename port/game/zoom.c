// zoom.c -- the field and the world map from nearer or farther than the original's (the options "Location zoom" and "World map zoom")
//
// For the picture alone. The game goes on with its own camera and its own 320 x 224 dots of the ground: what it does with a figure that it
// can see, where the view stands, how the random numbers go. After its work and before its drawing (sides.c) this file has the game's own functions draw all
// that is seen from nearer or farther: the tiles block by block, the figures a few at a time, the effects. They write what they always write, and the game's memory
// is put back after each of them. What they have made is copied into a list of our own; port/psyq/zoomed.c draws that.
//
// The view. The original's has the leader in the middle and stops at the edges of the room. So does this one, with its own size: farther off it stops
// earlier, nearer it goes on for longer. Where a script has moved the view it is as far off the leader as the original's.
// - The steps are 1/2, 2/3, 1, 4/3, 3/2 and 2 dots for one of the original's. With each of them there is a resolution (up to 4 x) at which all dots of the ground
//   are the same size; zoomFiner asks for it.
// - Most rooms are little larger than the original's picture, and many just as wide. From farther off there would be black round them. So a room
//   is seen from as far as it fills the picture; when it is too small for that, from where the original has it.
// - A script that moves, turns or nears the view, takes the leader out of it, or shows a part of the map in a window, has a picture in mind: that is the original's. The
//   view goes there within EASE vertical blanks, and back afterwards. In a talk it stays as it is.
// - In the air the ground is a sheet that bends down at the horizon, with a sky before it (ProjectFlight). The sky is as large as ever.
//
// The order. The game sorts what it draws by the row it stands on, into tables of 512 entries, and has no room there for rows that are far above or below its
// picture. So the list has tables of its own (keys_t). Within an entry the order is the game's: what was added last is drawn first.
//
// The effects of the maps' own programs lie on the ground or on the screen, and only the program knows which. So it is asked (Learn): it draws twice, for two places
// of the camera. What stays is on the screen, and keeps its size, as in a wider picture (backdrops.c). What moves with the ground is drawn for
// one camera after the other, each over a part of the picture (CELL_W x CELL_H), for the programs too leave out what the original's picture does not hold.
#include "common.h"
#include "main/main.h"
#include <inline_c.h>
#include "../psyq/wide.h"
#include "../psyq/zoomed.h"
#include "../sys/state.h"
#include "sides.h"

#define ZOOM_USUAL      2               // port/sys/port.h
#define STEPS           6
#define EASE            24
#define MIDDLE_X        160             // of the original's picture
#define MIDDLE_Y        120
#define ROWS            224             // that it shows

extern int  wideBy, tallBy, sidesRunning, fieldZoom, worldZoom, zoomFiner, resolution;      // port/sys
extern void *Program_Memory( unsigned size );
extern int  Rush_IsLight( void );

static const double steps[STEPS] = { 1.0 / 2, 2.0 / 3, 1, 4.0 / 3, 3.0 / 2, 2 };
static const u8     wholeAt[STEPS] = { 2, 3, 1, 3, 2, 1 };     // times this resolution the dots are even

/* ===== The list ===== */

// An entry for each row that something can stand on, for one of the four tables. Before them (drawn last) the first entries of the game's table and
// behind them its last ones: roofs, shadows and the ground.
typedef enum {
    FIRST_ENTRIES   = 3,                // 0 to 2
    LAST_ENTRY      = 0x1F5,            // from here on
    ROW_KEYS        = 512 + 1024,       // rows that lie so far below and above the original's
    KEYS            = FIRST_ENTRIES + ROW_KEYS + 0x200 - LAST_ENTRY
} keys_t;

#define TABLES          4
#define ROOT            TABLES          // the fifth: its entries are single ones
#define ROOT_ENTRIES    10
#define SCREEN_ENTRIES  3               // of those: what lies on the screen and is not ours

typedef struct {
    s32     at;                         // in the words
    s32     next;                       // the one behind it in its entry, -1: none
    u16     kind;
    u8      length, part;
} item_t;

typedef struct {
    s32     item;
    u8      table;
    s16     key;
} link_t;

#define MOST_WORDS      0x40000         // many times what a picture has
#define MOST_ITEMS      0x8000

static struct {
    s32     heads[TABLES + 1][KEYS];
    item_t  items[MOST_ITEMS];
    link_t  links[2][MOST_ITEMS];       // what is added after the tiles: what lies in tables of the game's, and its lists of quads
    u_long  words[MOST_WORDS];
} *list;
static s32      wordCount, itemCount, linkCounts[2];

static s32 NewItem( const u_long *word, s32 length, s32 part, s32 kind )
{
    s32 i;

    if ( itemCount == MOST_ITEMS || wordCount + length > MOST_WORDS ) {
        return -1;
    }
    list->items[itemCount].at = wordCount;
    list->items[itemCount].kind = kind;
    list->items[itemCount].length = length;
    list->items[itemCount].part = part;
    for ( i = 0; i < length; i++ ) {
        list->words[wordCount++] = word[i];
    }
    return itemCount++;
}

static void Link( s32 table, s32 key, s32 item )
{
    if ( key >= 0 && key < KEYS && item >= 0 ) {
        list->items[item].next = list->heads[table][key];
        list->heads[table][key] = item;
    }
}

static void LinkLater( s32 which, s32 table, s32 key, s32 item )
{
    link_t *to;

    if ( linkCounts[which] == MOST_ITEMS ) {
        return;
    }
    to = &list->links[which][linkCounts[which]++];
    to->table = table;
    to->key = key;
    to->item = item;
}

static s32 RowKey( s32 depth )          // 0x1C0 less the row
{
    return depth < -512 || depth >= 1024 ? -1 : FIRST_ENTRIES + 512 + depth;
}

static s32 EntryKey( s32 entry, s32 up )        // up: so many rows further down has the camera stood
{
    return entry < FIRST_ENTRIES ? entry : entry >= LAST_ENTRY ? FIRST_ENTRIES + ROW_KEYS + entry - LAST_ENTRY : RowKey( entry - up );
}

static void ClearList( void )
{
    s32 i, j;

    if ( !list ) {
        list = Program_Memory( sizeof( *list ) );
    }
    for ( i = 0; i <= TABLES; i++ ) {
        for ( j = 0; j < KEYS; j++ ) {
            list->heads[i][j] = -1;
        }
    }
    wordCount = itemCount = linkCounts[0] = linkCounts[1] = 0;
}

static void HandOver( s32 table, s32 key )
{
    s32 i;

    for ( i = list->heads[table][key]; i >= 0; i = list->items[i].next ) {
        const item_t *item = &list->items[i];

        Zoomed_Add( &list->words[item->at], item->length, item->part, item->kind );
    }
}

// In the order of main()'s: the root's entries from the last on, with a table behind each of four.
static void HandOverAll( void )
{
    s32 i, key;

    for ( i = 0; i < 2; i++ ) {
        s32 j;

        for ( j = 0; j < linkCounts[i]; j++ ) {
            Link( list->links[i][j].table, list->links[i][j].key, list->links[i][j].item );
        }
    }
    for ( i = ROOT_ENTRIES - 1; i >= SCREEN_ENTRIES; i-- ) {
        if ( i >= 3 && i <= 6 ) {
            for ( key = KEYS - 1; key >= 0; key-- ) {
                HandOver( 6 - i, key );
            }
        }
        HandOver( ROOT, i );
    }
}

/* ===== What is seen ===== */

static s32          isFlying;
static double       by;                 // so many dots of the screen's for one of the ground's
static zoomView_t   view;               // in places of the original's picture: its column 0 and row 0
static struct {
    s32 x0, y0, x1, y1;
} seen;                                 // the same in whole dots, and a little more
static s32          room[4];            // the room, or what the original's picture shows beside it, in the same places: there is something to see in there

static struct {
    double  from, to;                   // the steps of the way that the view is on
    s32     blanks;                     // since it set out
    s32     map, rect, setting, x, z;   // as of the last picture
    s32     isLive;                     // the last picture was one of the field
    s32     isFirst;                    // and this one is the first
} way;

static s32 Clamp( s32 x, s32 least, s32 most )
{
    return x < least ? least : x > most ? most : x;
}

static double Within( double x, double least, double most )
{
    return least > most ? ( least + most ) / 2 : x < least ? least : x > most ? most : x;
}

#define LEAST           ( 1.0 / 1024 )  // of a dot: less is an error of the division

static double Width( double zoom )
{
    return ( PICTURE_W + 2 * wideBy ) / zoom;
}

static double Height( double zoom )
{
    return ( tallBy ? PICTURE_H : ROWS ) / zoom;
}

// The step for this place: the setting's, or the nearest to it that can be shown.
static s32 StepFor( s32 step )
{
    for ( ; step < ZOOM_USUAL; step++ ) {
        if ( Width( steps[step] ) <= ZOOMED_WIDEST - 8
             && ( worldMode || ( scrollBounds[2] - scrollBounds[0] >= Width( steps[step] ) - LEAST
                                 && scrollBounds[3] - scrollBounds[1] >= Height( steps[step] ) - LEAST ) ) ) {
            break;
        }
    }
    return step;
}

// How far the original's view stands from where it would be without a script.
#define FLIGHT_AHEAD    80              // the view in flight (Fld_UpdateLayers)

static s32 OffLeader( s32 axis )
{
    const fldLayer_t    *layer = gameState.player->layer;
    const fldBody_t     *body = &gameState.leader->body;
    s32                 at = axis ? body->z - viewH / 2 - ( isFlying ? FLIGHT_AHEAD : 16 ) : body->x - viewW / 2, scroll = axis ? layer->scrollY : layer->scrollX;

    if ( worldMode ) {
        return Sides_Wrapped( scroll - at );
    }
    return scroll - Clamp( at, scrollBounds[axis], scrollBounds[axis + 2] - ( axis ? viewH : viewW ) );
}

#define ASIDE           16              // dots off the leader: a script has moved the view. (Flying high the vehicle is 25 further ahead)

// In flight it leans, as high as that is.
static s32 IsTurned( void )
{
    const view_t *v = &fldView;

    return isFlying ? v->rot.vx != flightView[0] / 2 || v->rot.vy != 0 || v->rot.vz != 0 || v->trans.vz != flightView[1] / 2 + 184
                    : Gfx_IsViewMoved( &fldView );
}

static s32 IsScene( void )
{
    return fldMap.scrollTime != 0 || IsTurned() || !( gameState.leader->body.flags & BODYF_IN_VIEW ) || ABS( OffLeader( 0 ) ) > ASIDE || ABS( OffLeader( 1 ) ) > ( isFlying ? 4 * ASIDE : ASIDE )
           || screenEntry != 0 || ( ( fldLayers[1].flags & LAYERF_WINDOWS ) && windowsOn != 0 );
}

// The view for this frame. 0: it is the original's.
static s32 FindZoom( void )
{
    s32     setting = worldMode ? worldZoom : fieldZoom, step = StepFor( setting ), isScene = IsScene();
    double  to = isScene ? 1 : steps[step], t;

    if ( setting == ZOOM_USUAL ) {
        zoomFiner = 0;
        way.isLive = 0;
        return 0;
    }
    if ( step == ZOOM_USUAL ) {
        zoomFiner = 0;
    } else {
        zoomFiner = ( resolution + wholeAt[step] ) / wholeAt[step] * wholeAt[step];
        zoomFiner = zoomFiner > 4 ? 4 / wholeAt[step] * wholeAt[step] : zoomFiner;
    }
    way.isFirst = !way.isLive;
    if ( !way.isLive || way.map != gameState.map || way.rect != currentRect || way.setting != setting || by == 0 ) {
        by = way.from = way.to = to;
        way.blanks = EASE;
    } else if ( to != way.to ) {
        way.from = by;
        way.to = to;
        way.blanks = 0;
    }
    way.isLive = 1;
    way.map = gameState.map;
    way.rect = currentRect;
    way.setting = setting;
    way.blanks = way.blanks + frameStep < EASE ? way.blanks + frameStep : EASE;
    t = (double)way.blanks / EASE;
    t = t * t * ( 3 - 2 * t );
    by = way.blanks == EASE ? way.to : 1 / ( ( 1 - t ) / way.from + t / way.to );
    return by != 1;
}

// Along one axis: how far the middle of this view is from that of the original's.
static double Middle( s32 axis, double size )
{
    const fldLayer_t    *layer = gameState.player->layer;
    const fldBody_t     *body = &gameState.leader->body;
    s32                 half = axis ? ROWS / 2 : MIDDLE_X, usual = ( axis ? layer->scrollY : layer->scrollX ) + half, least, most;

    if ( worldMode ) {
        return 0;
    }
    least = scrollBounds[axis] < usual - half ? scrollBounds[axis] : usual - half;
    most = scrollBounds[axis + 2] > usual + half ? scrollBounds[axis + 2] : usual + half;
    room[axis] = least - usual;
    room[axis + 2] = most - usual;
    return Within( Within( axis ? body->z - 16 : body->x, scrollBounds[axis] + size / 2, scrollBounds[axis + 2] - size / 2 ) + OffLeader( axis ),
                   least + size / 2, most - size / 2 ) - usual;
}

static s32 Down( double x )             // rounded; 39.9999999, which 1/3 leaves in one program and not in another, is 40
{
    return (s32)( x + 4096 + LEAST ) - 4096;
}

// In flight the ground is a sheet that bends down at the horizon, and the sky before it lies on the screen and stays as large as it is. From
// farther off the horizon stays where it is and more of the ground is seen on this side of it. From nearer the row of the vehicle stays, and
// the horizon goes up, with its sky.
#define FLIGHT_ROW      120

static s32          skyDown;

static DVECTOR ProjectFlight( s32 x, s32 angle )     // angle: 0x400 is a quarter of the sheet's round, from the horizon to the end of the original's grid
{
    SVECTOR v;
    DVECTOR xy;

    v.vx = x;
    v.vy = -rsin( 0x400 - angle ) * viewH / 4096 + viewH / 2 - 24;
    v.vz = 0;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &xy );
    return xy;
}

static double FlightTop( double zoom )
{
    s32     horizon;
    double  now;

    Gfx_SetView( gameState.player->layer->view );
    horizon = ProjectFlight( 0, 0 ).vy;
    now = zoom <= 1 ? horizon : FLIGHT_ROW - ( FLIGHT_ROW - horizon ) * zoom;
    skyDown = Down( now ) - horizon;
    return horizon - now / zoom;
}

static void FindView( double zoom )
{
    s32     screenX = MIDDLE_X + gameSettings.screenX, screenY = MIDDLE_Y + gameSettings.screenY, i;
    double  middleX = Middle( 0, Width( zoom ) ), middleY = Middle( 1, Height( zoom ) );

    view.by = zoom;
    view.left = screenX + middleX - ( screenX + wideBy ) / zoom;
    view.top = screenY + middleY - screenY / zoom;
    view.isDirect = isFlying;
    skyDown = 0;
    if ( isFlying ) {
        view.top = FlightTop( zoom );
    } else if ( way.blanks == EASE ) {
        view.left = Down( view.left );
        view.top = Down( view.top );
    }
    seen.x0 = Down( view.left ) - 1;
    seen.y0 = Down( view.top ) - 1;
    seen.x1 = seen.x0 + Down( Width( zoom ) ) + 3;
    seen.y1 = seen.y0 + Down( PICTURE_H / zoom ) + 3;
    for ( i = 0; i < 4; i++ ) {
        room[i] = worldMode ? ( i < 2 ? -4096 : 4096 ) : room[i] + ( i % 2 ? screenY : screenX );
    }
    view.x0 = seen.x0 > room[0] ? seen.x0 : room[0];
    view.y0 = seen.y0 > room[1] ? seen.y0 : room[1];
    view.x1 = seen.x1 < room[2] ? seen.x1 : room[2];
    view.y1 = seen.y1 < room[3] ? seen.y1 : room[3];
    view.colour = frameEnvs[0].draw.r0 >> 3 | frameEnvs[0].draw.g0 >> 3 << 5 | frameEnvs[0].draw.b0 >> 3 << 10;
}

// A script can leave a window of the field, round the leader (viewClip). It grows as sides.c lets it grow for a wider picture.
#define WINDOW_USUAL    160

static void SetWindow( void )
{
    const SVECTOR   *pos = &gameState.player->anim.pos;
    s32             w = viewClip.w, h = viewClip.h, x = MIDDLE_X + gameSettings.screenX + pos->vx, y = gameSettings.screenY + 108 + pos->vy, more;
    zoomView_t      whole = view;

    if ( viewClip.state == VIEWCLIP_OFF ) {
        return;
    }
    if ( viewClip.state != VIEWCLIP_HELD ) {        // the step that Gfx_RunFades takes before the window is drawn
        STEP_DOWN( w, viewClip.wTo, viewClip.step );
        STEP_UP( w, viewClip.wTo, viewClip.step );
        STEP_DOWN( h, viewClip.hTo, viewClip.step );
        STEP_UP( h, viewClip.hTo, viewClip.step );
    }
    more = Clamp( w - WINDOW_USUAL, 0, PICTURE_W - WINDOW_USUAL );
#define GROWN( from, to )       ( ( from ) + ( ( to ) - ( from ) ) * more / ( PICTURE_W - WINDOW_USUAL ) )
    view.x0 = Clamp( GROWN( x - w / 2, whole.x0 ), whole.x0, whole.x1 );
    view.x1 = Clamp( GROWN( x + w - w / 2, whole.x1 ), whole.x0, whole.x1 );
    view.y0 = Clamp( GROWN( y - h / 2, whole.y0 ), whole.y0, whole.y1 );
    view.y1 = Clamp( GROWN( y + h - h / 2, whole.y1 ), whole.y0, whole.y1 );
}

/* ===== The game's memory ===== */

static struct {
    s32 viewZoom;
} kept;
static u_long   spareEntries[TABLES][0x200], spareRoot[ROOT_ENTRIES], *spare[TABLES + 1];    // tables for what is not wanted

// As it was when the frame began, for the next piece of the picture.
static void Again( void )
{
    Sides_PutBack();
    viewZoom = isFlying ? kept.viewZoom : 0;        // near a place of the world map: on foot the picture as a whole is nearer here
    windowsOn = 0;
}

/* ===== Tiles ===== */

#define BLOCK_COLS      16              // drawn together: as many as the lists of the game have room for, whatever lies there
#define BLOCK_ROWS      14
#define LINE            22              // points from one row to the next (FLD_GRID_COLS, and gridCols on foot)

static DVECTOR points[( BLOCK_ROWS + 1 ) * LINE];

static void TakeTile( const POLY_FT4 *prim, s32 table, s32 key, s32 isQuad, s32 isMoved )
{
    POLY_FT4    tile = *prim;
    s32         item;

    if ( isMoved ) {                    // the edge of a tile in a view that is turned or nearer (Fld_DrawLayer)
        tile.u1 = tile.u3 = tile.u0 + 15;
        tile.v2 = tile.v3 = tile.v0 + 15;
    }
    item = NewItem( (u_long *)&tile + 1, 9, 0, 0 );
    if ( isQuad ) {
        LinkLater( 1, table, key, item );
    } else {
        Link( table, key, item );
    }
}

// The tiles that layer n of the pools has, to the places that Fld_AddLayers and Fld_AddQuadLists give them. over: see strips.c.
static void TakeTiles( const fldLayer_t *rec, s32 i, s32 n, s32 buf, s32 over, s32 isMoved )
{
    s32 j, table = rec->otPair * 2;

    for ( j = layerTileCounts[n][buf] - 1; j >= 0; j-- ) {
        TakeTile( &layerTilePrims[buf][0][j], table + ( layerTileFlags[buf][0][j] != 0 ), EntryKey( 0x1F9, 0 ), 0, isMoved );
    }
    for ( j = 0; j < layerGlowCounts[n][buf]; j++ ) {
        TakeTile( &layerGlowPrims[buf][0][j], table + ( layerGlowFlags[buf][0][j] != 0 ), EntryKey( 1, 0 ), 0, isMoved );
    }
    for ( j = 0; j < layerUpperCounts[n][buf]; j++ ) {
        s32 flag = layerUpperFlags[buf][0][j];

        TakeTile( &layerUpperPrims[buf][0][j], table + ( ( flag & 0x7F ) != 0 ), EntryKey( flag & 0x80 ? 0x1F8 : 2, 0 ), 0, isMoved );
    }
    for ( j = 0; j < layerQuadCounts[n][buf]; j++ ) {
        const POLY_FT4  *prim = &quadLists[n].quads[j].poly[buf];
        s32             depth = 0x1C0 - prim->y2;

        TakeTile( prim, i * 2 + ( quadLists[n].depths[j] - over != depth ), RowKey( depth ), 1, isMoved );
    }
}

// In flight the game has a list of the tiles that its picture shows. Here is one for a block: those between its points. 0: none.
static u8       mask[BLOCK_ROWS * BLOCK_COLS];

static s32 Mask( s32 rows, s32 cols )
{
    s32 row, col, k, any = 0;

    for ( row = 0; row < rows; row++ ) {
        for ( col = 0; col < cols; col++ ) {
            s32 x0 = 0x7FFF, x1 = -0x8000, y0 = 0x7FFF, y1 = -0x8000;

            for ( k = 0; k < 4; k++ ) {
                const DVECTOR *p = &points[( row + k / 2 ) * LINE + col + k % 2];

                x0 = p->vx < x0 ? p->vx : x0;
                x1 = p->vx > x1 ? p->vx : x1;
                y0 = p->vy < y0 ? p->vy : y0;
                y1 = p->vy > y1 ? p->vy : y1;
            }
            any |= mask[row * cols + col] = x1 >= seen.x0 && x0 < seen.x1 && y1 >= seen.y0 && y0 < seen.y1;
        }
    }
    return any;
}

// Block of tiles from column col and row row on, counted from the tile at the original view's corner, which begins at -x, -y.
static void DrawBlock( fldLayer_t *rec, s32 i, s32 buf, s32 tileX, s32 tileY, s32 x, s32 y, s32 col, s32 row, s32 cols, s32 rows, s32 isMoved )
{
    s32     n = worldMode ? i : 1, j, k;
    DVECTOR *to;
    SVECTOR v;

    v.vz = 0;
    for ( j = 0; j <= rows; j++ ) {
        to = &points[j * LINE];
        v.vy = ( row + j ) * 16 - viewH / 2 - y;
        if ( isFlying ) {
            v.vy = -rsin( 0x400 - ( ( ( row + j ) * 16 - y ) * ( 0x400 / viewRows ) >> 4 ) ) * viewH / 4096 + viewH / 2 - 24;
        }
        for ( k = 0; k <= cols; k++, to++ ) {
            v.vx = ( col + k ) * 16 - viewW / 2 - x;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( to );
        }
    }
    rec->gridXY = points;
    layerTileStarts[n][buf] = layerUpperStarts[n][buf] = layerGlowStarts[n][buf] = 0;
    layerTileCounts[n][buf] = layerUpperCounts[n][buf] = layerGlowCounts[n][buf] = layerQuadCounts[n][buf] = 0;
    if ( worldMode ) {
        rec->tileX = ( tileX + col ) & 0xFF;
        rec->tileY = ( tileY + row ) & 0xFF;
        drawCols = cols;
        gridRows = rows;
        gridCols = LINE;
        if ( isFlying ) {
            if ( !Mask( rows, cols ) ) {
                return;
            }
            fldMap.flightMask = mask;
        }
        Fld_DrawWorldLayer( rec, buf, i );
        TakeTiles( rec, i, n, buf, 0, isMoved );
        return;
    }
    // as a window of the field: these can have any number of columns and rows (strips.c)
    rec->flags = ( rec->flags & ~LAYERF_WINDOWS ) | LAYERF_WINDOW0;
    fldWindows[0].tileX = tileX + col;
    fldWindows[0].tileZ = tileY + row;
    fldWindows[0].w = cols;
    fldWindows[0].h = rows;
    if ( areaGlow != 0 ) {
        Fld_DrawLayerGlow( rec, buf, 1 );
        TakeTiles( rec, i, n, buf, 0x400, isMoved );
    } else {
        Fld_DrawLayer( rec, buf, 1 );
        TakeTiles( rec, i, n, buf, 0x800, isMoved );
    }
}

// A layer that repeats has its tiles from "first" to "wrap" - 1 again and again: the one that stands for tile number "at".
static s32 Repeated( s32 at, s32 first, s32 wrap )
{
    at = ( at - first ) % ( wrap - first );
    return at + ( at < 0 ? wrap : first );
}

static s32 FloorTile( s32 x )
{
    return x >> 4;
}

static void DrawLayer( fldLayer_t *rec, s32 i, s32 buf )
{
    s32     isLeaders = rec == gameState.player->layer, isMoved = Gfx_IsViewMoved( rec->view );
    s32     x = rec->scrollX + rec->srcX, y = rec->scrollY + rec->srcY, tileX = FloorTile( x ), tileY = FloorTile( y );
    s32     startX = ( scrollBounds[0] + rec->srcX ) / 16, startY = ( scrollBounds[1] + rec->srcY ) / 16;
    s32     repeatsX = !worldMode && !isLeaders && rec->wrapX > startX, repeatsY = !worldMode && !isLeaders && rec->wrapY > startY;
    s32     left = MIDDLE_X + gameSettings.screenX - viewW / 2, top = MIDDLE_Y + gameSettings.screenY - viewH / 2;     // where the original view begins
    s32     more = isMoved ? 6 : 0;     // tiles on each side: a view that turns or nears shows others
    s32     col0 = FloorTile( seen.x0 - left + ( x & 15 ) ) - more, col1 = FloorTile( seen.x1 - left + ( x & 15 ) ) + more;
    s32     row0 = FloorTile( seen.y0 - top + ( y & 15 ) ) - more, row1 = FloorTile( seen.y1 - top + ( y & 15 ) ) + more;
    s32     col, row, cols, rows;
    u32     flags = rec->flags;
    fldWindow_t window = fldWindows[0];
    DVECTOR *gridXY = rec->gridXY;

    // tiles of the map that are neither of the room nor in the original's picture belong to other rooms
    if ( !worldMode && !repeatsX ) {
        s32 first = FloorTile( room[0] - left + x ), end = FloorTile( room[2] - left + x + 15 );

        first = first < 0 ? 0 : first;
        end = end > rec->cols ? rec->cols : end;
        col0 = col0 < first - tileX ? first - tileX : col0;
        col1 = col1 >= end - tileX ? end - tileX - 1 : col1;
    }
    if ( !worldMode && !repeatsY ) {
        s32 first = FloorTile( room[1] - top + y ), end = FloorTile( room[3] - top + y + 15 );

        first = first < 0 ? 0 : first;
        end = end > rec->rows ? rec->rows : end;
        row0 = row0 < first - tileY ? first - tileY : row0;
        row1 = row1 >= end - tileY ? end - tileY - 1 : row1;
    }
    Gfx_SetView( rec->view );
    if ( isFlying ) {                   // to the last row of tiles that begins within the picture, and as wide as it is at the horizon
        s32 step = 0x400 / viewRows, tile = ( ProjectFlight( 512, 0 ).vx - ProjectFlight( -512, 0 ).vx ) / 64;

        tile = tile < 4 ? 4 : tile;
        row0 = 0;
        for ( row1 = 1; row1 < 2 * viewRows && ProjectFlight( 0, row1 * step ).vy < seen.y1; row1++ ) {
        }
        col0 = viewW / 32 - ( MIDDLE_X - seen.x0 ) / tile - 2;
        col1 = viewW / 32 + ( seen.x1 - MIDDLE_X ) / tile + 2;
    }
    for ( row = row0; row <= row1; row += rows ) {
        rows = row1 + 1 - row < BLOCK_ROWS ? row1 + 1 - row : BLOCK_ROWS;
        for ( col = col0; col <= col1; col += cols ) {
            s32 atX = repeatsX ? Repeated( tileX + col, startX, rec->wrapX ) - col : tileX;
            s32 atY = repeatsY ? Repeated( tileY + row, startY, rec->wrapY ) - row : tileY;

            cols = col1 + 1 - col < BLOCK_COLS ? col1 + 1 - col : BLOCK_COLS;
            DrawBlock( rec, i, buf, atX, atY, x & 15, y & 15, col, row, cols, rows, isMoved );
        }
    }
    rec->flags = flags;
    rec->gridXY = gridXY;
    fldWindows[0] = window;
}

static void DrawLayers( s32 buf )
{
    fldLayer_t  *rec;
    s32         i;

    for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->bright != 0 && ( rec->flags & LAYERF_DRAWN ) == LAYERF_DRAWN && !( rec->flags & LAYERF_WINDOWS ) ) {
            DrawLayer( rec, i, buf );
        }
    }
    Again();
}

/* ===== Taking over what the game has drawn ===== */

static void ClearTables( u_long **ot )
{
    s32 i;

    for ( i = 0; i < TABLES; i++ ) {
        if ( otMask & ( 1 << i ) ) {
            ClearOTagR( ot[i], 0x200 );
        }
    }
    ClearOTagR( ot[ROOT], ROOT_ENTRIES );
}

static struct {
    s32 part, first;                    // where the items of a packet begin
} taking;

static void TakeCommand( const u_long *word, s32 length )
{
    NewItem( word, length, taking.part, Wide_KindOf( word ) );
}

static u_long *Address( u_long tag )
{
    tag &= 0xFFFFFF;
    return (u_long *)( tag < 0x200000 ? tag | 0x80000000 : tag );
}

// An entry's packets in the order of drawing, and "take" for each.
#define PACKETS         2048

static s32 PacketsOf( const u_long *entry, const u_long *end, const u_long **to, s32 count )
{
    const u_long *tag;

    for ( tag = Address( *entry ); tag != end && ( *entry & 0xFFFFFF ) != 0xFFFFFF && count < PACKETS; tag = Address( *tag ) ) {
        to[count++] = tag;
        if ( ( *tag & 0xFFFFFF ) == 0xFFFFFF ) {
            break;
        }
    }
    return count;
}

static const u_long *packets[PACKETS];

// All that is in these tables. rows: so many rows further down than the original's camera has stood when they were made.
static void TakeTables( u_long **ot, s32 part, s32 rows )
{
    s32 i, j, k, entries, count;

    taking.part = part;
    for ( i = 0; i <= TABLES; i++ ) {
        if ( i < TABLES && !( otMask & ( 1 << i ) ) ) {
            continue;
        }
        entries = i == ROOT ? ROOT_ENTRIES : 0x200;
        for ( j = i == ROOT ? SCREEN_ENTRIES : 0; j < entries; j++ ) {
            if ( j > 0 && Address( ot[i][j] ) == &ot[i][j - 1] ) {
                continue;
            }
            count = PacketsOf( &ot[i][j], j > 0 ? &ot[i][j - 1] : NULL, packets, 0 );
            // the last one first, as each goes before the others. And so do the commands of one packet
            for ( k = count - 1; k >= 0; k-- ) {
                s32 first = itemCount, item;

                List_CopyPacket( packets[k], (void (*)( const unsigned long *, int ))TakeCommand );
                for ( item = itemCount - 1; item >= first; item-- ) {
                    LinkLater( 0, i, i == ROOT ? j : EntryKey( j, rows ), item );
                }
            }
        }
    }
}

static s32 Lowest( const POLY_FT4 *prim )
{
    s32 a = prim->y0 > prim->y1 ? prim->y0 : prim->y1, b = prim->y2 > prim->y3 ? prim->y2 : prim->y3;

    return a > b ? a : b;
}

// The quads of the game's two lists, but no tiles. A depth says a row, with 0x200 more for the second table of a layer, or one of a few entries that have a
// meaning. For rows that the original's picture does not have both can be the same number: then the quad's own lowest row tells.
static void TakeQuads( s32 buf, s32 part, s32 rows )
{
    s32 n, j;

    for ( n = 0; n < 2; n++ ) {
        s32 last = 0x7FFF, isRow = 0;

        for ( j = 0; j < quadLists[n].count; j++ ) {
            const POLY_FT4  *prim = &quadLists[n].quads[j].poly[buf];
            s32             depth = quadLists[n].depths[j], own = 0x1C0 - Lowest( prim ), odd, item;

            isRow = depth == own || depth == own + 0x200 || ( isRow && depth == last );
            last = depth;
            if ( depth == -1 && !isRow ) {
                continue;
            }
            item = NewItem( (const u_long *)prim + 1, 9, part, 0 );
            if ( depth < 0 && depth >= -4 && !isRow ) {
                LinkLater( 1, ROOT, depth == -2 ? 3 : 12 + depth, item );
                continue;
            }
            if ( !isRow && depth % 0x200 >= LAST_ENTRY - 1 && depth > 0 && depth < 0x400 ) {
                odd = depth >= 0x200;
                LinkLater( 1, n * 2 + odd, EntryKey( depth % 0x200, 0 ), item );
                continue;
            }
            odd = ABS( depth - 0x200 - own ) < ABS( depth - own );
            LinkLater( 1, n * 2 + odd, RowKey( depth - odd * 0x200 - rows ), item );
        }
        quadLists[n].count = 0;
    }
}

/* ===== Figures ===== */

#define BATCH           12              // figures at a time: the lists have room for the pieces of so many

// The game does not go on with the pictures of a figure that its own camera does not see. So that they do not stand still, or slide, here is where they are.
typedef struct {
    const void  *entries;
    s16         entry, frame, gamesFrame;
    u16         hold, gamesHold;
    u8          loops;
} clock_t_;

#define FIGURES         256

static clock_t_ clocks[FIGURES];

static void SetClock( fldAnim_t *anim, clock_t_ *c )
{
    if ( c->entries == anim->entries && c->entry == anim->entry && c->gamesFrame == anim->frame && c->gamesHold == anim->hold ) {
        anim->frame = c->frame;
        anim->hold = c->hold;
        anim->loops = c->loops;
    } else {
        c->entries = anim->entries;
        c->entry = anim->entry;
        c->gamesFrame = anim->frame;
        c->gamesHold = anim->hold;
    }
}

static void KeepClock( const fldAnim_t *anim, clock_t_ *c )
{
    c->frame = anim->frame;
    c->hold = anim->hold;
    c->loops = anim->loops;
}

// The place of a figure, as Fld_UpdateActors works it out, and whether it can be seen from here.
static s32 PlaceFigure( fldActor_t *actor )
{
    s32 x = actor->body.x - actor->layer->scrollX, z = actor->body.z - actor->layer->scrollY;

    if ( worldMode ) {
        x = Sides_Wrapped( x );
        z = isFlying ? z & FLD_WORLD_MASK : Sides_Wrapped( z );
    }
    if ( isFlying ) {
        x -= viewW / 2;
        actor->anim.pos.vx = x * ( actor->anim.flags & 0x2 ? scaleX : 1 );
        actor->anim.pos.vy = -rsin( 0x400 - z * ( 0x400 / viewRows ) / 16 ) * viewH / 4096 + viewH / 2 - 24;
        return ABS( x ) < 640 && z < 2 * viewH;
    }
    actor->anim.pos.vx = x -= viewW / 2;
    actor->anim.pos.vy = z -= viewH / 2;
    x += MIDDLE_X + gameSettings.screenX;
    z += MIDDLE_Y + gameSettings.screenY;
    // a figure stands with its feet there and may be as high as a tree
    return x > seen.x0 - 64 && x < seen.x1 + 64 && z > seen.y0 - 16 && z < seen.y1 + 208;
}

static void DrawFigures( u_long **ot, s32 buf )
{
    s32         first, i, count, wasSeen[BATCH], drawn[BATCH];
    fldActor_t  *actor;

    for ( i = 0, actor = fldActors; i < actorCount; i++, actor++ ) {
        actor->anim.flags &= 0x3FFF;
    }
    quadLists[0].count = quadLists[1].count = 0;
    for ( first = 0; first < actorCount; ) {
        u32 usual[BATCH];

        count = 0;
        for ( ; first < actorCount && count < BATCH; first++ ) {
            actor = &fldActors[first];
            if ( !( actor->body.flags & BODYF_SHOWN ) || ( actor->body.flags & BODYF_UNDER_AREA ) || !PlaceFigure( actor ) ) {
                continue;
            }
            drawn[count] = first;
            usual[count] = actor->body.flags;
            wasSeen[count++] = ( actor->body.flags & BODYF_IN_VIEW ) != 0;
        }
        for ( i = 0, actor = fldActors; i < actorCount; i++, actor++ ) {
            actor->body.flags &= ~BODYF_DRAWN;
        }
        for ( i = 0; i < count; i++ ) {
            actor = &fldActors[drawn[i]];
            actor->body.flags |= BODYF_IN_VIEW;
            actor->anim.flags = ( actor->anim.flags & ~0x800 ) | 0x2000;
            if ( ( actor->layer->tiles[Fld_GetActorTile( actor )].upper & 0x6000 ) == 0x6000 ) {
                actor->anim.flags |= 0x800;
            }
            if ( !wasSeen[i] && drawn[i] < FIGURES ) {
                SetClock( &actor->anim, &clocks[drawn[i]] );
            }
        }
        Fld_RunDrawActors( ot[1], buf );
        TakeQuads( buf, 0, 0 );
        for ( i = 0; i < count; i++ ) {
            actor = &fldActors[drawn[i]];
            if ( !wasSeen[i] && drawn[i] < FIGURES ) {
                KeepClock( &actor->anim, &clocks[drawn[i]] );
            }
        }
    }
    Again();
}

/* ===== A camera that has moved ===== */

// So many dots to the right and down. What is drawn then lies as much further left and up.
static void MoveCamera( s32 x, s32 y )
{
    fldActor_t  *actor;
    fldAnim_t   *anims[3];
    s32         i;

    anims[0] = &gameState.player->anim;
    anims[1] = &leaderShadow;
    anims[2] = &liftShadow;
    for ( i = 0; i < fldLayerCount; i++ ) {
        fldLayers[i].scrollX += x;
        fldLayers[i].scrollY += y;
    }
    for ( i = 0; i < 3; i++ ) {
        anims[i]->pos.vx -= x;
        anims[i]->pos.vy -= y;
    }
    for ( i = 0, actor = fldActors; i < actorCount; i++, actor++ ) {
        s32 dx, dz;

        actor->anim.pos.vx -= x;
        actor->anim.pos.vy -= y;
        dx = actor->anim.pos.vx;
        dz = actor->anim.pos.vy;
        if ( actor->body.flags & BODYF_SHOWN ) {
            actor->body.flags &= ~BODYF_IN_VIEW;
            actor->body.flags |= ABS( dx ) < viewW / 2 + 32 && ABS( dz ) < viewH / 2 + 64 ? BODYF_IN_VIEW : 0;
        }
    }
}

/* ===== The leader and the effects of the game's own ===== */

// On the world map the game takes a place to the left of its view for one far to the right. So the camera stands so far aside that all of it is to the right.
#define WORLD_ASIDE     256

static void DrawLeader( u_long **ot, s32 buf )
{
    s32         aside = worldMode && !isFlying ? -WORLD_ASIDE : 0;
    zoomPart_t  part = { 0, aside, aside, view.x0, view.y0, view.x1, view.y1 };
    s32         number = aside ? Zoomed_AddPart( &part ) : 0;

    MoveCamera( aside, aside );
    cullLeft = seen.x0 - MIDDLE_X - gameSettings.screenX - 64 - aside;
    cullRight = seen.x1 - MIDDLE_X - gameSettings.screenX + 64 - aside;
    cullTop = seen.y0 - MIDDLE_Y - gameSettings.screenY - 32 - aside;
    cullBottom = seen.y1 - MIDDLE_Y - gameSettings.screenY + 96 - aside;
    if ( isFlying ) {                   // they are places on the sheet
        cullLeft = -640;
        cullRight = 640;
        cullBottom = 2 * viewH;
    }
    quadLists[0].count = quadLists[1].count = 0;
    ClearTables( ot );
    Gfx_SetView( &fldView );
    Fld_Frame( ot, buf );
    TakeQuads( buf, number, aside );
    Fld_AddQuadLists( ot, buf );        // the rope of the Grapple is not in the lists
    TakeTables( ot, number, aside );
    Again();
}

/* ===== The effects of the map's program ===== */

typedef enum {
    UNKNOWN, GROUND, SCREEN
} place_t;

#define RECORDS         32
#define SHAPES          8               // of a record's that are looked at
#define TEST_X          37              // how far the camera moves for that: no size of a pattern
#define TEST_Y          23

typedef struct {
    s32     count;                      // of its shapes, 0: none
    s16     x[SHAPES], y[SHAPES];       // the first corners
    s32     isKnown;                    // backdrops.c knows it
} look_t;

static struct {
    s32     id;
    place_t prims;
} places[RECORDS];
static s32      placesMap = -1;
static look_t   looks[2][RECORDS];
static look_t   *looking;

static void LookAt( const u_long *word, s32 length )
{
    if ( *word >> 24 < 0x20 || *word >> 24 >= 0x80 ) {
        return;
    }
    looking->isKnown |= Backdrops_IsKnown( word );
    if ( looking->count < SHAPES ) {
        looking->x[looking->count] = word[1];
        looking->y[looking->count] = word[1] >> 16;
    }
    looking->count++;
}

static void LookAtTables( u_long **ot )
{
    s32 i, entries;

    for ( i = 0; i <= TABLES; i++ ) {
        if ( i == TABLES || ( otMask & ( 1 << i ) ) ) {
            s32 j;

            entries = i == ROOT ? ROOT_ENTRIES : 0x200;
            for ( j = i == ROOT ? SCREEN_ENTRIES : 0; j < entries; j++ ) {
                if ( j == 0 || Address( ot[i][j] ) != &ot[i][j - 1] ) {
                    s32 k, count = PacketsOf( &ot[i][j], j > 0 ? &ot[i][j - 1] : NULL, packets, 0 );

                    for ( k = 0; k < count; k++ ) {
                        List_CopyPacket( packets[k], (void (*)( const unsigned long *, int ))LookAt );
                    }
                }
            }
        }
    }
}

// What each record draws.
static void Look( s32 buf, look_t *at )
{
    progRec_t   *rec;
    s32         i;

    Backdrops_Begin( buf );
    for ( rec = progRecs, i = 0; i < RECORDS; i++, rec++, at++ ) {
        at->count = at->isKnown = 0;
        if ( rec->id == 0 ) {
            continue;
        }
        ClearTables( spare );
        Backdrops_Step( rec, spare );
        looking = at;
        LookAtTables( spare );
    }
}

static place_t PlaceOf( const look_t *a, const look_t *b )
{
    s32 i, stay = 0, move = 0, pattern = 0;

    if ( a->isKnown ) {
        return SCREEN;
    }
    if ( a->count != b->count ) {
        return GROUND;                  // one more tile came into the picture
    }
    for ( i = 0; i < a->count && i < SHAPES; i++ ) {
        s32 dx = a->x[i] - b->x[i], dy = a->y[i] - b->y[i];

        if ( ABS( dx ) <= 1 && ABS( dy ) <= 1 ) {
            stay++;
        } else if ( ABS( dx - TEST_X ) <= 1 && ABS( dy - TEST_Y ) <= 1 ) {
            move++;
        } else if ( ( dx - TEST_X ) % 16 == 0 && ( dy - TEST_Y ) % 16 == 0 ) {
            pattern++;
        }
    }
    return move + pattern > stay ? GROUND : SCREEN;
}

// Where the records lie that have something to draw and are not known yet. x, y: where the camera stands that has seen it.
static void Learn( s32 buf, s32 x, s32 y )
{
    s32 i;

    Again();
    MoveCamera( x, y );
    Look( buf, looks[0] );
    Again();
    MoveCamera( x + TEST_X, y + TEST_Y );
    Look( buf, looks[1] );
    Again();
    for ( i = 0; i < RECORDS; i++ ) {
        const look_t *a = &looks[0][i], *b = &looks[1][i];

        if ( places[i].prims == UNKNOWN && ( a->count || b->count ) ) {
            places[i].prims = PlaceOf( a, b );
        }
    }
}

// Records that have changed since the last frame are unknown again. Whether there is any.
static s32 AnyRecord( void )
{
    s32 i, any = 0;

    for ( i = 0; i < RECORDS; i++ ) {
        s32 id = ABS( progRecs[i].id );

        if ( placesMap != gameState.map || places[i].id != id ) {
            places[i].id = id;
            places[i].prims = UNKNOWN;
        }
        any |= id;
    }
    placesMap = gameState.map;
    return any;
}

static s32 HasPrims( place_t place )
{
    s32 i;

    for ( i = 0; i < RECORDS; i++ ) {
        if ( places[i].id != 0 && places[i].prims == place ) {
            return 1;
        }
    }
    return 0;
}

// One run of the program, for a camera that has been moved already. What the records of "which" draw is taken as that part; the others draw into the spare tables.
// side: a part at the side of the screen (backdrops.c). anims: the part for the animations on the screen, 0: they have been drawn. 0 comes back
// when a record that is not known yet has drawn something.
static s32 RunProgram( u_long **ot, s32 buf, place_t which, s32 part, s32 rows, s32 side, s32 anims )
{
    progRec_t   *rec;
    s32         i, zoom = kept.viewZoom;

    ClearTables( ot );
    viewZoom = anims || isFlying ? zoom : 0;        // the clouds over the world map go by it
    if ( !Backdrops_Begin( buf ) ) {
        return 1;
    }
    for ( rec = progRecs, i = 0; i < RECORDS; i++, rec++ ) {
        s32 isUnknown = places[i].prims == UNKNOWN, hasAnim;

        if ( rec->id == 0 ) {
            continue;
        }
        if ( isUnknown ) {
            ClearTables( spare );
        }
        hasAnim = Backdrops_Step( rec, places[i].prims == which ? ot : spare );
        if ( isUnknown ) {
            looks[0][i].count = 0;
            looking = &looks[0][i];
            LookAtTables( spare );
            if ( looking->count ) {
                return 0;
            }
        }
        if ( hasAnim && anims ) {
            s32 isOnGround = Backdrops_IsOnGround( rec );

            viewZoom = isOnGround && !isFlying ? 0 : zoom;
            quadLists[0].count = quadLists[1].count = 0;
            Gfx_SetView( gameState.player->layer->view );
            Backdrops_DrawAnim( rec, isOnGround );
            TakeQuads( buf, isOnGround ? 0 : anims, 0 );
            viewZoom = zoom;
            Gfx_SetView( gameState.player->layer->view );
        }
    }
    if ( isFlying && which == SCREEN ) {
        Backdrops_SkyOn( buf, side );
    } else if ( side != 0 ) {
        Backdrops_GoOn( buf, side );
    }
    TakeTables( ot, part, rows );
    return 1;
}

// With what comes to light on the way. Then it starts anew, once.
static void RunKnowing( u_long **ot, s32 buf, place_t which, const zoomPart_t *part, s32 x, s32 y, s32 side, s32 anims )
{
    s32 number = Zoomed_AddPart( part ), count = itemCount, words = wordCount, first = linkCounts[0], second = linkCounts[1], i;

    for ( i = 0; i < 2; i++ ) {
        s32 isDone;

        MoveCamera( x, y );
        isDone = RunProgram( ot, buf, which, number, y, side, anims );
        Again();
        if ( isDone ) {
            break;
        }
        itemCount = count;
        wordCount = words;
        linkCounts[0] = first;
        linkCounts[1] = second;
        Learn( buf, x, y );
    }
}

#define CELL_W          256             // what the camera of the original shows, less a margin for what stands at an edge
#define CELL_H          160

static void DrawEffects( u_long **ot, s32 buf )
{
    static s32  probed;
    s32         middleX = MIDDLE_X + gameSettings.screenX, middleY = MIDDLE_Y + gameSettings.screenY;
    s32         cols = ( view.x1 - view.x0 + CELL_W - 1 ) / CELL_W, rows = ( view.y1 - view.y0 + CELL_H - 1 ) / CELL_H, i, side;
    zoomPart_t  whole = { 1, 0, 0, -wideBy, 0, PICTURE_W + wideBy, PICTURE_H };
    zoomPart_t  screen = { 1, 0, skyDown, 0, 0, PICTURE_W, PICTURE_H };

    if ( fldMap.exec == NULL || !AnyRecord() || view.x0 >= view.x1 || view.y0 >= view.y1 ) {
        return;
    }
    RunKnowing( ot, buf, SCREEN, &screen, 0, 0, 0, Zoomed_AddPart( &whole ) );
    for ( side = -1; side <= 1 && wideBy > 0; side += 2 ) {
        if ( HasPrims( SCREEN ) ) {
            s32 aside = isFlying ? 0 : side * SIDE_BY;

            screen.x = aside;
            screen.x0 = side < 0 ? -wideBy : PICTURE_W;
            screen.x1 = side < 0 ? 0 : PICTURE_W + wideBy;
            Sides_SetStrip( aside );
            RunKnowing( ot, buf, SCREEN, &screen, aside, 0, side, 0 );
        }
    }
    if ( isFlying ) {                   // a camera that moves would not see the same: what the original's sees
        cols = rows = 1;
    }
    // Records that have not drawn anything yet may do so elsewhere: one cell in each frame shows it
    probed = ( probed + 1 ) % ( cols * rows );
    for ( i = 0; i < cols * rows; i++ ) {
        if ( HasPrims( GROUND ) || ( i == probed && HasPrims( UNKNOWN ) ) ) {
            s32         w = ( view.x1 - view.x0 + cols - 1 ) / cols, h = ( view.y1 - view.y0 + rows - 1 ) / rows;
            zoomPart_t  cell = { 0 };

            cell.x0 = view.x0 + i % cols * w;
            cell.y0 = view.y0 + i / cols * h;
            cell.x1 = cell.x0 + w;
            cell.y1 = cell.y0 + h;
            cell.x = isFlying ? 0 : cell.x0 + w / 2 - middleX;
            cell.y = isFlying ? 0 : cell.y0 + h / 2 - middleY;
            RunKnowing( ot, buf, GROUND, &cell, cell.x, cell.y, 0, 0 );
        }
    }
}

/* ===== The frame ===== */

#define LOW             19              // rows below the middle: there the game puts the text box at the head (Fld_ScrPlaceTextBox)

// The name of a place under the leader is as large as ever, and goes where the leader is now.
static void FollowLeader( void )
{
    const SVECTOR   *pos = &gameState.player->anim.pos;
    s32             x = MIDDLE_X + gameSettings.screenX + pos->vx, y = MIDDLE_Y + gameSettings.screenY + pos->vy;

    view.follows = placeNameSprts;
    view.followsSize = 2 * sizeof( placeNameSprts[0] );
    view.followsX = Down( ( x - view.left ) * view.by ) - wideBy - x;
    view.followsY = Down( ( y - view.top ) * view.by ) - y;
    Windows_LiftBox( view.by < 1 && pos->vy < LOW && ( y - view.top ) * view.by - gameSettings.screenY >= MIDDLE_Y + LOW, way.isFirst );
}

// There is no picture of the field in this frame. isBattle: nor of what came before one. While the field fades over into the battle its picture is still seen,
// and the battle's come with as many dots.
void Zoom_Reset( s32 isBattle )
{
    way.isLive = 0;
    placesMap = -1;
    if ( isBattle && Rush_IsLight() ) {
        zoomFiner = 0;
    }
}

s32 Zoom_Frame( u_long **ot, s32 buf )
{
    zoomPart_t  whole = { 0 };
    s32         i;

    isFlying = ( worldMode & WORLDF_FLYING ) != 0;
    if ( !FindZoom() ) {
        return 0;
    }
    FindView( worldMode && !isFlying ? by * projDist / ( projDist - viewZoom ) : by );
    SetWindow();
    FollowLeader();
    kept.viewZoom = viewZoom;
    for ( i = 0; i < TABLES; i++ ) {
        spare[i] = spareEntries[i];
    }
    spare[ROOT] = spareRoot;
    Sides_Keep();
    sidesRunning = 1;
    Again();
    ClearList();
    Zoomed_Begin( &view );
    whole.x0 = view.x0;
    whole.y0 = view.y0;
    whole.x1 = view.x1;
    whole.y1 = view.y1;
    Zoomed_AddPart( &whole );
    DrawLayers( buf );
    DrawFigures( ot, buf );
    DrawLeader( ot, buf );
    DrawEffects( ot, buf );
    Sides_PutBack();
    sidesRunning = 0;
    HandOverAll();
    Zoomed_End();
    Wide_SetScene( WIDE_FIELD, -wideBy, PICTURE_W + wideBy, 0, 0 );
    return 1;
}
