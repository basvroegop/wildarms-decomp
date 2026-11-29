// AB64.c -- BIN\CDSTG.BIN entry 44, the program of map 44; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg044/AB64.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F040);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F088);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F08C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F260);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F264);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F268);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F35C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F360);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F494);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F498);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014FC68);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014FC6C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152358);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015235C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152360);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152364);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801523D8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801523DC);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152420);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152430);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152440);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152450);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152460);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152470);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152480);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015248C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152498);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524A8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524B4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524C0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524CC);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524D8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524E4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524F0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152500);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152510);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152514);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015252C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152530);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80159B54);

/*
================
func_80159B64

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80159B64( s32 kind )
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
func_80159BC0

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_80159BC0( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_80159B64( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_80159C78);

#ifdef NON_MATCHING
/*
================
func_80159C78

Init handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll unk_C at 0) and sets up both buffers' screen sprite, its draw mode and two texture
windows (a 128 x 128 tile, then the whole page again)

Parked: the record pointer and i swap a0 and a1 (in both loops); the same shape matches in
cdstg074's func_80155974 (permuter: no honest state)
================
*/
void func_80159C78( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015AA38;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015AA38;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015B458[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 486 );
                setWH( sprt, 320, 242 );
                setStgDrawMode( &D_8015B440[buf], 0, 1, getTPage( 0, 1, 704, 0 ) );
                setStgTexWindow( &D_8015B480[buf][0], &tw[0] );
                setStgTexWindow( &D_8015B480[buf][1], &tw[1] );
            }
            return;
        }
    }
}
#endif

/*
================
func_80159EB0

Update handler: unless main's flag 0x40000000 is set, adds the screen sprite (its texture's v
the record's scroll unk_C / 16, mod 256, on even lines) inside its texture window and draw mode
to entry 511 of the first ordering table; the scroll follows the player's step in z (8 per
step) unless main's flag 4 is set
================
*/
void func_80159EB0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     v;

    ot = arg->unk_0[0];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    v = rec->unk_C / 16 % 256;
    addPrim( &ot[511], &D_8015B480[buf][1] );
    sprt = &D_8015B458[buf];
    setXY0( sprt, x, y - ( v & 1 ) );
    setUV0( sprt, 0, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &D_8015B440[buf] );
    addPrim( &ot[511], &D_8015B480[buf][0] );
    if ( !( D_8015F634->unk_10 & 4 ) ) {
        rec->unk_C += D_8015F634->unk_18->unk_410->unk_8 * 8;
    }
}

/*
================
func_8015A074
================
*/
s32 func_8015A074( void )
{
    return ( D_8015F634->unk_18->unk_408->unk_0.unk_0 & 0x81 ) == 1;
}

/*
================
func_8015A0A8

Behaviour of an actor (main's func_8003D060 runs the program with it): state 0 waits for the
party leader (func_8015A074) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (D_8015A9D0), then makes it fall (state 8, scale 1, grey 128,
animation resource 400 + unk_6 / 100) and sets main's flags 0x1040003
================
*/
void func_8015A0A8( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    switch ( actor->unk_8D ) {
    case 0:
        if ( !( actor->unk_3C.unk_0 & 1 ) || !func_8015A074() ) {
            return;
        }
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
        dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
        if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
            actor->unk_8E = 1;
            actor->unk_8D++;
            return;
        }
        break;
    case 1:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 32;
            actor->unk_8D++;
            actor->unk_3C.unk_10 = actor->unk_3C.unk_4;
            actor->unk_3C.unk_14 = actor->unk_3C.unk_8;
            return;
        }
        break;
    case 2:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8C = 8;
            actor->unk_86 = 0x1000;
            actor->unk_88 = 0x1000;
            actor->unk_8E = 60;
            actor->unk_C.unk_1E = actor->unk_C.unk_1F = actor->unk_C.unk_20 = 0x80;
            actor->unk_84 = 0;
            actor->unk_3C.unk_0 |= 0x90;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_6 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_6 % 100;
            D_8015F634->unk_60 = 0x01040003;
            return;
        }
        actor->unk_3C.unk_4 = actor->unk_3C.unk_10 + D_8015A9D0[32 - actor->unk_8E];
        break;
    }
}

/*
================
func_8015A34C

Puts a record at a random point of the screen (in 16ths) with a random speed of 64..126
================
*/
void func_8015A34C( unk800D2D38_t *rec )
{
    rec->unk_14 = ( D_8015F634->rand() % 320 - 160 ) * 16;
    rec->unk_16 = ( D_8015F634->rand() % 240 - 120 ) * 16;
    rec->unk_8 = D_8015F634->rand() % 32 * 2 + 64;
}

/*
================
func_8015A450

Init handler: unless a record already runs handler 3, gives the first 15 free records handler
n at a random point (func_8015A34C), each with its own animation record (resource 400, entry
10)
================
*/
void func_8015A450( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015AA38;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 3 ) {
            return;
        }
    }
    rec = D_8015AA38;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            func_8015A34C( rec );
            rec->unk_0 = &D_8015AE38[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 3;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 10;
            rec->unk_0->unk_28 = -136;
            count++;
            rec->unk_0->unk_2A = 0;
        }
    }
}

/*
================
func_8015A570

Update handler of func_8015A450's records: unless main's flags 0xE0000004 are set (a record
turned off is freed, but still drawn), places the animation at the record's point and moves it
left by its speed against the player's step, wrapping round the screen
================
*/
void func_8015A570( unk800D2D38_t *rec )
{
    s32 dx;
    s32 dz;

    dx = D_8015F634->unk_18->unk_410->unk_4 * 16;
    dz = D_8015F634->unk_18->unk_410->unk_8 * 16;
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
    rec->unk_0->unk_26 = rec->unk_14 / 16;
    rec->unk_0->unk_28 = rec->unk_16 / 16;
    rec->unk_14 -= rec->unk_8 - dx;
    rec->unk_16 += rec->unk_8 - dz;
    if ( rec->unk_14 > 0xB00 ) {
        rec->unk_14 = -0xB00;
    }
    if ( rec->unk_14 < -0xB00 ) {
        rec->unk_14 = 0xB00;
    }
    if ( rec->unk_16 > 0x880 ) {
        rec->unk_16 = -0x880;
    }
    if ( rec->unk_16 < -0x880 ) {
        rec->unk_16 = 0x880;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A9F0[3] = {
    { func_80159C78, func_80159EB0 },
    { NULL, func_8015A0A8 },
    { func_8015A450, func_8015A570 },
};

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc < 0 ) {
        D_8015A9F0[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A9F0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A9F0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
