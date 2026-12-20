// 49C0.c -- BIN\CDSTG.BIN entry 68, the program of map 68; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg068/49C0.h"

/*
================
func_801539C0
================
*/
void func_801539C0( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

/*
================
func_801539D8

Init handler: takes the first free record for handler n, brightness 128 moving by 2 (turning
by -1), and starts main's colour fade (D_8011FB28) at grey 128
================
*/
void func_801539D8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80154560;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 2;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 128;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80153A90

Update handler of func_801539D8's record: a record turned off (unk_4 < 0) is freed; else moves
the brightness unk_14 by unk_18 and turns back (at twice unk_16) once it leaves 104..176; the
first two components of main's colour fade get it
================
*/
void func_80153A90( unk800D2D38_t *rec )
{
    unk8011FB28_t *fade;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 < 104 || rec->unk_14 > 176 ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = rec->unk_16 * 2;
    }
    if ( rec->unk_14 > 176 ) {
        rec->unk_14 = 176;
    }
    if ( rec->unk_14 < 104 ) {
        rec->unk_14 = 104;
    }
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    fade = D_8015F634->unk_34;
    fade->unk_A = fade->unk_C = fade->unk_6 = fade->unk_8 = rec->unk_14;
    D_8015F634->unk_1C[0]->flags |= 3;
}

/*
================
func_80153B90

Init handler: takes the first free record for handler n, brightness 128 moving by 2 (turning
by -1), and starts main's colour fade (D_8011FB28) at 240, 128, 128
================
*/
void func_80153B90( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80154560;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 2;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 240;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80153C4C

Update handler of func_80153B90's record: as func_80153A90, within 88..128, for the last two
components of main's colour fade
================
*/
void func_80153C4C( unk800D2D38_t *rec )
{
    unk8011FB28_t *fade;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 < 88 || rec->unk_14 > 128 ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = rec->unk_16 * 2;
    }
    if ( rec->unk_14 > 128 ) {
        rec->unk_14 = 128;
    }
    if ( rec->unk_14 < 88 ) {
        rec->unk_14 = 88;
    }
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    fade = D_8015F634->unk_34;
    fade->unk_A = fade->unk_C = fade->unk_E = fade->unk_10 = rec->unk_14;
    D_8015F634->unk_1C[0]->flags |= 3;
}

/*
================
func_80153D4C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80153D4C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80154560;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80153D98

Update handler: a record turned off (unk_4 < 0) is freed; else every fourth frame gives the
first free record handler 4 at a random place (x 96..216, y 112..168, in steps of 8), with its
own animation record (resource 402, entry 13) there on the screen
================
*/
void func_80153D98( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 3 ) ) {
        spark = D_80154560;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 4;
                spark->unk_8 = D_8015F634->rand() % 16 * 8 + 96;
                spark->unk_C = D_8015F634->rand() % 8 * 8 + 112;
                spark->unk_10 = 0;
                spark->unk_0 = &D_80154960[i];
                spark->unk_0->unk_16 = 0x1002;
                spark->unk_0->unk_1D = 1;
                spark->unk_0->unk_10 = 402;
                spark->unk_0->unk_14 = 13;
                spark->unk_0->unk_26.vx = spark->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
                spark->unk_0->unk_26.vy = spark->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
                spark->unk_0->unk_26.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_80153F64

Update handler of func_80153D98's records: keeps the animation at the record's place on the
screen, for 31 frames
================
*/
void func_80153F64( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 31 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80153FDC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80153FDC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80154560;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80154028

Update handler: a record turned off (unk_4 < 0) is freed; else every fourth frame gives the
first free record handler 6 with its own animation record (resource 402, entry 16) at a random
place on the screen (steps of 16)
================
*/
void func_80154028( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 3 ) ) {
        spark = D_80154560;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 6;
                spark->unk_10 = 0;
                spark->unk_0 = &D_80154960[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 1;
                spark->unk_0->unk_10 = 402;
                spark->unk_0->unk_14 = 16;
                spark->unk_0->unk_26.vx = D_8015F634->rand() % 20 * 16 - 160;
                spark->unk_0->unk_26.vy = D_8015F634->rand() % 15 * 16 - 120;
                spark->unk_0->unk_26.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_801541C0

Update handler of func_80154028's records: ends them after 40 frames
================
*/
void func_801541C0( unk800D2D38_t *rec )
{
    if ( ++rec->unk_10 >= 40 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80154500[6] = {
    { func_801539D8, func_80153A90 },
    { func_80153B90, func_80153C4C },
    { func_80153D4C, func_80153D98 },
    { NULL, func_80153F64 },
    { func_80153FDC, func_80154028 },
    { NULL, func_801541C0 },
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
        D_80154500[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80154500[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F040);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F088);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F200);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F38C);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F390);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F3BC);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D70);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D74);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D78);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D7C);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E00);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E04);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E08);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E18);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E1C);
