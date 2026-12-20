// A4FC.c -- BIN\CDSTG.BIN entry 105, the program of map 105; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg105/A4FC.h"

/*
================
func_801594FC

Init handler: takes the first free record for handler n, without an animation, and sets up both
buffers' two semi-transparent shaded quads (the left one black on its left edge and grey 0xC0
on its right, the right one the other way round) and their draw mode
================
*/
void func_801594FC( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_80159BB8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015A5D8[buf][0];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0, 0, 0 );
                setRGB1( poly, 0xC0, 0xC0, 0xC0 );
                setRGB2( poly, 0, 0, 0 );
                setRGB3( poly, 0xC0, 0xC0, 0xC0 );
                poly = &D_8015A5D8[buf][1];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0xC0, 0xC0, 0xC0 );
                setRGB1( poly, 0, 0, 0 );
                setRGB2( poly, 0xC0, 0xC0, 0xC0 );
                setRGB3( poly, 0, 0, 0 );
                setStgDrawMode( &D_8015A5C0[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80159610

Update handler of func_801594FC's record: unless main's flags 0x60000000, the buffer's two
halves of the screen and their draw mode into entry 1 of the third ordering table, their bright
edges at grey 48 times script variable 0. A record with a negative id ends
================
*/
void func_80159610( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    ot = &arg->unk_0[2][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    poly = &D_8015A5D8[buf][0];
    c = D_8015F634->unk_44->unk_0[0].n * 48;
    setRGB0( poly, 0, 0, 0 );
    setRGB1( poly, c, c, c );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, c, c, c );
    setXY4( poly, x, y, x + 160, y, x, y + 240, x + 160, y + 240 );
    addPrim( ot, poly );
    poly = &D_8015A5D8[buf][1];
    setRGB0( poly, c, c, c );
    setRGB1( poly, 0, 0, 0 );
    setRGB2( poly, c, c, c );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x + 160, y, x + 320, y, x + 160, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &D_8015A5C0[buf] );
}

// the handlers main runs, by script argument
unkStageHandler_t D_80159B7C[1] = {
    { func_801594FC, func_80159610 },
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
        D_80159B7C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80159B7C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80159894

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80159894( void )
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

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F040);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F088);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F45C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F460);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8014F4A4);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151740);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151744);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151748);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8015174C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151788);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_8015178C);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_80151790);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_801517AC);

INCLUDE_RODATA("asm/cdstg105/nonmatchings/A4FC", D_801517B0);
