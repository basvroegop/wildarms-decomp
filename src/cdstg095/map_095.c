// map_095.c -- the program of map 95 (nameless: an event between Ka Dingel and Malduke);
// BIN\CDSTG.BIN entry 95. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x7650 of the program, formerly 7650.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg095/map_095.h"

/*
================
Map_StartTripleScroll

Three screen-sized textures that scroll down at three speeds, under a quad with waves of colour.
Start handler: unless a record already runs handler 1, takes the first free record for handler n
with its three layers' scroll (workA / y, workC / workD, workF / workG), workB and the
three wave phases shadePhase1..shadePhase3 cleared, and sets up both buffers' three semi-transparent
sprites (322 x 242, the CLUTs of rows 481..483), each with its draw mode, and a shaded quad with
the first draw mode again
================
*/
void Map_StartTripleScroll( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    POLY_G4         *poly;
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
            rec->workA = 0;
            rec->y = 0;
            rec->workC = 0;
            rec->workD = 0;
            rec->workF = 0;
            rec->workG = 0;
            rec->workB = 0;
            shadePhase1 = 0;
            shadePhase2 = 0;
            shadePhase3 = 0;
            // RULE-EXCEPTION: R31, setSprt / setPolyG4 and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 (8) and no
            // link, then code 0x67 (0x38)
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &tripleScrolls1[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 16, 481 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &tripleScrollModes1[buf], 0, 1, getTPage( 0, 1, 384, 0 ) );
                sprt = &tripleScrolls2[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 482 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &tripleScrollModes2[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
                sprt = &tripleScrolls3[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 483 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &tripleScrollModes3[buf], 0, 1, getTPage( 0, 1, 512, 0 ) );
                poly = &tripleScrollShades[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &tripleScrollShadeModes[buf], 0, 1, getTPage( 0, 1, 384, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTripleScroll

Step handler of Map_StartTripleScroll's record: unless a battle is on, adds the three layers to the
ordering tables (the first, with its draw mode, to entry 1 of table 3; the other two to entry 511
of table 0), each sprite's texture at its scroll / 16 mod 256 (the even part; the odd pixel moves
the sprite instead), then the shaded quad over the screen, its corners mixing three colour waves
(amplitudes 100, 70 and 45, phases shadePhase1..shadePhase3) faded in by the sine of workB, which
grows by 8 a frame up to 0x400. Unless the menu is on, the three scrolls move down with the
player's z step (16 per unit) plus the speed scriptBlock.mapVars[0], the second layer's at half, the
third's at a sixteenth of it
================
*/
void Map_StepTripleScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    u_long      *ot3;       // ordering table 3
    SPRT        *sprt;
    POLY_G4     *poly;
    s32         x;
    s32         y;
    u_long      u;          // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long      v;
    s32         fade;
    s32         a;
    s32         b;
    s32         c;
    s32         speed;

    ot3 = arg->ot[3];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    sprt = &tripleScrolls1[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot3[1], sprt );
    addPrim( &ot3[1], &tripleScrollModes1[buf] );
    ot = &arg->ot[0][511];
    u = rec->workC / 16 % 256;
    v = rec->workD / 16 % 256;
    sprt = &tripleScrolls2[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &tripleScrollModes2[buf] );
    u = rec->workF / 16 % 256;
    v = rec->workG / 16 % 256;
    sprt = &tripleScrolls3[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &tripleScrollModes3[buf] );
    poly = &tripleScrollShades[buf];
    fade = rec->workB;
    a = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( shadePhase1 ) / 4096;
    b = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( shadePhase2 ) / 4096;
    c = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( shadePhase3 ) / 4096;
    setRGB0( poly, b, 0, a );
    setRGB1( poly, c, 0, a );
    setRGB2( poly, c, 0, a );
    setRGB3( poly, b, 0, a );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    shadePhase1 = ( shadePhase1 + 16 ) & 0x7FF;
    shadePhase2 = ( shadePhase2 + 24 ) & 0x7FF;
    shadePhase3 = ( shadePhase3 + 24 ) & 0x7FF;
    addPrim( ot, poly );
    addPrim( ot, &tripleScrollShadeModes[buf] );
    if ( rec->workB != 0x400 ) {
        rec->workB += 8;
    }
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    speed = mainIface->script->mapVars[0];
    rec->y += speed + ( mainIface->gameState->player->stepZ << 4 );
    rec->workD += speed / 2 + ( mainIface->gameState->player->stepZ << 4 );
    rec->workG += speed / 16 + ( mainIface->gameState->player->stepZ << 4 );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartTripleScroll, Map_StepTripleScroll },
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

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F040);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F088);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F08C);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F254);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8014F258);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_801506BC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_801506C0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_801506C4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_801506C8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_801506FC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_80150700);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_80150704);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_80150718);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/map_095", D_8015071C);
