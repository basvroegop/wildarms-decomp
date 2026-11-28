// F068.c -- BIN\CDSTG.BIN entry 73, the program of map 73; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg073/F068.h"

/*
================
func_8015E068

Init handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll unk_8, unk_C at 0) and sets up both buffers' screen sprite and its draw mode
================
*/
void func_8015E068( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt and setShadeTex( sprt, 1 ) store the length alone (sb)
            // and the code twice; retail writes the whole tag word, length 4 and no link, and code
            // 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80162C10[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 320, 240 );
                setStgDrawMode( &D_801615C8[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015E154

Update handler of func_8015E068's record: adds the screen sprite, its texture scrolled by the
record's unk_8, unk_C (in 16ths; an odd offset moves the sprite back by one instead), and its
draw mode to the ordering table
================
*/
void func_8015E154( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u32     u;
    u32     v;

    ot = arg->unk_0;
    x = D_8015F634->unk_3C->unk_8;
    y = D_8015F634->unk_3C->unk_A;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_80162C10[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &D_801615C8[buf] );
}

/*
================
func_8015E2A0

Init handler: takes the first free record for handler n, with its own animation record
(resource 402, entry 1) at the screen's centre
================
*/
void func_8015E2A0( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_8015F990[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 402;
            rec->unk_0->unk_14 = 1;
            rec->unk_0->unk_26 = 0;
            rec->unk_0->unk_28 = 0;
            rec->unk_0->unk_2A = 0;
            return;
        }
    }
}

/*
================
func_8015E348
================
*/
void func_8015E348( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E364);

#ifdef NON_MATCHING
/*
================
func_8015E364

Init handler: takes the first free record for handler n, with its own animation record
(resource 402, entry 2) and a timer of 3200 (unk_10); at 200, 200 unless D_8010DFB8.unk_54 is
set, else at the screen's centre

Parked: byte-exact (make diff MATCH) with D_8010DFB8's +0x50..+0x57 as two s32 (unk_50, unk_54)
in game_state.h, which this lane does not own: a header request (reports/overlays.md section 6).
The draft compiles only with that member
================
*/
void func_8015E364( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = 3200;
            rec->unk_0 = &D_8015F990[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 402;
            rec->unk_0->unk_14 = 2;
            if ( D_8015F634->unk_44->unk_54 == 0 ) {
                rec->unk_0->unk_26 = 200;
                rec->unk_0->unk_28 = 200;
            } else {
                rec->unk_0->unk_26 = 0;
                rec->unk_0->unk_28 = 0;
            }
            rec->unk_0->unk_2A = 0;
            return;
        }
    }
}
#endif

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E450);

#ifdef NON_MATCHING
/*
================
func_8015E450

Update handler of func_8015E364's record: turns it off once unk_4 < 0; unless D_8010DFB8.unk_54
is set, while its animation is right of the centre, moves it to the timer / 16 on both axes and
counts the timer down by 4

Parked: byte-exact (make diff MATCH) with D_8010DFB8's +0x50..+0x57 as two s32 (unk_50, unk_54)
in game_state.h, which this lane does not own: a header request (reports/overlays.md section 6).
The draft compiles only with that member
================
*/
void func_8015E450( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
    if ( D_8015F634->unk_44->unk_54 == 0 && rec->unk_0->unk_26 > 0 ) {
        rec->unk_0->unk_26 = rec->unk_10 / 16;
        rec->unk_0->unk_28 = rec->unk_10 / 16;
        rec->unk_10 -= 4;
    }
}
#endif

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E4F0);

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E8BC);

/*
================
func_8015EEDC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_8015EEDC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015EF28);

/*
================
func_8015F19C

Update handler: moves the record's point (unk_8, unk_C, in 16ths) by -unk_14 / -unk_16 and
places its animation there, for unk_10 frames; then the record ends
================
*/
void func_8015F19C( unk800D2D38_t *rec )
{
    rec->unk_8 -= rec->unk_14;
    rec->unk_C -= rec->unk_16;
    rec->unk_0->unk_26 = rec->unk_8 / 16;
    rec->unk_0->unk_28 = rec->unk_C / 16;
    if ( --rec->unk_10 <= 0 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015F530[6] = {
    { func_8015E068, func_8015E154 },
    { func_8015E2A0, func_8015E348 },
    { func_8015E364, func_8015E450 },
    { func_8015E4F0, func_8015E8BC },
    { func_8015EEDC, func_8015EF28 },
    { NULL, func_8015F19C },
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
        D_8015F530[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015F530[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F040);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F088);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F08C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F214);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F218);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F34C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F350);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151888);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015188C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151890);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151894);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151920);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151924);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151928);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151948);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015194C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015E050);
