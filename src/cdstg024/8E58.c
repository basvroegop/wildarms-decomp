// 8E58.c -- BIN\CDSTG.BIN entry 24, the program of map 24; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg024/8E58.h"

INCLUDE_ASM("asm/cdstg024/nonmatchings/8E58", func_80157E58);

INCLUDE_ASM("asm/cdstg024/nonmatchings/8E58", func_80157F20);

// the handlers main runs, by script argument
unkStageHandler_t D_80158368[1] = {
    { func_80157E58, func_80157F20 },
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
        D_80158368[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158368[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F040);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F088);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F08C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F10C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F110);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F114);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F2A8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F5D8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D84);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D88);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D8C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D90);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DEC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DF0);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DF4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151E0C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151E10);
