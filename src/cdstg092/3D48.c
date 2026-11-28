// 3D48.c -- BIN\CDSTG.BIN entry 92, the program of map 92; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg092/3D48.h"

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80152D48);

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80152F08);

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80153018);

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80153104);

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80153220);

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80153410);

/*
================
func_8015355C

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015355C( s32 kind )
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

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_801535B8);

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_80153704);

/*
================
func_80153954

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80153954( unk800D2D38_t *rec )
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

INCLUDE_ASM("asm/cdstg092/nonmatchings/3D48", func_801539A4);

// the handlers main runs, by script argument
unkStageHandler_t D_80153D4C[5] = {
    { func_80152D48, func_80152F08 },
    { func_80153018, func_80153104 },
    { func_80153220, func_80153410 },
    { func_801535B8, func_80153704 },
    { NULL, func_801539A4 },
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
        D_80153D4C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80153D4C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F040);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F088);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F08C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F20C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F210);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F30C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F310);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F32C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8015049C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504A0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504A4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504A8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504D4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504D8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504DC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504EC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504F0);
