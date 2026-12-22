// map_060_de_le_metalica.c -- the program of map 60, De Le Metalica; BIN\CDSTG.BIN entry 60.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xB560 of the program, formerly B560.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg060/map_060_de_le_metalica.h"

/*
================
Map_StartDoubleScroll

Two screen-sized textures behind the map, scrolling at two speeds. Start handler: unless a record
already runs handler 1, takes the first free record for handler n, without an animation and with
both scrolls (workA, y and workC, workD) cleared, and sets up both buffers' two sprites (322
x 242, semi-transparent; the second one without shading) and their draw mode
================
*/
void Map_StartDoubleScroll( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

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
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x65 or 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 2; k++ ) {
                    sprt = &doubleScrolls[buf][k];
                    if ( k == 0 ) {
                        sprt->tag = 4 << 24;
                        setcode( sprt, 0x65 );
                    } else {
                        sprt->tag = 4 << 24;
                        setcode( sprt, 0x67 );
                    }
                    sprt->clut = getClut( 0, 483 );
                    setWH( sprt, 322, 242 );
                }
                setStgDrawMode( &doubleScrollModes[buf], 0, 1, getTPage( 0, 2, 512, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepDoubleScroll

Step handler of Map_StartDoubleScroll's record: unless a battle is on, the buffer's two sprites
and their draw mode into entry 511 of the first ordering table, the second sprite's texture at the
scroll (workA, y) / 16 mod 256, the first's at (workC, workD) / 16 mod 256 (the even part;
the odd pixel moves the sprite instead, as cdstg017's Map_StepScrollScreen); unless the menu is on
both scrolls move with the player's step, 16 per unit, plus 4 and 2
================
*/
void Map_StepDoubleScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    sprt = &doubleScrolls[buf][1];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    u = (s16)( rec->workC / 16 % 256 );
    v = (s16)( rec->workD / 16 % 256 );
    sprt = &doubleScrolls[buf][0];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &doubleScrollModes[buf] );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->workA += mainIface->gameState->player->stepX * 16 + 4;
    rec->y += mainIface->gameState->player->stepZ * 16 + 4;
    rec->workC += mainIface->gameState->player->stepX * 16 + 2;
    rec->workD += mainIface->gameState->player->stepZ * 16 + 2;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartDoubleScroll, Map_StepDoubleScroll },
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
Map_GetPlayerDir

For a script: the direction the player faces
================
*/
s16 Map_GetPlayerDir( void )
{
    return mainIface->gameState->player->dir;
}

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F040);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F088);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F08C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F278);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F27C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F280);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F284);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F288);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F3B4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014F3B8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014FA54);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014FA58);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8014FB14);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152460);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152464);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152468);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8015246C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801524B0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801524B4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801524FC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152508);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152514);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152520);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8015252C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152538);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152544);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152550);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8015255C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152568);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152574);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152580);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_8015258C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_80152598);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525A4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525B0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525BC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525C8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525D8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525DC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525F4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/map_060_de_le_metalica", D_801525F8);
