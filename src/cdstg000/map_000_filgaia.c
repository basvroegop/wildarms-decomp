// map_000_filgaia.c -- the program of map 0, Filgaia; BIN\CDSTG.BIN entry 0. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xE03C of the program, formerly E03C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg000/map_000_filgaia.h"

INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F040);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F088);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F08C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0A0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0A4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0C0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0C4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0C8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0CC);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F0D0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F20C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014F210);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014FA94);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014FA98);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014FB90);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8014FB94);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154940);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154944);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154948);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8015494C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154988);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8015498C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154BC8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154BCC);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154BD4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154C9C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154D18);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154D1C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154D24);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154DE8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154E4C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154E74);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154E98);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154EAC);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154EC0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154EDC);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154EF0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154EFC);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F08);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F24);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F64);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F70);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F84);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F90);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154F9C);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154FA8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154FB4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154FC0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154FD4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80154FE8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80155004);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80155010);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80155024);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801550B0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801550C8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801550D4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801552A0);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801552AC);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801552B8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801552C4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801552F4);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_801552F8);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80155310);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_80155314);
INCLUDE_RODATA("asm/cdstg000/nonmatchings/map_000_filgaia", D_8015D024);

/*
================
Map_IsInEarthGolem

For a script: 1 while the player rides the Earth Golem (vehicle kind 2: "Even the Earth Golem
can't penetrate the force field!"), else 0
================
*/
s32 Map_IsInEarthGolem( void )
{
    fldPlayer_t *player;

    player = mainIface->gameState->player;
    if ( player->vehicle != 0 && player->vehicleKind == 2 ) {
        return 1;
    }
    return 0;
}

/*
================
Map_SetStepSound

For a script: the leader's steps sound with the map's sound 2
================
*/
void Map_SetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x2;
}

INCLUDE_ASM("asm/cdstg000/nonmatchings/map_000_filgaia", Map_StartFlightSky);

#ifdef NON_MATCHING
/*
================
Map_StartFlightSky

The sky of the flying vehicle. Start handler: turns every record of handler 1 to handler n; if
there was none, takes the first free record for handler n and sets up both buffers' six textured
quads (their points skyQuadPoints in a row, 64 apart, at y -184, z -16), two texture windows, and
three semi-transparent shaded bands (green-grey and grey fading to black, and a white one) with
their draw modes and points

Parked (registers): retail keeps the -16 of the quads' z in s0 from the quad loop to the second
band's point (a value set in the loop and used after it); here GCC hoists it and puts the code
0x2D in s0 instead
================
*/
void Map_StartFlightSky( s32 n )
{
    RECT            tw[3] = { { 0, 0, 64, 128 }, { 0, 0, 256, 256 }, { 128, 0, 128, 128 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    POLY_G4         *band;
    SVECTOR         *v;
    s32             i;
    s32             count;
    s32             buf;
    s32             k;
    s32             z;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( mapRecs[i].id == 1 ) {
            mapRecs[i].id = n;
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
                for ( k = 0; k < 6; k++ ) {
                    poly = &skyQuads[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 384, 0 );
                    poly->clut = getClut( 112, 481 );
                    v = &skyQuadPoints[k];
                    v->vx = k * 64 - 200;
                    v->vy = -184;
                    v->vz = z = -16;
                }
                setStgTexWindow( &skyWindows[buf][0], &tw[2] );
                setStgTexWindow( &skyWindows[buf][1], &tw[1] );
                band = &skyBands[buf][0];
                band->r0 = band->r1 = 0xE8;
                band->g0 = band->g1 = 0xF0;
                band->b0 = band->b1 = 0xB8;
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                band->r2 = band->g2 = band->b2 = band->r3 = band->g3 = band->b3 = 0;
                skyBandPoints[0].vx = -200;
                skyBandPoints[0].vy = -184;
                skyBandPoints[0].vz = 0;
                setStgDrawMode( &skyModes[buf][0], 0, 1, getTPage( 0, 1, 0, 0 ) );
                band = &skyBands[buf][1];
                band->r0 = band->r1 = 0xAE;
                band->g0 = band->g1 = 0xB4;
                band->b0 = band->b1 = 0x8A;
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                band->r2 = band->g2 = band->b2 = band->r3 = band->g3 = band->b3 = 0;
                skyBandPoints[1].vx = -200;
                skyBandPoints[1].vy = -184;
                skyBandPoints[1].vz = z;
                setStgDrawMode( &skyModes[buf][1], 0, 1, getTPage( 0, 1, 0, 0 ) );
                band = &skyBands[buf][2];
                band->r0 = band->r1 = 0xFF;
                band->g0 = band->g1 = 0xFF;
                band->b0 = band->b1 = 0xFF;
                band->r2 = band->r3 = 0xFF;
                band->g2 = band->g3 = 0xFF;
                band->b2 = band->b3 = 0xFF;
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                skyBandPoints[2].vx = -200;
                skyBandPoints[2].vy = -184;
                skyBandPoints[2].vz = 4;
                setStgDrawMode( &skyModes[buf][2], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}
#endif

INCLUDE_ASM("asm/cdstg000/nonmatchings/map_000_filgaia", Map_StepFlightSky);

#ifdef NON_MATCHING
/*
================
Map_StepFlightSky

Step handler of Map_StartFlightSky's record: unless a battle is on, while the player flies
(vehicle kind 1), projects the shaded bands 0 and 2 (400 wide; band 0's height a quarter of the
view's x turn, band 2 20 deep) into entry 5 of ordering table 4 with their draw modes; unless its
escape is 2 or 3, also band 1 (64 down and 64 deep) and the six textured quads (64 x 48, 128 deep)
into entry 1 of ordering table 0 inside their texture windows, the texture scrolled by the layer's
place (x / 4, y / 8) and the frame count skyTicks / 2; the frame count goes up by one

Parked: byte-exact with a VECTOR that nothing uses, which the user has to decide on: the frame has
16 unread bytes after the SVECTOR, as in all six steps of this template (cdstg001, 038, 073, 084,
125: Map_StepTileGrid, Map_StepHorizon, Map_StepTwinGrids). The band points go through a pointer
(the first field by register, the others by address, as retail), the texture u as one expression
per pair
================
*/
void Map_StepFlightSky( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    fldLayer_t      *layer;
    view_t   *view;
    fldPlayer_t     *player;
    POLY_G4         *band;
    POLY_FT4        *poly;
    u_long          *ot;
    SVECTOR         v;
    // R36, for the user to decide: declared, unused: the frame has 16 unread bytes after v (a
    // VECTOR's size; SVECTOR v[3] gives the same bytes), as in all six steps of this template
    VECTOR          w;
    SVECTOR         *p;
    s32             x;
    s32             y;
    s32             k;

    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    layer = mainIface->layers[0];
    x = layer->scrollX;
    view = layer->view;
    if ( x < 0 ) {
        x = layer->cols * 16 + x % ( layer->cols * 16 );
    }
    y = layer->scrollY;
    if ( y < 0 ) {
        y = layer->rows * 16 + y % ( layer->rows * 16 );
    }
    player = mainIface->gameState->player;
    ot = &arg->ot[4][4];
    if ( player->vehicle != 0 && player->vehicleKind == 1 ) {
        v.vz = 0;
        p = skyBandPoints;
        band = &skyBands[buf][0];
        v.vx = p->vx;
        v.vy = p->vy;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x0 );
        v.vx = p->vx + 400;
        v.vy = p->vy;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x1 );
        v.vx = p->vx;
        v.vy = p->vy - view->rot.vx / 4;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x2 );
        v.vx = p->vx + 400;
        v.vy = p->vy - view->rot.vx / 4;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x3 );
        addPrim( &ot[1], band );
        addPrim( &ot[1], &skyModes[buf][0] );
        p += 2;
        band = &skyBands[buf][2];
        v.vy = p->vy;
        v.vx = p->vx;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x0 );
        v.vx = p->vx + 400;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x1 );
        v.vx = p->vx;
        v.vz = p->vz - 20;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x2 );
        v.vx = p->vx + 400;
        v.vz = p->vz - 20;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x3 );
        addPrim( &ot[1], band );
        addPrim( &ot[1], &skyModes[buf][2] );
    }
    player = mainIface->gameState->player;
    if ( player->escape != 2 && player->escape != 3 && player->vehicle != 0
         && player->vehicleKind == 1 ) {
        p = &skyBandPoints[1];
        band = &skyBands[buf][1];
        v.vx = p->vx;
        v.vy = p->vy;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x0 );
        v.vx = p->vx + 400;
        v.vy = p->vy;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x1 );
        v.vx = p->vx;
        v.vy = p->vy + 64;
        v.vz = p->vz - 64;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x2 );
        v.vx = p->vx + 400;
        v.vy = p->vy + 64;
        v.vz = p->vz - 64;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &band->x3 );
        addPrim( &ot[1], band );
        addPrim( &ot[1], &skyModes[buf][1] );
        ot = arg->ot[0];
        addPrim( &ot[1], &skyWindows[buf][1] );
        for ( k = 0; k < 6; k++ ) {
            p = &skyQuadPoints[k];
            v.vx = p->vx;
            v.vy = p->vy;
            v.vz = p->vz;
            poly = &skyQuads[buf][k];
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
            v.vy = p->vy + 48;
            v.vz = p->vz - 128;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            v.vx = p->vx + 64;
            v.vy = p->vy + 48;
            v.vz = p->vz - 128;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            poly->u0 = poly->u2 = x / 4 % 128 + k % 2 * 64;
            poly->u1 = poly->u3 = x / 4 % 128 + k % 2 * 64 + 64;
            poly->v0 = poly->v1 = ( -skyTicks >> 1 ) + y / 8 & 0x7F;
            poly->v2 = poly->v3 = ( ( -skyTicks >> 1 ) + y / 8 & 0x7F ) + 64;
            addPrim( &ot[1], poly );
        }
        addPrim( &ot[1], &skyWindows[buf][0] );
    }
    skyTicks++;
}
#endif

/*
================
Map_StartWorldDrifters

Three things that drift over the world map. Start handler: starts up to 3 free records with
handler n: random workC (rsin( 0x600 ) times 2..4) and workD (times 1..3; / 1024, times 16), the
slot in workE and a random delay of 1..64 frames in workH, with its own animation record
(resource 402, entry 0, grey 32) at a random place left of the screen (as cdstg005's
Map_StartDrifters)
================
*/
void Map_StartWorldDrifters( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC =
                ( mainIface->rsin( 0x600 ) << 2 ) * ( mainIface->rand() % 3 + 2 ) / 4096 * 16;
            rec->workD =
                ( mainIface->rsin( 0x600 ) << 2 ) * ( mainIface->rand() % 3 + 1 ) / 4096 * 16;
            rec->workE = i;
            count++;
            rec->workH = ( mainIface->rand() & 0x3F ) + 1;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x101A;
            rec->anim->resId = 402;
            rec->anim->entry = 0;
            rec->anim->depth = 1;
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = 184;
            rec->anim->pos.vz = 0;
            rec->anim->r = rec->anim->g = rec->anim->b = 32;
        }
    }
}

/*
================
Map_StepWorldDrifters

Step handler of Map_StartWorldDrifters's records: unless the debug view, a battle, a screen or the
menu is on, the animation's grey follows main's viewZoom (0x90 less half of it); after the delay
workH it drifts by workC / workD (in 1/128) against the player's step; leaving the band y
-184..184 it comes back at the other edge at a random x, leaving x -256..256 (-352..352 while the
player flies: vehicle kind 1) at the other side at a random y, and then takes a new random drift.
The part of the way not yet moved is kept in workF / workG
================
*/
void Map_StepWorldDrifters( progRec_t *rec )
{
    s32 moved;
    s32 limit;
    s32 edge;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->r = rec->anim->g = rec->anim->b = 0x90 - *mainIface->viewZoom / 2;
    if ( rec->workH != 0 ) {
        rec->workH--;
        return;
    }
    rec->workF += rec->workC;
    rec->workG += rec->workD;
    rec->anim->pos.vx += rec->workF >> 7;
    rec->anim->pos.vy -= rec->workG >> 7;
    rec->anim->pos.vx -= mainIface->gameState->player->stepX;
    rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
    moved = 0;
    edge = 184;
    rec->workF &= 0x7F;
    rec->workG &= 0x7F;
    if ( rec->anim->pos.vy < -edge ) {
        moved = 1;
        rec->anim->pos.vx = mainIface->rand() % 320 - 320;
        rec->anim->pos.vy = edge;
    } else if ( rec->anim->pos.vy > edge ) {
        moved = 1;
        rec->anim->pos.vx = mainIface->rand() % 320 - 320;
        rec->anim->pos.vy = -edge;
    }
    limit = 256;
    if ( mainIface->gameState->player->vehicle != 0
         && mainIface->gameState->player->vehicleKind == 1 ) {
        limit = 352;
    }
    if ( rec->anim->pos.vx < -limit ) {
        rec->anim->pos.vx = limit;
        moved++;
        rec->anim->pos.vy = mainIface->rand() % 240;
    } else if ( rec->anim->pos.vx > limit ) {
        rec->anim->pos.vx = -limit;
        moved++;
        rec->anim->pos.vy = mainIface->rand() % 240;
    }
    if ( moved ) {
        rec->workC =
            ( mainIface->rsin( 0x600 ) << 2 ) * ( ( mainIface->rand() & 3 ) + 2 ) / 4096 * 16;
        rec->workD =
            ( mainIface->rsin( 0x600 ) << 2 ) * ( mainIface->rand() % 3 + 1 ) / 4096 * 16;
    }
}

/*
================
Map_StartSwayRisers

Start handler: takes the first eight free records for handler n, each at a random place (x
96..223, y 240..367) with a random sideways step (16..79, either way, in workF) and fall speed
(16..47), a delay of 60 frames and its own animation record (resource 401, entry 3)
================
*/
void Map_StartSwayRisers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workA = ( mainIface->rand() & 0x7F ) + 96;
            rec->y = ( mainIface->rand() & 0x7F ) + 240;
            rec->workC = ( mainIface->rand() & 0x3F ) + 16;
            rec->workF = mainIface->rand() & 1 ? 1 : -1;
            count++;
            rec->workD = ( mainIface->rand() & 0x1F ) + 16;
            rec->workG = 0;
            rec->workB = 60;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 401;
            rec->anim->entry = 3;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 240;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepSwayRisers

Step handler: unless the debug view, a battle, a screen or the menu is on, once the delay workB
has run out, the record falls: x by workC / 16 times workF (workC going down to -96), y by its
speed workD in 16ths (the fraction kept in workG); its animation follows, and the record ends
above y -6. The place is workA / y
================
*/
void Map_StepSwayRisers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( --rec->workB > 0 ) {
        return;
    }
    rec->workB = 0;
    rec->workA -= ( rec->workC >> 4 ) * rec->workF;
    if ( rec->workC > -96 ) {
        rec->workC--;
    }
    rec->workG += rec->workD;
    rec->y -= rec->workG >> 4;
    rec->workG &= 0xF;
    rec->anim->pos.vx = rec->workA - 160;
    rec->anim->pos.vy = rec->y - 120;
    if ( rec->y < -6 ) {
        rec->id = 0;
    }
}

/*
================
Map_ResetPasser

Starts the record over: at a random height (x -120..119 tiles, z 120, in 16ths), with a random
step (x -16..15, z 16..51), a random delay below 300 (workF), and its animation at 208, 120. The
place goes in workA / y, the step in workC / workD
================
*/
void Map_ResetPasser( progRec_t *rec )
{
    rec->workA = ( mainIface->rand() % 240 - 120 ) * 16;
    rec->y = 0x780;
    rec->workC = mainIface->rand() % 32 - 16;
    rec->workD = mainIface->rand() % 36 + 16;
    rec->workF = mainIface->rand() % 300;
    rec->anim->pos.vx = 208;
    rec->anim->pos.vy = 120;
}

/*
================
Map_StartPassers

Two things that pass over the screen of the world map, hidden while the player flies. Start
handler: takes the first two free records for handler n, each started over by Map_ResetPasser and
its delay cleared again, with its own animation record (resource 401, entry 3)
================
*/
void Map_StartPassers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            Map_ResetPasser( rec );
            rec->workF = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 401;
            rec->anim->entry = 3;
            rec->anim->pos.vz = 0;
            count++;
        }
    }
}

/*
================
Map_StepPassers

Step handler of Map_StartPassers's records: unless the debug view, a battle, a screen or the menu
is on. While the player flies (vehicle kind 1), the animation stays off the screen (208, 120);
otherwise, once the delay workF has run out, the record drifts by its step against the player's
step, and starts over by Map_ResetPasser once it is more than 0xB00 / 0x780 off in x / z. The
place is workA / y and the step workC / workD, in 16ths
================
*/
void Map_StepPassers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( mainIface->gameState->player->vehicle != 0
         && mainIface->gameState->player->vehicleKind == 1 ) {
        rec->anim->pos.vx = 208;
        rec->anim->pos.vy = 120;
        return;
    }
    if ( --rec->workF > 0 ) {
        return;
    }
    rec->workF = 0;
    rec->workA = rec->workA + rec->workC - mainIface->gameState->player->stepX * 16;
    rec->y = rec->y - rec->workD - mainIface->gameState->player->stepZ * 16;
    rec->anim->pos.vx = rec->workA / 16;
    rec->anim->pos.vy = rec->y / 16;
    if ( ABS( rec->y ) > 0x780 || ABS( rec->workA ) > 0xB00 ) {
        Map_ResetPasser( rec );
    }
}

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
Map_StartSparkRing

Start handler: takes the first free record for handler n with workA 0, y 8 and workB cleared
================
*/
void Map_StartSparkRing( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // R36: the actor's index is looked up and not used
            Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = 0;
            rec->y = 8;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkRing

Step handler: a record turned off (id < 0) is freed; else every other frame gives the first free
record handler 6 at the record's place plus a step along an angle that turns 0x100 every 2 frames
(in 16ths), moving on by that step, with its own animation record (resource 400, entry script
variable 0 + 32) there (as cdstg073's Map_StepSparkBurst). The spark gets its place in workA / y
and its step in workC / workD
================
*/
void Map_StepSparkRing( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;
    s32             angle;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->workB & 1 ) ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 6;
                angle = rec->workB / 2 * 256 & 0xF00;
                spark->workA = ( rec->workA + mainIface->rcos( angle ) / 512 ) * 16;
                spark->y = ( rec->y + mainIface->rsin( angle ) / 512 ) * 16;
                spark->workB = 0;
                spark->workC = mainIface->rcos( angle ) / 512;
                spark->workD = mainIface->rsin( angle ) / 512;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 0;
                spark->anim->resId = 400;
                spark->anim->entry = mainIface->script->vars[0].n + 32;
                spark->anim->pos.vx = spark->workA / 16;
                spark->anim->pos.vy = spark->y / 16;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepRingSpark

Step handler: moves the record by its step (workC, workD, in 16ths), puts its animation there, and
ends the record after 24 frames. The place is workA / y (in 16ths), the frame count workB
================
*/
void Map_StepRingSpark( progRec_t *rec )
{
    rec->workA += rec->workC;
    rec->y += rec->workD;
    rec->anim->pos.vx = rec->workA / 16;
    rec->anim->pos.vy = rec->y / 16;
    if ( ++rec->workB >= 24 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartActorSpots8

Start handler: takes the first free record for handler n, for the actor of the kind in script
variable 0 (workE), with workB cleared
================
*/
void Map_StartActorSpots8( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workE = Map_FindActor( mainIface->script->vars[0].n );
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepActorSpots8

Step handler of Map_StartActorSpots8's record: every 420 frames puts its actor on one of the eight
spots actorSpots8 at random; the count stops while the party leader is within 16 of the actor
================
*/
void Map_StepActorSpots8( progRec_t *rec )
{
    fldPlace_t          *leader;
    s32                 spot;
    s32                 dx;
    s32                 dz;

    if ( rec->workB == 0 ) {
        spot = mainIface->rand() % 8;
        mainIface->actors[rec->workE].body.x = actorSpots8[spot][0];
        mainIface->actors[rec->workE].body.z = actorSpots8[spot][1];
        rec->workB = 420;
    }
    leader = mainIface->gameState->leader;
    dx = ABS( mainIface->actors[rec->workE].body.x - leader->body.x );
    dz = ABS( mainIface->actors[rec->workE].body.z - leader->body.z );
    if ( dx > 16 || dz > 16 ) {
        rec->workB--;
    }
}

/*
================
Map_StartActorSpots4

Start handler: as Map_StartActorSpots8
================
*/
void Map_StartActorSpots4( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workE = Map_FindActor( mainIface->script->vars[0].n );
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepActorSpots4

Step handler of Map_StartActorSpots4's record: every 300 frames puts its actor on one of the four
spots actorSpots4 at random. workB counts the frames down, workE is the actor's index
================
*/
void Map_StepActorSpots4( progRec_t *rec )
{
    s32 spot;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB == 0 ) {
        spot = mainIface->rand() % 4;
        mainIface->actors[rec->workE].body.x = actorSpots4[spot][0];
        mainIface->actors[rec->workE].body.z = actorSpots4[spot][1];
        rec->workB = 300;
    }
    rec->workB--;
}

/*
================
Map_StartActorSpots10

Start handler: as Map_StartActorSpots8
================
*/
void Map_StartActorSpots10( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workE = Map_FindActor( mainIface->script->vars[0].n );
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepActorSpots10

Step handler of Map_StartActorSpots10's record: every 300 frames puts its actor on one of the ten
spots actorSpots10 at random. workB counts the frames down, workE is the actor's index
================
*/
void Map_StepActorSpots10( progRec_t *rec )
{
    s32 spot;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB == 0 ) {
        spot = mainIface->rand() % 10;
        mainIface->actors[rec->workE].body.x = actorSpots10[spot][0];
        mainIface->actors[rec->workE].body.z = actorSpots10[spot][1];
        rec->workB = 300;
    }
    rec->workB--;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[9] = {
    { Map_StartFlightSky, Map_StepFlightSky },
    { Map_StartWorldDrifters, Map_StepWorldDrifters },
    { Map_StartSwayRisers, Map_StepSwayRisers },
    { Map_StartPassers, Map_StepPassers },
    { Map_StartSparkRing, Map_StepSparkRing },
    { NULL, Map_StepRingSpark },
    { Map_StartActorSpots8, Map_StepActorSpots8 },
    { Map_StartActorSpots4, Map_StepActorSpots4 },
    { Map_StartActorSpots10, Map_StepActorSpots10 },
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

