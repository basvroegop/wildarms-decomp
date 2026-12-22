// map_038_mountain_pass.c -- the program of map 38, Mountain Pass; BIN\CDSTG.BIN entry 38.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x83FC of the program, formerly 83FC.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg038/map_038_mountain_pass.h"

INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F040);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F088);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F08C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F0A0);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F0A4);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F190);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F194);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F198);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F3CC);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F3D0);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F4FC);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014F500);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014FA24);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8014FA28);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151110);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151114);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151118);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8015111C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151158);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8015115C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151180);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_8015118C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151198);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_801511A4);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_801511B0);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_801511F8);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_801511FC);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151214);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_80151218);
// the texture windows of Map_StartHorizon (its RECT tw[3]; goes once that function is C)
INCLUDE_RODATA("asm/cdstg038/nonmatchings/map_038_mountain_pass", D_801573E4);

/*
================
Map_FindActor

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 Map_FindActor( s32 kind )
{
    s32 n;
    s32 i;

    n = mainIface->actorCount;
    for ( i = 0; i < n; i++ ) {
        if ( mainIface->actors[i].def->kind == kind ) {
            break;
        }
    }
    return i;
}

/*
================
Map_SetFlag

Sets flag n of the game (gameFlags)
================
*/
void Map_SetFlag( s32 n )
{
    mainIface->gameFlags[n / 32] |= 1 << ( n % 32 );
}

/*
================
Map_TakeActorItem

For a script: sets flag 0x1E0 while the leader touches an actor, and takes the item from the
definition of the first actor of kind script variable 1
================
*/
void Map_TakeActorItem( void )
{
    fldActor_t *actor;

    if ( mainIface->gameState->leader->touched != 0 ) {
        Map_SetFlag( 0x1E0 );
    }
    actor = &mainIface->actors[Map_FindActor( mainIface->script->vars[1].n )];
    actor->def->item = -1;
}

INCLUDE_ASM("asm/cdstg038/nonmatchings/map_038_mountain_pass", Map_StartHorizon);

#ifdef NON_MATCHING
/*
================
Map_StartHorizon

What lies behind the pass: shaded bands, a row of quads and a ground of four quads in 3D. Start
handler: turns every record of handler 1 to handler n; if there was none, takes the first free
record for handler n and sets up both buffers' four textured quads (horizonQuads), the row of five
textured quads (horizonRow) and their points (horizonRowPoints: x -160 + 64 k, y -48), the texture
windows from the local RECTs, two shaded bands (horizonBands) with their points horizonBandPoints
and draw modes, and a white band (horizonWhiteBands) with its draw mode

Parked (2026-12-02): the quads' texture coordinates are chained assignments (retail stores them
in pairs: v2 = v3, u0 = u2, u1 = u3, v0 = v1); the INCLUDE_RODATA list moved to the top so the
RECT initializer can follow it. Left are registers: retail hoists the clut 0x7A0A and the -48 of
the row loop into the buffer loop (loop.c here finds -48 not desirable) and spills the row's
base, which shifts the allocation of the whole function (frame 0x48 here 0x40)
================
*/
void Map_StartHorizon( s32 n )
{
    RECT            tw[3] = { { 0, 0, 64, 128 }, { 0, 0, 256, 256 }, { 128, 0, 128, 128 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    POLY_G4         *band;
    SVECTOR         *p;
    s32             count;
    s32             i;
    s32             buf;
    s32             k;

    count = 0;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            rec->id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &horizonQuads[buf][0];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = 255;
                poly->v0 = poly->v1 = 0;
                poly->v2 = poly->v3 = 80;
                poly = &horizonQuads[buf][1];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = 255;
                poly->v0 = poly->v1 = 80;
                poly->v2 = poly->v3 = 144;
                poly = &horizonQuads[buf][2];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = 64;
                poly->v0 = poly->v1 = 144;
                poly->v2 = poly->v3 = 224;
                poly = &horizonQuads[buf][3];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 64;
                poly->u1 = poly->u3 = 128;
                poly->v0 = poly->v1 = 144;
                poly->v2 = poly->v3 = 208;
                setStgTexWindow( &horizonWindows[buf][1], &tw[1] );
                for ( k = 0; k < 5; k++ ) {
                    poly = &horizonRow[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 832, 0 );
                    poly->clut = getClut( 160, 488 );
                    p = &horizonRowPoints[k];
                    p->vx = k * 64 - 160;
                    p->vy = -48;
                    p->vz = 0;
                }
                setStgTexWindow( &horizonRowWindows[buf][0], &tw[2] );
                setStgTexWindow( &horizonRowWindows[buf][1], &tw[1] );
                band = &horizonBands[buf][0];
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                setRGB0( band, 232, 240, 184 );
                setRGB1( band, 232, 240, 184 );
                setRGB2( band, 0, 0, 0 );
                setRGB3( band, 0, 0, 0 );
                horizonBandPoints[0].vx = -160;
                horizonBandPoints[0].vy = -112;
                horizonBandPoints[0].vz = 0;
                setStgDrawMode( &horizonModes[buf][0], 0, 1, getTPage( 0, 1, 0, 0 ) );
                band = &horizonBands[buf][1];
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                setRGB0( band, 174, 180, 138 );
                setRGB1( band, 174, 180, 138 );
                setRGB2( band, 0, 0, 0 );
                setRGB3( band, 0, 0, 0 );
                horizonBandPoints[1].vx = -160;
                horizonBandPoints[1].vy = -48;
                horizonBandPoints[1].vz = 0;
                setStgDrawMode( &horizonModes[buf][1], 0, 1, getTPage( 0, 1, 0, 0 ) );
                band = &horizonWhiteBands[buf];
                band->tag = 8 << 24;
                setcode( band, 0x38 );
                setRGB0( band, 255, 255, 255 );
                setRGB1( band, 255, 255, 255 );
                setRGB2( band, 255, 255, 255 );
                setRGB3( band, 255, 255, 255 );
                setStgDrawMode( &horizonWhiteModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}
#endif

INCLUDE_ASM("asm/cdstg038/nonmatchings/map_038_mountain_pass", Map_StepHorizon);

#ifdef NON_MATCHING
/*
================
Map_StepHorizon

Step handler of Map_StartHorizon's record: unless a battle is on, projects the two shaded bands
(points horizonBandPoints), the row of five textured quads (horizonRowPoints; u scrolls with the
layer's x / 4, v with the frame count horizonTicks) and the four quads (corners horizonCorners)
and the white band through the GTE into entry 511 of the first ordering table, with their draw
modes and texture windows

Parked: byte-exact since lane 142, but only with locals that nothing uses, which the user has to
decide on: the layer's place y (lines copied from the template: cdstg000's Map_StepFlightSky
uses it) and 16 bytes of the frame. No EU answer: its program is this one
The four quads read each corner through a pointer (retail forms its address per corner)
================
*/
void Map_StepHorizon( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SVECTOR         v;
    // R36, for the user to decide: declared, unused: the frame has 16 unread bytes after v (a
    // VECTOR's size; SVECTOR v[3] gives the same bytes), as in all six steps of this template
    VECTOR          w;
    u_long          *ot;
    SVECTOR         *p;
    fldLayer_t      *layer;
    POLY_G4         *band;
    POLY_FT4        *poly;
    s32             scroll;
    s32             y;
    s32             k;
    s32             i;

    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    layer = mainIface->layers[0];
    scroll = layer->scrollX;
    if ( scroll < 0 ) {
        scroll = layer->cols * 16 + scroll % ( layer->cols * 16 );
    }
    // R36, for the user to decide: y is not used here; the same lines as in cdstg000's
    // Map_StepFlightSky, which scrolls its texture by it. The compiler drops them, but only after
    // they have kept layer live (retail's a2)
    y = layer->scrollY;
    if ( y < 0 ) {
        y = layer->rows * 16 + y % ( layer->rows * 16 );
    }
    ot = arg->ot[0];

    p = horizonBandPoints;
    band = &horizonBands[buf][0];
    v.vz = 0;
    v.vx = p->vx;
    v.vy = p->vy + 80;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x0 );
    v.vx = p->vx + 320;
    v.vy = p->vy + 80;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x1 );
    v.vx = p->vx;
    v.vy = p->vy + 104;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x2 );
    v.vx = p->vx + 320;
    v.vy = p->vy + 104;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x3 );
    addPrim( &ot[511], band );
    addPrim( &ot[511], &horizonModes[buf][0] );

    p++;
    band = &horizonBands[buf][1];
    v.vx = p->vx;
    v.vy = p->vy;
    v.vz = p->vz;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x0 );
    v.vx = p->vx + 320;
    v.vy = p->vy;
    v.vz = p->vz;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x1 );
    v.vx = p->vx;
    v.vy = p->vy - 32;
    v.vz = p->vz - 16;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x2 );
    v.vx = p->vx + 320;
    v.vy = p->vy - 32;
    v.vz = p->vz - 16;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x3 );
    addPrim( &ot[511], band );
    addPrim( &ot[511], &horizonModes[buf][1] );
    addPrim( &ot[511], &horizonRowWindows[buf][1] );

    for ( k = 0; k < 5; k++ ) {
        p = &horizonRowPoints[k];
        poly = &horizonRow[buf][k];
        v.vx = p->vx;
        v.vy = p->vy;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        v.vx = p->vx + 64;
        v.vy = p->vy;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        v.vx = p->vx;
        v.vy = p->vy - 56;
        v.vz = p->vz - 64;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        v.vx = p->vx + 64;
        v.vy = p->vy - 56;
        v.vz = p->vz - 64;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        poly->u0 = poly->u2 = scroll / 4 % 128 + k % 2 * 64;
        poly->u1 = poly->u3 = scroll / 4 % 128 + k % 2 * 64 + 64;
        poly->v0 = poly->v1 = -horizonTicks / 2 % 128;
        poly->v2 = poly->v3 = -horizonTicks / 2 % 128 + 64;
        addPrim( &ot[511], poly );
    }
    addPrim( &ot[511], &horizonRowWindows[buf][0] );

    for ( i = 0; i < 4; i++ ) {
        poly = &horizonQuads[buf][i];
        p = &horizonCorners[i][0];
        v.vz = p->vz;
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        p = &horizonCorners[i][1];
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        p = &horizonCorners[i][2];
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        p = &horizonCorners[i][3];
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( &ot[511], poly );
    }
    addPrim( &ot[511], &horizonWindows[buf][1] );

    band = &horizonWhiteBands[buf];
    v.vz = 0;
    v.vx = -160;
    v.vy = -48;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x0 );
    v.vx = 160;
    v.vy = -48;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x1 );
    v.vx = -160;
    v.vy = -32;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x2 );
    v.vx = 160;
    v.vy = -32;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x3 );
    addPrim( &ot[511], band );
    addPrim( &ot[511], &horizonWhiteModes[buf] );
    horizonTicks++;
}
#endif

/*
================
Map_StartDiagonalFallers

Start handler: takes the first 24 free records for handler n, each drifting left and down by a
random multiple (1..4) of 4 sin 0x600 (in 16ths), with its own animation record (resource 400,
entry 10 or 11) at a random place along the top
================
*/
void Map_StartDiagonalFallers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workD = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            count++;
            rec->anim->entry = mainIface->rand() % 2 + 10;
            rec->anim->pos.vx = mainIface->rand() % 480 - 160;
            rec->anim->pos.vy = -120 - ( mainIface->rand() & 0x7F );
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepDiagonalFallers

Step handler of Map_StartDiagonalFallers' records: unless the debug view, a battle, a screen or
the menu is on, the record's animation drifts left by workC and down by workD (in 16ths; the
fractions kept in workF, workG); once it is past the bottom or the left edge, it starts again at
a random x along the top, or ends if the record is turned off
================
*/
void Map_StepDiagonalFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workF -= rec->workC;
    rec->workG += rec->workD;
    rec->anim->pos.vx += rec->workF >> 4;
    rec->anim->pos.vy += rec->workG >> 4;
    rec->workF &= 0xF;
    rec->workG &= 0xF;
    if ( rec->anim->pos.vy > 120 || rec->anim->pos.vx < -160 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->pos.vx = mainIface->rand() % 480 - 160;
        rec->anim->pos.vy = -136;
    }
}

/*
================
Map_StartLeaderLight

Start handler: a record of handler -n (turned off) is turned on again as n; else takes the first
free record for handler n, and the first time also sets up both buffers' two textured quads
================
*/
void Map_StartLeaderLight( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == ABS( n ) ) {
            rec->id = n;
            rec->workA = 0;
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            if ( leaderLightReady == 0 ) {
                // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes
                // the whole tag word, length 9 and no link, then the code
                for ( buf = 0; buf < 2; buf++ ) {
                    poly = &leaderLights[buf][0];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 2, 704, 256 );
                    poly->clut = getClut( 64, 497 );
                    setUV4( poly, 0, 112, 96, 112, 0, 208, 96, 208 );
                    poly = &leaderLights[buf][1];
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->tag = 9 << 24;
                    poly->clut = getClut( 64, 497 );
                    setUV4( poly, 96, 112, 192, 112, 96, 208, 192, 208 );
                }
                leaderLightReady = 1;
            }
            return;
        }
    }
}

/*
================
Map_StepLeaderLight

Step handler of Map_StartLeaderLight's record: unless a battle is on, and while workA is 0, adds
both quads of the buffer to ordering table 3 (entry 1), 96 x 96 around the party leader on the
screen

The quads' corners are locals of their own (x0, x1, y0, y1), as are x and y: retail computes
x's corners before it loads y's operands
================
*/
void Map_StepLeaderLight( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long          *ot;
    fldPlace_t      *leader;
    s16             x;
    s16             y;
    s16             x0;
    s16             x1;
    s16             y0;
    s16             y1;

    ot = arg->ot[3];
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workA == 0 ) {
        leader = mainIface->gameState->leader;
        x = leader->body.x - mainIface->layers[0]->scrollX + mainIface->settings->screenX;
        y = leader->body.z - mainIface->layers[0]->scrollY - 8 + mainIface->settings->screenY;
        x0 = x - 48;
        x1 = x + 48;
        y0 = y - 48;
        y1 = y + 48;
        setXY4( &leaderLights[buf][1], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &leaderLights[buf][1] );
        setXY4( &leaderLights[buf][0], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &leaderLights[buf][0] );
    }
}

/*
================
Map_StartTintTimeline

Start handler: a record of handler n has its counter workA cleared; else the first free record
takes handler n (workA cleared) and the map's tint (mapTint) stops (its components at 0), layer
record 0 getting flags 0x3. A record of handler 3 gets workA 1
================
*/
void Map_StartTintTimeline( s32 n )
{
    progRec_t   *rec;
    s32             slot;
    s32             found;
    s32             other;
    s32             i;

    slot = -1;
    found = -1;
    other = -1;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 && slot == -1 ) {
            slot = i;
        }
        if ( rec->id == n ) {
            found = i;
        }
        if ( rec->id == 3 ) {
            other = i;
        }
    }
    rec = mapRecs;
    if ( found != -1 ) {
        rec[found].workA = 0;
    } else if ( slot != -1 ) {
        rec[slot].id = n;
        rec[slot].anim = NULL;
        rec[slot].workA = 0;
        mainIface->tint->on = 0;
        mainIface->tint->r = 0;
        mainIface->tint->g = 0;
        mainIface->tint->b = 0;
        mainIface->tint->frames = 0;
        mainIface->tint->step = 0;
        mainIface->layers[0]->flags |= 3;
    }
    if ( other != -1 ) {
        mapRecs[other].workA = 1;
    }
}

/*
================
Map_StepTintTimeline

Step handler of Map_StartTintTimeline's record: unless the debug view, a battle, a screen or the
menu is on (a record turned off is freed), a timeline in frames (workA): at 0 the map's tint
(mapTint) starts towards grey 128 and the record viewClip is cleared; at 1080 the fade goes
towards 64, at 1400 towards black; at 1416 towards grey 128 again, viewClip gets 2 and 0x60, 0x60,
and the record of handler 3 has its counter cleared; at 1432 the fade stops at grey 128, layer
record 0 gets flags 0x3 and the record ends
================
*/
void Map_StepTintTimeline( progRec_t *rec )
{
    progRec_t   *other;
    s32             i;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    switch ( rec->workA ) {
    case 0:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 128;
        mainIface->tint->gTo = 128;
        mainIface->tint->bTo = 128;
        mainIface->tint->frames = 0x7D00;
        mainIface->tint->step = 8;
        mainIface->viewClip->state = VIEWCLIP_OFF;
        break;
    case 1080:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 64;
        mainIface->tint->gTo = 64;
        mainIface->tint->bTo = 64;
        mainIface->tint->frames = 0x7D00;
        mainIface->tint->step = 1;
        break;
    case 1400:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 0;
        mainIface->tint->gTo = 0;
        mainIface->tint->bTo = 0;
        mainIface->tint->frames = 32;
        mainIface->tint->step = 1;
        break;
    case 1416:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 128;
        mainIface->tint->gTo = 128;
        mainIface->tint->bTo = 128;
        mainIface->tint->frames = 0x100;
        mainIface->tint->step = 4;
        mainIface->viewClip->state = VIEWCLIP_HELD;
        mainIface->viewClip->w = 0x60;
        mainIface->viewClip->h = 0x60;
        other = mapRecs;
        for ( i = 0; i < 32; i++, other++ ) {
            if ( other->id == 3 ) {
                other->workA = 0;
                break;
            }
        }
        break;
    case 1432:
        mainIface->tint->on = 0;
        mainIface->tint->r = 128;
        mainIface->tint->g = 128;
        mainIface->tint->b = 128;
        mainIface->layers[0]->flags |= 3;
        rec->id = 0;
        break;
    }
    rec->workA++;
}

/*
================
Map_StartKnockBack

Takes the first free record for effect n, without an animation (Map_StepKnockBack)
================
*/
void Map_StartKnockBack( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepKnockBack

Asks main to knock the leader back (MAPREQ_KNOCK_BACK) and ends at once
================
*/
void Map_StepKnockBack( progRec_t *rec )
{
    mainIface->requests = MAPREQ_KNOCK_BACK;
    rec->id = 0;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartHorizon, Map_StepHorizon },
    { Map_StartDiagonalFallers, Map_StepDiagonalFallers },
    { Map_StartLeaderLight, Map_StepLeaderLight },
    { Map_StartTintTimeline, Map_StepTintTimeline },
    { Map_StartKnockBack, Map_StepKnockBack },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

/*
================
Map_SetHurtSound

For a script: a hurting floor sounds with the map's sound 6
================
*/
void Map_SetHurtSound( void )
{
    mainIface->requests = MAPREQ_HURT_SOUND | SND_MAP | 0x6;
}

