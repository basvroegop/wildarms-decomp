// AA5C.c -- BIN\CDSTG.BIN entry 53, the program of map 53; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg053/AA5C.h"

/*
================
func_80159A5C
================
*/
s32 func_80159A5C( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_80159A84

Init handler: unless a record already runs handler 1, takes the first free record for handler
n, without an animation and with its scroll unk_C cleared, and sets up both buffers' six
semi-transparent quads (160 x 128 texels each)
================
*/
void func_80159A84( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_8015A418;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015A418;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 6; k++ ) {
                    poly = &D_8015AE20[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 576, 0 );
                    poly->clut = getClut( 0, 484 );
                    setUV4( poly, 0, 0, 160, 0, 0, 128, 160, 128 );
                }
            }
            return;
        }
    }
}

/*
================
func_80159B84

Update handler of func_80159A84's record: unless main's flags 0x40000000, adds to ordering
table 0 (entry 511) the buffer's six quads: three rows of two, 160 x 128 each, the left one
mirrored (width -161, so it ends at x - 1), scrolled down by unk_C / 16 within 128 and moved
with the screen offset; then, unless main's flags 4, unk_C goes back by eight times the
player record's unk_8. The scroll is read as unsigned (retail shifts it with srl)
================
*/
void func_80159B84( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;
    u_long      scroll;
    s32         i;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    scroll = rec->unk_C;
    for ( i = 0; i < 6; i++ ) {
        poly = &D_8015AE20[buf][i];
        if ( i % 2 == 0 ) {
            setXYWH( poly, x + 160, ( scroll >> 4 & 0x7F ) + i / 2 * 128 - 128 + y, -161, 128 );
        } else {
            setXYWH( poly, x + 160, ( scroll >> 4 & 0x7F ) + i / 2 * 128 - 128 + y, 160, 128 );
        }
        addPrim( ot, poly );
    }
    if ( !( D_8015F634->unk_10 & 4 ) ) {
        rec->unk_C -= D_8015F634->unk_18->unk_410->unk_8 * 8;
    }
}

/*
================
func_80159D28

Actor behaviour: the actor sways in x about the place it had when it started (unk_9C), its
offset unk_9E going up by 2 a frame to 80 (state unk_8D 1) and down by 2 to -80 (state 2); it
starts going up when run with n 2, else down. Run with n 4, the actor keeps its place
================
*/
void func_80159D28( s32 n, UnkActor_8003ADE8 *actor )
{
    unkActorBody_t *body;

    body = &actor->unk_3C;
    switch ( actor->unk_8D ) {
    case 0:
        actor->unk_8D = n == 2 ? 1 : 2;
        actor->unk_9C = body->unk_4;
        actor->unk_9E = 0;
        break;
    case 1:
        actor->unk_9E += 2;
        if ( actor->unk_9E > 80 ) {
            actor->unk_8D = 2;
        }
        break;
    case 2:
        actor->unk_9E -= 2;
        if ( actor->unk_9E < -80 ) {
            actor->unk_8D = 1;
        }
        break;
    }
    if ( n != 4 ) {
        body->unk_4 = actor->unk_9C + actor->unk_9E;
    }
}

/*
================
func_80159E04

Init handler: takes the first free record for handler n and gives it its own animation record
(resource 400, entry 25) at the party leader's place on the screen (layer record 0's offsets,
160 and 104 off), then sets main's flags word unk_60 to 0x01040000 (cdstg057's func_80159D94
with another entry and the flags)
================
*/
void func_80159E04( s32 n )
{
    unk800D2D38_t   *rec;
    unk80133EBC_t   *leader;
    fldLayer_t   *layer;
    s32             i;

    leader = D_8015F634->unk_18->unk_408;
    layer = D_8015F634->unk_1C[0];
    rec = D_8015A418;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_8015A818[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 25;
            rec->unk_0->unk_26.vx = leader->unk_0.unk_4 - layer->scrollX - 160;
            rec->unk_0->unk_26.vy = leader->unk_0.unk_8 - layer->scrollY - 104;
            rec->unk_0->unk_26.vz = 0;
            D_8015F634->unk_60 = 0x01040000;
            return;
        }
    }
}

/*
================
func_80159EF4

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80159EF4( unk800D2D38_t *rec )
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
func_80159F44

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_80159F44( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_80159EF4( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80159F98

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80159F98( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015A418;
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
func_80159FE0
================
*/
void func_80159FE0( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_80159FF8

Every party character's unk_4 down by 42, to 1 at the least
================
*/
void func_80159FF8( void )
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
unkStageHandler_t D_8015A3B4[6] = {
    { func_80159A84, func_80159B84 },
    { NULL, func_80159D28 },
    { NULL, func_80159D28 },
    { NULL, func_80159D28 },
    { func_80159E04, func_80159F44 },
    { func_80159F98, func_80159FE0 },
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
        D_8015A3B4[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A3B4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A3B4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F040);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F088);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F3F8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014FD8C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014FD90);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8014FEA0);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152554);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152558);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015255C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152560);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801525A4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801525A8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801525F8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152618);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015263C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015265C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015266C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015267C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015268C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015269C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801526AC);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801526C8);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_801526E4);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152700);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152710);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152720);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152730);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152734);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_8015274C);

INCLUDE_RODATA("asm/cdstg053/nonmatchings/AA5C", D_80152750);
