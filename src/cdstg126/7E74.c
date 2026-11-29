// 7E74.c -- BIN\CDSTG.BIN entry 126, the program of map 126; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg126/7E74.h"

/*
================
func_80156E74

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156E74( s32 kind )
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
func_80156ED0

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80156ED0( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_80156F18

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_80156F18( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_80156ED0( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_80156E74( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

/*
================
func_80156FA4

Init handler: takes the first free record for handler n at the place of the first actor of
kind script variable 0, for a bounce: x speed script variable 1, falling from 896 up (in 16ths)
at -128 and gravity 4
================
*/
void func_80156FA4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;
    s32             actor;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_80156E74( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->unk_18 = 0x380;
            rec->unk_1C = 0;
            rec->unk_1E = -128;
            rec->unk_1A = D_8015F634->unk_44->unk_0[1].n;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80157088

Update handler of func_80156FA4's record: moves the actor of kind script variable 0 along the
bounce. Each landing (896) sets main's flags 0x1000016 and halves the bounce; it ends once the
bounce is gone
================
*/
void func_80157088( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C += 4;
    if ( rec->unk_16 > 0x380 ) {
        D_8015F634->unk_60 = 0x01000016;
        rec->unk_16 = 0x380;
        rec->unk_1C = rec->unk_1E = rec->unk_1E / 2;
        rec->unk_18 /= 3;
        if ( rec->unk_1C == 0 ) {
            rec->unk_4 = 0;
        }
    }
    actor = func_80156E74( D_8015F634->unk_44->unk_0[0].n );
    D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 + rec->unk_14 / 16;
    D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C + rec->unk_16 / 16;
}

/*
================
func_801571F4

Init handler: takes the first free record for handler n at the place of the first actor of
kind script variable 0, in state 0 with its frame count cleared
================
*/
void func_801571F4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;
    s32             actor;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_80156E74( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8;
            rec->unk_10 = 0;
            rec->unk_18 = 0;
            return;
        }
    }
}

/*
================
func_801572B0

Update handler of func_801571F4's record: after 60 frames (state 0) the actor of kind script
variable 0 gets animation unk_26 0, then (state 1) walks right by 4 until past 688, where it
gets unk_8C 8 and the record ends
================
*/
void func_801572B0( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    actor = func_80156E74( D_8015F634->unk_44->unk_0[0].n );
    switch ( rec->unk_10 ) {
    case 0:
        if ( ++rec->unk_18 > 60 ) {
            D_8015F634->unk_2C[actor].unk_3C.unk_26 = 0;
            rec->unk_10 = 1;
        }
        break;
    case 1:
        D_8015F634->unk_2C[actor].unk_3C.unk_4 += 4;
        if ( D_8015F634->unk_2C[actor].unk_3C.unk_4 > 688 ) {
            D_8015F634->unk_2C[actor].unk_8C = 8;
            rec->unk_4 = 0;
        }
        break;
    }
}

/*
================
func_801573C8

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_801573C8( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80157410

Update handler: walks each party character right by 4 with the layer's view (x - 160, y - 120)
on it; once one is past 672, script variable 1 goes to 1 and the record ends
================
*/
void func_80157410( unk800D2D38_t *rec )
{
    unk80120280_t   *layer;
    unkGame_t       *game;
    s32             i;
    s32             id;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            game->unk_E4[id].unk_0.unk_4 += 4;
            layer->unk_C = game->unk_E4[id].unk_0.unk_4 - 160;
            layer->unk_10 = game->unk_E4[id].unk_0.unk_8 - 120;
            if ( game->unk_E4[id].unk_0.unk_4 > 672 ) {
                D_8015F634->unk_44->unk_0[1].n = 1;
                rec->unk_4 = 0;
            }
        }
    }
    layer->unk_0 |= 3;
}

/*
================
func_801574DC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_801574DC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80157980;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80157524
================
*/
void func_80157524( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015792C[4] = {
    { func_80156FA4, func_80157088 },
    { func_801571F4, func_801572B0 },
    { func_801573C8, func_80157410 },
    { func_801574DC, func_80157524 },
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
        D_8015792C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015792C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_801575EC

Every actor of kind 0x76: animation flag 0x400 on
================
*/
void func_801575EC( void )
{
    UnkActor_8003ADE8 *actor;
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    actor = D_8015F634->unk_2C;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->unk_4->unk_A == 0x76 ) {
            actor->unk_C.unk_16 |= 0x400;
        }
    }
}

/*
================
func_80157658

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_80157658( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F040);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F088);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F08C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F308);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F30C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F448);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014F44C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014FD60);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8014FD64);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152118);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8015211C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152120);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152124);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152180);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152184);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801521D4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801521F0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152210);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152230);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152250);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152270);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152280);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152290);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522AC);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522C8);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522E4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_801522F4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152304);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152308);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_8015231C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/7E74", D_80152320);
