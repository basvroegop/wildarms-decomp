// 55710.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_8012D790_AS_POINTER   /* decision I: see 13CAC.h */
#include "common.h"
#include <libapi.h>
#include <rand.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

// BUG: the original compiled this unit against a pointer declaration of 13CAC's layer counts
// D_8012D790 (decision I): only the unreachable func_80067714 reads it, as a pointer.
// RULE-EXCEPTION: R2, retail loads it as an s32 * and stores through it; no declaration shared
// with 13CAC gives those bytes (an array of pointers, struct or union: 13 words differ)
extern s32              *D_8012D790;    // RULE-EXCEPTION: R2, decision I (see above)

// .sbss
s32 D_800D2A28;
s32 D_800D2A2C;
s32 D_800D2A30;
u8 D_800D2A38;
u8 D_800D2A3C;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 D_800D2CAA;
u32 D_800D2CD0;
s32 D_800D2CD8;
s32 D_800D2CF4;
s32 D_800D2CF8;
s32 D_800D2D2C;
s32 D_800D2D40;
s32 D_800D2D54;
s32 D_800D2D5C;
s32 D_800D2D78;
s32 D_800D2D7C;
s32 D_800D2DB0;
UnkObj_8008E14C *D_800D2C3C;
UnkPart_80078DB0 *D_800D2C44;
UnkModel_800789BC *D_800D2C54;
UnkObj_800A17F0 *D_800D2C60;
UnkEffect_800877E8 *D_800D2CDC;
UnkPartData_80078DB0 *D_800D2CEC;
UnkEntry_8001C8D8 *D_800D2DC4;
UnkCtx_80071C48 *D_800D2DB8;
s32 D_800D2E50;
DR_MODE *D_800D2E98;
s32 D_800D2E74;
s32 D_800D2E7C;
s16 D_800D2E68;
s16 D_800D2EAA;
s16 D_800D2EA8;
s16 D_800D2EB4;
s16 D_800D2EB6;
s32 D_800D2EB0;
s16 D_800D2EC4;
s16 D_800D2EE0;
s16 D_800D2FA8[2];
UnkFile_800D2FB0 *D_800D2FB0;
s16 D_800D2FD0[2];
s32 D_800D301C;
u8 *D_800D3020;      // type open (see 55710.h)
s16 D_800D3034;

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80066330);
#ifdef NON_MATCHING
/*
================
func_80066330

Sets up the bars of the debug meter (two buffers of D_80132458) from D_800C8B2C, and starts
root counter 1. NON_MATCHING: register/schedule; retail keeps the colour's base address in $fp
and the two loop counters on the stack
================
*/
void func_80066330( void )
{
    POLY_F4 *bar;
    s32 i;
    s32 j;

    for ( i = 0; i < 2; i++ ) {
        bar = D_80132458[i];
        for ( j = 0; j < 8; j++, bar++ ) {
            SetPolyF4( bar );
            SetSemiTrans( bar, 0 );
            SetShadeTex( bar, 1 );
            bar->r0 = D_800C8B2C[j].unk_4[0];
            bar->g0 = D_800C8B2C[j].unk_4[1];
            bar->b0 = D_800C8B2C[j].unk_4[2];
            bar->x0 = 24;
            bar->y0 = D_800C8B2C[j].unk_0;
            bar->x1 = 24;
            bar->y1 = D_800C8B2C[j].unk_0;
            bar->x2 = 24;
            bar->y2 = D_800C8B2C[j].unk_2;
            bar->x3 = 24;
            bar->y3 = D_800C8B2C[j].unk_2;
        }
    }
    SetRCnt( RCntCNT1, 0xFFFF, RCntMdNOINTR );
    StartRCnt( RCntCNT1 );
}
#endif

/*
================
func_800664B4

Keeps the peak of (value + 24) / div in D_800D2FD0[i] for 60 calls (D_800D2FA8[i] counts down)
================
*/
void func_800664B4( s32 value, s32 i, s32 div )
{
    s32 level;

    level = ( value + 24 ) / div;
    if ( D_800D2FD0[i] < level || D_800D2FA8[i] == 0 ) {
        D_800D2FD0[i] = level;
        D_800D2FA8[i] = 60;
    } else if ( --D_800D2FA8[i] > 60 ) {
        D_800D2FA8[i] = 60;
    }
}

/*
================
func_8006656C

Draws the debug meter into buffer buf: the horizontal-sync counts of D_801322B8 as bars (the
first two with a held peak), the frame step D_800D300C as a number
================
*/
void func_8006656C( u_long *ot, s32 buf )
{
    POLY_F4 *bar;
    RECT rect;
    DR_AREA *area;
    u32 div;
    u32 mode;

    if ( D_800D2C4E & 0x4 ) {
        div = 1;
        if ( ( mode = D_800D3024 ) != 0 ) {
            div = mode;
        }

        bar = &D_80132458[buf][0];
        bar->x1 = bar->x3 = ( D_801322B8.unk_18 + 24 ) / div;
        AddPrim( ot, bar++ );
        func_800664B4( D_801322B8.unk_18, 0, div );
        bar->x0 = bar->x2 = D_800D2FD0[0] - 1;
        bar->x1 = bar->x3 = D_800D2FD0[0];
        AddPrim( ot, bar );

        bar = &D_80132458[buf][2];
        bar->x1 = bar->x3 = ( D_801322B8.unk_20 + 24 ) / div;
        AddPrim( ot, bar++ );
        func_800664B4( D_801322B8.unk_20, 1, div );
        bar->x0 = bar->x2 = D_800D2FD0[1] - 1;
        bar->x1 = bar->x3 = D_800D2FD0[1];
        AddPrim( ot, bar );

        bar = &D_80132458[buf][6];
        bar->x1 = bar->x3 = ( D_801322B8.unk_10 + 24 ) / div;
        AddPrim( ot, bar );

        area = func_800647A0( 8, 220, ot, D_80114D08[buf], "%d", D_800D300C );
        rect.x = 0;
        rect.y = buf * D_80134268.unk_E;
        rect.w = D_80134268.unk_C;
        rect.h = D_80134268.unk_E;
        SetDrawArea( area, &rect );
        AddPrim( ot, area );
    }
}

// .sdata (after func_8006656C, whose literal "%d" comes first) and .data
s32 D_800D2744 = 0;
// copied whole into the context by func_800678EC (still asm; named objects or the initializers
// of its locals, open): a colour and a GPU code, in the order of the CVECTOR fields
CVECTOR D_800D2748 = { 0xFF, 0xFF, 0xFF, 0x00 };
CVECTOR D_800D274C = { 0xFF, 0xFF, 0xFF, 0x34 };
CVECTOR D_800D2750 = { 0xFF, 0xFF, 0xFF, 0x30 };
SVECTOR D_800D2754 = { 0 };
// the colour func_80067F00 copies whole into ctx->unk_6EE4.unk_BC
CVECTOR D_800D275C = { 0x40, 0x40, 0x40, 0x00 };
// the file tables of the six kinds of func_8006760C, at fixed addresses
u_long **D_800D2760 = (u_long **)0x80183000;
u_long **D_800D2764 = (u_long **)0x801A3000;
u_long **D_800D2768 = (u_long **)0x801D0000;
u_long **D_800D276C = (u_long **)0x801D0800;
u_long **D_800D2770 = (u_long **)0x8017C000;
u_long **D_800D2774 = (u_long **)0x801A5000;

// the eight time bars of the debug meter (func_80066330 sets them up, func_8006656C draws them)
UnkBar_80066330 D_800C8B2C[8] = {
    { 0xE0, 0xE1, 0x00, 0xFF, 0x00 },
    { 0xDF, 0xE3, 0x00, 0xFF, 0x00 },
    { 0xE1, 0xE2, 0xFF, 0x00, 0x00 },
    { 0xDF, 0xE3, 0xFF, 0x00, 0x00 },
    { 0xE1, 0xE2, 0xC0, 0xC0, 0xC0 },
    { 0xDF, 0xE3, 0xC0, 0xC0, 0xC0 },
    { 0xE0, 0xE2, 0x00, 0x00, 0xFF },
    { 0x00, 0x00, 0x00, 0x00, 0xFF },
};
// copied whole into the context by func_800678EC and func_80067F00
VECTOR D_800C8B7C = { 0, 0, 0, 0 };
MATRIX D_800C8B8C = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
MATRIX D_800C8BAC = { { { 0, 0, 0x800 }, { 0, 0, 0x800 }, { 0, 0, 0x800 } }, { 0, 0, 0 } };
// per D_800D2EC4 (the battle field?): a colour, and the width of the image func_80067CB4 loads
UnkBg_800C8BCC D_800C8BCC[67] = {
    { 0x70, 0x68, 0x30, 0x00 }, { 0x80, 0x80, 0x38, 0x00 }, { 0xC0, 0x98, 0x50, 0x00 },
    { 0xC0, 0xC0, 0xD0, 0x00 }, { 0x90, 0x60, 0x40, 0x00 }, { 0x20, 0x28, 0x08, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x20, 0x20, 0x48, 0x00 }, { 0x08, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xB0, 0xC0, 0xF8, 0x00 }, { 0xB0, 0xC0, 0xF8, 0x00 },
    { 0x08, 0x08, 0x00, 0x00 }, { 0x08, 0x08, 0x00, 0x00 }, { 0x08, 0x00, 0x00, 0x00 },
    { 0x08, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x10 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x10 }, { 0x00, 0x08, 0x10, 0x00 }, { 0x00, 0x08, 0x08, 0x00 },
    { 0x08, 0x00, 0x00, 0x00 }, { 0x08, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x18, 0x00 },
    { 0x0A, 0x28, 0x6E, 0x00 }, { 0x08, 0x08, 0x00, 0x00 }, { 0x08, 0x08, 0x00, 0x00 },
    { 0x00, 0x08, 0x00, 0x00 }, { 0xB0, 0xB0, 0xB0, 0x00 }, { 0x00, 0x08, 0x08, 0x00 },
    { 0x08, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x08, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x32, 0x0A, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x18, 0x10, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x0A, 0x55, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};
// values of D_800D2EAA and a flag, -1 ends (func_800689A4)
UnkPair_800689A4 D_800C8CD8[23] = {
    { 0x43, 0 }, { 0xD1, 0 }, { 0xD5, 0 }, { 0xE7, 0 }, { 0xE8, 0 }, { 0xE9, 0 },
    { 0xEA, 0 }, { 0xEB, 0 }, { 0xEC, 0 }, { 0xED, 0 }, { 0xEE, 0 }, { 0xF2, 0 },
    { 0xF6, 0 }, { 0xF7, 1 }, { 0xF8, 0 }, { 0xF9, 0 }, { 0xFA, 0 }, { 0xFB, 0 },
    { 0x37, 1 }, { 0xD6, 1 }, { 0xD7, 1 }, { 0xDE, 1 }, { -1, 0 },
};
// file names by index (func_80069604)
char *D_800C8D34[13] = {
    "B07", "B14", "B08", "B13", "B03", "B06", "B02", "B04", "B05", "B11", "B09", "B10", "B12"
};
char *D_800C8D68[21] = {
    "BGD00", "BGD01", "BGD02", "BGD03", "BGD04", "BGD05", "BGD06",
    "BGD07", "BGD08", "BGD09", "BGD10", "BGD11", "BGD12", "BGD13",
    "BGD14", "BGD15", "BGD16", "BGD17", "BGD18", "BGD19", "BGD20"
};
// copied whole by func_80069CE0 (D_800C8DEC by 8CCB8 too)
UnkArea_80069CE0 D_800C8DBC = { 0x1C0, 0x100, 0x0, 0x1ED, 0x2A, 0x2B };
UnkArea_80069CE0 D_800C8DC8 = { 0x240, 0x100, 0x0, 0x1EF, 0x2E, 0x2F };
UnkArea_80069CE0 D_800C8DD4 = { 0x2C0, 0x0, 0x0, 0x1E6, 0x36, 0x37 };
UnkArea_80069CE0 D_800C8DE0 = { 0x340, 0x0, 0x0, 0x1E8, 0x2E, 0x3A };
UnkArea_80069CE0 D_800C8DEC = { 0x140, 0x0, 0x0, 0x1E0, 0x1, 0x2 };
UnkArea_80069CE0 D_800C8DF8 = { 0x140, 0x100, 0x0, 0x1EB, 0x0, 0x2 };

/*
================
func_800667CC
================
*/
void func_800667CC( void )
{
    EnterCriticalSection();
    ResetRCnt( RCntCNT1 );
    ExitCriticalSection();
}

/*
================
func_80066800

The debug view keys, with debug flag 0x1 of D_800D2C5C: key 0x1000 turns the free view
(D_800D2C50 bit 31) on, else off. While it is on, 0x1000000 ends it; in flags 0x22 of
D_800D2C4E, 0x8000000 hands over to func_800656DC once func_800657C8 allows it (and swallows
pad), 0x2000000 steps the leader's layer. 0x4000000 with 0x500 toggles flag 0x20 of D_800D2C4E.
Without flags 0x60000000, in flags 0x22 and with 0x2000 held, the keys turn and move the view
D_8012CD38 (D_800D2744 counts a step of 8 frames); then func_80026980 rebuilds it
================
*/
u32 func_80066800( u32 pad )
{
    unk8012CD38_t   *view;
    s32             moved;

    moved = 0;
    if ( D_800D2C5C & 0x1 ) {
        if ( !( D_800D2C50 & 0x60000004 ) ) {
            if ( pad & 0x1000 ) {
                D_800D2C50 |= 0x80000000;
            } else {
                D_800D2C50 &= 0x7FFFFFFF;
            }
        }
        if ( D_800D2C50 < 0 ) {
            if ( pad & 0x1000000 ) {
                D_800D2C50 &= 0x7FFFFFFF;
            } else if ( D_800D2C4E & 0x22 ) {
                if ( pad & 0x8000000 ) {
                    if ( func_800657C8() ) {
                        func_800656DC( -1, -1, 0, 0, 0 );
                        pad = 0;
                        D_800D2C50 &= 0x7FFFFFFF;
                    }
                } else if ( pad & 0x2000000 ) {
                    D_80133DD8.unk_408->unk_0.unk_26 = ( D_80133DD8.unk_408->unk_0.unk_26 + 1 ) & 3;
                    D_80133DD8.unk_410->unk_28.unk_1D = D_80133DD8.unk_408->unk_0.unk_26;
                    D_800D2C50 &= 0x7FFFFFFF;
                    D_80133DD8.unk_410->unk_24 = &D_80120280[D_80133DD8.unk_408->unk_0.unk_26 / 2];
                }
            }
        }
        if ( pad & 0x4000000 ) {
            if ( ( pad & 0x500 ) == 0x500 ) {
                D_800D2C4E ^= 0x20;
                D_800D2C50 &= 0x7FFFFFFF;
            }
        }
        view = &D_8012CD38;
        if ( !( D_800D2C50 & 0x60000000 ) && ( D_800D2C4E & 0x22 ) && ( pad & 0x2000 ) ) {
            if ( pad & 0x4000000 ) {
                func_80026674( view );
                moved = -1;
            }
            if ( ( pad & 0x1 ) && view->unk_4.vx > -1024 ) {
                func_80026770( view, -32, 0, 0 );
                moved = -1;
            }
            if ( ( pad & 0x2 ) && view->unk_4.vx < 0 ) {
                func_80026770( view, 32, 0, 0 );
                moved = -1;
            }
            if ( D_800D2744 == 0 ) {
                if ( pad & 0x4 ) {
                    D_800D2744 = 8;
                }
                if ( pad & 0x8 ) {
                    D_800D2744 = -8;
                }
            }
            if ( pad & 0x100 ) {
                func_800267A8( view, 0, 0, -8 );
                moved = -1;
            }
            if ( pad & 0x200 ) {
                func_800267A8( view, 0, 0, 8 );
                moved = -1;
            }
        }
        if ( D_800D2744 > 0 ) {
            func_80026770( view, 0, 0, 64 );
            moved = -1;
            D_800D2744--;
        }
        if ( D_800D2744 < 0 ) {
            func_80026770( view, 0, 0, -64 );
            moved = -1;
            D_800D2744++;
        }
        if ( moved ) {
            func_80026980( 0x30 );
        }
    }
    return pad;
}

/*
================
func_80066BB4

Empty; main passes it ot[4] + 1 and the buffer
================
*/
void func_80066BB4( u_long *ot, s32 buf )
{
}

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80066BBC);
#ifdef NON_MATCHING
/*
================
func_80066BBC

Steps and prints the player record's eight one-character records into ot[4] of main()'s OTs:
one waiting (unk_2 > 0) counts down while the mode unk_7C.half.unk_2 is 3 and stops otherwise;
one running rises (unk_4 by unk_6, which counts down to a restart, func_80033E4C) and sways
(unk_8 by unk_A, which turns at 0 with a new random speed of 8..23)

NON_MATCHING (23 of 131 words, all in the print's y): three open points.
- y: retail computes ( e->unk_4 >> 5 ) - 120 and D_80134268.unk_A - 32 apart and adds them last;
  every spelling tried here folds one of the two constants into the sum (8 forms).
- mode: retail keeps &pl->unk_7C.half.unk_2 (+0x7E), not pl, in a register, as 1EEF4's draft
  func_80033FA0 does; the pointer local below stands in for that. Both would follow from a
  record at +0x7E that holds the mode and the eight entries (a layout change of
  unk801341E8_t, whose unk_7C union would then be two objects; not made).
- the call: retail passes x and y unextended into func_800647A0's u16 and s16 parameters, a
  call with no prototype in scope (53710.h; without it every other C function stays exact)
================
*/
void func_80066BBC( u_long **ot, s32 buf )
{
    unk801341E8_t       *pl;
    unk801341E8Entry_t  *e;
    void                *prim;
    s16                 x;
    s16                 y;
    s16                 *mode;
    s32                 i;

    prim = D_80117718[buf];
    pl = D_80133DD8.unk_410;
    mode = &pl->unk_7C.half.unk_2;
    e = pl->unk_80;
    for ( i = 0; i < 8; i++, e++ ) {
        if ( e->unk_2 > 0 ) {
            if ( *mode == 3 ) {
                e->unk_2--;
            } else {
                e->unk_2 = -1;
            }
        } else if ( e->unk_2 == 0 ) {
            e->unk_4 += e->unk_6;
            if ( --e->unk_6 == 0 ) {
                if ( *mode == 3 ) {
                    func_80033E4C( e, 7 );
                } else {
                    e->unk_2 = -1;
                }
            }
            if ( e->unk_2 == 0 ) {
                e->unk_8 += e->unk_A;
                if ( e->unk_A > 0 ) {
                    if ( --e->unk_A == 0 ) {
                        e->unk_A = -( ( rand() & 0xF ) + 8 );
                    }
                } else {
                    if ( ++e->unk_A == 0 ) {
                        e->unk_A = ( rand() & 0xF ) + 8;
                    }
                }
                x = ( e->unk_8 >> 5 ) + 160;
                y = ( e->unk_4 >> 5 ) - 120;
                prim = func_800647A0(
                    D_80133DD8.unk_410->unk_28.unk_26.vx + x + D_80134268.unk_8,
                    D_80133DD8.unk_410->unk_28.unk_26.vy - y + D_80134268.unk_A - 32,
                    ot[4] + 1, prim, e->unk_0 );
            }
        }
    }
}
#endif


INCLUDE_ASM("asm/main/nonmatchings/55710", func_80066DC8);

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80066EC8);

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80067074);

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80067158);

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80067354);

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80067438);

INCLUDE_ASM("asm/main/nonmatchings/55710", func_8006751C);

/*
================
func_8006760C

The loaded file id of kind 1..6
================
*/
u_long *func_8006760C( s32 kind, s32 id )
{
    switch ( kind ) {
    case 1:
        return D_800D2760[id];
    case 2:
        return D_800D2764[id];
    case 3:
        return D_800D2768[id];
    case 4:
        return D_800D276C[id];
    case 5:
        return D_800D2770[id];
    case 6:
        return D_800D2774[id];
    }
    // R36: no return for another kind; falls off the end as retail does, which leaves the range
    // test's 0 in $v0
}

/*
================
func_80067698

Points the battle context at 0x80164000, puts the characters 0..2 in unk_420's slots, clears the
counters unk_42C and unk_430 and sets up the two panels of func_8006A590
================
*/
void func_80067698( void )
{
    s32 i;

    D_800D2DB8 = (UnkCtx_80071C48 *)0x80164000;
    for ( i = 2; i >= 0; i-- ) {
        D_80133DD8.unk_420[i] = i;
    }
    func_80080B90();
    D_80133DD8.unk_430 = 0;
    D_80133DD8.unk_42C = 0;
    func_8006A590();
    D_800D2EAA = -1;
    D_800D2EC4 = 0xFE;
    D_800D2E7C = 0;
    func_800995D0();
}

/*
================
func_80067714

Sets flags 0x3 of ctx, clears the word D_8012D790 points at, and makes the 625 POLY_FT4s of each
of the two buffers at D_800F7F28 opaque, shaded textured quads in grey ctx->unk_6E96

BUG: D_8012D790 is 13CAC's layer counts; this unit saw it declared as a pointer, so the store
goes to whatever a count addresses. Unreachable: its only caller, func_800677E8, is referenced
nowhere (no jal, data word or address pair in main, UT0.OVR or any CDEF, CDGD or CDSTG entry)
================
*/
void func_80067714( UnkCtx_80071C48 *ctx )
{
    POLY_FT4        *prim;
    s32             buf;
    s32             i;

    ctx->unk_6E78 |= 0x3;
    *D_8012D790 = 0;
    for ( buf = 0; buf < 2; buf++ ) {
        prim = D_800F7F28[buf][0];
        for ( i = 0; i < 625; i++, prim++ ) {
            SetPolyFT4( prim );
            SetSemiTrans( prim, 0 );
            SetShadeTex( prim, 1 );
            prim->r0 = prim->g0 = prim->b0 = ctx->unk_6E96;
        }
    }
}

/*
================
func_800677E8

Sets up the view unk_6E2C (unk_6E7C points at it; scale 0x1120 in x and y), the two files 0x3E
and 0x3F of func_8006760C's kind 0 (their leading halfwords to unk_6E94 and unk_6E80/unk_6E82,
the data after them to unk_6E9C and unk_6E98), the grid record D_801136C0 and the flags
0xC000003F, then func_80067714
================
*/
void func_800677E8( UnkCtx_80071C48 *ctx )
{
    u_long          *file0;
    u_long          *file1;
    u16             *hdr0;          // each file starts with two halfwords
    u16             *hdr1;

    file0 = func_8006760C( 0, 0x3E );
    file1 = func_8006760C( 0, 0x3F );
    ctx->unk_6E7C = &ctx->unk_6E2C;
    func_8006CE70( &ctx->unk_6E2C );
    ctx->unk_6E7C->unk_1C.vx = ctx->unk_6E7C->unk_1C.vy = 0x1120;
    hdr0 = (u16 *)file0;
    hdr1 = (u16 *)file1;
    ctx->unk_6E94 = hdr0[0];
    ctx->unk_6E98 = file1 + 1;
    ctx->unk_6E9C = file0 + 1;
    ctx->unk_6E80 = hdr1[0];
    ctx->unk_6E82 = hdr1[1];
    ctx->unk_6EB0 = D_801136C0;
    ctx->unk_6E78 = 0xC000003F;
    ctx->unk_6EB0->unk_0 = 1;
    ctx->unk_6EB8 = 0;
    ctx->unk_6EBA = 0;
    ctx->unk_6E96 = 0xFF;
    func_80067714( ctx );
}

/*
================
func_800678BC

Sets ctx's unk_7514, unk_7518 from the settings' screen offsets (D_80134268.unk_8, unk_A) about
160, 120, and unk_751C to 0x200
================
*/
void func_800678BC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7514 = D_80134268.unk_8 + 160;
    ctx->unk_7518 = D_80134268.unk_A + 120;
    ctx->unk_751C = 0x200;
}

// the battle overlay's work area at a fixed address: 32 effect records, 12 unit objects, then
// D_800D3020's area (invented name)
#define BTL_WORK_AREA       0x8016B578
// the size of one party model's animation buffer, three of them from D_8010EE30 (invented name)
#define BTL_ANIM_BUF_SIZE   0x1800

/*
================
func_800678EC

Clears all of ctx and sets up a battle: the colours, vector, turn and matrix from .data, the
screen offsets (func_800678BC), and carves the pools: per buffer the POLY_FT3s, sprites and
DR_MODEs in D_800EB9D8 and the POLY_F3s and lines in D_80106538; the objects, models and parts
in the second record of the field's D_800E1140 (marked in use and empty, as func_8002B510 does);
the part data and vertices in D_800F7F28; the effects and unit objects in the overlay's work
area; the party's animation buffers, and the party group ctx->unk_64[4]
================
*/
void func_800678EC( UnkCtx_80071C48 *ctx )
{
    s32             i;
    u8              *pool;

    memset( ctx, 0, sizeof( *ctx ) );
    ctx->unk_7534 = D_800D2748;
    ctx->unk_7538 = D_800D274C;
    ctx->unk_753C = D_800D2750;
    ctx->unk_7540 = D_800C8B7C;
    ctx->unk_7550 = D_800D2754;
    ctx->unk_7558 = D_800C8B8C;
    func_800678BC( ctx );
    for ( i = 0; i < 2; i++ ) {
        pool = (u8 *)D_800EB9D8[i];
        D_800D2D70[i] = (POLY_FT3 *)pool;
        pool += 512 * sizeof( POLY_FT3 );
        D_800D2D68[i] = (POLY_FT4 *)pool;
        pool += 50 * sizeof( POLY_FT4 );
        D_800D2E18[i] = (DR_MODE *)pool;
    }
    for ( i = 0; i < 2; i++ ) {
        pool = (u8 *)D_80106538[i];
        D_800D2DD8[i] = (POLY_F3 *)pool;
        pool += 512 * sizeof( POLY_F3 );
        D_800D2DE8[i] = (LINE_G2 *)pool;
    }
    D_800E1140[1].unk_2 = 1;
    D_800E1140[1].unk_0 = 0;
    pool = (u8 *)D_800E1140[1].unk_4;
    D_800D2C60 = (UnkObj_800A17F0 *)pool;
    pool += 72 * sizeof( UnkObj_800A17F0 );
    D_800D2C54 = (UnkModel_800789BC *)pool;
    pool += 72 * sizeof( UnkModel_800789BC );
    D_800D2C44 = (UnkPart_80078DB0 *)pool;
    pool = (u8 *)D_800F7F28;
    D_800D2CEC = (UnkPartData_80078DB0 *)pool;
    pool += 256 * sizeof( UnkPartData_80078DB0 );
    ctx->unk_6D60 = (SVECTOR *)pool;
    pool = (u8 *)BTL_WORK_AREA;
    D_800D2CDC = (UnkEffect_800877E8 *)pool;
    pool += 32 * sizeof( UnkEffect_800877E8 );
    D_800D2C3C = (UnkObj_8008E14C *)pool;
    ctx->unk_711C = D_800D2CDC;
    pool += 12 * sizeof( UnkObj_8008E14C );
    for ( i = 0; i < 3; i++ ) {
        ctx->unk_5D20[i] = (u8 *)D_8010EE30 + i * BTL_ANIM_BUF_SIZE;
    }
    D_800D3020 = pool;
    ctx->unk_25E8 = &ctx->unk_64[4];
    D_800D3034 = 0;
}

/*
================
func_80067B5C

Sets up the field model of the battle: file 0 of kind 1 in ctx->unk_6DB4, its textures at
0x1C0, 0x100 with CLUT row 0x1ED, the view unk_6D68, the grey colour 0x80 (red for field 10)
and the colour of D_800C8BCC[D_800D2EC4]. The 8 bytes at sp+0x18 that nothing touches are a
declared local (decision B3); RECT is a guess, as in func_80067D60
================
*/
s32 func_80067B5C( UnkCtx_80071C48 *ctx )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x8 (make eucheck: mixed)
    RECT            rect;
    UnkTex_8006C95C *tex;
    u_long          *file;

    file = func_8006760C( 1, 0 );
    tex = &ctx->unk_6DB4;
    ctx->unk_6DB4.unk_0 = (u8 *)file;
    ctx->unk_6DB4.unk_8 = (u8 *)file + file[1];
    ctx->unk_6DB4.unk_4 = tex->unk_0 + ( (u_long *)tex->unk_0 )[2];
    func_8006CBB8( tex, 0x1C0, 0x100, 0, 0x1ED, 0 );
    ctx->unk_6D64 = 1;
    func_8006CE70( &ctx->unk_6D68 );
    ctx->unk_6DE0.r = ctx->unk_6DE0.g = ctx->unk_6DE0.b = 0x80;
    ctx->unk_6DE4 = ctx->unk_6DE0;
    ctx->unk_6DE8.r = D_800C8BCC[D_800D2EC4].unk_0;
    ctx->unk_6DE8.g = D_800C8BCC[D_800D2EC4].unk_1;
    ctx->unk_6DE8.b = D_800C8BCC[D_800D2EC4].unk_2;
    func_80070088( ctx, 0 );
    if ( D_800D2EC4 == 10 ) {
        ctx->unk_6DE0.r = 0x80;
        ctx->unk_6DE0.g = 0x20;
        ctx->unk_6DE0.b = 0x20;
        ctx->unk_6DE4 = ctx->unk_6DE0;
    }
    func_80076DF0( tex );
    return 0;
}

/*
================
func_80067CB4

Loads the image of D_800D2EC4 (file 0x29 of kind 1) when it has one
================
*/
void func_80067CB4( void )
{
    if ( D_800C8BCC[D_800D2EC4].unk_3 != 0 ) {
        D_800D2A28 = func_8002F6E8( (u8 *)func_8006760C( 1, 0x29 ), 0, 0x1ED,
                                    D_800C8BCC[D_800D2EC4].unk_3, 1 );
    } else {
        D_800D2A28 = -1;
    }
}

/*
================
func_80067D30
================
*/
void func_80067D30( void )
{
    if ( D_800D2A28 >= 0 ) {
        func_8002F844( D_800D2A28 );
    }
    func_8002EFC0();
}

/*
================
func_80067D60

Loads file 1 of kind 1 into each of the 72 records of D_800D2C60 and sets up their pointers
into it, flags and scale 0x1000 (ctx is not read). The 8 bytes at sp+0x10 that nothing touches
are a declared local (decision B3); RECT is a guess: the unit's file loaders (func_80069CE0) use
one, and nothing in the bytes tells the type
================
*/
s32 func_80067D60( UnkCtx_80071C48 *ctx )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x8 (make eucheck: source)
    RECT            rect;
    UnkObj_800A17F0 *obj;
    UnkMdl_800761D4 *mdl;
    s32             i;

    for ( i = 0; i < 72; i++ ) {
        obj = &D_800D2C60[i];
        mdl = &obj->unk_50;
        mdl->unk_0 = func_8006760C( 1, 1 );
        mdl->unk_4 = (unkActorAnimEntry_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[0] + 16 ) );
        mdl->unk_8 = (unkActorAnimRec_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[1] + 16 ) );
        mdl->unk_C = (unkActorAnimPart_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[2] + 16 ) );
        mdl->unk_10 = (unkActorAnimCell_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[3] + 16 ) );
        mdl->unk_1A = -1;
        mdl->unk_16 = 1;
        mdl->unk_18 = 0;
        mdl->unk_15 = 0;
        mdl->unk_14 = 0;
        obj->unk_50.unk_20.vz = 0x1000;
        obj->unk_50.unk_20.vy = 0x1000;
        obj->unk_50.unk_20.vx = 0x1000;
    }
    return 0;
}

/*
================
func_80067E44

Resets ctx's two moves unk_7024.unk_24[0] and unk_7024.unk_24[1] to start from their places
unk_7024.unk_4[0] (-800, -2048, -860) and unk_7024.unk_4[1] (0, -50, 0), with their handlers
unk_7024.unk_E4[0], unk_7024.unk_E4[1] at 0 and unk_7024.unk_E8[0], unk_7024.unk_E8[1] at -1; clears
the flags unk_7024.unk_0 and the turn unk_7024.unk_9C
================
*/
s32 func_80067E44( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_4[0].vx = -800;
    ctx->unk_7024.unk_4[0].vy = -2048;
    ctx->unk_7024.unk_0 = 0;
    ctx->unk_7024.unk_4[0].vz = -860;
    ctx->unk_7024.unk_9C.vx = 0;
    ctx->unk_7024.unk_9C.vy = 0;
    ctx->unk_7024.unk_9C.vz = 0;
    func_8006CE9C( &ctx->unk_7024.unk_24[0] );
    func_8006CF34( &ctx->unk_7024.unk_24[0], &ctx->unk_7024.unk_4[0] );
    ctx->unk_7024.unk_E4[0] = 0;
    ctx->unk_7024.unk_E8[0] = -1;
    ctx->unk_7024.unk_EC[0] = 0;
    ctx->unk_7024.unk_4[1].vx = 0;
    ctx->unk_7024.unk_4[1].vy = -50;
    ctx->unk_7024.unk_4[1].vz = 0;
    func_8006CE9C( &ctx->unk_7024.unk_24[1] );
    func_8006CF34( &ctx->unk_7024.unk_24[1], &ctx->unk_7024.unk_4[1] );
    ctx->unk_7024.unk_E4[1] = 0;
    ctx->unk_7024.unk_E8[1] = -1;
    ctx->unk_7024.unk_EC[1] = 0;
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80067F00);
#ifdef NON_MATCHING
/*
================
func_80067F00

Sets up the field's light: the point ctx->unk_6EE4.unk_4 (and the move unk_6EE4.unk_14 at it), the
colour matrix unk_6EE4.unk_98 and the colour unk_6EE4.unk_BC, by the field D_800D2EC4 (2, 5, 8, 9
and 10 have their own), then the light's handler state

NON_MATCHING: 4 words at the end: retail sets the return value 0 in $v0 before the three
handler stores and puts -1 in $v1; here GCC loads -1 into $v0 and sets the return value after.
Tried: the three stores in every order, 0xFFFF for -1. Sweep (2026-12-01): byte-exact as soon as one
of the three 5BA18 callees before the stores (func_8006CE9C, func_8006CF34, func_80071184) is
declared non-void (permuter, then compiled in the tree: all 3850 C functions stay exact), as for
48D0C's func_8005C130: the deferred "which callee returns a value" (implicit int) case
================
*/
s32 func_80067F00( UnkCtx_80071C48 *ctx )
{
    ctx->unk_6EE4.unk_0 = 0;
    ctx->unk_6EE4.unk_4.vx = 0;
    ctx->unk_6EE4.unk_4.vy = -800;
    ctx->unk_6EE4.unk_4.vz = 0;
    ctx->unk_6EE4.unk_98 = D_800C8BAC;
    ctx->unk_6EE4.unk_BC = D_800D275C;
    switch ( D_800D2EC4 ) {
    case 2:
        ctx->unk_6EE4.unk_98.m[0][2] = 0x800;
        ctx->unk_6EE4.unk_98.m[1][2] = 0x800;
        ctx->unk_6EE4.unk_98.m[2][2] = 0x800;
        ctx->unk_6EE4.unk_BC.r = 0x30;
        ctx->unk_6EE4.unk_BC.g = 0x30;
        ctx->unk_6EE4.unk_BC.b = 0x30;
        break;
    case 5:
        ctx->unk_6EE4.unk_98.m[0][2] = 0x555;
        ctx->unk_6EE4.unk_98.m[1][2] = 0x555;
        ctx->unk_6EE4.unk_98.m[2][2] = 0x555;
        ctx->unk_6EE4.unk_BC.r = 0x30;
        ctx->unk_6EE4.unk_BC.g = 0x30;
        ctx->unk_6EE4.unk_BC.b = 0x30;
        break;
    case 8:
        ctx->unk_6EE4.unk_4.vx = 0;
        ctx->unk_6EE4.unk_4.vy = 1600;
        ctx->unk_6EE4.unk_4.vz = 0;
        ctx->unk_6EE4.unk_98.m[0][2] = 0x1000;
        ctx->unk_6EE4.unk_98.m[1][2] = 0x555;
        ctx->unk_6EE4.unk_98.m[2][2] = 0x555;
        ctx->unk_6EE4.unk_BC.r = 0x30;
        ctx->unk_6EE4.unk_BC.g = 0x30;
        ctx->unk_6EE4.unk_BC.b = 0x30;
        break;
    case 9:
        ctx->unk_6EE4.unk_4.vx = 0;
        ctx->unk_6EE4.unk_4.vy = 1600;
        ctx->unk_6EE4.unk_4.vz = 0;
        ctx->unk_6EE4.unk_98.m[0][2] = 0x800;
        ctx->unk_6EE4.unk_98.m[1][2] = 0x800;
        ctx->unk_6EE4.unk_98.m[2][2] = 0x800;
        ctx->unk_6EE4.unk_BC.r = 0x40;
        ctx->unk_6EE4.unk_BC.g = 0x40;
        ctx->unk_6EE4.unk_BC.b = 0x40;
        break;
    case 10:
        ctx->unk_6EE4.unk_4.vx = -464;
        ctx->unk_6EE4.unk_4.vy = -656;
        ctx->unk_6EE4.unk_4.vz = 432;
        ctx->unk_6EE4.unk_98.m[0][2] = 0x1000;
        ctx->unk_6EE4.unk_98.m[1][2] = 0x400;
        ctx->unk_6EE4.unk_98.m[2][2] = 0x400;
        ctx->unk_6EE4.unk_BC.r = 0x10;
        ctx->unk_6EE4.unk_BC.g = 0x10;
        ctx->unk_6EE4.unk_BC.b = 0x10;
        break;
    }
    ctx->unk_6EE4.unk_50.vx = 0;
    ctx->unk_6EE4.unk_50.vy = 0;
    ctx->unk_6EE4.unk_50.vz = 0;
    func_8006CE9C( &ctx->unk_6EE4.unk_14 );
    func_8006CF34( &ctx->unk_6EE4.unk_14, &ctx->unk_6EE4.unk_4 );
    func_80071184( ctx );
    ctx->unk_6EE4.unk_138 = 0;
    ctx->unk_6EE4.unk_13A = -1;
    ctx->unk_6EE4.unk_13C = 0;
    return 0;
}
#endif

/*
================
func_800680DC
================
*/
void func_800680DC( UnkCtx_80071C48 *ctx )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        ctx->unk_711C[i].unk_0 = 0;
    }
}

/*
================
func_80068108

Rebuilds the party list D_80134BD8 from unk_420: the characters there that are in the party, in
the order of unk_420, then -1
================
*/
void func_80068108( void )
{
    s32 n;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < D_800D2E68; j++ ) {
            if ( D_80133DD8.unk_420[i] == D_80133DD8.unk_8.unk_0[j] ) {
                D_80134BD8.unk_0[n++] = D_80133DD8.unk_420[i];
            }
        }
    }
    for ( ; n < 3; n++ ) {
        D_80134BD8.unk_0[n] = -1;
    }
}

#ifdef NON_MATCHING
// NON_MATCHING (exact, parked): the btl_local.h fields it needed are in. Retail keeps the address
// of func_800852A4 in $s5 from the prologue (loop-invariant, frame 0x30); with the address in the
// store GCC loads it in the loop (frame 0x28). Byte-exact only with the single-use local step, as
// func_80068D1C with its handler: a temp that steers codegen (Section F), so open. Tried: the
// store at the top of the body, an up-counting clear loop
/*
================
func_800681C8

Sets up the party group ctx->unk_64[4]: kind 4, D_800D2E68 members, then per member i its unit
for character i of D_80133DD8 (stats, states, gauges; step handler func_800852A4, offsets
(0, -50, 0) and (0, -70, -15))
================
*/
s32 func_800681C8( UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48   *group;
    UnkUnit_80071C48    *unit;
    s32                 i;
    s32                 j;
    s32                 (*step)( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

    step = func_800852A4;
    group = &ctx->unk_64[4];
    group->unk_0 = 4;
    group->unk_6 = 0;
    group->unk_8 = 0;
    group->unk_A = D_800D2E68;
    func_80068108();
    func_8007E934();
    group->unk_77C = 0;
    for ( i = 0; i < 3; i++ ) {
        unit = &group->unk_1C[i];
        unit->unk_4 = &D_80133DD8.unk_14[i];
        unit->unk_0 = i;
        unit->unk_2 = 4;
        unit->unk_8 = NULL;
        unit->unk_1C = unit->unk_4->unk_2;
        func_800700E4( unit );
        func_80070160( unit );
        func_800701DC( unit, 0 );
        func_8007F5E0( unit, 0 );
        func_80080284( unit, 0 );
        func_800808E0( unit, 0 );
        func_8007054C( unit, 0 );
        unit->unk_104 = 50;
        unit->unk_106 = 50;
        unit->unk_109[0] = 0;
        unit->unk_109[1] = 0;
        unit->unk_10B = 0;
        unit->unk_10C = 0;
        unit->unk_1D4 = 0;
        unit->unk_108 = 2;
        unit->unk_152 = 0;
        unit->unk_154 = 0;
        for ( j = 7; j >= 0; j-- ) {
            unit->unk_130[j] = NULL;
        }
        unit->unk_158.vx = 0;
        unit->unk_158.vy = 0;
        unit->unk_158.vz = 0;
        unit->unk_168.vx = 0;
        unit->unk_168.vy = -50;
        unit->unk_168.vz = 0;
        unit->unk_178.vx = 0;
        unit->unk_178.vy = -70;
        unit->unk_178.vz = -15;
        memset( &unit->unk_188, 0, 4 );
        unit->unk_18C = 16;
        unit->unk_18E = 0;
        unit->unk_190 = step;
        unit->unk_1D0 = i;
        func_8006CE9C( &unit->unk_194 );
        unit->unk_1D2 = 0x1000;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/55710", func_800681C8);
#endif

/*
================
func_80068394
================
*/
void func_80068394( void )
{
}

#ifdef NON_MATCHING
// NON_MATCHING (exact, parked), two open points:
// - retail reaches ctx->unk_50 (the count), unk_54 (the list), unk_64 (the groups) and unk_25E4
//   all from one pointer to ctx + 0x50, spilled to the stack: the code of an object at +0x50 whose
//   address is taken. Exact with that pointer; the cast to the local stand-in type below is not
//   source. Proposed: these members as one sub-object of UnkCtx_80071C48 (+0x50..+0x25E8), which
//   changes some 400 sites in 36 files (header-lane decision)
// - func_80087778's address is loaded in the loop into $a2, a reload register: a pseudo that got
//   no register and is rematerialised, as for a local set at the top. Exact only with the
//   single-use local step (as func_800681C8 and func_80068D1C): Section F until decided
typedef struct {
    s32                 unk_0;          // ctx->unk_50
    s32                 unk_4[4];       // ctx->unk_54
    UnkGroup_80071C48   unk_14[5];      // ctx->unk_64
    s32                 unk_2594;       // ctx->unk_25E4
} UnkGroups_8006839C;

/*
================
func_8006839C

Sets up the groups of the battle file D_800D2FB0 as ctx->unk_64[0..]: their list ctx->unk_54,
then per group its record's units, each pointing at the record (unk_8), with its stats, states
and gauges (99), its start from its slot (y at most 0), its offsets from the record, step
handler func_80087778 and model id 3
================
*/
s32 func_8006839C( UnkCtx_80071C48 *ctx )
{
    UnkGroups_8006839C      *list;
    UnkFileGroup_800D2FB0   *rec;
    UnkFileSlot_800D2FB0    *slot;
    UnkGroup_80071C48       *group;
    UnkUnit_80071C48        *unit;
    s32                     g;
    s32                     i;
    s32                     j;
    s32                     n;
    s32                     (*step)( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

    step = func_80087778;
    list = (UnkGroups_8006839C *)&ctx->unk_50;
    list->unk_0 = D_800D2FB0->unk_6;
    for ( i = 0; i < list->unk_0; i++ ) {
        list->unk_4[i] = i;
    }
    list->unk_2594 = 0;
    for ( g = 0; g < D_800D2FB0->unk_6; g++ ) {
        rec = &D_800D2FB0->unk_2C[g];
        group = &list->unk_14[g];
        group->unk_0 = g;
        group->unk_6 = 0;
        group->unk_8 = rec->unk_0.unk_4;
        group->unk_A = rec->unk_0.unk_0;
        for ( i = 0; i < group->unk_A; i++ ) {
            group->unk_C[i] = i;
        }
        group->unk_77C = 0;
        for ( n = 0; n < rec->unk_0.unk_0; n++ ) {
            unit = &group->unk_1C[n];
            unit->unk_0 = n;
            unit->unk_2 = g;
            unit->unk_4 = NULL;
            unit->unk_8 = &rec->unk_0;
            unit->unk_1C = rec->unk_0.unk_58;
            slot = &rec->unk_8C[n];
            func_800700E4( unit );
            func_80070160( unit );
            func_800701DC( unit, 0 );
            func_8007F5E0( unit, 0 );
            func_80080284( unit, 0 );
            func_800808E0( unit, 99 );
            func_8007054C( unit, 0 );
            unit->unk_109[0] = rec->unk_0.unk_80[2];
            unit->unk_109[1] = rec->unk_0.unk_80[3];
            unit->unk_10B = rec->unk_0.unk_80[4];
            unit->unk_10C = rec->unk_0.unk_85;
            unit->unk_104 = rec->unk_0.unk_6 * 10;
            unit->unk_106 = rec->unk_0.unk_11 * 10;
            unit->unk_108 = rec->unk_0.unk_10;
            unit->unk_152 = 0;
            unit->unk_154 = 0;
            for ( j = 7; j >= 0; j-- ) {
                unit->unk_130[j] = NULL;
            }
            if ( slot->unk_8 > 0 ) {
                slot->unk_8 = 0;
            }
            unit->unk_158.vx = slot->unk_4;
            unit->unk_158.vy = slot->unk_8;
            unit->unk_158.vz = slot->unk_C;
            unit->unk_168.vx = rec->unk_0.unk_14;
            unit->unk_168.vy = rec->unk_0.unk_18;
            unit->unk_168.vz = rec->unk_0.unk_1C;
            unit->unk_178.vx = rec->unk_0.unk_20;
            unit->unk_178.vy = rec->unk_0.unk_24;
            unit->unk_178.vz = rec->unk_0.unk_28;
            unit->unk_18C = rec->unk_0.unk_8A;
            unit->unk_188 = slot->unk_0.word;
            unit->unk_18E = 0;
            unit->unk_190 = step;
            func_8006CE9C( &unit->unk_194 );
            unit->unk_1D0 = 3;
            unit->unk_1D2 = rec->unk_0.unk_12;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/55710", func_8006839C);
#endif

/*
================
func_800686B8

Sets ctx's two camera points unk_7024.unk_4[0] and unk_7024.unk_4[1] from the battle file
================
*/
void func_800686B8( UnkCtx_80071C48 *ctx )
{
    ctx->unk_7024.unk_4[0].vx = D_800D2FB0->unk_14;
    ctx->unk_7024.unk_4[0].vy = D_800D2FB0->unk_18;
    ctx->unk_7024.unk_4[0].vz = D_800D2FB0->unk_1C;
    ctx->unk_7024.unk_4[1].vx = D_800D2FB0->unk_20;
    ctx->unk_7024.unk_4[1].vy = D_800D2FB0->unk_24;
    ctx->unk_7024.unk_4[1].vz = D_800D2FB0->unk_28;
}

/*
================
func_80068708

Resets the battle's records: the flag (pad) of the 1200 vertices at ctx->unk_6D60, the views of
the 12 D_800D2C3C records, the 72 D_800D2C60 and D_800D2C54 records and the 16 parts, and the
part records in use (D_800D2EB0); then sets up both buffers' primitives: 512 POLY_FT3 and
POLY_F3, 256 LINE_G2, the two screen-sized POLY_G4 of D_800EB948 and 50 POLY_FT4, all opaque
================
*/
s32 func_80068708( UnkCtx_80071C48 *ctx )
{
    UnkObj_8008E14C     *obj;
    UnkObj_800A17F0     *rec;
    UnkModel_800789BC   *model;
    UnkPart_80078DB0    *part;
    POLY_FT3            *ft3;
    POLY_F3             *f3;
    LINE_G2             *line;
    POLY_G4             *g4;
    POLY_FT4            *ft4;
    s32                 i;
    s32                 j;

    for ( i = 0; i < 1200; i++ ) {
        ctx->unk_6D60[i].pad = 0;
    }
    for ( j = 0; j < 12; j++ ) {
        obj = &D_800D2C3C[j];
        obj->unk_A54 = 0;
        func_8006CE70( &obj->unk_0 );
    }
    for ( j = 0; j < 72; j++ ) {
        rec = &D_800D2C60[j];
        rec->unk_0 = 0;
        func_8006CE70( &rec->unk_4 );
    }
    for ( j = 0; j < 72; j++ ) {
        model = &D_800D2C54[j];
        model->unk_0 = 0;
        func_8006CE70( &model->unk_4 );
    }
    D_800D2EB0 = 0;
    for ( j = 0; j < 16; j++ ) {
        part = &D_800D2C44[j];
        part->unk_0 = 0;
        func_8006CE70( &part->unk_4 );
    }
    for ( j = 0; j < 2; j++ ) {
        ft3 = D_800D2D70[j];
        for ( i = 0; i < 512; i++, ft3++ ) {
            SetPolyFT3( ft3 );
            SetSemiTrans( ft3, 0 );
            SetShadeTex( ft3, 0 );
        }
        f3 = D_800D2DD8[j];
        for ( i = 0; i < 512; i++, f3++ ) {
            SetPolyF3( f3 );
            SetSemiTrans( f3, 0 );
        }
        line = D_800D2DE8[j];
        for ( i = 0; i < 256; i++, line++ ) {
            SetLineG2( line );
            SetSemiTrans( line, 0 );
        }
        g4 = D_800EB948[j];
        for ( i = 0; i < 2; i++, g4++ ) {
            SetPolyG4( g4 );
            SetSemiTrans( g4, 0 );
            setXY4( g4, 0, 0, 320, 0, 0, 240, 320, 240 );
        }
        ft4 = D_800D2D68[j];
        for ( i = 0; i < 50; i++, ft4++ ) {
            SetPolyFT4( ft4 );
            SetSemiTrans( ft4, 0 );
            SetShadeTex( ft4, 0 );
        }
    }
    return 0;
}

/*
================
func_800689A4

Resets parts of the battle by the bits of what: 0x1 the state flags and counters (with system
flag 0x2 flags 0x9, and 0x10 or 0x30 for a D_800D2EAA listed in D_800C8CD8; else
func_8006E4D8) and every unit's unk_100; 0x2 the units and the party order; 0x4 the handlers 2,
3 and 10; 0x8 unk_28 and handler 11
================
*/
void func_800689A4( UnkCtx_80071C48 *ctx, s32 what )
{
    UnkGroup_80071C48   *group;
    UnkUnit_80071C48    *unit;
    s32                 id;     // the unit's index in its group's unk_1C, in both loops
    s32                 i;
    s32                 j;

    if ( what & 0x1 ) {
        ctx->unk_38 = 0;
        ctx->unk_8 = 0;
        D_8010E14C = 0;
        if ( D_800D2C50 & 0x2 ) {
            ctx->unk_A = 0;
            ctx->unk_38 |= 0x9;
            for ( i = 0; D_800C8CD8[i].unk_0 >= 0; i++ ) {
                if ( D_800D2EAA == D_800C8CD8[i].unk_0 ) {
                    ctx->unk_38 |= 0x10;
                    if ( D_800C8CD8[i].unk_2 ) {
                        ctx->unk_38 |= 0x20;
                    }
                    break;
                }
            }
        } else {
            ctx->unk_A = 0;
            func_8006E4D8( ctx );
        }
        ctx->unk_4F = 0;
        ctx->unk_44 = 0;
        ctx->unk_40 = 0;
        ctx->unk_3C = 0;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            unit = &ctx->unk_25E8->unk_1C[id];
            unit->unk_100 = 0;
        }
        for ( i = 0; i < ctx->unk_50; i++ ) {
            group = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < group->unk_A; j++ ) {
                id = group->unk_C[j];
                unit = &group->unk_1C[id];
                unit->unk_100 = 0;
            }
        }
    }
    if ( what & 0x2 ) {
        func_8007FA2C( 1 );
        func_8006E1AC();
    }
    if ( what & 0x4 ) {
        func_80081074( ctx, 2 );
        func_80081074( ctx, 3 );
        func_80081074( ctx, 10 );
    }
    if ( what & 0x8 ) {
        ctx->unk_28 = 0;
        func_800807C4();
        func_80081074( ctx, 11 );
    }
}

/*
================
func_80068BF4

Caps unk_430 at 9999 and ctx->unk_8 at 999, and adds ctx->unk_8 to unk_42C, capped at 9999
================
*/
void func_80068BF4( UnkCtx_80071C48 *ctx )
{
    if ( D_80133DD8.unk_430 >= 10000 ) {
        D_80133DD8.unk_430 = 9999;
    }
    if ( ctx->unk_8 >= 1000 ) {
        ctx->unk_8 = 999;
    }
    D_80133DD8.unk_42C += ctx->unk_8;
    if ( D_80133DD8.unk_42C >= 10000 ) {
        D_80133DD8.unk_42C = 9999;
    }
}

/*
================
func_80068C64

Starts a battle: sets up D_800D2DB8 (func_800678EC), sets system flag 0x40000000, counts the
battles in D_80133DD8.unk_432 (up to 0xFFFF), takes the picture D_800D2EC4 from func_8006DF14,
runs func_80063B00 on D_800D2CCC and resets the context's moves and parts
================
*/
void func_80068C64( s32 arg0 )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    func_800678EC( ctx );
    D_800D2C50 |= 0x40000000;
    func_80026838( 0 );
    D_800D301C = 0;
    if ( D_80133DD8.unk_432 < 0xFFFF ) {
        D_80133DD8.unk_432++;
    }
    D_800D2EC4 = func_8006DF14();
    D_800D2EE0 = 0;
    func_80063B00( D_800D2CCC );
    func_80067E44( ctx );
    func_80067F00( ctx );
    func_800680DC( ctx );
    // RULE-EXCEPTION: R25, as in 62670's func_80073FB4: func_800995D8 is an empty void (void) in
    // 858BC, but retail passes (ctx, 0); its prototype is open, so the call has none
    func_800995D8( ctx, 0 );
    D_800D2CAA = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/55710", func_80068D1C);
#ifdef NON_MATCHING
/*
================
func_80068D1C

Once the read of func_80069604 is done (D_800D301C -1), sets up the battle: the files
(func_80069CE0 kind 1), the field, the parts and models, the state handler func_8007553C at state
0, mode 2 of func_8006C638, the controllers' flag 0x80, the two panels, and clears the
battle's counters (D_800D2D40 to 0x40)

NON_MATCHING (exact, parked): byte-exact only with the single-use local handler, which makes
GCC load func_8007553C's address into $s2 at the entry as retail does; with the address in the
store it is loaded at the store. A temp that steers codegen (Section F), so open. Tried: a loop
around the wait (no change)
================
*/
void func_80068D1C( void )
{
    UnkCtx_80071C48 *ctx;
    s32 (*handler)( s32 state, UnkCtx_80071C48 *ctx );

    ctx = D_800D2DB8;
    handler = func_8007553C;
    if ( D_800D301C != -1 ) {
        func_80069604( 1, 0 );
        if ( D_800D301C != -1 ) {
            return;
        }
    }
    func_80069CE0( 1 );
    func_80067B5C( ctx );
    func_80067CB4();
    func_80067D60( ctx );
    func_800681C8( ctx );
    func_80068708( ctx );
    ctx->unk_0 = 0;
    ctx->unk_2 = 0;
    ctx->unk_4 = handler;
    func_8006C638( 2 );
    ctx->unk_752C = 0;
    ctx->unk_7528 = 0;
    D_8012D228.unk_1A |= 0x80;
    func_8006A63C( ctx );
    func_8002DB64( 1 );
    D_800D2CF4 = 0;
    D_800D2D78 = 0;
    D_800D2D2C = 0;
    D_800D2CF8 = 0;
    D_800D2D7C = 0;
    D_800D2CD8 = 0;
    D_800D2D5C = 0;
    D_800D2D40 = 0x40;
    D_800D2D54 = 0;
}
#endif

/*
================
func_80068E18

Sets up the quads of 13CAC's second D_800E1140 record as POLY_FT4s, both buffers
================
*/
void func_80068E18( void )
{
    s32 i;
    s32 j;

    for ( i = 0; i < 256; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            SetPolyFT4( &D_800E1140[1].unk_4[i].unk_0[j] );
        }
    }
}

/*
================
func_80068E98
================
*/
void func_80068E98( void )
{
    func_80067D30();
    func_8006A6E0();
    func_80068E18();
    D_800D2EAA = -1;
    D_800D2EC4 = 0xFE;
    DrawSync( 0 );
    D_8012D228.unk_1A &= ~0x80;
    D_800D2C50 &= ~0x40000000;
    func_80026838( 1 );
    func_80024C40( 0x40000000 );
}

/*
================
func_80068F20

The battle's frame with the buttons pad (kept in D_800D2CD0 and ctx->unk_7528, the new presses
in unk_752C): waits for the read of func_80068D1C first; in camera mode (D_800D2D78 0x80, left
with button 0x08000000) the buttons move the camera; in mode 0 runs the state handler, the
effects and the camera and light handlers, in mode 1 counts D_800D2E50 down. Returns pad
================
*/
s32 func_80068F20( u32 pad )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    D_800D2CD0 = pad;
    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return pad;
    }
    if ( D_800D301C != -1 ) {
        func_80068D1C();
        // R36: no value, as retail: $v0 is what func_80068D1C left
        return;
    }
    ctx->unk_752C = ~ctx->unk_7528 & pad;
    ctx->unk_7528 = pad;
    if ( D_800D2D78 & 0x80 ) {
        if ( pad & 0x08000000 ) {
            pad &= ~0x08000000;
            D_800D2D78 &= ~0x80;
        }
        func_8006BCCC( pad, ctx );
    }
    switch ( D_800D2D78 ) {
    case 0:
        if ( ( D_800D2C5C & 0x1 ) && ( pad & 0x08000000 ) ) {
            D_800D2D78 = 0x80;
        }
        ctx->unk_4( ctx->unk_2, ctx );
        func_800692DC();
        func_800A1F24( ctx );
        func_800885C8( ctx );
        func_80088804( ctx );
        func_80088AD4( ctx );
        func_8007A728( ctx, &ctx->unk_7024 );
        func_8007ACB0( ctx, &ctx->unk_7024 );
        func_8007B000( ctx );
        func_8007AFBC( ctx, &ctx->unk_6EE4 );
        func_80077A98( ctx );
        break;
    case 1:
        if ( --D_800D2E50 == 0 ) {
            D_800D2D78 = 0;
        }
        break;
    }
    if ( !( D_800D2C50 & 0x4 ) ) {
        if ( ( ctx->unk_0 & 0x8000 )
             || ( ( D_800D2C4E & 0x22 ) && ( pad & 0x04000A00 ) == 0x04000A00 ) ) {
            func_80068E98();
        }
    }
    return pad;
}

/*
================
func_80069128

With system flag 0x40000000 and the battle read done, draws the battle into the OTs ot[] of
buffer buf: the moves of the camera and the light are scaled down by 256 for the frame, the GTE
set up for the camera (func_8007790C), then the field, the parts, the models, the effects, the
numbers and the panels, and the moves scaled back up
================
*/
void func_80069128( u_long **ot, s32 buf )
{
    UnkCtx_80071C48 *ctx;
    SVECTOR         rot;
    SVECTOR         v;
    VECTOR          out;

    ctx = D_800D2DB8;
    if ( ( D_800D2C50 & 0x40000000 ) && D_800D301C == -1 ) {
        D_800D2E98 = D_800D2E18[buf];
        func_8006C58C( &ctx->unk_7024.unk_24[0], 0x100 );
        func_8006C58C( &ctx->unk_7024.unk_24[1], 0x100 );
        func_8006C58C( &ctx->unk_6EE4.unk_14, 0x100 );
        func_8007790C( ctx, &v, &out, &rot );
        func_80077D08( ot, buf, &v, &out );
        func_80078B18( ot, buf, &v, &out );
        func_800787E0( ot, buf, &v, &out );
        if ( ctx->unk_6D64 ) {
            func_80078280( ot, buf, &v, &out );
        }
        func_800784E4( ot, buf, &v, &out );
        func_800903C0( ot, buf );
        func_8006A718( ctx, ot, buf );
        func_8006B530( ctx, ot, buf );
        func_8006C54C( &ctx->unk_7024.unk_24[0], 0x100 );
        func_8006C54C( &ctx->unk_7024.unk_24[1], 0x100 );
        func_8006C54C( &ctx->unk_6EE4.unk_14, 0x100 );
        func_80088C70( ctx );
    }
}

/*
================
func_800692DC

Lists the effect records in use in D_8012D7C0, -1 after the last
================
*/
void func_800692DC( void )
{
    UnkEffect_800877E8 *effect;
    s32 n;
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        D_8012D7C0[i] = -1;
    }
    effect = D_800D2CDC;
    n = 0;
    for ( i = 0; i < 32; i++, effect++ ) {
        if ( effect->unk_0 != 0 ) {
            D_8012D7C0[n++] = i;
        }
    }
}

/*
================
func_8006933C

Steps the read of file id[i] (D_800D2EA0) into buf: mode 0 polls, mode 1 advances the state
D_800D2A2C. Returns 1 once the file is in (state 99)
================
*/
s32 func_8006933C( s32 mode, s32 i, s32 offset, u_long *buf, s32 size )
{
    s32 done;
    s32 ret;

    done = 0;
    switch ( mode ) {
    case 0:
        switch ( D_800D2A2C ) {
        case 1:
            if ( func_800233B0( 0 ) < 0 ) {
                D_800D2A2C = 5;
            } else {
                D_800D2A2C = 3;
            }
            break;
        case 2:
            D_800D2A2C = 4;
            break;
        }
        break;
    case 1:
        switch ( D_800D2A2C ) {
        case 0:
            D_800D2A2C = 1;
            func_800234C0( &D_800D2EA0[i], offset );
            break;
        case 1:
            ret = func_80023314();
            if ( ret < 0 ) {
                D_800D2A2C--;
            } else if ( ret == 0 ) {
                func_8002356C( &D_800D2EA0[i], buf, size );
                D_800D2A2C++;
            }
            break;
        case 2:
            ret = func_8002338C();
            if ( ret < 0 ) {
                D_800D2A2C = 0;
            } else if ( ret == 0 ) {
                D_800D2A2C = 99;
            }
            break;
        case 3:
            func_8002356C( &D_800D2EA0[i], buf, size );
            D_800D2A2C++;
            // fall through
        case 4:
            if ( func_800233B0( 1 ) < 0 ) {
                do {
                    do {
                        func_800234C0( &D_800D2EA0[i], offset );
                    } while ( func_800233B0( 0 ) < 0 );
                    func_8002356C( &D_800D2EA0[i], buf, size );
                } while ( func_800233B0( 1 ) < 0 );
            } else {
                D_800D2A2C = 99;
            }
            break;
        case 5:
            do {
                do {
                    func_800234C0( &D_800D2EA0[i], offset );
                } while ( func_800233B0( 0 ) < 0 );
                func_8002356C( &D_800D2EA0[i], buf, size );
            } while ( func_800233B0( 1 ) < 0 );
            break;
        case 99:
            done = 1;
            break;
        }
        break;
    }
    return done;
}

/*
================
func_80069604

Loads one of the battle's files, by kind: 1 the field (D_800D2EC4) to 0x80183000, 2 and 5 the
monsters to 0x801A3000 (file 2 with D_8010DFB8's variable 19 set, else 1), 3 and 4 the two
parts of D_800D2EAA's file to 0x801D0000 and 0x801D0800, 6 the summon place D_800D2EB4, 7 file
D_800D2EB6 + 5 to 0x8017C000. With D_800D2C4E bit 0x80 the file is read from the disc a step
per call (func_8006933C; kind 1 by its own state D_800D301C), and kind 10 * k first polls the
read in progress; without it kind 10 * k copies the file from the development kit's memory at
0x80200000.. or reads it by name (func_800236A0). cont 0 starts a new read. Returns 1 once
the file is in; func_80090540 runs when a kind 6 or 7 read has just finished
================
*/
s32 func_80069604( s32 kind, s32 cont )
{
    char    path[2][100];
    s32     done;
    s32     state;
    s32     ret;
    s32     n;          // RULE-EXCEPTION: R30, the file number of kinds 2 and 5 and the offset
                        // of the others: retail builds the file number in $a2, the offset's
                        // register, and copies it to $a1 for the call (a local of its own
                        // goes straight to $a1)
    s32     size;

    done = 0;
    if ( cont == 0 ) {
        D_800D2A2C = 0;
    }
    state = D_800D2A2C;
    switch ( kind ) {
    case 1:
        D_800D2A2C = 0;
        n = D_800D2EC4 * 0x3A000;
        if ( D_800D2C4E & 0x80 ) {
            switch ( D_800D301C ) {
            case 0:
                func_800234C0( D_800D2EA0, n );
                D_800D301C++;
                break;
            case 1:
                ret = func_80023314();
                if ( ret < 0 ) {
                    D_800D301C--;
                } else if ( ret == 0 ) {
                    func_8002356C( D_800D2EA0, (u_long *)0x80183000, 0x3A000 );
                    D_800D301C++;
                }
                break;
            case 2:
                ret = func_8002338C();
                if ( ret < 0 ) {
                    D_800D301C = 0;
                } else if ( ret == 0 ) {
                    done = 1;
                    D_800D301C = -1;
                }
                break;
            }
        } else {
            memcpy( (void *)0x80183000, (void *)0x80200000, 0x3A000 );
            D_800D301C = -1;
        }
        break;
    case 20:
    case 50:
        if ( D_800D2C4E & 0x80 ) {
            done = func_8006933C( 0, 0, 0, NULL, 0 );
        } else {
            if ( kind == 50 ) {
                memcpy( (void *)0x801A3000, (void *)0x80280000, 0x2D000 );
            } else {
                memcpy( (void *)0x801A3000, (void *)0x80280000, 0x35800 );
            }
            break;
        }
        // fall through
    case 2:
    case 5:
        if ( kind == 5 || kind == 50 ) {
            size = 0x2D000;
        } else {
            size = 0x35800;
        }
        n = 1;
        if ( D_8010DFB8.unk_0[19].n != 0 ) {
            n = 2;
        }
        if ( D_800D2C4E & 0x80 ) {
            done = func_8006933C( 1, n, 0, (u_long *)0x801A3000, size );
        }
        break;
    case 30:
        if ( D_800D2C4E & 0x80 ) {
            func_8006933C( 0, 0, 0, NULL, 0 );
        } else {
            memcpy( (void *)0x801D0000, (void *)0x80300000, 0x20000 );
            break;
        }
        // fall through
    case 3:
        n = D_800D2EAA * 0x47800;
        if ( D_800D2C4E & 0x80 ) {
            done = func_8006933C( 1, 3, n, (u_long *)0x801D0000, 0x20000 );
        }
        break;
    case 40:
        if ( D_800D2C4E & 0x80 ) {
            func_8006933C( 0, 0, 0, NULL, 0 );
        } else {
            memcpy( (void *)0x801D0800, (void *)0x80380000, 0x27800 );
            break;
        }
        // fall through
    case 4:
        n = D_800D2EAA * 0x47800 + 0x20000;
        if ( D_800D2C4E & 0x80 ) {
            done = func_8006933C( 1, 3, n, (u_long *)0x801D0800, 0x27800 );
        }
        break;
    case 60:
        if ( D_800D2C4E & 0x80 ) {
            func_8006933C( 0, 0, 0, NULL, 0 );
        } else {
            strcpy( path[0], D_800C8D68[D_800D2EB4] );
            strcpy( path[1], "BATL\\BIN\\" );
            strcat( path[1], D_800C8D68[D_800D2EB4] + 1 );
            func_800236A0( path[0], D_800C7614[0], (void *)0x801A3000, 0x2000 );
            func_800236A0( path[1], D_800C7614[2], (void *)0x801A5000, 0x2B000 );
        }
        // fall through
    case 6:
        n = D_800D2EB4 * 0x2D000;
        if ( D_800D2C4E & 0x80 ) {
            done = func_8006933C( 1, 4, n, (u_long *)0x801A3000, 0x2D000 );
            if ( D_800D2A2C == 99 && state != D_800D2A2C ) {
                func_80090540();
            }
        } else if ( kind == 60 ) {
            func_80090540();
        }
        break;
    case 70:
        if ( D_800D2C4E & 0x80 ) {
            func_8006933C( 0, 0, 0, NULL, 0 );
        } else {
            func_800236A0( D_800C8D34[D_800D2DB0], D_800C7614[0], (void *)0x8017C000, 0x7000 );
        }
        // fall through
    case 7:
        n = D_800D2EA8 * 0x7000;
        if ( D_800D2C4E & 0x80 ) {
            done = func_8006933C( 1, D_800D2EB6 + 5, n, (u_long *)0x8017C000, 0x7000 );
            if ( D_800D2A2C == 99 && state != D_800D2A2C ) {
                func_80090540();
            }
        } else if ( kind == 70 ) {
            func_80090540();
        }
        break;
    }
    return done;
}

/*
================
func_80069CE0

Loads one part of the battle's images to VRAM, by kind: each area of .data names a CLUT row
(unk_4, unk_6) and an image place (unk_0, unk_2) and the file ids of both (unk_8, unk_A) of one
kind of func_8006760C. Kind 1: the areas D_800C8DBC (2 steps), D_800C8DC8 (4), D_800C8DD4 (2)
of kind 1, and keeps D_800C8DE0 in D_800DCA28[0]; kind 2: three steps of kind 2 from there and
D_800C8DEC into D_800DCA28[1] (D_800D2A30 99 when called again out of turn); kind 3: the six
slots of the battle file (D_800D2FB0) of kind 3 from there, by their sizes; kind 4: D_800C8DF8
of kind 6; kind 7: D_800C8DF8 with the entry D_800D2DC4's ids of kind 5. Returns 1 once kinds
2..4 and 7 are done
================
*/
s32 func_80069CE0( s32 kind )
{
    UnkArea_80069CE0 area0;
    UnkArea_80069CE0 area1;
    UnkArea_80069CE0 area2;
    UnkArea_80069CE0 area;
    RECT             rect;
    UnkArea_80069CE0 *pa;
    s32              i;
    s32              done;

    done = 0;
    switch ( kind ) {
    case 1:
        D_800D2A30 = 0;
        area0 = D_800C8DBC;
        pa = &area0;
        for ( i = 0; i < 2; i++ ) {
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            DrawSync( 0 );
            LoadImage( &rect, func_8006760C( 1, pa->unk_8 ) );
            setRECT( &rect, pa->unk_0, pa->unk_2, 0x40, 0x100 );
            func_80064958( &rect, (u8 *)func_8006760C( 1, pa->unk_A ) );
            pa->unk_6++;
            pa->unk_0 += 0x40;
            pa->unk_8 += 2;
            pa->unk_A += 2;
        }
        area1 = D_800C8DC8;
        pa = &area1;
        for ( i = 0; i < 4; i++ ) {
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            DrawSync( 0 );
            LoadImage( &rect, func_8006760C( 1, pa->unk_8 ) );
            setRECT( &rect, pa->unk_0, pa->unk_2, 0x40, 0x100 );
            func_80064958( &rect, (u8 *)func_8006760C( 1, pa->unk_A ) );
            pa->unk_6++;
            pa->unk_0 += 0x40;
            pa->unk_8 += 2;
            pa->unk_A += 2;
        }
        area2 = D_800C8DD4;
        pa = &area2;
        for ( i = 0; i < 2; i++ ) {
            setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
            DrawSync( 0 );
            LoadImage( &rect, func_8006760C( 1, pa->unk_8 ) );
            setRECT( &rect, pa->unk_0, pa->unk_2, 0x40, 0x100 );
            func_80064958( &rect, (u8 *)func_8006760C( 1, pa->unk_A ) );
            pa->unk_6++;
            pa->unk_0 += 0x40;
            pa->unk_8 += 2;
            pa->unk_A += 2;
        }
        D_800DCA28[0] = D_800C8DE0;
        return done;
    case 2:
        pa = &D_800DCA28[0];
        switch ( D_800D2A30 ) {
        case 0:
            for ( i = 0; i < 3; i++ ) {
                setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
                DrawSync( 0 );
                LoadImage( &rect, func_8006760C( 2, pa->unk_8 ) );
                setRECT( &rect, pa->unk_0, pa->unk_2, 0x40, 0x100 );
                func_80064958( &rect, (u8 *)func_8006760C( 2, pa->unk_A ) );
                pa->unk_0 += 0x40;
                pa->unk_A += 1;
                pa->unk_6++;
                pa->unk_8 += 4;
            }
            D_800D2A30++;
            // fall through
        case 1:
            D_800D2A30 = 0;
            D_800DCA28[1] = D_800C8DEC;
            done = 1;
            break;
        default:
            D_800DCA28[1] = D_800C8DEC;
            D_800D2A30 = 99;
            done = 1;
            break;
        }
        break;
    case 3:
        pa = &D_800DCA28[1];
        if ( D_800D2A30 == 0 ) {
            for ( i = 0; i < 6; i++ ) {
                switch ( D_800D2FB0->unk_0[i] ) {
                case 1:
                    setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
                    DrawSync( 0 );
                    LoadImage( &rect, func_8006760C( 3, pa->unk_8 ) );
                    setRECT( &rect, pa->unk_0, pa->unk_2, 0x40, 0x100 );
                    func_80064958( &rect, (u8 *)func_8006760C( 3, pa->unk_A ) );
                    pa->unk_0 += 0x40;
                    pa->unk_6++;
                    pa->unk_A += 2;
                    break;
                case 2:
                    setRECT( &rect, pa->unk_4, pa->unk_6, 0x100, 1 );
                    DrawSync( 0 );
                    LoadImage( &rect, func_8006760C( 3, pa->unk_8 ) );
                    setRECT( &rect, pa->unk_0, pa->unk_2, 0x80, 0x100 );
                    func_80064958( &rect, (u8 *)func_8006760C( 3, pa->unk_A ) );
                    pa->unk_0 += 0x80;
                    pa->unk_6 += 2;
                    pa->unk_A += 2;
                    break;
                }
                pa->unk_8 += 2;
            }
            D_800D2A30++;
        }
        D_800D2A30 = 0;
        done = 1;
        break;
    case 4:
        area = D_800C8DF8;
        D_800D2A30 = 0;
        setRECT( &rect, area.unk_4, area.unk_6, 0x100, 1 );
        DrawSync( 0 );
        LoadImage( &rect, func_8006760C( 6, area.unk_8 ) );
        setRECT( &rect, area.unk_0, area.unk_2, 0x80, 0x100 );
        func_80064958( &rect, (u8 *)func_8006760C( 6, area.unk_A ) );
        area.unk_6 += 2;
        area.unk_0 += 0x80;
        area.unk_A += 2;
        area.unk_8 += 2;
        done = 1;
        break;
    case 7:
        area = D_800C8DF8;
        done = 1;
        D_800D2A30 = 0;
        setRECT( &rect, area.unk_4, area.unk_6, 0x100, 1 );
        DrawSync( 0 );
        LoadImage( &rect, func_8006760C( 5, D_800D2DC4->unk_2[1] ) );
        setRECT( &rect, area.unk_0, area.unk_2, 0x40, 0x100 );
        func_80064958( &rect, (u8 *)func_8006760C( 5, D_800D2DC4->unk_2[2] ) );
        area.unk_6 += 1;
        area.unk_0 += 0x40;
        area.unk_A += 1;
        area.unk_8 += 1;
        break;
    }
    return done;
}

/*
================
func_8006A590

Sets up the panels of D_80104C88 (at 24, 24, 272 x 32, flags 10) and D_80114CD0 (at 0, 200,
320 x 32, flags 11)
================
*/
void func_8006A590( void )
{
    UnkStruct_80114CD0 *box;

    box = &D_80104C88;
    box->unk_1C.x = 24;
    box->unk_1C.y = 24;
    box->unk_1C.w = 272;
    box->unk_1C.h = 32;
    func_8005529C( &box->unk_4, 0, &box->unk_1C, 10 );
    box = &D_80114CD0;
    box->unk_1C.x = 0;
    box->unk_1C.y = 200;
    box->unk_1C.w = 320;
    box->unk_1C.h = 32;
    func_8005529C( &box->unk_4, 0, &box->unk_1C, 11 );
}

/*
================
func_8006A63C

Opens the panels of D_80104C88 and D_80114CD0 again and clears their unk_0 and unk_24; after
each, frees ctx's eleven number records
================
*/
void func_8006A63C( UnkCtx_80071C48 *ctx )
{
    UnkStruct_80114CD0 *box;
    s32 i;

    box = &D_80104C88;
    func_8005530C( &box->unk_4, &box->unk_1C, 10 );
    box->unk_0 = 0;
    box->unk_24 = 0;
    for ( i = 0; i < 11; i++ ) {
        ctx->unk_7120[i].unk_0 = 0;
    }
    box = &D_80114CD0;
    func_8005530C( &box->unk_4, &box->unk_1C, 11 );
    box->unk_0 = 0;
    box->unk_24 = 0;
    for ( i = 0; i < 11; i++ ) {
        ctx->unk_7120[i].unk_0 = 0;
    }
}

/*
================
func_8006A6E0

Closes the panels of D_80104C88 and D_80114CD0 (func_8005537C)
================
*/
void func_8006A6E0( void )
{
    func_8005537C( &D_80104C88.unk_4 );
    func_8005537C( &D_80114CD0.unk_4 );
}

/*
================
func_8006A718

Draws the two battle panels into ot[4] of main()'s OTs: D_80104C88 (while unk_24 counts down;
flag 0x2 holds it at 127) with its text centred by width unk_28 (or 248 from x 8) and, with
flag 0x4, the icon of entry unk_3 beside it, closed by flag 0x1 when ctx->unk_752C has 0x80;
then D_80114CD0 over a grey semi-transparent backdrop (buffer buf's second D_800EB948)
================
*/
void func_8006A718( UnkCtx_80071C48 *ctx, u_long **ot, s32 buf )
{
    UnkStruct_80114CD0  *box;
    POLY_G4             *prim;
    u_long              *o;
    s32                 tx;             // the text's x
    s32                 w;
    s32                 x;
    s32                 y;
    s32                 n;

    box = &D_80104C88;
    if ( box->unk_0 ) {
        if ( box->unk_2 & 0x2 ) {
            box->unk_24 = 127;
        }
        if ( box->unk_24 ) {
            o = ot[4];
            func_80057ADC( o, &box->unk_4 );
            w = box->unk_28;
            if ( w < 0 ) {
                tx = 8;
                w = 248;
            } else {
                tx = ( 256 - w ) / 2 + 8;
            }
            func_80057310( tx, 10, w, 12, 0, 244, 0x3C0, 0x10F );
            func_80057424( 0x100, 0x1F4 );
            if ( box->unk_2 & 0x4 ) {
                n = box->unk_3;
                func_80057310( tx - 6, 10, 12, 12, n % 20 * 12, n / 20 * 12,
                               D_80011C3C[n]->unk_0 * 16, 0x1F3 );
                func_80057424( 0x340, 0x100 );
            }
            func_800555A8( &box->unk_4, o, buf, 0 );
            if ( --box->unk_24 == 0 ) {
                box->unk_0 = 0;
            }
        } else {
            box->unk_0 = 0;
        }
        if ( box->unk_0 != 1 && ( box->unk_2 & 0x1 ) && ( ctx->unk_752C & 0x80 ) ) {
            box->unk_24 = 0;
            box->unk_0 = 0;
        }
        if ( box->unk_0 == 1 ) {
            box->unk_0++;
        }
    }
    box = &D_80114CD0;
    if ( box->unk_0 ) {
        prim = &D_800EB948[buf][1];
        x = D_80134268.unk_8 + box->unk_4.unk_8.x;
        y = D_80134268.unk_A + box->unk_4.unk_8.y;
        SetSemiTrans( prim, 1 );
        setRGB0( prim, 0x20, 0x20, 0x20 );
        setRGB1( prim, 0x20, 0x20, 0x20 );
        setRGB2( prim, 0x20, 0x20, 0x20 );
        setRGB3( prim, 0x20, 0x20, 0x20 );
        setXYWH( prim, x, y, box->unk_4.unk_8.w, box->unk_4.unk_8.h );
        o = ot[4];
        func_800711E0( &box->unk_4, o, buf );
        addPrim( o, prim );
        func_8006DD40( o, 2 );
        func_800555A8( &box->unk_4, o, buf, 0 );
    }
}

/*
================
func_8006AAB4

Sets prim up as sprite i of num: its texture rectangle and its place, at the neutral colour
================
*/
POLY_FT4 *func_8006AAB4( UnkNum_8007DDBC *num, s32 i, POLY_FT4 *prim )
{
    POLY_FT4 *next;     // BUG: never set; the callers drop the result

    SetPolyFT4( prim );
    SetSemiTrans( prim, 0 );
    SetShadeTex( prim, 0 );
    setUVWH( prim, num->unk_8[i].unk_0, num->unk_8[i].unk_2, num->unk_8[i].unk_4,
             num->unk_8[i].unk_6 );
    setXYWH( prim, num->unk_30[i], num->unk_3A[i], num->unk_8[i].unk_4, num->unk_8[i].unk_6 );
    setRGB0( prim, 0x80, 0x80, 0x80 );
    return next;
}

/*
================
func_8006AC30

Stacks the n number records in list (kind 0: the party's, 1: the others') so that they do not
cover each other: takes the box of their D_800D2C3C records on screen (kind 1 first projects
every live unit again, lifted to the mean height of the units), then gives each record a y
offset in D_800DCA58: to the box's mean y when the box is flat, minus the records before it on
the same unit (D_800DCA40), and a sway along the depth (rcos of its place in the box)
================
*/
void func_8006AC30( UnkCtx_80071C48 *ctx, u8 *list, u8 n, s32 kind )
{
    SVECTOR             pos;
    SVECTOR             box[2] = { { 320, 240, 0x800, 0 }, { 0, 0, 0, 0 } };  // min, max of
                                    // x, y and the depth; pad: the sums of y and the heights
    long                p;
    long                flag;
    UnkNum_8007DDBC     *num;
    UnkObj_8008E14C     *obj;
    UnkGroup_80071C48   *group;
    UnkUnit_80071C48    *unit;
    s32                 count;
    s32                 dy;
    s32                 avg;
    s32                 dz;
    s32                 step;
    s32                 scale;
    s32                 angle;
    s32                 i;
    s32                 j;

    if ( kind == 0 ) {
        for ( i = 0; i < n; i++ ) {
            num = &ctx->unk_7120[list[i]];
            obj = &D_800D2C3C[num->unk_58];
            if ( obj->unk_54.xy.vx < box[0].vx ) {
                box[0].vx = obj->unk_54.xy.vx;
            }
            if ( obj->unk_54.xy.vx > box[1].vx ) {
                box[1].vx = obj->unk_54.xy.vx;
            }
            if ( obj->unk_54.xy.vy < box[0].vy ) {
                box[0].vy = obj->unk_54.xy.vy;
            }
            if ( obj->unk_54.xy.vy > box[1].vy ) {
                box[1].vy = obj->unk_54.xy.vy;
            }
            if ( obj->unk_58 < box[0].vz ) {
                box[0].vz = obj->unk_58;
            }
            if ( obj->unk_58 > box[1].vz ) {
                box[1].vz = obj->unk_58;
            }
            box[0].pad += obj->unk_54.xy.vy;
        }
        count = n;
    } else {
        count = 0;
        for ( i = 0; i < ctx->unk_50; i++ ) {
            group = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < group->unk_A; j++ ) {
                unit = &group->unk_1C[group->unk_C[j]];
                obj = &D_800D2C3C[unit->unk_1D0];
                if ( obj->unk_0.unk_1C.vy != 0 ) {
                    count++;
                    box[1].pad += obj->unk_4C.vy
                                  + ( obj->unk_0.unk_C.vy << 12 ) / obj->unk_0.unk_1C.vy;
                }
            }
        }
        if ( count == 0 ) {
            count = 1;
        }
        avg = box[1].pad / count;
        for ( i = 0; i < ctx->unk_50; i++ ) {
            group = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < group->unk_A; j++ ) {
                unit = &group->unk_1C[group->unk_C[j]];
                obj = &D_800D2C3C[unit->unk_1D0];
                if ( obj->unk_0.unk_1C.vy != 0 ) {
                    SetRotMatrix( &D_8012DBA8[unit->unk_1D0].unk_20 );
                    SetTransMatrix( &D_8012DBA8[unit->unk_1D0].unk_0 );
                    pos.vx = obj->unk_4C.vx;
                    pos.vy = ( -obj->unk_0.unk_C.vy << 12 ) / obj->unk_0.unk_1C.vy
                             + ( avg << 12 ) / obj->unk_0.unk_1C.vy;
                    pos.vz = obj->unk_4C.vz;
                    obj->unk_58 = RotTransPers( &pos, &obj->unk_54.sxy, &p, &flag );
                    if ( obj->unk_54.xy.vx < box[0].vx ) {
                        box[0].vx = obj->unk_54.xy.vx;
                    }
                    if ( obj->unk_54.xy.vx > box[1].vx ) {
                        box[1].vx = obj->unk_54.xy.vx;
                    }
                    if ( obj->unk_54.xy.vy < box[0].vy ) {
                        box[0].vy = obj->unk_54.xy.vy;
                    }
                    if ( obj->unk_54.xy.vy > box[1].vy ) {
                        box[1].vy = obj->unk_54.xy.vy;
                    }
                    if ( obj->unk_58 < box[0].vz ) {
                        box[0].vz = obj->unk_58;
                    }
                    if ( obj->unk_58 > box[1].vz ) {
                        box[1].vz = obj->unk_58;
                    }
                    box[0].pad += obj->unk_54.xy.vy;
                }
            }
        }
    }
    avg = box[0].pad / count;
    dy = box[1].vy - box[0].vy;
    dz = box[1].vz - box[0].vz;
    if ( dz != 0 ) {
        if ( n < 4 ) {
            step = dz / 6;
        } else if ( n < 8 ) {
            step = dz / 5;
        } else {
            step = dz / 4;
        }
    } else {
        step = 0;
    }
    for ( i = 0; i < n; i++ ) {
        num = &ctx->unk_7120[list[i]];
        obj = &D_800D2C3C[num->unk_58];
        // BUG: scale keeps the previous record's value (or none) when unk_58 is 0
        if ( obj->unk_58 != 0 ) {
            scale = 0x4000 / obj->unk_58;
        }
        if ( scale < 0x40 ) {
            scale = 0x40;
        }
        if ( scale > 0x80 ) {
            scale = 0x80;
        }
        scale /= 5;
        if ( dz != 0 ) {
            angle = ( ( obj->unk_58 - box[0].vz ) << 11 ) / dz - 0x800;
        } else {
            angle = 0;
        }
        if ( dy < step ) {
            D_800DCA58[list[i]] = avg - obj->unk_54.xy.vy;
        } else {
            D_800DCA58[list[i]] = 0;
        }
        D_800DCA58[list[i]] += -scale * ( D_800DCA40[num->unk_58].unk_0 - 1 );
        D_800DCA58[list[i]] += scale * D_800DCA40[num->unk_58].unk_1;
        D_800DCA40[num->unk_58].unk_1++;
        D_800DCA58[list[i]] += -rcos( angle ) * step / 4096;
    }
}

/*
================
func_8006B530

Draws the number records ctx->unk_7120 into ot[4] of main()'s OTs (sprites from D_800D2D68):
first counts the live ones per D_800D2C3C record (D_800DCA40) and lists them, the party's
(records 0..2, units in D_80134BD8) and the others', for func_8006AC30 to stack; then kind 0
fades out by 0x10 a frame, kinds 4..6 are drawn at their record's screen position, scaled by
the record's depth (0x4000 / unk_58, 0x40..0x80) and grown by unk_4E, each sprite turning
about its middle by unk_44 (CLUT row 13, 14 for kind 5, the font's for kind 6)
================
*/
void func_8006B530( UnkCtx_80071C48 *ctx, u_long **ot, s32 buf )
{
    s32             i;
    s32             clut;
    UnkObj_8008E14C *obj;
    UnkNum_8007DDBC *num;
    POLY_FT4        *prim;
    s32             flags;
    s32             scale;
    s32             x;
    s32             y;
    s32             w;
    s32             h;
    s32             half;
    s32             c;
    s32             j;
    s32             k;

    flags = 0;
    for ( i = 0; i < 11; i++ ) {
        D_800DCA40[i].unk_0 = D_800DCA40[i].unk_1 = 0;
    }
    D_800D2A3C = 0;
    D_800D2A38 = 0;
    for ( i = 0; i < 11; i++ ) {
        num = &ctx->unk_7120[i];
        obj = &D_800D2C3C[num->unk_58];
        if ( num->unk_0 != 0 && obj->unk_58 > 0 ) {
            D_800DCA40[num->unk_58].unk_0++;
            if ( num->unk_58 < 3 ) {
                for ( k = 0; k < D_800D2E68; k++ ) {
                    if ( i == D_80134BD8.unk_0[k] ) {
                        break;
                    }
                }
                if ( k < D_800D2E68 ) {
                    D_800D2A40[D_800D2A38] = i;
                    D_800D2A38++;
                    flags |= 0x1;
                }
            } else {
                D_800D2A44[D_800D2A3C] = i;
                D_800D2A3C++;
                flags |= 0x2;
            }
        }
    }
    if ( flags & 0x1 ) {
        func_8006AC30( ctx, D_800D2A40, D_800D2A38, 0 );
    }
    if ( flags & 0x2 ) {
        func_8006AC30( ctx, D_800D2A44, D_800D2A3C, 1 );
    }

    prim = D_800D2D68[buf];
    for ( i = 0; i < 11; i++ ) {
        num = &ctx->unk_7120[i];
        if ( num->unk_0 == 0 ) {
            continue;
        }
        switch ( num->unk_4 ) {
        case 0:
            if ( num->unk_4E != 0 ) {
                num->unk_4E -= 0x10;
            }
            if ( num->unk_0 == 1 && num->unk_4E == 0 && --num->unk_54 == 0 ) {
                num->unk_0 = 0;
            }
            for ( j = 0; j < num->unk_50; j++ ) {
                func_8006AAB4( num, j, prim );
                prim->clut = GetClut( 0x3E0, 0x10A );
                prim->tpage = GetTPage( 0, 1, 0x380, 0x100 );
                addPrim( ot[4], prim );
                prim++;
            }
            break;
        case 4:
        case 5:
        case 6:
            obj = &D_800D2C3C[num->unk_58];
            if ( obj->unk_58 > 0 ) {
                clut = 13;
                if ( num->unk_4 == 5 ) {
                    clut = 14;
                }
                for ( j = 0; j < num->unk_50; j++ ) {
                    func_8006AAB4( num, j, prim );
                    scale = 0;
                    if ( obj->unk_58 != 0 ) {
                        scale = 0x4000 / obj->unk_58;
                    }
                    if ( scale < 0x40 ) {
                        scale = 0x40;
                    }
                    if ( scale > 0x80 ) {
                        scale = 0x80;
                    }
                    scale = scale * num->unk_4E / 16;
                    x = num->unk_30[j] * scale / 64 + obj->unk_54.xy.vx;
                    y = num->unk_3A[j] * scale / 64 + obj->unk_54.xy.vy;
                    w = num->unk_8[j].unk_4 * scale / 64;
                    h = num->unk_8[j].unk_6 * scale / 64;
                    half = w / 2;
                    c = half * rcos( num->unk_44[j] * 16 ) / 4096;
                    x = x + half - c;
                    setXY4( prim, x, y + D_800DCA58[i], x + c * 2, y + D_800DCA58[i],
                            x, y + D_800DCA58[i] + h, x + c * 2, y + D_800DCA58[i] + h );
                    if ( num->unk_4 == 6 ) {
                        prim->clut = GetClut( 0x3C0, D_800C75C8[D_800D2558] + 0x100 );
                        prim->tpage = GetTPage( 0, 1, 0x3C0, 0x100 );
                    } else {
                        prim->clut = GetClut( 0x3E0, clut + 0x100 );
                        prim->tpage = GetTPage( 0, 1, 0x380, 0x100 );
                    }
                    addPrim( ot[4], prim );
                    prim++;
                    if ( ( num->unk_44[j] += 16 ) > 0 ) {
                        num->unk_44[j] = 0;
                    }
                    if ( ( num->unk_4E += 2 ) > 16 ) {
                        num->unk_4E = 16;
                    }
                }
            }
            if ( num->unk_0 == 1 && --num->unk_54 == 0 ) {
                num->unk_0 = 0;
            }
            break;
        }
    }
}

/*
================
func_8006BCCC

Moves the camera by the buttons in pad, unless system flag 0x4 is set: bits 0x1..0x200 move the
point of ctx->unk_7024.unk_24[0], bits 0x10..0x800 the one of ctx->unk_7024.unk_24[1], by
ctx->unk_7520 / 32 per frame; both of 0xC00 put unk_7024.unk_24[1] back at unk_7024.unk_4[1]
================
*/
void func_8006BCCC( s32 pad, UnkCtx_80071C48 *ctx )
{
    VECTOR  pos;    // R36: declared, unused; EU (cdk) keeps the same 0x10 (make eucheck: source)
    s32     step;

    if ( !( D_800D2C50 & 0x4 ) ) {
        step = ctx->unk_7520 / 32;
        if ( pad & 0x1 ) {
            ctx->unk_7024.unk_24[0].unk_2C.vz += step << 8;
        }
        if ( pad & 0x2 ) {
            ctx->unk_7024.unk_24[0].unk_2C.vz -= step << 8;
        }
        if ( pad & 0x4 ) {
            ctx->unk_7024.unk_24[0].unk_2C.vx -= step << 8;
        }
        if ( pad & 0x8 ) {
            ctx->unk_7024.unk_24[0].unk_2C.vx += step << 8;
        }
        if ( pad & 0x100 ) {
            ctx->unk_7024.unk_24[0].unk_2C.vy -= step << 8;
        }
        if ( pad & 0x200 ) {
            ctx->unk_7024.unk_24[0].unk_2C.vy += step << 8;
        }
        step = ctx->unk_7520 / 32;
        if ( pad & 0x10 ) {
            ctx->unk_7024.unk_24[1].unk_2C.vz += step << 8;
        }
        if ( pad & 0x20 ) {
            ctx->unk_7024.unk_24[1].unk_2C.vz -= step << 8;
        }
        if ( pad & 0x40 ) {
            ctx->unk_7024.unk_24[1].unk_2C.vx -= step << 8;
        }
        if ( pad & 0x80 ) {
            ctx->unk_7024.unk_24[1].unk_2C.vx += step << 8;
        }
        if ( pad & 0x400 ) {
            ctx->unk_7024.unk_24[1].unk_2C.vy -= step << 8;
        }
        if ( pad & 0x800 ) {
            ctx->unk_7024.unk_24[1].unk_2C.vy += step << 8;
        }
        if ( ( pad & 0xC00 ) == 0xC00 ) {
            func_8006CF34( &ctx->unk_7024.unk_24[1], &ctx->unk_7024.unk_4[1] );
        }
    }
}

/*
================
func_8006BE7C

With system flag 0x40000000, prints the battle's D_800D2EAA, D_800D2EC4 and D_800D2E74 and the two
camera points (ctx->unk_7024.unk_24[0] and unk_7024.unk_24[1]) into ot from prim; returns the next
free primitive. The distance and the two angles between the points are computed and dropped
================
*/
void *func_8006BE7C( u_long *ot, void *prim )
{
    UnkCtx_80071C48     *ctx;
    UnkMove_8006C250    move;

    ctx = D_800D2DB8;
    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return prim;
    }
    move.unk_C = ctx->unk_7024.unk_24[1].unk_2C;
    move.unk_1C = ctx->unk_7024.unk_24[0].unk_2C;
    func_8006CFF4( &move );
    func_8006C6A0( move.unk_C.vz, move.unk_C.vx, move.unk_1C.vz, move.unk_1C.vx );
    func_8006C6A0( move.unk_1C.vz, move.unk_1C.vx, move.unk_C.vz, move.unk_C.vx );
    prim = func_800647A0( 6, 12, ot, prim, "%3d,%2d %2d\n", D_800D2EAA, D_800D2EC4, D_800D2E74 );
    return func_800647A0( 6, 188, ot, prim, "(%d,%d,%d[%d,%d,%d",
                          ctx->unk_7024.unk_24[0].unk_2C.vx / 256,
                          ctx->unk_7024.unk_24[0].unk_2C.vy / 256,
                          ctx->unk_7024.unk_24[0].unk_2C.vz / 256,
                          ctx->unk_7024.unk_24[1].unk_2C.vx / 256,
                          ctx->unk_7024.unk_24[1].unk_2C.vy / 256,
                          ctx->unk_7024.unk_24[1].unk_2C.vz / 256 );
}

/*
================
func_8006C04C
================
*/
void func_8006C04C( void )
{
}

/*
================
func_8006C054
================
*/
s32 func_8006C054( s32 range, s32 chance )
{
    if ( range < chance ) {
        return 1;
    }
    if ( chance > 0 ) {
        return rand() % range < chance;
    }
    return 0;
}

/*
================
func_8006C0D8

Picks an index by weight: weights[0..n-1] add up to total
================
*/
s32 func_8006C0D8( s32 *weights, s32 n, s32 total )
{
    s32 sum;
    s32 r;
    s32 i;

    r = rand() % total;
    sum = 0;
    for ( i = 0; i < n; i++ ) {
        sum += weights[i];
        if ( r < sum ) {
            return i;
        }
    }
    return n - 1;
}

/*
================
func_8006C180

value moved by a random amount below percent % of it: down if dir < 0, up if dir > 0, either
way at random if dir is 0
================
*/
s32 func_8006C180( s32 value, s32 percent, s32 dir )
{
    s32 range;
    s32 r;

    range = value * percent / 100;
    if ( range == 0 ) {
        return value;
    }
    r = rand() % range;
    if ( dir == 0 ) {
        dir = -1;
        if ( rand() & 1 ) {
            dir = 1;
        }
    }
    if ( dir < 0 ) {
        return value - r;
    } else if ( dir > 0 ) {
        return value + r;
    }
    // R36: no return for dir 0, which cannot happen here (it was set above); retail leaves
    // value - r in $v0, as this does
}

/*
================
func_8006C250

Steps a linear move from unk_1C towards unk_C into unk_2C; returns the frames that were left
================
*/
s32 func_8006C250( UnkMove_8006C250 *move )
{
    s32 left;

    if ( move->unk_4 < 0 ) {
        move->unk_4 = 0;
    }
    move->unk_2C.vx = move->unk_1C.vx
                         + ( move->unk_C.vx - move->unk_1C.vx ) * move->unk_4 / move->unk_0;
    move->unk_2C.vy = move->unk_1C.vy
                         + ( move->unk_C.vy - move->unk_1C.vy ) * move->unk_4 / move->unk_0;
    move->unk_2C.vz = move->unk_1C.vz
                         + ( move->unk_C.vz - move->unk_1C.vz ) * move->unk_4 / move->unk_0;
    left = move->unk_4;
    if ( left > 0 ) {
        move->unk_4 = left - 1;
    }
    return left;
}

/*
================
func_8006C37C

Eases a move from unk_1C towards unk_C into unk_2C: the distance shrinks by unk_8 / 256 for every
elapsed frame; returns the frames that were left
================
*/
s32 func_8006C37C( UnkMove_8006C250 *move )
{
    s32 dx;
    s32 dy;
    s32 dz;
    s32 n;
    s32 i;
    s32 left;

    if ( move->unk_4 < 0 ) {
        move->unk_4 = 0;
    }
    n = move->unk_0 - move->unk_4;
    dx = move->unk_C.vx - move->unk_1C.vx;
    dy = move->unk_C.vy - move->unk_1C.vy;
    dz = move->unk_C.vz - move->unk_1C.vz;
    for ( i = n - 1; i != -1; i-- ) {
        if ( dx == 0 ) {
            break;
        }
        dx = dx * move->unk_8 / 256;
    }
    for ( i = n - 1; i != -1; i-- ) {
        if ( dy == 0 ) {
            break;
        }
        dy = dy * move->unk_8 / 256;
    }
    for ( i = n - 1; i != -1; i-- ) {
        if ( dz == 0 ) {
            break;
        }
        dz = dz * move->unk_8 / 256;
    }
    move->unk_2C.vx = move->unk_1C.vx + dx;
    move->unk_2C.vy = move->unk_1C.vy + dy;
    move->unk_2C.vz = move->unk_1C.vz + dz;
    left = move->unk_4;
    if ( left > 0 ) {
        move->unk_4 = left - 1;
    }
    return left;
}

/*
================
func_8006C4BC
================
*/
void func_8006C4BC( UnkMove_8006C250 *move )
{
    if ( move->unk_8 == 0 ) {
        func_8006C250( move );
    } else {
        func_8006C37C( move );
    }
}

/*
================
func_8006C4FC
================
*/
void func_8006C4FC( s16 *a, s16 *b )
{
    s16 t;

    t = *a;
    *a = *b;
    *b = t;
}

/*
================
func_8006C510

The index of the lowest set bit of the low n bits of flags, -1 if none
================
*/
s32 func_8006C510( s32 flags, s32 n )
{
    s32 i;
    s32 bit;

    bit = 1;
    for ( i = 0; i < n; i++ ) {
        if ( flags & bit ) {
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

/*
================
func_8006C54C
================
*/
void func_8006C54C( UnkMove_8006C250 *move, s32 scale )
{
    move->unk_2C.vx *= scale;
    move->unk_2C.vy *= scale;
    move->unk_2C.vz *= scale;
}

/*
================
func_8006C58C
================
*/
void func_8006C58C( UnkMove_8006C250 *move, s32 scale )
{
    move->unk_2C.vx /= scale;
    move->unk_2C.vy /= scale;
    move->unk_2C.vz /= scale;
}
