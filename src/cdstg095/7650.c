// 7650.c -- BIN\CDSTG.BIN entry 95, the program of map 95; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg095/7650.h"

/*
================
func_80156650

Init handler: unless a record already runs handler 1, takes the first free record for handler
n with its three layers' scroll (unk_8 / unk_C, unk_14 / unk_16, unk_1A / unk_1C), unk_10 and
the three wave phases D_80157DB4..D_80157DBC cleared, and sets up both buffers' three
semi-transparent sprites (322 x 242, the CLUTs of rows 481..483), each with its draw mode,
and a shaded quad with the first draw mode again
================
*/
void func_80156650( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_801573B0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_801573B0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_10 = 0;
            D_80157DB4 = 0;
            D_80157DB8 = 0;
            D_80157DBC = 0;
            // RULE-EXCEPTION: R31, setSprt / setPolyG4 and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 (8) and no
            // link, then code 0x67 (0x38)
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_801572F0[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 16, 481 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_80157290[buf], 0, 1, getTPage( 0, 1, 384, 0 ) );
                sprt = &D_80157318[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 482 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_801572A8[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
                sprt = &D_80157340[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 483 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_801572C0[buf], 0, 1, getTPage( 0, 1, 512, 0 ) );
                poly = &D_80157368[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_801572D8[buf], 0, 1, getTPage( 0, 1, 384, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80156850

Update handler of func_80156650's record: unless main's flags 0x40000000, adds the three
layers to the ordering tables (the first, with its draw mode, to entry 1 of table 3; the other
two to entry 511 of table 0), each sprite's texture at its scroll / 16 mod 256 (the even part;
the odd pixel moves the sprite instead), then the shaded quad over the screen, its corners
mixing three colour waves (amplitudes 100, 70 and 45, phases D_80157DB4..D_80157DBC) faded in
by the sine of unk_10, which grows by 8 a frame up to 0x400. Unless main's flag 4 the three
scrolls move down with the player's z step (16 per unit) plus the speed D_8010DFB8.unk_50, the
second layer's at half, the third's at a sixteenth of it
================
*/
void func_80156850( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    u_long      *ot3;       // ordering table 3
    SPRT        *sprt;
    POLY_G4     *poly;
    s32         x;
    s32         y;
    u_long      u;          // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long      v;
    s32         fade;
    s32         a;
    s32         b;
    s32         c;
    s32         speed;

    ot3 = arg->unk_0[3];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_801572F0[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot3[1], sprt );
    addPrim( &ot3[1], &D_80157290[buf] );
    ot = &arg->unk_0[0][511];
    u = rec->unk_14 / 16 % 256;
    v = rec->unk_16 / 16 % 256;
    sprt = &D_80157318[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_801572A8[buf] );
    u = rec->unk_1A / 16 % 256;
    v = rec->unk_1C / 16 % 256;
    sprt = &D_80157340[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_801572C0[buf] );
    poly = &D_80157368[buf];
    fade = rec->unk_10;
    a = D_8015F634->rsin( fade ) * 100 / 4096 * D_8015F634->rsin( D_80157DB4 ) / 4096;
    b = D_8015F634->rsin( fade ) * 70 / 4096 * D_8015F634->rsin( D_80157DB8 ) / 4096;
    c = D_8015F634->rsin( fade ) * 45 / 4096 * D_8015F634->rsin( D_80157DBC ) / 4096;
    setRGB0( poly, b, 0, a );
    setRGB1( poly, c, 0, a );
    setRGB2( poly, c, 0, a );
    setRGB3( poly, b, 0, a );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    D_80157DB4 = ( D_80157DB4 + 16 ) & 0x7FF;
    D_80157DB8 = ( D_80157DB8 + 24 ) & 0x7FF;
    D_80157DBC = ( D_80157DBC + 24 ) & 0x7FF;
    addPrim( ot, poly );
    addPrim( ot, &D_801572D8[buf] );
    if ( rec->unk_10 != 0x400 ) {
        rec->unk_10 += 8;
    }
    if ( D_8015F634->unk_10 & 4 ) {
        return;
    }
    speed = D_8015F634->unk_44->unk_50;
    rec->unk_C += speed + ( D_8015F634->unk_18->unk_410->stepZ << 4 );
    rec->unk_16 += speed / 2 + ( D_8015F634->unk_18->unk_410->stepZ << 4 );
    rec->unk_1C += speed / 16 + ( D_8015F634->unk_18->unk_410->stepZ << 4 );
}

// the handlers main runs, by script argument
unkStageHandler_t D_80157258[1] = {
    { func_80156650, func_80156850 },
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
        D_80157258[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157258[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F040);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F088);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F08C);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F254);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8014F258);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506BC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506C0);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506C4);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506C8);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_801506FC);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_80150700);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_80150704);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_80150718);

INCLUDE_RODATA("asm/cdstg095/nonmatchings/7650", D_8015071C);
