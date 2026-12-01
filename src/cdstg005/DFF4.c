// DFF4.c -- BIN\CDSTG.BIN entry 5, the program of map 5; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg005/DFF4.h"

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015CFF4);

#ifdef NON_MATCHING
/*
================
func_8015CFF4

Copies the five strings D_801600D8 into main's 18-byte name slots (interface +0x74)

Parked: retail's copy loop is not rotated (the test at the top, a jump back at the end)
and keeps one register less; GCC rotates both the while and the for ( ;; ) / break form
================
*/
void func_8015CFF4( void )
{
    char    *src;
    u8      *dst;
    s32     i;

    for ( i = 0; i < 5; i++ ) {
        dst = D_8015F634->unk_74 + i * 18;
        src = D_801600D8[i];
        while ( ( *dst = *src ) != '\0' ) {
            dst++;
            src++;
        }
    }
}
#endif

/*
================
func_8015D054

0 the first time; after that 2 while the party leader's x has not changed since the last
call, else 1 with main's result flag 0x10000000 or 0; keeps the x in D_801600EC
================
*/
s32 func_8015D054( void )
{
    unk80133EBC_t   *leader;
    s32             ret;

    leader = D_8015F634->unk_18->unk_408;
    ret = 0;
    if ( D_801600EC == 0 ) {
        D_801600EC = leader->unk_0.unk_4;
    } else {
        if ( D_8015F634->unk_68 & 0x10000000 ) {
            ret = 1;
        }
        if ( D_801600EC == leader->unk_0.unk_4 ) {
            ret = 2;
        } else {
            D_801600EC = leader->unk_0.unk_4;
        }
    }
    return ret;
}

/*
================
func_8015D0C4

0 while the player record's unk_5C is positive, else 1, or 2 while it is knocked back
================
*/
s32 func_8015D0C4( void )
{
    unk801341E8_t *player;
    s32 result;

    player = D_8015F634->unk_18->unk_410;
    result = 0;
    if ( player->unk_58.unk_4 <= 0 ) {
        result = 1;
        if ( player->unk_74.unk_0 != 0 ) {
            result = 2;
        }
    }
    return result;
}

/*
================
func_8015D10C
================
*/
s32 func_8015D10C( void )
{
    return D_8015F634->unk_18->unk_410->unk_74.unk_0 == 0;
}

/*
================
func_8015D134
================
*/
void func_8015D134( void )
{
    unkGame_t *game;
    unk80133EBC_t *leader;
    unk801341E8_t *player;

    game = D_8015F634->unk_18;
    leader = game->unk_408;
    player = game->unk_410;
    leader->unk_0.unk_24 = 0;
    leader->unk_0.unk_0 &= ~0x100;
    player->unk_58.unk_6 = D_8015F634->unk_18->unk_410->unk_0;
    D_801600EC = 0;
    player->unk_58.unk_4 = 0x400;
    player->unk_58.unk_0 = 1;
    player->unk_58.unk_2 = 3;
}

/*
================
func_8015D19C

Which of five 8-wide columns from x 120 on the party leader stands in (0..3, 4 past them)
================
*/
s32 func_8015D19C( void )
{
    s32 x;
    s32 col;

    x = D_8015F634->unk_18->unk_408->unk_0.unk_4 - 120;
    if ( x < 8 ) {
        col = 0;
    } else if ( x < 16 ) {
        col = 1;
    } else if ( x < 24 ) {
        col = 2;
    } else if ( x < 32 ) {
        col = 3;
    } else {
        col = 4;
    }
    return col;
}

/*
================
func_8015D208
================
*/
s32 func_8015D208( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_8015D230

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015D230( s32 kind )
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
func_8015D28C

The integer square root of n (Newton's method)
================
*/
s32 func_8015D28C( s32 n )
{
    s32 x;
    // RULE-EXCEPTION: R30, t is the halved bound and then the previous estimate: retail keeps
    // both in $a1, and a separate local for the estimate moves the copy (checked)
    s32 t;

    if ( n == 0 ) {
        return 0;
    }
    x = 1;
    t = n;
    while ( x < t ) {
        x <<= 1;
        t >>= 1;
    }
    do {
        t = x;
        x = ( n / t + t ) >> 1;
    } while ( x < t );
    return t;
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D310);

#ifdef NON_MATCHING
/*
================
func_8015D310

How far the actor main's D_8015F634->unk_48->unk_20 names is from the spot (0x250, 0x48), in
rings: 0 below 4, 1 below 12, 2 below 20, 3 below 36, else 4

Parked: registers. Retail keeps the actor's index in the register of the distance, and dz in the
one of the ring (generic locals?); with both reuses (R30) 3 words are left: retail loads z
before it builds 0x48 in the ring's register. The permuter closes it only with ring = 0x48;
ring = ring - z (not adopted). The plain form below is 42 words off
================
*/
s32 func_8015D310( void )
{
    UnkActor_8003ADE8   *actor;
    s32                 dx;
    s32                 dz;
    s32                 dist;
    s32                 ring;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_48->unk_20];
    dx = 0x250 - actor->unk_3C.unk_4;
    dz = 0x48 - actor->unk_3C.unk_8;
    dist = func_8015D28C( dx * dx + dz * dz );
    if ( dist < 4 ) {
        ring = 0;
    } else if ( dist < 12 ) {
        ring = 1;
    } else if ( dist < 20 ) {
        ring = 2;
    } else if ( dist < 36 ) {
        ring = 3;
    } else {
        ring = 4;
    }
    return ring;
}
#endif

/*
================
func_8015D3C0
================
*/
void func_8015D3C0( u8 *dst, u8 *src )
{
    s32 i;

    for ( i = 0; i < 18; i++ ) {
        dst[i] = src[i];
    }
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D3E8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D61C);

/*
================
func_8015D838

Update handler: unless main's flags 0xE0000004, ends the record once its frames unk_10 have run
out; else keeps the animation at the record's place (unk_1A, unk_1C) plus its offset (unk_14,
unk_16, in 16ths) on the screen and moves the offset by the step (unk_8, unk_C; as cdstg076's
func_801558B4)
================
*/
void func_8015D838( unk800D2D38_t *rec )
{
    unk80120280_t *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( --rec->unk_10 == 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_0->unk_26.vx = rec->unk_1A + rec->unk_14 / 16 - layer->unk_C - 160;
    rec->unk_0->unk_26.vy = rec->unk_1C + rec->unk_16 / 16 - layer->unk_10 - 120;
    rec->unk_14 += rec->unk_8;
    rec->unk_16 += rec->unk_C;
}

/*
================
func_8015D904

Starts up to 8 free records of the map's 32 with id: random unk_14 and unk_16 (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in unk_18 and a random delay of 1..64 frames in unk_1E
================
*/
void func_8015D904( s32 id )
{
    unk800D2D38_t *rec;
    s32 n;
    s32 i;

    rec = D_801601F8;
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
func_8015DAB4

A drifting particle: after its delay unk_1E it takes animation record unk_18 at a random place;
then it moves by unk_14 / unk_16 (in 1/64) against the player's step, and starts again at the
top (or the record ends, when unk_4 is negative) once it leaves the screen (cdstg027's
func_8015EECC with entry 9)
================
*/
void func_8015DAB4( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            anim = &D_801605F8[rec->unk_18];
            rec->unk_0 = anim;
            anim->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 9;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = ( D_8015F634->rand() & 0x7F ) + 120;
            rec->unk_0->unk_26.vz = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        rec->unk_1C += rec->unk_16;
        rec->unk_0->unk_26.vx += rec->unk_1A >> 6;
        rec->unk_0->unk_26.vy -= rec->unk_1C >> 6;
        rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
        rec->unk_1A &= 0x3F;
        rec->unk_1C &= 0x3F;
        if ( rec->unk_0->unk_26.vy < -120 || rec->unk_0->unk_26.vx > 160 ) {
            if ( rec->unk_4 < 0 ) {
                rec->unk_4 = 0;
                return;
            }
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = 104;
        }
    }
}

/*
================
func_8015DD40

Init handler: takes the first free record for handler n, brightness 128 moving by 1 (turning
by -1), and starts main's colour fade (D_8011FB28) at (160, 128, 128) (as cdstg068's
func_801539D8)
================
*/
void func_8015DD40( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_801601F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 1;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 160;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015DDF8

Update handler: moves the brightness unk_14 by unk_18 and turns back (at once or twice unk_16,
at random) once it leaves 104..128; the last two components of main's colour fade get it (as
cdstg081's func_801556B0)
================
*/
void func_8015DDF8( unk800D2D38_t *rec )
{
    unk8011FB28_t *fade;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 < 104 || rec->unk_14 > 128 ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = rec->unk_16 << ( D_8015F634->rand() & 1 );
    }
    if ( rec->unk_14 > 128 ) {
        rec->unk_14 = 128;
    }
    if ( rec->unk_14 < 104 ) {
        rec->unk_14 = 104;
    }
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    fade = D_8015F634->unk_34;
    fade->unk_A = fade->unk_C = fade->unk_E = fade->unk_10 = rec->unk_14;
    D_8015F634->unk_1C[0]->unk_0 |= 3;
}

/*
================
func_8015DF10

Puts the actor on a random tile of the 6 x 4 from (0x38, 0x3E0), 16 per tile
================
*/
void func_8015DF10( UnkActor_8003ADE8 *actor )
{
    actor->unk_3C.unk_4 = D_8015F634->rand() % 6 * 16 + 0x38;
    actor->unk_3C.unk_8 = D_8015F634->rand() % 4 * 16 + 0x3E0;
}

/*
================
func_8015DFBC

1 once the actor's animation has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015DFBC( UnkActor_8003ADE8 *actor )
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

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F040);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F088);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F7BC);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F7C0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_8014F864);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B40);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B44);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B48);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155B4C);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB4);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BB8);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BD0);

INCLUDE_RODATA("asm/cdstg005/nonmatchings/DFF4", D_80155BD4);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E008);

/*
================
func_8015E358

Init handler: takes the first free record for handler n (unk_C 0x800, the rest cleared) and sets
up both buffers' two semi-transparent textured quads side by side (96 and 56 texels wide)
================
*/
void func_8015E358( s32 n )
{
    s32             i;
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             buf;

    rec = D_801601F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0x800;
            rec->unk_10 = 0;
            rec->unk_14 = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2E once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_801601A8[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2E );
                setRGB0( poly, 128, 128, 128 );
                poly->tpage = getTPage( 0, 1, 704, 256 );
                poly->clut = getClut( 160, 497 );
                setUV4( poly, 0, 48, 96, 48, 0, 80, 96, 80 );
                poly = &D_80160C20[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2E );
                setRGB0( poly, 128, 128, 128 );
                poly->tpage = getTPage( 0, 1, 704, 256 );
                poly->clut = getClut( 160, 497 );
                setUV4( poly, 96, 48, 152, 48, 96, 80, 152, 80 );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015E480);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015EBB8);

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015EEC0);

/*
================
func_8015F294

Gives quad i a random step: 1..3 in x and y, none in z
================
*/
void func_8015F294( s32 i )
{
    D_80160FC8[i].vx = D_8015F634->rand() % 3 + 1;
    D_80160FC8[i].vy = D_8015F634->rand() % 3 + 1;
    D_80160FC8[i].vz = 0;
}

/*
================
func_8015F35C

Starts quad i again: at a random point of the screen (x -160..159, y -120..119), 512 deep, with
a new step (func_8015F294)
================
*/
void func_8015F35C( s32 i )
{
    D_80160D78[i].vx = D_8015F634->rand() % 320 - 160;
    D_80160D78[i].vy = D_8015F634->rand() % 240 - 120;
    D_80160D78[i].vz = 512;
    func_8015F294( i );
}

/*
================
func_8015F44C

Init handler: unless a record already runs handler 9, takes the first free record for handler
n, clears the three turns and sets up the 32 quads: started by func_8015F35C, at scale 1,
unturned, each with a random colour of D_801600F0 and a semi-transparent quad per buffer, and
both buffers' draw mode
================
*/
void func_8015F44C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_F4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             c;

    rec = D_801601F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 9 ) {
            return;
        }
    }
    rec = D_801601F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            D_801610C8.vx = D_801610C8.vy = D_801610C8.vz = 0;
            D_80160C70.vx = D_80160C70.vy = D_80160C70.vz = 0;
            D_80160FA0.vx = D_80160FA0.vy = D_80160FA0.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 5 and no link,
            // and code 0x2A once
            for ( k = 0; k < 32; k++ ) {
                c = D_8015F634->rand() % 7;
                for ( buf = 0; buf < 2; buf++ ) {
                    func_8015F35C( k );
                    D_80160C78[k].vx = 0x1000;
                    D_80160C78[k].vy = 0x1000;
                    D_80160C78[k].vz = 0x1000;
                    D_80160E98[k].vx = D_80160E98[k].vy = D_80160E98[k].vz = 0;
                    poly = &D_80161118[buf][k];
                    poly->tag = 5 << 24;
                    setcode( poly, 0x2A );
                    setRGB0( poly, D_801600F0[c].r, D_801600F0[c].g, D_801600F0[c].b );
                    setStgDrawMode( &D_80161100[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
func_8015F6AC

Update handler: the 32 quads. Each one is placed in the view: its point turned by D_801610C8,
then the turn D_80160C70, its own turn D_80160E98 and scale D_80160C78 about it (as cdstg098's
func_801588EC); its quad goes into entry 1 of the fourth ordering table. Unless main's flag
0x4, it moves by its step against the player's, its turn moves on by a random 0..56 about x
and y, and past x +-176 or y +-136 it comes in again from the other side with a new step. The
draw mode goes in last
================
*/
void func_8015F6AC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F4 *poly;
    s32     dx;
    s32     dz;
    s32     i;

    ot = &arg->unk_0[3][1];
    dx = D_8015F634->unk_18->unk_410->unk_4;
    dz = D_8015F634->unk_18->unk_410->unk_8;
    D_8015F634->RotMatrix( &D_801610C8, &D_801610E0 );
    for ( i = 0; i < 32; i++ ) {
        gte_SetRotMatrix( &D_801610E0 );
        gte_SetTransMatrix( &D_801610E0 );
        gte_ApplyRotMatrix( &D_80160D78[i], &D_801610D0 );
        D_8015F634->TransMatrix( &D_80160E78, &D_801610D0 );
        D_8015F634->RotMatrix( &D_80160C70, &D_80160E78 );
        gte_ldclmv( &D_80160E78 );
        gte_rtir();
        gte_stclmv( &D_80160E78 );
        gte_ldclmv( (char *)&D_80160E78 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 2 );
        gte_ldclmv( (char *)&D_80160E78 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_80160FA0 are
        // SVECTORs
        D_8015F634->ScaleMatrix( &D_80160E78, &D_80160C78[i] );
        D_8015F634->RotMatrix( &D_80160E98[i], &D_80160FA8 );
        D_8015F634->TransMatrix( &D_80160FA8, &D_80160FA0 );
        gte_SetRotMatrix( &D_80160FA8 );
        gte_SetTransMatrix( &D_80160FA8 );
        gte_ldclmv( &D_80160E78 );
        gte_rtir();
        gte_stclmv( &D_80160E78 );
        gte_ldclmv( (char *)&D_80160E78 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 2 );
        gte_ldclmv( (char *)&D_80160E78 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 4 );
        gte_SetRotMatrix( &D_80160E78 );
        gte_SetTransMatrix( &D_80160E78 );
        poly = &D_80161118[buf][i];
        gte_ldv0( &D_8016010C[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &D_8016010C[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &D_8016010C[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &D_8016010C[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( D_8015F634->unk_10 & 0x4 ) {
            continue;
        }
        D_80160D78[i].vx += D_80160FC8[i].vx - dx;
        D_80160D78[i].vy += D_80160FC8[i].vy - dz;
        D_80160E98[i].vx += D_8015F634->rand() % 8 * 8;
        D_80160E98[i].vy += D_8015F634->rand() % 8 * 8;
        if ( D_80160D78[i].vx > 176 ) {
            D_80160D78[i].vx = -176;
            func_8015F294( i );
        }
        if ( D_80160D78[i].vx < -176 ) {
            D_80160D78[i].vx = 176;
            func_8015F294( i );
        }
        if ( D_80160D78[i].vy > 136 ) {
            D_80160D78[i].vy = -136;
            func_8015F294( i );
        }
        if ( D_80160D78[i].vy < -136 ) {
            D_80160D78[i].vy = 136;
            func_8015F294( i );
        }
    }
    addPrim( ot, &D_80161100[buf] );
}

// the handlers main runs, by script argument
unkStageHandler_t D_8016012C[9] = {
    { func_8015D61C, func_8015D838 },
    { func_8015D904, func_8015DAB4 },
    { func_8015DD40, func_8015DDF8 },
    { NULL, func_8015E008 },
    { NULL, func_8015E008 },
    { func_8015E358, func_8015E480 },
    { func_8015E358, func_8015EBB8 },
    { func_8015E358, func_8015EEC0 },
    { func_8015F44C, func_8015F6AC },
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
        D_8016012C[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8016012C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8016012C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
