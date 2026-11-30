// CA10.c -- BIN\CDSTG.BIN entry 36, the program of map 36; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg036/CA10.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F040);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F088);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F08C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F22C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F230);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F248);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F24C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F418);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F41C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F550);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F554);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FBE0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FBE4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FC9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_801545F8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C94);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C98);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154CA0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D34);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D74);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D80);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DB0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DBC);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DD0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DD8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E10);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E1C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E20);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E3C);

/*
================
func_8015BA10

Init handler: records that run handler 1 switch to handler n; else takes the first free record
for handler n, with its counters cleared and a random start line (0..236, a multiple of 4), and
sets up both buffers' 120 textured strips and their texture windows (cdstg059's
func_80154DC0 with handler 1, opaque)
================
*/
void func_8015BA10( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( D_80160018[i].unk_4 == 1 ) {
            D_80160018[i].unk_4 = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = D_80160018;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( D_8015F634->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4 and setShadeTex store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 9 and no link, and code 0x2D
            // once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, as cdstg035's func_8015A884
                for ( count = 0; count < 120; count++ ) {
                    poly = &D_8015DA50[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 512, 0 );
                    poly->clut = getClut( 0, 483 );
                }
                setStgTexWindow( &D_8015FFD0[buf][0], &tw[0] );
                setStgTexWindow( &D_8015FFD0[buf][1], &tw[1] );
            }
            return;
        }
    }
}

// the word D_8015D81C points at ("Emiko"); its .data is still asm
INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8015BA08);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015BD1C);

/*
================
func_8015C1C8

Empty (splat wrote it; its parameters are not known)
================
*/
void func_8015C1C8( void )
{
}

/*
================
func_8015C1D0
================
*/
s32 func_8015C1D0( void )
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

/*
================
func_8015C21C

Behaviour of an actor: cdstg050's func_8015B0C4, waiting for the party leader within its half
width only (any z), with main's flags 0x1040004
================
*/
void func_8015C21C( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    unkActorBody_t  *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    body = &actor->unk_3C;
    switch ( actor->unk_8D ) {
    case 0:
        if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015C1D0() ) {
            x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
            dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
            if ( dx <= actor->unk_3C.unk_1C / 2 ) {
                D_8015F634->unk_60 = 0x01040004;
                actor->unk_8E = 12;
                actor->unk_9C = 0;
                actor->unk_8D++;
                actor->unk_3C.unk_14 = actor->unk_3C.unk_8;
            }
        }
        break;
    case 1:
        actor->unk_9C += 6;
        actor->unk_3C.unk_8 = actor->unk_3C.unk_14 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 30;
            actor->unk_8D++;
        }
        break;
    case 2:
        actor->unk_3C.unk_8 = actor->unk_3C.unk_14 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 24;
            actor->unk_8D++;
        }
        break;
    case 3:
        actor->unk_9C -= 3;
        actor->unk_3C.unk_8 = actor->unk_3C.unk_14 + actor->unk_9C;
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D = 0;
        }
        break;
    }
    if ( ( actor->unk_3C.unk_0 & 1 ) && func_8015C1D0() ) {
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        dx = ABS( x - ( body->unk_4 + body->unk_18 ) );
        dz = ABS( z - ( body->unk_8 + body->unk_1A ) );
        if ( dx <= body->unk_1C / 2 && dz <= body->unk_1E / 2 ) {
            D_8015F634->unk_60 = 0x02000000;
        }
    }
}

/*
================
func_8015C4DC

Behaviour of an actor: cdstg050's func_8015ABA0 with main's flags 0x1040011 and entry 21 of
resource 402 in state 3. argv is the actor (main's func_8003D060 runs the program with it);
retail keeps both the argument and the typed local in registers (a copy at the start), which
the cast to a local gives
================
*/
void func_8015C4DC( s32 n, char **argv )
{
    UnkActor_8003ADE8   *actor;
    unk80133EBC_t       *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    unkActorAnimEntry_t *entry;

    leader = D_8015F634->unk_18->unk_408;
    actor = (UnkActor_8003ADE8 *)argv;
    switch ( actor->unk_8D ) {
    case 0:
        if ( !( actor->unk_3C.unk_0 & 1 ) || !func_8015C1D0() ) {
            return;
        }
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
        dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
        if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
            actor->unk_8E = 30;
            actor->unk_9C = 0;
            actor->unk_8D++;
            actor->unk_3C.unk_14 = actor->unk_3C.unk_8;
            D_8015F634->unk_60 = 0x08000000;
        }
        break;
    case 1:
        if ( actor->unk_3C.unk_0 & 1 ) {
            x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
            dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
            if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
                D_8015F634->unk_60 = 0x08000000;
            }
        }
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8D++;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_6 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_6 % 100;
            actor->unk_8E = 300;
            D_8015F634->unk_60 |= 0x01040011;
        }
        break;
    case 2:
        if ( actor->unk_8E != 0 ) {
            actor->unk_8E--;
        }
        if ( actor->unk_3C.unk_0 & 1 ) {
            x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
            z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
            dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
            dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
            if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
                D_8015F634->unk_60 = 0x08000000;
                if ( func_8015C1D0() ) {
                    D_8015F634->unk_60 |= 0x02000000;
                }
                actor->unk_8E = 300;
            } else if ( actor->unk_8E == 0 ) {
                actor->unk_C.unk_10 = 402;
                actor->unk_C.unk_14 = 21;
                actor->unk_8D++;
                actor->unk_C.unk_16 |= 0x1000;
                D_8015F634->unk_60 |= 0x01040011;
            }
        } else {
            actor->unk_8D = 0;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_4 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_4 % 100;
        }
        break;
    case 3:
        entry = &actor->unk_C.unk_0[actor->unk_C.unk_14];
        if ( actor->unk_C.unk_18 == 1 && actor->unk_C.unk_1A + 1 == entry->unk_0 ) {
            actor->unk_8D = 0;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_4 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_4 % 100;
        }
        break;
    }
}

/*
================
func_8015CA00

Behaviour of an actor (main's func_8003D060 runs the program with it): state 0 waits for the
party leader (func_8015C1D0) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (D_8015D7CC), then makes it fall (state 8, scale 1, grey 128,
animation resource 400 + unk_6 / 100) and sets main's flags 0x104000E
================
*/
void func_8015CA00( s32 n, UnkActor_8003ADE8 *actor )
{
    unk80133EBC_t   *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->unk_408;
    switch ( actor->unk_8D ) {
    case 0:
        if ( !( actor->unk_3C.unk_0 & 1 ) || !func_8015C1D0() ) {
            return;
        }
        x = leader->unk_0.unk_4 + leader->unk_0.unk_18;
        z = leader->unk_0.unk_8 + leader->unk_0.unk_1A;
        dx = ABS( x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
        dz = ABS( z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
        if ( dx <= actor->unk_3C.unk_1C / 2 && dz <= actor->unk_3C.unk_1E / 2 ) {
            actor->unk_8E = 1;
            actor->unk_8D++;
            return;
        }
        break;
    case 1:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8E = 32;
            actor->unk_8D++;
            actor->unk_3C.unk_10 = actor->unk_3C.unk_4;
            actor->unk_3C.unk_14 = actor->unk_3C.unk_8;
            return;
        }
        break;
    case 2:
        if ( --actor->unk_8E == 0 ) {
            actor->unk_8C = 8;
            actor->unk_86 = 0x1000;
            actor->unk_88 = 0x1000;
            actor->unk_8E = 60;
            actor->unk_C.unk_1E = actor->unk_C.unk_1F = actor->unk_C.unk_20 = 0x80;
            actor->unk_84 = 0;
            actor->unk_3C.unk_0 |= 0x90;
            actor->unk_C.unk_16 |= 0x1000;
            actor->unk_C.unk_10 = actor->unk_4->unk_6 / 100 + 400;
            actor->unk_C.unk_14 = actor->unk_4->unk_6 % 100;
            D_8015F634->unk_60 = 0x0104000E;
            return;
        }
        actor->unk_3C.unk_4 = actor->unk_3C.unk_10 + D_8015D7CC[32 - actor->unk_8E];
        break;
    }
}

/*
================
func_8015CCA4

Init handler: takes the first free record for handler n, with unk_0, its three colour levels
unk_14..unk_18 and unk_10 cleared, and sets up both buffers' semi-transparent quad and its draw
mode (as cdstg002's func_8015DB10)
================
*/
void func_8015CCA4( s32 n )
{
    unk800D2D38_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = D_80160018;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->unk_18 = 0;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80160A20[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &D_80160000[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015CD54

Update handler of func_8015CCA4's record: draws its quad over the whole screen, the top corners
at the colour (unk_14, unk_16, unk_18) / 16 and the bottom ones black, into entry 1 of the
fourth ordering table; for 64 frames the three levels go up by 22 a frame (as cdstg002's
func_8015DBB8)
================
*/
void func_8015CD54( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     time;
    s32     r;
    s32     g;
    s32     b;

    poly = &D_80160A20[buf];
    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    time = rec->unk_10;
    r = rec->unk_14 / 16;
    g = rec->unk_16 / 16;
    b = rec->unk_18 / 16;
    setRGB0( poly, r, g, b );
    setRGB1( poly, r, g, b );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &D_80160000[buf] );
    if ( time < 64 ) {
        rec->unk_10++;
        rec->unk_14 += 22;
        rec->unk_16 += 22;
        rec->unk_18 += 22;
    }
}

/*
================
func_8015CEDC

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void func_8015CEDC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80160018;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015CF28

Fades the map's colour tables toward grey and back: the record's unk_10 counts 0..60 (back to
0 and the record off when its unk_4 is negative); the colours move a quarter of it per step
================
*/
void func_8015CF28( unk800D2D38_t *rec )
{
    u16 *src;
    u16 *dst;
    s32 done;
    s32 step;
    s32 loaded;
    s32 i;
    s32 k;
    s32 n;
    s32 r;
    s32 g;
    s32 b;
    s32 grey;

    done = 0;
    if ( rec->unk_4 < 0 ) {
        if ( rec->unk_10 > 0 ) {
            rec->unk_10--;
        }
        if ( rec->unk_10 == 0 ) {
            done = 1;
            rec->unk_4 = 0;
        }
    } else {
        if ( rec->unk_10 < 60 ) {
            rec->unk_10++;
        }
        if ( rec->unk_10 == 60 ) {
            done = 1;
        }
    }
    step = rec->unk_10 >> 2;
    if ( done ) {
        return;
    }
    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( D_8015F634->unk_48->unk_38->unk_4[i].unk_0.x < 0 ) {
            continue;
        }
        n = D_8015F634->unk_48->unk_38->unk_4[i].unk_0.w * D_8015F634->unk_48->unk_38->unk_4[i].unk_0.h;
        dst = D_8015D850;
        src = &CDSTG_MAP_CLUTS[loaded * 256];
        for ( k = 0; k < n; k++ ) {
            r = *src & 0x1F;
            g = ( *src >> 5 ) & 0x1F;
            b = ( *src >> 10 ) & 0x1F;
            grey = ( r + g + b ) / 3;
            if ( r > grey ) {
                r -= step;
                if ( r < grey ) {
                    r = grey;
                }
            }
            if ( r < grey ) {
                r += step;
                if ( r > grey ) {
                    r = grey;
                }
            }
            if ( g > grey ) {
                g -= step;
                if ( g < grey ) {
                    g = grey;
                }
            }
            if ( g < grey ) {
                g += step;
                if ( g > grey ) {
                    g = grey;
                }
            }
            if ( b > grey ) {
                b -= step;
                if ( b < grey ) {
                    b = grey;
                }
            }
            if ( b < grey ) {
                b += step;
                if ( b > grey ) {
                    b = grey;
                }
            }
            *dst++ = r | g << 5 | b << 10 | ( *src++ & 0x8000 );
        }
        D_8015F634->LoadImage( &D_8015F634->unk_48->unk_38->unk_4[i].unk_0, (u_long *)D_8015D850 );
        D_8015F634->DrawSync( 0 );
        loaded++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015D7EC[6] = {
    { func_8015BA10, func_8015BD1C },
    { NULL, func_8015C21C },
    { NULL, func_8015C4DC },
    { NULL, func_8015CA00 },
    { func_8015CCA4, func_8015CD54 },
    { func_8015CEDC, func_8015CF28 },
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
        D_8015D7EC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015D7EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015D7EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015D2A0

1 when the string of script variable 0 is the one D_8015D81C points at ("Emiko"), else 0
================
*/
s32 func_8015D2A0( void )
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
    b = D_8015D81C;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = D_8015F634->unk_44->unk_0[0].str;
    b = D_8015D81C;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_8015D360

1 when the string of script variable 9 is the one D_8015D81C points at ("Emiko"), else 0 (as
func_8015D2A0)
================
*/
s32 func_8015D360( void )
{
    char    *a;
    char    *b;
    s32     len;
    s32     i;

    // RULE-EXCEPTION: R30, i is the first string's length as well: retail keeps both in one
    // register, and a length of its own moves it
    a = D_8015F634->unk_44->unk_0[9].str;
    i = 0;
    while ( *a++ != '\0' ) {
        i++;
    }
    b = D_8015D81C;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = D_8015F634->unk_44->unk_0[9].str;
    b = D_8015D81C;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_8015D420

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015D420( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015D48C
================
*/
void func_8015D48C( void )
{
    D_8015F634->unk_18->unk_434[1] = 0;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = 0x318;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = 0x320;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 0xC;
}

/*
================
func_8015D4CC
================
*/
void func_8015D4CC( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

/*
================
func_8015D4E4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015D4E4( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            if ( !( game->unk_14[id].unk_1 & 0x40 ) ) {
                game->unk_14[id].unk_4 = game->unk_14[id].unk_6;
            }
            game->unk_14[id].unk_8 = game->unk_14[id].unk_A;
        }
    }
}
