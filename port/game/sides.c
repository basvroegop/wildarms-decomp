// sides.c -- a wider picture: what lies beside the game's own 320 dots (port/psyq/wide.c puts it on the screen)
//
// Sides_Frame runs in every frame of the game between its work and its drawing (port/sys/before.S), and only with a wider
// picture. It says what kind of picture is coming. In a battle that is all.
//
// On the field the game draws the tiles, the figures and the effects that its camera sees, and no more. What lies beside
// that is drawn by the game's own functions as well, the same ones that main() calls next, with the camera moved to the left or
// to the right. They write what they always write: primitives, counts, the next picture of an animation. So the console's memory
// is kept before and put back afterwards, with the few variables outside of it that such a frame touches (the geometry unit,
// the random numbers), and no sound is made (sidesRunning). For the game it has not happened: it goes on from the same state as
// without the option.
//
// How far there is anything beside the picture. A map consists of rooms, and the game's camera stops at the edge of one. Beyond
// it lies nothing, or another room. The wider picture stops there too:
// - A room as wide as the picture or wider: the camera stands where the game's stands in the middle, but stops as soon as
//   its own edge meets the room's. So near an edge it does not follow the game's camera any more; the game's picture lies
//   "shift" dots further left then.
// - A narrower one stands still in the middle, with black beside it. Many are exactly as wide as the original picture: that
//   is all there is to see then.
// The world map has no edge: it goes round.
//
// From nearer or farther than the original's the field comes from zoom.c, all of it.
#include "common.h"
#include "main/main.h"
#include <inline_c.h>
#include "../psyq/wide.h"
#include "gte.h"
#include "sides.h"

// What such a drawing writes of the console's memory: the variables of the game and of the map's program, and the block of
// addresses between the two at the start. The rest is code, tables and the files of the map. port/tests/widescreen.py compares
// all of the memory.
#define VARIABLES       ( (void *)0x800C0000 )
#define VARIABLES_SIZE  0xA4000
#define SCRATCH         ( (void *)0x1F800000 )
#define SCRATCH_SIZE    0x400

#define SCREEN_ENTRIES  3               // of the last table: windows, text, fades. The other entries are of the field
#define ITEM_ICONS      900             // the resource of an animation that is an item's icon: it has no pictures
#define PLENTY          0x4000          // dots: farther than anything

extern int      wideBy, tallBy, sidesRunning;       // port/sys/stage.c
extern unsigned sidesTook;
extern unsigned Clock_Microseconds( void );
extern void     *Program_Memory( unsigned size );
extern unsigned randomSeed;                 // port/psyq/libc.c

// memcpy is the game's own here, which goes byte by byte. The sizes are multiples of 4.
static void Copy( void *to, const void *from, unsigned size )
{
#ifdef __wasm__
    __builtin_memcpy( to, from, size );         // one instruction there
#else
    unsigned words = size / 4;

    __asm__ volatile( "rep movsl" : "+D"( to ), "+S"( from ), "+c"( words ) : : "memory" );
#endif
}

/* ===== The console as it was ===== */

static struct {
    char        variables[VARIABLES_SIZE];
    mapIface_t  mapIface;
    char        scratch[SCRATCH_SIZE];
    gteState_t  gte;
    gteNotes_t  gteNotes;
    unsigned    randomSeed;
} *kept;

void Sides_Keep( void )
{
    if ( !kept ) {
        kept = Program_Memory( sizeof( *kept ) );
    }
    Copy( kept->variables, VARIABLES, VARIABLES_SIZE );
    kept->mapIface = mapIface;
    Copy( kept->scratch, SCRATCH, SCRATCH_SIZE );
    kept->gte = gte;
    kept->gteNotes = gteNotes;
    kept->randomSeed = randomSeed;
}

void Sides_PutBack( void )
{
    Copy( VARIABLES, kept->variables, VARIABLES_SIZE );
    mapIface = kept->mapIface;
    Copy( SCRATCH, kept->scratch, SCRATCH_SIZE );
    gte = kept->gte;
    gteNotes = kept->gteNotes;
    randomSeed = kept->randomSeed;
}

/* ===== The game's drawing with a moved camera ===== */

// There are two ways.
// FLAT: the camera itself stands SIDE_BY to the right or left. Everything is drawn where that camera sees it, and is put
// SIDE_BY further to the side on the screen. For rooms seen from straight above, nearly all of the field.
// DEEP: the world map, and views that are turned, moved or nearer, where a move of the camera is not one on the screen. The
// camera stays, so the figures and effects keep their places, which may lie beside the picture now. Only the tiles are taken from
// further on (TilesFrom), and put there in the view's own space.
typedef enum {
    FLAT,
    DEEP
} way_t;

static s32 rise;                        // so many rows of the field further down than the console's the picture begins

#define MASK_COLS       26              // of the tiles that a flight shows
#define MASK_ROWS       22

#define RISE_MOST       40              // rows: the strip, and what "Screen" may move the picture

static u8 flightMask[MASK_ROWS * MASK_COLS];

// Which tiles of the flight touch the columns from left to right - 1. The game has a list for its own picture.
static void MaskTiles( const fldLayer_t *rec, s32 left, s32 right )
{
    s32 row, col, k;

    for ( row = 0; row < gridRows && row < MASK_ROWS; row++ ) {
        for ( col = 0; col < drawCols && row * drawCols + col < MASK_ROWS * MASK_COLS; col++ ) {
            const DVECTOR   *p = &rec->gridXY[row * gridCols + col];
            s32             least = 0x7FFF, most = -0x8000;

            for ( k = 0; k < 4; k++ ) {
                s32 x = p[k / 2 * gridCols + k % 2].vx;

                least = x < least ? x : least;
                most = x > most ? x : most;
            }
            flightMask[row * drawCols + col] = most >= left && least < right;
        }
    }
    fldMap.flightMask = flightMask;
}

// The place in the game's picture where a point of a layer lies, both from the middle of the view. Gfx_SetView first.
static DVECTOR ProjectBoth( s32 x, s32 y )
{
    SVECTOR v;
    DVECTOR xy;

    v.vx = x;
    v.vy = y;
    v.vz = 0;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &xy );
    return xy;
}

static s32 Project( s32 x, s32 y )
{
    return ProjectBoth( x, y ).vx;
}

// DEEP: how far on the tiles of a strip are taken from, for the view that is set. The game draws viewW dots of them, which
// is wider than its picture when the view is nearer (at a place of the world map more than twice as wide). A strip that began
// SIDE_BY further on then would begin beside the picture's edge and leave a black bar. So it begins earlier: at the edge or
// within the game's picture, both at the top and at the bottom of a view that leans.
static s32 TilesFrom( s32 by )
{
    s32 step = by < 0 ? -16 : 16, inner = by < 0 ? viewW / 2 : -viewW / 2;
    s32 edge = by < 0 ? 0 : PICTURE_W, i;

    for ( i = ( ABS( by ) < viewW - 16 ? ABS( by ) : viewW - 16 ) / 16; i > 1; i-- ) {
        s32 top = Project( i * step + inner, -viewH / 2 ), bottom = Project( i * step + inner, viewH / 2 );

        if ( by < 0 ? top >= edge && bottom >= edge : top <= edge && bottom <= edge ) {
            break;
        }
    }
    return i * step;
}

// What Fld_UpdateLayers does for a layer that has to be drawn anew, without the steps of its brightness.
static void DrawLayer( fldLayer_t *rec, s32 i, s32 buf, way_t way, s32 by, s32 left, s32 right )
{
    u16     *cells = rec->cells;
    MATRIX  *m = &rec->view->matrix;
    s32     x = rec->scrollX, y = rec->scrollY;
    s32     first = ( scrollBounds[0] + rec->srcX ) / 16, column;

    if ( x < 0 ) {
        x = rec->cols * 16 + x % ( rec->cols * 16 );
    }
    if ( y < 0 ) {
        y = rec->rows * 16 + y % ( rec->rows * 16 );
    }
    Gfx_SetView( rec->view );
    if ( way == DEEP ) {
        by = TilesFrom( by );
    }
    x += by + rec->srcX;
    if ( worldMode ) {
        x &= FLD_WORLD_MASK;
    }
    column = x >> 4;
    if ( rec != gameState.player->layer && rec->wrapX > first ) {      // a layer that repeats: not the leader's
        column = ( column - first ) % ( rec->wrapX - first );
        column += column < 0 ? rec->wrapX : first;
    }
    if ( column < 0 ) {                     // left of the map: the column before its first is the last one of the row above
        column += rec->cols;
        rec->cells -= rec->cols;
    }
    rec->tileX = column;
    rec->tileY = ( y + rec->srcY ) >> 4;
    rec->fineX = x & 0xF;
    rec->fineY = ( rec->srcY + y ) & 0xF;
    rec->grid->dirty = 1;
    if ( way == DEEP ) {
        m->t[0] += m->m[0][0] * by >> 12;
        m->t[1] += m->m[1][0] * by >> 12;
        m->t[2] += m->m[2][0] * by >> 12;
        SetTransMatrix( m );
    }
    Fld_ProjectLayer( rec, i );
    layerQuadCounts[i][buf] = 0;
    layerTileCounts[i][buf] = 0;
    layerUpperCounts[i][buf] = 0;
    layerGlowCounts[i][buf] = 0;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            MaskTiles( rec, left, right );
        }
        Fld_DrawWorldLayer( rec, buf, i );
    } else if ( areaGlow ) {
        Fld_DrawLayerGlow( rec, buf, i );
    } else {
        Fld_DrawLayer( rec, buf, i );
    }
    if ( tallBy ) {
        Strips_DrawLayer( rec, i, buf, rise );
    }
    layerTileStarts[i + 1][buf] = layerTileCounts[i][buf];
    layerUpperStarts[i + 1][buf] = layerUpperCounts[i][buf];
    layerGlowStarts[i + 1][buf] = layerGlowCounts[i][buf];
    quadLists[i].count = layerQuadCounts[i][buf];
    rec->cells = cells;
}

static void DrawLayers( s32 buf, way_t way, s32 by, s32 left, s32 right )
{
    fldLayer_t  *rec;
    s32         i;

    for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->bright == 0 || ( rec->flags & LAYERF_DRAWN ) != LAYERF_DRAWN || ( rec->flags & LAYERF_WINDOWS ) ) {
            quadLists[i].count = layerQuadCounts[i][buf] = 0;
        } else {
            DrawLayer( rec, i, buf, way, by, left, right );
        }
    }
}

s32 Sides_Wrapped( s32 x )             // a way over the world, the shorter one round
{
    x &= FLD_WORLD_MASK;
    return x > FLD_WORLD_MASK / 2 ? x - FLD_WORLD_MASK - 1 : x;
}

// Whether the view has left the leader, as a script does that shows the world from above. On foot the game draws the figures of the
// world within 192 dots of the leader, wherever the view is. So in such a scene ships and the like are not there on the console
// either, and in a strip they would end where the game's picture begins.
s32 Sides_ViewIsAway( void )
{
    const fldLayer_t    *layer = gameState.player->layer;

    return ABS( Sides_Wrapped( gameState.leader->body.x - viewW / 2 - layer->scrollX ) ) > 16
           || ABS( Sides_Wrapped( gameState.leader->body.z - viewH / 2 - 16 - layer->scrollY ) ) > 16;
}

// Whether a figure of a room may reach into the picture's rows. The game leaves one out as soon as its place is 32 dots above the
// view (Fld_UpdateActors), but the crown of a tree is one too, and reaches farther down than that.
static s32 IsNear( const fldActor_t *actor )
{
    return actor->anim.pos.vy > -208 && actor->anim.pos.vy < 240;
}

// The figures' places on the screen and whether they can be seen, as Fld_UpdateActors and Fld_RunPlayer have worked them out for
// the game's camera. extra: how much farther to the sides than on the console they are seen.
static void PlaceFigures( s32 by, s32 extra )
{
    fldActor_t  *actor;
    s32         i, in, x, z;
    s32         onFoot = worldMode && !( worldMode & WORLDF_FLYING );
    s32         far = onFoot && Sides_ViewIsAway() ? 192 : viewW / 2 + 64 + extra;    // from the leader, or from the middle

    for ( i = 0, actor = fldActors; i < actorCount; i++, actor++ ) {
        if ( !( actor->body.flags & BODYF_SHOWN ) || ( actor->body.flags & BODYF_UNDER_AREA ) ) {
            continue;
        }
        x = actor->body.x - actor->layer->scrollX;
        if ( onFoot ) {
            x = Sides_Wrapped( x );
            in = ABS( Sides_Wrapped( actor->body.z - gameState.leader->body.z ) ) < 152
                 && ABS( Sides_Wrapped( actor->body.x - gameState.leader->body.x ) ) < far;
        } else if ( worldMode ) {
            x = Sides_Wrapped( x );
            z = ( ( actor->body.z - actor->layer->scrollY ) & FLD_WORLD_MASK ) - viewH / 2;
            in = z > cullTop - 32 && z < cullBottom + 16;
        } else {
            in = IsNear( actor );
        }
        x -= viewW / 2;
        actor->anim.pos.vx = x * ( actor->anim.flags & 0x2 || !worldMode ? scaleX : 1 );
        actor->anim.flags &= 0x3FFF & ~( 0x2000 | 0x800 );
        actor->body.flags &= ~BODYF_DRAWN;
        if ( in && ( onFoot || ABS( x ) < far ) ) {
            actor->anim.flags |= 0x2000;
            actor->body.flags |= BODYF_IN_VIEW;
            if ( ( actor->layer->tiles[Fld_GetActorTile( actor )].upper & 0x6000 ) == 0x6000 ) {
                actor->anim.flags |= 0x800;
            }
        }
    }
    cullLeft -= extra;                      // for the effects
    cullRight += extra;
    gameState.player->anim.pos.vx -= by * ( gameState.player->anim.flags & 0x2 ? scaleX : 1 );
    leaderShadow.pos.vx -= by * scaleX;
    liftShadow.pos.vx -= by * scaleX;
}

// Before every Fld_RunAnim of a strip (port/sys/before.S). An animation that has never been drawn stands before its first picture
// (frame -1), and the first drawing takes it there. But while a menu is open the game holds the animations (it adds one to
// "hold"), and Fld_RunAnim draws the picture they stand at: here number -1, whatever lies before the list, with any number of parts,
// which then overwrite the memory behind quadLists. On the console a figure is drawn as soon as it is seen, and no new one can
// come into view behind a menu. Beside its picture there are such figures.
void Sides_FirstPicture( fldAnim_t *anim )
{
    if ( anim->frame < 0 && anim->hold != 0 && anim->entry >= 0 && anim->resId != ITEM_ICONS ) {
        anim->frame = 0;
        anim->hold += anim->frames[anim->entries[anim->entry].first].hold;
    }
}

static s32 stripAt;                     // the strip's primitives lie this much further to the left than on the screen

void Sides_SetStrip( s32 at )
{
    stripAt = at;
}

s32 Sides_Edge( s32 side )
{
    return ( side > 0 ? PICTURE_W : 0 ) - stripAt;
}

// The effects of the map's program. Some lie on the ground, others on the screen, and only the program knows which. So it runs
// with a camera that has moved in every respect: the ground under it, the view it looks through, and the screen.
static void DrawEffects( u_long **ot, s32 buf, way_t way, s32 by )
{
    view_t  *view = gameState.player->layer->view;
    view_t  usual = *view;
    MATRIX  *m = &view->matrix;
    s32     i;

    stripAt = way == FLAT ? by : 0;
    if ( way == DEEP ) {
        for ( i = 0; i < fldLayerCount; i++ ) {
            fldLayers[i].scrollX += by;
        }
        Gfx_SetView( view );
        view->trans.vx += m->m[0][0] * by >> 12;
        view->trans.vy += m->m[1][0] * by >> 12;
        view->trans.vz += m->m[2][0] * by >> 12;
        gameSettings.screenX += by;
    }
    Backdrops_Run( ot, buf, by, way == DEEP ? &usual.trans : NULL );
    if ( way == DEEP ) {
        gameSettings.screenX -= by;
        *view = usual;
        Gfx_SetView( view );
    }
}

#define SHAKE_MOST      4               // dots, of a view that a script shakes

// The columns from left to right - 1 of the picture.
static void DrawSide( u_long **ot, s32 buf, way_t way, s32 by, s32 left, s32 right )
{
    s32 i;

    if ( viewMotion.shakeX.half.step != 0 ) {
        // the shaken tiles leave a black column or two at the edge of the console's picture. The strip goes on under them
        left -= by > 0 ? SHAKE_MOST : 0;
        right += by < 0 ? SHAKE_MOST : 0;
    }

    sidesRunning = 1;
    windowsOn = 0;
    DrawLayers( buf, way, by, left, right );
    if ( way == FLAT ) {
        for ( i = 0; i < fldLayerCount; i++ ) {
            fldLayers[i].scrollX += by;
        }
        PlaceFigures( by, 0 );
    } else {
        PlaceFigures( 0, wideBy );
    }
    for ( i = 0; i < 4; i++ ) {
        if ( otMask & ( 1 << i ) ) {
            ClearOTagR( ot[i], 0x200 );
        }
    }
    ClearOTagR( ot[4], 10 );
    Gfx_SetView( &fldView );
    Fld_AddLayers( ot, buf );
    Strips_Link( ot, 0 );
    Fld_RunDrawActors( ot[1], buf );
    Fld_Frame( ot, buf );
    DrawEffects( ot, buf, way, by );
    Fld_AddQuadLists( ot, buf );
    ClearOTagR( ot[4], SCREEN_ENTRIES );    // what lies on the screen comes with the game's own picture
    for ( i = 0; i < 4; i++ ) {
        if ( otMask & ( 1 << i ) ) {
            AddPrims( ot[4] + 6 - i, ot[i] + 0x1FF, ot[i] );
        }
    }
    Wide_AddSide( ot[4] + 9, way == FLAT ? by : 0, left, right );
    Sides_PutBack();
    sidesRunning = 0;
}

/* ===== The frame ===== */

static s32 AnyLayer( void )
{
    s32 i;

    for ( i = 0; i < fldLayerCount; i++ ) {
        if ( fldLayers[i].bright != 0 && ( fldLayers[i].flags & LAYERF_DRAWN ) == LAYERF_DRAWN ) {
            return 1;
        }
    }
    return 0;
}

static s32 Clamp( s32 x, s32 least, s32 most )
{
    return x < least ? least : x > most ? most : x;
}

// The column of the screen where a column of the room lies (both from the left edge of the console's picture).
static s32 OnScreen( s32 x, way_t way )
{
    return way == FLAT || ABS( x ) == PLENTY ? x : Project( x - viewW / 2, 0 );
}

// How many rows of the field the picture begins further down than the console's 240, so that it stays within the room: near its upper and
// lower end. The console shows the rows from the ninth on, so there the picture may lie eight rows off.
static s32 RiseFor( way_t way )
{
    s32 scroll = gameState.player->layer->scrollY, first, end;

    first = scrollBounds[1] - scroll - viewH / 2;
    end = scrollBounds[3] - scroll - viewH / 2;
    if ( way == DEEP ) {
        first = ProjectBoth( 0, first ).vy;
        end = ProjectBoth( 0, end ).vy;
    } else {
        first += gameSettings.screenY + SCREEN_CENTRE_Y;
        end += gameSettings.screenY + SCREEN_CENTRE_Y;
    }
    if ( end - first < PICTURE_H ) {
        return 0;
    }
    return Clamp( Clamp( 0, first, end - PICTURE_H ), -RISE_MOST, RISE_MOST );
}

// The rows of tiles above and below the game's own picture.
static void DrawStrips( s32 buf )
{
    fldLayer_t  *rec;
    s32         i;

    for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->bright != 0 && ( rec->flags & LAYERF_DRAWN ) == LAYERF_DRAWN && !( rec->flags & LAYERF_WINDOWS ) ) {
            Gfx_SetView( rec->view );
            Strips_DrawLayer( rec, i, buf, rise );
        }
    }
    Sides_PutBack();
}

// The figures that the game leaves out of its picture although they reach into it, or into the strips round it. They stand at the
// picture they had when they were left out.
static void DrawMissed( u_long **ot, s32 buf )
{
    fldActor_t  *actor;
    s32         i, missed = 0;

    for ( i = 0, actor = fldActors; i < actorCount; i++, actor++ ) {
        if ( !( actor->body.flags & BODYF_SHOWN ) || ( actor->body.flags & BODYF_UNDER_AREA ) ) {
            continue;
        }
        if ( !( actor->body.flags & BODYF_IN_VIEW ) && IsNear( actor ) && ABS( actor->anim.pos.vx ) < viewW / 2 + 64 ) {
            missed++;
            actor->anim.flags = ( actor->anim.flags & 0x3FFF & ~0x800 ) | 0x2000;
            if ( ( actor->layer->tiles[Fld_GetActorTile( actor )].upper & 0x6000 ) == 0x6000 ) {
                actor->anim.flags |= 0x800;
            }
            actor->body.flags |= BODYF_IN_VIEW;
        } else {
            actor->body.flags &= ~BODYF_DRAWN;
        }
    }
    if ( missed ) {
        sidesRunning = 1;
        windowsOn = 0;
        quadLists[0].count = quadLists[1].count = 0;
        Fld_RunDrawActors( ot[1], buf );
        for ( i = 0; i < fldLayerCount; i++ ) {
            if ( !( fldLayers[i].flags & LAYERF_WINDOWS ) ) {
                Strips_TakeQuads( i, buf );
            }
        }
        sidesRunning = 0;
    }
    Sides_PutBack();
}

// A script can leave a window of the field, round the leader (viewClip): a small one in the dark, or one that grows until all is
// seen, as after a night at an inn. The game's grows to the 320 dots of its picture and is taken away then. This picture is
// wider, so from WINDOW_USUAL dots on the window grows faster here, and at 320 it has reached the edges.
#define WINDOW_USUAL    160

static void WindowOf( s32 left, s32 right, s32 shift, s32 *from, s32 *to )
{
    s32 middle = gameSettings.screenX + gameState.player->anim.pos.vx + gameSettings.screenW / 2 - shift, w = viewClip.w, more;

    if ( viewClip.state != VIEWCLIP_HELD ) {        // the step that Gfx_RunFades takes before the window is drawn
        STEP_DOWN( w, viewClip.wTo, viewClip.step );
        STEP_UP( w, viewClip.wTo, viewClip.step );
    }
    more = Clamp( w - WINDOW_USUAL, 0, PICTURE_W - WINDOW_USUAL );
    *from = middle - w / 2;
    *to = *from + w;
    *from += ( left - *from ) * more / ( PICTURE_W - WINDOW_USUAL );
    *to += ( right - *to ) * more / ( PICTURE_W - WINDOW_USUAL );
}

// A view that moves away, as when the party falls asleep at an inn, no longer fills the game's picture: its tiles end within it, with
// black round them. The sides have to begin there and not at the edge of the picture. from, to: the game's own tiles.
static void TilesInView( s32 *from, s32 *to )
{
    s32 x = viewW / 2, y = viewH / 2, top, bottom;

    top = Project( -x, -y );
    bottom = Project( -x, y );
    *from = Clamp( top > bottom ? top : bottom, 0, PICTURE_W / 2 );
    top = Project( x, -y );
    bottom = Project( x, y );
    *to = Clamp( top < bottom ? top : bottom, PICTURE_W / 2, PICTURE_W );
}

static void DrawField( u_long **ot, s32 buf )
{
    way_t   way = worldMode || Gfx_IsViewMoved( &fldView ) || viewZoom != 0 ? DEEP : FLAT;
    s32     scroll = gameState.player->layer->scrollX;
    s32     width = PICTURE_W + 2 * wideBy;
    s32     roomLeft = -PLENTY, roomRight = PLENTY;     // columns of the screen
    s32     shift = 0, left, right, seenFrom, seenTo;
    s32     from = 0, to = PICTURE_W;           // what the game draws of its own picture

    Sides_Keep();
    if ( !worldMode && scrollBounds[2] - scrollBounds[0] <= PICTURE_W ) {
        roomLeft = 0;                   // also when the view comes nearer, as it does on the way out
        roomRight = PICTURE_W;
    } else if ( !worldMode ) {
        Gfx_SetView( &fldView );
        roomLeft = OnScreen( scrollBounds[0] - scroll, way );
        roomRight = OnScreen( scrollBounds[2] - scroll, way );
        if ( way == DEEP ) {
            TilesInView( &from, &to );
        }
        if ( roomRight - roomLeft >= width ) {
            shift = Clamp( -wideBy, roomLeft, roomRight - width ) + wideBy;
        } else {
            shift = roomLeft - ( width - ( roomRight - roomLeft ) ) / 2 + wideBy;
        }
        shift = Clamp( shift, -wideBy, wideBy );
        Sides_PutBack();
    }
    left = Clamp( roomLeft - shift, -wideBy, -shift );
    right = Clamp( roomRight - shift, PICTURE_W - shift, PICTURE_W + wideBy );
    rise = 0;
    if ( tallBy && !worldMode ) {
        Gfx_SetView( &fldView );
        rise = RiseFor( way );
        Sides_PutBack();
    }
    Wide_SetScene( WIDE_FIELD, left, right, shift, rise );
    seenFrom = left;
    seenTo = right;
    if ( viewClip.state != VIEWCLIP_OFF ) {
        WindowOf( left, right, shift, &seenFrom, &seenTo );
        Wide_SetWindow( seenFrom, seenTo );
    }
    from -= shift;
    to -= shift;
    if ( left < -shift && seenFrom < from ) {
        DrawSide( ot, buf, way, -SIDE_BY, left, from );
    }
    if ( right > PICTURE_W - shift && seenTo > to ) {
        DrawSide( ot, buf, way, SIDE_BY, to, right );
    }
    if ( !worldMode ) {
        DrawMissed( ot, buf );
    }
    if ( tallBy ) {
        DrawStrips( buf );
    }
    Strips_Link( ot, 1 );               // last, for putting the game's memory back would take them out of its list
}

// ot, buf: as main() is about to give them to Fld_AddLayers.
void Sides_Frame( u_long **ot, s32 buf )
{
    unsigned    start = Clock_Microseconds();

    Wide_SetScreenList( rootOts[buf], SCREEN_ENTRIES );
    if ( runFlags & RUNF_BATTLE ) {
        if ( btlLoadState == -1 ) {
            Wide_SetScene( WIDE_BATTLE, -PLENTY, PLENTY, 0, 0 );
        }
        Zoom_Reset( btlLoadState == -1 );
    } else if ( !AnyLayer() ) {
        Zoom_Reset( 0 );
    } else if ( !Zoom_Frame( ot, buf ) ) {
        DrawField( ot, buf );
    }
    sidesTook = Clock_Microseconds() - start;
}
