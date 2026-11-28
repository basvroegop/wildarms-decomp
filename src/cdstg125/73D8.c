// 73D8.c -- BIN\CDSTG.BIN entry 125, the program of map 125; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg125/73D8.h"

/*
================
func_801563D8

Init handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll unk_8, unk_C at 0) and sets up both buffers' screen sprite and its draw mode
================
*/
void func_801563D8( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80157900;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_80157900;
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
                sprt = &D_8015AF80[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 320, 240 );
                setStgDrawMode( &D_80159938[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_801564C4

Update handler of func_801563D8's record: adds the screen sprite, its texture scrolled by the
record's unk_8, unk_C (in 16ths; an odd offset moves the sprite back by one instead), and its
draw mode to the ordering table
================
*/
void func_801564C4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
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
    sprt = &D_8015AF80[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &D_80159938[buf] );
}

/*
================
func_80156610

Init handler: takes the first free record for handler n, with its own animation record
(resource 402, entry 1) at the screen's centre
================
*/
void func_80156610( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80157900;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_80157D00[i];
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
func_801566B8
================
*/
void func_801566B8( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
}

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801566D4);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801567C0);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80156860);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80156C2C);

/*
================
func_8015724C

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_8015724C( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80157900;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80157298);

/*
================
func_8015750C

Update handler: moves the record's point (unk_8, unk_C, in 16ths) by -unk_14 / -unk_16 and
places its animation there, for unk_10 frames; then the record ends
================
*/
void func_8015750C( unk800D2D38_t *rec )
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
unkStageHandler_t D_801578A0[6] = {
    { func_801563D8, func_801564C4 },
    { func_80156610, func_801566B8 },
    { func_801566D4, func_801567C0 },
    { func_80156860, func_80156C2C },
    { func_8015724C, func_80157298 },
    { NULL, func_8015750C },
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
        D_801578A0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801578A0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F040);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F088);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F214);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F218);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F34C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F350);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151888);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8015188C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151890);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151894);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151920);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151924);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151928);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8015193C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151940);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_801563C0);
