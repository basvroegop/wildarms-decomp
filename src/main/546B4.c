// 546B4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>
#include <inline_c.h>

// .sbss commons this unit reaches through $gp (tentative definition): the effect's mode. The empty
// panel list D_800D29E0_panels (menu_window.h) shares its address
s32 D_800D29E0;

// .sbss, in retail order: the state of the effect of func_80065310 and func_80065B20
// (func_80065B20 reaches D_800D2A1C's members as $gp + 2 and + 4, which aspsx does only in the
// unit's own section, never in a common)
static s32 D_800D29E4;
static s32 D_800D29E8;
static s32 D_800D29EC;
static s32 D_800D29F0;
static s32 D_800D29F4;
static s32 D_800D29F8;      // random phase, 0..127
static s32 D_800D29FC;      // random direction, 1 or -1
static s32 D_800D2A00;
static s32 D_800D2A04;
static s32 D_800D2A08;
static s32 D_800D2A0C;
static s32 D_800D2A10;
static s32 D_800D2A14;
static s32 D_800D2A18;
static SVECTOR D_800D2A1C;  // the tiles' rotation (mode 1)

// .bss
MATRIX D_800DCA08;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 D_800D2C94;
s16 D_800D2FB6;
s16 D_800D2FC0;

/*
================
func_800652D4
================
*/
void func_800652D4( void )
{
    D_800E10F8.unk_C = 0;
    D_800E10F8.unk_8 = 0;
    D_800E10F8.unk_4 = 0;
    D_800E10F8.unk_2 = 0;
    D_800E10F8.unk_1 = 0;
    D_800E10F8.unk_0 = 0;
    D_800D2C94 = 0;
}

/*
================
func_80065310

Starts the effect in mode (mode 1 starts at 0x6A, 0x50) with a random phase and direction, and
sets D_800D2C50 bit 0x4000000
================
*/
void func_80065310( s32 mode )
{
    D_800D29F0 = 2;
    D_800D29F4 = 0x80;
    D_800D29E0 = mode;
    D_800D29EC = 0;
    D_800D29E8 = 0;
    D_800D29E4 = 0;
    D_800D2C50 |= 0x4000000;
    D_800D29F8 = rand() & 0x7F;
    D_800D29FC = ( rand() & 1 ) ? 1 : -1;
    D_800D2A00 = 0x200;
    D_800D2A08 = 0x400;
    D_800D2A18 = 0x100;
    D_800D2A04 = 0;
    D_800D2A0C = 0;
    D_800D2A10 = 0;
    D_800D2A14 = 0;
    if ( D_800D29E0 == 1 ) {
        D_800D29E8 = 0x6A;
        D_800D29EC = 0x50;
    }
}

/*
================
func_800653D0
================
*/
s32 func_800653D0( void )
{
    return D_800E10F8.unk_0;
}

/*
================
func_800653E0

Runs the pending start of D_800E10F8: flags 0x2 or 0x4 drop it while D_800D2C50 bit 0x2 is set;
flag 0x2 alone sets it to 5; otherwise sets the game up (func_800641E0 with D_8010E158, or 0x30)
and starts the battle at unk_2, unk_4 with the effect in mode unk_10
================
*/
void func_800653E0( void )
{
    UnkStruct_800E10F8 *p;

    p = &D_800E10F8;
    if ( p->unk_0 == 0 ) {
        return;
    }
    if ( ( p->unk_0 & 6 ) && ( D_800D2C50 & 2 ) ) {
        p->unk_0 = 0;
    } else if ( p->unk_0 & 2 ) {
        p->unk_0 = 5;
    } else {
        func_8003296C( &D_80133DD8 );
        if ( D_8010E158 != 0 ) {
            func_800641E0( D_8010E158 | 0x40000 );
        } else {
            func_800641E0( 0x30 );
        }
        func_8006DEFC( p->unk_2, p->unk_4 );
        func_80068C64( 0 );
        func_800652D4();
        D_800D2C68 = 0;
        func_80065310( p->unk_10 );
    }
}

/*
================
func_800654CC
================
*/
void func_800654CC( void )
{
    D_800E10F8.unk_1 = 1;
}

/*
================
func_800654E0

While D_800E10F8.unk_1 is set and the map has tables at D_8012D108.unk_74: takes the record of
the party leader's place into D_8012D108.unk_78 (on the world map that of the first region of
unk_7C it stands in, D_800D2FB6; elsewhere that of rectangle D_800D2FC0), counts its list into
D_800E10F8.unk_6 and clears unk_1
================
*/
void func_800654E0( void )
{
    UnkStruct_800E10F8  *p;
    UnkRegion_8012D184  *region;
    s32                 x;
    s32                 z;

    p = &D_800E10F8;
    if ( p->unk_1 == 0 ) {
        return;
    }
    if ( D_8012D108.unk_74.unk_0 != NULL ) {
        if ( D_800D2FB4 ) {
            region = D_8012D108.unk_7C[D_80133DD8.unk_410->unk_12 != 0];
            D_800D2FB6 = 0;
            x = D_80133DD8.unk_408->unk_0.unk_4 >> 4;
            z = D_80133DD8.unk_408->unk_0.unk_8 >> 4;
            while ( x < region->unk_0 || region->unk_2 < x || z < region->unk_1
                    || region->unk_3 < z ) {
                D_800D2FB6++;
                region++;
            }
            D_8012D108.unk_78 =
                D_8012D108.unk_74.unk_1[D_80133DD8.unk_410->unk_12 != 0][D_800D2FB6];
            for ( p->unk_6 = 0; D_8012D108.unk_78->unk_2[p->unk_6] != -1; p->unk_6++ ) {
            }
        } else {
            D_8012D108.unk_78 = D_8012D108.unk_74.unk_0[D_800D2FC0];
            for ( p->unk_6 = 0; D_8012D108.unk_78->unk_2[p->unk_6] != -1; p->unk_6++ ) {
            }
        }
    }
    p->unk_1 = 0;
}

/*
================
func_800656DC

Sets up D_800E10F8 for a start; a negative arg0 takes D_8012D108.unk_78's unk_1, a negative arg1 a
random entry of its list
================
*/
void func_800656DC( s16 arg0, s16 arg1, u8 arg2, s32 arg3, s32 arg4 )
{
    UnkStruct_800E10F8 *p;

    p = &D_800E10F8;
    p->unk_0 = ( arg4 << 1 ) | 1;
    p->unk_2 = ( arg0 < 0 ) ? D_8012D108.unk_78->unk_1 : arg0;
    if ( arg1 >= 0 ) {
        p->unk_4 = arg1;
    } else {
        p->unk_4 = D_8012D108.unk_78->unk_2[rand() % p->unk_6];
    }
    p->unk_10 = arg2;
    D_800D2CCC = arg3;
}

/*
================
func_800657C8

The value unk_19 of the current map record D_800D2FC0, or 0 while anything else runs: a battle,
a menu, a message, an effect, a script or the start of D_800E10F8
================
*/
s32 func_800657C8( void )
{
    unk801341E8_t *p;

    if ( D_800D2C50 & 0x60000006 ) {
        return 0;
    }
    if ( D_800D2C38 != 0 || D_800D2C7C != 0 || D_800D2638 != 0 || func_8004CF6C() >= 0
         || D_8010DFB8.unk_D4 != 0 || D_800D2C94 == 0 || D_800D2EBE != 0
         || ( D_800D25FA | D_800D25FC ) != 0 || D_800D2D3C != 0 || D_800D2620 != 0
         || D_800E10F8.unk_0 != 0 || ( D_80133DD8.unk_408->unk_0.unk_0 & 0x80 ) ) {
        return 0;
    }
    p = D_80133DD8.unk_410;
    if ( p->unk_74.unk_0 != 0 || p->unk_7C != 0 || p->unk_7E.unk_0 != 0 || p->unk_E0 != 0 ) {
        return 0;
    }
    if ( p->unk_14A.unk_0 != 0 && ( p->unk_14A.unk_2 == 2 || p->unk_14A.unk_2 == 6 ) ) {
        return 0;
    }
    if ( p->unk_12 != 0 && p->unk_14E > 0 ) {
        return 0;
    }
    return Fld_GetRect( D_800D2FC0 )->unk_19;
}

#ifdef NON_MATCHING
// NON_MATCHING: 16 words, register/schedule class. Retail reads and writes D_800E10F8.unk_8 by
// absolute address, while GCC here keeps &D_800E10F8.unk_8 in a register for the read and the
// write (and so gives dx, dy other registers); +=, a plain assignment and summing into the locals
// first all keep it. Open. Sweep (2026-12-01): retail's order (load both, add, sum, store both) as
// dx += unk_8; dy += unk_C; steps from dx + dy; then the stores: worse (985, base 350).
// RTL (lane 39): expand forces both addresses into pseudos, cse rewrites unk_C as (unk_8's
// pseudo + 4), cse2 turns that back into a constant; the pseudo of whichever += comes first keeps
// its two uses (load, store) and so a register. Tried: unk_C first (moves the wall to unk_C),
// if ( dx | dy ) { ... }, dx == 0 && dy == 0, the sum with embedded +=
// Lane 69: dx += unk_8 (and dy) then the stores (before or after steps), dx = unk_8 + dx with steps
// as a sum, chained stores: 16-23 words; &unk_8 stays in a register in all
/*
================
func_800659B0

Steps D_800E10F8 each frame: counts the distance walked (D_80133DD8.unk_410's unk_4, unk_8) and,
past 1000 weighted steps, starts a random one at 1 in 128
================
*/
void func_800659B0( void )
{
    unk801341E8_t   *p;
    s32             dx;
    s32             dy;
    s32             steps;

    if ( D_800D2FB4 ) {
        D_800E10F8.unk_1 = 1;
    }
    func_800654E0();
    if ( D_800D2D3C != 0 ) {
        D_800D2D3C--;
    }
    if ( func_800657C8() == 0 || ( D_800D2C4E & 0x22 ) ) {
        return;
    }
    p = D_80133DD8.unk_410;
    dx = abs( p->unk_4 );
    dy = abs( p->unk_8 );
    if ( ( dx | dy ) == 0 ) {
        return;
    }
    D_800E10F8.unk_8 += dx;
    D_800E10F8.unk_C += dy;
    steps = ( D_800E10F8.unk_8 + D_800E10F8.unk_C ) / 16 * D_8012D108.unk_78->unk_0;
    if ( p->unk_F6 != 0 ) {
        steps *= 8;
    }
    if ( p->unk_F4 != 0 ) {
        steps /= 4;
    }
    if ( steps >= 1000 && ( rand() & 0x7F ) == 0 ) {
        func_800656DC( -1, -1, 0, 0, 1 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/546B4", func_800659B0);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 198 of 516 words, same calls, CFG and size. Walls: (1) retail stores
// D_800D2A1C.vy/.vz as $gp+2/+4, which maspsx (aspsx 2.6x) gives only to a non-common definition
// in this unit's own .sbss; as a tentative (common) the two stores are absolute. That needs 546B4's
// .sbss in the dot form with statics (0x800D29E4..0x800D2A28, of which 0x800D2A24 has no known
// user): an open data decision like 8CCB8's. (2) mode 1: retail strength-reduces i * 16 - 4 into
// its own register (s4, from -4 by 16) and keeps ry in a caller-saved register; no spelling of x
// tried gives that giv (fold moves the -4 onto (rx % 18) / 2). (3) mode 0: s6/s7 swapped (follows
// from 2; frame 0x80 for 0x88). Tried for x: i * 16 + d - 4, d - 4 + i * 16, ( i - 1 ) * 16 + 12,
// x = i * 16 - 4; x += d, x shared with u; permuter (default, temps): only non-source states
/*
================
func_80065B20

Draws the effect of func_80065310 while D_800D2C50 bit 30 is set: the screen copy at y 240 as
20 x 15 tiles of 16 x 16 (POLY_FT4s at the start of the buffer's D_800EB9D8 pool, set up on the
first two calls) into ot[3]. Mode 0 gathers them from random offsets into a growing rectangle;
mode 1 turns each tile about its centre and lets them fly apart outside a shrinking cross. Once
D_800D301C is -1, clears bit 0x4000000 and the screen copy instead
================
*/
void func_80065B20( u_long *ot, s32 buf )
{
    RECT        rect;
    SVECTOR     v[4];
    POLY_FT4    *p;
    s32         i;
    s32         j;
    s32         x;
    s32         y;
    s32         rx;
    s32         ry;

    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return;
    }
    if ( D_800D301C == -1 ) {
        D_800D2C50 &= ~0x4000000;
        setRECT( &rect, 0, 0, 320, 480 );
        ClearImage( &rect, 0, 0, 0 );
        return;
    }
    if ( D_800D29E4 < 2 ) {
        D_800D29E4++;
        p = &D_800EB9D8[0][0][buf * 300];
        for ( j = 0; j < 15; j++ ) {
            for ( i = 0; i < 20; i++ ) {
                SetPolyFT4( p );
                SetSemiTrans( p, 0 );
                SetShadeTex( p, 0 );
                p->tpage = GetTPage( 2, 1, ( i * 16 ) & 0xF00, ( j * 16 + 240 ) & 0xF00 );
                p++;
            }
        }
    }
    p = &D_800EB9D8[0][0][buf * 300];
    switch ( D_800D29E0 ) {
    case 0:
        for ( j = 0; j < 15; j++ ) {
            for ( i = 0; i < 20; i++ ) {
                p->r0 = p->g0 = p->b0 = D_800D29F4;
                p->u0 = p->u2 = i * 16;
                p->u1 = p->u3 = i * 16 + 16;
                p->v0 = p->v1 = j * 16 - 16;
                p->v2 = p->v3 = j * 16;
                if ( p->u1 == 0 ) {
                    p->u1--;
                    p->u3--;
                }
                if ( p->v2 == 0 ) {
                    p->v2--;
                    p->v3--;
                }
                x = i * 16 + ( rand() % ( D_800D29F0 / 2 ) - D_800D29F0 / 4 );
                y = j * 16 + 8 + ( rand() % ( D_800D29F0 / 2 ) - D_800D29F0 / 4 );
                p->x0 = p->x2 = x;
                p->x1 = p->x3 = x + 16;
                p->y0 = p->y1 = y;
                p->y2 = p->y3 = y + 16;
                if ( x >= 160 - D_800D29E8 && x <= 160 + D_800D29E8 && y >= 120 - D_800D29EC
                     && y <= 120 + D_800D29EC ) {
                    addPrim( ot + 3, p );
                }
                p++;
            }
        }
        if ( D_800D29E8 < 176 ) {
            D_800D29E8 += 12;
        }
        if ( D_800D29EC < 120 ) {
            D_800D29EC += 8;
        }
        if ( D_800D29F0 < 18 ) {
            D_800D29F0++;
        } else if ( D_800D29F4 != 0 ) {
            D_800D29F4 -= 4;
            if ( D_800D29F4 < 0 ) {
                D_800D29F4 = 0;
            }
        }
        break;
    case 1:
        v[0].vz = v[1].vz = v[2].vz = v[3].vz = 0;
        D_800D2A1C.vx = D_800D2A1C.vy = 0;
        for ( j = 0; j < 15; j++ ) {
            rx = rand();
            ry = rand();
            for ( i = 0; i < 20; i++ ) {
                p->r0 = p->g0 = p->b0 = D_800D29F4;
                p->u0 = p->u2 = i * 16;
                p->u1 = p->u3 = i * 16 + 16;
                p->v0 = p->v1 = j * 16 - 16;
                p->v2 = p->v3 = j * 16;
                if ( p->u1 == 0 ) {
                    p->u1--;
                    p->u3--;
                }
                if ( p->v2 == 0 ) {
                    p->v2--;
                    p->v3--;
                }
                x = i * 16 - 4 + ( rx % 18 ) / 2;
                y = j * 16 + 4 + ( ry % 18 ) / 2;
                v[0].vx = v[2].vx = x - 160;
                v[1].vx = v[3].vx = x - 144;
                v[0].vy = v[1].vy = y - 120;
                v[2].vy = v[3].vy = y - 104;
                if ( !( -D_800D29E8 < x - 160 && x - 160 < D_800D29E8 )
                     && !( -D_800D29EC < y - 120 && y - 120 < D_800D29EC ) ) {
                    D_800D2A1C.vz = D_800D29F4 ? ( ( i & 1 ) ? D_800D2A10 : -D_800D2A10 ) : 0;
                    RotMatrix( &D_800D2A1C, &D_800DCA08 );
                    gte_SetRotMatrix( &D_800DCA08 );
                    gte_ldv3( &v[0], &v[1], &v[2] );
                    gte_rtpt();
                    gte_stsxy3_ft4( p );
                    gte_ldv0( &v[3] );
                    gte_rtps();
                    gte_stsxy( &p->x3 );
                    addPrim( ot + 3, p );
                }
                p++;
            }
        }
        if ( D_800D29E8 > 0 ) {
            D_800D29E8 -= 4;
        }
        if ( D_800D29EC > 0 ) {
            D_800D29EC -= 2;
        }
        if ( D_800D29F0 < 18 ) {
            D_800D29F0++;
        } else if ( D_800D29F4 != 0 ) {
            D_800D29F4 -= 4;
            if ( D_800D29F4 < 0 ) {
                D_800D29F4 = 0;
            }
        }
        D_800D2A14 += D_800D2A18;
        D_800D2A10 += D_800D2A18 >> 4;
        if ( D_800D2A18 < 0x800 ) {
            D_800D2A18 += 0x80;
        }
        D_800D2A14 &= 0xF;
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/546B4", func_80065B20);
#endif
