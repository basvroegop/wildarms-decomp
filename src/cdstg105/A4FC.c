// A4FC.c -- BIN\CDSTG.BIN entry 105, the program of map 105; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg105/A4FC.h"

INCLUDE_ASM("asm/cdstg105/nonmatchings/A4FC", func_801594FC);

INCLUDE_ASM("asm/cdstg105/nonmatchings/A4FC", func_80159610);

// the handlers main runs, by script argument
unkStageHandler_t D_80159B7C[1] = {
    { func_801594FC, func_80159610 },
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
        D_80159B7C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80159B7C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80159894

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80159894( void )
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

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F040);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F088);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F45C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F460);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F4A4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151740);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151744);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151748);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8015174C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151788);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8015178C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151790);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_801517AC);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_801517B0);
