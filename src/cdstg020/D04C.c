// D04C.c -- BIN\CDSTG.BIN entry 20, the program of map 20; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg020/D04C.h"

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C04C);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C240);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C4D8);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C580);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C6C4);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C710);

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
        D_8015CF3C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015CF3C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015CA58);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015CA98);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015CAB0);

/*
================
func_8015CBC4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015CBC4( void )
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

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F040);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F088);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F22C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F230);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F248);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F24C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F580);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F584);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F6C0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F6C4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801502DC);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801502E0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80150438);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582E0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582E4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582E8);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582EC);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158370);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158374);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158378);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8015838C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158390);
