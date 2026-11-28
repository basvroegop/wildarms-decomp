// E03C.c -- BIN\CDSTG.BIN entry 0, the program of map 0; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg000/E03C.h"

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015D03C);

/*
================
func_8015D080
================
*/
void func_8015D080( void )
{
    D_8015F634->unk_60 = 0x10040002;
}

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015D098);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015D4B4);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015DD98);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E028);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E404);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E5C8);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E6B8);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E824);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E910);

/*
================
func_8015EAA0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015EAA0( s32 kind )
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

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015EAFC);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015EB8C);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015EDC8);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015EE48);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015EEC8);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015F020);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015F0A0);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015F198);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015F218);

// the handlers main runs, by script argument
unkStageHandler_t D_8015F694[9] = {
    { func_8015D098, func_8015D4B4 },
    { func_8015DD98, func_8015E028 },
    { func_8015E404, func_8015E5C8 },
    { func_8015E824, func_8015E910 },
    { func_8015EAFC, func_8015EB8C },
    { NULL, func_8015EDC8 },
    { func_8015EE48, func_8015EEC8 },
    { func_8015F020, func_8015F0A0 },
    { func_8015F198, func_8015F218 },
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
        D_8015F694[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015F694[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F040);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F088);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F20C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F210);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FA94);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FA98);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FB90);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FB94);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154940);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154944);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154948);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8015494C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154988);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8015498C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154BC8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154BCC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154BD4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154C9C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154D18);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154D1C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154D24);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154DE8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154E4C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154E74);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154E98);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EAC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EC0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EDC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EF0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EFC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F08);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F24);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F64);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F70);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F84);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F90);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F9C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FA8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FB4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FC0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FD4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FE8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155004);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155010);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155024);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801550B0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801550C8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801550D4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552A0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552AC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552B8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552C4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552F4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552F8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155310);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155314);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8015D024);
