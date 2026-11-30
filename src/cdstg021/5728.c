// 5728.c -- BIN\CDSTG.BIN entry 21, the program of map 21; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg021/5728.h"

/*
================
func_80154728

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80154728( void )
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
func_801547A8

Per party character: unk_4 down by 9999, but not below 1; the same for unk_8, except for
character 0
================
*/
void func_801547A8( void )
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

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F040);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F088);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F08C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F208);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F20C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F28C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8014F290);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_801502DC);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_801502E0);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_801502E4);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_801502E8);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_80150324);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_80150328);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_8015032C);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_80150340);

INCLUDE_RODATA("asm/cdstg021/nonmatchings/5728", D_80150344);
