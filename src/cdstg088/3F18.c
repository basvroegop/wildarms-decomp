// 3F18.c -- BIN\CDSTG.BIN entry 88, the program of map 88; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg088/3F18.h"

/*
================
func_80152F18

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80152F18( s32 kind )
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
func_80152F74

Init handler: takes the first free record for handler n, without an animation, at the place of
the actor of the kind in script variable 0 (in 16ths), with a step in the direction of script
variable 1 and of the speed in variable 2 (unk_14 its sine, unk_16 its cosine part; cdstg087's
func_801567C4 with the speed)
================
*/
void func_80152F74( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = D_80153A30;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_80152F18( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4 << 4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8 << 4;
            dir = D_8015F634->unk_44->unk_0[1].n;
            // RULE-EXCEPTION: R30, retail keeps the speed in the register of the actor index
            // (dead here), the program's generic local
            actor = D_8015F634->unk_44->unk_0[2].n;
            rec->unk_14 = actor * D_8015F634->rsin( dir ) / 4096;
            rec->unk_16 = actor * D_8015F634->rcos( dir ) / 4096;
            return;
        }
    }
}

/*
================
func_801530AC

Update handler of func_80152F74's record: unless main's flags 0x60000000, puts the actor of the
kind in script variable 0 at the record's place, then moves the place by its step. A record
with a negative id ends
================
*/
void func_801530AC( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    actor = func_80152F18( D_8015F634->unk_44->unk_0[0].n );
    D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C / 16;
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
}

/*
================
func_8015318C

Init handler: takes the first free record for handler n and gives it its own animation record
(resource 401, entry 0) at the place on the screen of the actor of the kind in script variable
0 (layer record 0's offsets, 160 and 104 off; as cdstg057's func_80159D94)
================
*/
void func_8015318C( s32 n )
{
    unk800D2D38_t   *rec;
    fldLayer_t   *layer;
    s32             actor;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    rec = D_80153A30;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            actor = func_80152F18( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_4 = n;
            rec->unk_0 = &D_80153E30[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 401;
            rec->unk_0->unk_14 = 0;
            rec->unk_0->unk_26.vx = D_8015F634->unk_2C[actor].unk_3C.unk_4 - layer->scrollX - 160;
            rec->unk_0->unk_26.vy = D_8015F634->unk_2C[actor].unk_3C.unk_8 - layer->scrollY - 104;
            rec->unk_0->unk_26.vz = 0;
            return;
        }
    }
}

/*
================
func_801532DC

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_801532DC( unk800D2D38_t *rec )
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
func_8015332C

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_8015332C( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_801532DC( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80153380

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared, at the place of the actor of the kind in script variable 0, 8 down in z
================
*/
void func_80153380( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             i;

    rec = D_80153A30;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_80152F18( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8 + 8;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015343C

Update handler of func_80153380's record: every 12 frames (unk_10) takes the first free record
for handler 4 as a spark at a random spot within 8 of the record's place, with its own
animation record (resource 400, entry 43 or 44, mode 1) there on the screen. A record with a negative
id ends
================
*/
void func_8015343C( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 % 12 == 0 ) {
        spark = D_80153A30;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 4;
                spark->unk_8 = rec->unk_8 - ( 8 - D_8015F634->rand() % 16 );
                spark->unk_C = rec->unk_C - ( 8 - D_8015F634->rand() % 16 );
                spark->unk_10 = 0;
                spark->unk_0 = &D_80153E30[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 1;
                spark->unk_0->unk_10 = 400;
                spark->unk_0->unk_14 = ( D_8015F634->rand() & 1 ) + 43;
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
func_80153648

Update handler: unk_C down by one per frame; the animation's offsets are (unk_8, unk_C) less layer
record 0's unk_C / unk_10 and the half screen (160, 120); the record goes off after 40 frames
================
*/
void func_80153648( unk800D2D38_t *rec )
{
    rec->unk_C--;
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 40 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_801539E0[4] = {
    { func_80152F74, func_801530AC },
    { func_8015318C, func_8015332C },
    { func_80153380, func_8015343C },
    { NULL, func_80153648 },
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
        D_801539E0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801539E0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F040);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F088);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F08C);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F20C);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F210);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506A0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506A4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506A8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506AC);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506D0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506D4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506D8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506E8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/3F18", D_801506EC);
