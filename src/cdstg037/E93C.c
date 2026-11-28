// E93C.c -- BIN\CDSTG.BIN entry 37, the program of map 37; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg037/E93C.h"

/*
================
func_8015D93C
================
*/
s32 func_8015D93C( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015D964);

/*
================
func_8015D9C0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015D9C0( s32 kind )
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
func_8015DA1C

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015DA1C( void )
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
        id = func_8015D9C0( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_8015DAD4

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_8015DAD4( void )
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
        id = func_8015D9C0( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015DB8C);

/*
================
func_8015DC28

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_8015DC28( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015DC70

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_8015DC70( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_8015DC28( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_8015D9C0( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015DCFC);

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015DE5C);

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015E01C);

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015E12C);

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015E14C);

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015E194);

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
        D_8015E6EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015E6EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015E25C);

/*
================
func_8015E264

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015E264( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg037/nonmatchings/E93C", func_8015E2D0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F040);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F088);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F78C);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F790);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801506C0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801506C4);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80150A70);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80150A74);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156410);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156414);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156418);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8015641C);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156488);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8015648C);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801564DC);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801564E8);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801564F4);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156518);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156528);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156534);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156540);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8015654C);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156558);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156568);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156574);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_80156580);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_8015658C);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801565A0);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801565A4);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801565BC);

INCLUDE_RODATA("asm/cdstg037/nonmatchings/E93C", D_801565C0);
