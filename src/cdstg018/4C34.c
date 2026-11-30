// 4C34.c -- BIN\CDSTG.BIN entry 18, the program of map 18; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg018/4C34.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F040);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F088);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F08C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F314);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F318);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F31C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F370);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F374);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F9D0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F9D4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015100C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151010);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151014);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151018);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015107C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151080);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151084);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151098);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015109C);

/*
================
func_80153C34
================
*/
void func_80153C34( void )
{
    D_8015F634->unk_60 = 0x4004000A;
}

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80153C4C);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80153DF0);

/*
================
func_8015407C

Init handler: takes the first free record for handler n with unk_C and unk_1C at -0x800, and
sets up both buffers' two sprites (320 x 384, each with a texture window of its 128 x 128
tile), their draw mode, and a texture window of the whole page after them
================
*/
void func_8015407C( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 128, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             row;

    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = -0x800;
            rec->unk_1C = -0x800;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    sprt = &D_801579B8[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 484 );
                    // BUG: row is never set (retail reads a saved register that nothing writes);
                    // the texture windows say j was meant
                    setUV0( sprt, 0, row * 128 );
                    setWH( sprt, 320, 384 );
                    setStgTexWindow( &D_80157A08[buf][j], &tw[j] );
                }
                setStgDrawMode( &D_801579A0[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
                setStgTexWindow( &D_80157A80[buf], &tw[2] );
            }
            return;
        }
    }
}

/*
================
func_801542FC

Update handler of func_8015407C's record: adds the buffer's page window, both sprites with
their texture windows and the draw mode to ordering table 0 (entry 511), the sprites at
unk_C / 16 and unk_1C / 16 below the screen offset. While script variable 4 is 0, variable 3
(their brightness) goes up by 1 a frame to 0x80. Both offsets scroll against the player's z
step, the second at half the speed, and wrap in -0x800..0
================
*/
void func_801542FC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         step;
    s32         dy;
    s32         bright;
    s32         j;

    ot = arg->unk_0[0] + 511;
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    step = D_8015F634->unk_18->unk_410->unk_8;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    addPrim( ot, &D_80157A80[buf] );
    for ( j = 0; j < 2; j++ ) {
        sprt = &D_801579B8[buf][j];
        if ( j == 0 ) {
            dy = rec->unk_C / 16;
        } else {
            dy = rec->unk_1C / 16;
        }
        setXY0( sprt, x, dy + y );
        if ( D_8015F634->unk_44->unk_0[4].n == 0 && D_8015F634->unk_44->unk_0[3].n != 0x80 ) {
            D_8015F634->unk_44->unk_0[3].n++;
        }
        bright = D_8015F634->unk_44->unk_0[3].n;
        setRGB0( sprt, bright, bright, bright );
        addPrim( ot, sprt );
        addPrim( ot, &D_80157A08[buf][j] );
    }
    addPrim( ot, &D_801579A0[buf] );
    rec->unk_C -= ( step << 4 ) >> 1;
    rec->unk_1C -= ( step << 4 ) >> 2;
    if ( rec->unk_C < -0x800 ) {
        rec->unk_C += 0x800;
    }
    if ( rec->unk_1C < -0x800 ) {
        rec->unk_1C += 0x800;
    }
    if ( rec->unk_C > 0 ) {
        rec->unk_C -= 0x800;
    }
    if ( rec->unk_1C > 0 ) {
        rec->unk_1C -= 0x800;
    }
}

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_801545D0);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_801547D8);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154AB8);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154C40);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154F1C);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154FD4);

/*
================
func_801552A0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801552A0( s32 kind )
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
func_801552FC

Init handler: takes the first free record for handler n, without an animation, at the place of
the actor of kind 58, 32 on in z (in 16ths), with a step of 4 per unit in the direction of
script variable 5 (unk_14 its sine, unk_16 its cosine part; as cdstg087's func_801567C4)
================
*/
void func_801552FC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_801552A0( 58 );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4 << 4;
            rec->unk_C = ( D_8015F634->unk_2C[actor].unk_3C.unk_8 + 32 ) << 4;
            dir = D_8015F634->unk_44->unk_0[5].n;
            rec->unk_14 = D_8015F634->rsin( dir ) / 1024 * 16;
            rec->unk_16 = D_8015F634->rcos( dir ) / 1024 * 16;
            return;
        }
    }
}

/*
================
func_80155420

Update handler of func_801552FC's record: unless main's flags 0x60000000, puts the actor of kind
59 at the record's place, then moves the place by its step. A record with a negative id ends
(as cdstg088's func_801530AC)
================
*/
void func_80155420( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    actor = func_801552A0( 59 );
    D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C / 16;
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
}

// the handlers main runs, by script argument
unkStageHandler_t D_801558F4[4] = {
    { func_80153C4C, func_80153DF0 },
    { func_8015407C, func_801542FC },
    { func_80154AB8, func_80154FD4 },
    { func_801552FC, func_80155420 },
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
        D_801558F4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801558F4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
