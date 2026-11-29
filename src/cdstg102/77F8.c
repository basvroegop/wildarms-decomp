// 77F8.c -- BIN\CDSTG.BIN entry 102, the program of map 102; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg102/77F8.h"

/*
================
func_801567F8

Init handler: takes the first 30 free records for handler n, each drifting left and down by a
random multiple (1..4) of 4 sin 0x600 (in 16ths), with its own animation record
(resource 400, entry 1 or 2) at a random place along the top
================
*/
void func_801567F8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80157A60;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 30 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_80157E60[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            count++;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 1;
            rec->unk_0->unk_26 = D_8015F634->rand() % 480 - 160;
            rec->unk_0->unk_28 = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_2A = 0;
        }
    }
}

/*
================
func_80156A80

Update handler of func_801567F8's records: unless main's flags 0xE0000004, the record's
animation drifts left by unk_14 and down by unk_16 (in 16ths; the fractions kept in unk_1A,
unk_1C); once it is past the bottom or the left edge, it starts again at a random x along the
top, or ends if the record is turned off
================
*/
void func_80156A80( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_1A -= rec->unk_14;
    rec->unk_1C += rec->unk_16;
    rec->unk_0->unk_26 += rec->unk_1A >> 4;
    rec->unk_0->unk_28 += rec->unk_1C >> 4;
    rec->unk_1A &= 0xF;
    rec->unk_1C &= 0xF;
    if ( rec->unk_0->unk_28 > 120 || rec->unk_0->unk_26 < -160 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_26 = D_8015F634->rand() % 480 - 160;
        rec->unk_0->unk_28 = -136;
    }
}

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156BD0);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156C98);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156D88);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156FE8);

// the handlers main runs, by script argument
unkStageHandler_t D_80157A20[2] = {
    { func_801567F8, func_80156A80 },
    { func_80156D88, func_80156FE8 },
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
        D_80157A20[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157A20[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F040);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F088);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F400);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F838);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F83C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8B4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514B8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514CC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514D0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E4);
