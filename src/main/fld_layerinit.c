// fld_layerinit.c -- the GTE view, and the layers of the field: their colours, the rectangle of the
// map they show, their set-up
// Starts at file offset 0x15A54 of WILDARMS.EXE; split from fld_layer.c (formerly 13CAC.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

// .sbss commons: defined here, so this unit reaches them through $gp
s16 scrollBounds[4];
s16 currentRect;
u8  fldLayerCount;
u8  bgB;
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
