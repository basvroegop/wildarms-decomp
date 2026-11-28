// 76AC.c -- BIN\CDSTG.BIN entry 118, the program of map 118; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg118/76AC.h"

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_801566AC);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_80156870);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_80156984);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_80156C9C);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_80157174);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_801573B4);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_80157674);

INCLUDE_ASM("asm/cdstg118/nonmatchings/76AC", func_801578CC);

// the handlers main runs, by script argument
unkStageHandler_t D_80158000[5] = {
    { func_801566AC, func_80156870 },
    { func_80156984, func_80156C9C },
    { func_80157174, func_801573B4 },
    { func_80157674, func_801578CC },
    { func_80156984, func_80156C9C },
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
        D_80158000[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158000[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80157D80
================
*/
void func_80157D80( void )
{
    D_8015F634->unk_60 = 0x40040010;
}

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F040);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F088);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F190);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F194);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F198);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F19C);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F1A0);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F2DC);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F2E0);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F8A4);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F8A8);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8014F94C);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154078);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8015407C);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154080);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154084);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154120);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154124);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154148);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8015415C);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_80154190);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_801541B0);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_801541B4);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_801541C4);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_801541C8);

INCLUDE_RODATA("asm/cdstg118/nonmatchings/76AC", D_8015669C);
