// E8D8.c -- BIN\CDSTG.BIN entry 27, the program of map 27; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg027/E8D8.h"

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015D8D8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DB48);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DC8C);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DD74);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DFB8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E0A8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E310);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E4E8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E984);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015EB00);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015ED1C);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015EECC);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F158);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F22C);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F3C4);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F468);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F5EC);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F638);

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
        D_801604C0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801604C0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F804);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F844);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F8C0);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F93C);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F9C8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FAB0);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FBA4);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FC54);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FD34);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FE28);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FF10);

/*
================
func_8015FFF8

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015FFF8( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_80160064);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_80160130);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_80160148);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F040);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F088);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150350);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150354);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_801504EC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150534);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150538);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156464);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156468);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8015646C);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156470);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_801564FC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156500);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156504);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8015651C);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156520);
