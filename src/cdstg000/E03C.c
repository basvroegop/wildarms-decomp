// E03C.c -- BIN\CDSTG.BIN entry 0, the program of map 0; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg000/E03C.h"

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015D03C);

#ifdef NON_MATCHING
/*
================
func_8015D03C

1 when the player record's unk_12 is set and its unk_14E is 2, else 0

Parked: retail keeps the player record in a0 and unk_12 in v1; every spelling tried
(&&, ?:, a result local set first or later, if / return) puts the record in v1 or a0 with
unk_12 in v0 (permuter: no honest state)
================
*/
s32 func_8015D03C( void )
{
    unk801341E8_t *player;

    player = D_8015F634->unk_18->unk_410;
    if ( player->unk_12 != 0 ) {
        return player->unk_14E == 2;
    }
    return 0;
}
#endif

/*
================
func_8015D080
================
*/
void func_8015D080( void )
{
    D_8015F634->unk_60 = 0x10040002;
}

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015D098);

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015D4B4);

/*
================
func_8015DD98

Init handler: starts up to 3 free records with handler n: random unk_14 (rsin( 0x600 ) times
2..4) and unk_16 (times 1..3; / 1024, times 16), the slot in unk_18 and a random delay of 1..64
frames in unk_1E, with its own animation record (resource 402, entry 0, grey 32) at a random
place left of the screen (as cdstg005's func_8015D904)
================
*/
void func_8015DD98( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015F710;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 =
                ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 3 + 2 ) / 4096 * 16;
            rec->unk_16 =
                ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 3 + 1 ) / 4096 * 16;
            rec->unk_18 = i;
            count++;
            rec->unk_1E = ( D_8015F634->rand() & 0x3F ) + 1;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_8015FB10[i];
            rec->unk_0->unk_16 = 0x101A;
            rec->unk_0->unk_10 = 402;
            rec->unk_0->unk_14 = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = 184;
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1E = rec->unk_0->unk_1F = rec->unk_0->unk_20 = 32;
        }
    }
}

INCLUDE_ASM("asm/cdstg000/nonmatchings/E03C", func_8015E028);

/*
================
func_8015E404

Init handler: takes the first eight free records for handler n, each at a random place
(x 96..223, y 240..367) with a random sideways step (16..79, either way, in unk_1A) and fall
speed (16..47), a delay of 60 frames and its own animation record (resource 401, entry 3)
================
*/
void func_8015E404( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015F710;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = ( D_8015F634->rand() & 0x7F ) + 96;
            rec->unk_C = ( D_8015F634->rand() & 0x7F ) + 240;
            rec->unk_14 = ( D_8015F634->rand() & 0x3F ) + 16;
            rec->unk_1A = D_8015F634->rand() & 1 ? 1 : -1;
            count++;
            rec->unk_16 = ( D_8015F634->rand() & 0x1F ) + 16;
            rec->unk_1C = 0;
            rec->unk_10 = 60;
            rec->unk_0 = &D_8015FB10[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 401;
            rec->unk_0->unk_14 = 3;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 240;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015E5C8

Update handler: unless main's flags 0xE0000004, once the delay unk_10 has run out, the record
falls: x by unk_14 / 16 times unk_1A (unk_14 going down to -96), y by its speed unk_16 in 16ths
(the fraction kept in unk_1C); its animation follows, and the record ends above y -6
================
*/
void func_8015E5C8( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( --rec->unk_10 > 0 ) {
        return;
    }
    rec->unk_10 = 0;
    rec->unk_8 -= ( rec->unk_14 >> 4 ) * rec->unk_1A;
    if ( rec->unk_14 > -96 ) {
        rec->unk_14--;
    }
    rec->unk_1C += rec->unk_16;
    rec->unk_C -= rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    rec->unk_0->unk_26.vx = rec->unk_8 - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - 120;
    if ( rec->unk_C < -6 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015E6B8

Starts the record over: at a random height (x -120..119 tiles, z 120, in 16ths), with a random
step (x -16..15, z 16..51), a random delay below 300 (unk_1A), and its animation at 208, 120
================
*/
void func_8015E6B8( unk800D2D38_t *rec )
{
    rec->unk_8 = ( D_8015F634->rand() % 240 - 120 ) * 16;
    rec->unk_C = 0x780;
    rec->unk_14 = D_8015F634->rand() % 32 - 16;
    rec->unk_16 = D_8015F634->rand() % 36 + 16;
    rec->unk_1A = D_8015F634->rand() % 300;
    rec->unk_0->unk_26.vx = 208;
    rec->unk_0->unk_26.vy = 120;
}

/*
================
func_8015E824

Init handler: takes the first two free records for handler n, each started over by
func_8015E6B8 and its delay cleared again, with its own animation record (resource 401, entry 3)
================
*/
void func_8015E824( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015F710;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            func_8015E6B8( rec );
            rec->unk_1A = 0;
            rec->unk_0 = &D_8015FB10[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 401;
            rec->unk_0->unk_14 = 3;
            rec->unk_0->unk_26.vz = 0;
            count++;
        }
    }
}

/*
================
func_8015E910

Update handler of func_8015E824's records: unless main's flags 0xE0000004. While the player
record's unk_12 is set and its unk_14E is 1, the animation stays at 208, 120; otherwise, once
the delay unk_1A has run out, the record drifts by its step against the player's step, and
starts over by func_8015E6B8 once it is more than 0xB00 / 0x780 off in x / z
================
*/
void func_8015E910( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( D_8015F634->unk_18->unk_410->unk_12 != 0 && D_8015F634->unk_18->unk_410->unk_14E == 1 ) {
        rec->unk_0->unk_26.vx = 208;
        rec->unk_0->unk_26.vy = 120;
        return;
    }
    if ( --rec->unk_1A > 0 ) {
        return;
    }
    rec->unk_1A = 0;
    rec->unk_8 = rec->unk_8 + rec->unk_14 - D_8015F634->unk_18->unk_410->unk_4 * 16;
    rec->unk_C = rec->unk_C - rec->unk_16 - D_8015F634->unk_18->unk_410->unk_8 * 16;
    rec->unk_0->unk_26.vx = rec->unk_8 / 16;
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    if ( ABS( rec->unk_C ) > 0x780 || ABS( rec->unk_8 ) > 0xB00 ) {
        func_8015E6B8( rec );
    }
}

/*
================
func_8015EAA0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015EAA0( s32 kind )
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
func_8015EAFC

Init handler: takes the first free record for handler n with unk_8 0, unk_C 8 and unk_10
cleared
================
*/
void func_8015EAFC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015F710;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // R36: the actor's index is looked up and not used
            func_8015EAA0( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = 0;
            rec->unk_C = 8;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015EB8C

Update handler: a record turned off (unk_4 < 0) is freed; else every other frame gives the first
free record handler 6 at the record's place plus a step along an angle that turns 0x100 every 2
frames (in 16ths), moving on by that step, with its own animation record (resource 400, entry
script variable 0 + 32) there (as cdstg073's func_8015EF28)
================
*/
void func_8015EB8C( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;
    s32             angle;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 1 ) ) {
        spark = D_8015F710;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 6;
                angle = rec->unk_10 / 2 * 256 & 0xF00;
                spark->unk_8 = ( rec->unk_8 + D_8015F634->rcos( angle ) / 512 ) * 16;
                spark->unk_C = ( rec->unk_C + D_8015F634->rsin( angle ) / 512 ) * 16;
                spark->unk_10 = 0;
                spark->unk_14 = D_8015F634->rcos( angle ) / 512;
                spark->unk_16 = D_8015F634->rsin( angle ) / 512;
                spark->unk_0 = &D_8015FB10[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 0;
                spark->unk_0->unk_10 = 400;
                spark->unk_0->unk_14 = D_8015F634->unk_44->unk_0[0].n + 32;
                spark->unk_0->unk_26.vx = spark->unk_8 / 16;
                spark->unk_0->unk_26.vy = spark->unk_C / 16;
                spark->unk_0->unk_26.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_8015EDC8

Update handler: moves the record by its step (unk_14, unk_16, in 16ths), puts its animation
there, and ends the record after 24 frames
================
*/
void func_8015EDC8( unk800D2D38_t *rec )
{
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    rec->unk_0->unk_26.vx = rec->unk_8 / 16;
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    if ( ++rec->unk_10 >= 24 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015EE48

Init handler: takes the first free record for handler n, for the actor of the kind in script
variable 0 (unk_18), with unk_10 cleared
================
*/
void func_8015EE48( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015F710;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_18 = func_8015EAA0( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015EEC8

Update handler of func_8015EE48's record: every 420 frames puts its actor on one of the eight
spots D_8015F63C at random; the count stops while the party leader is within 16 of the actor
================
*/
void func_8015EEC8( unk800D2D38_t *rec )
{
    unk80133EBC_t       *leader;
    s32                 spot;
    s32                 dx;
    s32                 dz;

    if ( rec->unk_10 == 0 ) {
        spot = D_8015F634->rand() % 8;
        D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_4 = D_8015F63C[spot][0];
        D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_8 = D_8015F63C[spot][1];
        rec->unk_10 = 420;
    }
    leader = D_8015F634->unk_18->unk_408;
    dx = ABS( D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_4 - leader->unk_0.unk_4 );
    dz = ABS( D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_8 - leader->unk_0.unk_8 );
    if ( dx > 16 || dz > 16 ) {
        rec->unk_10--;
    }
}

/*
================
func_8015F020

Init handler: as func_8015EE48
================
*/
void func_8015F020( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015F710;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_18 = func_8015EAA0( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015F0A0

Update handler of func_8015F020's record: every 300 frames puts its actor on one of the four
spots D_8015F65C at random
================
*/
void func_8015F0A0( unk800D2D38_t *rec )
{
    s32 spot;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 == 0 ) {
        spot = D_8015F634->rand() % 4;
        D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_4 = D_8015F65C[spot][0];
        D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_8 = D_8015F65C[spot][1];
        rec->unk_10 = 300;
    }
    rec->unk_10--;
}

/*
================
func_8015F198

Init handler: as func_8015EE48
================
*/
void func_8015F198( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015F710;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_18 = func_8015EAA0( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015F218

Update handler of func_8015F198's record: every 300 frames puts its actor on one of the ten
spots D_8015F66C at random
================
*/
void func_8015F218( unk800D2D38_t *rec )
{
    s32 spot;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 == 0 ) {
        spot = D_8015F634->rand() % 10;
        D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_4 = D_8015F66C[spot][0];
        D_8015F634->unk_2C[rec->unk_18].unk_3C.unk_8 = D_8015F66C[spot][1];
        rec->unk_10 = 300;
    }
    rec->unk_10--;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015F694[9] = {
    { func_8015D098, func_8015D4B4 },
    { func_8015DD98, func_8015E028 },
    { func_8015E404, func_8015E5C8 },
    { func_8015E824, func_8015E910 },
    { func_8015EAFC, func_8015EB8C },
    { NULL, func_8015EDC8 },
    { func_8015EE48, func_8015EEC8 },
    { func_8015F020, func_8015F0A0 },
    { func_8015F198, func_8015F218 },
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
        D_8015F694[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015F694[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F040);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F088);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F20C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014F210);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FA94);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FA98);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FB90);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8014FB94);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154940);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154944);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154948);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8015494C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154988);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8015498C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154BC8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154BCC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154BD4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154C9C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154D18);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154D1C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154D24);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154DE8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154E4C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154E74);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154E98);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EAC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EC0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EDC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EF0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154EFC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F08);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F24);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F64);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F70);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F84);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F90);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154F9C);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FA8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FB4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FC0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FD4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80154FE8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155004);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155010);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155024);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801550B0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801550C8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801550D4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552A0);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552AC);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552B8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552C4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552F4);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_801552F8);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155310);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_80155314);

INCLUDE_RODATA("asm/cdstg000/nonmatchings/E03C", D_8015D024);
