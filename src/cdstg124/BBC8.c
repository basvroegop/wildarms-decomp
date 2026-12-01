// BBC8.c -- BIN\CDSTG.BIN entry 124, the program of map 124; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg124/BBC8.h"

/*
================
func_8015ABC8

Starts the record's animation (resource 403, entry 18) at radius 64..127 and a random angle,
with the given speed in unk_14
================
*/
void func_8015ABC8( unk800D2D38_t *rec, s32 speed )
{
    rec->unk_8 = ( D_8015F634->rand() & 0x3F ) + 64;
    rec->unk_1A = 0;
    rec->unk_14 = speed;
    rec->unk_10 = D_8015F634->rand() % 4096;
    rec->unk_0->unk_16 = 0x1000;
    rec->unk_0->unk_1D = 1;
    rec->unk_0->unk_10 = 403;
    rec->unk_0->unk_14 = 18;
    rec->unk_0->unk_26.vz = 0;
}

/*
================
func_8015AC94

Init handler: takes the first free record for handler n, with its own animation record, and
starts it (func_8015ABC8, speed 16)
================
*/
void func_8015AC94( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015BE58;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_8015C258[i];
            func_8015ABC8( rec, 16 );
            return;
        }
    }
}

/*
================
func_8015AD04

Update handler of func_80158A94's record: the animation falls in towards the point 64 above the
screen's centre, faster each frame (unk_14, up to 64), and starts again once within 8 (or the
record ends, when unk_4 is negative)
================
*/
void func_8015AD04( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_0->unk_26.vx = D_8015F634->rcos( rec->unk_10 ) * rec->unk_8 / 4096;
    rec->unk_0->unk_26.vy = D_8015F634->rsin( rec->unk_10 ) * rec->unk_8 / 4096 - 64;
    if ( rec->unk_14 < 64 ) {
        rec->unk_14++;
    }
    rec->unk_1A += rec->unk_14;
    rec->unk_8 -= rec->unk_1A >> 4;
    rec->unk_1A &= 0xF;
    if ( rec->unk_8 < 9 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        func_8015ABC8( rec, 64 );
    }
}

/*
================
func_8015AE44

Starts the record's animation (resource 403, entry 18) at radius 0..31 and a random angle, with
the given speed plus 0..31 in unk_14
================
*/
void func_8015AE44( unk800D2D38_t *rec, s32 speed )
{
    rec->unk_8 = D_8015F634->rand() & 0x1F;
    rec->unk_1A = 0;
    rec->unk_14 = speed + ( D_8015F634->rand() & 0x1F );
    rec->unk_10 = D_8015F634->rand() % 4096;
    rec->unk_0->unk_16 = 0x1000;
    rec->unk_0->unk_1D = 1;
    rec->unk_0->unk_10 = 403;
    rec->unk_0->unk_14 = 18;
    rec->unk_0->unk_26.vz = 0;
}

/*
================
func_8015AF2C

Init handler: takes the first free record for handler n, with its own animation record, and
starts it (func_8015AE44, speed 16)
================
*/
void func_8015AF2C( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015BE58;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_8015C258[i];
            func_8015AE44( rec, 16 );
            return;
        }
    }
}

/*
================
func_8015AF9C

Update handler of func_8015AF2C's record: the animation flies out from the point 72 above the
screen's centre, faster each frame (unk_14, up to 64), and starts again once at radius 192 (or
the record ends, when unk_4 is negative)
================
*/
void func_8015AF9C( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_0->unk_26.vx = D_8015F634->rcos( rec->unk_10 ) * rec->unk_8 / 4096;
    rec->unk_0->unk_26.vy = D_8015F634->rsin( rec->unk_10 ) * rec->unk_8 / 4096 - 72;
    if ( rec->unk_14 < 64 ) {
        rec->unk_14++;
    }
    rec->unk_1A += rec->unk_14;
    rec->unk_8 += rec->unk_1A >> 4;
    rec->unk_1A &= 0xF;
    if ( rec->unk_8 >= 192 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        func_8015AE44( rec, 64 );
    }
}

/*
================
func_8015B0DC

Init handler: starts up to 8 free records with handler n, each with its own animation record
(resource 400, entry 25) at a random point above the top of the screen and a random fall speed
of 32..63 in unk_16
================
*/
void func_8015B0DC( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015BE58;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1C = 0;
            count++;
            rec->unk_16 = ( D_8015F634->rand() & 0x1F ) + 32;
            rec->unk_0 = &D_8015C258[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 25;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 160;
            rec->unk_0->unk_26.vy = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015B264

Update handler: lets the record's animation fall by unk_16 (in 16ths) against the player's
step, and starts it again at a random point above the top once it is past the
bottom (or ends the record, when unk_4 is negative)
================
*/
void func_8015B264( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_1C -= D_8015F634->unk_18->unk_410->unk_8;
    rec->unk_1C += rec->unk_16;
    rec->unk_0->unk_26.vy += rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    if ( rec->unk_0->unk_26.vy > 120 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 160;
        rec->unk_0->unk_26.vy = -136;
    }
}

/*
================
func_8015B378

Init handler: starts up to 8 free records with handler n: the slot in unk_10 and unk_1C, the
count in unk_8, a random direction (0 or 1) in unk_18 and a delay of 1, 5, 9, ... in unk_1E
================
*/
void func_8015B378( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015BE58;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_16 = 0;
            rec->unk_1E = count * 4 + 1;
            rec->unk_10 = i;
            rec->unk_1C = i;
            rec->unk_18 = D_8015F634->rand() & 1;
            rec->unk_0 = NULL;
            rec->unk_8 = count;
            count++;
        }
    }
}

/*
================
func_8015B44C

Update handler of func_8015B378's records: after the delay unk_1E, takes animation record
unk_1C (resource 602, entry 3) at a random place on the screen, with a random speed in unk_14;
then drifts it up and sideways (by unk_18), and waits again (unk_1E 1, no animation) once the
animation has played its entry to the end
================
*/
void func_8015B44C( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            rec->unk_0 = &D_8015C258[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_10 = 602;
            rec->unk_0->unk_14 = 3;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 160;
            rec->unk_0->unk_26.vy = D_8015F634->rand() % 240 - 120;
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_14 = D_8015F634->rand() & 0x1F;
            rec->unk_1A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_18 != 0 ) {
            rec->unk_0->unk_26.vx += rec->unk_1A >> 5;
        } else {
            rec->unk_0->unk_26.vx -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x1F;
        rec->unk_0->unk_26.vy--;
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        if ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) {
            rec->unk_16 = 0;
            rec->unk_1E = 1;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015B688

Init handler: starts up to 4 free records with handler n: unk_18 from the script variable
D_8010DFB8.unk_68, the slot in unk_1C and a delay of 1, 17, 33, 49 in unk_1E
================
*/
void func_8015B688( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015BE58;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 4 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_18 = D_8015F634->unk_44->unk_68;
            rec->unk_1E = count * 16 + 1;
            count++;
            rec->unk_16 = 0;
            rec->unk_1C = i;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015B70C

Update handler of func_8015B688's records: after the delay unk_1E, takes animation record
unk_1C (resource 400, entry 23) near the place D_8015BDD8 / D_8015BDE8 of index unk_18, with a
random speed in unk_14; then drifts it up and away from the place sideways. Once the animation
is stopped or has played its entry to the end it waits again (unk_1E 1, no animation), or ends
the record after 300 frames (unk_16)
================
*/
void func_8015B70C( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 place;

    place = rec->unk_18;
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            rec->unk_0 = &D_8015C258[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 23;
            rec->unk_0->unk_26.vx = D_8015BDD8[place] + ( D_8015F634->rand() & 0xF ) - 7;
            rec->unk_0->unk_26.vy = D_8015BDE8[place] - ( D_8015F634->rand() & 0xF );
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_14 = D_8015F634->rand() & 0xF;
            rec->unk_1A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_0->unk_26.vx >= D_8015BDD8[place] ) {
            rec->unk_0->unk_26.vx += rec->unk_1A >> 5;
        } else {
            rec->unk_0->unk_26.vx -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x1F;
        rec->unk_0->unk_26.vy--;
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        rec->unk_16++;
        if ( anim->unk_18 == 0x8000
             || ( rec->unk_0->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) ) {
            if ( rec->unk_16 >= 300 ) {
                rec->unk_4 = 0;
            } else {
                rec->unk_1E = 1;
                rec->unk_0 = NULL;
            }
        }
    }
}

/*
================
func_8015B958

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_8015B958( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015BE58;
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
func_8015B9A4
================
*/
void func_8015B9A4( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 == ( ( rec->unk_10 / 30 ) * 0x1E ) ) {
        D_8015F634->unk_60 = 0x01000009;
    }
    rec->unk_10 += 1;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015BDF8[6] = {
    { func_8015AC94, func_8015AD04 },
    { func_8015AF2C, func_8015AF9C },
    { func_8015B0DC, func_8015B264 },
    { func_8015B378, func_8015B44C },
    { func_8015B688, func_8015B70C },
    { func_8015B958, func_8015B9A4 },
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
        D_8015BDF8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BDF8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015BACC

Every actor of the kind in script variable 18: 64 further in z
================
*/
void func_8015BACC( void )
{
    UnkActor_8003ADE8 *actor;
    s32 i;

    actor = D_8015F634->unk_2C;
    for ( i = 0; i < D_8015F634->unk_28; i++, actor++ ) {
        if ( actor->unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            D_8015F634->unk_2C[i].unk_3C.unk_8 += 64;
        }
    }
}

/*
================
func_8015BB58
================
*/
void func_8015BB58( void )
{
    D_8015F634->unk_60 = 0x8004000E;
}

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F040);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F088);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F450);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F454);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F588);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F58C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014FC28);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014FC2C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014FCE8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526F0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526F4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526F8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526FC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_80152778);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015277C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801527CC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015281C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015282C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015283C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015284C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528B8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528D4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528F0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528F4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_80152910);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_80152914);
