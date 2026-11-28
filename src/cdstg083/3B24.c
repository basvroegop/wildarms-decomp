// 3B24.c -- BIN\CDSTG.BIN entry 83, the program of map 83; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg083/3B24.h"

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80152B24);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80152C2C);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80152F44);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_801530C0);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153240);

/*
================
func_80153858

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80153858( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_801538B4);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153988);

/*
================
func_80153A4C

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80153A4C( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 done;

    anim = rec->unk_0;
    done = 0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 ) || anim->unk_18 == 0x8000 ) {
        done = 1;
    }
    return done;
}

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153A9C);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153C70);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153E00);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153EE0);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80153F8C);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80154038);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_801540F4);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_801541A8);

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_8015426C);

// the handlers main runs, by script argument
unkStageHandler_t D_801547FC[8] = {
    { func_80152B24, func_80152C2C },
    { func_801530C0, func_80153240 },
    { func_80153988, func_80153A9C },
    { func_80153C70, func_80153E00 },
    { NULL, func_80153EE0 },
    { NULL, func_80153F8C },
    { func_80154038, func_801540F4 },
    { func_801541A8, func_8015426C },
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
        D_801547FC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801547FC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F040);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F088);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F08C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F20C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F210);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F38C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F390);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506D8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506DC);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506E0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506E4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150740);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150744);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150748);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150758);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8015075C);
