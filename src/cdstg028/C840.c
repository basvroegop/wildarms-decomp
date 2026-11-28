// C840.c -- BIN\CDSTG.BIN entry 28, the program of map 28; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg028/C840.h"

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
func_8015B860
================
*/
void func_8015B860( void )
{
    D_8015F634->unk_18->unk_434[2] = 0x1C;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0xC8;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0x980;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 0xC;
}

/*
================
func_8015B8A0

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015B8A0( void )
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

/*
================
func_8015B920

Character 2: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015B920( void )
{
    unkGame_t *game;

    game = D_8015F634->unk_18;
    if ( !( game->unk_14[2].unk_1 & 0x40 ) ) {
        game->unk_14[2].unk_4 = game->unk_14[2].unk_6;
    }
    game->unk_14[2].unk_8 = game->unk_14[2].unk_A;
}

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F040);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F088);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F08C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F244);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F248);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F24C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F360);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F364);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F4A0);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014F4A4);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8014FFE8);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80150024);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8015612C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156130);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156134);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156138);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156144);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156148);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_8015614C);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156160);

INCLUDE_RODATA("asm/cdstg028/nonmatchings/C840", D_80156164);
