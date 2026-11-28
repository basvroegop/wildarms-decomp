// 76AC.c -- BIN\CDSTG.BIN entry 55, the program of map 55; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg055/76AC.h"

/*
================
func_801566AC
================
*/
s32 func_801566AC( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

INCLUDE_ASM("asm/cdstg055/nonmatchings/76AC", func_801566D4);

INCLUDE_ASM("asm/cdstg055/nonmatchings/76AC", func_80156750);

// the handlers main runs, by script argument
unkStageHandler_t D_80156B68[1] = {
    { func_801566D4, func_80156750 },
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
        D_80156B68[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156B68[ABS( rec->unk_4 ) - 1].unk_4( rec );
        }
    }
}

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F040);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F088);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F128);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F12C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F130);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F134);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F138);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F264);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F268);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F504);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8014F508);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_80150450);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_80150454);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_80150458);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8015045C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_80150470);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_80150474);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_80150488);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_8015049C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_801504A8);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_801504B4);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_801504C0);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_801504C4);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_801504DC);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/76AC", D_801504E0);
