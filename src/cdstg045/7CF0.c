// 7CF0.c -- BIN\CDSTG.BIN entry 45, the program of map 45; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg045/7CF0.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F040);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F088);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1B4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1B8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F2EC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F2F0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F6E0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F6E4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F754);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_801509F8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_801509FC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A00);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A04);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A38);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A3C);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A64);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150AE8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150AF4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150AF8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150B10);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150B14);

/*
================
func_80156CF0
================
*/
s32 func_80156CF0( void )
{
    return mainIface->gameState->player->unk_E0;
}

/*
================
func_80156D18

Init handler: unless a record already runs handler 1, takes the first free record for handler
n and sets up both buffers' quad: semi-transparent (mode 2), texels 48..208 of the page
================
*/
void func_80156D18( s32 n )
{
    s32             i;
    s32             buf;
    progRec_t   *rec;
    POLY_FT4        *poly;

    rec = D_80157750;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = D_80157750;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80157688[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 896, 0 );
                poly->clut = getClut( 0, 489 );
                setUV4( poly, 48, 48, 208, 48, 48, 208, 208, 208 );
            }
            return;
        }
    }
}

/*
================
func_80156DF8

Update handler of func_80156D18's record: unless main's flags 0x60000000, the buffer's quad over
the screen, into entry 1 of the fourth ordering table
================
*/
void func_80156DF8( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;

    ot = &arg->unk_0[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    poly = &D_80157688[buf];
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
}

/*
================
func_80156EA8

Init handler: unless a record already runs handler 2, takes the first free record for handler
n and sets up both buffers' three semi-transparent sprites (one 256 x 240, two 32 x 240, all
from v 8), their draw mode and two texture windows (a 16-wide strip and the whole page)
================
*/
void func_80156EA8( s32 n )
{
    RECT            tw[2] = { { 0, 0, 16, 256 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80157750;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 2 ) {
            return;
        }
    }
    rec = D_80157750;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_801576D8[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 256, 240 );
                setUV0( sprt, 0, 8 );
                sprt = &D_80157700[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                sprt = &D_80157728[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                setStgDrawMode( &D_80158158[buf], 0, 1, getTPage( 0, 2, 896, 0 ) );
                setStgTexWindow( &D_80158170[buf][0], &tw[0] );
                setStgTexWindow( &D_80158170[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
func_80157140

Update handler of func_80156EA8's record: unless main's flags 0x40000000, adds to entry 1 of
ordering table 3 the wide sprite at the screen offset + 32 inside the strip window, the two
narrow ones at 0 and 288 inside the page window, and the draw mode
================
*/
void func_80157140( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         x;
    s32         y;

    ot = &arg->unk_0[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    sprt = &D_801576D8[buf];
    setXY0( sprt, x + 32, y );
    addPrim( ot, sprt );
    addPrim( ot, &D_80158170[buf][1] );
    sprt = &D_80157700[buf];
    setXY0( sprt, x, y );
    addPrim( ot, sprt );
    sprt = &D_80157728[buf];
    setXY0( sprt, x + 288, y );
    addPrim( ot, sprt );
    addPrim( ot, &D_80158170[buf][0] );
    addPrim( ot, &D_80158158[buf] );
}

// the handlers main runs, by script argument
unkStageHandler_t D_80157644[2] = {
    { func_80156D18, func_80156DF8 },
    { func_80156EA8, func_80157140 },
};

/*
================
main

The program's entry, run by main's Exec with argc n: n > 0 runs the init handler of entry n - 1;
n = 0 the update handler of the entry the record WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        D_80157644[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_80157644[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

/*
================
func_801573B0
================
*/
void func_801573B0( void )
{
    mainIface->requests = MAPREQ_PUSH_SOUND | SND_MAP | 0x2;
}

/*
================
func_801573C8
================
*/
void func_801573C8( void )
{
    mainIface->requests = MAPREQ_PUSH_SOUND;
}
