// 9B60.c -- BIN\CDSTG.BIN entry 46, the program of map 46; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg046/9B60.h"

/*
================
func_80158B60

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80158B60( s32 kind )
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
func_80158BBC

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_80158BBC( void )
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
        id = func_80158B60( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_80158C74
================
*/
void func_80158C74( void )
{
    D_8015F634->unk_60 = 0x10040001;
}

/*
================
func_80158C8C
================
*/
void func_80158C8C( void )
{
    D_8015F634->unk_60 = 0x10000000;
}

/*
================
func_80158CA0

Init handler: unless a record already runs handler 1, turns off every record of handler 4 and
takes the first free record for handler n (unk_8, unk_C cleared); sets up both buffers' screen
sprite (322 x 242, unshaded) and its draw mode, and four semi-transparent 144 x 112 sprites (their
places D_8015A498 scaled by 16, every other one from v 112) and theirs (as cdstg062's
func_8015872C)
================
*/
void func_80158CA0( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 4 ) {
            rec->unk_4 = 0;
        }
    }
    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then the code
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015B148[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 488 );
                setWH( sprt, 322, 242 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &D_8015B130[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                for ( k = 0; k < 4; k++ ) {
                    D_8015A498[k][2] = D_8015A498[k][0] * 16;
                    D_8015A498[k][3] = D_8015A498[k][1] * 16;
                    sprt = &D_8015A650[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x66 );
                    sprt->clut = getClut( 0, 489 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                    setRGB0( sprt, 0x80, 0x80, 0x80 );
                }
                setStgDrawMode( &D_8015A620[buf], 0, 1, getTPage( 0, 1, 896, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80158EAC

Update handler of func_80158CA0's record: unless main's flag 0x40000000 is set, adds the four
sprites (at their places D_8015A498, in 16ths, less (144, 112) from the view's origin), their draw
mode, the screen sprite (its texture at the scroll unk_8, unk_C / 16 mod 256, as func_80159DE0)
and its draw mode to entry 511 of the first ordering table, all in main's fade colour; unless
main's flag 4 is set, the places move against the player's step (times 16, plus 8) and wrap
around at 0x1D00 by 0x1600, and the scroll with it (plus 4)
================
*/
void func_80158EAC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     r;
    s32     g;
    s32     b;
    s32     k;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    r = D_8015F634->unk_34->unk_6;
    g = D_8015F634->unk_34->unk_A;
    b = D_8015F634->unk_34->unk_E;
    for ( k = 0; k < 4; k++ ) {
        sprt = &D_8015A650[buf][k];
        setXY0( sprt, D_8015A498[k][2] / 16 - 144 + x, D_8015A498[k][3] / 16 - 112 + y );
        setRGB0( sprt, r, g, b );
        addPrim( ot, sprt );
        if ( !( D_8015F634->unk_10 & 4 ) ) {
            D_8015A498[k][2] = D_8015A498[k][2] - 8 - D_8015F634->unk_18->unk_410->unk_4 * 16;
            D_8015A498[k][3] = D_8015A498[k][3] - 8 - D_8015F634->unk_18->unk_410->unk_8 * 16;
            if ( D_8015A498[k][2] > 0x1D00 ) {
                D_8015A498[k][2] -= 0x1D00;
            }
            if ( D_8015A498[k][2] < 0 ) {
                D_8015A498[k][2] += 0x1D00;
            }
            if ( D_8015A498[k][3] > 0x1600 ) {
                D_8015A498[k][3] -= 0x1600;
            }
            if ( D_8015A498[k][3] < 0 ) {
                D_8015A498[k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &D_8015A620[buf] );
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_8015B148[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    setRGB0( sprt, r, g, b );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015B130[buf] );
    if ( D_8015F634->unk_10 & 4 ) {
        return;
    }
    rec->unk_8 += D_8015F634->unk_18->unk_410->unk_4 * 16 + 4;
    rec->unk_C += D_8015F634->unk_18->unk_410->unk_8 * 16 + 4;
}

/*
================
func_8015926C

Init handler: takes the first free record for handler n, with its own animation record
(resource 400, entry 13) at the place the actor behaviour func_80159500 last saw its actor at
(D_8015B120, D_8015B124), unk_1A cleared and unk_1C at 60 (as cdstg073's func_8015E2A0)
================
*/
void func_8015926C( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_8015AB18[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 13;
            rec->unk_0->unk_26.vx = D_8015B120;
            rec->unk_0->unk_26.vy = D_8015B124;
            rec->unk_0->unk_26.vz = 0;
            rec->unk_1A = 0;
            rec->unk_1C = 60;
            return;
        }
    }
}

/*
================
func_80159334

Update handler of func_8015926C's record: unless main's flags 0xE0000004, the animation moves
against the player's step; state 0 plays entry 13, state 1 entry 15 after 30 frames, and the
record ends 30 frames later (or when turned off)
================
*/
void func_80159334( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
    rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
    switch ( rec->unk_1A ) {
    case 0:
        rec->unk_1A++;
        rec->unk_1C = 30;
        rec->unk_0->unk_16 |= 0x1000;
        rec->unk_0->unk_10 = 400;
        rec->unk_0->unk_14 = 13;
        break;
    case 1:
        if ( --rec->unk_1C == 0 ) {
            rec->unk_1C = 30;
            rec->unk_1A++;
            rec->unk_0->unk_16 |= 0x1000;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 15;
        }
        break;
    case 2:
        if ( --rec->unk_1C == 0 ) {
            rec->unk_4 = 0;
        }
        break;
    }
}

/*
================
func_801594B4

1 once the actor's animation has played its entry to the end, or is stopped; else 0
================
*/
s32 func_801594B4( UnkActor_8003ADE8 *actor )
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

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80159500);

#ifdef NON_MATCHING
/*
================
func_80159500

Actor behaviour: the actor walks one of eight routes (D_8015A4B8, picked at random) leg by leg,
swaying about its path while a leg has no step, and spawns func_8015926C's record now and then;
states 100..103 (when D_8010DFB8's word at +0xB8 is 1) stop it, play entries 18..20 and clear
the word again

Parked (2026-12-02), needs the header request for unk8010DFB8_t.unk_B8 (the draft reaches the
word through a cast until then). With a local header copy that has the member it is 2 places
off: retail loads D_8015F634 at the top, before the state test, and uses it only for the first
rsin (only a single-use local gives that; the permuter's best state is the same local), and the
registers of rand() % 8 and the route's start (x, z) in state 0
================
*/
void func_80159500( s32 n, UnkActor_8003ADE8 *actor )
{
    D_8015B120 = actor->unk_C.unk_26.vx;
    D_8015B124 = actor->unk_C.unk_26.vy;
    if ( actor->unk_8D < 100 ) {
        if ( actor->unk_8D == 2 ) {
            D_8015A5B4 += 0x60;
        }
        if ( D_8015A5AC ) {
            D_8015A5B8 += D_8015A5AC;
        } else {
            D_8015A5B8 = D_8015F634->rsin( D_8015A5B4 ) * 3 / 4096;
        }
        if ( D_8015A5B0 ) {
            D_8015A5BC += D_8015A5B0;
        } else {
            D_8015A5BC = D_8015F634->rsin( D_8015A5B4 ) * 3 / 4096;
        }
        actor->unk_3C.unk_4 = D_8015A5C4 + D_8015A5B8;
        actor->unk_3C.unk_8 = D_8015A5C8 + D_8015A5BC;
        if ( *(s32 *)&D_8015F634->unk_44->unk_A0[0x18] == 1 ) {
            actor->unk_8D = 100;
        }
    }
    switch ( actor->unk_8D ) {
    case 0:
        actor->unk_90 |= 0x100000;
        actor->unk_4->unk_B = 99;
        D_8015B11A = D_8015F634->rand() % 8;
        D_8015A5C4 = D_8015A4B8[D_8015B11A].unk_0;
        D_8015A5C8 = D_8015A4B8[D_8015B11A].unk_2;
        actor->unk_8E = 60;
        actor->unk_C.unk_10 = 400;
        actor->unk_C.unk_14 = 17;
        actor->unk_3C.unk_1C = actor->unk_3C.unk_1E = 16;
        D_8015B11B = 0;
        D_8015A5A8 = 0;
        D_8015A5AC = 0;
        D_8015A5B0 = 0;
        D_8015A5B8 = 0;
        D_8015A5BC = 0;
        actor->unk_3C.unk_18 = 0;
        actor->unk_3C.unk_1A = 0;
        actor->unk_C.unk_16 |= 0x1000;
        actor->unk_8D++;
        break;
    case 1:
        if ( --actor->unk_8E == 0 ) {
            D_8015A5A8 = D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_0
                         / D_8015A4B8[D_8015B11A].unk_4;
            D_8015A5AC = D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_4
                         * D_8015A4B8[D_8015B11A].unk_4;
            D_8015A5B0 = D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_6
                         * D_8015A4B8[D_8015B11A].unk_4;
            actor->unk_8E = 1;
            actor->unk_C.unk_16 = ( actor->unk_C.unk_16 | 0x1000 ) & ~1;
            actor->unk_8D++;
            actor->unk_C.unk_14 = ABS( D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_2 );
            if ( D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_2 < 0 ) {
                actor->unk_C.unk_16 |= 1;
            }
            D_8015F634->unk_60 = 0x1040002;
        } else if ( !( actor->unk_8E & 3 ) ) {
            func_8015926C( 2 );
        }
        break;
    case 2:
        if ( --D_8015A5A8 == 0 ) {
            D_8015A5C4 += D_8015A5B8;
            D_8015A5C8 += D_8015A5BC;
            D_8015A5B8 = 0;
            D_8015A5BC = 0;
            D_8015B11B++;
            if ( D_8015A4B8[D_8015B11A].unk_6[D_8015B11B].unk_0 > 0 ) {
                D_8015F634->unk_60 = 0x1060002;
                actor->unk_8D = 1;
                actor->unk_8E = 1;
            } else {
                D_8015A5A8 = 60;
                D_8015A5AC = 0;
                D_8015A5B0 = 0;
                actor->unk_8D = 3;
                actor->unk_8E = 4;
            }
        } else if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 4;
            func_8015926C( 2 );
        }
        break;
    case 3:
        if ( --D_8015A5A8 == 0 ) {
            D_8015A5A8 = 0;
            D_8015A5AC = 0;
            D_8015A5B0 = 0;
            actor->unk_8D = 4;
        } else if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 4;
            func_8015926C( 2 );
        }
        break;
    case 4:
        D_8015F634->unk_60 = 0x1060002;
        actor->unk_C.unk_10 = 400;
        actor->unk_C.unk_14 = 16;
        actor->unk_8D++;
        actor->unk_C.unk_16 |= 0x1000;
        break;
    case 5:
        if ( func_801594B4( actor ) ) {
            actor->unk_8D = 0;
            actor->unk_C.unk_14 = -1;
        }
        break;
    case 100:
        actor->unk_90 &= ~0x100000;
        actor->unk_4->unk_B = 0;
        actor->unk_C.unk_10 = 400;
        actor->unk_C.unk_14 = 18;
        actor->unk_3C.unk_1C = actor->unk_3C.unk_1E = 23;
        actor->unk_8D++;
        actor->unk_C.unk_16 |= 0x1000;
        break;
    case 101:
        if ( func_801594B4( actor ) ) {
            actor->unk_8E = 120;
            actor->unk_C.unk_10 = 400;
            actor->unk_C.unk_14 = 19;
            actor->unk_8D++;
            actor->unk_C.unk_16 |= 0x1000;
            D_8015F634->unk_60 = 0x1040000;
        }
        break;
    case 102:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D++;
            actor->unk_C.unk_10 = 400;
            actor->unk_C.unk_14 = 20;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_90 &= ~0x10000;
        } else {
            actor->unk_90 |= 0x10000;
        }
        break;
    case 103:
        if ( func_801594B4( actor ) ) {
            actor->unk_8D = 0;
            actor->unk_C.unk_14 = -1;
            *(s32 *)&D_8015F634->unk_44->unk_A0[0x18] = 0;
        }
        break;
    }
}
#endif

/*
================
func_80159CC4

Init handler: turns off every record of handler 1; then, unless a record already runs handler
4, takes the first free record for handler n, without an animation and with its scroll unk_8,
unk_C cleared, and sets up both buffers' sprite (322 x 242, semi-transparent mode 2, unshaded)
and its draw mode (as cdstg059's func_80154B24)
================
*/
void func_80159CC4( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            rec->unk_4 = 0;
        }
    }
    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 4 ) {
            return;
        }
    }
    rec = D_8015A718;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015A6F0[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_8015A638[buf], 0, 1, getTPage( 0, 2, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80159DE0

Update handler of func_80159CC4's record: unless main's flags 0x40000000, the buffer's sprite and
its draw mode into entry 1 of ordering table 3, its texture at the scroll (unk_8, unk_C) / 16
mod 256 (the even part; the odd pixel moves the sprite instead, as cdstg017's func_8015BC28);
unless main's flag 0x4 the scroll moves with the player's step, 16 per unit, plus 8 in x and -8 in z
================
*/
void func_80159DE0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_8015A6F0[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015A638[buf] );
    if ( D_8015F634->unk_10 & 0x4 ) {
        return;
    }
    rec->unk_8 += D_8015F634->unk_18->unk_410->unk_4 * 16 + 8;
    rec->unk_C += D_8015F634->unk_18->unk_410->unk_8 * 16 - 8;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A5CC[4] = {
    { func_80158CA0, func_80158EAC },
    { func_8015926C, func_80159334 },
    { NULL, func_80159500 },
    { func_80159CC4, func_80159DE0 },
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
        D_8015A5CC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A5CC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A5CC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015A070

Saves the place (x and z) of the first actor of kind 0x62 in the script block's unk_BC and
unk_C0
================
*/
void func_8015A070( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x62 ) {
            D_8015F634->unk_44->unk_BC = D_8015F634->unk_2C[i].unk_3C.unk_4;
            D_8015F634->unk_44->unk_C0 = D_8015F634->unk_2C[i].unk_3C.unk_8;
            return;
        }
    }
}

/*
================
func_8015A104

Saves the place (x and z) of the first actor of kind 0x6E in the script block's unk_BC and
unk_C0
================
*/
void func_8015A104( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x6E ) {
            D_8015F634->unk_44->unk_BC = D_8015F634->unk_2C[i].unk_3C.unk_4;
            D_8015F634->unk_44->unk_C0 = D_8015F634->unk_2C[i].unk_3C.unk_8;
            return;
        }
    }
}

/*
================
func_8015A198

Puts the first actor of kind 0x6E back at the place the script block's unk_BC and unk_C0 hold
(func_8015A104)
================
*/
void func_8015A198( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x6E ) {
            D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->unk_44->unk_BC;
            D_8015F634->unk_2C[i].unk_3C.unk_8 = D_8015F634->unk_44->unk_C0;
            return;
        }
    }
}

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F040);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F088);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F08C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F348);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F34C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F358);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F35C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F520);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F524);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F658);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F65C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FE60);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FE64);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FF48);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FFD8);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FFDC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8015166C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151670);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151674);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151678);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_801516AC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_801516B0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151718);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151724);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151738);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151864);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151868);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151880);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151884);
