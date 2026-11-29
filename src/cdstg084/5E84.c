// 5E84.c -- BIN\CDSTG.BIN entry 84, the program of map 84; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg084/5E84.h"

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80154E84);

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80155250);

/*
================
func_80155844

Init handler: takes the first free record for handler n, with unk_8 and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode
================
*/
void func_80155844( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_80156860;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            D_80157264 = 0;
            D_80157268 = 0;
            D_8015726C = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80156818[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_80156800[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg084/nonmatchings/5E84", func_80155900);

#ifdef NON_MATCHING
/*
================
func_80155900

Update handler of func_80155844's record: unless main's flags 0x40000000, adds the buffer's
screen quad and its draw mode to ordering table 0 (entry 511): its corners' red and blue swing
with the three colour phases, scaled by the record's fade-in unk_8 (up by 8 a frame to 0x400)

Parked: the wall of cdstg098's func_80158FC8 (the same function): x, y and buf get
s6, s7, s5 where retail has s5, s6, s7, and the phase updates are scheduled after the draw
mode's addPrim instead of between its words
================
*/
void func_80155900( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    POLY_G4     *poly;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         fade;
    s32         blue;
    s32         red0;
    s32         red1;

    ot = arg->unk_0[0];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    poly = &D_80156818[buf];
    fade = rec->unk_8;
    blue = D_8015F634->rsin( fade ) * 100 / 4096 * D_8015F634->rsin( D_80157264 ) / 4096 + 32;
    red0 = D_8015F634->rsin( fade ) * 70 / 4096 * D_8015F634->rsin( D_80157268 ) / 4096 + 64;
    red1 = D_8015F634->rsin( fade ) * 45 / 4096 * D_8015F634->rsin( D_8015726C ) / 4096 + 8;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &D_80156800[buf] );
    D_80157264 = ( D_80157264 + 16 ) & 0x7FF;
    D_80157268 = ( D_80157268 + 24 ) & 0x7FF;
    D_8015726C = ( D_8015726C + 24 ) & 0x7FF;
    if ( rec->unk_8 != 0x400 ) {
        rec->unk_8 += 8;
    }
}
#endif

/*
================
func_80155C40

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80155C40( s32 kind )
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
func_80155C9C

Init handler: takes the first free record for handler n, with unk_10 cleared and unk_18 / unk_1E
at 0x555 / 0xAAA
================
*/
void func_80155C9C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80156860;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            rec->unk_18 = 0x555;
            rec->unk_1E = 0xAAA;
            return;
        }
    }
}

/*
================
func_80155CF8

Update handler of func_80155C9C's record: unless main's flags 0x60000000, moves the actors of
the kinds in D_8010DFB8.unk_50..unk_5C on circles of radius 24 around their places, by the
record's three angles (unk_10, unk_18, unk_1E; the last two actors share one)
================
*/
void func_80155CF8( unk800D2D38_t *rec )
{
    s32 i;

    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    i = func_80155C40( D_8015F634->unk_44->unk_50 );
    D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->rsin( rec->unk_10 ) * 24 / 4096 + 400;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = D_8015F634->rcos( rec->unk_10 ) * 24 / 4096 + 144;
    i = func_80155C40( D_8015F634->unk_44->unk_54 );
    D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->rsin( rec->unk_18 ) * 24 / 4096 + 560;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = D_8015F634->rcos( rec->unk_18 ) * 24 / 4096 + 144;
    i = func_80155C40( D_8015F634->unk_44->unk_58 );
    D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->rsin( rec->unk_1E ) * 24 / 4096 + 480;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = D_8015F634->rcos( rec->unk_1E ) * 24 / 4096 + 144;
    i = func_80155C40( D_8015F634->unk_44->unk_5C );
    D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->rsin( rec->unk_1E ) * 24 / 4096 + 481;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = D_8015F634->rcos( rec->unk_1E ) * 24 / 4096 + 132;
    rec->unk_10 = ( rec->unk_10 + 24 ) & 0xFFF;
    rec->unk_18 = ( rec->unk_18 + 32 ) & 0xFFF;
    rec->unk_1E = ( rec->unk_1E - 24 ) & 0xFFF;
}

/*
================
func_80156048

Takes the first free one of the 32 actor slots D_80158678: its index, or -1 when all are taken
================
*/
s32 func_80156048( void )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_80158678[i] == 0 ) {
            D_80158678[i] = 1;
            return i;
        }
    }
    return -1;
}

/*
================
func_8015608C

Init handler: frees all 32 actor slots, then takes the first free record for handler n with
unk_10 cleared
================
*/
void func_8015608C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             slot;
    s32             i;

    for ( slot = 31; slot >= 0; slot-- ) {
        D_80158678[slot] = 0;
    }
    rec = D_80156860;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_801560F4

Update handler of func_8015608C's record: every script variable 2 frames, a record of handler 5
for a free actor slot, at script variables 3 / 4 (in tiles) and with a step of length variable 5
in a random direction; the actor of kind variable 0 + its slot is shown at full scale
================
*/
void func_801560F4( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spawn;
    s32             i;
    s32             slot;
    s32             angle;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 % D_8015F634->unk_44->unk_0[2].n == 0 ) {
        spawn = D_80156860;
        for ( i = 0; i < 32; i++, spawn++ ) {
            if ( spawn->unk_4 == 0 ) {
                slot = spawn->unk_10 = func_80156048();
                if ( slot == -1 ) {
                    break;
                }
                spawn->unk_4 = 5;
                spawn->unk_8 = D_8015F634->unk_44->unk_0[3].n * 16;
                spawn->unk_C = D_8015F634->unk_44->unk_0[4].n * 16;
                spawn->unk_18 = 0;
                angle = D_8015F634->rand() & 0xFFF;
                spawn->unk_14 = D_8015F634->unk_44->unk_0[5].n * D_8015F634->rsin( angle ) / 4096;
                spawn->unk_16 = D_8015F634->unk_44->unk_0[5].n * D_8015F634->rcos( angle ) / 4096;
                spawn->unk_0 = NULL;
                i = func_80155C40( spawn->unk_10 + D_8015F634->unk_44->unk_0[0].n );
                D_8015F634->unk_2C[i].unk_3C.unk_0 |= 0x40;
                D_8015F634->unk_2C[i].unk_7C = 0x1000;
                D_8015F634->unk_2C[i].unk_80 = 0x1000;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_80156350

Update handler of func_801560F4's records: moves the actor of kind script variable 0 + the slot
by the record's step, grows it by variable 1 a frame, and frees the slot and the record after
variable 6 frames
================
*/
void func_80156350( unk800D2D38_t *rec )
{
    s32 i;

    i = func_80155C40( rec->unk_10 + D_8015F634->unk_44->unk_0[0].n );
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    D_8015F634->unk_2C[i].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = rec->unk_C / 16;
    D_8015F634->unk_2C[i].unk_7C += D_8015F634->unk_44->unk_0[1].n;
    D_8015F634->unk_2C[i].unk_80 += D_8015F634->unk_44->unk_0[1].n;
    if ( ++rec->unk_18 >= D_8015F634->unk_44->unk_0[6].n ) {
        D_80158678[rec->unk_10] = 0;
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_801567A4[5] = {
    { func_80154E84, func_80155250 },
    { func_80155844, func_80155900 },
    { func_80155C9C, func_80155CF8 },
    { func_8015608C, func_801560F4 },
    { NULL, func_80156350 },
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
        D_801567A4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801567A4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F040);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F088);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F210);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F4D0);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_8014F4D4);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A2C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A30);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A34);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A38);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A60);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A64);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A78);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80150A7C);

INCLUDE_RODATA("asm/cdstg084/nonmatchings/5E84", D_80154E6C);
