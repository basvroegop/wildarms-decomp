// C72C.c -- BIN\CDSTG.BIN entry 117, the program of map 117; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg117/C72C.h"

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015B72C);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015B99C);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015BAE0);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015BBC8);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015BE0C);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015BEFC);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015C164);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015C33C);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015C7D8);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015C954);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015CB70);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015CD20);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015CFAC);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D080);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D218);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D2BC);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D440);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D48C);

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
        D_8015E314[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015E314[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D658);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D698);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D714);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D790);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D81C);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D904);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015D9F8);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DAA8);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DB88);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DC7C);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DD64);

/*
================
func_8015DE4C

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015DE4C( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DEB8);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DF84);

INCLUDE_ASM("asm/cdstg117/nonmatchings/C72C", func_8015DF9C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F040);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F088);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150350);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150354);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_801504EC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150534);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150538);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156464);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156468);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8015646C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156470);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_801564FC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156500);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156504);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156518);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8015651C);
