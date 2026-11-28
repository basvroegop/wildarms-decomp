// 5AA4.c -- BIN\CDSTG.BIN entry 59, the program of map 59; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg059/5AA4.h"

/*
================
func_80154AA4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80154AA4( void )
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

INCLUDE_ASM("asm/cdstg059/nonmatchings/5AA4", func_80154B24);

INCLUDE_ASM("asm/cdstg059/nonmatchings/5AA4", func_80154C10);

INCLUDE_ASM("asm/cdstg059/nonmatchings/5AA4", func_80154DC0);

INCLUDE_ASM("asm/cdstg059/nonmatchings/5AA4", func_801550CC);

// the handlers main runs, by script argument
unkStageHandler_t D_801558C0[2] = {
    { func_80154B24, func_80154C10 },
    { func_80154DC0, func_801550CC },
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
        D_801558C0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801558C0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F040);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F088);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F330);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F334);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F338);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F47C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F480);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F5C4);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014F5C8);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014FC88);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014FC8C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8014FD4C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151238);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8015123C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151240);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151244);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151278);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8015127C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_801512E0);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151304);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151318);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8015133C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151360);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8015137C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151400);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151410);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151420);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151430);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151444);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151450);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151454);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80151468);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_8015146C);

INCLUDE_RODATA("asm/cdstg059/nonmatchings/5AA4", D_80154A94);
