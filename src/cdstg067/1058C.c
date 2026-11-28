// 1058C.c -- BIN\CDSTG.BIN entry 67, the program of map 67; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg067/1058C.h"

/*
================
func_8015F58C

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015F58C( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015F5F8);

/*
================
func_8015F6D8

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015F6D8( unk800D2D38_t *rec )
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
func_8015F728

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_8015F728( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_8015F6D8( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015F77C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_8015F77C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80160490;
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
func_8015F7C4
================
*/
void func_8015F7C4( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_8015F7DC

Every party character's unk_4 down by 92, to 1 at the least
================
*/
void func_8015F7DC( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            game->unk_14[id].unk_4 -= 92;
            if ( game->unk_14[id].unk_4 <= 0 ) {
                game->unk_14[id].unk_4 = 1;
            }
        }
    }
}

/*
================
func_8015F850

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_8015F850( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80160490;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015F89C);

/*
================
func_8015F914
================
*/
s32 func_8015F914( void )
{
    return ( D_8015F634->unk_18->unk_408->unk_0.unk_0 & 0x81 ) == 1;
}

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015F948);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F040);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F088);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F3CC);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F3D0);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F3D4);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F518);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8014F51C);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_801500EC);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_801500F0);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80150240);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152C40);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152C44);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152C48);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152C4C);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152CA8);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152CAC);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152D28);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152D4C);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152D70);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152D94);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152DB8);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152DDC);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80152E00);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_8015303C);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80153040);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80153060);

INCLUDE_RODATA("asm/cdstg067/nonmatchings/1058C", D_80153064);

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015FBEC);

// the handlers main runs, by script argument
unkStageHandler_t D_801603B0[5] = {
    { func_8015F5F8, func_8015F728 },
    { func_8015F77C, func_8015F7C4 },
    { func_8015F850, func_8015F89C },
    { NULL, func_8015F948 },
    { NULL, func_8015FBEC },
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
        D_801603B0[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_801603B0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801603B0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015FEF4
================
*/
void func_8015FEF4( void )
{
    D_8015F634->unk_60 = 0x10040006;
}

/*
================
func_8015FF0C
================
*/
void func_8015FF0C( void )
{
    D_8015F634->unk_60 = 0x10000000;
}

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015FF20);

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015FF74);

INCLUDE_ASM("asm/cdstg067/nonmatchings/1058C", func_8015FFF4);
