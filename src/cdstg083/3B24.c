// 3B24.c -- BIN\CDSTG.BIN entry 83, the program of map 83; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg083/3B24.h"

INCLUDE_ASM("asm/cdstg083/nonmatchings/3B24", func_80152B24);

#ifdef NON_MATCHING
/*
================
func_80152B24

Init handler: takes the first free record for handler n with unk_10 from the second argument,
unk_8 and unk_C cleared and unk_16 at 0xF00, and sets up both buffers' two rows of 24 strips
(176 x 2, the first row semi-transparent) and their draw mode

Parked: registers only. GCC hoists the CLUT constant 0x78C0 out of the strip loop (into t2),
retail builds it in the loop and keeps the tag word in t2 and the table in t3; the code as a
default with an override, a ternary, if / else, and its place before or after the tag do not
change that (tried). Lane 68: -dL shows the inner loop at 28 insns; at 30 (setcode with the
?: inline) the loop pass keeps 0x78C0 in the loop as retail, but then the code is set after the tag.
Lane 105: -dL moves the tag word (regno 102) and 0x78C0 (103) at life 1 and then finds 176 and 2
not desirable (the threshold falls as movables are moved); retail moves only the tag. A walking
sprt (sprt++), the stores through &D_80154870[buf][row][k] without sprt, setClut, sprt->w / h:
no better (the pointer walk and no-local forms worse)
================
*/
// RULE-EXCEPTION: R25, defined with a second parameter that main's call through the table
// (unk_0( argc )) does not pass: retail stores $a1, which nothing in the function sets
void func_80152B24( s32 n, s32 arg )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             row;
    s32             k;
    s32             code;

    rec = D_80154FF0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = arg;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            rec->unk_16 = 0xF00;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            // or 0x65
            for ( buf = 0; buf < 2; buf++ ) {
                for ( row = 0; row < 2; row++ ) {
                    for ( k = 0; k < 24; k++ ) {
                        sprt = &D_80154870[buf][row][k];
                        code = 0x65;
                        if ( row == 0 ) {
                            code = 0x66;
                        }
                        sprt->tag = 4 << 24;
                        setcode( sprt, code );
                        sprt->clut = getClut( 0, 483 );
                        setWH( sprt, 176, 2 );
                    }
                }
                setStgDrawMode( &D_801568E8[buf], 0, 1, getTPage( 0, 1, 512, 0 ) );
            }
            return;
        }
    }
}
#endif

/*
================
func_80152C2C

Update handler of func_80152B24's record: unless main's flags 0x60000000 (a record turned off
is freed), adds to ordering table 0 (entry 511) both rows of 24 two-pixel strips at the screen
offset + 64, 24 down and rising with unk_16 / 16: each strip's u waves with the phase unk_8
(64 on per strip), the first row's v from 140 with a brightness waving with unk_8, the second
row's v from 64 less a 64th of the sine of unk_C; then the draw mode. unk_8 moves on by 16,
unk_C by 8, and unk_16 goes down by 2 to 0
================
*/
void func_80152C2C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         top;
    s32         rise;
    s32         wave;
    s32         x;
    s32         y;
    s32         phase;
    s32         u;
    s32         v;
    s32         bright;
    s32         row;
    s32         i;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    phase = rec->unk_8;
    wave = rec->unk_8;
    top = 64 - D_8015F634->rsin( rec->unk_C ) / 64;
    rise = rec->unk_16 / 16;
    for ( row = 0; row < 2; row++ ) {
        for ( i = 0; i < 24; i++ ) {
            sprt = &D_80154870[buf][row][i];
            u = 40 - D_8015F634->rsin( phase ) * 40 / 4096;
            if ( row == 0 ) {
                v = i * 2 + 140;
                bright = 96 - D_8015F634->rsin( wave ) * 80 / 4096;
                setRGB0( sprt, bright, bright, bright );
            } else {
                v = top + i * 2;
            }
            phase = ( phase + 64 ) & 0xFFF;
            setUV0( sprt, u, v );
            setXY0( sprt, x + 64, i * 2 + ( y + 24 ) - rise );
            addPrim( ot, sprt );
        }
    }
    addPrim( ot, &D_801568E8[buf] );
    rec->unk_8 = ( rec->unk_8 + 16 ) & 0xFFF;
    rec->unk_C = ( rec->unk_C + 8 ) & 0xFFF;
    if ( rec->unk_16 != 0 ) {
        rec->unk_16 -= 2;
    }
}

/*
================
func_80152F44

Starts flake i again: 120 above the middle and 512 deep, at a random x in a band whose width
follows the flake's timer D_80154744 (-99, never started, counts as 480), with a random shape
(0..3) and fall speed (1..2), as cdstg098's func_8015861C
================
*/
void func_80152F44( s32 i )
{
    s32 t;
    s32 w;
    s32 n;

    t = D_80154744[i];
    if ( t == -99 ) {
        t = 480;
    }
    w = t - 479;
    if ( w < 0 ) {
        w = t - 416;
    }
    n = ( w >> 6 ) + 1;
    D_80155BB0[i].vx = D_8015F634->rand() % n * 9 - n * 9 / 2;
    D_80155BB0[i].vy = -120;
    D_80155BB0[i].vz = 512;
    D_80155D60[i] = D_8015F634->rand() % 4;
    D_80156840[i] = D_8015F634->rand() % 2 + 1;
}

/*
================
func_801530C0

Init handler: takes the first free record for handler n, clears the three turns and sets up the
54 flakes: started by func_80152F44 (their timers D_80154744 are data), at scale 1, unturned,
with a grey semi-transparent triangle per buffer (cdstg098's func_80158738 without the timers)
================
*/
void func_801530C0( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_F3         *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_80154FF0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            D_801568B0.vx = D_801568B0.vy = D_801568B0.vz = 0;
            D_801559F8.vx = D_801559F8.vy = D_801559F8.vz = 0;
            D_80156818.vx = D_80156818.vy = D_80156818.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF3 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x22 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 54; k++ ) {
                    func_80152F44( k );
                    D_80155A00[k].vx = 0x1000;
                    D_80155A00[k].vy = 0x1000;
                    D_80155A00[k].vz = 0x1000;
                    D_80155DF0[k].vx = D_80155DF0[k].vy = D_80155DF0[k].vz = 0;
                    poly = &D_80155FA8[buf][k];
                    poly->tag = 4 << 24;
                    setcode( poly, 0x22 );
                    setRGB0( poly, 0xC0, 0xC0, 0xC0 );
                }
            }
            return;
        }
    }
}

/*
================
func_80153240

Update handler: the 54 flakes, as cdstg098's func_801588EC: each one whose timer has run out
(-99: never) is placed in the view: its point turned by D_801568B0, then its own turn
D_80155DF0 and scale D_80155A00 about it; its triangle (shape D_80155D60) goes into entry 1 of
the second ordering table. It falls by its speed down to 152 and stays there (it does not start
again); its turn moves on by a random 0..56 about x and y
================
*/
void func_80153240( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F3 *poly;
    s32     shape;
    s32     i;

    ot = &arg->unk_0[1][1];
    D_8015F634->RotMatrix( &D_801568B0, &D_801568C8 );
    for ( i = 0; i < 54; i++ ) {
        if ( D_80154744[i] == -99 ) {
            continue;
        }
        if ( --D_80154744[i] > 0 ) {
            continue;
        }
        D_80154744[i] = 1;
        gte_SetRotMatrix( &D_801568C8 );
        gte_SetTransMatrix( &D_801568C8 );
        gte_ApplyRotMatrix( &D_80155BB0[i], &D_801568B8 );
        D_8015F634->TransMatrix( &D_80155DD0, &D_801568B8 );
        D_8015F634->RotMatrix( &D_801559F8, &D_80155DD0 );
        gte_ldclmv( &D_80155DD0 );
        gte_rtir();
        gte_stclmv( &D_80155DD0 );
        gte_ldclmv( (char *)&D_80155DD0 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80155DD0 + 2 );
        gte_ldclmv( (char *)&D_80155DD0 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80155DD0 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_80156818 are
        // SVECTORs
        D_8015F634->ScaleMatrix( &D_80155DD0, &D_80155A00[i] );
        D_8015F634->RotMatrix( &D_80155DF0[i], &D_80156820 );
        D_8015F634->TransMatrix( &D_80156820, &D_80156818 );
        gte_SetRotMatrix( &D_80156820 );
        gte_SetTransMatrix( &D_80156820 );
        gte_ldclmv( &D_80155DD0 );
        gte_rtir();
        gte_stclmv( &D_80155DD0 );
        gte_ldclmv( (char *)&D_80155DD0 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80155DD0 + 2 );
        gte_ldclmv( (char *)&D_80155DD0 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80155DD0 + 4 );
        gte_SetRotMatrix( &D_80155DD0 );
        gte_SetTransMatrix( &D_80155DD0 );
        poly = &D_80155FA8[buf][i];
        shape = D_80155D60[i];
        gte_ldv0( &D_801546E4[shape][0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &D_801546E4[shape][1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &D_801546E4[shape][2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        addPrim( ot, poly );
        if ( D_80155BB0[i].vy < 152 ) {
            D_80155BB0[i].vy += D_80156840[i];
        }
        D_80155DF0[i].vx += D_8015F634->rand() % 8 * 8;
        D_80155DF0[i].vy += D_8015F634->rand() % 8 * 8;
    }
}

/*
================
func_80153858

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80153858( s32 kind )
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
func_801538B4

Starts flake n (script variable 1) at once with shape 1 at the screen place of the first actor
of kind n, 512 deep
================
*/
void func_801538B4( void )
{
    s32 n;
    s32 actor;

    n = D_8015F634->unk_44->unk_0[1].n;
    actor = func_80153858( n );
    D_80155BB0[n].vx = D_8015F634->unk_2C[actor].unk_3C.unk_4 - D_8015F634->unk_1C[0]->scrollX - 160;
    D_80155BB0[n].vy = D_8015F634->unk_2C[actor].unk_3C.unk_8 - D_8015F634->unk_1C[0]->scrollY - 120;
    D_80155BB0[n].vz = 512;
    D_80154744[n] = 1;
    D_80155D60[n] = 1;
}

/*
================
func_80153988

Init handler: takes the first free record for handler n at step 0 of D_801547B0 (its delay in
unk_10) and gives it its own animation record (resource 400, entry 11) at 320, 0
================
*/
void func_80153988( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80154FF0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            rec->unk_10 = D_801547B0[rec->unk_8].unk_0;
            rec->unk_0 = &D_801553F0[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 11;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 0;
            rec->unk_0->unk_26.vz = 0;
            return;
        }
    }
}

/*
================
func_80153A4C

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80153A4C( unk800D2D38_t *rec )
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
func_80153A9C

Update handler of func_80153988's record: unk_10 counts down; at 0 the animation starts again
at step unk_8 of D_801547B0 (mirrored when the step says so) and the screen fades from 0x40 to
0xC0 in 0x20 frames, with main's flags unk_60 at 0x01040006; at -5 it fades back in 4 frames;
below that, once the animation is done, the next step's delay goes to unk_10
================
*/
void func_80153A9C( unk800D2D38_t *rec )
{
    switch ( rec->unk_10 ) {
    case 0:
        if ( D_801547B0[rec->unk_8++].unk_2 == 0 ) {
            rec->unk_0->unk_16 = 0x1002;
        } else {
            rec->unk_0->unk_16 = 0x1003;
        }
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
        rec->unk_0->unk_26.vx = 0;
        D_8015F634->unk_4C->unk_6 = 0x40;
        D_8015F634->unk_4C->unk_A = 0x40;
        D_8015F634->unk_4C->unk_E = 0x40;
        D_8015F634->unk_4C->unk_8 = 0xC0;
        D_8015F634->unk_4C->unk_C = 0xC0;
        D_8015F634->unk_4C->unk_10 = 0xC0;
        D_8015F634->unk_4C->unk_4 = 0x20;
        D_8015F634->unk_4C->unk_0 = 0x101;
        D_8015F634->unk_60 = 0x01040006;
        break;
    case -5:
        D_8015F634->unk_4C->unk_6 = 0xC0;
        D_8015F634->unk_4C->unk_A = 0xC0;
        D_8015F634->unk_4C->unk_E = 0xC0;
        D_8015F634->unk_4C->unk_8 = 0x40;
        D_8015F634->unk_4C->unk_C = 0x40;
        D_8015F634->unk_4C->unk_10 = 0x40;
        D_8015F634->unk_4C->unk_4 = 4;
        D_8015F634->unk_4C->unk_0 = 0x101;
        break;
    default:
        if ( rec->unk_10 < 0 && func_80153A4C( rec ) ) {
            rec->unk_10 = D_801547B0[rec->unk_8].unk_0;
            rec->unk_0->unk_26.vx = 320;
        }
        break;
    }
    rec->unk_10--;
}

/*
================
func_80153C70

Init handler: takes the first three free records, for handlers n, n + 1 and n + 2, each with its
own animation record (resource 400): the first (entry 12) at the place in script variables 0 and
1; the other two (entries 15 and 20) waiting 22 frames, with that place in unk_8 / unk_C, 32 and
64 lower
================
*/
void func_80153C70( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80154FF0;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n + count;
            rec->unk_0 = &D_801553F0[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_26.vz = 0;
            if ( count == 0 ) {
                rec->unk_10 = 0;
                rec->unk_0->unk_14 = 12;
                rec->unk_0->unk_26.vx = D_8015F634->unk_44->unk_0[0].n;
                rec->unk_0->unk_26.vy = D_8015F634->unk_44->unk_0[1].n;
            } else {
                if ( count == 1 ) {
                    rec->unk_8 = D_8015F634->unk_44->unk_0[0].n;
                    rec->unk_C = D_8015F634->unk_44->unk_0[1].n + 32;
                    rec->unk_10 = 22;
                    rec->unk_0->unk_14 = 15;
                    rec->unk_0->unk_26.vx = 320;
                    rec->unk_0->unk_26.vy = 0;
                } else {
                    rec->unk_8 = D_8015F634->unk_44->unk_0[0].n;
                    rec->unk_C = D_8015F634->unk_44->unk_0[1].n + 64;
                    rec->unk_10 = 22;
                    rec->unk_0->unk_14 = 20;
                    rec->unk_0->unk_26.vx = 320;
                    rec->unk_0->unk_26.vy = 0;
                }
            }
            count++;
        }
    }
}

/*
================
func_80153E00

Update handler of the first of func_80153C70's records: once its animation is done it plays
entry 13; 24 frames later entry 16; once that is done the record is freed
================
*/
void func_80153E00( unk800D2D38_t *rec )
{
    switch ( rec->unk_10 ) {
    case 0:
        if ( func_80153A4C( rec ) ) {
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_14 = 13;
            rec->unk_8 = 24;
            rec->unk_10++;
        }
        break;
    case 1:
        if ( --rec->unk_8 == 0 ) {
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_14 = 16;
            rec->unk_8 = 24;
            rec->unk_10++;
        }
        break;
    case 2:
        if ( func_80153A4C( rec ) ) {
            rec->unk_4 = 0;
        }
        break;
    }
}

/*
================
func_80153EE0

Update handler of the second of func_80153C70's records: when its wait runs out it plays entry
15 at its place unk_8 / unk_C, then rises by 1 a frame until the animation is done and the
record is freed
================
*/
void func_80153EE0( unk800D2D38_t *rec )
{
    if ( rec->unk_10 == 0 ) {
        rec->unk_0->unk_16 = 0x1002;
        rec->unk_0->unk_14 = 15;
        rec->unk_0->unk_26.vx = rec->unk_8;
        rec->unk_0->unk_26.vy = rec->unk_C;
    } else if ( rec->unk_10 < 0 ) {
        rec->unk_0->unk_26.vy--;
        if ( func_80153A4C( rec ) ) {
            rec->unk_4 = 0;
        }
    }
    rec->unk_10--;
}

/*
================
func_80153F8C

Update handler of the third of func_80153C70's records: as func_80153EE0 with entry 20, rising
by 3 a frame
================
*/
void func_80153F8C( unk800D2D38_t *rec )
{
    if ( rec->unk_10 == 0 ) {
        rec->unk_0->unk_16 = 0x1002;
        rec->unk_0->unk_14 = 20;
        rec->unk_0->unk_26.vx = rec->unk_8;
        rec->unk_0->unk_26.vy = rec->unk_C;
    } else if ( rec->unk_10 < 0 ) {
        rec->unk_0->unk_26.vy -= 3;
        if ( func_80153A4C( rec ) ) {
            rec->unk_4 = 0;
        }
    }
    rec->unk_10--;
}

/*
================
func_80154038

Init handler: takes the first free record for handler n, its height unk_C at 0xC00 (in 16ths)
and 810 frames to wait, with its own animation record (resource 400, entry 14) at 0, 192
================
*/
void func_80154038( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80154FF0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_C = 0xC00;
            rec->unk_10 = 810;
            rec->unk_0 = &D_801553F0[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 14;
            rec->unk_0->unk_26.vx = 0;
            rec->unk_0->unk_26.vy = 192;
            rec->unk_0->unk_26.vz = 0;
            return;
        }
    }
}

/*
================
func_801540F4

Update handler of func_80154038's record: the animation rises with unk_C / 16 (4 a frame in
16ths); when the wait runs out it plays entry 17 and main's flags unk_60 go to 0x01040009; once
that is done the record is freed
================
*/
void func_801540F4( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    rec->unk_C -= 4;
    if ( --rec->unk_10 == 0 ) {
        rec->unk_0->unk_16 = 0x1002;
        rec->unk_0->unk_10 = 400;
        rec->unk_0->unk_14 = 17;
        D_8015F634->unk_60 = 0x01040009;
    } else if ( rec->unk_10 < 0 && func_80153A4C( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_801541A8

Init handler: takes the first free record for handler n at step 0 of D_801547CC (its delay in
unk_10) and gives it its own animation record (resource 400, entry 18) at 320, 0
================
*/
void func_801541A8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80154FF0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            rec->unk_10 = D_801547CC[rec->unk_8].unk_0;
            rec->unk_0 = &D_801553F0[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 18;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 0;
            rec->unk_0->unk_26.vz = 0;
            return;
        }
    }
}

/*
================
func_8015426C

Update handler of func_801541A8's record: unk_10 counts down; at 0 the animation starts again
at step unk_8 of D_801547CC (mirrored when the step says so), at the step's map place on the
screen; below 0, once the animation is done, the next step's delay goes to unk_10 and the
animation moves off screen
================
*/
void func_8015426C( unk800D2D38_t *rec )
{
    if ( rec->unk_10 == 0 ) {
        if ( D_801547CC[rec->unk_8].unk_2 == 0 ) {
            rec->unk_0->unk_16 = 0x1002;
        } else {
            rec->unk_0->unk_16 = 0x1003;
        }
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
        rec->unk_0->unk_26.vx = D_801547CC[rec->unk_8].unk_4 - D_8015F634->unk_1C[0]->scrollX - 160;
        rec->unk_0->unk_26.vy = D_801547CC[rec->unk_8].unk_6 - D_8015F634->unk_1C[0]->scrollY - 120;
        rec->unk_8++;
    } else if ( rec->unk_10 < 0 && func_80153A4C( rec ) ) {
        rec->unk_10 = D_801547CC[rec->unk_8].unk_0;
        rec->unk_0->unk_26.vx = 320;
        rec->unk_0->unk_26.vy = 0;
    }
    rec->unk_10--;
}

// the handlers main runs, by script argument
unkStageHandler_t D_801547FC[8] = {
    { (void (*)( s32 n ))func_80152B24, func_80152C2C },
    { func_801530C0, func_80153240 },
    { func_80153988, func_80153A9C },
    { func_80153C70, func_80153E00 },
    { NULL, func_80153EE0 },
    { NULL, func_80153F8C },
    { func_80154038, func_801540F4 },
    { func_801541A8, func_8015426C },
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
        D_801547FC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801547FC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F040);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F088);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F08C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F20C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F210);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F38C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8014F390);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506D8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506DC);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506E0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_801506E4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150740);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150744);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150748);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_80150758);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/3B24", D_8015075C);
