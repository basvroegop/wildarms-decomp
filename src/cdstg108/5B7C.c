// 5B7C.c -- BIN\CDSTG.BIN entry 108, the program of map 108; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg108/5B7C.h"

/*
================
func_80154B7C

Init handler: takes the first free record for handler n, brightness 128 moving by 2 (turning
by -1), and starts main's colour fade (D_8011FB28) at 240, 128, 128
================
*/
void func_80154B7C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80155698;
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
func_80154C38

Update handler of func_80154B7C's record: moves the brightness unk_14 by unk_18 and turns back
(at twice unk_16) once it leaves 88..128; the last two components of main's colour fade get it
================
*/
void func_80154C38( unk800D2D38_t *rec )
{
    unk8011FB28_t *fade;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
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
func_80154D20

Starts main's screen fade (D_8012D0B0) from the colour (arg0, arg1, arg2) to (arg3, arg4,
arg5); the sign of arg7 picks the kind, its size goes to unk_4. A copy of WILDARMS.EXE's
func_8002DC34, through the interface table; nothing in this program calls it
================
*/
void func_80154D20( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 )
{
    if ( arg7 != 0 ) {
        D_8015F634->unk_4C->unk_0 = ( arg7 > 0 ) ? 0x101 : 0x201;
    } else {
        D_8015F634->unk_4C->unk_0 = 0;
    }
    D_8015F634->unk_4C->unk_2 = arg6;
    D_8015F634->unk_4C->unk_4 = ABS( arg7 );
    D_8015F634->unk_4C->unk_6 = arg0;
    D_8015F634->unk_4C->unk_A = arg1;
    D_8015F634->unk_4C->unk_E = arg2;
    D_8015F634->unk_4C->unk_8 = arg3;
    D_8015F634->unk_4C->unk_C = arg4;
    D_8015F634->unk_4C->unk_10 = arg5;
}

/*
================
func_80154DF4

Init handler: takes the first free record for handler n, with its frame count cleared and the
first flash 60 frames on
================
*/
void func_80154DF4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80155698;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = 0;
            rec->unk_18 = 60;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80154E48

Update handler of func_80154DF4's record: lightning. Every unk_18 frames main's colour fade goes
back to grey 128 and the next flash is set 20..78 frames on; 8 frames into each period the fade
starts to 24 (speed 4). A record turned off (unk_4 < 0) is freed, with the fade at 128
================
*/
void func_80154E48( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_2 = 0x7FFF;
        D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
        return;
    }
    if ( rec->unk_10 % rec->unk_18 == 0 ) {
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_2 = 0x7FFF;
        D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
        rec->unk_18 = D_8015F634->rand() % 30 * 2 + 20;
        rec->unk_10 = 1;
    }
    if ( rec->unk_10 % rec->unk_18 == 8 ) {
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_2 = 0x7FFF;
        D_8015F634->unk_34->unk_8 = 24;
        D_8015F634->unk_34->unk_C = 24;
        D_8015F634->unk_34->unk_10 = 24;
        D_8015F634->unk_34->unk_4 = 4;
    }
    rec->unk_10++;
}

/*
================
func_80155074

Init handler: takes the first free record for handler n, at (160, 240), with its frame count
cleared
================
*/
void func_80155074( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80155698;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 160;
            rec->unk_C = 240;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_801550D0

Update handler of func_80155074's record: a record turned off (unk_4 < 0) is freed; else every
32 frames gives the first free record handler 4 at a random place about the record's (x -160..
128, y -80..48, in steps of 32), with its own animation record (resource 402, entry 11)
================
*/
void func_801550D0( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 0x1F ) ) {
        spark = D_80155698;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 4;
                spark->unk_8 = rec->unk_8 + ( D_8015F634->rand() % 10 * 32 - 160 );
                spark->unk_C = rec->unk_C + ( D_8015F634->rand() % 5 * 32 - 80 );
                spark->unk_10 = 0;
                spark->unk_0 = &D_80155A98[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 1;
                spark->unk_0->unk_10 = 402;
                spark->unk_0->unk_14 = 11;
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
func_801552B8

Update handler of func_801550D0's records: keeps the animation at the record's place on the
screen, for 49 frames
================
*/
void func_801552B8( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 49 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80155648[4] = {
    { func_80154B7C, func_80154C38 },
    { func_80154DF4, func_80154E48 },
    { func_80155074, func_801550D0 },
    { NULL, func_801552B8 },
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
        D_80155648[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80155648[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F040);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F088);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F32C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F330);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B18);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B1C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B20);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B24);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B70);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B74);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B78);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B88);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B8C);
