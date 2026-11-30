// 589C.c -- BIN\CDSTG.BIN entry 22, the program of map 22; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg022/589C.h"

/*
================
func_8015489C

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015489C( void )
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
func_8015491C

Per party character: unk_4 down by 9999, but not below 1; the same for unk_8, except for
character 0
================
*/
void func_8015491C( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            game->unk_14[id].unk_4 -= 9999;
            if ( game->unk_14[id].unk_4 <= 0 ) {
                game->unk_14[id].unk_4 = 1;
            }
            if ( id != 0 ) {
                game->unk_14[id].unk_8 -= 9999;
                if ( game->unk_14[id].unk_8 <= 0 ) {
                    game->unk_14[id].unk_8 = 1;
                }
            }
        }
    }
}

/*
================
main

The program's entry: this program has no handlers, so it returns at once
================
*/
int main( int argc, char **argv )
{
}

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F040);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F088);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F208);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F20C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F29C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_80150450);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_80150454);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_80150458);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8015045C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_80150498);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_8015049C);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_801504A0);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_801504B4);

INCLUDE_RODATA("asm/cdstg022/nonmatchings/589C", D_801504B8);
