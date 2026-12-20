// 8FAC.c -- BIN\CDSTG.BIN entry 86, the program of map 86; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg086/8FAC.h"

/*
================
func_80157FAC
================
*/
void func_80157FAC( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

/*
================
func_80157FC4

Init handler: takes the first free record for handler n, brightness 128 moving by 2 (turning
by -1), and starts main's colour fade (D_8011FB28) at grey 128
================
*/
void func_80157FC4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80158B50;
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
func_8015807C

Update handler of func_80157FC4's record: a record turned off (unk_4 < 0) is freed; else moves
the brightness unk_14 by unk_18 and turns back (at twice unk_16) once it leaves 104..176; the
first two components of main's colour fade get it
================
*/
void func_8015807C( unk800D2D38_t *rec )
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
func_8015817C

Init handler: takes the first free record for handler n, brightness 128 moving by 2 (turning
by -1), and starts main's colour fade (D_8011FB28) at 240, 128, 128
================
*/
void func_8015817C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80158B50;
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
func_80158238

Update handler of func_8015817C's record: as func_8015807C, within 88..128, for the last two
components of main's colour fade
================
*/
void func_80158238( unk800D2D38_t *rec )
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
func_80158338

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80158338( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158B50;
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
func_80158384

Update handler: a record turned off (unk_4 < 0) is freed; else every fourth frame gives the
first free record handler 4 at a random place (x 96..216, y 112..168, in steps of 8), with its
own animation record (resource 402, entry 13) there on the screen
================
*/
void func_80158384( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 3 ) ) {
        spark = D_80158B50;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 4;
                spark->unk_8 = D_8015F634->rand() % 16 * 8 + 96;
                spark->unk_C = D_8015F634->rand() % 8 * 8 + 112;
                spark->unk_10 = 0;
                spark->unk_0 = &D_80158F50[i];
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
func_80158550

Update handler of func_80158384's records: keeps the animation at the record's place on the
screen, for 31 frames
================
*/
void func_80158550( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 31 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_801585C8

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_801585C8( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158B50;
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
func_80158614

Update handler: a record turned off (unk_4 < 0) is freed; else every fourth frame gives the
first free record handler 6 with its own animation record (resource 402, entry 16) at a random
place on the screen (steps of 16)
================
*/
void func_80158614( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 3 ) ) {
        spark = D_80158B50;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 6;
                spark->unk_10 = 0;
                spark->unk_0 = &D_80158F50[i];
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
func_801587AC

Update handler of func_80158614's records: ends them after 40 frames
================
*/
void func_801587AC( unk800D2D38_t *rec )
{
    if ( ++rec->unk_10 >= 40 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80158AEC[6] = {
    { func_80157FC4, func_8015807C },
    { func_8015817C, func_80158238 },
    { func_80158338, func_80158384 },
    { NULL, func_80158550 },
    { func_801585C8, func_80158614 },
    { NULL, func_801587AC },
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
        D_80158AEC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158AEC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F040);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F088);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F200);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F38C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F390);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F3BC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D70);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D74);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D78);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D7C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E00);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E04);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E08);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E20);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E24);
