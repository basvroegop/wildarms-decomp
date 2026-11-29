// 5CC4.c -- BIN\CDSTG.BIN entry 79, the program of map 79; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg079/5CC4.h"

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80154CC4);

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80154DB8);

/*
================
func_80154F6C

Init handler: takes the first 24 free records for handler n, each drifting left and down by a
random multiple (1..2) of 4 sin 0x600 (in 16ths), with its own animation record
(resource 400, entry 10 or 11) at a random place along the top
================
*/
void func_80154F6C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80155888;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 2 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 2 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_80155C88[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            count++;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 10;
            rec->unk_0->unk_26 = D_8015F634->rand() % 480 - 160;
            rec->unk_0->unk_28 = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_2A = 0;
        }
    }
}

/*
================
func_801551EC

Update handler of func_80154F6C's records: unless main's flags 0xE0000004, the record's
animation drifts left by unk_14 and down by unk_16 (in 16ths; the fractions kept in unk_1A,
unk_1C); once it is past the bottom or the left edge, it starts again at a random x along the
top, or ends if the record is turned off
================
*/
void func_801551EC( unk800D2D38_t *rec )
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

/*
================
func_8015533C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015533C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155888;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg079/nonmatchings/5CC4", func_80155388);

// the handlers main runs, by script argument
unkStageHandler_t D_8015583C[3] = {
    { func_80154CC4, func_80154DB8 },
    { func_80154F6C, func_801551EC },
    { func_8015533C, func_80155388 },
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
        D_8015583C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015583C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80155554

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80155554( void )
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

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F040);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F088);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F29C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150700);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150704);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150708);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8015070C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150760);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150764);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150768);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_8015077C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/5CC4", D_80150780);
