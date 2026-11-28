// E554.c -- BIN\CDSTG.BIN entry 32, the program of map 32; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg032/E554.h"

/*
================
func_8015D554

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015D554( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015D5C0
================
*/
void func_8015D5C0( void )
{
    D_8015F634->unk_18->unk_434[0] = 0x1E;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0xFFF0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0xFFF0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 0xC;
}

/*
================
func_8015D600

Every actor of kind 0x3A, 0x7C: its unk_64 to 0
================
*/
void func_8015D600( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( kind == 0x3A || kind == 0x7C ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

/*
================
func_8015D684

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015D684( s32 kind )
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

INCLUDE_ASM("asm/cdstg032/nonmatchings/E554", func_8015D6E0);

INCLUDE_ASM("asm/cdstg032/nonmatchings/E554", func_8015D7AC);

// the handlers main runs, by script argument
unkStageHandler_t D_8015DBA8[1] = {
    { func_8015D6E0, func_8015D7AC },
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
        D_8015DBA8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015DBA8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F040);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F088);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F08C);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014FEE4);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8014FEE8);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_80150008);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_8015000C);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589B4);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589B8);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589BC);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589C0);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589F4);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589F8);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_801589FC);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_80158A10);

INCLUDE_RODATA("asm/cdstg032/nonmatchings/E554", D_80158A14);
