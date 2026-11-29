// 5200.c -- BIN\CDSTG.BIN entry 91, the program of map 91; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg091/5200.h"

/*
================
func_80154200

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80154200( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

/*
================
func_8015425C

Init handler: takes the first free record for handler n, for the actor of the kind in script
variable 0 (unk_18), with unk_10 cleared
================
*/
void func_8015425C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_801548B8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            rec->unk_18 = func_80154200( D_8015F634->unk_44->unk_0[0].n );
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg091/nonmatchings/5200", func_801542DC);

/*
================
func_801544E4

Update handler: keeps the animation at the record's place on the screen, and ends the record
after 25 frames
================
*/
void func_801544E4( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26 = rec->unk_8 - D_8015F634->unk_1C[0]->unk_C - 160;
    rec->unk_0->unk_28 = rec->unk_C - D_8015F634->unk_1C[0]->unk_10 - 120;
    if ( ++rec->unk_10 >= 25 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80154874[2] = {
    { func_8015425C, func_801542DC },
    { NULL, func_801544E4 },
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
        D_80154874[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80154874[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F040);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F088);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F08C);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F0FC);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F100);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F104);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F230);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F234);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F38C);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8014F390);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_80150484);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_80150488);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_8015048C);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_80150490);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_801504D4);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_801504D8);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_801504DC);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_801504EC);

INCLUDE_RODATA("asm/cdstg091/nonmatchings/5200", D_801504F0);
