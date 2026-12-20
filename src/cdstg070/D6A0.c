// D6A0.c -- BIN\CDSTG.BIN entry 70, the program of map 70; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg070/D6A0.h"

/*
================
func_8015C6A0

Init handler: a record already running handler |n| takes n (a negative n turns it off) with
unk_8 cleared. Else the first free record takes n, without an animation and with unk_8
cleared, and the first time (D_8015CC70) both buffers' two semi-transparent quads are set up:
96 x 96 texels each, side by side in the texture, the first in mode 2 and the second in mode 1
================
*/
void func_8015C6A0( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = D_8015CCB0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == ABS( n ) ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            return;
        }
    }
    rec = D_8015CCB0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            if ( D_8015CC70 != 0 ) {
                return;
            }
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F or 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015D6B8[buf][0];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 640, 256 );
                poly->clut = getClut( 0, 496 );
                setUV4( poly, 0, 0, 96, 0, 0, 96, 96, 96 );
                poly = &D_8015D6B8[buf][1];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 640, 256 );
                poly->clut = getClut( 0, 496 );
                setUV4( poly, 96, 0, 192, 0, 96, 96, 192, 96 );
            }
            D_8015CC70 = 1;
            return;
        }
    }
}

/*
================
func_8015C7FC

Update handler of func_8015C6A0's record: unless main's flags 0x40000000, and while unk_8 is
0, adds both quads of the buffer to ordering table 3 (entry 1), 96 x 96 around the party
leader on the screen

The quads' corners are locals of their own (x0, x1, y0, y1), as are x and y: retail computes
x's corners before it loads y's operands
================
*/
void func_8015C7FC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long          *ot;
    unk80133EBC_t   *leader;
    s16             x;
    s16             y;
    s16             x0;
    s16             x1;
    s16             y0;
    s16             y1;

    ot = arg->unk_0[3];
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_8 == 0 ) {
        leader = D_8015F634->unk_18->unk_408;
        x = leader->unk_0.unk_4 - D_8015F634->unk_1C[0]->scrollX + D_8015F634->unk_3C->screenX;
        y = leader->unk_0.unk_8 - D_8015F634->unk_1C[0]->scrollY - 8 + D_8015F634->unk_3C->screenY;
        x0 = x - 48;
        x1 = x + 48;
        y0 = y - 48;
        y1 = y + 48;
        setXY4( &D_8015D6B8[buf][1], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_8015D6B8[buf][1] );
        setXY4( &D_8015D6B8[buf][0], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_8015D6B8[buf][0] );
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015CC74[1] = {
    { func_8015C6A0, func_8015C7FC },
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
        D_8015CC74[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015CC74[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F040);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F088);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F210);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F214);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F218);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F26C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F270);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F39C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F3A0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FA2C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FA30);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FBBC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FBC0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151354);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151358);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015135C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151360);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151384);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151388);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513C0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513CC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513D8);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513E4);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513F0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513FC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151408);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151414);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151420);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015142C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151438);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151444);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151450);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015145C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151468);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015146C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015148C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151490);
