// C528.c -- BIN\CDSTG.BIN entry 14, the program of map 14; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg014/C528.h"

/*
================
func_8015B528

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015B528( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B594);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B5BC);

/*
================
func_8015B5D4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015B5D4( void )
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

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B654);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B704);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B750);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B7B8);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B804);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B86C);

INCLUDE_ASM("asm/cdstg014/nonmatchings/C528", func_8015B920);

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
        D_8015BD5C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BD5C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F040);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F088);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F08C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F160);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F164);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F318);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F31C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F450);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F454);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F9E8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8015591C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155920);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155924);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155928);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8015598C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155990);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155994);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_801559AC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_801559B0);
