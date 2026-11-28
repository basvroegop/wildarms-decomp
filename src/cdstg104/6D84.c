// 6D84.c -- BIN\CDSTG.BIN entry 104, the program of map 104; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg104/6D84.h"

#ifdef NON_MATCHING
/*
================
func_80155D84

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80155D84( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80156AF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80155D84);
#endif

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80155DD0);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156118);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_801561C8);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156434);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_801565B8);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156688);

// the handlers main runs, by script argument
unkStageHandler_t D_80156AA8[4] = {
    { func_80155D84, func_80155DD0 },
    { NULL, func_80156118 },
    { func_801561C8, func_80156434 },
    { func_801565B8, func_80156688 },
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
        D_80156AA8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156AA8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F040);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F088);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F210);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F26C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F270);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A44);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A48);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A4C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A50);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A54);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A58);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A6C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A70);
