// D43C.c -- BIN\CDSTG.BIN entry 63, the program of map 63; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg063/D43C.h"

/*
================
func_8015C43C
================
*/
void func_8015C43C( void )
{
    D_8015F634->unk_18->unk_434[0] = 0x3F;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0x300;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0xA04;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 0xC;
    D_8015F634->unk_18->unk_434[1] = 0x3F;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = 0x300;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = 0xE64;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 0xC;
    D_8015F634->unk_18->unk_434[2] = 0x3F;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0x540;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0xB44;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 0xC;
}

/*
================
func_8015C4D8

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015C4D8( s32 kind )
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
func_8015C534

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015C534( void )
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
        id = func_8015C4D8( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
main

The program's entry: this program has no handlers, so it returns at once
================
*/
int main( int argc, char **argv )
{
}

/*
================
func_8015C60C
================
*/
void func_8015C60C( void )
{
    D_8015F634->unk_60 = 0x10040008;
}

/*
================
func_8015C624
================
*/
void func_8015C624( void )
{
    D_8015F634->unk_60 = 0x10000000;
}

/*
================
func_8015C638
================
*/
void func_8015C638( void )
{
    D_8015F634->unk_60 = 0x40040000;
}

/*
================
func_8015C64C

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015C64C( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            if ( !( game->unk_14[id].unk_1 & 0x40 ) ) {
                game->unk_14[id].unk_4 = game->unk_14[id].unk_6;
            }
            game->unk_14[id].unk_8 = game->unk_14[id].unk_A;
        }
    }
}

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F040);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F088);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F44C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F450);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F454);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F650);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F654);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F798);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8014F79C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80150578);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015057C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153220);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153224);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153228);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015322C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153278);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015327C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015330C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015331C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015332C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153348);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153358);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153384);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_801533A0);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_801533B0);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015340C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153454);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153470);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015348C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_801534C8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_801534D8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_801534E8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_801534F8);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153508);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153518);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153528);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015352C);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_80153548);

INCLUDE_RODATA("asm/cdstg063/nonmatchings/D43C", D_8015354C);
