// B2F8.c -- BIN\CDSTG.BIN entry 49, the program of map 49; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg049/B2F8.h"

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015A2F8);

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

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015A47C);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015A554);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015A824);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015AD2C);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015ADE8);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B10C);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B354);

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

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B818);

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015B96C);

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

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8015A2E8);
