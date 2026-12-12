// B5AC.c -- BIN\CDSTG.BIN entry 35, the program of map 35; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg035/B5AC.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F040);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F088);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F190);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F194);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F198);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F19C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F1A0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F2DC);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F2E0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F8A4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F8A8);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F94C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154078);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015407C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154080);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154084);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154120);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154124);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154148);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015415C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154190);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541B0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541B4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541CC);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541D0);

/*
================
func_8015A5AC

Init handler: starts up to 8 free records with handler n, each with its own animation record
(resource 402, entry 7..9 at random) at a random point above the top of the screen and a random
fall speed of 32..63 in unk_16
================
*/
void func_8015A5AC( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015E508;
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
            rec->unk_0 = &D_8015E908[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 402;
            rec->unk_0->unk_14 = D_8015F634->rand() % 3 + 7;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 160;
            rec->unk_0->unk_26.vy = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015A770

Update handler: lets the record's animation fall by unk_16 (in 16ths) against the player's
step, and starts it again at a random point above the top once it is past the
bottom (or ends the record, when unk_4 is negative)
================
*/
void func_8015A770( unk800D2D38_t *rec )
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
func_8015A884

Init handler: records that run handler 2 or 5 switch to handler n; else takes the first free
record for handler n, with its counters cleared and a random start line (0..236, a multiple of
4), and sets up both buffers' 120 semi-transparent textured strips and their texture windows
================
*/
void func_8015A884( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( D_8015E508[i].unk_4 == 2 || D_8015E508[i].unk_4 == 5 ) {
            D_8015E508[i].unk_4 = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = D_8015E508;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( D_8015F634->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, and a counter of its own moves the record loop's i
                for ( count = 0; count < 120; count++ ) {
                    poly = &D_8015BF58[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 704, 0 );
                    poly->clut = getClut( 16, 486 );
                }
                setStgTexWindow( &D_8015E4D8[buf][0], &tw[0] );
                setStgTexWindow( &D_8015E4D8[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015AB9C);

#ifdef NON_MATCHING
/*
================
func_8015AB9C

Update handler of func_8015A884's record: the wave. Unless main's flags 0x60000004 are set (a
record turned off is freed), adds the 120 strips (every other one for handler 2) to entry 4 of
the fifth ordering table, inside their texture window. While main's flags 0x80000004 are clear
it moves the phases unk_1A, unk_1C on (mod 256) and the start line unk_1E by 4 every 16 frames,
and bends each strip by the sine of its line: the odd ones over the whole screen, the even ones
on the start line's band

Parked, 10 words off (2026-12-02): the strip's upper line as a local y = i * 2 set before the odd
test and the lower line as ( i + 1 ) * 2 give retail's induction variables (only i * 2 + 2 is
reduced; i * 2 is computed afresh before the test). Left: retail's v2 is rec->unk_1C / 2 + ( i + 1 )
with i + 1 computed afresh; spelled so, GCC combines that i + 1 with the two inside the lower lines
and reduces it (-dL: worth while with three, not with two); without the grouping it adds i, then 1.
Lane 68: 216 spellings of the upper / lower lines and v2 (i * 2 + 2, 2 * ( i + 1 ), << 1, a y2
local) no better; a second counter y2 += step * 2 is 5 words off (only its init sits before the
hoisted constants, where a reduced giv's init goes)
================
*/
void func_8015AB9C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;

    ot = &arg->unk_0[4][4];
    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    addPrim( ot, &D_8015E4D8[buf][1] );
    if ( !( D_8015F634->unk_10 & 0x80000004 ) ) {
        if ( !( ++rec->unk_18 & 0xF ) ) {
            rec->unk_1E = ( rec->unk_1E + 4 ) % 240;
        }
        rec->unk_1A++;
        rec->unk_1A %= 256;
        rec->unk_1C++;
        rec->unk_1C %= 256;
    }
    step = 2;
    if ( rec->unk_4 == 2 ) {
        step = 1;
    }
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = D_8015F634->rsin( ( ( rec->unk_1A + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &D_8015BF58[buf][i];
        if ( !( D_8015F634->unk_10 & 0x80000004 ) ) {
            y = i * 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = ( i + 1 ) * 2;
            } else if ( ( y + rec->unk_1E ) % 240 < ( ( i + 1 ) * 2 + rec->unk_1E ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->unk_1E ) % 240;
                poly->y2 = poly->y3 = ( ( i + 1 ) * 2 + rec->unk_1E ) % 240;
            }
            poly->u0 = poly->u2 = rec->unk_1A / 2;
            poly->u1 = poly->u3 = rec->unk_1A / 2 + 127;
            poly->v0 = poly->v1 = rec->unk_1C / 2 + i;
            poly->v2 = poly->v3 = rec->unk_1C / 2 + i + 1;
        }
        addPrim( ot, poly );
    }
    addPrim( ot, &D_8015E4D8[buf][0] );
}
#endif

/*
================
func_8015B074

Init handler: starts up to 8 free records with handler n, each with its own animation record
(resource 400, entry 18) about a random point (unk_8, unk_C) of the screen, circling it with
random phases unk_14 / unk_16, steps unk_1A / unk_1C, radius unk_18 and delay unk_10
================
*/
void func_8015B074( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015E508;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            count++;
            rec->unk_8 = D_8015F634->rand() % 320 - 160;
            rec->unk_C = D_8015F634->rand() % 240 - 120;
            rec->unk_14 = D_8015F634->rand() & 0xFFF;
            rec->unk_16 = D_8015F634->rand() & 0xFFF;
            rec->unk_1A = D_8015F634->rand() & 0x1F;
            rec->unk_1C = D_8015F634->rand() & 0x1F;
            rec->unk_10 = D_8015F634->rand() & 0x3F;
            rec->unk_18 = D_8015F634->rand() & 0x3F;
            rec->unk_0 = &D_8015E908[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 3;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 18;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_8015B2B4

Update handler of func_8015B074's records: ends a record with unk_4 < 0. Holds the animation
for the delay unk_10, then circles it about the point against the player's step; once it has
played its entry to the end, is stopped or leaves the screen, starts it again about a new
random point after a new delay
================
*/
void func_8015B2B4( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 != 0 ) {
        rec->unk_10--;
        if ( rec->unk_0->unk_1A >= 0 ) {
            rec->unk_0->unk_18++;
        }
    }
    rec->unk_8 -= D_8015F634->unk_18->unk_410->unk_4;
    rec->unk_C -= D_8015F634->unk_18->unk_410->unk_8;
    rec->unk_0->unk_26.vx =
        rec->unk_8 + D_8015F634->rsin( rec->unk_14 & 0xFFF ) * rec->unk_18 / 4096;
    rec->unk_0->unk_26.vy =
        rec->unk_C + D_8015F634->rsin( rec->unk_16 & 0xFFF ) * rec->unk_18 / 4096;
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C;
    anim = rec->unk_0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 ) || anim->unk_18 == 0x8000
         || anim->unk_26.vy < -136 || anim->unk_26.vy > 136 ) {
        rec->unk_8 = D_8015F634->rand() % 320 - 160;
        rec->unk_C = D_8015F634->rand() % 240 - 120;
        rec->unk_10 = D_8015F634->rand() & 0x3F;
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
    }
}

/*
================
func_8015B574

Init handler: up to 12 records with handler n in all; each new one circles a random point
near the top left with its own animation record (resource 400, entry 17) and a random radius
step. The first also restarts the two timers D_8015EF0C, keeps itself in D_8015EF10 and sets
main's flags 0x1040008
================
*/
void func_8015B574( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015E508;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == n ) {
            count++;
        }
    }
    rec = D_8015E508;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 12 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = ( D_8015F634->rand() & 0x1F ) - 15;
            rec->unk_C = ( D_8015F634->rand() & 0x1F ) + 15;
            rec->unk_14 = D_8015F634->rand() & 0xFFF;
            rec->unk_16 = D_8015F634->rand() & 0xFFF;
            rec->unk_1A = D_8015F634->rand() & 0x1F;
            rec->unk_1C = D_8015F634->rand() & 0x1F;
            rec->unk_10 = 0;
            rec->unk_18 = 4;
            rec->unk_1E = ( D_8015F634->rand() & 0x3F ) + 15;
            rec->unk_0 = &D_8015E908[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 17;
            rec->unk_0->unk_26.vz = 0;
            if ( count == 0 ) {
                D_8015EF0C[0] = 0;
                D_8015EF10 = rec;
                D_8015EF0C[1] = D_8015F634->rand() & 0x1F;
                D_8015F634->unk_60 = 0x1040008;
            }
            count++;
        }
    }
}

/*
================
func_8015B7CC

Update handler of func_8015B574's records: circles the animation about the point against the
player's step. While it is on the ground (unk_1D 0) it takes depth 3 over a tile of the layer
with bits 0x7000; else it now and then jumps (unk_18 up to -384, then back down to 0). The
first record counts the timers: every 40 frames main's flags 0x1040004, every 64 plus a random
part 0x1040008. A record ends once it is off the screen or unk_4 is negative
================
*/
void func_8015B7CC( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unk80120280_t *layer;
    s32 x;
    s32 z;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 >= 0 ) {
        rec->unk_8 -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_C -= D_8015F634->unk_18->unk_410->unk_8;
        rec->unk_0->unk_26.vx =
            rec->unk_8 + D_8015F634->rsin( rec->unk_14 & 0xFFF ) * rec->unk_1E / 4096;
        rec->unk_0->unk_26.vy =
            rec->unk_C + D_8015F634->rsin( rec->unk_16 & 0xFFF ) * rec->unk_1E / 4096;
        rec->unk_14 += rec->unk_1A;
        rec->unk_16 += rec->unk_1C;
        anim = rec->unk_0;
        if ( anim->unk_1D == 0 ) {
            // RULE-EXCEPTION: R30, one layer pointer for both layer records: retail reads the
            // second record into the first one's register (a3), and only after the first
            // record's four fields, as one variable set twice gives
            layer = D_8015F634->unk_1C[1];
            x = anim->unk_26.vx + 160 + layer->unk_C + layer->unk_40;
            z = anim->unk_26.vy + 120 + layer->unk_10 + layer->unk_42;
            layer = D_8015F634->unk_1C[0];
            if ( layer->unk_20[( z >> 4 ) % layer->unk_A * layer->unk_8 + ( x >> 4 ) % layer->unk_8]
                 & 0x7000 ) {
                anim->unk_1D = 3;
            }
        } else if ( anim->unk_26.vz == 0 ) {
            if ( ( D_8015F634->rand() & 0xFF ) == 0 ) {
                rec->unk_0->unk_26.vz -= rec->unk_18;
            }
        } else {
            anim->unk_26.vz -= rec->unk_18;
            if ( rec->unk_18 > 0 ) {
                if ( rec->unk_0->unk_26.vz < -384 ) {
                    rec->unk_18 = -rec->unk_18;
                }
            } else if ( rec->unk_0->unk_26.vz >= 0 ) {
                rec->unk_0->unk_26.vz = 0;
                rec->unk_18 = -rec->unk_18;
            }
        }
        if ( rec == D_8015EF10 ) {
            if ( ++D_8015EF0C[0] > 40 ) {
                D_8015EF0C[0] = 0;
                D_8015F634->unk_60 = 0x1040004;
            }
            if ( ++D_8015EF0C[1] >= 64 ) {
                D_8015EF0C[1] = D_8015F634->rand() & 0x1F;
                D_8015F634->unk_60 = 0x1040008;
            }
        }
        if ( rec->unk_0->unk_26.vx >= -176 && rec->unk_0->unk_26.vx <= 176
             && rec->unk_0->unk_26.vy >= -136 && rec->unk_0->unk_26.vy <= 136 ) {
            return;
        }
    }
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015BF00[5] = {
    { func_8015A5AC, func_8015A770 },
    { func_8015A884, func_8015AB9C },
    { func_8015B074, func_8015B2B4 },
    { func_8015B574, func_8015B7CC },
    { func_8015A884, func_8015AB9C },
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
        D_8015BF00[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BF00[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015BC80
================
*/
void func_8015BC80( void )
{
    D_8015F634->unk_60 = 0x40040010;
}
