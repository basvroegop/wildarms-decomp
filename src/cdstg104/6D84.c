// 6D84.c -- BIN\CDSTG.BIN entry 104, the program of map 104; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg104/6D84.h"

/*
================
func_80155D84

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80155D84( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80156AF8;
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
func_80155DD0

Update handler (a record turned off is freed): every 16 frames (unk_10) the first free record
becomes handler 2, at a random angle from 256..1023 200 out from the screen's middle, in 16ths
(unk_8, unk_C), with its own animation record (resource 401, entry 0) there, and a step (unk_14,
unk_16) of 32, 64 or 96 / 4096 along a random angle from 320..831
================
*/
void func_80155DD0( unk800D2D38_t *src )
{
    unk800D2D38_t   *rec;
    s32             i;
    s32             angle;
    s32             speed;

    if ( src->unk_4 < 0 ) {
        src->unk_4 = 0;
        return;
    }
    if ( !( src->unk_10 & 0xF ) ) {
        rec = D_80156AF8;
        for ( i = 0; i < 32; i++, rec++ ) {
            if ( rec->unk_4 == 0 ) {
                rec->unk_4 = 2;
                angle = D_8015F634->rand() % 768 + 256;
                rec->unk_8 = ( D_8015F634->unk_1C[0]->unk_C + 160 -
                               D_8015F634->rsin( angle ) * 200 / 4096 ) * 16;
                rec->unk_C = ( D_8015F634->unk_1C[0]->unk_10 + 160 +
                               D_8015F634->rcos( angle ) * 200 / 4096 ) * 16;
                rec->unk_0 = &D_80156EF8[i];
                rec->unk_0->unk_16 = 0x1000;
                rec->unk_0->unk_1D = 0;
                rec->unk_0->unk_10 = 401;
                rec->unk_0->unk_14 = 0;
                rec->unk_0->unk_26.vx = rec->unk_8 / 16 - D_8015F634->unk_1C[0]->unk_C - 160;
                rec->unk_0->unk_26.vy = rec->unk_C / 16 - D_8015F634->unk_1C[0]->unk_10 - 120;
                rec->unk_0->unk_26.vz = 0;
                angle = D_8015F634->rand() % 512 + 320;
                speed = ( D_8015F634->rand() % 3 + 1 ) * 32;
                rec->unk_14 = speed * D_8015F634->rsin( angle ) / 4096;
                rec->unk_16 = speed * D_8015F634->rcos( angle ) / 4096;
                break;
            }
        }
    }
    src->unk_10++;
}

/*
================
func_80156118

Update handler: the record's place (unk_8, unk_C, in 16ths) moves by its step (unk_14 right,
unk_16 up) and its animation follows it on the screen; the record ends past x 180
================
*/
void func_80156118( unk800D2D38_t *rec )
{
    rec->unk_8 += rec->unk_14;
    rec->unk_C -= rec->unk_16;
    rec->unk_0->unk_26.vx = rec->unk_8 / 16 - D_8015F634->unk_1C[0]->unk_C - 160;
    rec->unk_0->unk_26.vy = rec->unk_C / 16 - D_8015F634->unk_1C[0]->unk_10 - 120;
    if ( rec->unk_0->unk_26.vx >= 180 ) {
        rec->unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_801561C8);

#ifdef NON_MATCHING
/*
================
func_801561C8

Init handler: takes the first three free records for handler n (unk_10 cleared), placed k / 1..3
of the way along a line at angle 0x400, 48 long, from (196, 824) (in 16ths, unk_8 and unk_C), with
a step (unk_14, unk_16) of 1 / 16 of the way back, and each its own animation record (resource
401, mode 1, entry k, black) there. Both offsets use rsin (rcos for z may have been meant)

Parked, 7 words off: count * 48 * rsin( 0x400 ) gives retail's grouping (GCC 2.7 reassociates
it to count * ( rsin * 48 ): shifts, then the mult). Left: retail increments the count after the
first rsin call (and keeps 0x400 in the call's delay slot); count++ as a statement before the
line stays before the call; ++count inside the expression goes after it, but then sched2 puts it
in the call's delay slot and 0x400 into the branch before
================
*/
void func_801561C8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80156AF8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = 0;
            count++;
            rec->unk_8 = ( 196 - count * 48 * D_8015F634->rsin( 0x400 ) / 4096 ) * 16;
            rec->unk_C = ( count * 48 * D_8015F634->rsin( 0x400 ) / 4096 + 824 ) * 16;
            rec->unk_14 = ( 196 - rec->unk_8 / 16 ) / 16;
            rec->unk_16 = ( 824 - rec->unk_C / 16 ) / 16;
            rec->unk_0 = &D_80156EF8[i];
            rec->unk_0->unk_16 = 0x1008;
            rec->unk_0->unk_1E = 0;
            rec->unk_0->unk_1F = 0;
            rec->unk_0->unk_20 = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 401;
            rec->unk_0->unk_14 = count;
            rec->unk_0->unk_26.vx = rec->unk_8 / 16 - D_8015F634->unk_1C[0]->unk_C - 160;
            rec->unk_0->unk_26.vy = rec->unk_C / 16 - D_8015F634->unk_1C[0]->unk_10 - 120;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}
#endif

/*
================
func_80156434

Update handler of func_801561C8's records: unless main's flags 0xE0000004, and while script
variable 0 is set, the animation sits at the record's place; for 256 frames (unk_10) it brightens
by 2 a frame up to 32 and the place moves by the step (unk_14, unk_16), then it darkens by 4 a
frame down to 0
================
*/
void func_80156434( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( D_8015F634->unk_44->unk_0[0].n == 0 ) {
        return;
    }
    rec->unk_0->unk_26.vx = rec->unk_8 / 16 - D_8015F634->unk_1C[0]->unk_C - 160;
    rec->unk_0->unk_26.vy = rec->unk_C / 16 - D_8015F634->unk_1C[0]->unk_10 - 120;
    if ( rec->unk_10 < 256 ) {
        if ( rec->unk_0->unk_1E < 32 ) {
            rec->unk_0->unk_1E += 2;
            rec->unk_0->unk_1F += 2;
            rec->unk_0->unk_20 += 2;
        }
        rec->unk_8 += rec->unk_14;
        rec->unk_C += rec->unk_16;
    } else if ( rec->unk_0->unk_1E != 0 ) {
        rec->unk_0->unk_1E -= 4;
        rec->unk_0->unk_1F -= 4;
        rec->unk_0->unk_20 -= 4;
    }
    rec->unk_10++;
}

/*
================
func_801565B8

Init handler: takes the first free record for handler n, without an animation and with its
brightness unk_10 cleared, and sets up both buffers' sprite (72 x 24, black, semi-transparent)
and its draw mode (dithered, drawing to the display area allowed; as cdstg077's func_80153644)
================
*/
void func_801565B8( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80156AF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80157518[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 48, 497 );
                setUV0( sprt, 40, 0 );
                setWH( sprt, 72, 24 );
                setRGB0( sprt, 0, 0, 0 );
                setStgDrawMode( &D_80157500[buf], 1, 1, getTPage( 0, 2, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
func_80156688

Update handler of func_801565B8's record: unless main's flags 0x40000000, the buffer's sprite at
(216, 184) from the view's origin, at grey unk_10, and its draw mode into entry 1 of the fifth
ordering table; the grey goes up by one a frame to 128 (as cdstg077's func_80153718)
================
*/
void func_80156688( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    ot = &arg->unk_0[4][1];
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    sprt = &D_80157518[buf];
    setXY0( sprt, x + 216, y + 184 );
    setRGB0( sprt, rec->unk_10, rec->unk_10, rec->unk_10 );
    addPrim( ot, sprt );
    addPrim( ot, &D_80157500[buf] );
    if ( rec->unk_10 < 128 ) {
        rec->unk_10++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80156AA8[4] = {
    { func_80155D84, func_80155DD0 },
    { NULL, func_80156118 },
    { func_801561C8, func_80156434 },
    { func_801565B8, func_80156688 },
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
        D_80156AA8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156AA8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F040);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F088);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F210);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F26C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F270);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A44);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A48);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A4C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A50);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A54);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A58);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A6C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A70);
