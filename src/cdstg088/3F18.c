// 3F18.c -- BIN\CDSTG.BIN entry 88, the program of map 88; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg088/3F18.h"

/*
================
func_80152F18

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80152F18( s32 kind )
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

INCLUDE_ASM("asm/cdstg088/nonmatchings/3F18", func_80152F74);

INCLUDE_ASM("asm/cdstg088/nonmatchings/3F18", func_801530AC);

INCLUDE_ASM("asm/cdstg088/nonmatchings/3F18", func_8015318C);

/*
================
func_801532DC

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_801532DC( unk800D2D38_t *rec )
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

/*
================
func_8015332C

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_8015332C( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_801532DC( rec ) ) {
        rec->unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdstg088/nonmatchings/3F18", func_80153380);

INCLUDE_ASM("asm/cdstg088/nonmatchings/3F18", func_8015343C);

INCLUDE_ASM("asm/cdstg088/nonmatchings/3F18", func_80153648);

// the handlers main runs, by script argument
unkStageHandler_t D_801539E0[4] = {
    { func_80152F74, func_801530AC },
    { func_8015318C, func_8015332C },
    { func_80153380, func_8015343C },
    { NULL, func_80153648 },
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
        D_801539E0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801539E0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F040);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F088);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F08C);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F20C);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F210);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506A0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506A4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506A8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506AC);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506D0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506D4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506D8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506E8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506EC);
