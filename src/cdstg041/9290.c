// 9290.c -- BIN\CDSTG.BIN entry 41, the program of map 41; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg041/9290.h"

/*
================
func_80158290
================
*/
s32 func_80158290( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_801582B8

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801582B8( s32 kind )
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
func_80158314

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80158314( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015835C

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_8015835C( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_80158314( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_801582B8( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

/*
================
func_801583E8

Init handler: unless a record already runs handler 1, takes the first free record for handler
n and sets up both buffers' four sprites (160 x 128 each, a 2 x 2 tiling of the texture, grey
128) and draw mode (as cdstg087's func_8015655C)
================
*/
void func_801583E8( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_80159810;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_80159810;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x64 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    sprt = &D_8015A240[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 486 );
                    setUV0( sprt, 0, k / 2 * 128 );
                    setWH( sprt, 160, 128 );
                    setRGB0( sprt, 128, 128, 128 );
                }
                setStgDrawMode( &D_8015A228[buf], 0, 1, getTPage( 0, 1, 704, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80158518

Update handler of func_801583E8's record: unless main's flag 0x40000000 is set, places the four
sprites at the view's origin less 64 in y, in the colour of main's unk_34 (unk_6, unk_A, unk_E),
and adds them and their draw mode to the ordering table (as cdstg087's func_8015664C)
================
*/
void func_80158518( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     r;
    s32     g;
    s32     b;
    s32     k;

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
        sprt = &D_8015A240[buf][k];
        setXY0( sprt, k % 2 * 160 + x, k / 2 * 128 - 64 + y );
        setRGB0( sprt, r, g, b );
        addPrim( ot, sprt );
    }
    addPrim( ot, &D_8015A228[buf] );
}

/*
================
func_80158664

Puts a record at a random point of the screen (in 16ths), with unk_1A cleared, a random unk_1E
of -16..15, a random speed of 24..47 (unk_8) and a random unk_C of 8..22, even
================
*/
void func_80158664( unk800D2D38_t *rec )
{
    rec->unk_14 = ( D_8015F634->rand() % 320 - 160 ) * 16;
    rec->unk_16 = ( D_8015F634->rand() % 240 - 120 ) * 16;
    rec->unk_1A = 0;
    rec->unk_1E = D_8015F634->rand() % 32 - 16;
    rec->unk_8 = D_8015F634->rand() % 24 + 24;
    rec->unk_C = D_8015F634->rand() % 8 * 2 + 8;
}

/*
================
func_801587F4

Init handler: unless a record already runs handler 2, gives the first 20 free records handler
n at a random point (func_80158664), each with its own animation record (resource 400, entry
14) (as cdstg044's func_8015A450)
================
*/
void func_801587F4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80159810;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 2 ) {
            return;
        }
    }
    rec = D_80159810;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 20 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            func_80158664( rec );
            rec->unk_0 = &D_80159C10[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 14;
            rec->unk_0->unk_28 = -136;
            count++;
            rec->unk_0->unk_2A = 0;
        }
    }
}

/*
================
func_80158914

Update handler of func_801587F4's records: unless main's flags 0xE0000004 are set (a record
turned off is freed, but still drawn), places the animation at the record's point, swaying by
sin( unk_1A ) / 256 in x, and moves it by (unk_1E, unk_C) against the player's step, wrapping
round the screen; the sway's angle goes on by unk_8 (as cdstg044's func_8015A570)
================
*/
void func_80158914( unk800D2D38_t *rec )
{
    s32 dx;
    s32 dz;

    dx = D_8015F634->unk_18->unk_410->unk_4 * 16;
    dz = D_8015F634->unk_18->unk_410->unk_8 * 16;
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
    rec->unk_0->unk_26 = rec->unk_14 / 16 - D_8015F634->rsin( rec->unk_1A ) / 256;
    rec->unk_0->unk_28 = rec->unk_16 / 16;
    rec->unk_14 += rec->unk_1E - dx;
    rec->unk_16 += rec->unk_C - dz;
    rec->unk_1A += rec->unk_8;
    if ( rec->unk_14 > 0xB00 ) {
        rec->unk_14 = -0xB00;
    }
    if ( rec->unk_14 < -0xB00 ) {
        rec->unk_14 = 0xB00;
    }
    if ( rec->unk_16 > 0x880 ) {
        rec->unk_16 = -0x880;
    }
    if ( rec->unk_16 < -0x880 ) {
        rec->unk_16 = 0x880;
    }
}

/*
================
func_80158A8C

Init handler: clears D_8015A214 and sets D_8015A218 to -64, then starts up to 3 free records
with handler n: a delay in unk_1E (1 for the first, then 16 more each plus 0..7 at random), the
slot in unk_10 and unk_1C, the count in unk_8 and a random direction (0 or 1) in unk_18 (as
cdstg027's func_8015DFB8)
================
*/
void func_80158A8C( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    D_8015A214 = 0;
    D_8015A218 = -64;
    rec = D_80159810;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1E = count * 16 + 1;
            if ( rec->unk_1E != 1 ) {
                rec->unk_1E += D_8015F634->rand() & 7;
            }
            rec->unk_10 = i;
            rec->unk_1C = i;
            rec->unk_18 = D_8015F634->rand() & 1;
            rec->unk_8 = count;
            count++;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_80158BB8

Update handler of func_80158A8C's records: unless main's flags 0xE0000004, the first record (unk_8
0) moves the common place D_8015A214, D_8015A218 against the player's step. After the delay
unk_1E, takes animation record unk_1C (resource 400, entry 13) at that place, with a random speed
in unk_14; then drifts it up and sideways (by unk_18) and against the player's step, inside
-192..192 x -152..152, and once the animation has played its entry to the end (or is stopped)
waits again (unk_1E 1, no animation) while script variable 0 is 0, else ends (as cdstg027's
func_8015E0A8)
================
*/
void func_80158BB8( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_8 == 0 ) {
        D_8015A214 -= D_8015F634->unk_18->unk_410->unk_4;
        D_8015A218 -= D_8015F634->unk_18->unk_410->unk_8;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            rec->unk_0 = &D_80159C10[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1200;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 13;
            rec->unk_0->unk_26 = D_8015A214;
            rec->unk_0->unk_28 = D_8015A218;
            rec->unk_0->unk_2A = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_14 = D_8015F634->rand() & 0x1F;
            rec->unk_1A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_18 != 0 ) {
            rec->unk_0->unk_26 += rec->unk_1A >> 5;
        } else {
            rec->unk_0->unk_26 -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x1F;
        rec->unk_0->unk_28--;
        rec->unk_0->unk_26 -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_28 -= D_8015F634->unk_18->unk_410->unk_8;
        if ( rec->unk_0->unk_26 < -192 ) {
            rec->unk_0->unk_26 = -192;
        }
        if ( rec->unk_0->unk_26 > 192 ) {
            rec->unk_0->unk_26 = 192;
        }
        if ( rec->unk_0->unk_28 < -152 ) {
            rec->unk_0->unk_28 = -152;
        }
        if ( rec->unk_0->unk_28 > 152 ) {
            rec->unk_0->unk_28 = 152;
        }
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        if ( anim->unk_18 == 0x8000 || ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) ) {
            if ( D_8015F634->unk_44->unk_0[0].n == 0 ) {
                rec->unk_1E = 1;
                rec->unk_0 = NULL;
                return;
            }
            rec->unk_4 = 0;
        }
    }
}

/*
================
func_80158EC8

Init handler: takes the first eight free records for handler n, each at (0, -64) with a random
angle unk_1E (0..4095), its number in unk_18, unk_14 and unk_16 cleared, and its own animation
record (resource 400, entry 13) there
================
*/
void func_80158EC8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80159810;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            rec->unk_C = -64;
            rec->unk_1E = D_8015F634->rand() & 0xFFF;
            rec->unk_18 = count;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->unk_0 = &D_80159C10[i];
            rec->unk_0->unk_16 = 0x1200;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 13;
            rec->unk_0->unk_26 = rec->unk_8;
            rec->unk_0->unk_28 = rec->unk_C;
            count++;
            rec->unk_0->unk_2A = 0;
            rec->unk_0->unk_1D = 1;
        }
    }
}

/*
================
func_80159000

Update handler of func_80158EC8's records: unless main's flags 0xE0000004, the animation moves
out from its record's place along the angle unk_1E (the offsets unk_14, unk_16 grow by cos and
sin / 2048), and the record ends once the animation has played its entry to the end (or is
stopped)
================
*/
void func_80159000( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_14 += D_8015F634->rcos( rec->unk_1E ) / 2048;
    rec->unk_16 += D_8015F634->rsin( rec->unk_1E ) / 2048;
    rec->unk_0->unk_26 = rec->unk_14 + rec->unk_8;
    rec->unk_0->unk_28 = rec->unk_16 + rec->unk_C;
    anim = rec->unk_0;
    entry = &anim->unk_0[anim->unk_14];
    if ( anim->unk_18 == 0x8000 || ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015911C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_8015911C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80159810;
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
func_80159164
================
*/
void func_80159164( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_8015917C

Gives the first free record handler 7, with unk_10 cleared and its own animation record
(resource 400, mode 2, entry 21) at pos, 16 up (as cdstg083's func_80154038). guess: pos is an
SVECTOR (8 bytes by value, x and y read); func_80159394 passes an animation's +0x26..+0x2D
================
*/
void func_8015917C( SVECTOR pos )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80159810;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = 7;
            rec->unk_10 = 0;
            rec->unk_0 = &D_80159C10[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 2;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 21;
            rec->unk_0->unk_26 = pos.vx;
            rec->unk_0->unk_28 = pos.vy - 16;
            rec->unk_0->unk_2A = 0;
            return;
        }
    }
}

/*
================
func_80159240

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80159240( unk800D2D38_t *rec )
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
func_80159290

Update handler: ends the record after 41 frames
================
*/
void func_80159290( unk800D2D38_t *rec )
{
    if ( ++rec->unk_10 > 40 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_801592B8

Init handler: gives the first three free records handler n, with unk_8 cleared, their unk_10
from D_801597A0, and their own animation record (resource 400, entry 20) at x D_80159798 (from
the left edge) and y -152 (as cdstg074's func_80155BD8)
================
*/
void func_801592B8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80159810;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = D_801597A0[count];
            rec->unk_8 = 0;
            rec->unk_0 = &D_80159C10[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 3;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 20;
            rec->unk_0->unk_26 = D_80159798[count] - 160;
            rec->unk_0->unk_28 = -152;
            rec->unk_0->unk_2A = 0;
            count++;
        }
    }
}


INCLUDE_ASM("asm/cdstg041/nonmatchings/9290", func_80159394);

#ifdef NON_MATCHING
/*
================
func_80159394

Update handler: while the delay unk_10 runs, counts it down (main's unk_60 0x1040003 at its
end); then the animation sinks 4 a frame, every 6th frame func_8015917C starts a splash at its
position, and the record ends below y 152

Parked: byte-exact (2026-12-01) only through the cast below. Retail passes the animation's
+0x26..+0x2D by value (lhu of all four halfwords, packed into a0 / a1): an SVECTOR member of
unkActorAnim_t at +0x26 (header request; unk_26 / unk_28 / unk_2A / unk_2C today)
================
*/
void func_80159394( unk800D2D38_t *rec )
{
    if ( rec->unk_10 != 0 ) {
        if ( --rec->unk_10 == 0 ) {
            D_8015F634->unk_60 = 0x1040003;
        }
        return;
    }
    rec->unk_0->unk_28 += 4;
    if ( rec->unk_8 % 6 == 0 ) {
        func_8015917C( *(SVECTOR *)&rec->unk_0->unk_26 );
    }
    rec->unk_8++;
    if ( rec->unk_0->unk_28 > 152 ) {
        rec->unk_4 = 0;
    }
}
#endif

// the handlers main runs, by script argument
unkStageHandler_t D_801597A8[7] = {
    { func_801583E8, func_80158518 },
    { func_801587F4, func_80158914 },
    { func_80158A8C, func_80158BB8 },
    { func_80158EC8, func_80159000 },
    { func_8015911C, func_80159164 },
    { func_801592B8, func_80159394 },
    { NULL, func_80159290 },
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
        D_801597A8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801597A8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F040);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F088);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F08C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F22C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F230);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F234);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F328);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F32C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F460);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014F464);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014FCE8);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_8014FCEC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E64);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E68);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E6C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151E70);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151ECC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151ED0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F0C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F1C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F28);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F34);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F58);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F7C);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151F90);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FA4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FB8);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FC4);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FD0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FDC);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80151FF0);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152004);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152008);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152020);

INCLUDE_RODATA("asm/cdstg041/nonmatchings/9290", D_80152024);
