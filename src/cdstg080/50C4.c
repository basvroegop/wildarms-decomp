// 50C4.c -- BIN\CDSTG.BIN entry 80, the program of map 80; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg080/50C4.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F040);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F088);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F21C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F220);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F344);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F348);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F444);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F448);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8014F45C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_80150180);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_80150184);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_80150188);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_8015018C);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501D0);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501D4);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501D8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501E8);

INCLUDE_RODATA("asm/cdstg080/nonmatchings/50C4", D_801501EC);

/*
================
func_801540C4

Init handler: takes the first free record for handler n and sets up both buffers' sprite (a
320 x 96 band), its draw mode and two texture windows: the band's 64 x 128 tile, and the whole
page again after it; the wave phase D_80158034 starts at 0 (as cdstg098's func_80158028)
================
*/
void func_801540C4( s32 n )
{
    RECT            tw[2] = { { 0, 128, 64, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80157630;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            D_80158034 = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80155058[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 16, 480 );
                setUV0( sprt, 0, 128 );
                setWH( sprt, 320, 96 );
                setStgDrawMode( &D_80158040[buf], 0, 1, getTPage( 0, 1, 320, 0 ) );
                setStgTexWindow( &D_80155080[buf][0], &tw[0] );
                setStgTexWindow( &D_80155080[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
func_801542E0

Update handler of func_801540C4's record: a record turned off (unk_4 < 0) is freed; else adds
the band to entry 1 of the third ordering table, inside its texture window and draw mode, 172
lines below the view's origin and bobbing by the cosine of the wave phase D_80158034 (/ 1024
while script variable 0 is 0, else / 512), and moves the phase on by 32 (mod 4096; as
cdstg098's func_80158244)
================
*/
void func_801542E0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dy;

    ot = &arg->unk_0[2][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( D_8015F634->unk_44->unk_0[0].n == 0 ) {
        dy = D_8015F634->rcos( D_80158034 ) / 1024 + 172;
    } else {
        dy = D_8015F634->rcos( D_80158034 ) / 512 + 172;
    }
    addPrim( ot, &D_80155080[buf][1] );
    sprt = &D_80155058[buf];
    setXY0( sprt, x, dy + y );
    addPrim( ot, sprt );
    addPrim( ot, &D_80158040[buf] );
    addPrim( ot, &D_80155080[buf][0] );
    D_80158034 = ( D_80158034 + 32 ) & 0xFFF;
}

/*
================
func_801544DC

Init handler: takes the first free record for handler n, without an animation, with unk_8 0
and unk_C 0x800, and sets up both buffers' 240 one-line sprites (224 wide, each on its own
texture line, semi-transparent mode 3, unshaded) and their draw mode
================
*/
void func_801544DC( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             line;

    rec = D_80157630;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0x800;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                for ( line = 0; line < 240; line++ ) {
                    sprt = &D_801550B0[buf][line];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x67 );
                    sprt->clut = getClut( 0, 483 );
                    setUV0( sprt, 0, line );
                    setWH( sprt, 224, 1 );
                }
                setStgDrawMode( &D_80155040[buf], 0, 1, getTPage( 0, 3, 512, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_801545C8

Update handler of func_801544DC's record: unless main's flags 0x60000004, the buffer's 240 line
sprites and their draw mode into entry 1 of the fourth ordering table, each line shifted by
48 - its cosine / 32: the even lines by the phase unk_8, the odd ones by unk_C, both moving on
by 0x80 a line; the phases move on by 4 a frame. A record with a negative id ends
================
*/
void func_801545C8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     even;
    s32     odd;
    s32     dx;
    s32     line;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    even = rec->unk_8;
    odd = rec->unk_C;
    for ( line = 0; line < 240; line++ ) {
        sprt = &D_801550B0[buf][line];
        if ( !( line & 1 ) ) {
            dx = 48 - D_8015F634->rcos( even ) / 32;
        } else {
            dx = 48 - D_8015F634->rcos( odd ) / 32;
        }
        even = ( even + 0x80 ) & 0xFFF;
        odd = ( odd + 0x80 ) & 0xFFF;
        setXY0( sprt, dx + x, line + y );
        addPrim( ot, sprt );
    }
    addPrim( ot, &D_80155040[buf] );
    rec->unk_8 = ( rec->unk_8 + 4 ) & 0xFFF;
    rec->unk_C = ( rec->unk_C + 4 ) & 0xFFF;
}

/*
================
func_801547EC

Init handler: takes the first five free records for handler n, each with a random delay of
0..31 frames (unk_10) and its own animation record (resource 400, entry 5, mode 2, full
colour), 16 apart in a row at the top left of the map on the screen
================
*/
void func_801547EC( s32 n )
{
    unk800D2D38_t   *rec;
    fldLayer_t   *layer;
    s32             count;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    rec = D_80157630;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 5 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = D_8015F634->rand() % 32;
            rec->unk_0 = &D_80157A30[i];
            rec->unk_0->unk_16 = 0x100A;
            rec->unk_0->unk_1D = 2;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 5;
            rec->unk_0->unk_1E = rec->unk_0->unk_1F = rec->unk_0->unk_20 = 0x80;
            rec->unk_0->unk_26.vx = count * 16 - layer->scrollX - 32;
            rec->unk_0->unk_26.vy = 32 - layer->scrollY;
            count++;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80154968

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80154968( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 done;

    anim = rec->unk_0;
    done = 0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 ) || anim->unk_18 == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
func_801549B8

Update handler of func_801547EC's records: unless main's flags 0xE0000004, the delay unk_10
counts down; at 0 the animation starts entry 3, unk_10 goes to -1 and main's flags word unk_60
to 0x01040000. After that, each time the animation has played, it starts again and unk_60 is
set again. A record with a negative id ends
================
*/
void func_801549B8( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 != 0 ) {
        if ( rec->unk_10 > 0 ) {
            rec->unk_10--;
        }
    } else {
        rec->unk_0->unk_14 = 3;
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
        rec->unk_10 = -1;
        D_8015F634->unk_60 = 0x01040000;
    }
    if ( rec->unk_10 == -1 && func_80154968( rec ) ) {
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
        D_8015F634->unk_60 = 0x01040000;
    }
}

/*
================
func_80154AAC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80154AAC( s32 kind )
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
func_80154B08

Init handler: takes the first ten free records for handler n, without an animation, one per
actor kind 4..13 (unk_10), each at the place of the first actor of its kind (unk_8, unk_C)
================
*/
void func_80154B08( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             count;
    s32             i;

    rec = D_80157630;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 10 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = count + 4;
            actor = func_80154AAC( count + 4 );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8;
            count++;
        }
    }
}

/*
================
func_80154BE0

Update handler of func_80154B08's records: the actor of the record's kind bobs in z about its
place by the cosine of the wave phase D_80158034, / 1024 while script variable 0 is 0, else
/ 512
================
*/
void func_80154BE0( unk800D2D38_t *rec )
{
    s32 actor;

    actor = func_80154AAC( rec->unk_10 );
    if ( D_8015F634->unk_44->unk_0[0].n == 0 ) {
        D_8015F634->unk_2C[actor].unk_3C.unk_8 =
            rec->unk_C + D_8015F634->rcos( D_80158034 ) / 1024;
    } else {
        D_8015F634->unk_2C[actor].unk_3C.unk_8 =
            rec->unk_C + D_8015F634->rcos( D_80158034 ) / 512;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80154FF0[4] = {
    { func_801540C4, func_801542E0 },
    { func_801544DC, func_801545C8 },
    { func_801547EC, func_801549B8 },
    { func_80154B08, func_80154BE0 },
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
        D_80154FF0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80154FF0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
