// DFF4.c -- BIN\CDSTG.BIN entry 5, the program of map 5; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg005/DFF4.h"

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015CFF4);

#ifdef NON_MATCHING
/*
================
func_8015CFF4

Copies the five strings D_801600D8 into main's 18-byte name slots (interface +0x74)

Parked: retail's copy loop is not rotated (the test at the top, a jump back at the end)
and keeps one register less; GCC rotates both the while and the for ( ;; ) / break form
================
*/
void func_8015CFF4( void )
{
    char    *src;
    u8      *dst;
    s32     i;

    for ( i = 0; i < 5; i++ ) {
        dst = D_8015F634->unk_74 + i * 18;
        src = D_801600D8[i];
        while ( ( *dst = *src ) != '\0' ) {
            dst++;
            src++;
        }
    }
}
#endif

/*
================
func_8015D054

0 the first time; after that 2 while the party leader's x has not changed since the last
call, else 1 with main's result flag 0x10000000 or 0; keeps the x in D_801600EC
================
*/
s32 func_8015D054( void )
{
    unk80133EBC_t   *leader;
    s32             ret;

    leader = D_8015F634->unk_18->unk_408;
    ret = 0;
    if ( D_801600EC == 0 ) {
        D_801600EC = leader->unk_0.unk_4;
    } else {
        if ( D_8015F634->unk_68 & 0x10000000 ) {
            ret = 1;
        }
        if ( D_801600EC == leader->unk_0.unk_4 ) {
            ret = 2;
        } else {
            D_801600EC = leader->unk_0.unk_4;
        }
    }
    return ret;
}

/*
================
func_8015D0C4

0 while the player record's unk_5C is positive, else 1, or 2 while it is knocked back
================
*/
s32 func_8015D0C4( void )
{
    unk801341E8_t *player;
    s32 result;

    player = D_8015F634->unk_18->unk_410;
    result = 0;
    if ( player->unk_5C <= 0 ) {
        result = 1;
        if ( player->unk_74.unk_0 != 0 ) {
            result = 2;
        }
    }
    return result;
}

/*
================
func_8015D10C
================
*/
s32 func_8015D10C( void )
{
    return D_8015F634->unk_18->unk_410->unk_74.unk_0 == 0;
}

/*
================
func_8015D134
================
*/
void func_8015D134( void )
{
    unkGame_t *game;
    unk80133EBC_t *leader;
    unk801341E8_t *player;

    game = D_8015F634->unk_18;
    leader = game->unk_408;
    player = game->unk_410;
    leader->unk_0.unk_24 = 0;
    leader->unk_0.unk_0 &= ~0x100;
    player->unk_5E = D_8015F634->unk_18->unk_410->unk_0;
    D_801600EC = 0;
    player->unk_5C = 0x400;
    player->unk_58 = 1;
    player->unk_5A = 3;
}

/*
================
func_8015D19C

Which of five 8-wide columns from x 120 on the party leader stands in (0..3, 4 past them)
================
*/
s32 func_8015D19C( void )
{
    s32 x;
    s32 col;

    x = D_8015F634->unk_18->unk_408->unk_0.unk_4 - 120;
    if ( x < 8 ) {
        col = 0;
    } else if ( x < 16 ) {
        col = 1;
    } else if ( x < 24 ) {
        col = 2;
    } else if ( x < 32 ) {
        col = 3;
    } else {
        col = 4;
    }
    return col;
}

/*
================
func_8015D208
================
*/
s32 func_8015D208( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_8015D230

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015D230( s32 kind )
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
func_8015D28C

The integer square root of n (Newton's method)
================
*/
s32 func_8015D28C( s32 n )
{
    s32 x;
    // RULE-EXCEPTION: R30, t is the halved bound and then the previous estimate: retail keeps
    // both in $a1, and a separate local for the estimate moves the copy (checked)
    s32 t;

    if ( n == 0 ) {
        return 0;
    }
    x = 1;
    t = n;
    while ( x < t ) {
        x <<= 1;
        t >>= 1;
    }
    do {
        t = x;
        x = ( n / t + t ) >> 1;
    } while ( x < t );
    return t;
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D310);

/*
================
func_8015D3C0
================
*/
void func_8015D3C0( u8 *dst, u8 *src )
{
    s32 i;

    for ( i = 0; i < 18; i++ ) {
        dst[i] = src[i];
    }
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D3E8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D61C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D838);

/*
================
func_8015D904

Starts up to 8 free records of the map's 32 with id: random unk_14 and unk_16 (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in unk_18 and a random delay of 1..64 frames in unk_1E
================
*/
void func_8015D904( s32 id )
{
    unk800D2D38_t *rec;
    s32 n;
    s32 i;

    rec = D_801601F8;
    n = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( n >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_18 = i;
            n++;
            rec->unk_1E = ( D_8015F634->rand() & 0x3F ) + 1;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = NULL;
        }
    }
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DAB4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DD40);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DDF8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015DF10);

/*
================
func_8015DFBC

1 once the actor's animation has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015DFBC( UnkActor_8003ADE8 *actor )
{
    unkActorAnimEntry_t *entry;
    s32 done;

    done = 0;
    entry = &actor->unk_C.unk_0[actor->unk_C.unk_14];
    if ( ( actor->unk_C.unk_18 == 0 && actor->unk_C.unk_1A + 1 >= entry->unk_0 )
         || actor->unk_C.unk_18 == 0x8000 ) {
        done = 1;
    }
    return done;
}

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F040);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F088);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F7BC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F7C0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F864);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B40);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B44);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B48);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B4C);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BD0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BD4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E008);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E358);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E480);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015EBB8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015EEC0);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F294);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F35C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F44C);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015F6AC);

// the handlers main runs, by script argument
unkStageHandler_t D_8016012C[9] = {
    { func_8015D61C, func_8015D838 },
    { func_8015D904, func_8015DAB4 },
    { func_8015DD40, func_8015DDF8 },
    { NULL, func_8015E008 },
    { NULL, func_8015E008 },
    { func_8015E358, func_8015E480 },
    { func_8015E358, func_8015EBB8 },
    { func_8015E358, func_8015EEC0 },
    { func_8015F44C, func_8015F6AC },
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
        D_8016012C[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8016012C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8016012C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
