// map_105_adlehyde_ruins.c -- the program of map 105 (nameless: the ruins under Adlehyde Castle);
// BIN\CDSTG.BIN entry 105. Boundaries and evidence: reports/overlays.md.
// Text at offset 0xA4FC of the program, formerly A4FC.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg105/map_105_adlehyde_ruins.h"

/*
================
Map_StartMiddleShade

The middle of the screen darkens (subtracted), as much as script variable 0 says. Start handler:
takes the first free record for handler n, without an animation, and sets up both buffers' two
semi-transparent shaded quads (the left one black on its left edge and grey 0xC0 on its right, the
right one the other way round) and their draw mode
================
*/
void Map_StartMiddleShade( s32 n )
{
    progRec_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &middleShades[buf][0];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0, 0, 0 );
                setRGB1( poly, 0xC0, 0xC0, 0xC0 );
                setRGB2( poly, 0, 0, 0 );
                setRGB3( poly, 0xC0, 0xC0, 0xC0 );
                poly = &middleShades[buf][1];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0xC0, 0xC0, 0xC0 );
                setRGB1( poly, 0, 0, 0 );
                setRGB2( poly, 0xC0, 0xC0, 0xC0 );
                setRGB3( poly, 0, 0, 0 );
                setStgDrawMode( &middleShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepMiddleShade

Step handler of Map_StartMiddleShade's record: unless a battle or a screen is on, the buffer's two
halves of the screen and their draw mode into entry 1 of the third ordering table, their bright
edges at grey 48 times script variable 0. A record with a negative id ends
================
*/
void Map_StepMiddleShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    ot = &arg->ot[2][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    poly = &middleShades[buf][0];
    c = mainIface->script->vars[0].n * 48;
    setRGB0( poly, 0, 0, 0 );
    setRGB1( poly, c, c, c );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, c, c, c );
    setXY4( poly, x, y, x + 160, y, x, y + 240, x + 160, y + 240 );
    addPrim( ot, poly );
    poly = &middleShades[buf][1];
    setRGB0( poly, c, c, c );
    setRGB1( poly, 0, 0, 0 );
    setRGB2( poly, c, c, c );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x + 160, y, x + 320, y, x + 160, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &middleShadeModes[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartMiddleShade, Map_StepMiddleShade },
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
Map_HealParty

For a script: gives every character of the party its HP (unless it has Disease) and MP back
================
*/
void Map_HealParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            if ( !( game->chars[id].states & 0x40 ) ) {
                game->chars[id].hp = game->chars[id].maxHp;
            }
            game->chars[id].mp = game->chars[id].maxMp;
        }
    }
}

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F040);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F088);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F08C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F45C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F460);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8014F4A4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_80151740);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_80151744);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_80151748);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8015174C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_80151788);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_8015178C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_80151790);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_801517AC);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/map_105_adlehyde_ruins", D_801517B0);
