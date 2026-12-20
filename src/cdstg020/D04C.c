// D04C.c -- BIN\CDSTG.BIN entry 20, the program of map 20; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg020/D04C.h"

/*
================
func_8015C04C

Init handler: unless a record already runs handler 1, takes the first 15 free records for
handler n, one per place of D_8015CEC4 (its index in unk_10, x and y in 16ths in unk_8 and unk_C,
its kind in unk_1A), and sets up both buffers' sprite for each: a semi-transparent POLY_FT4 with
the texture area of its kind
================
*/
void func_8015C04C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             count;
    s32             kind;
    s32             buf;

    rec = D_8015D850;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015D850;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = count;
            rec->unk_8 = D_8015CEC4[count].unk_0 << 4;
            rec->unk_C = D_8015CEC4[count].unk_2 << 4;
            kind = D_8015CEC4[count].unk_4;
            rec->unk_1A = kind;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015D388[buf][count];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 896, 0 );
                poly->clut = getClut( 0, 489 );
                setUV4( poly,
                        D_8015CEAC[kind].x, D_8015CEAC[kind].y,
                        D_8015CEAC[kind].x + D_8015CEAC[kind].w, D_8015CEAC[kind].y,
                        D_8015CEAC[kind].x, D_8015CEAC[kind].y + D_8015CEAC[kind].h,
                        D_8015CEAC[kind].x + D_8015CEAC[kind].w,
                        D_8015CEAC[kind].y + D_8015CEAC[kind].h );
            }
            count++;
        }
    }
}

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C240);

#ifdef NON_MATCHING
/*
================
func_8015C240

Update handler of func_8015C04C's records: the record's sprite, at its place in 16ths less
(128, 64) from the view's origin, into entry 511 of the first ordering table; unless main's
flags 0x404, the place then moves against the player's step (times 16, plus 4) and wraps around
at 0x1C00 by 0x1400. A record with a negative id ends

Parked: the constant association is solved (div - 128 + x keeps x - 128 together, unk_8 - 4 -
step * 16 keeps step * 16 + 4; the old draft's locals and interface copy are gone); one
register choice is left: retail loads kind right after unk_10 into the register it shifts in
place (t0, before x and y), this source later into another, which costs a delay slot (the same
in cdstg003's twin func_8015BDA0). Declaration orders and kind first were compiled
Lane 105: kind's register follows the evaluation order of x1, not kind's statement: retail
loads w (kind * 8) after x1's division, so the sum came first; with w first (w + ( ... )), the
draft's, GCC gives kind v1 and the load sits late. 54 term orders of x1 compiled: sum-first
spellings give kind t0 (retail's x and y registers too) but fold reassociates the sum (x - 128
no longer shared); the closest, x + ( rec->unk_8 / 16 - 128 ) + w, is one operand order off
(not adopted: not a spelling anyone writes beside x0's). setXYWH (any x0 spelling): worse.
Permuter (control, from that state): exact only with a ( long long ) cast on x1's division
(Section F, not taken)
================
*/
void func_8015C240( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;
    s32         kind;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    poly = &D_8015D388[buf][rec->unk_10];
    kind = rec->unk_1A;
    setXY4( poly,
            rec->unk_8 / 16 - 128 + x, rec->unk_C / 16 - 64 + y,
            D_8015CEAC[kind].w + ( rec->unk_8 / 16 - 128 + x ), rec->unk_C / 16 - 64 + y,
            rec->unk_8 / 16 - 128 + x, D_8015CEAC[kind].h + ( rec->unk_C / 16 - 64 + y ),
            D_8015CEAC[kind].w + ( rec->unk_8 / 16 - 128 + x ),
            D_8015CEAC[kind].h + ( rec->unk_C / 16 - 64 + y ) );
    addPrim( ot, poly );
    if ( D_8015F634->unk_10 & 0x404 ) {
        return;
    }
    rec->unk_8 = rec->unk_8 - 4 - D_8015F634->unk_18->unk_410->unk_4 * 16;
    rec->unk_C = rec->unk_C - 4 - D_8015F634->unk_18->unk_410->unk_8 * 16;
    if ( rec->unk_8 > 0x1C00 ) {
        rec->unk_8 -= 0x1C00;
    }
    if ( rec->unk_8 < 0 ) {
        rec->unk_8 += 0x1C00;
    }
    if ( rec->unk_C > 0x1400 ) {
        rec->unk_C -= 0x1400;
    }
    if ( rec->unk_C < 0 ) {
        rec->unk_C += 0x1400;
    }
}
#endif

/*
================
func_8015C4D8

Init handler: takes the first free record for handler n, with unk_0, unk_14 and unk_10 cleared,
and sets up both buffers' semi-transparent quad and its draw mode (as cdstg027's func_8015F3C4)
================
*/
void func_8015C4D8( s32 n )
{
    unk800D2D38_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = D_8015D850;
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
                poly = &D_8015E258[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &D_8015D838[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015C580

Update handler: draws func_8015C4D8's quad over the whole screen, the top corners at grey
unk_14 / 16 and the bottom ones black, into entry 1 of the fourth ordering table; for 64 frames
unk_14 goes up by 22 a frame (cdstg002's func_8015DBB8 with another table)
================
*/
void func_8015C580( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    poly = &D_8015E258[buf];
    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    c = rec->unk_14 / 16;
    setRGB0( poly, c, c, c );
    setRGB1( poly, c, c, c );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &D_8015D838[buf] );
    if ( rec->unk_10 < 64 ) {
        rec->unk_10++;
        rec->unk_14 += 22;
    }
}

/*
================
func_8015C6C4

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void func_8015C6C4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015D850;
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
func_8015C710

Fades the map's colour tables toward grey and back: the record's unk_10 counts 0..60 (back to
0 and the record off when its unk_4 is negative); the colours move a quarter of it per step
================
*/
void func_8015C710( unk800D2D38_t *rec )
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
        dst = D_8015CF88;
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
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015CF88 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015CF3C[3] = {
    { func_8015C04C, func_8015C240 },
    { func_8015C4D8, func_8015C580 },
    { func_8015C6C4, func_8015C710 },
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
        D_8015CF3C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015CF3C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015CA58
================
*/
void func_8015CA58( void )
{
    D_8015F634->unk_18->unk_434[2] = 0;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0x528;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0x680;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 0xC;
}

/*
================
func_8015CA98
================
*/
void func_8015CA98( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

/*
================
func_8015CAB0

Loads the map's CLUTs unchanged: for each of the 18 rects of D_8012D108's unk_38 in use (x not
negative), the next 256-entry CLUT of the map data is copied to D_8015D188 and loaded into it
(func_8015C710 loads them faded to grey)
================
*/
void func_8015CAB0( void )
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
        dst = D_8015D188;
        for ( k = 0; k < n; k++ ) {
            *dst++ = *src++;
        }
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015D188 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

/*
================
func_8015CBC4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015CBC4( void )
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

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F040);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F088);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F22C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F230);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F248);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F24C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F580);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F584);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F6C0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8014F6C4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801502DC);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801502E0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80150438);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582E0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582E4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582E8);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_801582EC);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158370);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158374);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158378);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_8015838C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/D04C", D_80158390);
