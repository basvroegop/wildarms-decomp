// C158.c -- BIN\CDSTG.BIN entry 123, the program of map 123; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg123/C158.h"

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

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B1D0);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B52C);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B574);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B8FC);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B9CC);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015BABC);

#ifdef NON_MATCHING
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
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015BB08);
#endif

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

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8015B120);
