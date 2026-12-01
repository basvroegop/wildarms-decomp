// 3D48.c -- BIN\CDSTG.BIN entry 92, the program of map 92; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg092/3D48.h"

/*
================
func_80152D48

Init handler: starts up to 10 free records with handler n, each with a random speed of 16..47
in unk_16, a random height of 120..247 (in 16ths, unk_C) and its own animation record (resource
400, entry script variable 0) at a random x and that height (as cdstg048's func_80158EDC)
================
*/
void func_80152D48( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_80153DA8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 10 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_16 = D_8015F634->rand() % 32 + 16;
            rec->unk_C = ( ( D_8015F634->rand() & 0x7F ) + 120 ) * 16;
            rec->unk_0 = &D_801541A8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = D_8015F634->unk_44->unk_0[0].n;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 240 - 120;
            rec->unk_0->unk_26.vy = rec->unk_C / 16;
            count++;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80152F08

Update handler of func_80152D48's records: unless main's flags 0xE0000004, the animation falls
by unk_16 a frame (in 16ths); once it is past the bottom it starts again at the top (y 104) at a
random x, or the record ends if it is turned off
================
*/
void func_80152F08( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_C -= rec->unk_16;
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    anim = rec->unk_0;
    if ( anim->unk_26.vy < -120 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        anim->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
        rec->unk_0->unk_26.vx = D_8015F634->rand() % 240 - 120;
        rec->unk_C = 0x680;
        rec->unk_0->unk_26.vy = 104;
    }
}

/*
================
func_80153018

Init handler: starts up to 10 free records with handler n, at height 0x780 (in 16ths), the first
at once and each next one 128 frames after the one before (+32; delay unk_10), with its own
animation record (resource 400, entry 15 for the first, 16 for the others) at x 0
================
*/
void func_80153018( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_80153DA8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 10 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_C = 0x780;
            if ( count != 0 ) {
                rec->unk_10 = count * 128 + 32;
            } else {
                rec->unk_10 = 0;
            }
            rec->unk_8 = 0;
            rec->unk_0 = &D_801541A8[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = count == 0 ? 15 : 16;
            rec->unk_0->unk_26.vx = 0;
            rec->unk_0->unk_26.vy = rec->unk_C / 16;
            count++;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80153104

Update handler of func_80153018's records: unless main's flags 0xE0000004, after the delay
unk_10 the animation sinks 1 a frame (16ths in unk_C), wobbling -2, 0, 2, 0 in x by the frame
count unk_8; the record ends below -280, or when it is turned off
================
*/
void func_80153104( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_8++;
    if ( rec->unk_10 != 0 ) {
        rec->unk_10--;
        return;
    }
    rec->unk_C -= 16;
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    switch ( rec->unk_8 % 4 ) {
    case 0:
        rec->unk_0->unk_26.vx = -2;
        break;
    case 1:
    case 3:
        rec->unk_0->unk_26.vx = 0;
        break;
    case 2:
        rec->unk_0->unk_26.vx = 2;
        break;
    }
    if ( rec->unk_0->unk_26.vy < -280 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80153220

Init handler: starts up to 5 free records with handler n, each with a random rise speed of 32..63
in unk_16 and a random depth below the screen (unk_C, in 16ths), and its own animation record
(resource 400, entry 3..6 at random) at a random x and that depth
================
*/
void func_80153220( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_80153DA8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 5 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_16 = D_8015F634->rand() % 32 + 32;
            rec->unk_C = ( -120 - ( D_8015F634->rand() & 0x7F ) ) * 16;
            rec->unk_0 = &D_801541A8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = D_8015F634->rand() % 4 + 3;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 240 - 120;
            rec->unk_0->unk_26.vy = rec->unk_C / 16;
            count++;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80153410

Update handler of func_80153220's records: unless main's flags 0xE0000004, the animation rises
by unk_16 a frame (in 16ths); once it is past the top it starts again at the bottom (y -168)
with a random entry and x, or the record ends if it is turned off
================
*/
void func_80153410( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_C += rec->unk_16;
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    if ( rec->unk_0->unk_26.vy > 120 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_14 = D_8015F634->rand() % 4 + 3;
        rec->unk_0->unk_16 = 0x1000;
        rec->unk_0->unk_26.vx = D_8015F634->rand() % 240 - 120;
        rec->unk_C = -0xA80;
        rec->unk_0->unk_26.vy = -168;
    }
}

/*
================
func_8015355C

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015355C( s32 kind )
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
func_801535B8

Init handler: takes the first free record for handler n, without an animation and with script
variable 0 in unk_10, at the place of the actor of that kind (in 16ths), with a step in the
direction of script variable 1 and of the speed in variable 2 (unk_14 its sine, unk_16 its
cosine part; as cdstg077's func_8015341C)
================
*/
void func_801535B8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = D_80153DA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = D_8015F634->unk_44->unk_0[0].n;
            actor = func_8015355C( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4 << 4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8 << 4;
            dir = D_8015F634->unk_44->unk_0[1].n;
            // RULE-EXCEPTION: R30, retail keeps the speed in the register of the actor index
            // (dead here), the program's generic local, as cdstg077's func_8015341C
            actor = D_8015F634->unk_44->unk_0[2].n;
            rec->unk_14 = actor * D_8015F634->rsin( dir ) / 4096;
            rec->unk_16 = actor * D_8015F634->rcos( dir ) / 4096;
            return;
        }
    }
}

/*
================
func_80153704

Update handler of func_801535B8's record: unless main's flags 0x60000000, puts the actor of the
kind in unk_10 at the record's place and moves the place by its step; once it is past 0x1400 in
z, starts a splash (handler 5, its own animation record: resource 400, entry 9 or 10) at the
place on the screen (and sets main's flags 0x1040004 while script variable 9 is 0), and the
place goes back to 0x700. A record with a negative id ends
================
*/
void func_80153704( unk800D2D38_t *rec )
{
    unk80120280_t   *layer;
    unk800D2D38_t   *spark;
    s32             actor;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    actor = func_8015355C( rec->unk_10 );
    D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C / 16;
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    if ( rec->unk_C > 0x1400 ) {
        spark = D_80153DA8;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                if ( D_8015F634->unk_44->unk_0[9].n == 0 ) {
                    D_8015F634->unk_60 = 0x01040004;
                }
                // R36: looks the actor up again and drops the result, as retail
                func_8015355C( D_8015F634->unk_44->unk_0[0].n );
                spark->unk_10 = 0;
                spark->unk_4 = 5;
                spark->unk_0 = &D_801541A8[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 3;
                spark->unk_0->unk_10 = 400;
                spark->unk_0->unk_14 = ( D_8015F634->rand() & 1 ) + 9;
                spark->unk_0->unk_26.vx = rec->unk_8 / 16 - layer->unk_C - 160;
                spark->unk_0->unk_26.vy = rec->unk_C / 16 - layer->unk_10 - 104;
                spark->unk_0->unk_26.vz = 0;
                break;
            }
        }
        rec->unk_C = 0x700;
    }
}

/*
================
func_80153954

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80153954( unk800D2D38_t *rec )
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
func_801539A4

Update handler: unless main's flags 0xE0000004, the animation moves against the player's step,
and the record ends after 31 frames (unk_10)
================
*/
void func_801539A4( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
    rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
    if ( ++rec->unk_10 >= 31 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80153D4C[5] = {
    { func_80152D48, func_80152F08 },
    { func_80153018, func_80153104 },
    { func_80153220, func_80153410 },
    { func_801535B8, func_80153704 },
    { NULL, func_801539A4 },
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
        D_80153D4C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80153D4C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F040);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F088);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F08C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F20C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F210);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F30C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F310);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8014F32C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_8015049C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504A0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504A4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504A8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504D4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504D8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504DC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504EC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/3D48", D_801504F0);
