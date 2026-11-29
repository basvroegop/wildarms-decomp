// 5E84.c -- BIN\CDSTG.BIN entry 84, the program of map 84; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg084/5E84.h"

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80154E84);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80155250);

/*
================
func_80155844

Init handler: takes the first free record for handler n, with unk_8 and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode
================
*/
void func_80155844( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_80156860;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            D_80157264 = 0;
            D_80157268 = 0;
            D_8015726C = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80156818[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_80156800[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80155900);

/*
================
func_80155C40

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80155C40( s32 kind )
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

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80155C9C);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80155CF8);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80156048);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_8015608C);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_801560F4);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80156350);

// the handlers main runs, by script argument
unkStageHandler_t D_801567A4[5] = {
    { func_80154E84, func_80155250 },
    { func_80155844, func_80155900 },
    { func_80155C9C, func_80155CF8 },
    { func_8015608C, func_801560F4 },
    { NULL, func_80156350 },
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
        D_801567A4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801567A4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F040);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F088);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F210);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F4D0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F4D4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A2C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A30);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A34);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A38);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A60);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A64);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A78);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A7C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80154E6C);
