// map_127.c -- the program of map 127 (nameless: another talk of the demons); BIN\CDSTG.BIN entry
// 127. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x96A0 of the program, formerly 96A0.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg127/map_127.h"

mapIface_t *mainIface = (mapIface_t *)0x80011420;

// the places Map_StartFloaters gives its records
mapPlace_t floaterPlaces[6] = {
    { 16, 478 },
    { 16, 372 },
    { 16, 266 },
    { 304, 478 },
    { 304, 372 },
    { 304, 266 },
};

/*
================
Map_StartScrollBackdrop

Start handler: unless a record already runs handler 1, takes the first free record for handler n
and sets up both buffers' sprite and draw mode
================
*/
void Map_StartScrollBackdrop( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->y = 0;
            rec->workD = 344;
            rec->workF = mainIface->layers[0]->scrollX;
            rec->workG = mainIface->layers[0]->scrollY;
            // RULE-EXCEPTION: R31, setSprt and setShadeTex( sprt, 1 ) store the length alone (sb)
            // and the code twice; retail writes the whole tag word, length 4 and no link, and code
            // 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &scrollBackdrops[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 488 );
                setWH( sprt, 320, 192 );
                setStgDrawMode( &scrollBackdropModes[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollBackdrop

Step handler: keeps the record on the layer, scrolls the sprite's texture down by the record's y
(8 a frame, in 16ths) and adds the sprite, while above the bottom of the screen, and its draw mode
to the ordering table. workD is the top's y on the map (344); the layer's scroll of the last
frame, in workF / workG, is not used
================
*/
void Map_StepScrollBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dy;
    s32     h;
    s32     v;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    dy = rec->workD - mainIface->layers[0]->scrollY;
    rec->workF = mainIface->layers[0]->scrollX;
    rec->workG = mainIface->layers[0]->scrollY;
    v = rec->y / 16 % 256;
    sprt = &scrollBackdrops[buf];
    setXY0( sprt, x, dy + y );
    setUV0( sprt, 0, v );
    h = 240 - dy;
    if ( h > 0 ) {
        setWH( sprt, 320, h );
        addPrim( &ot[511], sprt );
        addPrim( &ot[511], &scrollBackdropModes[buf] );
    }
    rec->y += 8;
}

/*
================
Map_StartFloaters

Start handler: gives the first six free records handler n, a place from floaterPlaces and their own
animation record (resource 400, entry 14)
================
*/
void Map_StartFloaters( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 6 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workA = floaterPlaces[count].x;
            rec->y = floaterPlaces[count].y;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 14;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 240;
            rec->anim->pos.vz = 0;
            count++;
        }
    }
}

/*
================
Map_StepFloaters

Step handler: unless the debug view, a battle, a screen or the menu is on, places the record's
animation at its point on the screen, and moves the point up by one, back down to 488 below 169.
The point is workA / y
================
*/
void Map_StepFloaters( progRec_t *rec )
{
    fldLayer_t      *layer;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->pos.vx = rec->workA - layer->scrollX - 160;
    rec->anim->pos.vy = rec->y - layer->scrollY - 120;
    if ( --rec->y < 169 ) {
        rec->y = 488;
    }
}

/*
================
Map_StartLayerBackdrop

Start handler: unless a record already runs handler 1, takes the first free record for handler n
and sets up both buffers' four sprites and draw mode
================
*/
void Map_StartLayerBackdrop( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->y = 0;
            rec->workD = 344;
            rec->workF = mainIface->layers[0]->scrollX;
            rec->workG = mainIface->layers[0]->scrollY;
            // RULE-EXCEPTION: R31, setSprt and setShadeTex( sprt, 1 ) store the length alone (sb)
            // and the code twice; retail writes the whole tag word, length 4 and no link, and code
            // 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &layerBackdrops[buf][0];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 0, 72 );
                setWH( sprt, 256, 184 );
                sprt = &layerBackdrops[buf][1];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 0, 16 );
                setWH( sprt, 64, 56 );
                sprt = &layerBackdrops[buf][2];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 64, 16 );
                setWH( sprt, 64, 56 );
                sprt = &layerBackdrops[buf][3];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 128, 0 );
                setWH( sprt, 64, 72 );
                setStgDrawMode( &layerBackdropModes[buf], 0, 1, getTPage( 1, 1, 896, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepLayerBackdrop

Step handler: keeps the record on the layer, and adds the sprites still above the bottom of the
screen (by their place below the record's y) and their draw mode to the ordering table. workD is
the top's y on the map (344); the layer's scroll of the last frame, in workF / workG, is not used
================
*/
void Map_StepLayerBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dy;
    s32     h;
    // R36: computed and never used; cdstg074's step handler Map_StepScrollBackdrop makes the
    // same value its sprite's v0. Retail keeps the rounding step of the division (bgez, addiu 15)
    s32     v;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    dy = rec->workD - mainIface->layers[0]->scrollY;
    rec->workF = mainIface->layers[0]->scrollX;
    rec->workG = mainIface->layers[0]->scrollY;
    v = rec->y / 16 % 256;
    h = 240 - dy;
    if ( h > 0 ) {
        sprt = &layerBackdrops[buf][0];
        setWH( sprt, 256, h );
        setXY0( sprt, x, dy + y );
        addPrim( &ot[511], sprt );
    }
    h = 240 - dy;
    if ( h > 0 ) {
        sprt = &layerBackdrops[buf][1];
        setXY0( sprt, x + 256, dy + y );
        addPrim( &ot[511], sprt );
    }
    h = 184 - dy;
    if ( h > 0 ) {
        sprt = &layerBackdrops[buf][2];
        setXY0( sprt, x + 256, dy + 56 + y );
        addPrim( &ot[511], sprt );
    }
    h = 128 - dy;
    if ( h > 0 ) {
        sprt = &layerBackdrops[buf][3];
        setXY0( sprt, x + 256, dy + 112 + y );
        addPrim( &ot[511], sprt );
    }
    addPrim( &ot[511], &layerBackdropModes[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[3] = {
    { Map_StartScrollBackdrop, Map_StepScrollBackdrop },
    { Map_StartFloaters, Map_StepFloaters },
    { Map_StartLayerBackdrop, Map_StepLayerBackdrop },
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

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F040);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F088);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F08C);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F200);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F204);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F4B0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F4B4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_8014F500);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151EE4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151EE8);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151EEC);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151EF0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151F44);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151F48);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151F4C);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151F64);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/map_127", D_80151F68);
