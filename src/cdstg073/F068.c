// F068.c -- BIN\CDSTG.BIN entry 73, the program of map 73; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg073/F068.h"

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E068);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E154);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E2A0);

/*
================
func_8015E348
================
*/
void func_8015E348( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E364);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E450);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E4F0);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E8BC);

#ifdef NON_MATCHING
/*
================
func_8015EEDC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_8015EEDC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015F590;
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
INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015EEDC);
#endif

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015EF28);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015F19C);

// the handlers main runs, by script argument
unkStageHandler_t D_8015F530[6] = {
    { func_8015E068, func_8015E154 },
    { func_8015E2A0, func_8015E348 },
    { func_8015E364, func_8015E450 },
    { func_8015E4F0, func_8015E8BC },
    { func_8015EEDC, func_8015EF28 },
    { NULL, func_8015F19C },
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
        D_8015F530[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015F530[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F040);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F088);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F08C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F214);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F218);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F34C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F350);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151888);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015188C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151890);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151894);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151920);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151924);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151928);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151948);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015194C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015E050);
