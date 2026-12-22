// map_070_the_abyss.c -- the program of map 70, The Abyss; BIN\CDSTG.BIN entry 70. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xD6A0 of the program, formerly D6A0.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg070/map_070_the_abyss.h"

/*
================
Map_StartLeaderLight

Start handler: a record already running handler |n| takes n (a negative n turns it off) with workA
cleared. Else the first free record takes n, without an animation and with workA cleared, and the
first time (leaderLightReady) both buffers' two semi-transparent quads are set up: 96 x 96 texels
each, side by side in the texture, the first in mode 2 and the second in mode 1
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
            if ( leaderLightReady != 0 ) {
                return;
            }
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F or 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &leaderLights[buf][0];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 640, 256 );
                poly->clut = getClut( 0, 496 );
                setUV4( poly, 0, 0, 96, 0, 0, 96, 96, 96 );
                poly = &leaderLights[buf][1];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 640, 256 );
                poly->clut = getClut( 0, 496 );
                setUV4( poly, 96, 0, 192, 0, 96, 96, 192, 96 );
            }
            leaderLightReady = 1;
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

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartLeaderLight, Map_StepLeaderLight },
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

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F040);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F088);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F08C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F210);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F214);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F218);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F26C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F270);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F39C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014F3A0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014FA2C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014FA30);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014FBBC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8014FBC0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151354);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151358);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8015135C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151360);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151384);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151388);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_801513C0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_801513CC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_801513D8);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_801513E4);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_801513F0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_801513FC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151408);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151414);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151420);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8015142C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151438);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151444);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151450);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8015145C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151468);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8015146C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_8015148C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/map_070_the_abyss", D_80151490);
