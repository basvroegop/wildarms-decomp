// B988.c -- BIN\CDSTG.BIN entry 50, unit 1 of 2 of the program of map 50; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg050/B988.h"

/*
================
func_8015A988

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015A988( s32 kind )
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
func_8015A9E4

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015A9E4( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_8015A988( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_8015AA9C

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_8015AA9C( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_8015A988( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

/*
================
func_8015AB54
================
*/
s32 func_8015AB54( void )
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

INCLUDE_ASM("asm/cdstg050/nonmatchings/B988", func_8015ABA0);

INCLUDE_ASM("asm/cdstg050/nonmatchings/B988", func_8015B0C4);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F040);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F088);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F08C);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F314);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F318);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F31C);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F4B0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F4B4);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F5E8);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014F5EC);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014FC9C);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_8014FCA0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_801529BC);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_801529C0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_801529C4);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_801529C8);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152A24);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152A28);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152A88);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152AB4);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152AD0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152AE0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152AFC);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152B0C);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152B28);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152B38);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152B54);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152B6C);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152B88);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152BA4);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152BC0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152BDC);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152BE0);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152BFC);

INCLUDE_RODATA("asm/cdstg050/nonmatchings/B988", D_80152C00);

INCLUDE_ASM("asm/cdstg050/nonmatchings/B988", func_8015B3A8);

INCLUDE_ASM("asm/cdstg050/nonmatchings/B988", func_8015B698);
