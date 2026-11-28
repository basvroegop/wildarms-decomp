// E8D8.c -- BIN\CDSTG.BIN entry 27, the program of map 27; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg027/E8D8.h"

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015D8D8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DB48);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DC8C);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DD74);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015DFB8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E0A8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E310);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E4E8);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015E984);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015EB00);

/*
================
func_8015ED1C

Starts up to 8 free records of the map's 32 with id: random unk_14 and unk_16 (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in unk_18 and a random delay of 1..64 frames in unk_1E
================
*/
void func_8015ED1C( s32 id )
{
    unk800D2D38_t *rec;
    s32 n;
    s32 i;

    rec = D_80160550;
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

/*
================
func_8015EECC

A drifting particle: after its delay unk_1E it takes animation record unk_18 at a random place;
then it moves by unk_14 / unk_16 (in 1/64) against the player's step, and starts again at the
top (or the record ends, when unk_4 is negative) once it leaves the screen
================
*/
void func_8015EECC( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            anim = &D_80160950[rec->unk_18];
            rec->unk_0 = anim;
            anim->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 29;
            rec->unk_0->unk_26 = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_28 = ( D_8015F634->rand() & 0x7F ) + 120;
            rec->unk_0->unk_2A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        rec->unk_1C += rec->unk_16;
        rec->unk_0->unk_26 += rec->unk_1A >> 6;
        rec->unk_0->unk_28 -= rec->unk_1C >> 6;
        rec->unk_0->unk_26 -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_28 -= D_8015F634->unk_18->unk_410->unk_8;
        rec->unk_1A &= 0x3F;
        rec->unk_1C &= 0x3F;
        if ( rec->unk_0->unk_28 < -120 || rec->unk_0->unk_26 > 160 ) {
            if ( rec->unk_4 < 0 ) {
                rec->unk_4 = 0;
                return;
            }
            rec->unk_0->unk_26 = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_28 = 104;
        }
    }
}

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F158);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F22C);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F3C4);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F468);

/*
================
func_8015F5EC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015F5EC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80160550;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015F638);

// the handlers main runs, by script argument
unkStageHandler_t D_801604C0[12] = {
    { func_8015D8D8, func_8015DB48 },
    { func_8015D8D8, func_8015DB48 },
    { func_8015D8D8, func_8015DB48 },
    { func_8015DC8C, func_8015DD74 },
    { func_8015DFB8, func_8015E0A8 },
    { func_8015E310, func_8015E4E8 },
    { func_8015E984, func_8015EB00 },
    { func_8015ED1C, func_8015EECC },
    { func_8015F158, func_8015F22C },
    { func_8015F158, func_8015F22C },
    { func_8015F3C4, func_8015F468 },
    { func_8015F5EC, func_8015F638 },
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
        D_801604C0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801604C0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015F804
================
*/
void func_8015F804( void )
{
    D_8015F634->unk_18->unk_434[2] = 6;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0xC8;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0x980;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 0xC;
}

/*
================
func_8015F844

Every actor of kind 0x8B: its unk_3C.unk_22 to 12
================
*/
void func_8015F844( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x8B ) {
            D_8015F634->unk_2C[i].unk_3C.unk_22 = 12;
        }
    }
}

/*
================
func_8015F8C0

Every actor of kind 0x8B: its unk_3C.unk_22 to -1
================
*/
void func_8015F8C0( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x8B ) {
            D_8015F634->unk_2C[i].unk_3C.unk_22 = -1;
        }
    }
}

/*
================
func_8015F93C

Every actor of kind 0x89, 0x8A, 0x3E: its unk_3C.unk_22 to -1
================
*/
void func_8015F93C( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( kind == 0x89 || kind == 0x8A || kind == 0x3E ) {
            D_8015F634->unk_2C[i].unk_3C.unk_22 = -1;
        }
    }
}

/*
================
func_8015F9C8

Every actor of kind 0xA6..0xAA: flags 0x10009 on, its body's extent half as large again
================
*/
void func_8015F9C8( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( kind >= 0xA6 && kind <= 0xAA ) {
            D_8015F634->unk_2C[i].unk_90 |= 0x10009;
            D_8015F634->unk_2C[i].unk_3C.unk_1C = D_8015F634->unk_2C[i].unk_3C.unk_1C * 3 / 2;
            D_8015F634->unk_2C[i].unk_3C.unk_1E = D_8015F634->unk_2C[i].unk_3C.unk_1E * 3 / 2;
        }
    }
}

/*
================
func_8015FAB0

Every actor of kind 0xAB..0xAF or 0xBF..0xC8: flags 0x10009 on, its body's extent half as large
again
================
*/
void func_8015FAB0( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( ( kind >= 0xAB && kind <= 0xAF ) || ( kind >= 0xBF && kind <= 0xC8 ) ) {
            D_8015F634->unk_2C[i].unk_90 |= 0x10009;
            D_8015F634->unk_2C[i].unk_3C.unk_1C = D_8015F634->unk_2C[i].unk_3C.unk_1C * 3 / 2;
            D_8015F634->unk_2C[i].unk_3C.unk_1E = D_8015F634->unk_2C[i].unk_3C.unk_1E * 3 / 2;
        }
    }
}

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FBA4);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FC54);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FD34);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FE28);

INCLUDE_ASM("asm/cdstg027/nonmatchings/E8D8", func_8015FF10);

/*
================
func_8015FFF8

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015FFF8( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_80160064

Character 2: unk_4 from unk_6 (unless flag 0x40 is set), unk_8 from unk_A, and unk_1C one up or
down by chance, within 0..4
================
*/
void func_80160064( void )
{
    unkGame_t *game;

    game = D_8015F634->unk_18;
    if ( !( game->unk_14[2].unk_1 & 0x40 ) ) {
        game->unk_14[2].unk_4 = game->unk_14[2].unk_6;
    }
    game->unk_14[2].unk_8 = game->unk_14[2].unk_A;
    game->unk_14[2].unk_1C += D_8015F634->rand() % 3 - 1;
    if ( game->unk_14[2].unk_1C < 0 ) {
        game->unk_14[2].unk_1C = 0;
    }
    if ( game->unk_14[2].unk_1C >= 5 ) {
        game->unk_14[2].unk_1C = 4;
    }
}

/*
================
func_80160130
================
*/
void func_80160130( void )
{
    D_8015F634->unk_18->unk_14[2].unk_1 = 0;
}

/*
================
func_80160148

Character 2 to the place of every actor of kind 0x8B
================
*/
void func_80160148( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x8B ) {
            D_8015F634->unk_18->unk_434[2] = 29;
            D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = D_8015F634->unk_2C[i].unk_3C.unk_4;
            D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = D_8015F634->unk_2C[i].unk_3C.unk_8;
            D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 12;
        }
    }
}

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F040);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F088);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150350);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150354);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_801504EC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150534);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80150538);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156464);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156468);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8015646C);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156470);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_801564FC);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156500);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156504);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_8015651C);

INCLUDE_RODATA("asm/cdstg027/nonmatchings/E8D8", D_80156520);
