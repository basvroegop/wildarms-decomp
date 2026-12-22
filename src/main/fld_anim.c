// fld_anim.c -- the quad lists of the field's animations: setting an animation up, running and
// drawing it (Fld_RunAnim), linking the lists into the frame
// Starts at file offset 0x1A8F0 of WILDARMS.EXE; split from fld_layer.c (formerly 13CAC.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <inline_c.h>

// .sbss
static u8  ropePending[2];  // per quad list, its ropeLines line is pending (Fld_RunAnim,
                            // Fld_AddQuadLists)
static s32 ropeDepth[2];    // its depth

// .sbss common: defined here, so this unit reaches it through $gp
RECT grappleRope;

/* ===== The quad lists and the animations ===== */

/*
================
Fld_InitQuadLists

Sets up the quads of both quadLists records (marked used, empty) and the four rope lines
ropeLines, and clears the layer counts layerQuadCounts
================
*/
void Fld_InitQuadLists( void )
{
    quadPair_t  *entry;
    LINE_F2             *line;
    s32                 i;
    s32                 j;
    s32                 k;

    for ( i = 0; i < 2; i++ ) {
        layerQuadCounts[i][0] = layerQuadCounts[i][1] = 0;
        quadLists[i].used = 1;
        quadLists[i].count = 0;
        for ( j = 0; j < 256; j++ ) {
            entry = &quadLists[i].quads[j];
            for ( k = 0; k < 2; k++ ) {
                SetPolyFT4( &entry->poly[k] );
            }
        }
    }
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            line = &ropeLines[i][j];
            setLineF2( line );
            SetShadeTex( line, 0 );
            SetSemiTrans( line, 0 );
            line->r0 = line->g0 = line->b0 = 128;
        }
    }
}

/*
================
Fld_ResetLayerCounts

Clears the layer counts layerQuadCounts (as Fld_InitQuadLists does)
================
*/
void Fld_ResetLayerCounts( void )
{
    s32 i;

    for ( i = 0; i < 2; i++ ) {
        layerQuadCounts[i][0] = layerQuadCounts[i][1] = 0;
    }
}

/*
================
Fld_ResetAnim

Restarts anim rec: frame -1 (the next step shows frame 0) and no hold
================
*/
void Fld_ResetAnim( fldAnim_t *rec )
{
    rec->frame = -1;
    rec->hold = 0;
}

/*
================
Fld_InitAnim

Sets rec up from resource id: the four sections (none while arg2 < 0), flags with bit 0 cleared,
arg3 and 0x2000 set
================
*/
void Fld_InitAnim( fldAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 )
{
    animRes_t *res;

    res = Sys_GetResource( id );
    Fld_ResetAnim( rec );
    rec->resId = id;
    rec->entry = arg2;
    rec->flags = ( flags & ~1 ) | arg3 | 0x2000;
    rec->loops = arg5;
    if ( res != NULL && arg2 >= 0 ) {
        rec->entries = (fldAnimEntry_t *)&res->data[res->offsets[0]];
        rec->frames = (fldAnimFrame_t *)&res->data[res->offsets[1]];
        rec->parts = (fldAnimPart_t *)&res->data[res->offsets[2]];
        rec->cells = (fldAnimCell_t *)&res->data[res->offsets[3]];
    }
}

/*
================
Fld_ClearQuadLists

Empties both quad lists for the next frame, unless RUNF_BATTLE holds the frame
================
*/
void Fld_ClearQuadLists( void )
{
    s32 i;

    if ( !( runFlags & RUNF_BATTLE ) ) {
        for ( i = 0; i < 2; i++ ) {
            quadLists[i].count = 0;
        }
    }
}

/*
================
Fld_PlaceQuad

Places a POLY_FT4 whose corners are xy[0..3] around (x, y): through the GTE at depth z when z or
project is set (each corner becomes the translation, the point itself is fixed), else in screen
space around the screen centre and the shake. Returns the OT position: 0x1C0 minus the lower of
two edge heights
================
*/
s32 Fld_PlaceQuad( POLY_FT4 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                   view_t *view )
{
    SVECTOR v;
    VECTOR  trans;
    DVECTOR top[2];
    MATRIX  m;
    s16     h;
    s32     y0;
    s32     y2;
    s32     cy;

    if ( project || z ) {
        v.vx = x;
        v.vy = y;
        v.vz = z >> 3;
        gte_ldv0( &v );
        trans.vz = view->trans.vz + z - viewZoom;
        trans.vx = xy[0].vx;
        trans.vy = xy[0].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x0 );
        trans.vx = xy[1].vx;
        trans.vy = xy[1].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x1 );
        trans.vx = xy[2].vx;
        trans.vy = xy[2].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x2 );
        trans.vx = xy[3].vx;
        trans.vy = xy[3].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x3 );
        trans.vy = xy[0].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[0] );
        trans.vy = xy[2].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[1] );
        h = top[0].vy;
        if ( top[0].vy < top[1].vy ) {
            h = top[1].vy;
        }
        return 0x1C0 - h;
    }
    // the screen centre as a short: retail adds the settings' offset and 160 before x
    v.vx = shakeOffsets[viewMotion.shakeX.half.step]
           + ( x + (s16)( gameSettings.screenX + SCREEN_CENTRE_X ) );
    v.vy = shakeOffsets[viewMotion.shakeY.half.step]
           + ( y + dy + (s16)( gameSettings.screenY + SCREEN_CENTRE_Y ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[1].vx + v.vx;
    p->y1 = xy[1].vy + v.vy;
    p->x2 = xy[2].vx + v.vx;
    p->y2 = xy[2].vy + v.vy;
    p->x3 = xy[3].vx + v.vx;
    p->y3 = xy[3].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = gameSettings.screenY + SCREEN_CENTRE_Y );
    y2 = xy[2].vy + y + cy;
    if ( y0 < y2 ) {
        y0 = y2;
    }
    return 0x1C0 - y0;
}

/*
================
Fld_PlaceLine

Fld_PlaceQuad for a LINE_F2 from xy[0] to xy[2]
================
*/
s32 Fld_PlaceLine( LINE_F2 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                   view_t *view )
{
    SVECTOR v;
    VECTOR  trans;
    DVECTOR top[2];
    MATRIX  m;
    s16     h;
    s32     y0;
    s32     y2;
    s32     cy;

    if ( project || z ) {
        v.vx = x;
        v.vy = y;
        v.vz = z >> 3;
        gte_ldv0( &v );
        trans.vz = view->trans.vz + z - viewZoom;
        trans.vx = xy[0].vx;
        trans.vy = xy[0].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x0 );
        trans.vx = xy[2].vx;
        trans.vy = xy[2].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x1 );
        trans.vy = xy[0].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[0] );
        trans.vy = xy[2].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[1] );
        h = top[0].vy;
        if ( top[0].vy < top[1].vy ) {
            h = top[1].vy;
        }
        return 0x1C0 - h;
    }
    // the screen centre as a short, as in Fld_PlaceQuad
    v.vx = shakeOffsets[viewMotion.shakeX.half.step]
           + ( x + (s16)( gameSettings.screenX + SCREEN_CENTRE_X ) );
    v.vy = shakeOffsets[viewMotion.shakeY.half.step]
           + ( y + dy + (s16)( gameSettings.screenY + SCREEN_CENTRE_Y ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[2].vx + v.vx;
    p->y1 = xy[2].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = gameSettings.screenY + SCREEN_CENTRE_Y );
    y2 = xy[2].vy + y + cy;
    if ( y0 < y2 ) {
        y0 = y2;
    }
    return 0x1C0 - y0;
}

/*
================
Fld_QueueItemIcon

Queues the 12 by 12 icon of item anim->entry (its itemNames palette) as the next quad of
quadLists[n / 2], placed by Fld_PlaceQuad at the anim's pos; its depth goes 0x200 further for odd
n
================
*/
void Fld_QueueItemIcon( fldAnim_t *anim, s32 n, s32 dy, s32 project, view_t *view )
{
    quadList_t *list;
    POLY_FT4 *p;
    s32 *z;
    u16 i;
    s32 odd;
    s16 x;
    s16 y;
    s16 u;
    s16 v;

    if ( anim->flags & 0x2000 ) {
        list = &quadLists[n / 2];
        odd = n % 2;
        i = list->count;
        x = anim->pos.vx;
        y = anim->pos.vy;
        p = &list->quads[i].poly[displayState.buffer];
        z = &list->depths[i];
        setcode( p, 0x2C );
        setRGB0( p, mapTint.r, mapTint.g, mapTint.b );
        p->tpage = GetTPage( 0, 0, 0x340, 0x100 );
        p->clut = GetClut( itemNames[anim->entry]->palette * 16, 0x1F3 );
        u = anim->entry % 20 * 12;
        p->u0 = p->u2 = u;
        p->u1 = p->u3 = u + 12;
        v = anim->entry / 20 * 12;
        p->v0 = p->v1 = v;
        p->v2 = p->v3 = v + 12;
        *z = Fld_PlaceQuad( p, iconCorners, x, y, 0, dy, project, view );
        if ( odd ) {
            *z += 0x200;
        }
        list->count++;
    }
}

/*
================
Fld_RunAnim

Steps anim (its frame of its entry while the hold runs out; loops counts the rounds) and queues its
cell's quads in quadLists[depth / 2] (odd depth: 0x200 deeper); resource 900 is an item icon
(Fld_QueueItemIcon). With fixedDepth 0 or more, the quads have that depth. Up to three passes: the
anim, then copies at the fldWindows windows 1 and 2 (flags 0x4000, 0x8000). Flag 2 with a moving
view goes through the GTE; flag 4 cuts the cell into 1-pixel strips (rows or columns by |wave|) that
wave with rsin (or stripOffsets); flag 0x20 places the rope line ropeLines from grappleRope instead.
Returns 1 when loops runs out (or the hold is 0x8000)
================
*/
s32 Fld_RunAnim( fldAnim_t *anim, s32 y, s32 fixedDepth, view_t *view )
{
    s32                 amp;
    s32                 count;
    s32                 n;
    s32                 pass;
    s32                 half;
    s32                 orig;
    fldAnimFrame_t      *rec;
    fldAnimPart_t       *part;
    fldAnimCell_t       *cell;
    fldAnimCell_t       *cell0;
    quadList_t       *list;
    quadPair_t  *entry;
    s16                 project;
    s16                 f2;
    s16                 f1;
    s16                 f8;
    s16                 f20;
    s16                 dir;
    s16                 f100;
    s16                 f200;
    s16                 f400;
    s16                 f800;
    view_t       *cur;
    fldWindow_t       *w;
    s16                 x;
    s16                 yy;
    s16                 z;
    u16                 flags;
    fldAnimEntry_t *e;
    s32                 *depth;
    s32                 i;
    s32                 j;
    s32                 sx;
    s32                 sy;
    s32                 a;
    POLY_FT4            *poly;
    DVECTOR             *c0;
    DVECTOR             *c1;
    DVECTOR             *c2;
    DVECTOR             *c3;
    DVECTOR             xy[4];
    // R36: declared, unused; EU (cdk) keeps the same 0x10 (make eucheck: source)
    VECTOR              vec;
    SVECTOR             sv[4];

    if ( view != NULL ) {
        cur = view;
    } else {
        cur = &fldView;
    }
    project = 0;
    if ( Gfx_IsViewMoved( cur )
         || ( viewMotion.shakeX.half.start | viewMotion.shakeY.half.start ) != 0
         || fixedDepth != -1 || viewZoom != 0 ) {
        project = 1;
    }
    n = anim->depth;
    orig = n;
    if ( anim->resId == 900 ) {
        Fld_QueueItemIcon( anim, n, y, project, cur );
        return 0;
    }
    e = &anim->entries[anim->entry];
    if ( anim->hold == 0 ) {
        if ( ++anim->frame >= e->count ) {
            anim->frame = 0;
            if ( anim->loops != 0 && --anim->loops == 0 ) {
                return 1;
            }
        }
        rec = &anim->frames[e->first + anim->frame];
        if ( rec->part != 0xFFFF ) {
            part = &anim->parts[rec->part];
            cell = &anim->cells[part->cell];
        }
        anim->hold = rec->hold;
    } else {
        rec = &anim->frames[e->first + anim->frame];
        if ( rec->part != 0xFFFF ) {
            part = &anim->parts[rec->part];
            cell = &anim->cells[part->cell];
        }
    }
    x = anim->pos.vx;
    yy = anim->pos.vy;
    z = anim->pos.vz;
    flags = anim->flags;
    f2 = flags & 2;
    f1 = flags & 1;
    f8 = flags & 8;
    f20 = flags & 0x20;
    f100 = flags & 0x100;
    f200 = flags & 0x200;
    f400 = flags & 0x400;
    f800 = flags & 0x800;
    for ( pass = 0; pass < 3; pass++ ) {
        if ( pass == 1 ) {
            if ( !( anim->flags & 0x4000 ) ) {
                continue;
            }
        } else if ( pass == 2 ) {
            if ( !( anim->flags & 0x8000 ) ) {
                continue;
            }
        }
        if ( pass != 0 ) {
            cell = cell0;
            n = 2;
            w = &fldWindows[pass - 1];
            x = w->actorX;
            yy = w->actorY;
            z = anim->pos.vz;
            if ( orig & 1 ) {
                n = 3;
            }
            project = 0;
        } else {
            cell0 = cell;
            if ( !( anim->flags & 0x2000 ) ) {
                continue;
            }
        }
        half = n / 2;
        n %= 2;
        list = &quadLists[half];
        entry = &list->quads[list->count];
        depth = &list->depths[list->count];
        if ( view != NULL ) {
            sx = cur->scale.vx;
            if ( f1 ) {
                sx = -sx;
            }
            sy = cur->scale.vy;
        } else {
            sx = 0x1000;
            if ( f1 ) {
                sx = -0x1000;
            }
            sy = 0x1000;
        }
        if ( rec->part == 0xFFFF ) {
            count = 0;
        } else if ( ( flags & 4 ) ) {
            dir = abs( anim->wave );
            if ( anim->wave >= 0 ) {
                count = cell->h;
            } else {
                count = cell->w;
            }
            amp = anim->waveMax <= anim->waveLevel / 3 ? anim->waveMax : anim->waveLevel / 3;
            if ( anim == &gameState.player->anim && gameState.player->invisible == 2 ) {
                count = 0;
            }
        } else {
            count = part->firstCell;
        }
        for ( i = 0; i < count; i++, entry++, depth++ ) {
            poly = &entry->poly[displayState.buffer];
            if ( ( cell->flags & 2 ) || ( flags & 0x10 ) ) {
                setcode( poly, 0x2E );
            } else {
                setcode( poly, 0x2C );
            }
            if ( f800 ) {
                poly->r0 = poly->g0 = poly->b0 = 0x50;
            } else if ( f8 ) {
                setRGB0( poly, anim->r, anim->g, anim->b );
            } else {
                setRGB0( poly, mapTint.r, mapTint.g, mapTint.b );
            }
            if ( anim->resId >= 104 && anim->resId <= 106 ) {
                if ( ( flags & 0x10 ) ) {
                    poly->tpage = GetTPage( 1, 1, 0x140, 0x100 );
                } else {
                    poly->tpage = GetTPage( 1, 0, 0x140, 0x100 );
                }
                poly->clut = GetClut( 0, 0x1EB );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = cell->w;
                poly->v0 = poly->v1 = 0;
                poly->v2 = poly->v3 = cell->h;
            } else {
                if ( ( flags & 0x10 ) ) {
                    poly->tpage = ( cell->tpage & ~0x60 ) | 0x20;
                } else {
                    poly->tpage = cell->tpage;
                }
                poly->clut = cell->clut;
                poly->u0 = poly->u2 = cell->u;
                poly->u1 = poly->u3 = cell->u + cell->w;
                poly->v0 = poly->v1 = cell->v;
                poly->v2 = poly->v3 = cell->v + cell->h;
            }
            c0 = &cell->corners[0];
            c1 = &cell->corners[1];
            c2 = &cell->corners[2];
            c3 = &cell->corners[3];
            if ( f2 && project ) {
                Gfx_SetViewOwnScale( cur );
                sv[0].vx = x + ( ( cell->corners[0].vx * sx ) >> 12 );
                sv[1].vx = x + ( ( cell->corners[1].vx * sx ) >> 12 );
                sv[2].vx = x + ( ( cell->corners[2].vx * sx ) >> 12 );
                sv[0].vy = yy + ( ( cell->corners[0].vy * sy ) >> 12 );
                sv[1].vy = yy + ( ( cell->corners[1].vy * sy ) >> 12 );
                sv[2].vy = yy + ( ( cell->corners[2].vy * sy ) >> 12 );
                sv[0].vz = sv[1].vz = sv[2].vz = y;
                gte_ldv3( &sv[0], &sv[1], &sv[2] );
                gte_rtpt();
                sv[3].vx = x + ( ( cell->corners[3].vx * sx ) >> 12 );
                sv[3].vy = yy + ( ( cell->corners[3].vy * sy ) >> 12 );
                sv[3].vz = y;
                gte_stsxy3_ft4( poly );
                gte_ldv0( &sv[3] );
                gte_rtps();
                *depth = n ? 0x3F7 : 0x1F7;
                if ( pass ) {
                    *depth += pass << 11;
                }
                gte_stsxy( &poly->x3 );
            } else {
                if ( ( flags & 4 ) ) {
                    switch ( dir ) {
                    case 0:
                        poly->v2 = poly->v3 = poly->v0 + i;
                        poly->v0 = poly->v1 = poly->v0 + i;
                        xy[0].vy = xy[1].vy = ( ( c0->vy + i ) * sy ) >> 12;
                        xy[2].vy = xy[3].vy = ( ( c0->vy + ( i + 1 ) ) * sy ) >> 12;
                        a = rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                            * ( amp & 0xFF ) / 4096;
                        xy[0].vx = ( ( c0->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[1].vx = ( ( c1->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[2].vx = ( ( c2->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[3].vx = ( ( c3->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        break;
                    case 1:
                        poly->v2 = poly->v3 = poly->v0 + i;
                        poly->v0 = poly->v1 = poly->v0 + i;
                        xy[0].vy = xy[1].vy = ( ( c0->vy + i ) * sy ) >> 12;
                        xy[2].vy = xy[3].vy = ( ( c0->vy + ( i + 1 ) ) * sy ) >> 12;
                        if ( i & 1 ) {
                            a = rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                                * ( amp & 0xFF ) / 4096;
                        } else {
                            a = -rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                                * ( amp & 0xFF ) / 4096;
                        }
                        xy[0].vx = ( ( c0->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[1].vx = ( ( c1->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[2].vx = ( ( c2->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[3].vx = ( ( c3->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        break;
                    case 2:
                        amp = anim->waveLevel / 3;
                        poly->u1 = poly->u3 = poly->u0 + i;
                        poly->u0 = poly->u2 = poly->u0 + i;
                        xy[0].vx = xy[2].vx = ( ( c0->vx + i ) * sx ) >> 12;
                        xy[1].vx = xy[3].vx = ( ( c0->vx + ( i + 1 ) ) * sx ) >> 12;
                        a = rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                            * ( amp & 0xFF ) / 4096;
                        xy[0].vy = ( ( c0->vy + a + anim->waveLevel / 4 ) * sy ) >> 12;
                        xy[1].vy = ( ( c1->vy + a + anim->waveLevel / 4 ) * sy ) >> 12;
                        xy[2].vy = ( ( c2->vy + a - anim->waveLevel / 4 ) * sy ) >> 12;
                        xy[3].vy = ( ( c3->vy + a - anim->waveLevel / 4 ) * sy ) >> 12;
                        break;
                    case 3:
                        poly->u1 = poly->u3 = poly->u0 + i;
                        poly->u0 = poly->u2 = poly->u0 + i;
                        xy[0].vx = xy[2].vx = ( ( c0->vx + i ) * sx ) >> 12;
                        xy[1].vx = xy[3].vx = ( ( c0->vx + ( i + 1 ) ) * sx ) >> 12;
                        a = stripOffsets[i] * 2;
                        if ( a < -0x400 ) {
                            a = -0x400;
                        }
                        amp = stripOffsets[i] / 3;
                        if ( amp < -0x400 ) {
                            amp = -0x400;
                        }
                        xy[0].vy = ( ( c0->vy + a ) * sy ) >> 12;
                        xy[1].vy = ( ( c1->vy + a ) * sy ) >> 12;
                        xy[2].vy = ( ( c2->vy + amp ) * sy ) >> 12;
                        xy[3].vy = ( ( c3->vy + amp ) * sy ) >> 12;
                        break;
                    }
                    *depth = Fld_PlaceQuad( poly, xy, x, yy, z, y, project, cur );
                    if ( n ) {
                        *depth += 0x200;
                    }
                    if ( pass ) {
                        *depth += pass << 11;
                    }
                } else if ( f20 ) {
                    setLineF2( &ropeLines[half][displayState.buffer] );
                    xy[0].vx = ( grappleRope.x * sx ) >> 12;
                    xy[2].vx = ( grappleRope.w * sx ) >> 12;
                    xy[0].vy = ( grappleRope.y * sy ) >> 12;
                    xy[2].vy = ( grappleRope.h * sy ) >> 12;
                    ropeDepth[half] = Fld_PlaceLine( &ropeLines[half][displayState.buffer], xy, x,
                                                      yy, z, y, project, cur );
                    if ( n ) {
                        ropeDepth[half] += 0x200;
                    }
                    ropePending[half]++;
                    break;
                } else {
                    xy[0].vx = ( c0->vx * sx ) >> 12;
                    xy[1].vx = ( c1->vx * sx ) >> 12;
                    xy[2].vx = ( c2->vx * sx ) >> 12;
                    xy[3].vx = ( c3->vx * sx ) >> 12;
                    xy[0].vy = ( c0->vy * sy ) >> 12;
                    xy[1].vy = ( c1->vy * sy ) >> 12;
                    xy[2].vy = ( c2->vy * sy ) >> 12;
                    xy[3].vy = ( c3->vy * sy ) >> 12;
                    *depth = Fld_PlaceQuad( poly, xy, x, yy, z, y, project, cur );
                    if ( f2 || f100 ) {
                        *depth = n ? 0x3F7 : 0x1F7;
                    } else if ( n ) {
                        *depth += 0x200;
                    }
                    if ( pass ) {
                        *depth += pass << 11;
                    }
                }
                if ( i > 0 ) {
                    if ( *depth < depth[-1] ) {
                        for ( j = 1; j <= i; j++ ) {
                            depth[-j] = *depth;
                        }
                    } else {
                        *depth = depth[-1];
                    }
                }
            }
            if ( fixedDepth >= 0 ) {
                *depth = fixedDepth;
            }
            if ( f200 ) {
                *depth = -2;
            }
            if ( f400 ) {
                *depth = -3 - n;
            }
            if ( f100 ) {
                *depth -= 1;
            }
            list->count++;
            if ( !( flags & 4 ) ) {
                cell++;
            }
        }
    }
    if ( anim->hold == 0x8000 && anim->loops != 0 && --anim->loops == 0 ) {
        return 1;
    }
    if ( anim->hold != 0 && anim->hold != 0x8000 ) {
        anim->hold--;
    }
    return 0;
}

/*
================
Fld_AddQuadLists

Links the frame's quads of both quadLists records into main()'s OTs (ot[2 * i], ot[2 * i + 1]
by the depth's 0x200 bit; -2 to ot[4][3], -4 and -3 to ot[4][8..9]); depths with 0x800 or 0x1000
clip to fldWindows window 1 or 2 through a DR_AREA, and the record's draw area comes first. A
pending ropeLines line goes in at ropeDepth's depth
================
*/
void Fld_AddQuadLists( u_long **ot, s32 buf )
{
    s32                 i;
    quadPair_t  *entry;
    s32                 *depth;
    u_long              *top;
    quadList_t       *rec;
    DR_AREA             *area;
    POLY_FT4            *poly;
    u_long              *ot0;
    u_long              *ot1;
    fldWindow_t       *w;
    RECT                rect;
    s32                 j;
    s32                 z;
    s32                 win;

    if ( runFlags & RUNF_BATTLE ) {
        return;
    }
    area = quadAreas[buf];
    for ( i = 0, rec = quadLists; i < 2; i++, rec++ ) {
        entry = rec->quads;
        depth = rec->depths;
        top = ot[4];
        ot0 = ot[i * 2];
        ot1 = ot[i * 2 + 1];
        if ( ( fldLayers[i].flags & LAYERF_WINDOWS ) && windowsOn == 0 ) {
            continue;
        }
        if ( viewClip.state == VIEWCLIP_OFF ) {
            rect.x = gameSettings.screenX;
            rect.y = gameSettings.screenY + displayState.buffer * gameSettings.screenH;
            rect.w = gameSettings.screenW;
            rect.h = gameSettings.screenH;
            Gfx_ClipToScreen( &rect );
            SetDrawArea( area, &rect );
            addPrim( &ot0[2], area );
            area++;
            SetDrawArea( area, &rect );
            addPrim( &ot1[2], area );
            area++;
        }
        if ( ropePending[i] != 0 ) {
            if ( ropeDepth[i] >= 0x200 ) {
                ropeDepth[i] -= 0x200;
                if ( ropeDepth[i] >= 0 && ropeDepth[i] < 0x200 ) {
                    addPrim( &ot1[ropeDepth[i]], &ropeLines[i][buf] );
                }
            } else if ( ropeDepth[i] >= 0 ) {
                addPrim( &ot0[ropeDepth[i]], &ropeLines[i][buf] );
            }
            ropePending[i] = 0;
        }
        for ( j = 0; j < rec->count; j++, entry++, depth++ ) {
            if ( *depth == -1 ) {
                continue;
            }
            z = *depth;
            poly = &entry->poly[buf];
            if ( z >= 0x1000 ) {
                z -= 0x1000;
                win = 2;
            } else {
                win = 0;
                if ( z >= 0x800 ) {
                    z -= 0x800;
                    win = 1;
                }
            }
            if ( win != 0 ) {
                w = &fldWindows[win - 1];
                rect.x = w->x + gameSettings.screenX + 1;
                rect.y = gameSettings.screenY + ( w->y + buf * gameSettings.screenH ) + 1;
                rect.w = w->w * 16 - 1;
                rect.h = w->h * 16 - 1;
                Gfx_ClipToScreen( &rect );
                SetDrawArea( area, &rect );
            }
            if ( z >= 0x200 ) {
                z -= 0x200;
                if ( z >= 0 && z < 0x200 ) {
                    addPrim( &ot1[z], poly );
                    if ( win != 0 ) {
                        addPrim( &ot1[z], area );
                        area++;
                    }
                }
            } else if ( z >= 0 ) {
                addPrim( &ot0[z], poly );
                if ( win != 0 ) {
                    addPrim( &ot0[z], area );
                    area++;
                }
            } else if ( z == -2 ) {
                addPrim( &top[3], poly );
            } else if ( z == -4 || z == -3 ) {
                addPrim( &top[12 + z], poly );
            }
        }
    }
}
