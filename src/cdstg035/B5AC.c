// B5AC.c -- BIN\CDSTG.BIN entry 35, the program of map 35; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg035/B5AC.h"

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015A5AC);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015A770);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015A884);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015AB9C);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015B074);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015B2B4);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015B574);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015B7CC);

// the handlers main runs, by script argument
unkStageHandler_t D_8015BF00[5] = {
    { func_8015A5AC, func_8015A770 },
    { func_8015A884, func_8015AB9C },
    { func_8015B074, func_8015B2B4 },
    { func_8015B574, func_8015B7CC },
    { func_8015A884, func_8015AB9C },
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
        D_8015BF00[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BF00[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015BC80
================
*/
void func_8015BC80( void )
{
    D_8015F634->unk_60 = 0x40040010;
}

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F040);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F088);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F190);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F194);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F198);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F19C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F1A0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F2DC);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F2E0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F8A4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F8A8);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F94C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154078);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015407C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154080);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154084);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154120);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154124);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154148);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015415C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154190);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541B0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541B4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541CC);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541D0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015A59C);
