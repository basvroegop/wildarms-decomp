// C158.c -- BIN\CDSTG.BIN entry 123, the program of map 123; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg123/C158.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F040);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F088);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F08C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F314);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F318);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F31C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F3C0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F500);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F504);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014FC0C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014FC10);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014FCD8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527B8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527BC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527C0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527C4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152820);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152824);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152884);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152894);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528B0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528CC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528DC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528EC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529D8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529DC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529F8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529FC);


/*
================
func_8015B158

Every actor of kind 0x42: its unk_64 to 0
================
*/
void func_8015B158( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x42 ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

/*
================
func_8015B1D0

Init handler: unless a record already runs handler 1, takes the first free record for handler
n (unk_C 0x200, unk_8 and unk_10 cleared, unk_1A 2), and sets up both buffers' 20 sprites (32 x
160, each with the texture area and window of its kind, by column % 10: D_8015C0B8), their draw
mode, and a texture window of the whole page after them
================
*/
void func_8015B1D0( s32 n )
{
    RECT            tw[7] = { { 0, 0, 256, 32 }, { 0, 0, 256, 32 }, { 0, 32, 256, 32 },
                              { 0, 32, 256, 32 }, { 0, 0, 256, 32 }, { 0, 0, 256, 32 },
                              { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             kind;

    rec = D_8015C350;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015C350;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = 0x200;
            rec->unk_8 = 0;
            rec->unk_10 = 0;
            rec->unk_1A = 2;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans( sprt, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 20; j++ ) {
                    sprt = &D_8015CD70[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 486 );
                    kind = D_8015C0B8[j % 10];
                    setUV0( sprt, D_8015C0CC[kind].x, D_8015C0CC[kind].y );
                    setWH( sprt, 32, 160 );
                    setStgTexWindow( &D_8015D090[buf][j], &tw[kind] );
                }
                setStgDrawMode( &D_8015CD58[buf], 0, 1, getTPage( 1, 1, 704, 0 ) );
                setStgTexWindow( &D_8015D278[buf], &tw[6] );
            }
            return;
        }
    }
}

/*
================
func_8015B52C

Sets unk_1A of the first record that runs handler 1 or 2 to 1
================
*/
void func_8015B52C( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015C350;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 || rec->unk_4 == 2 ) {
            rec->unk_1A = 1;
            return;
        }
    }
}

/*
================
func_8015B574

Update handler of func_8015B1D0's record: unless main's flags 0x60000000, adds to ordering
table 0 (entry 511) the buffer's page window, then the 20 sprites with their texture windows
(two rows of ten, 32 apart, the rows 160 apart from unk_C / 16 - 32 up, moved with the screen
offset and the view's shake), and the draw mode. unk_C scrolls by the speed unk_8 (down while
the id is 1, else up) and wraps in 0..0x200. With unk_1A 1 the speed goes up by one every 4
frames to 32, then unk_1A goes to 0 with unk_10 -300; with unk_1A 0, once unk_10 is past 0, it
goes down by one every 8 frames
================
*/
void func_8015B574( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         x;
    s32         y;
    s32         shakex;
    s32         shakey;
    s32         top;
    s32         j;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    shakex = D_8015F634->unk_5C->offsets[D_8015F634->unk_5C->shakeX.half.step];
    shakey = D_8015F634->unk_5C->offsets[D_8015F634->unk_5C->shakeY.half.step];
    top = rec->unk_C / 16;
    addPrim( ot, &D_8015D278[buf] );
    for ( j = 0; j < 20; j++ ) {
        sprt = &D_8015CD70[buf][j];
        setXY0( sprt, j % 10 * 32 + x + shakex, top + ( j / 10 * 160 - 32 ) + y + shakey );
        addPrim( ot, sprt );
        addPrim( ot, &D_8015D090[buf][j] );
    }
    addPrim( ot, &D_8015CD58[buf] );
    if ( rec->unk_4 == 1 ) {
        rec->unk_C -= rec->unk_8;
        if ( rec->unk_C / 16 <= 0 ) {
            rec->unk_C += 0x200;
        }
    } else {
        rec->unk_C += rec->unk_8;
        if ( rec->unk_C / 16 >= 32 ) {
            rec->unk_C -= 0x200;
        }
    }
    if ( rec->unk_1A == 0 ) {
        if ( rec->unk_8 == 0 ) {
            return;
        }
        if ( ++rec->unk_10 < 0 ) {
            return;
        }
        if ( rec->unk_10 & 7 ) {
            return;
        }
        rec->unk_8--;
    } else if ( rec->unk_1A == 1 ) {
        if ( rec->unk_8 != 32 ) {
            if ( ( ++rec->unk_10 & 3 ) == 0 ) {
                rec->unk_8++;
            }
        } else {
            rec->unk_1A = 0;
            rec->unk_10 = -300;
        }
    }
}

/*
================
func_8015B8FC

Init handler: takes the first free record for handler n and sets up both buffers' screen quad
(semi-transparent, black at the top to grey 56 at the bottom) and its draw mode
================
*/
void func_8015B8FC( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_8015C350;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015D2A8[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0, 0, 0 );
                setRGB1( poly, 0, 0, 0 );
                setRGB2( poly, 56, 56, 56 );
                setRGB3( poly, 56, 56, 56 );
                setStgDrawMode( &D_8015D290[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015B9CC

Update handler of func_8015B8FC's record: unless main's flags 0x60000000 are set, adds the
screen quad and its draw mode to entry 1 of the fourth ordering table
================
*/
void func_8015B9CC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    s32     x;
    s32     y;

    ot = arg->unk_0[3];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    setXY4( &D_8015D2A8[buf], x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( &ot[1], &D_8015D2A8[buf] );
    addPrim( &ot[1], &D_8015D290[buf] );
}

/*
================
func_8015BABC

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void func_8015BABC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015C350;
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
func_8015BB08

Fades the map's colour tables toward grey and back: the record's unk_10 counts 0..60 (back to
0 and the record off when its unk_4 is negative); the colours move a quarter of it per step
================
*/
void func_8015BB08( unk800D2D38_t *rec )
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
        dst = D_8015C150;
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
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015C150 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015C0FC[4] = {
    { func_8015B1D0, func_8015B574 },
    { func_8015B1D0, func_8015B574 },
    { func_8015B8FC, func_8015B9CC },
    { func_8015BABC, func_8015BB08 },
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
        D_8015C0FC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C0FC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
