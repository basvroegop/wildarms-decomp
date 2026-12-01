// 83FC.c -- BIN\CDSTG.BIN entry 38, the program of map 38; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg038/83FC.h"

/*
================
func_801573FC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801573FC( s32 kind )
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

/*
================
func_80157458

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80157458( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_801574A0

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_801574A0( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_80157458( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_801573FC( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_8015752C);

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_80157B24);

/*
================
func_8015846C

Init handler: takes the first 24 free records for handler n, each drifting left and down by a
random multiple (1..4) of 4 sin 0x600 (in 16ths), with its own animation record
(resource 400, entry 10 or 11) at a random place along the top
================
*/
void func_8015846C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_801592F8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_801596F8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            count++;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 10;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 480 - 160;
            rec->unk_0->unk_26.vy = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_801586F4

Update handler of func_8015846C's records: unless main's flags 0xE0000004, the record's
animation drifts left by unk_14 and down by unk_16 (in 16ths; the fractions kept in unk_1A,
unk_1C); once it is past the bottom or the left edge, it starts again at a random x along the
top, or ends if the record is turned off
================
*/
void func_801586F4( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_1A -= rec->unk_14;
    rec->unk_1C += rec->unk_16;
    rec->unk_0->unk_26.vx += rec->unk_1A >> 4;
    rec->unk_0->unk_26.vy += rec->unk_1C >> 4;
    rec->unk_1A &= 0xF;
    rec->unk_1C &= 0xF;
    if ( rec->unk_0->unk_26.vy > 120 || rec->unk_0->unk_26.vx < -160 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_26.vx = D_8015F634->rand() % 480 - 160;
        rec->unk_0->unk_26.vy = -136;
    }
}

/*
================
func_80158844

Init handler: a record of handler -n (turned off) is turned on again as n; else takes the first
free record for handler n, and the first time also sets up both buffers' two textured quads
================
*/
void func_80158844( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == ABS( n ) ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            return;
        }
    }
    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            if ( D_8015929C == 0 ) {
                // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes
                // the whole tag word, length 9 and no link, then the code
                for ( buf = 0; buf < 2; buf++ ) {
                    poly = &D_80159D00[buf][0];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 2, 704, 256 );
                    poly->clut = getClut( 64, 497 );
                    setUV4( poly, 0, 112, 96, 112, 0, 208, 96, 208 );
                    poly = &D_80159D00[buf][1];
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->tag = 9 << 24;
                    poly->clut = getClut( 64, 497 );
                    setUV4( poly, 96, 112, 192, 112, 96, 208, 192, 208 );
                }
                D_8015929C = 1;
            }
            return;
        }
    }
}

/*
================
func_801589A8

Update handler of func_80158844's record: unless main's flags 0x40000000, and while unk_8 is
0, adds both quads of the buffer to ordering table 3 (entry 1), 96 x 96 around the party
leader on the screen

The quads' corners are locals of their own (x0, x1, y0, y1), as are x and y: retail computes
x's corners before it loads y's operands
================
*/
void func_801589A8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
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
        x = leader->unk_0.unk_4 - D_8015F634->unk_1C[0]->unk_C + D_8015F634->unk_3C->unk_8;
        y = leader->unk_0.unk_8 - D_8015F634->unk_1C[0]->unk_10 - 8 + D_8015F634->unk_3C->unk_A;
        x0 = x - 48;
        x1 = x + 48;
        y0 = y - 48;
        y1 = y + 48;
        setXY4( &D_80159D00[buf][1], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_80159D00[buf][1] );
        setXY4( &D_80159D00[buf][0], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_80159D00[buf][0] );
    }
}

/*
================
func_80158B04

Init handler: a record of handler n has its counter unk_8 cleared; else the first free record
takes handler n (unk_8 cleared) and main's colour fade stops (its components at 0), layer record
0 getting flags 0x3. A record of handler 3 gets unk_8 1
================
*/
void func_80158B04( s32 n )
{
    unk800D2D38_t   *rec;
    s32             slot;
    s32             found;
    s32             other;
    s32             i;

    slot = -1;
    found = -1;
    other = -1;
    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 && slot == -1 ) {
            slot = i;
        }
        if ( rec->unk_4 == n ) {
            found = i;
        }
        if ( rec->unk_4 == 3 ) {
            other = i;
        }
    }
    rec = D_801592F8;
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
        D_8015F634->unk_1C[0]->unk_0 |= 3;
    }
    if ( other != -1 ) {
        D_801592F8[other].unk_8 = 1;
    }
}

/*
================
func_80158C2C

Update handler of func_80158B04's record: unless main's flags 0xE0000004 (a record turned off is
freed), a timeline in frames (unk_8): at 0 main's colour fade starts towards grey 128 and the
record D_80120340 is cleared; at 1080 the fade goes towards 64, at 1400 towards black; at 1416
towards grey 128 again, D_80120340 gets 2 and 0x60, 0x60, and the record of handler 3 has its
counter cleared; at 1432 the fade stops at grey 128, layer record 0 gets flags 0x3 and the
record ends
================
*/
void func_80158C2C( unk800D2D38_t *rec )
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
        other = D_801592F8;
        for ( i = 0; i < 32; i++, other++ ) {
            if ( other->unk_4 == 3 ) {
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
        D_8015F634->unk_1C[0]->unk_0 |= 3;
        rec->unk_4 = 0;
        break;
    }
    rec->unk_8++;
}

/*
================
func_80158E88

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80158E88( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80158ED0
================
*/
void func_80158ED0( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_801592A0[5] = {
    { func_8015752C, func_80157B24 },
    { func_8015846C, func_801586F4 },
    { func_80158844, func_801589A8 },
    { func_80158B04, func_80158C2C },
    { func_80158E88, func_80158ED0 },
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
        D_801592A0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801592A0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80158F98
================
*/
void func_80158F98( void )
{
    D_8015F634->unk_60 = 0x80040006;
}

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F040);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F088);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F190);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F194);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F198);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F3CC);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F3D0);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F4FC);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F500);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014FA24);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014FA28);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151110);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151114);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151118);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015111C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151158);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015115C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151180);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015118C);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151198);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511A4);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511B0);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511F8);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511FC);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151214);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151218);

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801573E4);
