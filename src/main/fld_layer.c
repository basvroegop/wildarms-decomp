// fld_layer.c -- the GTE view and the layers of the field: their colours, the rectangle of the map
// they show, their set-up; drawing their tiles, their grid, the two windows, the layers' frame
// (Fld_UpdateLayers), and the view's motion
// Starts at file offset 0x15A54 of WILDARMS.EXE; lane 135 cut sys_res.c and sys_pad.c from the
// start of this file (formerly 13CAC.c), fld_anim.c and gfx_fade.c from its end, all at group
// boundaries. The view and the set-up were a file of their own (fld_layerinit.c) from lane 135 to
// lane 142: EU's object layout has the commons of the two in one run, see reports/units.md,
// section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <libapi.h>
#include <inline_c.h>

// .sbss commons: defined here, so this unit reaches them through $gp
s16 scrollBounds[4];
s16 currentRect;
u8  fldLayerCount;
u8  bgB;
u8  layerTileSize;
u8  bgG;
u8  bgR;

/* ===== The view ===== */

/*
================
Gfx_ResetView

Resets the view: no turn, translation (0, 0, 0x200), scale 1.0; then, unless RUNF_BATTLE
is set, takes flightView[0]/[1] while worldMode bit 7 is set, and flags every fldLayers
record (bits 0-1)
================
*/
void Gfx_ResetView( view_t *view )
{
    fldLayer_t      *rec;
    s32             i;

    rec = fldLayers;
    view->trans.vz = 0x200;
    view->scale.vx = 0x1000;
    view->scale.vy = 0x1000;
    view->scale.vz = 0x1000;
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
    view->trans.vx = view->trans.vy = 0;
    if ( runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( worldMode & WORLDF_FLYING ) {
        view->rot.vx = flightView[0] / 2;
        view->trans.vz = flightView[1] / 2 + 184;
    }
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        rec->flags |= LAYERF_DIRTY;
#ifdef PORT
        // PORT: before the first map is up the layers have no grid; the console lets the store go to
        // address 0
        if ( rec->grid == NULL ) {
            continue;
        }
#endif
        rec->grid->dirty = 1;
    }
}

/*
================
Gfx_TurnView

Turns the view: adds to its rotation
================
*/
void Gfx_TurnView( view_t *view, s32 x, s32 y, s32 z )
{
    view->rot.vx += x;
    view->rot.vy += y;
    view->rot.vz += z;
}

/*
================
Gfx_ResetViewTurn

Resets the view's rotation (see Gfx_IsViewMoved)
================
*/
void Gfx_ResetViewTurn( view_t *view )
{
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
}

/*
================
Gfx_MoveView

Moves the view: adds to its translation
================
*/
void Gfx_MoveView( view_t *view, s32 x, s32 y, s32 z )
{
    view->trans.vx += x;
    view->trans.vy += y;
    view->trans.vz += z;
}

/*
================
Gfx_ResetViewMove

Resets the view's translation (see Gfx_IsViewMoved)
================
*/
void Gfx_ResetViewMove( view_t *view )
{
    view->trans.vx = view->trans.vy = 0;
    view->trans.vz = 0x200;
}

/*
================
Gfx_IsViewMoved

Returns 1 when the view is turned or moved from its reset state (Gfx_ResetViewTurn,
Gfx_ResetViewMove)
================
*/
s32 Gfx_IsViewMoved( view_t *view )
{
    s32 ret = 0;

    if ( ( view->rot.vx | view->rot.vy | view->rot.vz | view->trans.vx | view->trans.vy )
         || view->trans.vz != 0x200 ) {
        ret = 1;
    }
    return ret;
}

/* ===== The layers: colours, rectangles and set-up ===== */

/*
================
Fld_ShowLayers

Low nibble of flags: sets bit 30 of the fldLayers records, else clears it; high nibble: the
same for RUNF_FIELD_HELD of runFlags
================
*/
void Fld_ShowLayers( s32 flags )
{
    fldLayer_t      *rec;
    s32             i;
    s32             lo;
    s32             hi;

    lo = flags & 0xF;
    hi = flags & 0xF0;
    rec = fldLayers;
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( lo ) {
            rec->flags |= LAYERF_SHOWN;
        } else {
            rec->flags &= ~LAYERF_SHOWN;
        }
    }
    if ( hi ) {
        runFlags |= RUNF_FIELD_HELD;
    } else {
        runFlags &= ~RUNF_FIELD_HELD;
    }
}

/*
================
Fld_SetBgColour

Sets the colour Gfx_SetClearColour is given and keeps it; r < 0 sets the kept colour again
================
*/
void Fld_SetBgColour( s32 r, s32 g, s32 b )
{
    if ( r < 0 ) {
        Gfx_SetClearColour( bgR, bgG, bgB );
    } else {
        Gfx_SetClearColour( bgR = r, bgG = g, bgB = b );
    }
}

/*
================
Fld_ResetWindows

Puts the two fldWindows windows back at their screen places: x 8 and 212, y 16
================
*/
void Fld_ResetWindows( void )
{
    fldWindow_t   *rec;
    s32             i;

    for ( i = 0; i < 2; i++ ) {
        rec = &fldWindows[i];
        if ( i != 0 ) {
            rec->x = 212;
        } else {
            rec->x = 8;
        }
        rec->y = 16;
    }
}

/*
================
Fld_RedrawLayers

Ors flags into every fldLayers record whose bit 31 is set and sets the word its grid points
at; a record with bit 16 or 17 set also gets Fld_RedrawWindows
================
*/
void Fld_RedrawLayers( s32 flags )
{
    fldLayer_t      *rec;
    s32             i;

    rec = fldLayers;
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->flags & LAYERF_ACTIVE ) {
            rec->flags |= flags;
            rec->grid->dirty = 1;
            if ( rec->flags & LAYERF_WINDOWS ) {
                Fld_RedrawWindows( rec );
            }
        }
    }
}

/*
================
Fld_FindRect

Returns 1 + the index of the first of the 64 fldMap.rects rectangles that holds (x, z) in
its first or (setup bits 4-7) second tile rectangle, or 0; bounds, if not NULL, gets the first
rectangle of the last one tested, in 16ths of a tile. The second rectangle has the first's size
at tile (partX, partZ)
================
*/
s32 Fld_FindRect( s32 x, s32 z, s16 *bounds )
{
    s32             found;
    s32             i;
    s32             tx0;
    s32             tz0;
    s32             tx1;
    s32             tz1;
    s32             x0;
    s32             z0;
    s32             x1;
    s32             z1;
    s32             tx2;
    s32             tz2;
    s32             x2;
    s32             z2;
    s32             x3;
    s32             z3;

    found = 0;
    for ( i = 0; i < 64 && !found; i++ ) {
        tx0 = Fld_GetRect( i )->x0;
        tz0 = Fld_GetRect( i )->z0;
        tx1 = Fld_GetRect( i )->x1;
        tz1 = Fld_GetRect( i )->z1;
        x0 = tx0 * 16;
        z0 = tz0 * 16;
        if ( tx1 & 0xF000 ) {
            x1 = ( ( tx1 & 0xFFF ) + tx0 ) * 16;
        } else {
            x1 = tx1 * 16;
        }
        if ( tz1 & 0xF000 ) {
            z1 = ( ( tz1 & 0xFFF ) + tz0 ) * 16;
        } else {
            z1 = tz1 * 16;
        }
        if ( x >= x0 && x < x1 && z >= z0 && z < z1 ) {
            found = i + 1;
        } else if ( Fld_GetRect( i )->setup & 0xF0 ) {
            tx2 = Fld_GetRect( i )->partX;
            tz2 = Fld_GetRect( i )->partZ;
            x2 = tx2 * 16;
            z2 = tz2 * 16;
            if ( tx1 & 0xF000 ) {
                x3 = ( ( tx1 & 0xFFF ) + tx2 ) * 16;
            } else {
                x3 = ( tx1 - tx0 + tx2 ) * 16;
            }
            if ( tz1 & 0xF000 ) {
                z3 = ( ( tz1 & 0xFFF ) + tz2 ) * 16;
            } else {
                z3 = ( tz1 - tz0 + tz2 ) * 16;
            }
            if ( x >= x2 && x < x3 && z >= z2 && z < z3 ) {
                found = i + 1;
            }
        }
    }
    if ( bounds != NULL ) {
        bounds[0] = x0;
        bounds[1] = z0;
        bounds[2] = x1;
        bounds[3] = z1;
    }
    return found;
}

/*
================
Fld_EnterRect

Finds the fldMap.rects rectangle at (x, z) (Fld_FindRect) and keeps its bounds in
scrollBounds, widened to at least viewW x viewH; sets up its setup nibbles
(Fld_CallMapProgram, nextOtMask) and returns its index (-1 for none, which still reads record -1)
================
*/
s32 Fld_EnterRect( s32 x, s32 z )
{
    s32 found;
    s32 i;

    found = Fld_FindRect( x, z, scrollBounds );
    if ( found ) {
        if ( scrollBounds[2] < scrollBounds[0] + viewW ) {
            scrollBounds[2] = scrollBounds[0] + viewW;
        }
        if ( scrollBounds[3] < scrollBounds[1] + viewH ) {
            scrollBounds[3] = scrollBounds[1] + viewH;
        }
    }
    i = found - 1;
    Fld_CallMapProgram( ( Fld_GetRect( i )->setup >> 8 ) & 0xF );
    nextOtMask = Fld_GetRect( i )->setup >> 12;
    if ( nextOtMask == 0 ) {
        nextOtMask = 15;
    }
    return i;
}

/*
================
Fld_SetupLayer

Sets up layer record rec from rectangle i of fldMap.rects: the layer's nibble of setup
(none: only the 0x30000 flags stay), the offset of the second part for layer 1, the colour
(Fld_SetBgColour) and the colour fade of rectangle currentRect
================
*/
void Fld_SetupLayer( fldLayer_t *rec, s32 layer, s32 i )
{
    mapRect_t   *cur;
    u16             c;

    if ( ( Fld_GetRect( i )->setup >> ( layer * 4 ) ) & 0xF ) {
        rec->flags = LAYERF_DRAWN | LAYERF_DIRTY_ALL;
        rec->otPair = ( ( Fld_GetRect( i )->setup >> ( layer * 4 ) ) & 0xF ) - 1;
        rec->grid->dirty = 1;
    } else {
        rec->otPair = 1;
        rec->flags &= LAYERF_WINDOWS;
        rec->grid->dirty = 1;
        if ( rec->flags & LAYERF_WINDOWS ) {
            rec->flags |= LAYERF_DRAWN;
        } else {
            rec->flags &= ~LAYERF_DRAWN;
        }
    }
    if ( layer ) {
        rec->srcX = ( Fld_GetRect( i )->partX - Fld_GetRect( i )->x0 ) * 16;
        rec->srcY = ( Fld_GetRect( i )->partZ - Fld_GetRect( i )->z0 ) * 16;
    } else {
        rec->srcX = 0;
        rec->srcY = 0;
    }
    c = Fld_GetRect( i )->bgColour;
    Fld_SetBgColour( ( c >> 7 ) & 0xF8, ( c >> 2 ) & 0xF8, ( c & 0x1F ) << 3 );
    mapTint.on = 0;
    mapTint.frames = 0;
    mapTint.step = 0;
    cur = Fld_GetRect( currentRect );
    mapTint.r = mapTint.rTo = cur->tintR;
    mapTint.g = mapTint.gTo = cur->tintG;
    mapTint.b = mapTint.bTo = cur->tintB;
    if ( !worldMode ) {
        Fld_RefreshEncounters();
        Fld_FindEncounters();
    }
}

/*
================
Fld_PlaceLayer

Places layer record rec over the view's place (gameState.leader) from rectangle currentRect:
its scroll shift parallax (the other layers scroll by it against the rectangle's bounds
scrollBounds) and the start tiles wrapX/wrapY of its parts
================
*/
void Fld_PlaceLayer( fldLayer_t *rec )
{
    s32 shift;
    s32 dx;
    s32 dy;
    u8  n;
    s16 tx;
    s16 tz;

    rec->parallax = Fld_GetRect( currentRect )->parallax;
    rec->unk_50 = Fld_GetRect( currentRect )->unk_F;
    rec->driftX = Fld_GetRect( currentRect )->driftX;
    rec->driftY = Fld_GetRect( currentRect )->driftY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            rec->scrollX = ( gameState.leader->body.x - viewW / 2 ) & FLD_WORLD_MASK;
            rec->scrollY = ( gameState.leader->body.z - viewH / 2 - 80 ) & FLD_WORLD_MASK;
        } else {
            rec->scrollX = ( gameState.leader->body.x - viewW / 2 ) & FLD_WORLD_MASK;
            rec->scrollY = ( gameState.leader->body.z - viewH / 2 - 16 ) & FLD_WORLD_MASK;
        }
    } else {
        rec->scrollX = gameState.leader->body.x - viewW / 2;
        rec->scrollY = gameState.leader->body.z - viewH / 2 - 16;
        if ( rec != gameState.player->layer ) {
            shift = rec->parallax >= 0 ? rec->parallax : -rec->parallax;
            if ( rec->parallax >= 0 ) {
                dx = rec->scrollX < scrollBounds[0]
                     ? 0 : ( rec->scrollX - scrollBounds[0] ) << shift;
                dy = rec->scrollY < scrollBounds[1]
                     ? 0 : ( rec->scrollY - scrollBounds[1] ) << shift;
            } else {
                dx = rec->scrollX < scrollBounds[0]
                     ? 0 : ( rec->scrollX - scrollBounds[0] ) >> shift;
                dy = rec->scrollY < scrollBounds[1]
                     ? 0 : ( rec->scrollY - scrollBounds[1] ) >> shift;
            }
            rec->scrollX = scrollBounds[0] + dx;
            rec->scrollY = scrollBounds[1] + dy;
        }
    }
    n = Fld_GetRect( currentRect )->wrapX;
    if ( n ) {
        tx = n + ( scrollBounds[0] + rec->srcX ) / 16;
    } else {
        tx = 0;
    }
    rec->wrapX = tx;
    n = Fld_GetRect( currentRect )->wrapY;
    tz = 0;
    if ( n ) {
        tz = n + ( scrollBounds[1] + rec->srcY ) / 16;
    }
    rec->wrapY = tz;
    rec->accX = 0;
    rec->accY = 0;
}

/*
================
Fld_InitLayerPrims

Sets up both layers of fldLayers: their grid points (layerGrids) and screen points
(layerPoints), the start offsets and counts of their primitive pools, and the textured quads of
the three pools per frame buffer (the second semi-transparent)
================
*/
void Fld_InitLayerPrims( void )
{
    s32 i;
    fldLayer_t *rec;
    POLY_FT4 *prim;
    u8 *flag;
    s32 buf;
    s32 j;

    for ( i = 0, rec = fldLayers; i < 2; i++, rec++ ) {
        rec->flags |= LAYERF_DIRTY_ALL;
        rec->grid = &layerGrids[i];
        rec->gridXY = layerPoints[i];
        rec->grid->dirty = 1;
        layerTileStarts[i][0] = layerTileStarts[i][1] = 0;
        layerGlowStarts[i][0] = layerGlowStarts[i][1] = 0;
        layerUpperStarts[i][0] = layerUpperStarts[i][1] = 0;
        layerTileCounts[i][0] = layerTileCounts[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = layerTilePrims[buf][i];
            flag = layerTileFlags[buf][i];
            for ( j = 0; j < 315; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 0 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
        layerGlowCounts[i][0] = layerGlowCounts[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = layerGlowPrims[buf][i];
            flag = layerGlowFlags[buf][i];
            for ( j = 0; j < 315; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 1 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
        layerUpperCounts[i][0] = layerUpperCounts[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = layerUpperPrims[buf][i];
            flag = layerUpperFlags[buf][i];
            for ( j = 0; j < 196; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 0 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
    }
}

/*
================
Fld_LoadLayers

Sets up the fldLayers records (one while worldMode is set, else two) on the view fldView
and resources -7, 202 and 203
================
*/
void Fld_LoadLayers( void )
{
    fldLayer_t      *rec;
    u16             *res7;
    u16             *res202;
    void            *res203;
    s32             i;

    res7 = Sys_GetResource( -7 );
    res202 = Sys_GetResource( 202 );
    res203 = Sys_GetResource( 203 );
    fldLayerCount = worldMode ? 1 : 2;
    rec = fldLayers;
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        rec->view = &fldView;
        Gfx_ResetView( &fldView );
        rec->tileCount = res202[0];
        rec->cells = res7 + 2;
        rec->tiles = (fldTile_t *)( res202 + 2 );
        rec->attrs = res203;
        rec->cols = res7[0];
        rec->rows = res7[1];
    }
}

/*
================
Fld_InitLayers

Resets the view's motion and shake and sets up the map's layers: each of the fldLayerCount records
of fldLayers is cleared and filled for the rectangle the party leader stands in, with the two
windows of fldWindows (their outlines and fills) and the quads of its layerBorders record; the
records past fldLayerCount are cleared
================
*/
void Fld_InitLayers( void )
{
    fldLayer_t      *rec;
    fldWindow_t   *win;
    lineF5_t        *line;
    POLY_F4         *poly;
    s32             i;
    s32             j;
    s32             k;

    rec = fldLayers;
    viewMotion.shakeX.half.step = viewMotion.shakeX.half.start = 0;
    viewMotion.shakeY.half.step = viewMotion.shakeY.half.start = 0;
    viewMotion.move.vx = viewMotion.move.vy = viewMotion.move.vz = 0;
    viewMotion.turn.vx = viewMotion.turn.vy = viewMotion.turn.vz = 0;
    areaGlow = 0;
    nextArea = currentArea = -1;
    currentRect = Fld_EnterRect( gameState.leader->body.x, gameState.leader->body.z );
    Fld_InitLayerPrims();
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        rec->flags = 0;
        Fld_SetupLayer( rec, i, currentRect );
        Fld_PlaceLayer( rec );
        for ( j = 0; j < 2; j++ ) {
            win = &fldWindows[j];
            if ( j != 0 ) {
                win->tileX = 0x19;
            } else {
                win->tileX = 0x2E;
            }
            if ( j != 0 ) {
                win->tileZ = 0x2B;
            } else {
                win->tileZ = 0x17;
            }
            win->w = 6;
            win->h = 4;
            for ( k = 0; k < 2; k++ ) {
                line = &fldWindowLines[j][k];
                setLineF5( line );
                setRGB0( line, 0x80, 0x80, 0x80 );
            }
            for ( k = 0; k < 2; k++ ) {
                poly = &fldWindowBoxes[j][k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
                setRGB0( poly, 0x40, 0x40, 0x40 );
            }
        }
        rec->border = &layerBorders[i];
        rec->border->unk_2 = 5;
        rec->border->count = 4;
        for ( j = 0; j < 4; j++ ) {
            for ( k = 0; k < 2; k++ ) {
                poly = &rec->border->bars[j].poly[k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
            }
        }
    }
    // BUG: rec is not advanced here, so this clears one record (R36)
    for ( ; i < 2; i++ ) {
        rec->flags = 0;
    }
    Fld_PlaceWindows();
}

/*
================
Fld_SetLayerBorder

Lays the four bars of rec's frame (its layerBorders record) around the rectangle -x..x, -y..y:
the top and bottom ones 32 thick, the left and right ones 4 wide
================
*/
void Fld_SetLayerBorder( fldLayer_t *rec, s32 x, s32 y )
{
    SVECTOR *v;

    v = rec->border->bars[0].corners;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[0].vy = -y - 32;
    v[1].vy = -y - 32;
    v[2].vy = -y + 1;
    v[3].vy = -y + 1;
    v = rec->border->bars[1].corners;
    v[0].vy = y - 1;
    v[1].vy = y - 1;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[2].vy = y + 32;
    v[3].vy = y + 32;
    v = rec->border->bars[2].corners;
    v[0].vx = -x - 32;
    v[1].vx = -x + 1;
    v[2].vx = -x - 32;
    v[3].vx = -x + 1;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
    v = rec->border->bars[3].corners;
    v[0].vx = x - 1;
    v[1].vx = x + 32;
    v[2].vx = x - 1;
    v[3].vx = x + 32;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
}

/* ===== Drawing the layer tiles ===== */

/* Sets the far texture edge a and b of a tile: the near one plus the tile size, or 255 where
   that wraps to 0 (invented name, R7) */
#define setTileEdge( a, b, near )                                                               \
    {                                                                                           \
        s32 u;                                                                                  \
        u8  end;                                                                                \
                                                                                                \
        u = ( near );                                                                           \
        end = ( u & 0xFF ) ? u : 0xFF;                                                          \
        ( a ) = ( b ) = end;                                                                    \
    }

/* Copies four screen points of a layer grid into quad p (invented name, R7). Retail moves each
   point as one word (lw/sw). */
// RULE-EXCEPTION: R4, decision K: a word copy of each DVECTOR point. Measured in
// Fld_DrawWorldLayer: halfword assignments (x0 = a->vx, y0 = a->vy, ...) give 0xA04 bytes and a
// DVECTOR assignment 0x96C (lwl/lwr), retail 0x898; a union cannot stand in, as the destination
// is libgpu's POLY_FT4 (R6)
#define setTileXY4( p, a, b, c, d )                                                             \
    ( *(u_long *)&( p )->x0 = *(u_long *)( a ), *(u_long *)&( p )->x1 = *(u_long *)( b ),      \
      *(u_long *)&( p )->x2 = *(u_long *)( c ), *(u_long *)&( p )->x3 = *(u_long *)( d ) )

#ifdef NON_MATCHING
/*
================
Fld_DrawLayer

Draws layer n's tile rows (n 0, 1: the scroll view of that layer, cols 20 or 21 by rows 14 or
15; with rec flags 0x30000 window n >= 2 of fldWindows) from the grid points rec->gridXY into
the pools after what they hold: the base tiles into layerTilePrims, the upper tiles by kind into
quadLists's depth-sorted quads (0x2000) or layerUpperPrims (0x4000 and 0x6000 flagged 0x80). The
other layers wrap their tiles at wrapX x wrapY back to the rectangle's start. Ends with the
new counts (layerTileCounts, layerUpperCounts)

NON_MATCHING (header lane 16): same instructions, stack layout and arms as retail; 16 words
left, all register choice (below). Forms the bytes force, each worth a second look:
- the declaration order: reload gives the spilled locals their stack homes in declaration order
  (half 0x18 ... pts 0x98, as retail)
- half = n; n = n != 0: retail computes the layer into n's own stack slot and keeps n in the
  next one (both spilled), as only a reused parameter gives (R30)
- col and row also count the wraps before the loops (they share the loop counters' homes, R30)
- "wrapY && y >= wrapY" in the wrap loop: the only test found that gives retail's unrotated
  loop with the wrapY test at the bottom
- the wrap of y inside the row product (an embedded assignment): retail loads rec->cols
  before the y test and multiplies in both arms, fold distributing over a ?: operand; EU has
  the same. The wrap of x is a statement before the map read: EU's code has no copy of the
  index per arm (make eucheck: 166 words off with x embedded as well, 17 with the statement)
- setTileEdge with its own u and end per edge (a helper: one pseudo per use is what puts the
  0x2000 quad in $v1 and that arm's u and end in $a0, $a1, as retail)
- setTileXY4's word copies (the deferred DVECTOR-as-word row)
- the stores through ft4 and top themselves, the spelling Fld_DrawLayerGlow needs (same bytes here)

Left (lane main-49): 16 words, the same residue in US (2.7.2) and EU (cdk), so a spelling.
cell = &map[ofs + x]; id = *cell; (as Fld_DrawLayerGlow reads its cell) is what adds the map base
first, as retail (a plain map[ofs + x] adds the index first: 17 words in both)
- the column registers rotate: x, col, flip in $t8, $t7, $t6 (retail $t6, $t8, $t7); global
  allocation order (lane main-13 found x one weighted use short with the embedded wrap)
- lane near-55 (make why): retail wants x > flip (2891) > col and x < p1 (3056); x has 17 weighted
  refs over 289 (2352). Counting x0's wraps with x gives 3097 (above p1-p3) and spills col (670
  words); refs inside the column loop weigh 3, in the row loop 2, so x needs +4 or +5
- lane 70: the cell read written in both arms of the wrap test (a tail per branch) gives x 20
  refs over 293 (2730) and col retail's $t8, but EU goes to 166 words off; x = x0 in the for-init
  changes nothing. x would need 22 refs at that length (or flip 16)
- lane 88: cdk counts the same refs and lengths as 2.7.2 (x 17/289, flip 18/249, col 19/296), and
  JP's build (0x80028C38) has the same $t6/$t7/$t8, so the allocation order x > flip > col is
  in the source. Every x instruction of retail is already here, so the missing weight must be
  RTL that flow counts and a later pass removes (col's 2 extra refs are the col < cols guard that
  combine folds). Proof that the weight is the lever: x = x0 duplicated into both arms of y's ?:
  (comma, a probe only) gives x 22/299 = 2943 and retail's three registers in US. Ruled out
  (no hidden refs, or code changes): the wrap as ?: (x = c ? startX : x; x = c ? (x = startX) :
  x), a static inline wrap helper (a copy each, +3 words), x = x0 before the row loop or in the
  col for-init, x = x0 before ofs, "else x = x" (deleted before flow). The wrap embedded in the
  index (x 20/293) duplicates ofs and map as well; cdk then gives ofs $fp and does not cross-jump
  (EU 166). Permuter decl and temps, 25 min each: no state below the base. Open: a duplicated
  x tail that both compilers cross-jump, or an x use in a loop guard
- lane 143: the probe is no state to aim for: it gives col $t8 but leaves x and flip swapped (14
  words) and EU 145 off. The other way round does not work either: flip under x needs 15 refs and
  col under flip 15 as well, and every one of their refs is an instruction of retail (the wrap
  counter is col: it shares $t8). So x has 21 or 22 refs in the source (23 passes p1). Ruled out:
  the row head as if/else with ofs = y * rec->cols and x = x0 in both arms (110 words; cols is
  then loaded after the test) or with only x = x0 in both arms (18), a plain if before the
  product (22), x = x0 before the product (16, other words), the column wrap as nested ifs or
  with map + ( ofs + x ) (no change), as a while or for with a break (124), the for-init as
  x = x0, col = 0 in either order (no change)
================
*/
void Fld_DrawLayer( fldLayer_t *rec, s32 buf, u32 n )
{
    u32                 half;
    s32                 z;
    s32                 wrapX;
    s32                 wrapY;
    s32                 ofs;
    s32                 startX;
    s32                 startY;
    u32                 cols;
    u32                 rows;
    u16                 *map;
    u16                 *cell;
    fldTile_t           *tiles;
    POLY_FT4            *ft4;
    quadPair_t  *entry;
    s32                 *depth;
    s32                 *count;
    u8                  *ft4Flag;
    DVECTOR             *pts;
    fldWindow_t       *win;
    fldTile_t           *tile;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *topFlag;
    u32                 row;
    u32                 col;
    u32                 x0;
    u32                 x;
    u32                 y;
    u32                 id;
    u32                 flip;
    u16                 upper;
    s32                 size;
    u8                  r;
    u8                  g;
    u8                  b;

    half = n;
    n = n != 0;
    count = &layerQuadCounts[n][buf];
    entry = &quadLists[n].quads[*count];
    depth = &quadLists[n].depths[*count];
    r = mapTint.r;
    g = mapTint.g;
    b = mapTint.b;
    ft4 = &layerTilePrims[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    ft4Flag = &layerTileFlags[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    top = &layerUpperPrims[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    topFlag = &layerUpperFlags[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    wrapX = rec != gameState.player->layer ? rec->wrapX : 0;
    wrapY = rec != gameState.player->layer ? rec->wrapY : 0;
    startX = ( scrollBounds[0] + rec->srcX ) / 16;
    startY = ( scrollBounds[1] + rec->srcY ) / 16;
    if ( rec->flags & LAYERF_WINDOWS ) {
        z = half << 11;
        half = half >= 2;
        win = &fldWindows[half];
        x0 = win->tileX;
        y = win->tileZ;
        cols = win->w;
        rows = win->h;
        size = 16;
    } else {
        z = 0;
        half = 0;
        x0 = rec->tileX;
        y = rec->tileY;
        cols = rec->fineX ? FLD_VIEW_COLS + 1 : FLD_VIEW_COLS;
        rows = rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS;
        size = Gfx_IsViewMoved( rec->view ) ? 15 : 16;
    }
    if ( wrapX ) {
        for ( col = 0; x0 >= wrapX; col++ ) {
            x0 -= wrapX;
        }
        if ( col ) {
            x0 += startX;
        }
    }
    if ( wrapY ) {
        for ( row = 0; wrapY && y >= wrapY; row++ ) {
            y -= wrapY;
        }
        if ( row ) {
            y += startY;
        }
    }
    for ( row = 0; row < rows; row++, y++ ) {
        p0 = &pts[row * FLD_GRID_COLS] + half * 11;
        p1 = p0 + 1;
        p2 = p0 + FLD_GRID_COLS;
        p3 = p0 + FLD_GRID_COLS + 1;
        ofs = ( wrapY && y >= wrapY ? ( y = startY ) : y ) * rec->cols;
        x = x0;
        for ( col = 0; col < cols; col++, x++, p0++, p1++, p2++, p3++ ) {
            if ( wrapX && x >= wrapX ) {
                x = startX;
            }
            cell = &map[ofs + x];
            id = *cell;
            tile = &tiles[id & 0xFFF];
            flip = ( id & 0x1000 ) >> 12;
            upper = tile->upper;
            if ( ( id & 0xFFF ) && !( upper & 0x1000 ) ) {
                ft4->tpage = tile->tpage;
                ft4->clut = tile->clut;
                ft4->u0 = ft4->u2 = tile->u;
                setTileEdge( ft4->u1, ft4->u3, tile->u + size );
                ft4->v0 = ft4->v1 = tile->v;
                setTileEdge( ft4->v2, ft4->v3, tile->v + size );
                ft4->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                ft4->r0 = r;
                ft4->g0 = g;
                ft4->b0 = b;
                setTileXY4( ft4, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->poly[buf];
                    setcode( prim, 0x2C );
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    setTileEdge( prim->u1, prim->u3, tile->u + size );
                    prim->v0 = prim->v1 = tile->v;
                    setTileEdge( prim->v2, prim->v3, tile->v + size );
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2 + z;
                    if ( flip ) {
                        *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
        }
    }
    layerTileCounts[n][buf] = ft4 - &layerTilePrims[buf][0][layerTileStarts[n][buf]];
    layerUpperCounts[n][buf] = top - &layerUpperPrims[buf][0][layerUpperStarts[n][buf]];
}
#else
INCLUDE_ASM("asm/main/nonmatchings/fld_layer", Fld_DrawLayer);
#endif

/*
================
Fld_DrawLayerGlow

The layer drawing of Fld_DrawLayer with the glow of an area (areaGlow): draws layer n's tile
rows (n 0: the scroll view, cols 20 or 21 by rows 14 or 15; n 1, 2: fldWindows window n - 1)
from the grid points rec->gridXY into the pools after what they hold: the base tiles into
layerTilePrims, the upper tiles into quadLists's quads (kind 0x2000, with their depth) or
layerUpperPrims, and where the area areaToX.. (areaCols x areaRows) differs from its source
(the map at areaLeft.., or the halfwords in lzRing) a glowing copy of the source tile into
layerGlowPrims. Ends with the new counts (layerTileCounts, layerUpperCounts, layerGlowCounts)

Forms the bytes force (lane main-49):
- the stores go through the pool pointers themselves (ft4->, top->, semi->), not a prim copy:
  after the hit test's join a copy is no induction variable, and retail reduces every field
  store to one register per pool, 0x20 past it (as Fld_DrawLayer does without a join)
- the source cell as ( srcY + ( y - areaY ) ) * rec->cols + ( srcX + ( x - areaX ) )
- dim before lit (local register choice for the layerGlowPrims index)
- half = n; n = n != 0, the reused parameter of Fld_DrawLayer (R30), and its setTileXY4 and
  setTileEdge; lzRing is the shared buffer pointer, read as halfwords as fld_script does
================
*/
void Fld_DrawLayerGlow( fldLayer_t *rec, s32 buf, u32 n )
{
    u32                 half;
    u32                 col;
    u32                 row;
    s32                 z;
    u16                 *cell;
    u16                 *map;
    fldTile_t           *tiles;
    POLY_FT4            *ft4;
    POLY_FT4            *semi;
    quadPair_t  *entry;
    s32                 *depth;
    s32                 *count;
    u8                  *ft4Flag;
    u32                 cols;
    u32                 rows;
    u8                  r;
    u8                  g;
    u8                  b;
    fldWindow_t       *win;
    s32                 from0;
    s32                 from1;
    s32                 glow;
    s32                 areaX;
    s32                 areaY;
    s32                 srcX;
    s32                 srcY;
    s32                 areaW;
    s32                 areaH;
    fldTile_t           *tile;
    DVECTOR             *pts;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *semiFlag;
    u8                  *topFlag;
    u32                 x;
    u32                 y;
    u32                 id;
    u32                 alt;
    u32                 probe;
    u32                 flip;
    u32                 upper;
    s32                 size;
    u8                  hit;
    u8                  dim;
    u8                  lit;

    half = n;
    n = n != 0;
    count = &layerQuadCounts[n][buf];
    entry = &quadLists[n].quads[*count];
    depth = &quadLists[n].depths[*count];
    glow = areaGlow;
    ft4 = &layerTilePrims[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    ft4Flag = &layerTileFlags[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    top = &layerUpperPrims[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    topFlag = &layerUpperFlags[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    semi = &layerGlowPrims[buf][0][layerGlowStarts[n][buf] + layerGlowCounts[n][buf]];
    semiFlag = &layerGlowFlags[buf][0][layerGlowStarts[n][buf] + layerGlowCounts[n][buf]];
    dim = 0x80 - glow;
    lit = glow;
    r = mapTint.r;
    g = mapTint.g;
    b = mapTint.b;
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    from0 = currentArea;
    from1 = nextArea;
    areaX = areaToX;
    areaY = areaToZ;
    srcX = areaLeft;
    srcY = areaTop;
    areaW = areaCols;
    areaH = areaRows;
    if ( rec->flags & LAYERF_WINDOW0 ) {
        z = half << 10;
        half = half >= 2;
        win = &fldWindows[half];
        cols = win->w;
        rows = win->h;
        size = 16;
    } else {
        z = 0;
        half = 0;
        cols = rec->fineX ? FLD_VIEW_COLS + 1 : FLD_VIEW_COLS;
        rows = rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS;
        size = Gfx_IsViewMoved( rec->view ) ? 15 : 16;
    }
    if ( rec->flags & LAYERF_WINDOW0 ) {
        y = win->tileZ;
    } else {
        y = rec->tileY;
    }
    for ( row = 0; row < rows; row++, y++ ) {
        p0 = &pts[row * FLD_GRID_COLS] + half * 11;
        p1 = p0 + 1;
        p2 = p0 + FLD_GRID_COLS;
        p3 = p0 + FLD_GRID_COLS + 1;
        if ( rec->flags & LAYERF_WINDOW0 ) {
            x = win->tileX;
        } else {
            x = rec->tileX;
        }
        cell = &map[y * rec->cols + x];
        for ( col = 0; col < cols; col++, x++, p0++, p1++, p2++, p3++, cell++ ) {
            hit = 0;
            id = *cell;
            tile = &tiles[id & 0xFFF];
            flip = ( id & 0x1000 ) >> 12;
            upper = tile->upper;
            if ( glow != 0 && y >= areaY && y < areaY + areaH && x >= areaX && x < areaX + areaW ) {
                if ( from1 >= 0 && from0 >= 0 ) {
                    alt = map[( srcY + ( y - areaY ) ) * rec->cols + ( srcX + ( x - areaX ) )];
                    probe = alt;
                } else {
                    alt = ( (u16 *)lzRing )[( y - areaY ) * areaW + ( x - areaX )];
                    probe = id;
                    if ( from1 < 0 ) {
            probe = alt;
            dim = glow;
            lit = 0x80 - glow;
                    }
                }
                if ( id != alt && ( ( probe & 0x8000 ) || ( id & 0x8000 ) ) ) {
                    hit = 1;
                }
            }
            if ( ( id & 0xFFF ) && !( upper & 0x1000 ) ) {
                if ( hit ) {
                    ft4->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                } else {
                    ft4->tpage = tile->tpage;
                }
                ft4->clut = tile->clut;
                ft4->u0 = ft4->u2 = tile->u;
                setTileEdge( ft4->u1, ft4->u3, tile->u + size );
                ft4->v0 = ft4->v1 = tile->v;
                setTileEdge( ft4->v2, ft4->v3, tile->v + size );
                ft4->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                ft4->r0 = hit ? dim : r;
                ft4->g0 = hit ? dim : g;
                ft4->b0 = hit ? dim : b;
                setTileXY4( ft4, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->poly[buf];
                    setcode( prim, 0x2C );
                    if ( hit ) {
            prim->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            prim->tpage = tile->tpage;
                    }
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    setTileEdge( prim->u1, prim->u3, tile->u + size );
                    prim->v0 = prim->v1 = tile->v;
                    setTileEdge( prim->v2, prim->v3, tile->v + size );
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = hit ? dim : r;
                    prim->g0 = hit ? dim : g;
                    prim->b0 = hit ? dim : b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2 + z;
                    if ( flip ) {
            *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
            if ( hit ) {
                tile = &tiles[alt & 0xFFF];
                semi->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                semi->clut = tile->clut;
                flip = ( alt & 0x1000 ) >> 12;
                semi->u0 = semi->u2 = tile->u;
                setTileEdge( semi->u1, semi->u3, tile->u + size );
                semi->v0 = semi->v1 = tile->v;
                setTileEdge( semi->v2, semi->v3, tile->v + size );
                semi->r0 = semi->g0 = semi->b0 = lit;
                setTileXY4( semi, p0, p1, p2, p3 );
                semi++;
                *semiFlag++ = flip;
                if ( tile->upper & 0xFFF ) {
                    tile = &tiles[tile->upper & 0xFFF];
                    semi->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    semi->clut = tile->clut;
                    semi->u0 = semi->u2 = tile->u;
                    setTileEdge( semi->u1, semi->u3, tile->u + size );
                    semi->v0 = semi->v1 = tile->v;
                    setTileEdge( semi->v2, semi->v3, tile->v + size );
                    semi->r0 = semi->g0 = semi->b0 = lit;
                    setTileXY4( semi, p0, p1, p2, p3 );
                    semi++;
                    *semiFlag++ = flip;
                }
            }
        }
    }
    layerTileCounts[n][buf] = ft4 - &layerTilePrims[buf][0][layerTileStarts[n][buf]];
    layerUpperCounts[n][buf] = top - &layerUpperPrims[buf][0][layerUpperStarts[n][buf]];
    layerGlowCounts[n][buf] = semi - &layerGlowPrims[buf][0][layerGlowStarts[n][buf]];
}

/*
================
Fld_DrawWorldLayer

The layer drawing of Fld_DrawLayer for the world map (worldMode): drawCols columns by
gridRows rows of the grid, with 15-texel tiles, the map wrapping every 256 tiles, and with
worldMode bit 7 only the cells the mask fldMap.flightMask lets through. No tile is flipped:
flip stays 0, kept in a variable as in its sibling

flip must be a u32 set once per cell: as u8 or s32 GCC folds the 0 into some of its uses. The
locals are declared in the order of retail's stack homes for the spilled ones (y, ofs, masked,
map, tiles, count, pts at sp+0x10..0x40)
================
*/
void Fld_DrawWorldLayer( fldLayer_t *rec, s32 buf, s32 layer )
{
    u32                 y;
    s32                 ofs;
    s32                 masked;
    u16                 *map;
    fldTile_t           *tiles;
    fldTile_t           *tile;
    s32                 *count;
    DVECTOR             *pts;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *ft4;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *ft4Flag;
    u8                  *topFlag;
    quadPair_t  *entry;
    s32                 *depth;
    u8                  *mask;
    u32                 row;
    u32                 col;
    u32                 x;
    u32                 id;
    u16                 upper;
    u32                 flip;
    u8                  r;
    u8                  g;
    u8                  b;

    count = &layerQuadCounts[layer][buf];
    entry = &quadLists[layer].quads[*count];
    depth = &quadLists[layer].depths[*count];
    ft4 = &layerTilePrims[buf][0][layerTileStarts[layer][buf]];
    ft4Flag = &layerTileFlags[buf][0][layerTileStarts[layer][buf]];
    top = &layerUpperPrims[buf][0][layerUpperStarts[layer][buf]];
    topFlag = &layerUpperFlags[buf][0][layerUpperStarts[layer][buf]];
    mask = fldMap.flightMask;
    r = mapTint.r;
    g = mapTint.g;
    b = mapTint.b;
    y = rec->tileY;
    masked = worldMode & WORLDF_FLYING;
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    for ( row = 0; row < gridRows; row++, y++ ) {
        x = rec->tileX;
        p0 = &pts[row * gridCols];
        p1 = p0 + 1;
        p2 = p0 + gridCols;
        p3 = p2 + 1;
        ofs = ( y & 0xFF ) * rec->cols;
        for ( col = 0; col < drawCols; col++, x++, p0++, p1++, p2++, p3++ ) {
            if ( masked && !*mask++ ) {
                continue;
            }
            id = map[ofs + ( x & 0xFF )] & 0xFFF;
            tile = &tiles[id];
            upper = tile->upper;
            flip = 0;
            if ( id && !( upper & 0x1000 ) ) {
                prim = ft4;
                prim->tpage = tile->tpage;
                prim->clut = tile->clut;
                prim->u0 = prim->u2 = tile->u;
                prim->u1 = prim->u3 = tile->u + 15;
                prim->v0 = prim->v1 = tile->v;
                prim->v2 = prim->v3 = tile->v + 15;
                prim->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                prim->r0 = r;
                prim->g0 = g;
                prim->b0 = b;
                setTileXY4( prim, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[tile->upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->poly[buf];
                    setcode( prim, 0x2C );
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2;
                    if ( flip ) {
                        *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
        }
    }
    layerTileCounts[layer][buf] = ft4 - &layerTilePrims[buf][0][layerTileStarts[layer][buf]];
    layerUpperCounts[layer][buf] = top - &layerUpperPrims[buf][0][layerUpperStarts[layer][buf]];
}

/* ===== The layer grid, the windows and the layers' frame ===== */

/* Copies the screen point d into the x and y of grid vertex v (invented name, R7). Retail moves
   it as one word (lw/sw), reading d from its stack slot */
// RULE-EXCEPTION: R4, decision K: a DVECTOR copied as one word into an SVECTOR's vx, vy.
// Measured in Fld_ProjectLayer (retail 0x39C bytes): halfword assignments (v->vx = d.vx, v->vy =
// d.vy) give 0x3C0 bytes, a DVECTOR assignment 0x3B4 (lwl/lwr); with d a union of DVECTOR and
// u_long (and the vertices a union of SVECTOR and u_long) GCC keeps d in a register and builds
// it with and/or (0x3E8 bytes, sweep of 2026-11-27)
#define setVertexXY( v, d )     ( *(u_long *)&( v )->vx = *(u_long *)&( d ) )

/*
================
Fld_ProjectLayer

Projects the layer grid of a fldLayers record (gridCols columns by gridRows rows, 16 apart,
centred on viewW x viewH and moved by fineX/fineY) into the screen points at gridXY,
once after its grid word was set. With worldMode bit 7 the rows follow a sine wave
================
*/
void Fld_ProjectLayer( fldLayer_t *rec, s32 index )
{
    DVECTOR pos;
    SVECTOR *v;
    DVECTOR *sxy;
    u32     i;
    u32     j;
    s32     w;
    u32     h;
    s16     x0;

    if ( !rec->grid->dirty ) {
        return;
    }
    rec->grid->dirty = 0;
    sxy = rec->gridXY;
    v = rec->grid->pts;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            w = gridCols;
            h = gridRows + 1;
            x0 = -viewW / 2 - rec->fineX;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vy = -rsin( 0x400 - ( ( i * 16 - rec->fineY ) * ( 0x400 / viewRows ) >> 4 ) )
                         * viewH / 4096 + viewH / 2 - 24;
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    setVertexXY( v, pos );
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
            }
        } else {
            w = gridCols;
            h = gridRows + 1;
            pos.vy = -viewH / 2 - rec->fineY;
            x0 = -viewW / 2 - rec->fineX;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    setVertexXY( v, pos );
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
                pos.vy += 16;
            }
        }
    } else if ( !( rec->flags & LAYERF_WINDOWS ) ) {
        w = gridCols;
        h = gridRows;
        pos.vy = -viewH / 2 - rec->fineY;
        x0 = -viewW / 2 - rec->fineX;
        pos.vx = x0;
        for ( i = 0; i < h; i++ ) {
            pos.vx = x0;
            for ( j = 0; j < w; j++, v++, sxy++ ) {
                setVertexXY( v, pos );
                gte_ldv0( v );
                gte_rtps();
                pos.vx += 16;
                gte_stsxy( sxy );
            }
            pos.vy += 16;
        }
    }
}

/*
================
Fld_RedrawWindows
================
*/
void Fld_RedrawWindows( fldLayer_t *rec )
{
    rec->flags |= LAYERF_WINDOW_DIRTY;
}

/*
================
Fld_PlaceWindowGrid

Places the grid points of layer rec (frame buffer buf) under the fldWindows windows its flags
0x10000 and 0x20000 show, and draws them (Fld_DrawLayer); flags 0xC0000000 then say whether any was.
Does nothing while the geometry offset is held (RUNF_SCREEN with screenStack 13)
================
*/
void Fld_PlaceWindowGrid( fldLayer_t *rec, s32 buf )
{
    fldWindow_t *win;
    DVECTOR *pt;
    u32 w;
    u32 h;
    u32 row;
    u32 col;
    s32 x;
    s32 y;
    s32 n;

    layerQuadCounts[1][buf] = 0;
    layerTileCounts[1][buf] = 0;
    layerUpperCounts[1][buf] = 0;
    layerGlowCounts[1][buf] = 0;
    n = 0;
    if ( ( runFlags & RUNF_SCREEN ) && screenStack[screenDepth] == 13 ) {
        return;
    }
    if ( rec->flags & LAYERF_WINDOW0 ) {
        win = &fldWindows[0];
        w = win->w + 1;
        h = win->h + 1;
        y = gameSettings.screenY + win->y;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->gridXY[row * 22];
            x = gameSettings.screenX + win->x;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        Fld_DrawLayer( rec, buf, 1 );
        n++;
        Fld_SetCullBounds();
    }
    if ( rec->flags & LAYERF_WINDOW1 ) {
        win = &fldWindows[1];
        w = win->w + 1;
        h = win->h + 1;
        y = gameSettings.screenY + win->y;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->gridXY[row * 22] + 11;
            x = gameSettings.screenX + win->x;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        Fld_DrawLayer( rec, buf, 2 );
        n++;
        Fld_SetCullBounds();
    }
    if ( n != 0 ) {
        rec->flags |= LAYERF_DRAWN;
    } else {
        rec->flags &= ~LAYERF_DRAWN;
    }
}

/*
================
Fld_PlaceWindows

Places the outline and the box of both fldWindows windows (sizes in 16-pixel units), moved by
the screen offset of the settings, in both frame buffers
================
*/
void Fld_PlaceWindows( void )
{
    fldWindow_t   *win;
    lineF5_t        *line;
    POLY_F4         *box;
    s32             buf;
    s32             i;

    for ( buf = 0; buf < 2; buf++ ) {
        for ( i = 0; i < 2; i++ ) {
            win = &fldWindows[i];
            line = &fldWindowLines[i][buf];
            box = &fldWindowBoxes[i][buf];
            line->x0 = line->x3 = line->x4 = win->x + gameSettings.screenX;
            line->x1 = line->x2 = win->x + gameSettings.screenX + win->w * 16;
            line->y0 = line->y1 = line->y4 = win->y + gameSettings.screenY;
            line->y2 = line->y3 = win->y + gameSettings.screenY + win->h * 16;
            box->x0 = box->x2 = win->x + gameSettings.screenX;
            box->x1 = box->x3 = win->x + gameSettings.screenX + win->w * 16;
            box->y0 = box->y1 = win->y + gameSettings.screenY;
            box->y2 = box->y3 = win->y + gameSettings.screenY + win->h * 16;
        }
    }
}

/*
================
Fld_UpdateLayers

On the scratchpad stack: fades each layer of fldLayers in or out (bright, by LAYERF_FADE_OUT),
places its scroll (tileX..fineY) and, when the view has moved (Gfx_IsViewMoved, LAYERF_MOVED) or
a redraw is due for this frame buffer, draws it (Fld_DrawWorldLayer, Fld_DrawLayerGlow or
Fld_DrawLayer) and keeps its counts; then the fldWindows windows of layer 1 (Fld_PlaceWindowGrid).
Returns arg0
================
*/
s32 Fld_UpdateLayers( s32 arg0 )
{
    fldLayer_t *rec;
    s32 buf;
    s32 i;
    s32 x;
    s32 y;

    if ( !( runFlags & RUNF_BATTLE ) ) {
        savedSp = SetSp( 0x1F8003C0 );
        buf = displayState.buffer;
        if ( areaGlow != 0 ) {
            Fld_UpdateArea();
        }
        for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
            if ( rec->flags & LAYERF_FADE_OUT ) {
                if ( rec->bright == 0 ) {
                    goto off;
                }
                rec->bright -= 8;
            } else if ( rec->bright < 0x80 ) {
                rec->bright += 8;
            }
            if ( rec->bright != 0 && ( rec->flags & LAYERF_DRAWN ) == LAYERF_DRAWN ) {
                x = rec->scrollX;
                if ( x < 0 ) {
                    x = rec->cols * 16 + x % ( rec->cols * 16 );
                }
                y = rec->scrollY;
                if ( y < 0 ) {
                    y = rec->rows * 16 + y % ( rec->rows * 16 );
                }
                rec->tileX = ( x + rec->srcX ) >> 4;
                rec->tileY = ( y + rec->srcY ) >> 4;
                rec->fineX = ( rec->srcX + x ) & 0xF;
                rec->fineY = ( rec->srcY + y ) & 0xF;
                if ( Gfx_IsViewMoved( rec->view ) ) {
                    if ( !( rec->flags & LAYERF_MOVED ) ) {
                        rec->flags |= LAYERF_DIRTY;
                    }
                    layerTileSize = 15;
                    rec->flags |= LAYERF_MOVED;
                } else {
                    if ( rec->flags & LAYERF_MOVED ) {
                        rec->flags |= LAYERF_DIRTY;
                    }
                    layerTileSize = 16;
                    rec->flags &= ~LAYERF_MOVED;
                }
                if ( rec->flags & ( LAYERF_DIRTY_BUF << buf ) ) {
                    Gfx_SetView( rec->view );
                    rec->flags |= 0x10 << buf;
                    Fld_ProjectLayer( rec, i );
                    if ( !( rec->flags & LAYERF_WINDOWS ) ) {
                        layerQuadCounts[i][buf] = 0;
                        layerTileCounts[i][buf] = 0;
                        layerUpperCounts[i][buf] = 0;
                        layerGlowCounts[i][buf] = 0;
                        if ( worldMode ) {
                            Fld_DrawWorldLayer( rec, buf, i );
                        } else if ( areaGlow ) {
                            Fld_DrawLayerGlow( rec, buf, i );
                        } else {
                            Fld_DrawLayer( rec, buf, i );
                        }
                        layerTileStarts[i + 1][buf] = layerTileCounts[i][buf];
                        layerUpperStarts[i + 1][buf] = layerUpperCounts[i][buf];
                        layerGlowStarts[i + 1][buf] = layerGlowCounts[i][buf];
                    }
                }
                rec->flags &= ~( LAYERF_DIRTY_BUF << buf );
            } else {
            off:
                layerQuadCounts[i][buf] = 0;
            }
            quadLists[i].count = layerQuadCounts[i][buf];
        }
        if ( fldLayers[1].flags & LAYERF_WINDOW_DIRTY ) {
            Fld_PlaceWindowGrid( &fldLayers[1], buf );
            fldLayers[1].flags &= ~( LAYERF_WINDOW_DIRTY_BUF << buf );
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            quadLists[1].count = layerQuadCounts[1][buf];
        }
        SetSp( savedSp );
    }
    return arg0;
}

/*
================
Fld_AddWindow

Adds the outline of window i to ots[2] and its box, in the background colour of the first draw
environment, to ot (to ots[2] without one), for frame buffer buf
================
*/
void Fld_AddWindow( u_long *ot, u_long *ots, s32 buf, s32 i )
{
    lineF5_t    *line;
    POLY_F4     *box;

    line = &fldWindowLines[i][buf];
    addPrim( &ots[2], line );
    box = &fldWindowBoxes[i][buf];
    setRGB0( box, frameEnvs[0].draw.r0, frameEnvs[0].draw.g0, frameEnvs[0].draw.b0 );
    if ( ot != NULL ) {
        addPrim( ot, box );
    } else {
        addPrim( &ots[2], box );
    }
}

/*
================
Fld_AddLayers

Adds the layers of fldLayers that are lit and drawn (flags 0xC0000000) to the OT pair of their
rectangle, ot[otPair * 2] and the one after it (a primitive whose flag byte, less bit 0x80, is
set goes to the second): the textured quads of layerTilePrims last to first at entry 0x1F9, the
semi-transparent ones of layerGlowPrims at entry 1, and those of layerUpperPrims at 0x1F8 (flag
0x80) or 2. The window outlines (Fld_AddWindow) go first: the one screenEntry names, and a windowed
layer's own while windowsOn is set; without windowsOn, or with screenEntry, a windowed layer
is not drawn
================
*/
void Fld_AddLayers( u_long **ot, s32 buf )
{
    s32             i;
    fldLayer_t      *rec;
    u_long          *ots;
    u_long          *ot0;
    u_long          *ot1;
    POLY_FT4        *prim;
    u8              *flag;
    s32             j;
    s32             n;

    ots = ot[4];
    if ( screenEntry != 0 ) {
        Fld_AddWindow( NULL, ots, buf, screenEntry - 1 );
    }
    for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->bright == 0 || ( rec->flags & LAYERF_DRAWN ) != LAYERF_DRAWN ) {
            continue;
        }
        ot0 = ot[rec->otPair * 2];
        ot1 = ot[rec->otPair * 2 + 1];
        if ( rec->flags & LAYERF_WINDOWS ) {
            if ( windowsOn == 0 || screenEntry != 0 ) {
                continue;
            }
            if ( rec->flags & LAYERF_WINDOW0 ) {
                Fld_AddWindow( &ot0[0x1FA], ots, buf, 0 );
            }
            if ( rec->flags & LAYERF_WINDOW1 ) {
                Fld_AddWindow( &ot0[0x1FA], ots, buf, 1 );
            }
        }
        prim = &layerTilePrims[buf][0][layerTileStarts[i][buf]] + layerTileCounts[i][buf] - 1;
        flag = &layerTileFlags[buf][0][layerTileStarts[i][buf]] + layerTileCounts[i][buf] - 1;
        n = layerTileCounts[i][buf];
        for ( j = 0; j < n; j++, prim--, flag-- ) {
            if ( *flag ) {
                addPrim( &ot1[0x1F9], prim );
            } else {
                addPrim( &ot0[0x1F9], prim );
            }
        }
        n = layerGlowCounts[i][buf];
        prim = &layerGlowPrims[buf][0][layerGlowStarts[i][buf]];
        flag = &layerGlowFlags[buf][0][layerGlowStarts[i][buf]];
        for ( j = 0; j < n; j++, prim++, flag++ ) {
            if ( *flag ) {
                addPrim( &ot1[1], prim );
            } else {
                addPrim( &ot0[1], prim );
            }
        }
        n = layerUpperCounts[i][buf];
        prim = &layerUpperPrims[buf][0][layerUpperStarts[i][buf]];
        flag = &layerUpperFlags[buf][0][layerUpperStarts[i][buf]];
        for ( j = 0; j < n; j++, prim++, flag++ ) {
            if ( *flag & 0x80 ) {
                if ( *flag & 0x7F ) {
                    addPrim( &ot1[0x1F8], prim );
                } else {
                    addPrim( &ot0[0x1F8], prim );
                }
            } else {
                if ( *flag & 0x7F ) {
                    addPrim( &ot1[2], prim );
                } else {
                    addPrim( &ot0[2], prim );
                }
            }
        }
    }
}

/* ===== The view's motion ===== */

/*
================
Fld_StepViewMotion

Steps the screen shake and moves and turns the view by viewMotion, unless RUNF_MENU on,
29 or 30 set; each change redraws (Fld_RedrawLayers)
================
*/
void Fld_StepViewMotion( void )
{
    VECTOR          *move;
    SVECTOR         *turn;
    view_t          *view;
    s32             x;
    s32             y;

    view = &fldView;
    x = viewMotion.shakeX.half.step;
    y = viewMotion.shakeY.half.step;
    move = &viewMotion.move;
    turn = &viewMotion.turn;
    if ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( viewMotion.shakeX.half.step ) {
        viewMotion.shakeX.half.step--;
    } else {
        viewMotion.shakeX.half.step = viewMotion.shakeX.half.start;
    }
    if ( viewMotion.shakeY.half.step ) {
        viewMotion.shakeY.half.step--;
    } else {
        viewMotion.shakeY.half.step = viewMotion.shakeY.half.start;
    }
    if ( ( viewMotion.shakeX.word == 0 && x != viewMotion.shakeX.half.step )
         || ( viewMotion.shakeY.word == 0 && y != viewMotion.shakeY.half.step ) ) {
        Fld_RedrawLayers( 60 );
    }
    if ( move->vx || move->vy || move->vz ) {
        Gfx_MoveView( view, move->vx, move->vy, move->vz );
        Fld_RedrawLayers( 60 );
    }
    if ( turn->vx || turn->vy || turn->vz ) {
        Gfx_TurnView( view, turn->vx, turn->vy, turn->vz );
        Fld_RedrawLayers( 60 );
    }
}
