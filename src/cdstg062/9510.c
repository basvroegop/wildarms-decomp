// 9510.c -- BIN\CDSTG.BIN entry 62, the program of map 62; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg062/9510.h"

/*
================
func_80158510
================
*/
s32 func_80158510( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_80158538
================
*/
void func_80158538( void )
{
    D_8015F634->unk_18->unk_414[2].unk_0 |= 8;
}

/*
================
func_80158560

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80158560( s32 kind )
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
func_801585BC

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_801585BC( void )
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
        id = func_80158560( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_80158674

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_80158674( void )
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
        id = func_80158560( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

/*
================
func_8015872C

Init handler: unless a record already runs handler 1, takes the first free record for handler n
(unk_8, unk_C cleared) and sets up both buffers' two sets of four 144 x 112 sprites (their places
D_801598AC scaled by 16, every other one from v 112), their draw modes and a blue semi-transparent
tile over the screen
================
*/
void func_8015872C( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    TILE            *tile;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_80159AA0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_80159AA0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt / setTile and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word and the code once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    D_801598AC[0][k][2] = D_801598AC[0][k][0] * 16;
                    D_801598AC[0][k][3] = D_801598AC[0][k][1] * 16;
                    sprt = &D_80159960[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 16, 487 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                }
                for ( k = 0; k < 4; k++ ) {
                    D_801598AC[1][k][2] = D_801598AC[1][k][0] * 16;
                    D_801598AC[1][k][3] = D_801598AC[1][k][1] * 16;
                    sprt = &D_80159A00[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x67 );
                    sprt->clut = getClut( 0, 487 );
                    setUV0( sprt, 0, ( k & 1 ) * 112 );
                    setWH( sprt, 144, 112 );
                }
                setStgDrawMode( &D_80159930[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
                setStgDrawMode( &D_80159948[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
                tile = &D_8015A4D8[buf];
                tile->tag = 3 << 24;
                setcode( tile, 0x61 );
                setWH( tile, 320, 240 );
                setRGB0( tile, 0x40, 0x50, 0xB0 );
            }
            return;
        }
    }
}

/*
================
func_801589A0

Update handler of func_8015872C's record: unless main's flag 0x40000000 is set, adds the first
four sprites (at their places D_801598AC, in 16ths, less (144, 112) from the view's origin), their
draw mode and the tile to entry 511 of the first ordering table, the other four and theirs to
entry 1 of the fourth; unless main's flag 4 is set, the places move against the player's step
(times 16, plus 4 and 8) and wrap around at 0x1D00 by 0x1600
================
*/
void func_801589A0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    TILE    *tile;
    s32     x;
    s32     y;
    s32     k;

    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    ot = &arg->unk_0[0][511];
    for ( k = 0; k < 4; k++ ) {
        sprt = &D_80159960[buf][k];
        setXY0( sprt, D_801598AC[0][k][2] / 16 - 144 + x, D_801598AC[0][k][3] / 16 - 112 + y );
        addPrim( ot, sprt );
        if ( !( D_8015F634->unk_10 & 4 ) ) {
            D_801598AC[0][k][2] = D_801598AC[0][k][2] - 4 - D_8015F634->unk_18->unk_410->unk_4 * 16;
            D_801598AC[0][k][3] = D_801598AC[0][k][3] - 4 - D_8015F634->unk_18->unk_410->unk_8 * 16;
            if ( D_801598AC[0][k][2] > 0x1D00 ) {
                D_801598AC[0][k][2] -= 0x1D00;
            }
            if ( D_801598AC[0][k][2] < 0 ) {
                D_801598AC[0][k][2] += 0x1D00;
            }
            if ( D_801598AC[0][k][3] > 0x1600 ) {
                D_801598AC[0][k][3] -= 0x1600;
            }
            if ( D_801598AC[0][k][3] < 0 ) {
                D_801598AC[0][k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &D_80159930[buf] );
    tile = &D_8015A4D8[buf];
    setXY0( tile, x, y );
    addPrim( ot, tile );
    ot = &arg->unk_0[3][1];
    for ( k = 0; k < 4; k++ ) {
        sprt = &D_80159A00[buf][k];
        setXY0( sprt, D_801598AC[1][k][2] / 16 - 144 + x, D_801598AC[1][k][3] / 16 - 112 + y );
        addPrim( ot, sprt );
        if ( !( D_8015F634->unk_10 & 4 ) ) {
            D_801598AC[1][k][2] = D_801598AC[1][k][2] - 8 - D_8015F634->unk_18->unk_410->unk_4 * 16;
            D_801598AC[1][k][3] = D_801598AC[1][k][3] - 8 - D_8015F634->unk_18->unk_410->unk_8 * 16;
            if ( D_801598AC[1][k][2] > 0x1D00 ) {
                D_801598AC[1][k][2] -= 0x1D00;
            }
            if ( D_801598AC[1][k][2] < 0 ) {
                D_801598AC[1][k][2] += 0x1D00;
            }
            if ( D_801598AC[1][k][3] > 0x1600 ) {
                D_801598AC[1][k][3] -= 0x1600;
            }
            if ( D_801598AC[1][k][3] < 0 ) {
                D_801598AC[1][k][3] += 0x1600;
            }
        }
    }
    addPrim( ot, &D_80159948[buf] );
}

/*
================
func_80158DFC

Fills D_8015A4B0 with the ground kinds (3 bits each) of the half tiles of the 3 x 3 tiles of
layer record 0 about the place (x, z), from the tile attributes of row 0. body is not read
================
*/
void func_80158DFC( unkActorBody_t *body, s32 x, s32 z )
{
    unk80120280_t   *layer;
    u32             *attr;
    s32             row;
    s32             tz;
    s32             col;
    s32             i;
    s32             j;

    layer = D_8015F634->unk_1C[0];
    row = 0;    // main's own lookup (2D704) takes the body's unk_26 here
    z = ( ( z + layer->unk_42 ) >> 4 ) - 1;
    x = ( ( x + layer->unk_40 ) >> 4 ) - 1;
    // BUG: the row wraps by the layer's width and the column by its height (the loops below
    // wrap them the other way)
    if ( z < 0 ) {
        z = layer->unk_8 + z % layer->unk_8;
    }
    if ( x < 0 ) {
        x = layer->unk_A + x % layer->unk_A;
    }
    tz = z;
    for ( i = 0; i < 3; i++ ) {
        col = x;
        for ( j = 0; j < 3; j++ ) {
            attr = &layer->unk_28[( layer->unk_20[tz * layer->unk_8 + col] & 0xFFF ) +
                                  layer->unk_1C * ( row % 2 )];
            D_8015A4B0[i * 2][j * 2] = *attr >> 20 & 7;
            D_8015A4B0[i * 2][j * 2 + 1] = *attr >> 23 & 7;
            D_8015A4B0[i * 2 + 1][j * 2] = *attr >> 26 & 7;
            D_8015A4B0[i * 2 + 1][j * 2 + 1] = *attr >> 29;
            col++;
            col %= layer->unk_8;
        }
        tz++;
        tz %= layer->unk_A;
    }
}

INCLUDE_ASM("asm/cdstg062/nonmatchings/9510", func_80159008);

#ifdef NON_MATCHING
/*
================
func_80159008

Clips the step (*dx, *dz) of the body against the half tiles of kind 5 and from 7 on about it
(func_80158DFC): where the body's extent (unk_1C, unk_1E, plus 8, halved) overlaps one, the step
is pushed out along the axis of the smaller overlap. 1 when the step is then (0, 0), else 0

Parked: registers only (14 words): retail keeps ddx in its own register and copies it for the
absolute value, this source the other way round (and the inner loop's pointer and ddz swap
registers). ABS(), a ternary and if-forms, declaration orders: no change (lane 68: six abs forms, each
right after its difference or both after both: no change; ddz / ddx / the row pointer are within
1% in global-alloc's priorities)
================
*/
s32 func_80159008( unkActorBody_t *body, s32 *dx, s32 *dz )
{
    unk80120280_t   *layer;
    s32             blocked;
    s32             x;
    s32             z;
    s32             w;
    s32             h;
    s32             tx;
    s32             tz;
    s32             cx;
    s32             cz;
    s32             ddx;
    s32             ddz;
    s32             adx;
    s32             adz;
    s32             hw;
    s32             hd;
    s32             i;
    s32             j;

    blocked = 0;
    if ( ( *dx | *dz ) == 0 ) {
        return 0;
    }
    x = body->unk_4 + body->unk_18 + *dx;
    z = body->unk_8 + body->unk_1A + *dz + 8;
    layer = D_8015F634->unk_1C[0];
    w = layer->unk_8 * 16;
    h = layer->unk_A * 16;
    x = x < 0 ? w + x % w : x;
    z = z < 0 ? h + z % h : z;
    func_80158DFC( body, x, z );
    tz = ( z >> 4 ) - 1;
    tx = ( x >> 4 ) - 1;
    // BUG: as in func_80158DFC, the row wraps by the layer's width and the column by its height
    if ( tz < 0 ) {
        tz = layer->unk_8 + tz % layer->unk_8;
    }
    if ( tx < 0 ) {
        tx = layer->unk_A + tx % layer->unk_A;
    }
    cz = tz * 16;
    for ( i = 0; i < 6; i++ ) {
        cx = tx * 16;
        for ( j = 0; j < 6; j++ ) {
            if ( D_8015A4B0[i][j] >= 5 && D_8015A4B0[i][j] != 6 ) {
                ddx = x - ( cx + 4 );
                adx = ddx < 0 ? -ddx : ddx;
                ddz = z - ( cz + 12 );
                adz = ddz < 0 ? -ddz : ddz;
                hw = ( body->unk_1C + 8 ) / 2;
                hd = ( body->unk_1E + 8 ) / 2;
                if ( adx <= hw && adz <= hd && adx < hw && adz < hd ) {
                    if ( adz < adx ) {
                        if ( ddx < 0 ) {
                            *dx -= hw - adx;
                        } else {
                            *dx += hw - adx;
                        }
                    } else if ( adx < adz ) {
                        if ( ddz < 0 ) {
                            *dz -= hd - adz;
                        } else {
                            *dz += hd - adz;
                        }
                    }
                    x = body->unk_4 + body->unk_18 + *dx;
                    z = body->unk_8 + body->unk_1A + *dz + 8;
                    x = x < 0 ? layer->unk_8 * 16 + x % ( layer->unk_8 * 16 ) : x;
                    z = z < 0 ? layer->unk_A * 16 + z % ( layer->unk_A * 16 ) : z;
                }
            }
            cx = ( cx + 8 ) % w;
        }
        cz = ( cz + 8 ) % h;
    }
    if ( ( *dx | *dz ) == 0 ) {
        blocked = 1;
    }
    return blocked;
}
#endif

/*
================
func_80159470

Actor behaviour: the first time keeps the party leader's place; then the actor moves with the
leader's step since the last frame, as far as func_80159008 lets it
================
*/
void func_80159470( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    unkActorBody_t  *body;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    body = &actor->unk_3C;
    switch ( actor->unk_8D ) {
    case 0:
        actor->unk_8D++;
        D_8015A4A4 = leader->unk_0.unk_4;
        D_8015A4A8 = leader->unk_0.unk_8;
        break;
    case 1:
        dx = D_8015A4A4 - leader->unk_0.unk_4;
        dz = D_8015A4A8 - leader->unk_0.unk_8;
        D_8015A4A4 = leader->unk_0.unk_4;
        D_8015A4A8 = leader->unk_0.unk_8;
        func_80159008( body, &dx, &dz );
        body->unk_4 += dx;
        body->unk_8 += dz;
        break;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_801598EC[2] = {
    { func_8015872C, func_801589A0 },
    { NULL, func_80159470 },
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
        D_801598EC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_801598EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801598EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F040);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F088);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F08C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F22C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F230);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F234);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F370);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F374);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014FB90);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014FB94);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014FC58);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A20);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A24);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A28);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A2C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A40);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A44);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A80);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A8C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A98);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AA4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AB0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151ABC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AC8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AD4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AE0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AEC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AF8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B04);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B10);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B1C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B28);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B34);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B38);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B50);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B54);
