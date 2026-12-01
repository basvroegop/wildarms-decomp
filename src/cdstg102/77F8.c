// 77F8.c -- BIN\CDSTG.BIN entry 102, the program of map 102; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg102/77F8.h"

/*
================
func_801567F8

Init handler: takes the first 30 free records for handler n, each drifting left and down by a
random multiple (1..4) of 4 sin 0x600 (in 16ths), with its own animation record
(resource 400, entry 1 or 2) at a random place along the top
================
*/
void func_801567F8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80157A60;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 30 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_80157E60[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            count++;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 1;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 480 - 160;
            rec->unk_0->unk_26.vy = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80156A80

Update handler of func_801567F8's records: unless main's flags 0xE0000004, the record's
animation drifts left by unk_14 and down by unk_16 (in 16ths; the fractions kept in unk_1A,
unk_1C); once it is past the bottom or the left edge, it starts again at a random x along the
top, or ends if the record is turned off
================
*/
void func_80156A80( unk800D2D38_t *rec )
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
func_80156BD0

Gives quad i a random step: 1..3 in x and y, none in z
================
*/
void func_80156BD0( s32 i )
{
    D_801587C0[i].vx = D_8015F634->rand() % 3 + 1;
    D_801587C0[i].vy = D_8015F634->rand() % 3 + 1;
    D_801587C0[i].vz = 0;
}

/*
================
func_80156C98

Starts quad i again: at a random point of the screen (x -160..159, y -120..119), 512 deep, with
a new step (func_80156BD0)
================
*/
void func_80156C98( s32 i )
{
    D_80158570[i].vx = D_8015F634->rand() % 320 - 160;
    D_80158570[i].vy = D_8015F634->rand() % 240 - 120;
    D_80158570[i].vz = 512;
    func_80156BD0( i );
}

/*
================
func_80156D88

Init handler: unless a record already runs handler 9, takes the first free record for handler
n, clears the three turns and sets up the 32 quads: started by func_80156C98, at scale 1,
unturned, each with a random colour of D_801579E4 and a semi-transparent quad per buffer, and
both buffers' draw mode
================
*/
void func_80156D88( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_F4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             c;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 9 ) {
            return;
        }
    }
    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            D_801588C0.vx = D_801588C0.vy = D_801588C0.vz = 0;
            D_80158468.vx = D_80158468.vy = D_80158468.vz = 0;
            D_80158798.vx = D_80158798.vy = D_80158798.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 5 and no link,
            // and code 0x2A once
            for ( k = 0; k < 32; k++ ) {
                c = D_8015F634->rand() % 7;
                for ( buf = 0; buf < 2; buf++ ) {
                    func_80156C98( k );
                    D_80158470[k].vx = 0x1000;
                    D_80158470[k].vy = 0x1000;
                    D_80158470[k].vz = 0x1000;
                    D_80158690[k].vx = D_80158690[k].vy = D_80158690[k].vz = 0;
                    poly = &D_80158910[buf][k];
                    poly->tag = 5 << 24;
                    setcode( poly, 0x2A );
                    setRGB0( poly, D_801579E4[c].r, D_801579E4[c].g, D_801579E4[c].b );
                    setStgDrawMode( &D_801588F8[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
func_80156FE8

Update handler: the 32 quads. Each one is placed in the view: its point turned by D_801588C0,
then the turn D_80158468, its own turn D_80158690 and scale D_80158470 about it (as cdstg098's
func_801588EC); its quad goes into entry 1 of the fourth ordering table. Unless main's flag
0x4, it moves by its step against the player's, its turn moves on by a random 0..56 about x
and y, and past x +-176 or y +-136 it comes in again from the other side with a new step. The
draw mode goes in last
================
*/
void func_80156FE8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F4 *poly;
    s32     dx;
    s32     dz;
    s32     i;

    ot = &arg->unk_0[3][1];
    dx = D_8015F634->unk_18->unk_410->unk_4;
    dz = D_8015F634->unk_18->unk_410->unk_8;
    D_8015F634->RotMatrix( &D_801588C0, &D_801588D8 );
    for ( i = 0; i < 32; i++ ) {
        gte_SetRotMatrix( &D_801588D8 );
        gte_SetTransMatrix( &D_801588D8 );
        gte_ApplyRotMatrix( &D_80158570[i], &D_801588C8 );
        D_8015F634->TransMatrix( &D_80158670, &D_801588C8 );
        D_8015F634->RotMatrix( &D_80158468, &D_80158670 );
        gte_ldclmv( &D_80158670 );
        gte_rtir();
        gte_stclmv( &D_80158670 );
        gte_ldclmv( (char *)&D_80158670 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 2 );
        gte_ldclmv( (char *)&D_80158670 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_80158798 are
        // SVECTORs
        D_8015F634->ScaleMatrix( &D_80158670, &D_80158470[i] );
        D_8015F634->RotMatrix( &D_80158690[i], &D_801587A0 );
        D_8015F634->TransMatrix( &D_801587A0, &D_80158798 );
        gte_SetRotMatrix( &D_801587A0 );
        gte_SetTransMatrix( &D_801587A0 );
        gte_ldclmv( &D_80158670 );
        gte_rtir();
        gte_stclmv( &D_80158670 );
        gte_ldclmv( (char *)&D_80158670 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 2 );
        gte_ldclmv( (char *)&D_80158670 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80158670 + 4 );
        gte_SetRotMatrix( &D_80158670 );
        gte_SetTransMatrix( &D_80158670 );
        poly = &D_80158910[buf][i];
        gte_ldv0( &D_80157A00[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &D_80157A00[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &D_80157A00[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &D_80157A00[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( D_8015F634->unk_10 & 0x4 ) {
            continue;
        }
        D_80158570[i].vx += D_801587C0[i].vx - dx;
        D_80158570[i].vy += D_801587C0[i].vy - dz;
        D_80158690[i].vx += D_8015F634->rand() % 8 * 8;
        D_80158690[i].vy += D_8015F634->rand() % 8 * 8;
        if ( D_80158570[i].vx > 176 ) {
            D_80158570[i].vx = -176;
            func_80156BD0( i );
        }
        if ( D_80158570[i].vx < -176 ) {
            D_80158570[i].vx = 176;
            func_80156BD0( i );
        }
        if ( D_80158570[i].vy > 136 ) {
            D_80158570[i].vy = -136;
            func_80156BD0( i );
        }
        if ( D_80158570[i].vy < -136 ) {
            D_80158570[i].vy = 136;
            func_80156BD0( i );
        }
    }
    addPrim( ot, &D_801588F8[buf] );
}

// the handlers main runs, by script argument
unkStageHandler_t D_80157A20[2] = {
    { func_801567F8, func_80156A80 },
    { func_80156D88, func_80156FE8 },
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
        D_80157A20[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157A20[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F040);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F088);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F400);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F838);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F83C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8B4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514B8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514CC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514D0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E4);
