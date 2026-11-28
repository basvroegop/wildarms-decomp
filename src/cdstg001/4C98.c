// 4C98.c -- BIN\CDSTG.BIN entry 1, the program of map 1; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg001/4C98.h"

INCLUDE_ASM("asm/cdstg001/nonmatchings/4C98", func_80153C98);

INCLUDE_ASM("asm/cdstg001/nonmatchings/4C98", func_80153F40);

// the handlers main runs, by script argument
unkStageHandler_t D_801545EC[1] = {
    { func_80153C98, func_80153F40 },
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
        D_801545EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801545EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F040);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F088);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F08C);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F200);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F280);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F284);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FEC0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FECC);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FED0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8015010C);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150110);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150114);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150178);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8015017C);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150180);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801501E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150204);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150224);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150244);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150264);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150284);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801502A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801502C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801502E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150304);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150324);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150344);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150364);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150384);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801503A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801503C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801503E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150404);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150424);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150444);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150464);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150484);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801504A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801504C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801504E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150504);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150508);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150514);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150518);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80153C88);
