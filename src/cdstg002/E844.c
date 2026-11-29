// E844.c -- BIN\CDSTG.BIN entry 2, the program of map 2; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg002/E844.h"

INCLUDE_ASM("asm/cdstg002/nonmatchings/E844", func_8015D844);

INCLUDE_ASM("asm/cdstg002/nonmatchings/E844", func_8015D9E8);

INCLUDE_ASM("asm/cdstg002/nonmatchings/E844", func_8015DB10);

INCLUDE_ASM("asm/cdstg002/nonmatchings/E844", func_8015DBB8);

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

INCLUDE_ASM("asm/cdstg002/nonmatchings/E844", func_8015E184);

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
