// 5CC4.c -- BIN\CDSTG.BIN entry 79, the program of map 79; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg079/5CC4.h"

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80154CC4);

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80154DB8);

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80154F6C);

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_801551EC);

#ifdef NON_MATCHING
/*
================
func_8015533C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015533C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155888;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_8015533C);
#endif

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80155388);

// the handlers main runs, by script argument
unkStageHandler_t D_8015583C[3] = {
    { func_80154CC4, func_80154DB8 },
    { func_80154F6C, func_801551EC },
    { func_8015533C, func_80155388 },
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
        D_8015583C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015583C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80155554

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80155554( void )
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

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F040);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F088);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F29C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150700);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150704);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150708);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8015070C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150760);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150764);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150768);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8015077C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150780);
