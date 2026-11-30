// C528.c -- BIN\CDSTG.BIN entry 14, the program of map 14; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg014/C528.h"

/*
================
func_8015B528

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015B528( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015B594
================
*/
void func_8015B594( void )
{
    D_8015F634->unk_18->unk_414[0].unk_0 |= 4;
}

/*
================
func_8015B5BC
================
*/
void func_8015B5BC( void )
{
    D_8015F634->unk_60 = 0x40040001;
}

/*
================
func_8015B5D4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015B5D4( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            if ( !( game->unk_14[id].unk_1 & 0x40 ) ) {
                game->unk_14[id].unk_4 = game->unk_14[id].unk_6;
            }
            game->unk_14[id].unk_8 = game->unk_14[id].unk_A;
        }
    }
}

/*
================
func_8015B654
================
*/
void func_8015B654( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( kind >= 0x2F ) {
            D_8015F634->unk_2C[i].unk_3C.unk_18 = 0;
            D_8015F634->unk_2C[i].unk_3C.unk_1A = -4;
            D_8015F634->unk_2C[i].unk_3C.unk_1C = 16;
            D_8015F634->unk_2C[i].unk_3C.unk_1E = 16;
        }
    }
}

/*
================
func_8015B704

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015B704( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015BDA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015B750
================
*/
void func_8015B750( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( D_8015F634->rand() & 0xFF ) ) {
        D_8015F634->unk_60 = 0x0104000A;
    }
}

/*
================
func_8015B7B8

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015B7B8( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015BDA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015B804
================
*/
void func_8015B804( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( D_8015F634->rand() & 0xFF ) ) {
        D_8015F634->unk_60 = 0x0104000B;
    }
}

/*
================
func_8015B86C

Init handler: takes the first free record for handler n, at brightness 0x200 (unk_14) with
unk_18 cleared and no animation, and starts main's colour fade from dark (32, 32, 128)
================
*/
void func_8015B86C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015BDA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = 0x200;
            rec->unk_18 = 0;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 32;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 32;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015B920

Update handler of func_8015B86C's record: unless main's flags 0xE0000004, the brightness unk_14
goes up by 3 a frame, and the first two components of main's colour fade follow it (/ 16); at
0x600 main's flags word unk_60 is set to 0x01060008 once (unk_18). At 0x800 the record ends and
the fade stops at grey 128. Layer record 0 gets flags 0x3
================
*/
void func_8015B920( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_14 >= 0x800 ) {
        rec->unk_4 = 0;
        D_8015F634->unk_34->unk_0 = 0;
        D_8015F634->unk_34->unk_2 = 0;
        D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
        D_8015F634->unk_1C[0]->unk_0 |= 3;
        return;
    }
    rec->unk_14 += 3;
    if ( rec->unk_14 >= 0x600 && rec->unk_18 == 0 ) {
        rec->unk_18 = 1;
        D_8015F634->unk_60 = 0x01060008;
    }
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = D_8015F634->unk_34->unk_A =
        D_8015F634->unk_34->unk_C = rec->unk_14 / 16;
    D_8015F634->unk_1C[0]->unk_0 |= 3;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015BD5C[3] = {
    { func_8015B704, func_8015B750 },
    { func_8015B7B8, func_8015B804 },
    { func_8015B86C, func_8015B920 },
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
        D_8015BD5C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BD5C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F040);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F088);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F08C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F160);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F164);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F318);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F31C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F450);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F454);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F9E8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8015591C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155920);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155924);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155928);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8015598C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155990);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155994);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_801559AC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_801559B0);
