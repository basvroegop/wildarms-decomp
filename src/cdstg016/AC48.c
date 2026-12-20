// AC48.c -- BIN\CDSTG.BIN entry 16, the program of map 16; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg016/AC48.h"

/*
================
func_80159C48
================
*/
void func_80159C48( void )
{
    D_8015F634->unk_18->unk_414[0].unk_0 |= 8;
}

/*
================
func_80159C70

Init handler: unless a record already runs handler 1, takes the first free record for handler
n and sets up both buffers' quad: semi-transparent (mode 2), the whole 256 x 256 texture
================
*/
void func_80159C70( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = D_8015A318;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015A318;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015A2C8[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 960, 0 );
                poly->clut = getClut( 0, 490 );
                setUV4( poly, 0, 0, 255, 0, 0, 255, 255, 255 );
            }
            return;
        }
    }
}

/*
================
func_80159D4C

Update handler of func_80159C70's record: unless main's flags 0x60000000, the buffer's quad over
the screen and 32 past each edge, into entry 1 of the fourth ordering table
================
*/
void func_80159D4C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    poly = &D_8015A2C8[buf];
    setXY4( poly, x - 32, y - 32, x + 352, y - 32, x - 32, y + 288, x + 352, y + 288 );
    addPrim( ot, poly );
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A28C[1] = {
    { func_80159C70, func_80159D4C },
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
        D_8015A28C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A28C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80159EB0

Every actor of kind script variable 18: its unk_64 to 0
================
*/
void func_80159EB0( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

/*
================
func_80159F28
================
*/
void func_80159F28( void )
{
    D_8015F634->unk_18->unk_434[0] = 0x10;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0x230;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0x64;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 0xC;
}

/*
================
func_80159F68
================
*/
void func_80159F68( void )
{
    D_8015F634->unk_18->unk_434[1] = 0x10;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = 0xA0;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = 0x1DC;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 0;
}

/*
================
func_80159FA4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_80159FA4( void )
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

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F040);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F088);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F08C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F21C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F220);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F34C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F350);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F514);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_8014F518);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EDC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EE0);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EE4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EE8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151EFC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F00);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F04);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F20);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/AC48", D_80151F24);
