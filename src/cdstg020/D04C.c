// D04C.c -- BIN\CDSTG.BIN entry 20, the program of map 20; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg020/D04C.h"

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C04C);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C240);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C4D8);

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015C580);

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

INCLUDE_ASM("asm/cdstg020/nonmatchings/D04C", func_8015CAB0);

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
