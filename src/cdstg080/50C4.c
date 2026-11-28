// 50C4.c -- BIN\CDSTG.BIN entry 80, the program of map 80; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg080/50C4.h"

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_801540C4);

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_801542E0);

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_801544DC);

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_801545C8);

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_801547EC);

/*
================
func_80154968

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80154968( unk800D2D38_t *rec )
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

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_801549B8);

/*
================
func_80154AAC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80154AAC( s32 kind )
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

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_80154B08);

INCLUDE_ASM("asm/cdstg080/nonmatchings/50C4", func_80154BE0);

// the handlers main runs, by script argument
unkStageHandler_t D_80154FF0[4] = {
    { func_801540C4, func_801542E0 },
    { func_801544DC, func_801545C8 },
    { func_801547EC, func_801549B8 },
    { func_80154B08, func_80154BE0 },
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
        D_80154FF0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80154FF0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F040);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F088);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F21C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F220);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F344);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F348);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F444);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F448);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F45C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_80150180);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_80150184);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_80150188);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8015018C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501D0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501D4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501D8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501E8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501EC);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801540B4);
