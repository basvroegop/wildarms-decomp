// 729C.c -- BIN\CDSTG.BIN entry 23, the program of map 23; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg023/729C.h"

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
func_801562BC

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_801562BC( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_80156328
================
*/
void func_80156328( void )
{
    D_8015F634->unk_18->unk_434[0] = 0x1E;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0xFFF0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0xFFF0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 0xC;
}

/*
================
func_80156368

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80156368( void )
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

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F040);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F088);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014FEE4);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8014FEE8);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80150008);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8015000C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151858);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8015185C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151860);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151864);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151870);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151874);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151878);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_8015188C);

INCLUDE_RODATA("asm/cdstg023/nonmatchings/729C", D_80151890);
