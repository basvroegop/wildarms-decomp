// D62C.c -- BIN\CDSTG.BIN entry 19, the program of map 19; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg019/D62C.h"

/*
================
func_8015C62C
================
*/
void func_8015C62C( void )
{
    if ( D_8015F634->unk_18->unk_434[0] == 3 ) {
        D_8015F634->unk_18->unk_434[0] = 20;
    }
    if ( D_8015F634->unk_18->unk_434[1] == 3 ) {
        D_8015F634->unk_18->unk_434[1] = 20;
    }
}

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015C684);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015C73C);

/*
================
func_8015C938

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015C938( unk800D2D38_t *rec )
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

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015C988);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015CA58);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015CD24);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015CECC);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D000);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D0E8);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D1CC);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D290);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D49C);

// the handlers main runs, by script argument
unkStageHandler_t D_8015D8BC[6] = {
    { NULL, NULL },
    { func_8015C73C, func_8015CA58 },
    { func_8015CD24, func_8015CECC },
    { func_8015D000, func_8015D000 },
    { func_8015D0E8, func_8015D290 },
    { func_8015D0E8, func_8015D49C },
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
        D_8015D8BC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015D8BC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F040);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F088);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F22C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F230);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F248);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F24C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F580);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F584);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F6B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F6BC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80150364);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80150368);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801504D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540CC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154128);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015412C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154168);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154174);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154180);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015418C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015419C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541EC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541F0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154208);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015420C);
