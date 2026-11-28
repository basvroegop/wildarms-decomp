// 7650.c -- BIN\CDSTG.BIN entry 95, the program of map 95; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg095/7650.h"

INCLUDE_ASM("asm/cdstg095/nonmatchings/7650", func_80156650);

INCLUDE_ASM("asm/cdstg095/nonmatchings/7650", func_80156850);

// the handlers main runs, by script argument
unkStageHandler_t D_80157258[1] = {
    { func_80156650, func_80156850 },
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
        D_80157258[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157258[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F040);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F088);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F08C);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F254);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F258);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506BC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506C0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506C4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506C8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506FC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_80150700);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_80150704);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_80150718);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8015071C);
