// 83FC.c -- BIN\CDSTG.BIN entry 38, the program of map 38; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg038/83FC.h"

/*
================
func_801573FC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801573FC( s32 kind )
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

/*
================
func_80157458

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80157458( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_801574A0

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_801574A0( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_80157458( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_801573FC( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_8015752C);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_80157B24);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_8015846C);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_801586F4);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_80158844);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_801589A8);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_80158B04);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_80158C2C);

/*
================
func_80158E88

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80158E88( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_801592F8;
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
func_80158ED0
================
*/
void func_80158ED0( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_801592A0[5] = {
    { func_8015752C, func_80157B24 },
    { func_8015846C, func_801586F4 },
    { func_80158844, func_801589A8 },
    { func_80158B04, func_80158C2C },
    { func_80158E88, func_80158ED0 },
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
        D_801592A0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801592A0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80158F98
================
*/
void func_80158F98( void )
{
    D_8015F634->unk_60 = 0x80040006;
}

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F040);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F088);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F190);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F194);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F198);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F3CC);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F3D0);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F4FC);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F500);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014FA24);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014FA28);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151110);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151114);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151118);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015111C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151158);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015115C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151180);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015118C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151198);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511A4);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511B0);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511F8);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511FC);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151214);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151218);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801573E4);
