// B2F8.c -- BIN\CDSTG.BIN entry 49, the program of map 49; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg049/B2F8.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F040);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F088);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F37C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F380);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F384);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F568);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F56C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F6A0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F6A4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014FFC8);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014FFCC);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_801500D0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CE0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CE4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CE8);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CEC);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152D40);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152D44);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152DB4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152E80);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152E90);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152EA0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152EB0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152EF0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F00);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F10);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F20);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F3C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F4C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F50);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F68);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F6C);

/*
================
func_8015A2F8

The party gathers at the leader: character 0 on its place, 1 and 2 beside it
================
*/
void func_8015A2F8( void )
{
    unkGame_t *game;
    s32 x;
    s32 z;

    game = D_8015F634->unk_18;
    x = game->unk_408->unk_0.unk_4;
    z = game->unk_408->unk_0.unk_8;
    game->unk_434[2] = 49;
    game->unk_434[1] = 49;
    game->unk_434[0] = 49;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = x;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = z;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 12;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = x + 19;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = z + 11;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 18;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = x - 19;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = z + 11;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 6;
}

/*
================
func_8015A39C

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_8015A39C( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015A3E4

Clears flag n of the game's flag words (D_80104570)
================
*/
void func_8015A3E4( s32 n )
{
    D_8015F634->unk_40[n / 32] &= ~( 1 << ( n % 32 ) );
}

/*
================
func_8015A430

Flag n of the game's flag words (D_80104570): -1 if set, else 0
================
*/
s32 func_8015A430( s32 n )
{
    u32 flag;

    flag = D_8015F634->unk_40[n / 32] & ( 1 << ( n % 32 ) );
    return flag ? -1 : 0;
}

/*
================
func_8015A47C

Places each character whose flag 0x487 + id is clear.
R36: an implicit-int definition in the original: retail keeps $v0 (the last flag test) live at
the exit, so it falls off the end with no return, as retail
================
*/
s32 func_8015A47C( void )
{
    if ( func_8015A430( 0x487 ) == 0 ) {
        D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0x280;
        D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0x28C;
        D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 12;
    }
    if ( func_8015A430( 0x488 ) == 0 ) {
        D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = 0x293;
        D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = 0x297;
        D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 18;
    }
    if ( func_8015A430( 0x489 ) == 0 ) {
        D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0x26D;
        D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0x297;
        D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 6;
    }
}

/*
================
func_8015A554

Init handler: takes the first free record for handler n, with its counters cleared and a random
start line (0..236, a multiple of 4), and sets up both buffers' 120 semi-transparent strips and
their texture windows (cdstg059's func_80154DC0 without its handler switch)
================
*/
void func_8015A554( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             strip;

    rec = D_8015E728;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( D_8015F634->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2E once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( strip = 0; strip < 120; strip++ ) {
                    poly = &D_8015C178[buf][strip];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2E );
                    poly->tpage = getTPage( 0, 1, 576, 0 );
                    poly->clut = getClut( 0, 484 );
                }
                setStgTexWindow( &D_8015E6F8[buf][0], &tw[0] );
                setStgTexWindow( &D_8015E6F8[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015A824);

/*
================
func_8015AD2C

Init handler: takes the first free record for handler n, with unk_8 and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode (as cdstg040's func_8015E06C)
================
*/
void func_8015AD2C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_8015E728;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            D_8015F12C = 0;
            D_8015F130 = 0;
            D_8015F134 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015F3B0[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_8015F398[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015ADE8

Update handler of func_8015AD2C's record: unless main's flags 0x40000000, adds the buffer's
screen quad and its draw mode to ordering table 0 (entry 511): its corners' red and blue swing
with the three colour phases, scaled by the record's fade-in unk_8 (up by 8 a frame to 0x400;
cdstg084's func_80155900 without its colour offsets)
================
*/
void func_8015ADE8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    POLY_G4     *poly;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         fade;
    s32         blue;
    s32         red0;
    s32         red1;

    ot = arg->unk_0[0];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    poly = &D_8015F3B0[buf];
    fade = rec->unk_8;
    blue = D_8015F634->rsin( fade ) * 100 / 4096 * D_8015F634->rsin( D_8015F12C ) / 4096;
    red0 = D_8015F634->rsin( fade ) * 70 / 4096 * D_8015F634->rsin( D_8015F130 ) / 4096;
    red1 = D_8015F634->rsin( fade ) * 45 / 4096 * D_8015F634->rsin( D_8015F134 ) / 4096;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    D_8015F12C = ( D_8015F12C + 16 ) & 0x7FF;
    D_8015F130 = ( D_8015F130 + 24 ) & 0x7FF;
    D_8015F134 = ( D_8015F134 + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &D_8015F398[buf] );
    if ( rec->unk_8 != 0x400 ) {
        rec->unk_8 += 8;
    }
}

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B10C);

/*
================
func_8015B354

Init handler: takes the first 30 free records for handler n, without an animation, each with its
number in unk_10 and 10 times it in unk_18, starts its line (func_8015B10C) and sets up both
buffers' semi-transparent line
================
*/
void func_8015B354( s32 n )
{
    unk800D2D38_t   *rec;
    LINE_F2         *line;
    s32             count;
    s32             i;
    s32             buf;

    rec = D_8015E728;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 30 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = count;
            rec->unk_18 = count * 10;
            func_8015B10C( count );
            // RULE-EXCEPTION: R31, setLineF2 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 3 and no link, then code
            // 0x42
            for ( buf = 0; buf < 2; buf++ ) {
                line = &D_8015F3F8[buf][count];
                line->tag = 3 << 24;
                setcode( line, 0x42 );
            }
            count++;
        }
    }
}

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B454);

/*
================
func_8015B7BC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015B7BC( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

/*
================
func_8015B818

Init handler: takes the first free record for handler n, between the actors of kind 87 + script
variables 0 and 1 (their places unk_14, unk_16 and unk_1A, unk_1C, their indexes unk_18 and
unk_1E): its place (unk_8, unk_C) is half way, unk_10 cleared
================
*/
void func_8015B818( s32 n )
{
    unk800D2D38_t   *rec;
    s32             id;
    s32             i;

    rec = D_8015E728;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            id = func_8015B7BC( D_8015F634->unk_44->unk_0[0].n + 87 );
            rec->unk_14 = D_8015F634->unk_2C[id].unk_3C.unk_4;
            rec->unk_16 = D_8015F634->unk_2C[id].unk_3C.unk_8;
            rec->unk_18 = id;
            id = func_8015B7BC( D_8015F634->unk_44->unk_0[1].n + 87 );
            rec->unk_1A = D_8015F634->unk_2C[id].unk_3C.unk_4;
            rec->unk_1C = D_8015F634->unk_2C[id].unk_3C.unk_8;
            rec->unk_1E = id;
            rec->unk_8 = rec->unk_14 + ( rec->unk_1A - rec->unk_14 ) / 2;
            rec->unk_C = rec->unk_16 + ( rec->unk_1C - rec->unk_16 ) / 2;
            rec->unk_10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B96C);

// the handlers main runs, by script argument
unkStageHandler_t D_8015C128[4] = {
    { func_8015A554, func_8015A824 },
    { func_8015AD2C, func_8015ADE8 },
    { func_8015B354, func_8015B454 },
    { func_8015B818, func_8015B96C },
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
    unk800D2D38_t *rec;

    if ( argc != 0 ) {
        D_8015C128[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C128[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
