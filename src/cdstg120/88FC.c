// 88FC.c -- BIN\CDSTG.BIN entry 120, the program of map 120; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg120/88FC.h"

/*
================
func_801578FC

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_801578FC( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_80157968);

/*
================
func_80157A48

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80157A48( unk800D2D38_t *rec )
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
func_80157A98

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_80157A98( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_80157A48( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80157AEC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80157AEC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158800;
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
func_80157B34
================
*/
void func_80157B34( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_80157B4C

Every party character's unk_4 down by 92, to 1 at the least
================
*/
void func_80157B4C( void )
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
func_80157BC0

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80157BC0( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158800;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_80157C0C);

/*
================
func_80157C84
================
*/
s32 func_80157C84( void )
{
    return ( D_8015F634->unk_18->unk_408->unk_0.unk_0 & 0x81 ) == 1;
}

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_80157CB8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F040);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F088);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3CC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3D0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3D4);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F518);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F51C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_801500EC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_801500F0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80150240);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C40);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C44);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C48);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C4C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152CA8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152CAC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D28);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D4C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D70);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D94);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152DB8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152DDC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152E00);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8015303C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80153040);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80153054);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80153058);

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_80157F5C);

// the handlers main runs, by script argument
unkStageHandler_t D_80158720[5] = {
    { func_80157968, func_80157A98 },
    { func_80157AEC, func_80157B34 },
    { func_80157BC0, func_80157C0C },
    { NULL, func_80157CB8 },
    { NULL, func_80157F5C },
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
        D_80158720[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_80158720[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158720[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80158264
================
*/
void func_80158264( void )
{
    D_8015F634->unk_60 = 0x10040006;
}

/*
================
func_8015827C
================
*/
void func_8015827C( void )
{
    D_8015F634->unk_60 = 0x10000000;
}

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_80158290);

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_801582E4);

INCLUDE_ASM("asm/cdstg120/nonmatchings/88FC", func_80158364);
