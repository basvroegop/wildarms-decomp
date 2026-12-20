// E844.c -- BIN\CDSTG.BIN entry 2, the program of map 2; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg002/E844.h"

/*
================
func_8015D844

Init handler: takes the first eight free records for handler n, each at a random place
(x 96..223, y 240..367) with a random sideways step (16..79, either way, in unk_1A) and speed
(16..47), and its own animation record (resource 400, entry 55; as cdstg000's func_8015E404)
================
*/
void func_8015D844( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015E9F8;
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
            rec->unk_0 = &D_8015EDF8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 2;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 55;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015D9E8

Update handler: unless main's flags 0xE0000004, the record moves: below y 240 against the
game's unk_410 step first, then x by unk_14 / 16 times unk_1A (unk_14 going down by one a
frame), y by its speed unk_16 in 16ths (the fraction kept in unk_1C); its animation follows,
and the record ends above y -32 or when its id is negative
================
*/
void func_8015D9E8( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_C <= 240 ) {
        rec->unk_8 -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_C -= D_8015F634->unk_18->unk_410->unk_8;
    }
    rec->unk_8 -= ( rec->unk_14 >> 4 ) * rec->unk_1A;
    rec->unk_14--;
    rec->unk_1C += rec->unk_16;
    rec->unk_C -= rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    rec->unk_0->unk_26.vx = rec->unk_8 - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - 120;
    if ( rec->unk_C < -32 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015DB10

Init handler: takes the first free record for handler n, with unk_0, unk_14 and unk_10 cleared,
and sets up both buffers' semi-transparent quad and its draw mode (as cdstg027's func_8015F3C4)
================
*/
void func_8015DB10( s32 n )
{
    unk800D2D38_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = D_8015E9F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_14 = 0;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015F400[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &D_8015E9E0[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015DBB8

Update handler: draws func_8015DB10's quad over the whole screen, the top corners at grey
unk_14 / 16 and the bottom ones black, into entry 1 of the third ordering table; for 64 frames
unk_14 goes up by 22 a frame
================
*/
void func_8015DBB8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    poly = &D_8015F400[buf];
    ot = &arg->unk_0[2][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    c = rec->unk_14 / 16;
    setRGB0( poly, c, c, c );
    setRGB1( poly, c, c, c );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &D_8015E9E0[buf] );
    if ( rec->unk_10 < 64 ) {
        rec->unk_10++;
        rec->unk_14 += 22;
    }
}

/*
================
func_8015DCFC

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void func_8015DCFC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015E9F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015DD48
================
*/
void func_8015DD48( unk800D2D38_t *rec )
{
    u16 *src;
    u16 *dst;
    s32 done;
    s32 step;
    s32 loaded;
    s32 i;
    s32 k;
    s32 n;
    s32 r;
    s32 g;
    s32 b;
    s32 grey;

    done = 0;
    if ( rec->unk_4 < 0 ) {
        if ( rec->unk_10 > 0 ) {
            rec->unk_10--;
        }
        if ( rec->unk_10 == 0 ) {
            done = 1;
            rec->unk_4 = 0;
        }
    } else {
        if ( rec->unk_10 < 60 ) {
            rec->unk_10++;
        }
        if ( rec->unk_10 == 60 ) {
            done = 1;
        }
    }
    step = rec->unk_10 >> 2;
    if ( done ) {
        return;
    }
    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( D_8015F634->unk_48->unk_38->unk_4[i].unk_0.x < 0 ) {
            continue;
        }
        n = D_8015F634->unk_48->unk_38->unk_4[i].unk_0.w * D_8015F634->unk_48->unk_38->unk_4[i].unk_0.h;
        dst = D_8015E5E0;
        src = &CDSTG_MAP_CLUTS[loaded * 256];
        for ( k = 0; k < n; k++ ) {
            r = *src & 0x1F;
            g = ( *src >> 5 ) & 0x1F;
            b = ( *src >> 10 ) & 0x1F;
            grey = ( r + g + b ) / 3;
            if ( r > grey ) {
                r -= step;
                if ( r < grey ) {
                    r = grey;
                }
            }
            if ( r < grey ) {
                r += step;
                if ( r > grey ) {
                    r = grey;
                }
            }
            if ( g > grey ) {
                g -= step;
                if ( g < grey ) {
                    g = grey;
                }
            }
            if ( g < grey ) {
                g += step;
                if ( g > grey ) {
                    g = grey;
                }
            }
            if ( b > grey ) {
                b -= step;
                if ( b < grey ) {
                    b = grey;
                }
            }
            if ( b < grey ) {
                b += step;
                if ( b > grey ) {
                    b = grey;
                }
            }
            *dst++ = r | g << 5 | b << 10 | ( *src++ & 0x8000 );
        }
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015E5E0 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015E598[3] = {
    { func_8015D844, func_8015D9E8 },
    { func_8015DB10, func_8015DBB8 },
    { func_8015DCFC, func_8015DD48 },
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
        D_8015E598[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015E598[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015E090

Empty (splat wrote it; its parameters are not known)
================
*/
void func_8015E090( void )
{
}

/*
================
func_8015E098

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015E098( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015E104
================
*/
void func_8015E104( void )
{
    D_8015F634->unk_18->unk_434[0] = 0;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0x638;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0x260;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 0xC;
}

/*
================
func_8015E144
================
*/
void func_8015E144( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

/*
================
func_8015E15C
================
*/
s16 func_8015E15C( void )
{
    return D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015E184

Loads the map's CLUTs unchanged: for each of the 18 rects of D_8012D108's unk_38 in use (x not
negative), the next 256-entry CLUT of the map data is copied to D_8015E7E0 and loaded into it
(func_8015DD48 loads them faded to grey)
================
*/
void func_8015E184( void )
{
    s32 i;
    s32 n;
    s32 k;
    s32 loaded;
    u16 *dst;
    u16 *src;

    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( D_8015F634->unk_48->unk_38->unk_4[i].unk_0.x < 0 ) {
            continue;
        }
        n = D_8015F634->unk_48->unk_38->unk_4[i].unk_0.w * D_8015F634->unk_48->unk_38->unk_4[i].unk_0.h;
        src = &CDSTG_MAP_CLUTS[loaded * 256];
        dst = D_8015E7E0;
        for ( k = 0; k < n; k++ ) {
            *dst++ = *src++;
        }
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015E7E0 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

/*
================
func_8015E298
================
*/
void func_8015E298( void )
{
    D_8015F634->unk_60 = 0x40040005;
}

/*
================
func_8015E2B0

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015E2B0( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            if ( !( game->unk_14[id].unk_1 & 0x40 ) ) {
                game->unk_14[id].unk_4 = game->unk_14[id].unk_6;
            }
            game->unk_14[id].unk_8 = game->unk_14[id].unk_A;
        }
    }
}

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F040);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F088);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F08C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F10C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F110);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F2F4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F2F8);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F41C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F420);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F944);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F948);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F9E0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156514);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156518);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8015651C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156520);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156554);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156558);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8015655C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156574);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156578);
