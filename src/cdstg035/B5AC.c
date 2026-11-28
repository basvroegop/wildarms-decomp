// B5AC.c -- BIN\CDSTG.BIN entry 35, the program of map 35; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg035/B5AC.h"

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
            rec->unk_0->unk_26 = D_8015F634->rand() % 320 - 160;
            rec->unk_0->unk_28 = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_2A = 0;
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
    rec->unk_0->unk_28 += rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    if ( rec->unk_0->unk_28 > 120 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_26 = D_8015F634->rand() % 320 - 160;
        rec->unk_0->unk_28 = -136;
    }
}

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015A884);

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015AB9C);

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
            rec->unk_0->unk_2A = 0;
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
    rec->unk_0->unk_26 =
        rec->unk_8 + D_8015F634->rsin( rec->unk_14 & 0xFFF ) * rec->unk_18 / 4096;
    rec->unk_0->unk_28 =
        rec->unk_C + D_8015F634->rsin( rec->unk_16 & 0xFFF ) * rec->unk_18 / 4096;
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C;
    anim = rec->unk_0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 ) || anim->unk_18 == 0x8000
         || anim->unk_28 < -136 || anim->unk_28 > 136 ) {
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
            rec->unk_0->unk_2A = 0;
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

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", func_8015B7CC);

#ifdef NON_MATCHING
/*
================
func_8015B7CC

Update handler of func_8015B574's records: circles the animation about the point against the
player's step. While it is on the ground (unk_1D 0) it takes depth 3 over a tile of the layer
with bits 0x7000; else it now and then jumps (unk_18 up to -384, then back down to 0). The
first record counts the timers: every 40 frames main's flags 0x1040004, every 64 plus a random
part 0x1040008. A record ends once it is off the screen or unk_4 is negative

Parked: the tile lookup's registers differ (retail loads the four view fields first and keeps
D_8015F634 in a register); see reports/overlays.md section 6
================
*/
void func_8015B7CC( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unk80120280_t *view;
    unk80120280_t *layer;
    s32 x;
    s32 z;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 >= 0 ) {
        rec->unk_8 -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_C -= D_8015F634->unk_18->unk_410->unk_8;
        rec->unk_0->unk_26 =
            rec->unk_8 + D_8015F634->rsin( rec->unk_14 & 0xFFF ) * rec->unk_1E / 4096;
        rec->unk_0->unk_28 =
            rec->unk_C + D_8015F634->rsin( rec->unk_16 & 0xFFF ) * rec->unk_1E / 4096;
        rec->unk_14 += rec->unk_1A;
        rec->unk_16 += rec->unk_1C;
        anim = rec->unk_0;
        if ( anim->unk_1D == 0 ) {
            view = D_8015F634->unk_20;
            layer = D_8015F634->unk_1C;
            x = anim->unk_26 + ( view->unk_C + 160 );
            z = anim->unk_28 + ( view->unk_10 + 120 );
            if ( layer->unk_20[( ( z + view->unk_42 ) >> 4 ) % layer->unk_A * layer->unk_8
                               + ( ( x + view->unk_40 ) >> 4 ) % layer->unk_8] & 0x7000 ) {
                anim->unk_1D = 3;
            }
        } else if ( anim->unk_2A == 0 ) {
            if ( ( D_8015F634->rand() & 0xFF ) == 0 ) {
                rec->unk_0->unk_2A -= rec->unk_18;
            }
        } else {
            anim->unk_2A -= rec->unk_18;
            if ( rec->unk_18 > 0 ) {
                if ( rec->unk_0->unk_2A < -384 ) {
                    rec->unk_18 = -rec->unk_18;
                }
            } else if ( rec->unk_0->unk_2A >= 0 ) {
                rec->unk_0->unk_2A = 0;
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
        if ( rec->unk_0->unk_26 >= -176 && rec->unk_0->unk_26 <= 176
             && rec->unk_0->unk_28 >= -136 && rec->unk_0->unk_28 <= 136 ) {
            return;
        }
    }
    rec->unk_4 = 0;
}
#endif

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

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015A59C);
