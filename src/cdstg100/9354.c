// 9354.c -- BIN\CDSTG.BIN entry 100, the program of map 100; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg100/9354.h"

unk80011420_t *D_8015F634 = (unk80011420_t *)0x80011420;

// the places func_80158760 gives its records
unkStagePlace_t D_80158BE8[6] = {
    { 16, 478 },
    { 16, 372 },
    { 16, 266 },
    { 304, 478 },
    { 304, 372 },
    { 304, 266 },
};

/*
================
func_80158354

Init handler: unless a record already runs handler 1, takes the first free record for handler n
and sets up both buffers' four sprites and draw mode
================
*/
void func_80158354( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80158C58;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_80158C58;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = 0;
            rec->unk_16 = 344;
            rec->unk_1A = D_8015F634->unk_1C[0]->scrollX;
            rec->unk_1C = D_8015F634->unk_1C[0]->scrollY;
            // RULE-EXCEPTION: R31, setSprt and setShadeTex( sprt, 1 ) store the length alone (sb)
            // and the code twice; retail writes the whole tag word, length 4 and no link, and code
            // 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80159678[buf][0];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 0, 72 );
                setWH( sprt, 256, 184 );
                sprt = &D_80159678[buf][1];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 0, 16 );
                setWH( sprt, 64, 56 );
                sprt = &D_80159678[buf][2];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 64, 16 );
                setWH( sprt, 64, 56 );
                sprt = &D_80159678[buf][3];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 489 );
                setUV0( sprt, 128, 0 );
                setWH( sprt, 64, 72 );
                setStgDrawMode( &D_80159660[buf], 0, 1, getTPage( 1, 1, 896, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_801584F4

Update handler: keeps the record on the layer, and adds the sprites still above the bottom of
the screen (by their place below the record's y) and their draw mode to the ordering table
================
*/
void func_801584F4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dy;
    s32     h;
    // R36: computed and never used; cdstg074's update handler func_80155A84 makes the same value
    // its sprite's v0. Retail keeps the rounding step of the division (bgez, addiu 15)
    s32     v;

    ot = arg->unk_0[0];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    dy = rec->unk_16 - D_8015F634->unk_1C[0]->scrollY;
    rec->unk_1A = D_8015F634->unk_1C[0]->scrollX;
    rec->unk_1C = D_8015F634->unk_1C[0]->scrollY;
    v = rec->unk_C / 16 % 256;
    h = 240 - dy;
    if ( h > 0 ) {
        sprt = &D_80159678[buf][0];
        setWH( sprt, 256, h );
        setXY0( sprt, x, dy + y );
        addPrim( &ot[511], sprt );
    }
    h = 240 - dy;
    if ( h > 0 ) {
        sprt = &D_80159678[buf][1];
        setXY0( sprt, x + 256, dy + y );
        addPrim( &ot[511], sprt );
    }
    h = 184 - dy;
    if ( h > 0 ) {
        sprt = &D_80159678[buf][2];
        setXY0( sprt, x + 256, dy + 56 + y );
        addPrim( &ot[511], sprt );
    }
    h = 128 - dy;
    if ( h > 0 ) {
        sprt = &D_80159678[buf][3];
        setXY0( sprt, x + 256, dy + 112 + y );
        addPrim( &ot[511], sprt );
    }
    addPrim( &ot[511], &D_80159660[buf] );
}

/*
================
func_80158760

Init handler: gives the first six free records handler n, a place from D_80158BE8 and their
own animation record (resource 402, entry 14)
================
*/
void func_80158760( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80158C58;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 6 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = D_80158BE8[count].unk_0;
            rec->unk_C = D_80158BE8[count].unk_2;
            rec->unk_0 = &D_80159058[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 402;
            rec->unk_0->unk_14 = 14;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 240;
            rec->unk_0->unk_26.vz = 0;
            count++;
        }
    }
}

/*
================
func_80158848

Update handler: unless main's flags 0xE0000004 are set, places the record's animation at its
point on the screen, and moves the point up by one, back down to 488 below 169
================
*/
void func_80158848( unk800D2D38_t *rec )
{
    fldLayer_t      *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_0->unk_26.vx = rec->unk_8 - layer->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - layer->scrollY - 120;
    if ( --rec->unk_C < 169 ) {
        rec->unk_C = 488;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80158C18[2] = {
    { func_80158354, func_801584F4 },
    { func_80158760, func_80158848 },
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
        D_80158C18[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158C18[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F040);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F088);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F08C);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F200);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F204);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F410);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F414);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AF0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AF4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AF8);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AFC);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B50);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B54);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B58);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B70);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B74);
