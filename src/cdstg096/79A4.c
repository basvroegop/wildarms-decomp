// 79A4.c -- BIN\CDSTG.BIN entry 96, the program of map 96; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg096/79A4.h"

/*
================
func_801569A4

Init handler: takes the first free record for handler n, at 160, 208, with unk_10 cleared
================
*/
void func_801569A4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 160;
            rec->unk_C = 208;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80156A00

Update handler of func_801569A4's record: now and then sets main's flags 0x1040002, and every
fourth frame starts a record of handler 2 at a random place around its own, with its own
animation record (resource 401, entry 17)
================
*/
void func_80156A00( unk800D2D38_t *rec )
{
    s32             i;
    unk800D2D38_t   *spark;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( ( D_8015F634->rand() & 0x1F ) == 0 ) {
        D_8015F634->unk_60 = 0x1040002;
    }
    if ( ( rec->unk_10 & 3 ) == 0 ) {
        spark = D_80157A60;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 2;
                spark->unk_8 = rec->unk_8 + ( D_8015F634->rand() % 80 - 40 );
                spark->unk_C = rec->unk_C + ( D_8015F634->rand() % 224 - 112 );
                spark->unk_10 = 0;
                spark->unk_0 = &D_80157E60[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 2;
                spark->unk_0->unk_10 = 401;
                spark->unk_0->unk_14 = 17;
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
func_80156C24

Update handler of func_80156A00's records: keeps the animation at the record's place on the
screen, and ends the record after 32 frames
================
*/
void func_80156C24( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 32 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80156C9C

Init handler: takes the first free record for handler n with unk_10 cleared, and sets up both
buffers' two textured quads
================
*/
void func_80156C9C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    poly = &D_801579C0[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 512, 0 );
                    poly->clut = getClut( 0, 483 );
                    setUV4( poly, 0, 15, 160, 15, 0, 255, 160, 255 );
                }
            }
            return;
        }
    }
}

/*
================
func_80156D70

Update handler of func_80156C9C's record: unless main's flags 0x40000000, adds both quads of the
buffer to ordering table 2 (entry 1) at the screen offset, the second one mirrored next to the
first, with the colour table moving on every second frame of a 10-frame cycle
================
*/
void func_80156D70( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    POLY_FT4    *poly;
    u_long      *ot;
    s32         x;
    s32         y;

    ot = arg->unk_0[2];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( ( D_8015F634->unk_10 & 0x40000000 ) == 0 ) {
        poly = &D_801579C0[buf][0];
        setXY4( poly, x, y, x + 160, y, x, y + 240, x + 160, y + 240 );
        // RULE-EXCEPTION: R31, getClut masks x >> 4 with 0x3F; retail ors the colour table's x
        // into the word unmasked
        poly->clut = 483 << 6 | rec->unk_10 / 2 * 16 >> 4;
        addPrim( &ot[1], poly );
        poly = &D_801579C0[buf][1];
        setXY4( poly, x + 320, y, x + 159, y, x + 320, y + 240, x + 159, y + 240 );
        poly->clut = 483 << 6 | rec->unk_10 / 2 * 16 >> 4;
        addPrim( &ot[1], poly );
        rec->unk_10 = ( rec->unk_10 + 1 ) % 10;
    }
}

/*
================
func_80156EF4

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156EF4( s32 kind )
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
func_80156F50

Takes the first free one of the 32 actor slots D_80158468: its index, or -1 when all are taken
================
*/
s32 func_80156F50( void )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_80158468[i] == 0 ) {
            D_80158468[i] = 1;
            return i;
        }
    }
    return -1;
}

/*
================
func_80156F94

Init handler: frees all 32 actor slots, then takes the first free record for handler n with
unk_10 cleared
================
*/
void func_80156F94( s32 n )
{
    unk800D2D38_t   *rec;
    s32             slot;
    s32             i;

    for ( slot = 31; slot >= 0; slot-- ) {
        D_80158468[slot] = 0;
    }
    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80156FFC

Update handler of func_80156F94's record: every script variable 2 frames, a record of handler 5
for a free actor slot, at script variables 3 / 4 (in tiles) and with a step of length variable 5
in a random direction; the actor of kind variable 0 + its slot is shown at scale 0
================
*/
void func_80156FFC( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spawn;
    s32             i;
    s32             slot;
    s32             angle;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 % D_8015F634->unk_44->unk_0[2].n == 0 ) {
        spawn = D_80157A60;
        for ( i = 0; i < 32; i++, spawn++ ) {
            if ( spawn->unk_4 == 0 ) {
                slot = spawn->unk_10 = func_80156F50();
                if ( slot == -1 ) {
                    break;
                }
                spawn->unk_4 = 5;
                spawn->unk_8 = D_8015F634->unk_44->unk_0[3].n * 16;
                spawn->unk_C = D_8015F634->unk_44->unk_0[4].n * 16;
                spawn->unk_18 = 0;
                angle = D_8015F634->rand() & 0xFFF;
                spawn->unk_14 = D_8015F634->unk_44->unk_0[5].n * D_8015F634->rsin( angle ) / 4096;
                spawn->unk_16 = D_8015F634->unk_44->unk_0[5].n * D_8015F634->rcos( angle ) / 4096;
                spawn->unk_0 = NULL;
                i = func_80156EF4( spawn->unk_10 + D_8015F634->unk_44->unk_0[0].n );
                D_8015F634->unk_2C[i].unk_3C.unk_0 |= 0x40;
                D_8015F634->unk_2C[i].unk_7C = 0;
                D_8015F634->unk_2C[i].unk_80 = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_8015724C

Update handler of func_80156FFC's records: moves the actor of kind script variable 0 + the slot
by the record's step, grows it by variable 1 a frame, and frees the slot and the record after
variable 6 frames
================
*/
void func_8015724C( unk800D2D38_t *rec )
{
    s32 i;

    i = func_80156EF4( rec->unk_10 + D_8015F634->unk_44->unk_0[0].n );
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    D_8015F634->unk_2C[i].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = rec->unk_C / 16;
    D_8015F634->unk_2C[i].unk_7C += D_8015F634->unk_44->unk_0[1].n;
    D_8015F634->unk_2C[i].unk_80 += D_8015F634->unk_44->unk_0[1].n;
    if ( ++rec->unk_18 >= D_8015F634->unk_44->unk_0[6].n ) {
        D_80158468[rec->unk_10] = 0;
        rec->unk_4 = 0;
    }
}

/*
================
func_80157384

Init handler: takes the first free record for handler n, at 160, 224, with unk_10 cleared
================
*/
void func_80157384( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 160;
            rec->unk_C = 224;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_801573E0

Update handler of func_80157384's record: every 32 frames starts a record of handler 7 at a
random place around its own, with its own animation record (resource 402, entry 6)
================
*/
void func_801573E0( unk800D2D38_t *rec )
{
    s32             i;
    unk800D2D38_t   *spark;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( ( rec->unk_10 & 0x1F ) == 0 ) {
        spark = D_80157A60;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 7;
                spark->unk_8 = rec->unk_8 + ( D_8015F634->rand() % 80 - 40 );
                spark->unk_C = rec->unk_C + ( D_8015F634->rand() % 192 - 96 );
                spark->unk_10 = 0;
                spark->unk_0 = &D_80157E60[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 2;
                spark->unk_0->unk_10 = 402;
                spark->unk_0->unk_14 = 6;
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
func_801575C8

Update handler of func_801573E0's records: keeps the animation at the record's place on the
screen, and ends the record after 16 frames
================
*/
void func_801575C8( unk800D2D38_t *rec )
{
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 16 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80157958[7] = {
    { func_801569A4, func_80156A00 },
    { NULL, func_80156C24 },
    { func_80156C9C, func_80156D70 },
    { func_80156F94, func_80156FFC },
    { NULL, func_8015724C },
    { func_80157384, func_801573E0 },
    { NULL, func_801575C8 },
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
        D_80157958[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157958[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F040);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F088);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F500);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F504);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509FC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A50);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A54);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A58);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A6C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A70);
