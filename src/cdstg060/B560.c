// B560.c -- BIN\CDSTG.BIN entry 60, the program of map 60; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg060/B560.h"

/*
================
func_8015A560

Init handler: unless a record already runs handler 1, takes the first free record for handler
n, without an animation and with both scrolls (unk_8, unk_C and unk_14, unk_16) cleared, and sets
up both buffers' two sprites (322 x 242, semi-transparent; the second one without shading) and
their draw mode
================
*/
void func_8015A560( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_8015ACC0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015ACC0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x65 or 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 2; k++ ) {
                    sprt = &D_8015B6E0[buf][k];
                    if ( k == 0 ) {
                        sprt->tag = 4 << 24;
                        setcode( sprt, 0x65 );
                    } else {
                        sprt->tag = 4 << 24;
                        setcode( sprt, 0x67 );
                    }
                    sprt->clut = getClut( 0, 483 );
                    setWH( sprt, 322, 242 );
                }
                setStgDrawMode( &D_8015B6C8[buf], 0, 1, getTPage( 0, 2, 512, 0 ) );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg060/nonmatchings/B560", func_8015A68C);

#ifdef NON_MATCHING
/*
================
func_8015A68C

Update handler of func_8015A560's record: unless main's flags 0x40000000, the buffer's two
sprites and their draw mode into entry 511 of the first ordering table, the second sprite's
texture at the scroll (unk_8, unk_C) / 16 mod 256, the first's at (unk_14, unk_16) / 16 mod 256
(the even part; the odd pixel moves the sprite instead, as cdstg017's func_8015BC28); unless
main's flag 0x4 both scrolls move with the player's step, 16 per unit, plus 4 and 2

Parked: the wall of cdstg017's func_8015BC28: retail masks the texture offsets with andi 0xFE,
where GCC narrows the four masks to the byte store and keeps -2 in a register; the rest follows
from that register (138 of 176 words).
================
*/
void func_8015A68C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     u;
    s32     v;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_8015B6E0[buf][1];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    u = (s16)( rec->unk_14 / 16 % 256 );
    v = (s16)( rec->unk_16 / 16 % 256 );
    sprt = &D_8015B6E0[buf][0];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015B6C8[buf] );
    if ( D_8015F634->unk_10 & 0x4 ) {
        return;
    }
    rec->unk_8 += D_8015F634->unk_18->unk_410->unk_4 * 16 + 4;
    rec->unk_C += D_8015F634->unk_18->unk_410->unk_8 * 16 + 4;
    rec->unk_14 += D_8015F634->unk_18->unk_410->unk_4 * 16 + 2;
    rec->unk_16 += D_8015F634->unk_18->unk_410->unk_8 * 16 + 2;
}
#endif

// the handlers main runs, by script argument
unkStageHandler_t D_8015AC88[1] = {
    { func_8015A560, func_8015A68C },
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
        D_8015AC88[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015AC88[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015A9F8
================
*/
s16 func_8015A9F8( void )
{
    return D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F040);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F088);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F08C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F278);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F27C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F280);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F284);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F288);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F3B4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F3B8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014FA54);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014FA58);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014FB14);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152460);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152464);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152468);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015246C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801524B0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801524B4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801524FC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152508);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152514);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152520);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015252C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152538);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152544);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152550);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015255C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152568);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152574);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152580);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015258C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152598);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525A4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525B0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525BC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525C8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525D8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525DC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525F4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525F8);
