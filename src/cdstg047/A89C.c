// A89C.c -- BIN\CDSTG.BIN entry 47, the program of map 47; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg047/A89C.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F040);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F088);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F260);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F264);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F268);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F44C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F450);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F57C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F580);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014FCAC);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014FCB0);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014FD7C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151778);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8015177C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151780);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151784);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_801517B8);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_801517BC);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151800);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151810);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151820);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151830);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8015187C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151898);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_801518F4);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151904);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151908);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151920);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151924);

/*
================
func_8015989C

Makes the party leader touch the first actor of kind 0x5C (unk_28 and unk_2A: 1 + its index)
================
*/
void func_8015989C( void )
{
    UnkActor_8003ADE8   *actor;
    s32                 n;
    s32                 i;

    n = D_8015F634->unk_28;
    actor = D_8015F634->unk_2C;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->unk_4->unk_A == 0x5C ) {
            break;
        }
    }
    D_8015F634->unk_18->unk_408->unk_28 = D_8015F634->unk_18->unk_408->unk_2A = i + 1;
}

/*
================
func_80159918

Init handler: a record of handler -n (turned off) is turned on again as n; else takes the first
free record for handler n, and the first time also sets up both buffers' two textured quads
(cdstg038's func_80158844 with other texels)
================
*/
void func_80159918( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = D_8015D0C8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == ABS( n ) ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            return;
        }
    }
    rec = D_8015D0C8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            if ( D_8015AAC8 == 0 ) {
                // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes
                // the whole tag word, length 9 and no link, then the code
                for ( buf = 0; buf < 2; buf++ ) {
                    poly = &D_8015DAD0[buf][0];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 2, 704, 256 );
                    poly->clut = getClut( 112, 497 );
                    setUV4( poly, 0, 152, 96, 152, 0, 248, 96, 248 );
                    poly = &D_8015DAD0[buf][1];
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->tag = 9 << 24;
                    poly->clut = getClut( 112, 497 );
                    setUV4( poly, 96, 152, 192, 152, 96, 248, 192, 248 );
                }
                D_8015AAC8 = 1;
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159A7C);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159BD8);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159D00);

/*
================
func_80159F5C

Init handler: records that run handler 3 switch to handler n; else takes the first free record
for handler n, with its counters cleared and a random start line (0..236, a multiple of 4), and
sets up both buffers' 120 semi-transparent textured strips and their texture windows (as
cdstg059's func_80154DC0 with handler 3)
================
*/
void func_80159F5C( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( D_8015D0C8[i].unk_4 == 3 ) {
            D_8015D0C8[i].unk_4 = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = D_8015D0C8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( D_8015F634->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, as cdstg035's func_8015A884
                for ( count = 0; count < 120; count++ ) {
                    poly = &D_8015AB18[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 768, 0 );
                    poly->clut = getClut( 0, 487 );
                }
                setStgTexWindow( &D_8015D098[buf][0], &tw[0] );
                setStgTexWindow( &D_8015D098[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_8015A268);

// the handlers main runs, by script argument
unkStageHandler_t D_8015AACC[3] = {
    { func_80159918, func_80159A7C },
    { func_80159BD8, func_80159D00 },
    { func_80159F5C, func_8015A268 },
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
        D_8015AACC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015AACC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015A7F4

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015A7F4( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}
