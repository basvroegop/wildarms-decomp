// ACD4.c -- BIN\CDSTG.BIN entry 57, the program of map 57; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg057/ACD4.h"

/*
================
func_80159CD4

1 when the string of script variable 0 is the one D_8015A334 points at ("Demon Gate"), else 0
================
*/
s32 func_80159CD4( void )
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
    b = D_8015A334;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = D_8015F634->unk_44->unk_0[0].str;
    b = D_8015A334;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_80159D94

Init handler: takes the first free record for handler n and gives it its own animation record
(resource 400, entry 30) at the party leader's place on the screen (layer record 0's offsets,
160 and 104 off)
================
*/
void func_80159D94( s32 n )
{
    unk800D2D38_t   *rec;
    unk80133EBC_t   *leader;
    unk80120280_t   *layer;
    s32             i;

    leader = D_8015F634->unk_18->unk_408;
    layer = D_8015F634->unk_1C[0];
    rec = D_8015A378;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_8015A778[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 30;
            rec->unk_0->unk_26.vx = leader->unk_0.unk_4 - layer->unk_C - 160;
            rec->unk_0->unk_26.vy = leader->unk_0.unk_8 - layer->unk_10 - 104;
            rec->unk_0->unk_26.vz = 0;
            return;
        }
    }
}

/*
================
func_80159E74

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80159E74( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 done;

    anim = rec->unk_0;
    done = 0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 ) || anim->unk_18 == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
func_80159EC4

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_80159EC4( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_80159E74( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80159F18

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80159F18( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015A378;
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
func_80159F60
================
*/
void func_80159F60( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_80159F78

Every party character's unk_4 down by 42, to 1 at the least
================
*/
void func_80159F78( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            game->unk_14[id].unk_4 -= 42;
            if ( game->unk_14[id].unk_4 <= 0 ) {
                game->unk_14[id].unk_4 = 1;
            }
        }
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A338[2] = {
    { func_80159D94, func_80159EC4 },
    { func_80159F18, func_80159F60 },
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
        D_8015A338[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A338[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A338[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F040);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F088);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F2FC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F300);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F304);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F488);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F48C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F5D0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80151234);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B5C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B60);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B64);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B68);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152BB4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152BB8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C20);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C2C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C38);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C44);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C54);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C64);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C70);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C7C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C8C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C9C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CA8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CB4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CC0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CCC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CDC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CEC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CFC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D0C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D1C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D2C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D3C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D4C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D5C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D6C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D7C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D8C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D9C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152DA0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152DBC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152DC0);
