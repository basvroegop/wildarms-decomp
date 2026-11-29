// CBAC.c -- BIN\CDSTG.BIN entry 3, the program of map 3; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg003/CBAC.h"

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015BBAC);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015BDA0);

/*
================
func_8015C038

Gives the record animation record i (resource 403, entry entry, mode unk_1D), at full colour
================
*/
void func_8015C038( unk800D2D38_t *rec, s32 i, s32 mode, s32 entry )
{
    rec->unk_0 = &D_8015D8F0[i];
    rec->unk_0->unk_16 = 0x1008;
    rec->unk_0->unk_1D = mode;
    rec->unk_0->unk_10 = 403;
    rec->unk_0->unk_14 = entry;
    rec->unk_0->unk_2A = 0;
    rec->unk_0->unk_1E = 0x80;
    rec->unk_0->unk_1F = 0x80;
    rec->unk_0->unk_20 = 0x80;
}

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C0B0);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C168);

/*
================
func_8015C318

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015C318( unk800D2D38_t *rec )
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

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C368);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C438);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C704);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C884);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015C9B4);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015CA9C);

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015CB40);

// the handlers main runs, by script argument
unkStageHandler_t D_8015CFE4[5] = {
    { func_8015BBAC, func_8015BDA0 },
    { func_8015C168, func_8015C438 },
    { func_8015C704, func_8015C884 },
    { func_8015C9B4, func_8015C9B4 },
    { func_8015CB40, func_8015C438 },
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
        D_8015CFE4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015CFE4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F040);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F088);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F22C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F230);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F248);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F24C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F580);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F584);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F6C0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F6C4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8015036C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80150370);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_801504D8);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E40);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E44);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E48);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E4C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157ED0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157ED4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157ED8);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157EEC);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157EF0);
