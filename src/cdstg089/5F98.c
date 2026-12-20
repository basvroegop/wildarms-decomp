// 5F98.c -- BIN\CDSTG.BIN entry 89, the program of map 89; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg089/5F98.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F040);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F088);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F08C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F1D4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F1D8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F2FC);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F300);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F4C4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F4C8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B28);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B2C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B30);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B34);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B78);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B7C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B80);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B94);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B98);

/*
================
func_80154F98

Init handler: takes the first free record for handler n, without an animation, with unk_8 and
unk_C cleared and layer record 0's place (unk_C, unk_10) in unk_14 / unk_16, and sets up both
buffers' sprite (322 x 242), its draw mode and two texture windows: a 64 x 64 tile, and the
whole page again after it (as cdstg080's func_801540C4)
================
*/
void func_80154F98( s32 n )
{
    RECT            tw[2] = { { 0, 0, 64, 64 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            rec->unk_14 = D_8015F634->unk_1C[0]->scrollX;
            rec->unk_16 = D_8015F634->unk_1C[0]->scrollY;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80156930[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 192, 487 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &D_80156918[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
                setStgTexWindow( &D_80156958[buf][0], &tw[0] );
                setStgTexWindow( &D_80156958[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
func_801551C8

Update handler of func_80154F98's record: unless main's flags 0x40000000, moves the scroll
(unk_8, unk_C) by how far layer record 0 moved since the last frame (16 per unit, and 96 a
frame to -x), and adds to entry 511 of the first ordering table, inside the tile's texture
window and draw mode, the sprite at the view's origin with its texture at the scroll / 16 mod
256 (the even part; the odd pixel moves the sprite instead, as cdstg017's func_8015BC28)
================
*/
void func_801551C8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dx;
    s32     dz;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    dx = D_8015F634->unk_1C[0]->scrollX - rec->unk_14;
    dz = D_8015F634->unk_1C[0]->scrollY - rec->unk_16;
    rec->unk_14 = D_8015F634->unk_1C[0]->scrollX;
    rec->unk_16 = D_8015F634->unk_1C[0]->scrollY;
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    addPrim( ot, &D_80156958[buf][1] );
    sprt = &D_80156930[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &D_80156918[buf] );
    addPrim( ot, &D_80156958[buf][0] );
    rec->unk_8 += dx * 16 - 96;
    rec->unk_C += dz * 16;
}

/*
================
func_801553DC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_801553DC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80155428

Gives the record animation record i (resource 401, entry 0) at its place (unk_8, unk_C) on the
screen, and sets main's flags 0x1040000
================
*/
void func_80155428( unk800D2D38_t *rec, s32 i )
{
    rec->unk_0 = &D_80156310[i];
    rec->unk_0->unk_16 = 0x1000;
    rec->unk_0->unk_1D = 0;
    rec->unk_0->unk_10 = 401;
    rec->unk_0->unk_14 = 0;
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    rec->unk_0->unk_26.vz = 0;
    D_8015F634->unk_60 = 0x01040000;
}

/*
================
func_801554D0

Update handler of func_801553DC's record: every 12th frame starts three records of handler 3,
each in the first free record, at (352, 136), (384, 104) and (384, 168), with their animation
(func_80155428); counts the frames in unk_10. A record with a negative id ends
================
*/
void func_801554D0( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 % 12 == 0 ) {
        spark = D_80155F10;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 3;
                spark->unk_8 = 352;
                spark->unk_C = 136;
                spark->unk_10 = 0;
                func_80155428( spark, i );
                break;
            }
        }
        spark = D_80155F10;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 3;
                spark->unk_8 = 384;
                spark->unk_C = 104;
                spark->unk_10 = 0;
                func_80155428( spark, i );
                break;
            }
        }
        spark = D_80155F10;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 3;
                spark->unk_8 = 384;
                spark->unk_C = 168;
                spark->unk_10 = 0;
                func_80155428( spark, i );
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_8015563C

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015563C( unk800D2D38_t *rec )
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
func_8015568C

Update handler: unk_8 up by 4 per frame; the animation's offsets are (unk_8, unk_C) less layer
record 0's unk_C / unk_10 and the half screen (160, 120); the record goes off after 55 frames
(as cdstg051's func_8015C540)
================
*/
void func_8015568C( unk800D2D38_t *rec )
{
    rec->unk_8 += 4;
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 55 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015570C

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015570C( s32 kind )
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
func_80155768

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared, at the place of the actor of the kind in script variable 0 (as cdstg051's
func_8015C278)
================
*/
void func_80155768( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_8015570C( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80155820

Update handler of func_80155768's record: every 16th frame starts a spark (handler 5) at its
place, with its own animation record (resource 401, entry 1 or 2) there on the screen; counts
the frames in unk_10. A record with a negative id ends
================
*/
void func_80155820( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( rec->unk_10 & 0xF ) ) {
        spark = D_80155F10;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 5;
                spark->unk_8 = rec->unk_8;
                spark->unk_C = rec->unk_C;
                spark->unk_10 = 0;
                spark->unk_0 = &D_80156310[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 0;
                spark->unk_0->unk_10 = 401;
                spark->unk_0->unk_14 = ( D_8015F634->rand() & 1 ) + 1;
                spark->unk_0->unk_26.vx = spark->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
                spark->unk_0->unk_26.vy = spark->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
                spark->unk_0->unk_26.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_80155988

Update handler of func_80155820's sparks: unk_8 up and unk_C down by 2 per frame; the
animation's offsets are (unk_8, unk_C) less layer record 0's unk_C / unk_10 and the half screen
(160, 120); the record goes off after 31 frames (as func_8015568C)
================
*/
void func_80155988( unk800D2D38_t *rec )
{
    rec->unk_8 += 2;
    rec->unk_C -= 2;
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 31 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80155A18

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_80155A18( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80155A64
================
*/
void func_80155A64( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( D_8015F634->rand() & 0xFF ) ) {
        D_8015F634->unk_60 = 0x01040005;
    }
}

/*
================
func_80155ACC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80155ACC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80155B18
================
*/
void func_80155B18( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    } else if ( rec->unk_10 == ( ( rec->unk_10 / 60 ) * 0x3C ) ) {
        D_8015F634->unk_60 = 0x01000009;
    }
    rec->unk_10 += 1;
}

// the handlers main runs, by script argument
unkStageHandler_t D_80155EA4[7] = {
    { func_80154F98, func_801551C8 },
    { func_801553DC, func_801554D0 },
    { NULL, func_8015568C },
    { func_80155768, func_80155820 },
    { NULL, func_80155988 },
    { func_80155A18, func_80155A64 },
    { func_80155ACC, func_80155B18 },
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
        D_80155EA4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80155EA4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
