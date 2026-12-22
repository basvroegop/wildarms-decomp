// map_059_forest_prison.c -- the program of map 59, Forest Prison; BIN\CDSTG.BIN entry 59.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5AA4 of the program, formerly 5AA4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg059/map_059_forest_prison.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F040);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F088);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F08C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F330);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F334);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F338);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F47C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F480);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F5C4);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014F5C8);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014FC88);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014FC8C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8014FD4C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151238);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8015123C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151240);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151244);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151278);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8015127C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_801512E0);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151304);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151318);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8015133C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151360);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8015137C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151400);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151410);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151420);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151430);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151444);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151450);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151454);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_80151468);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/map_059_forest_prison", D_8015146C);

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

/*
================
Map_StartScrollScreen

Start handler: unless a record already runs handler 1, takes the first free record for handler n,
without an animation and with its scroll workA, y cleared, and sets up both buffers' sprite
(322 x 242, semi-transparent mode 1, unshaded) and its draw mode (as cdstg017's
Map_StartScrollScreen)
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
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &scrollScreens[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 484 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &scrollScreenModes[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollScreen

Step handler of Map_StartScrollScreen's record: unless a battle is on, the buffer's sprite and its
draw mode into entry 1 of ordering table 3, its texture at the scroll (workA, y) / 16 mod 256
(the even part; the odd pixel moves the sprite instead, as cdstg017's Map_StepScrollScreen);
unless the menu is on the scroll moves with the player's step, 16 per unit, plus 8 in x and z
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

    ot = &arg->ot[3][1];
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
    rec->workA += mainIface->gameState->player->stepX * 16 + 8;
    rec->y += mainIface->gameState->player->stepZ * 16 + 8;
}

/*
================
Map_StartWaveStrips

Start handler: records that run handler 2 switch to handler n; else takes the first free record
for handler n, with its counters cleared and a random start line (0..236, a multiple of 4), and
sets up both buffers' 120 semi-transparent textured strips and their texture windows (as
cdstg035's Map_StartWaveStrips)
================
*/
void Map_StartWaveStrips( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( mapRecs[i].id == 2 ) {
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
            rec->workF = 0;
            rec->workG = 0;
            rec->workE = 0;
            rec->workH = ABS( mainIface->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, as cdstg035's Map_StartWaveStrips
                for ( count = 0; count < 120; count++ ) {
                    poly = &waveStrips[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 576, 0 );
                    poly->clut = getClut( 0, 484 );
                }
                setStgTexWindow( &waveStripWindows[buf][0], &tw[0] );
                setStgTexWindow( &waveStripWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg059/nonmatchings/map_059_forest_prison", Map_StepWaveStrips);

#ifdef NON_MATCHING
/*
================
Map_StepWaveStrips

Step handler of Map_StartWaveStrips' record: cdstg035's wave (Map_StepWaveStrips), every other
strip for handler 3. Parked, 10 words off (2026-12-02): the strip's upper line as a local y = i *
2 set before the odd test and the lower line as ( i + 1 ) * 2 give retail's induction variables
(only i * 2 + 2 is reduced; i * 2 is computed afresh before the test). Left: retail's v2 is
rec->workG / 2 + ( i + 1 ) with i + 1 computed afresh; spelled so, GCC combines that i + 1 with
the two inside the lower lines and reduces it (-dL: worth while with three, not with two); without
the grouping it adds i, then 1. The record counts the frames in workE, the phases in workF /
workG; the start line is workH
================
*/
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;

    ot = &arg->ot[4][4];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( ot, &waveStripWindows[buf][1] );
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
        if ( !( ++rec->workE & 0xF ) ) {
            rec->workH = ( rec->workH + 4 ) % 240;
        }
        rec->workF++;
        rec->workF %= 256;
        rec->workG++;
        rec->workG %= 256;
    }
    step = 2;
    if ( rec->id == 3 ) {
        step = 1;
    }
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = mainIface->rsin( ( ( rec->workF + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &waveStrips[buf][i];
        if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
            y = i * 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = ( i + 1 ) * 2;
            } else if ( ( y + rec->workH ) % 240 < ( ( i + 1 ) * 2 + rec->workH ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->workH ) % 240;
                poly->y2 = poly->y3 = ( ( i + 1 ) * 2 + rec->workH ) % 240;
            }
            poly->u0 = poly->u2 = rec->workF / 2;
            poly->u1 = poly->u3 = rec->workF / 2 + 127;
            poly->v0 = poly->v1 = rec->workG / 2 + i;
            poly->v2 = poly->v3 = rec->workG / 2 + i + 1;
        }
        addPrim( ot, poly );
    }
    addPrim( ot, &waveStripWindows[buf][0] );
}
#endif

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartScrollScreen, Map_StepScrollScreen },
    { Map_StartWaveStrips, Map_StepWaveStrips },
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
