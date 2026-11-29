// CA10.c -- BIN\CDSTG.BIN entry 36, the program of map 36; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg036/CA10.h"

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015BA10);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015BD1C);

/*
================
func_8015C1C8

Empty (splat wrote it; its parameters are not known)
================
*/
void func_8015C1C8( void )
{
}

/*
================
func_8015C1D0
================
*/
s32 func_8015C1D0( void )
{
    unkGame_t *game;
    s32 result;

    game = D_8015F634->unk_18;
    result = 0;
    if ( ( game->unk_408->unk_0.unk_0 & 0x81 ) == 1 ) {
        result = game->unk_410->unk_7C.half.unk_0 == 0;
    }
    return result;
}

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015C21C);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015C4DC);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015CA00);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015CCA4);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015CD54);

/*
================
func_8015CEDC

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void func_8015CEDC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80160018;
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
func_8015CF28

Fades the map's colour tables toward grey and back: the record's unk_10 counts 0..60 (back to
0 and the record off when its unk_4 is negative); the colours move a quarter of it per step
================
*/
void func_8015CF28( unk800D2D38_t *rec )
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
        dst = D_8015D850;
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
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015D850 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015D7EC[6] = {
    { func_8015BA10, func_8015BD1C },
    { NULL, func_8015C21C },
    { NULL, func_8015C4DC },
    { NULL, func_8015CA00 },
    { func_8015CCA4, func_8015CD54 },
    { func_8015CEDC, func_8015CF28 },
};

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc < 0 ) {
        D_8015D7EC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015D7EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015D7EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015D2A0

1 when the string of script variable 0 is the one D_8015D81C points at ("Emiko"), else 0
================
*/
s32 func_8015D2A0( void )
{
    char    *a;
    char    *b;
    s32     len;
    s32     i;

    // RULE-EXCEPTION: R30, i is the first string's length as well: retail keeps both in one
    // register, and a length of its own moves it
    a = D_8015F634->unk_44->unk_0[0].str;
    i = 0;
    while ( *a++ != '\0' ) {
        i++;
    }
    b = D_8015D81C;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = D_8015F634->unk_44->unk_0[0].str;
    b = D_8015D81C;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015D360);

/*
================
func_8015D420

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015D420( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015D48C
================
*/
void func_8015D48C( void )
{
    D_8015F634->unk_18->unk_434[1] = 0;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = 0x318;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = 0x320;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 0xC;
}

/*
================
func_8015D4CC
================
*/
void func_8015D4CC( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

/*
================
func_8015D4E4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015D4E4( void )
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

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F040);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F088);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F08C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F22C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F230);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F248);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F24C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F418);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F41C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F550);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F554);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FBE0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FBE4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FC9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_801545F8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C94);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C98);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154CA0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D34);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D74);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D80);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DB0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DBC);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DD0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DD8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E10);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E1C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E20);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E3C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8015B9F8);
