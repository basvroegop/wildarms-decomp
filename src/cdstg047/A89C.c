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

/*
================
func_80159A7C

Update handler of func_80159918's record: unless main's flags 0x40000000, and while unk_8 is
0, adds both quads of the buffer to ordering table 3 (entry 1), 96 x 96 around the party
leader on the screen

The quads' corners are locals of their own (x0, x1, y0, y1), as are x and y: retail computes
x's corners before it loads y's operands
================
*/
void func_80159A7C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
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
        setXY4( &D_8015DAD0[buf][1], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_8015DAD0[buf][1] );
        setXY4( &D_8015DAD0[buf][0], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_8015DAD0[buf][0] );
    }
}

/*
================
func_80159BD8

Init handler: a record of handler n has its counter unk_8 cleared; else the first free record
takes handler n (unk_8 cleared) and main's colour fade stops (its components at 0), layer record
0 getting flags 0x3. A record of handler 1 gets unk_8 1 (cdstg038's func_80158B04 with handler 1)
================
*/
void func_80159BD8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             slot;
    s32             found;
    s32             other;
    s32             i;

    slot = -1;
    found = -1;
    other = -1;
    rec = D_8015D0C8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 && slot == -1 ) {
            slot = i;
        }
        if ( rec->unk_4 == n ) {
            found = i;
        }
        if ( rec->unk_4 == 1 ) {
            other = i;
        }
    }
    rec = D_8015D0C8;
    if ( found != -1 ) {
        rec[found].unk_8 = 0;
    } else if ( slot != -1 ) {
        rec[slot].unk_4 = n;
        rec[slot].unk_0 = NULL;
        rec[slot].unk_8 = 0;
        D_8015F634->unk_34->unk_0 = 0;
        D_8015F634->unk_34->unk_6 = 0;
        D_8015F634->unk_34->unk_A = 0;
        D_8015F634->unk_34->unk_E = 0;
        D_8015F634->unk_34->unk_2 = 0;
        D_8015F634->unk_34->unk_4 = 0;
        D_8015F634->unk_1C[0]->flags |= 3;
    }
    if ( other != -1 ) {
        D_8015D0C8[other].unk_8 = 1;
    }
}

/*
================
func_80159D00

Update handler of func_80159BD8's record: unless main's flags 0xE0000004 (a record turned off is
freed), a timeline in frames (unk_8): at 0 main's colour fade starts towards grey 128 and the
record D_80120340 is cleared; at 1080 the fade goes towards 64, at 1400 towards black; at 1416
towards grey 128 again, D_80120340 gets 2 and 0x60, 0x60, and the record of handler 1 has its
counter cleared; at 1432 the fade stops at grey 128, layer record 0 gets flags 0x3 and the
record ends (cdstg038's func_80158C2C with handler 1)
================
*/
void func_80159D00( unk800D2D38_t *rec )
{
    unk800D2D38_t   *other;
    s32             i;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    switch ( rec->unk_8 ) {
    case 0:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_10 = 128;
        D_8015F634->unk_34->unk_2 = 0x7D00;
        D_8015F634->unk_34->unk_4 = 8;
        D_8015F634->unk_38->unk_0 = 0;
        break;
    case 1080:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 64;
        D_8015F634->unk_34->unk_C = 64;
        D_8015F634->unk_34->unk_10 = 64;
        D_8015F634->unk_34->unk_2 = 0x7D00;
        D_8015F634->unk_34->unk_4 = 1;
        break;
    case 1400:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 0;
        D_8015F634->unk_34->unk_C = 0;
        D_8015F634->unk_34->unk_10 = 0;
        D_8015F634->unk_34->unk_2 = 32;
        D_8015F634->unk_34->unk_4 = 1;
        break;
    case 1416:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_10 = 128;
        D_8015F634->unk_34->unk_2 = 0x100;
        D_8015F634->unk_34->unk_4 = 4;
        D_8015F634->unk_38->unk_0 = 2;
        D_8015F634->unk_38->unk_4 = 0x60;
        D_8015F634->unk_38->unk_8 = 0x60;
        other = D_8015D0C8;
        for ( i = 0; i < 32; i++, other++ ) {
            if ( other->unk_4 == 1 ) {
                other->unk_8 = 0;
                break;
            }
        }
        break;
    case 1432:
        D_8015F634->unk_34->unk_0 = 0;
        D_8015F634->unk_34->unk_6 = 128;
        D_8015F634->unk_34->unk_A = 128;
        D_8015F634->unk_34->unk_E = 128;
        D_8015F634->unk_1C[0]->flags |= 3;
        rec->unk_4 = 0;
        break;
    }
    rec->unk_8++;
}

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

#ifdef NON_MATCHING
/*
================
func_8015A268

Update handler of func_80159F5C's record: cdstg059's func_801550CC byte for byte (the draft is
ported; cdstg035's wave, every other strip for handler 3)

Parked, 10 words off (2026-12-02): the strip's upper line as a local y = i * 2 set before the odd
test and the lower line as ( i + 1 ) * 2 give retail's induction variables (only i * 2 + 2 is
reduced; i * 2 is computed afresh before the test). Left: retail's v2 is rec->unk_1C / 2 + ( i + 1 )
with i + 1 computed afresh; spelled so, GCC combines that i + 1 with the two inside the lower lines
and reduces it (-dL: worth while with three, not with two); without the grouping it adds i, then 1
================
*/
void func_8015A268( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;

    ot = &arg->unk_0[4][4];
    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    addPrim( ot, &D_8015D098[buf][1] );
    if ( !( D_8015F634->unk_10 & 0x80000004 ) ) {
        if ( !( ++rec->unk_18 & 0xF ) ) {
            rec->unk_1E = ( rec->unk_1E + 4 ) % 240;
        }
        rec->unk_1A++;
        rec->unk_1A %= 256;
        rec->unk_1C++;
        rec->unk_1C %= 256;
    }
    step = 2;
    if ( rec->unk_4 == 3 ) {
        step = 1;
    }
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = D_8015F634->rsin( ( ( rec->unk_1A + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &D_8015AB18[buf][i];
        if ( !( D_8015F634->unk_10 & 0x80000004 ) ) {
            y = i * 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = ( i + 1 ) * 2;
            } else if ( ( y + rec->unk_1E ) % 240 < ( ( i + 1 ) * 2 + rec->unk_1E ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->unk_1E ) % 240;
                poly->y2 = poly->y3 = ( ( i + 1 ) * 2 + rec->unk_1E ) % 240;
            }
            poly->u0 = poly->u2 = rec->unk_1A / 2;
            poly->u1 = poly->u3 = rec->unk_1A / 2 + 127;
            poly->v0 = poly->v1 = rec->unk_1C / 2 + i;
            poly->v2 = poly->v3 = rec->unk_1C / 2 + i + 1;
        }
        addPrim( ot, poly );
    }
    addPrim( ot, &D_8015D098[buf][0] );
}
#endif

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
