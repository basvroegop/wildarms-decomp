// BC58.c -- BIN\CDSTG.BIN entry 13, the program of map 13; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg013/BC58.h"

INCLUDE_ASM("asm/cdstg013/nonmatchings/BC58", func_8015AC58);

INCLUDE_ASM("asm/cdstg013/nonmatchings/BC58", func_8015AC6C);

INCLUDE_ASM("asm/cdstg013/nonmatchings/BC58", func_8015ACE4);

/*
================
main

The program's entry: this program has no handlers, so it returns at once
================
*/
int main( int argc, char **argv )
{
}

/*
================
func_8015AD2C

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015AD2C( void )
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

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F040);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F088);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F08C);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F148);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F14C);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F170);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F174);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F2A4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F780);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8014F784);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_80155478);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_8015547C);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_80155480);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_80155484);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_801554C8);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_801554CC);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_801554D0);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_801554E4);

INCLUDE_RODATA("asm/cdstg013/nonmatchings/BC58", D_801554E8);
