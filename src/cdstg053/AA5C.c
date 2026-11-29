// AA5C.c -- BIN\CDSTG.BIN entry 53, the program of map 53; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg053/AA5C.h"

/*
================
func_80159A5C
================
*/
s32 func_80159A5C( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

INCLUDE_ASM("asm/cdstg053/nonmatchings/AA5C", func_80159A84);

INCLUDE_ASM("asm/cdstg053/nonmatchings/AA5C", func_80159B84);

INCLUDE_ASM("asm/cdstg053/nonmatchings/AA5C", func_80159D28);

INCLUDE_ASM("asm/cdstg053/nonmatchings/AA5C", func_80159E04);

/*
================
func_80159EF4

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80159EF4( unk800D2D38_t *rec )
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
func_80159F44

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_80159F44( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_80159EF4( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80159F98

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80159F98( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015A418;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80159FE0
================
*/
void func_80159FE0( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_80159FF8

Every party character's unk_4 down by 42, to 1 at the least
================
*/
void func_80159FF8( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            game->unk_14[id].unk_4 -= 42;
            if ( game->unk_14[id].unk_4 <= 0 ) {
                game->unk_14[id].unk_4 = 1;
            }
        }
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A3B4[6] = {
    { func_80159A84, func_80159B84 },
    { NULL, func_80159D28 },
    { NULL, func_80159D28 },
    { NULL, func_80159D28 },
    { func_80159E04, func_80159F44 },
    { func_80159F98, func_80159FE0 },
};

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc < 0 ) {
        D_8015A3B4[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A3B4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A3B4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F040);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F088);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F3F8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014FD8C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014FD90);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014FEA0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152554);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152558);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015255C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152560);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801525A4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801525A8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801525F8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152618);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015263C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015265C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015266C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015267C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015268C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015269C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801526AC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801526C8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801526E4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152700);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152710);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152720);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152730);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152734);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015274C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152750);
