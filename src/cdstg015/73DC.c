// 73DC.c -- BIN\CDSTG.BIN entry 15, the program of map 15; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg015/73DC.h"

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
func_801563FC
================
*/
void func_801563FC( void )
{
    D_8015F634->unk_18->unk_434[0] = 0xF;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0xFFF0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0xFFF0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 0xC;
}

/*
================
func_8015643C

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015643C( void )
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

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F040);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F088);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F124);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F128);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F3E0);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F514);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F518);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F8D4);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8014F8D8);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152714);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152718);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8015271C);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152720);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152724);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152748);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_8015274C);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152750);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152764);

INCLUDE_RODATA("asm/cdstg015/nonmatchings/73DC", D_80152768);
