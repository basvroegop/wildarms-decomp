// DFF4.c -- BIN\CDSTG.BIN entry 5, the program of map 5; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg005/DFF4.h"

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015CFF4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D054);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D0C4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D10C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D134);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D19C);

/*
================
func_8015D208
================
*/
s32 func_8015D208( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_8015D230

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015D230( s32 kind )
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

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D28C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D310);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D3C0);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D3E8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D61C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D838);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D904);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DAB4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DD40);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DDF8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DF10);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DFBC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F040);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F088);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F7BC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F7C0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F864);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B40);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B44);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B48);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B4C);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BD0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BD4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E008);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E358);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E480);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015EBB8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015EEC0);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F294);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F35C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F44C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F6AC);

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc < 0 ) {
        D_8016012C[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8016012C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8016012C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
