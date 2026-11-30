// CB3C.c -- BIN\CDSTG.BIN entry 17, the program of map 17; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg017/CB3C.h"

/*
================
func_8015BB3C

Init handler: unless a record already runs handler 1, takes the first free record for handler
n, without an animation and with its scroll unk_8, unk_C cleared, and sets up both buffers'
sprite (322 x 242, semi-transparent) and its draw mode
================
*/
void func_8015BB3C( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015C128;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015C128;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans( sprt, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015CB48[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 488 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_8015CB30[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg017/nonmatchings/CB3C", func_8015BC28);

#ifdef NON_MATCHING
/*
================
func_8015BC28

Update handler of func_8015BB3C's record: unless main's flags 0x40000000, the buffer's sprite and
its draw mode into entry 511 of the first ordering table, its texture at the scroll (unk_8,
unk_C) / 16 mod 256 (the even part; the odd pixel moves the sprite instead); unless main's flag
0x4 the scroll moves with the player's step, 8 per unit

Parked: 77 of 109 words differ, from one spot: retail masks the texture offset with andi 0xFE,
where GCC turns u & 0xFE into and -2 (it knows the bits of the % 256 result) and allocates the
rest around the extra constant. Declaration orders (40 tried) change nothing; u, v as u8 / s8 /
s16 / u16 are worse. Permuter (types): exact only with u & 0xFE in an int temporary before
setUV0; texel locals tu / tv for both are exact too, but cdstg060's twin form computes its masks
inline just before the stores, so the temporaries only steer codegen (a fakematch, not the
source).
================
*/
void func_8015BC28( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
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
    sprt = &D_8015CB48[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015CB30[buf] );
    if ( D_8015F634->unk_10 & 0x4 ) {
        return;
    }
    rec->unk_8 += D_8015F634->unk_18->unk_410->unk_4 << 3;
    rec->unk_C += D_8015F634->unk_18->unk_410->unk_8 << 3;
}
#endif

// the handlers main runs, by script argument
unkStageHandler_t D_8015C0F0[1] = {
    { func_8015BB3C, func_8015BC28 },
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
        D_8015C0F0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C0F0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F040);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F088);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F210);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F214);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F218);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F3E4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F3E8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014FBC8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014FBCC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014FCAC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C58);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C5C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C60);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C64);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C80);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CBC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CC8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CD4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CE0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CEC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CF8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D04);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D10);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D14);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D2C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D30);
