// 8E58.c -- BIN\CDSTG.BIN entry 24, the program of map 24; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg024/8E58.h"

/*
================
func_80157E58

Init handler: takes the first free record for handler n, without an animation, with the fade's
bases 0x90 (unk_1A) and 0x70 (unk_1C), the swing unk_14 at 0 going up (unk_16 -1, unk_18 3),
and starts main's colour fade from the bases (the third component 0)
================
*/
void func_80157E58( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_801583A0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1A = 0x90;
            rec->unk_1C = 0x70;
            rec->unk_14 = 0;
            rec->unk_16 = -1;
            rec->unk_18 = 3;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = rec->unk_1A;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = rec->unk_1C;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80157F20

Update handler of func_80157E58's record: unless main's flags 0xE0000004, the swing unk_14 moves
by unk_18 within 0..96; at either end it turns (unk_16 negated) with a new speed of 1..4. The
first two components of main's colour fade are the bases plus the swing; layer record 0 gets
flags 0x3
================
*/
void func_80157F20( unk800D2D38_t *rec )
{
    s32 turn;

    turn = 0;
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 > 96 ) {
        turn = 1;
        rec->unk_14 = 96;
    }
    if ( rec->unk_14 < 0 ) {
        turn = 1;
        rec->unk_14 = 0;
    }
    if ( turn ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = ( ( D_8015F634->rand() & 3 ) + 1 ) * rec->unk_16;
    }
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = rec->unk_1A + rec->unk_14;
    D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = rec->unk_1C + rec->unk_14;
    D_8015F634->unk_1C[0]->unk_0 |= 3;
}

// the handlers main runs, by script argument
unkStageHandler_t D_80158368[1] = {
    { func_80157E58, func_80157F20 },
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
        D_80158368[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158368[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F040);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F088);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F08C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F10C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F110);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F114);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F2A8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F5D8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D84);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D88);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D8C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D90);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DEC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DF0);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DF4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151E0C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151E10);
