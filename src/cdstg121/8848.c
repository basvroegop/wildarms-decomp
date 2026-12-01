// 8848.c -- BIN\CDSTG.BIN entry 121, the program of map 121; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg121/8848.h"

/*
================
func_80157848

Init handler: takes the first eight free records for handler n, each with its own angle (0x200
apart, in unk_10), radii unk_1A and unk_1C of 0, and its own animation record (resource 400,
entry 20)
================
*/
void func_80157848( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80157E18;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_10 = count << 9;
            rec->unk_0 = &D_80158218[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 3;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 20;
            rec->unk_0->unk_26.vz = 0;
            count++;
        }
    }
}

/*
================
func_801578F8

Update handler: unless main's flags 0xE0000004, the record's animation circles the point of
script variables 0 and 1, at radii unk_1A (x) and unk_1C (y), its angle unk_10 going on by 0x40
a frame. The radii grow by 2 a frame; once the record's id is negative they shrink by 2, and at
0 the record ends and sets script variable 2 to 1
================
*/
void func_801578F8( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_0->unk_26.vx =
        D_8015F634->unk_44->unk_0[0].n + D_8015F634->rcos( rec->unk_10 ) * rec->unk_1A / 4096;
    rec->unk_0->unk_26.vy =
        D_8015F634->unk_44->unk_0[1].n + D_8015F634->rsin( rec->unk_10 ) * rec->unk_1C / 4096;
    rec->unk_10 += 0x40;
    if ( rec->unk_4 < 0 ) {
        rec->unk_1A -= 2;
        rec->unk_1C -= 2;
        if ( rec->unk_1A == 0 ) {
            rec->unk_4 = 0;
            D_8015F634->unk_44->unk_0[2].n = 1;
        }
    } else {
        rec->unk_1A += 2;
        rec->unk_1C += 2;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80157DDC[1] = {
    { func_80157848, func_801578F8 },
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
        D_80157DDC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157DDC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80157AF4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80157AF4( void )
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

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F040);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F088);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F08C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F31C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F320);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F444);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F448);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F7CC);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F7D0);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F834);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153870);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153874);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153878);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8015387C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_801538F8);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_801538FC);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153924);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153930);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8015393C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153948);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153954);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153960);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153964);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153978);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8015397C);
