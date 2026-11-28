// B820.c -- BIN\CDSTG.BIN entry 43, the program of map 43; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg043/B820.h"

INCLUDE_ASM("asm/cdstg043/nonmatchings/B820", func_8015A820);

INCLUDE_ASM("asm/cdstg043/nonmatchings/B820", func_8015A8D0);

// the handlers main runs, by script argument
unkStageHandler_t D_8015ADB4[1] = {
    { func_8015A820, func_8015A8D0 },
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
        D_8015ADB4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015ADB4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015AACC

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015AACC( void )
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

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F040);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F088);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F08C);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F31C);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F320);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F444);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F448);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F7CC);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F7D0);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8014F834);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153870);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153874);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153878);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8015387C);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_801538F8);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_801538FC);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153924);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153930);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8015393C);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153948);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153954);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153960);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153964);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_8015397C);

INCLUDE_RODATA("asm/cdstg043/nonmatchings/B820", D_80153980);
