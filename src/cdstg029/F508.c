// F508.c -- BIN\CDSTG.BIN entry 29, the program of map 29; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg029/F508.h"

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015E508);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015E778);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015E8BC);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015E9A4);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015EBE8);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015ECD8);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015EF40);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015F118);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015F5B4);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015F730);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015F94C);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015FAFC);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015FD88);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015FE5C);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8015FFF4);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160098);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8016021C);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160268);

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
        D_801610F0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801610F0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160434);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160474);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_801604F0);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_8016056C);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_801605F8);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_801606E0);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_801607D4);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160884);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160964);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160A58);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160B40);

/*
================
func_80160C28

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_80160C28( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160C94);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160D60);

INCLUDE_ASM("asm/cdstg029/nonmatchings/F508", func_80160D78);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F040);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F088);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F08C);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80150350);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80150354);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_801504EC);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80150534);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80150538);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156464);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156468);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_8015646C);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156470);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_801564FC);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156500);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156504);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156520);

INCLUDE_RODATA("asm/cdstg029/nonmatchings/F508", D_80156524);
