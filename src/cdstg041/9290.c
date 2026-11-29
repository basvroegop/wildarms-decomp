// 9290.c -- BIN\CDSTG.BIN entry 41, the program of map 41; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg041/9290.h"

/*
================
func_80158290
================
*/
s32 func_80158290( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_801582B8

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801582B8( s32 kind )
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
func_80158314

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80158314( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015835C

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_8015835C( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_80158314( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_801582B8( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_801583E8);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80158518);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80158664);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_801587F4);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80158914);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80158A8C);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80158BB8);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80158EC8);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80159000);

/*
================
func_8015911C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_8015911C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80159810;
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
func_80159164
================
*/
void func_80159164( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_8015917C);

/*
================
func_80159240

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80159240( unk800D2D38_t *rec )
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
func_80159290

Update handler: ends the record after 41 frames
================
*/
void func_80159290( unk800D2D38_t *rec )
{
    if ( ++rec->unk_10 > 40 ) {
        rec->unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_801592B8);

INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80159394);

// the handlers main runs, by script argument
unkStageHandler_t D_801597A8[7] = {
    { func_801583E8, func_80158518 },
    { func_801587F4, func_80158914 },
    { func_80158A8C, func_80158BB8 },
    { func_80158EC8, func_80159000 },
    { func_8015911C, func_80159164 },
    { func_801592B8, func_80159394 },
    { NULL, func_80159290 },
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
        D_801597A8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801597A8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F040);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F088);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F08C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F22C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F230);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F234);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F328);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F32C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F460);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F464);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014FCE8);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014FCEC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E64);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E68);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E6C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E70);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151ECC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151ED0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F0C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F1C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F28);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F34);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F58);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F7C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F90);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FA4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FB8);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FC4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FD0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FDC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FF0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152004);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152008);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152020);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152024);
