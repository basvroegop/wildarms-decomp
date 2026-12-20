// D62C.c -- BIN\CDSTG.BIN entry 19, the program of map 19; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg019/D62C.h"

/*
================
func_8015C62C
================
*/
void func_8015C62C( void )
{
    if ( D_8015F634->unk_18->unk_434[0] == 3 ) {
        D_8015F634->unk_18->unk_434[0] = 20;
    }
    if ( D_8015F634->unk_18->unk_434[1] == 3 ) {
        D_8015F634->unk_18->unk_434[1] = 20;
    }
}

/*
================
func_8015C684

Every free record becomes handler 4, not running (unk_18 0), with animation record i
(resource 403, entry 12) in the middle of the screen (as cdstg003's func_8015C0B0)
================
*/
void func_8015C684( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015D920;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = 4;
            rec->unk_18 = 0;
            rec->unk_0 = &D_8015DD20[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 12;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 240;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015C73C

Init handler (as cdstg003's func_8015C168, the animation start written out): takes the first
two free records for handler n at the party leader's place (unk_14, unk_16), each with its own
angle (0 and 0x800, unk_18), unk_1C 5 + its number, unk_1E and unk_8 cleared, and animation
record i (resource 403, entry 6) 24 out from the place along the angle; then the free records
become risers (func_8015C684)
================
*/
void func_8015C73C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             angle;
    s32             i;

    rec = D_8015D920;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            angle = count * 0x800;
            rec->unk_4 = n;
            rec->unk_14 = D_8015F634->unk_18->unk_408->body.x;
            rec->unk_16 = D_8015F634->unk_18->unk_408->body.z;
            rec->unk_1C = count + 5;
            rec->unk_1E = 0;
            rec->unk_18 = angle;
            rec->unk_8 = 0;
            rec->unk_0 = &D_8015DD20[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 6;
            rec->unk_0->unk_26.vx = rec->unk_14 - D_8015F634->unk_1C[0]->scrollX - 160 +
                                 D_8015F634->rcos( angle ) * 24 / 4096;
            rec->unk_0->unk_26.vy = rec->unk_16 - D_8015F634->unk_1C[0]->scrollY - 120 +
                                 D_8015F634->rsin( angle ) * 24 / 4096;
            rec->unk_0->unk_26.vz = 0;
            count++;
        }
    }
    func_8015C684();
}

/*
================
func_8015C938

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015C938( unk800D2D38_t *rec )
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
func_8015C988

Starts the first record of handler 4 that is not running (unk_18 0) at the place of src's
animation, in map coordinates (layer record 0's offsets and the half screen added): its
animation from the start, unk_18 1, and unk_1E 1 when rise is set (func_8015D000 then moves
it down by 2 a frame)
================
*/
void func_8015C988( unk800D2D38_t *src, s16 rise )
{
    fldLayer_t      *layer;
    unk800D2D38_t   *rec;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    rec = D_8015D920;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 4 && rec->unk_18 == 0 ) {
            rec->unk_14 = src->unk_0->unk_26.vx + layer->scrollX + 160;
            rec->unk_16 = src->unk_0->unk_26.vy + layer->scrollY + 120;
            rec->unk_0->unk_1A = -1;
            rec->unk_0->unk_18 = 0;
            rec->unk_18 = 1;
            rec->unk_1E = 0;
            if ( rise ) {
                rec->unk_1E = 1;
            }
            return;
        }
    }
}

/*
================
func_8015CA58

Update handler of func_8015C73C's records (as cdstg003's func_8015C438, with two flying states
less): unless main's flags 0xE0000004, state 0 waits for func_8015C938 and starts the animation
(entry 5); state 1 circles the place (unk_14, unk_16) 24 out, the angle unk_18 going down 0x40 a
frame, until unk_1C turns are done; then state 2 flies off in a straight line from the place, in
16ths, for 64 frames (the record is freed then). Every 4th frame of a running record
func_8015C988 starts a riser from it
================
*/
void func_8015CA58( unk800D2D38_t *rec )
{
    fldLayer_t      *layer;
    s32             angle;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    switch ( rec->unk_1E ) {
    case 0:
        if ( func_8015C938( rec ) ) {
            rec->unk_1E = 1;
            rec->unk_0->unk_1A = -1;
            rec->unk_0->unk_18 = 0;
            rec->unk_0->unk_14 = 5;
        }
        break;
    case 1:
        angle = rec->unk_18;
        rec->unk_0->unk_26.vx =
            rec->unk_14 - layer->scrollX - 160 + D_8015F634->rcos( angle ) * 24 / 4096;
        rec->unk_0->unk_26.vy =
            rec->unk_16 - layer->scrollY - 120 + D_8015F634->rsin( angle ) * 24 / 4096;
        rec->unk_18 = ( rec->unk_18 - 64 ) & 0xFFF;
        if ( rec->unk_18 == 0 && --rec->unk_1C == 0 ) {
            rec->unk_1E = 2;
            rec->unk_18 = 64;
            rec->unk_14 = ( rec->unk_14 + 24 ) * 16;
            rec->unk_16 *= 16;
            rec->unk_1A = ( 0x3000 - rec->unk_14 ) / 64;
            rec->unk_1C = ( 0x700 - rec->unk_16 ) / 64;
        }
        break;
    case 2:
        rec->unk_14 += rec->unk_1A;
        rec->unk_16 += rec->unk_1C;
        rec->unk_0->unk_26.vx = rec->unk_14 / 16 - layer->scrollX - 160;
        rec->unk_0->unk_26.vy = rec->unk_16 / 16 - layer->scrollY - 120;
        if ( --rec->unk_18 == 0 ) {
            rec->unk_4 = 0;
        }
        break;
    }
    if ( !( ++rec->unk_8 & 3 ) && rec->unk_1E != 0 ) {
        func_8015C988( rec, 0 );
    }
}

/*
================
func_8015CD24

Init handler (as cdstg003's func_8015C704, at a fixed place and with the animation start written
out): takes the first two free records for handler n at the place (0x230, 0x2E6) (unk_14,
unk_16), with delays of 20 and 30 frames (unk_18) and animation record i (resource 403, mode 1,
entry 7) at a random spot by the place on the screen (x 0..31, y 0..47 past it)
================
*/
void func_8015CD24( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015D920;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = 0x230;
            rec->unk_16 = 0x2E6;
            rec->unk_18 = count * 10 + 20;
            rec->unk_0 = &D_8015DD20[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 7;
            count++;
            rec->unk_0->unk_26.vx = rec->unk_14 + ( D_8015F634->rand() & 0x1F ) -
                                 D_8015F634->unk_1C[0]->scrollX - 176;
            rec->unk_0->unk_26.vy = rec->unk_16 + D_8015F634->rand() % 48 -
                                 D_8015F634->unk_1C[0]->scrollY - 144;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015CECC

Update handler: unless main's flags 0xE0000004, every 20 frames (unk_18) the animation starts
again at a new random spot by the record's place (unk_14, unk_16). A record with a negative id
ends (as cdstg003's func_8015C884)
================
*/
void func_8015CECC( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( --rec->unk_18 != 0 ) {
        return;
    }
    rec->unk_18 = 20;
    rec->unk_0->unk_1A = -1;
    rec->unk_0->unk_18 = 0;
    rec->unk_0->unk_26.vx =
        rec->unk_14 + ( D_8015F634->rand() & 0x1F ) - D_8015F634->unk_1C[0]->scrollX - 176;
    rec->unk_0->unk_26.vy =
        rec->unk_16 + D_8015F634->rand() % 48 - D_8015F634->unk_1C[0]->scrollY - 144;
}

/*
================
func_8015D000

Update handler of the records func_8015C988 starts: unless main's flags 0xE0000004, while
running (unk_18) the animation is drawn at the record's place (unk_14, unk_16) less layer record
0's offsets and the half screen, moving down by 2 a frame when unk_1E is 1, until it has played
(func_8015C938). A record with a negative id ends
================
*/
void func_8015D000( unk800D2D38_t *rec )
{
    fldLayer_t      *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_18 == 0 ) {
        return;
    }
    if ( func_8015C938( rec ) ) {
        rec->unk_18 = 0;
        return;
    }
    rec->unk_0->unk_26.vx = rec->unk_14 - layer->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_16 - layer->scrollY - 120;
    if ( rec->unk_1E == 1 ) {
        rec->unk_16 += 2;
    }
}

/*
================
func_8015D0E8

Init handler: takes the first free record for handler n, with unk_8 and unk_10 cleared (for
handler 6 also the place unk_14, unk_16 at 0x6E40, 0x2E40 and unk_1A, unk_1C cleared), with
animation record i (resource 403, entry 5) in the middle of the screen; then the free records
become handler 4 (func_8015C684)
================
*/
void func_8015D0E8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015D920;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            rec->unk_10 = 0;
            if ( n == 6 ) {
                rec->unk_14 = 0x6E40;
                rec->unk_16 = 0x2E40;
                rec->unk_1A = 0;
                rec->unk_1C = 0;
            }
            rec->unk_0 = &D_8015DD20[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 5;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 240;
            rec->unk_0->unk_26.vz = 0;
            break;
        }
    }
    func_8015C684();
}

/*
================
func_8015D1CC

Sets the record's step (unk_14, unk_16) to 1/32 along angle, in 16ths, and its start (unk_1A,
unk_1C) to (x, y), in 16ths
================
*/
void func_8015D1CC( unk800D2D38_t *rec, s16 angle, s16 x, s16 y )
{
    rec->unk_14 = D_8015F634->rcos( angle ) / 512 * 16;
    rec->unk_16 = D_8015F634->rsin( angle ) / 512 * 16;
    rec->unk_1A = x * 16;
    rec->unk_1C = y * 16;
}

/*
================
func_8015D290

Update handler (handler 4): unless main's flags 0xE0000004, a record turned off (unk_4 < 0) is
freed; at frames 0, 120, 200, 280, 370 and 470 (unk_10) it starts a new straight line
(func_8015D1CC); every frame it moves along the line, the animation at the position, and every
3rd frame func_8015C988 starts a riser from it. Off the screen (x past 180, y past 140) it stops
================
*/
void func_8015D290( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    switch ( rec->unk_10 ) {
    case 0:
        func_8015D1CC( rec, 0, -180, 32 );
        break;
    case 120:
        func_8015D1CC( rec, 0x800, 180, -32 );
        break;
    case 200:
        func_8015D1CC( rec, 0x2BC, -110, -140 );
        break;
    case 280:
        func_8015D1CC( rec, 0xE42, -80, 140 );
        break;
    case 370:
        func_8015D1CC( rec, 0x708, 180, -88 );
        break;
    case 470:
        func_8015D1CC( rec, 0xC00, 32, 140 );
        break;
    }
    rec->unk_1A += rec->unk_14;
    rec->unk_10++;
    rec->unk_1C += rec->unk_16;
    rec->unk_0->unk_26.vx = rec->unk_1A / 16;
    rec->unk_0->unk_26.vy = rec->unk_1C / 16;
    if ( ++rec->unk_8 % 3 == 0 ) {
        func_8015C988( rec, 0 );
    }
    if ( rec->unk_0->unk_26.vx < -180 || rec->unk_0->unk_26.vx > 180 ||
         rec->unk_0->unk_26.vy < -140 || rec->unk_0->unk_26.vy > 140 ) {
        rec->unk_14 = 0;
        rec->unk_16 = 0;
    }
}

/*
================
func_8015D49C

Update handler (handler 5): unless main's flags 0xE0000004, a record turned off (unk_4 < 0) is
freed; else its animation sits at the place (unk_14, unk_16) less the offset (unk_1A, unk_1C),
in 16ths, on the screen, the y offset growing by 4 a frame, and every 7th frame func_8015C988
starts a rising riser from it
================
*/
void func_8015D49C( unk800D2D38_t *rec )
{
    fldLayer_t      *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_0->unk_26.vx = ( rec->unk_14 - rec->unk_1A ) / 16 - layer->scrollX - 160;
    rec->unk_0->unk_26.vy = ( rec->unk_16 - rec->unk_1C ) / 16 - layer->scrollY - 120;
    rec->unk_1C += 4;
    if ( ++rec->unk_8 % 7 == 0 ) {
        func_8015C988( rec, 1 );
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015D8BC[6] = {
    { NULL, NULL },
    { func_8015C73C, func_8015CA58 },
    { func_8015CD24, func_8015CECC },
    // an update handler in the init slot as well: main would run it with argc as its record
    { (void (*)( s32 n ))func_8015D000, func_8015D000 },
    { func_8015D0E8, func_8015D290 },
    { func_8015D0E8, func_8015D49C },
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
        D_8015D8BC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015D8BC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F040);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F088);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F22C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F230);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F248);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F24C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F580);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F584);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F6B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F6BC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80150364);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80150368);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801504D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540CC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154128);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015412C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154168);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154174);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154180);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015418C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015419C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541EC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541F0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154208);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015420C);
