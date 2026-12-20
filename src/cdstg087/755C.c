// 755C.c -- BIN\CDSTG.BIN entry 87, the program of map 87; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg087/755C.h"

/*
================
func_8015655C

Init handler: takes the first free record for handler n and sets up both buffers' four sprites
(160 x 128 each, a 2 x 2 tiling of the texture) and draw mode
================
*/
void func_8015655C( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_80156D40;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    sprt = &D_80157760[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 482 );
                    setUV0( sprt, 0, k / 2 * 128 );
                    setWH( sprt, 160, 128 );
                }
                setStgDrawMode( &D_80157748[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015664C

Update handler: unless main's flag 0x40000000 is set, places the four sprites at the view's
origin and adds them and their draw mode to the ordering table
================
*/
void func_8015664C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     k;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    for ( k = 0; k < 4; k++ ) {
        sprt = &D_80157760[buf][k];
        setXY0( sprt, k % 2 * 160 + x, k / 2 * 128 + y );
        addPrim( ot, sprt );
    }
    addPrim( ot, &D_80157748[buf] );
}

/*
================
func_80156768

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156768( s32 kind )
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
func_801567C4

Init handler: takes the first free record for handler n, without an animation, at the place of
the actor of the kind in script variable 0 (in 16ths), with a step of 12 in the direction of
script variable 1 (unk_14 its sine, unk_16 its cosine part)
================
*/
void func_801567C4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = D_80156D40;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_80156768( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4 << 4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8 << 4;
            dir = D_8015F634->unk_44->unk_0[1].n;
            rec->unk_14 = D_8015F634->rsin( dir ) * 12 / 4096;
            rec->unk_16 = D_8015F634->rcos( dir ) * 12 / 4096;
            return;
        }
    }
}

/*
================
func_80156900

Update handler of func_801567C4's record: unless main's flags 0x60000000, puts the actor of the
kind in script variable 0 at the record's place, then moves the place by its step; below x 0x130
(in 16ths), or with a negative id, the record ends
================
*/
void func_80156900( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 >= 0 ) {
        actor = func_80156768( D_8015F634->unk_44->unk_0[0].n );
        D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 / 16;
        D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C / 16;
        rec->unk_8 += rec->unk_14;
        rec->unk_C += rec->unk_16;
        if ( rec->unk_8 >= 0x130 ) {
            return;
        }
    }
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_80156D00[2] = {
    { func_8015655C, func_8015664C },
    { func_801567C4, func_80156900 },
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
        D_80156D00[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156D00[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F040);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F088);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F10C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F110);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F114);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F138);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F13C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F260);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F264);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F308);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F30C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503F0);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503F4);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503F8);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503FC);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150420);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150424);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150428);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8015043C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150440);
