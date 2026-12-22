// map_017_ancient_arena.c -- the program of map 17, Ancient Arena; BIN\CDSTG.BIN entry 17.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xCB3C of the program, formerly CB3C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg017/map_017_ancient_arena.h"

/*
================
Map_StartScrollScreen

Start handler: unless a record already runs handler 1, takes the first free record for handler n,
without an animation and with its scroll workA, y cleared, and sets up both buffers' sprite
(322 x 242, semi-transparent) and its draw mode
================
*/
void Map_StartScrollScreen( s32 n )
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
            rec->workA = 0;
            rec->y = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans( sprt, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &scrollScreens[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 488 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &scrollScreenModes[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollScreen

Step handler of Map_StartScrollScreen's record: unless a battle is on, the buffer's sprite and its
draw mode into entry 511 of the first ordering table, its texture at the scroll (workA, y) /
16 mod 256 (the even part; the odd pixel moves the sprite instead); unless the menu is on the
scroll moves with the player's step, 8 per unit
================
*/
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf )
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
    sprt = &scrollScreens[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &scrollScreenModes[buf] );
    if ( mainIface->runFlags & RUNF_MENU ) {
        return;
    }
    rec->workA += mainIface->gameState->player->stepX << 3;
    rec->y += mainIface->gameState->player->stepZ << 3;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartScrollScreen, Map_StepScrollScreen },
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

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F040);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F088);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F08C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F210);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F214);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F218);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F3E4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014F3E8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014FBC8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014FBCC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_8014FCAC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152C58);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152C5C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152C60);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152C64);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152C80);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152CBC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152CC8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152CD4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152CE0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152CEC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152CF8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152D04);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152D10);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152D14);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152D2C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/map_017_ancient_arena", D_80152D30);
