// EB6C.c -- BIN\CDSTG.BIN entry 40, the program of map 40; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg040/EB6C.h"

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015DB6C);

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015DC08);

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015DD0C);

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015DDD4);

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015DE40);

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015DEAC);

/*
================
func_8015DEEC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015DEEC( s32 kind )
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
func_8015DF48

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015DF48( void )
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
        id = func_8015DEEC( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_8015E000

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015E000( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015E06C);

INCLUDE_ASM("asm/cdstg040/nonmatchings/EB6C", func_8015E128);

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
        D_8015E788[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015E788[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F040);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F088);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F330);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F334);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F3A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F3A4);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F538);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F53C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F670);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8014F674);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8015039C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_801503A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80154F78);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80154F7C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80154F80);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80154F84);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155010);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155014);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155078);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_8015508C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_801550A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_801550B0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_801550C4);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_801550E8);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_801550FC);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155110);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155224);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155228);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155244);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/EB6C", D_80155248);
