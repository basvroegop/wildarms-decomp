// 6D84.c -- BIN\CDSTG.BIN entry 104, the program of map 104; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg104/6D84.h"

/*
================
func_80155D84

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80155D84( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80156AF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80155DD0);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156118);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_801561C8);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156434);

/*
================
func_801565B8

Init handler: takes the first free record for handler n, without an animation and with its
brightness unk_10 cleared, and sets up both buffers' sprite (72 x 24, black, semi-transparent)
and its draw mode (dithered, drawing to the display area allowed; as cdstg077's func_80153644)
================
*/
void func_801565B8( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80156AF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80157518[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 48, 497 );
                setUV0( sprt, 40, 0 );
                setWH( sprt, 72, 24 );
                setRGB0( sprt, 0, 0, 0 );
                setStgDrawMode( &D_80157500[buf], 1, 1, getTPage( 0, 2, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
func_80156688

Update handler of func_801565B8's record: unless main's flags 0x40000000, the buffer's sprite at
(216, 184) from the view's origin, at grey unk_10, and its draw mode into entry 1 of the fifth
ordering table; the grey goes up by one a frame to 128 (as cdstg077's func_80153718)
================
*/
void func_80156688( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    ot = &arg->unk_0[4][1];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    sprt = &D_80157518[buf];
    setXY0( sprt, x + 216, y + 184 );
    setRGB0( sprt, rec->unk_10, rec->unk_10, rec->unk_10 );
    addPrim( ot, sprt );
    addPrim( ot, &D_80157500[buf] );
    if ( rec->unk_10 < 128 ) {
        rec->unk_10++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80156AA8[4] = {
    { func_80155D84, func_80155DD0 },
    { NULL, func_80156118 },
    { func_801561C8, func_80156434 },
    { func_801565B8, func_80156688 },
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
        D_80156AA8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156AA8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F040);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F088);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F210);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F26C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F270);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A44);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A48);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A4C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A50);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A54);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A58);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A6C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A70);
