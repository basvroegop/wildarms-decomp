// A800.c -- BIN\CDSTG.BIN entry 65, the program of map 65; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg065/A800.h"

/*
================
func_80159800

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80159800( s32 kind )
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
func_8015985C

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015985C( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_80159800( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_80159914

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_80159914( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_80159800( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

/*
================
func_801599CC

Every actor of kind 0x6E: its unk_3C.unk_26 to 1
================
*/
void func_801599CC( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x6E ) {
            D_8015F634->unk_2C[i].unk_3C.unk_26 = 1;
        }
    }
}

/*
================
func_80159A48

Every actor of kind 0x6E: its unk_3C.unk_26 to 0
================
*/
void func_80159A48( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x6E ) {
            D_8015F634->unk_2C[i].unk_3C.unk_26 = 0;
        }
    }
}

/*
================
func_80159AC0
================
*/
void func_80159AC0( void )
{
    D_8015F634->unk_60 = 0x80040009;
}

/*
================
func_80159AD8

Init handler: takes the first free record for handler n, with unk_8 and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode
================
*/
void func_80159AD8( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_8015A208;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            D_8015AC0C = 0;
            D_8015AC10 = 0;
            D_8015AC14 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015AC38[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_8015AC20[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80159B94

Update handler of func_80159AD8's record: unless main's flags 0x40000000, adds the buffer's
screen quad and its draw mode to ordering table 0 (entry 511): its corners' red and blue swing
with the three colour phases, scaled by the record's fade-in unk_8 (up by 8 a frame to 0x400;
cdstg084's func_80155900 without its colour offsets)
================
*/
void func_80159B94( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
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
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    poly = &D_8015AC38[buf];
    fade = rec->unk_8;
    blue = D_8015F634->rsin( fade ) * 100 / 4096 * D_8015F634->rsin( D_8015AC0C ) / 4096;
    red0 = D_8015F634->rsin( fade ) * 70 / 4096 * D_8015F634->rsin( D_8015AC10 ) / 4096;
    red1 = D_8015F634->rsin( fade ) * 45 / 4096 * D_8015F634->rsin( D_8015AC14 ) / 4096;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    D_8015AC0C = ( D_8015AC0C + 16 ) & 0x7FF;
    D_8015AC10 = ( D_8015AC10 + 24 ) & 0x7FF;
    D_8015AC14 = ( D_8015AC14 + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &D_8015AC20[buf] );
    if ( rec->unk_8 != 0x400 ) {
        rec->unk_8 += 8;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A1D0[1] = {
    { func_80159AD8, func_80159B94 },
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
        D_8015A1D0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A1D0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F040);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F088);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F08C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F2E0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F2E4);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F2E8);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F2EC);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F2F0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F42C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014F430);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014FC48);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014FC4C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014FE44);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8014FE48);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_801510A8);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8015245C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152460);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152464);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152468);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_801524BC);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_801524C0);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152518);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152528);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8015253C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8015254C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152658);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_8015265C);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152674);

INCLUDE_RODATA("asm/cdstg065/nonmatchings/A800", D_80152678);
