// 5BA18.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <memory.h>
#include <rand.h>
#include "main/main.h"

s16 D_800D2E68;                     /* .sbss common: this unit reaches it through $gp */

/*
================
func_8006C638

Waits for the GPU, sets the VSync mode D_800D3024 and the battle's step for it
================
*/
void func_8006C638( s32 mode )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    DrawSync( 0 );
    D_800D3024 = mode;
    ctx->unk_7520 = D_800C8E04[D_800D3024];
    ctx->unk_7524 = 0;
}

/*
================
func_8006C6A0

The angle (4096 a turn) of the direction from (x1, z1) to (x0, z0)
================
*/
s16 func_8006C6A0( s32 z0, s32 x0, s32 z1, s32 x1 )
{
    s32 dx;
    s32 dz;

    dx = x0 - x1;
    dz = z0 - z1;
    if ( dx == 0 ) {
        return ( dz > 0 ) ? 0 : 0x800;
    }
    if ( dz == 0 ) {
        return ( dx > 0 ) ? 0x400 : 0xC00;
    }
    if ( dz < 0 ) {
        dz = -dz;
        if ( dx > 0 ) {
            return catan( ( dz << 12 ) / dx ) + 0x400;
        }
        return ( catan( ( dz << 12 ) / dx ) & 0xFFF ) - 0x400;
    }
    return catan( ( dx << 12 ) / dz );
}

/*
================
func_8006C7B8

The negated angle of func_8006C6A0
================
*/
s16 func_8006C7B8( s32 z0, s32 x0, s32 z1, s32 x1 )
{
    return -func_8006C6A0( z0, x0, z1, x1 );
}

INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_8006C7E0);
#ifdef NON_MATCHING
/*
================
func_8006C7E0

The signed step from angle from to angle to (both taken modulo 0x1000), within -0x800..0x800

NON_MATCHING: 3 words. Retail keeps the difference in a second register and sign-extends the
wrapped result (sll/sra 16) on that path only; GCC drops the extension in every spelling tried
(s16 or s32 parameters, return type and difference, a (s16) cast, an s16 result variable).
Sweep 2 (2026-12-02): an s16 d returned early (below) gives retail's copy of d into $v1 and its
branch layout (permuter score 260, was 605); the narrowing of the wrapped value is still dropped
(combine proves -( -d & 0xFFF ) fits a short). Tried with it: an s32 return type, the result
through d or returned directly, ( from - to ) & 0xFFF, the negation and mask as separate
statements, the wrap inside an if around one return
Sweep 3 (2026-12-05): from = to - from (the parameter as the difference), a ?: return, a (u16)
cast on -d: all keep the same 8 words (the narrowing is dropped)
================
*/
s16 func_8006C7E0( s16 from, s16 to )
{
    s16 d;

    from &= 0xFFF;
    to &= 0xFFF;
    if ( to == from ) {
        return 0;
    }
    if ( from < 0x800 ) {
        if ( to < from ) {
            to |= 0x1000;
        }
    } else if ( from - 0x800 >= to ) {
        to |= 0x1000;
    }
    d = to - from;
    if ( d <= 0x800 ) {
        return d;
    }
    d = -( -d & 0xFFF );
    return d;
}
#endif

/*
================
func_8006C864

Points the mode 0x34 packets of every object of the TMD at texture page x, y (tpage bits
0-4 and 4-11 as computed here) and CLUT cx, cy, keeping the other bits
================
*/
void func_8006C864( UnkTmd_800789BC *tmd, u_short x, u_long y, u_short cx, u_short cy )
{
    u_short             tpage;
    u_short             clut;
    u_long              *p;
    UnkTmdTG3_8006C864  *prim;
    u_long              i;
    u_long              j;

    tpage = ( ( y >> 4 ) & 0xFF0 ) | ( x >> 6 );
    clut = cx | ( cy << 6 );
    for ( i = 0; i < tmd->unk_0[2]; i++ ) {
        tmd->unk_4 = (u_long)( tmd->unk_0 + 3 );
        tmd->unk_8 = (u_long *)tmd->unk_4 + i * 7;     // 7 words per object
        tmd->unk_14 = tmd->unk_4 + tmd->unk_8[4];
        p = (u_long *)tmd->unk_14;
        // BUG: the cursor only moves past mode 0x34 packets, so a packet of another mode is
        // tested again for the rest of the object, and the packets after it are left alone
        for ( j = 0; j < tmd->unk_8[5]; j++ ) {
            if ( ( (UnkTmdHdr_8006C864 *)p )->mode == 0x34 ) {
                p++;
                prim = (UnkTmdTG3_8006C864 *)p;
                prim->clut = clut | ( prim->clut & 0x3F );
                prim->tpage = tpage | ( prim->tpage & 0xFFE0 );
                p += sizeof( UnkTmdTG3_8006C864 ) / sizeof( u_long );
            }
        }
    }
}

/*
================
func_8006C95C

Points every record of the kind 0x8 and 0xA blocks of tex's model at texture page tx, ty (tp
the colour mode) and CLUT cx, cy. tx and ty are ints, used as u16: 62670's func_80073934 passes
( x << 6 ) + 0x140 computed as an int (with a u16 parameter GCC narrows it and masks the byte)
================
*/
void func_8006C95C( UnkTex_8006C95C *tex, s32 tx, s32 ty, s32 cx, s32 cy, s32 tp )
{
    u_short tpage;
    u_short clut;
    u_long  groups;
    u_long  g;
    s32     i;

    tpage = ( tp << 7 ) | ( ( (u16)ty >> 4 ) & 0xFF0 ) | ( (u16)tx >> 6 );
    clut = cx | ( cy << 6 );
    tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
    groups = *tex->unk_C;
    tex->unk_C++;
    for ( g = 0; g < groups; g++ ) {
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        for ( i = 0; i < tex->unk_28; i++ ) {
            tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
            tex->unk_C++;
            // BUG: the records count with the blocks' i, as in func_8006CBB8
            switch ( tex->unk_10->unk_2 & 0xF ) {
            case 0x8:
                tex->unk_14 = (UnkTexFT3_8006C95C *)( tex->unk_10 + 1 );
                for ( i = 0; i < tex->unk_10->unk_0; i++ ) {
                    tex->unk_14->unk_0[0].tpage = tpage | ( tex->unk_14->unk_0[0].tpage & 0xFE60 );
                    tex->unk_14->unk_0[0].clut = clut | ( tex->unk_14->unk_0[0].clut & 0x803F );
                    tex->unk_14->unk_0[1].tpage = tpage | ( tex->unk_14->unk_0[1].tpage & 0xFE60 );
                    tex->unk_14->unk_0[1].clut = clut | ( tex->unk_14->unk_0[1].clut & 0x803F );
                    tex->unk_14++;
                }
                break;
            case 0xA:
                tex->unk_18 = (UnkTexGT3_8006C95C *)( tex->unk_10 + 1 );
                for ( i = 0; i < tex->unk_10->unk_0; i++ ) {
                    tex->unk_18->unk_0[0].tpage = tpage | ( tex->unk_18->unk_0[0].tpage & 0xFE60 );
                    tex->unk_18->unk_0[0].clut = clut | ( tex->unk_18->unk_0[0].clut & 0x803F );
                    tex->unk_18->unk_0[1].tpage = tpage | ( tex->unk_18->unk_0[1].tpage & 0xFE60 );
                    tex->unk_18->unk_0[1].clut = clut | ( tex->unk_18->unk_0[1].clut & 0x803F );
                    tex->unk_18++;
                }
                break;
            }
        }
    }
}

/*
================
func_8006CBB8

func_8006C95C for the kind 0x8 blocks alone: points their records at texture page tx, ty
(tp the colour mode) and CLUT cx, cy, and those whose page is 0x16 at the next page and the
next CLUT row
================
*/
void func_8006CBB8( UnkTex_8006C95C *tex, u16 tx, u16 ty, s32 cx, s32 cy, s32 tp )
{
    u_short tpage;
    u_short clut;
    u_long  groups;
    u_long  g;
    s32     i;

    tpage = ( tp << 7 ) | ( ( ty >> 4 ) & 0xFF0 ) | ( tx >> 6 );
    clut = cx | ( cy << 6 );
    tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
    groups = *tex->unk_C;
    tex->unk_C++;
    for ( g = 0; g < groups; g++ ) {
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        for ( i = 0; i < tex->unk_28; i++ ) {
            tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
            tex->unk_C++;
            if ( ( tex->unk_10->unk_2 & 0xF ) != 8 ) {
                continue;
            }
            tex->unk_14 = (UnkTexFT3_8006C95C *)( tex->unk_10 + 1 );
            // BUG: the records count with the blocks' i, so the walk of the group ends early
            for ( i = 0; i < tex->unk_10->unk_0; i++ ) {
                if ( ( tex->unk_14->unk_0[0].tpage & 0x1F ) == 0x15 ) {
                    tex->unk_14->unk_0[0].tpage = tpage | ( tex->unk_14->unk_0[0].tpage & 0xFE60 );
                    tex->unk_14->unk_0[0].clut = clut | ( tex->unk_14->unk_0[0].clut & 0x803F );
                    tex->unk_14->unk_0[1].tpage = tpage | ( tex->unk_14->unk_0[1].tpage & 0xFE60 );
                    tex->unk_14->unk_0[1].clut = clut | ( tex->unk_14->unk_0[1].clut & 0x803F );
                } else if ( ( tex->unk_14->unk_0[0].tpage & 0x1F ) == 0x16 ) {
                    tex->unk_14->unk_0[0].tpage =
                        ( tex->unk_14->unk_0[0].tpage & 0xFE60 ) | ( tpage + 1 );
                    tex->unk_14->unk_0[0].clut =
                        ( tex->unk_14->unk_0[0].clut & 0x803F ) | ( clut + 0x40 );
                    tex->unk_14->unk_0[1].tpage =
                        ( tex->unk_14->unk_0[1].tpage & 0xFE60 ) | ( tpage + 1 );
                    tex->unk_14->unk_0[1].clut =
                        ( tex->unk_14->unk_0[1].clut & 0x803F ) | ( clut + 0x40 );
                }
                tex->unk_14++;
            }
        }
    }
}

/*
================
func_8006CDCC

Shortens a reverse ordering table (as ClearOTagR links it) from ot down to end: an entry that
still links to the entry below it is empty, and the entry above a run of empty entries is
linked straight to the entry after the run
================
*/
void func_8006CDCC( u_long *ot, u_long *end )
{
    u_long *p;

    for ( ;; ) {
        while ( *ot != ( (u_long)( ot - 1 ) & 0xFFFFFF ) ) {
            ot--;
            if ( ot == end ) {
                return;
            }
        }
        p = ot - 1;
        if ( p == end ) {
            return;
        }
        while ( *p == ( (u_long)( p - 1 ) & 0xFFFFFF ) ) {
            p--;
            if ( p == end ) {
                *ot = (u_long)p & 0xFFFFFF;
                return;
            }
        }
        if ( p != ot - 1 ) {
            *ot = (u_long)p & 0xFFFFFF;
        }
        ot = p - 1;
    }
}

/*
================
func_8006CE70

Resets view: no rotation, no translation, unit scale
================
*/
void func_8006CE70( unk8012CD38_t *view )
{
    view->unk_4.vx = view->unk_4.vy = view->unk_4.vz = 0;
    view->unk_C.vx = view->unk_C.vy = 0;
    view->unk_C.vz = 0;
    view->unk_1C.vx = 0x1000;
    view->unk_1C.vy = 0x1000;
    view->unk_1C.vz = 0x1000;
}

/*
================
func_8006CE9C
================
*/
void func_8006CE9C( UnkMove_8006C250 *move )
{
    move->unk_0 = 0;
    move->unk_4 = 0;
    move->unk_8 = 0;
    move->unk_C.vx = move->unk_C.vy = move->unk_C.vz = 0;
    move->unk_1C.vx = move->unk_1C.vy = move->unk_1C.vz = 0;
    move->unk_2C.vx = move->unk_2C.vy = move->unk_2C.vz = 0;
}

/*
================
func_8006CED0
================
*/
void func_8006CED0( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit )
{
    obj->unk_4C.vx = unit->unk_168.vx;
    obj->unk_4C.vy = unit->unk_168.vy;
    obj->unk_4C.vz = unit->unk_168.vz;
}

/*
================
func_8006CEF4
================
*/
void func_8006CEF4( VECTOR *pos, VECTOR *add )
{
    pos->vx += add->vx << 8;
    pos->vy += add->vy << 8;
    pos->vz += add->vz << 8;
}

/*
================
func_8006CF34
================
*/
void func_8006CF34( UnkMove_8006C250 *move, VECTOR *pos )
{
    move->unk_2C.vx = pos->vx << 8;
    move->unk_2C.vy = pos->vy << 8;
    move->unk_2C.vz = pos->vz << 8;
}

/*
================
func_8006CF68

Sets where move ends (unk_1C) to pos. R36: an implicit-int definition that falls off its end
(no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: 6824C's func_8007A294 and func_8007A8AC
// compute their own return value and the next index ahead of the stores only as GCC schedules
// after a call that returns a value (both are exact only with this type)
s32 func_8006CF68( UnkMove_8006C250 *move, VECTOR *pos )
{
    move->unk_1C.vx = pos->vx << 8;
    move->unk_1C.vy = pos->vy << 8;
    move->unk_1C.vz = pos->vz << 8;
}

/*
================
func_8006CF9C
================
*/
void func_8006CF9C( UnkMove_8006C250 *move, unk8012CD38_t *view )
{
    view->unk_C.vx = move->unk_2C.vx / 256;
    view->unk_C.vy = move->unk_2C.vy / 256;
    view->unk_C.vz = move->unk_2C.vz / 256;
}

/*
================
func_8006CFF4

The length of the move from unk_C to unk_1C on the ground (x and z; vy is set, but not used)
================
*/
s32 func_8006CFF4( UnkMove_8006C250 *move )
{
    VECTOR d;

    d.vx = ( move->unk_1C.vx - move->unk_C.vx ) / 256;
    d.vy = ( move->unk_1C.vy - move->unk_C.vy ) / 256;
    d.vz = ( move->unk_1C.vz - move->unk_C.vz ) / 256;
    return SquareRoot0( d.vx * d.vx + d.vz * d.vz );
}

/*
================
func_8006D090

Scales the move: unk_1C = unk_C + ( unk_1C - unk_C ) * scale / 256
================
*/
void func_8006D090( UnkMove_8006C250 *move, s32 scale )
{
    VECTOR d;

    d.vx = move->unk_1C.vx - move->unk_C.vx;
    d.vy = move->unk_1C.vy - move->unk_C.vy;
    d.vz = move->unk_1C.vz - move->unk_C.vz;
    d.vx = d.vx * scale / 256;
    d.vy = d.vy * scale / 256;
    d.vz = d.vz * scale / 256;
    move->unk_1C.vx = move->unk_C.vx + d.vx;
    move->unk_1C.vy = move->unk_C.vy + d.vy;
    move->unk_1C.vz = move->unk_C.vz + d.vz;
}

/*
================
func_8006D158

Shortens the move by dist
================
*/
void func_8006D158( UnkMove_8006C250 *move, s32 dist )
{
    s32 len;

    len = func_8006CFF4( move );
    func_8006D090( move, ( ( len - dist ) << 8 ) / len );
}

/*
================
func_8006D1CC

Adds (x, y, z) turned by angle to pos
================
*/
void func_8006D1CC( SVECTOR *angle, VECTOR *pos, s32 x, s32 y, s32 z )
{
    MATRIX m;
    SVECTOR v;
    VECTOR d;

    v.vx = x;
    v.vy = y;
    v.vz = z;
    RotMatrixYXZ( angle, &m );
    SetRotMatrix( &m );
    ApplyRotMatrix( &v, &d );
    pos->vx += d.vx;
    pos->vy += d.vy;
    pos->vz += d.vz;
}

/*
================
func_8006D258
================
*/
void func_8006D258( s32 arg0, s32 id, UnkCtx_80071C48 *ctx )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[id];
    obj->unk_A54 = arg0;
}

/*
================
func_8006D290

func_8006D258 on the record of every party unit
================
*/
void func_8006D290( s32 arg0, UnkCtx_80071C48 *ctx )
{
    s32 i;

    for ( i = 0; i < D_800D2E68; i++ ) {
        func_8006D258( arg0, ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]].unk_1D0, ctx );
    }
}

/*
================
func_8006D32C

func_8006D258 on the record of every unit in the groups in use
================
*/
void func_8006D32C( s32 arg0, UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48 *group;
    s32 i;
    s32 j;

    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < group->unk_A; j++ ) {
            func_8006D258( arg0, group->unk_1C[group->unk_C[j]].unk_1D0, ctx );
        }
    }
}


/*
================
func_8006D420

Places the units of group 4 (one, two or three of them, side by side) and starts their moves
there; in state 1 the moves start from unk_C.unk_8 -0x32000, five frames apart
================
*/
void func_8006D420( UnkCtx_80071C48 *ctx )
{
    VECTOR              one[1] = { { 0, 0, -250, 0 } };
    VECTOR              two[2] = { { 100, 0, -250, 0 }, { -100, 0, -250, 0 } };
    VECTOR              three[3] = {
        { 200, 0, -250, 0 }, { 0, 0, -250, 0 }, { -200, 0, -250, 0 }
    };
    UnkGroup_80071C48   *grp;
    UnkUnit_80071C48    *unit;
    UnkObj_8008E14C     *obj;
    s32                 i;

    grp = &ctx->unk_64[4];
    for ( i = 0; i < grp->unk_A; i++ ) {
        unit = &grp->unk_1C[grp->unk_C[i]];
        obj = &D_800D2C3C[unit->unk_1D0];
        switch ( grp->unk_A ) {
        case 1:
            unit->unk_158.vx = one[0].vx;
            unit->unk_158.vy = one[0].vy;
            unit->unk_158.vz = one[0].vz;
            break;
        case 2:
            unit->unk_158.vx = two[i % 2].vx;
            unit->unk_158.vy = two[i % 2].vy;
            unit->unk_158.vz = two[i % 2].vz;
            break;
        case 3:
            unit->unk_158.vx = three[i].vx;
            unit->unk_158.vy = three[i].vy;
            unit->unk_158.vz = three[i].vz;
            break;
        }
        func_8006CF34( &unit->unk_194, &unit->unk_158 );
        if ( ctx->unk_2 == 1 ) {
            func_8006CF68( &unit->unk_194, &unit->unk_158 );
            unit->unk_194.unk_C = unit->unk_194.unk_1C;
            unit->unk_194.unk_C.vz = -0x32000;
            unit->unk_194.unk_2C = unit->unk_194.unk_C;
            unit->unk_194.unk_4 = -1 - i * 5;
            unit->unk_194.unk_0 = 10;
        }
        func_80026798( &obj->unk_0 );
        func_80026770( &obj->unk_0, 0, 0x800, 0 );
    }
}

/*
================
func_8006D714
================
*/
s32 func_8006D714( UnkUnit_80071C48 *unit )
{
    return func_8004600C( unit->unk_C, unit->unk_10 ) == 2;
}

/*
================
func_8006D744
================
*/
void func_8006D744( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( func_8006D714( unit ) || func_800705D0( unit->unk_1D, 1 ) ) {
        func_8006DCA0( ctx, unit->unk_1D0, 6, 0 );
    }
    func_8006D7B4( ctx, unit );
}

/*
================
func_8006D7B4

Hands func_80088B88 the mode of the unit's state bits (0x12, 0, 1, 7 in that order)
================
*/
void func_8006D7B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 mode;

    mode = 0;
    if ( func_800705D0( unit->unk_1D, 0x12 ) ) {
        mode = 4;
    } else if ( func_800705D0( unit->unk_1D, 0 ) ) {
        mode = 1;
    } else if ( func_800705D0( unit->unk_1D, 1 ) ) {
        mode = 2;
    } else if ( func_800705D0( unit->unk_1D, 7 ) ) {
        mode = 3;
    }
    if ( !( unit->unk_100 & 0x8000 ) ) {
        func_80088B88( ctx, unit->unk_1D0, mode, unit->unk_0 );
    }
}

INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_8006D880);
#ifdef NON_MATCHING
/*
================
func_8006D880

NON_MATCHING: schedule only; retail loads unit->unk_1D0 for the first call before the branch on
unk_10D (into the load delay slot of unk_10D)
Sweep 2 (2026-12-02): retail's lh of unk_1D0 for the first call sits before the unk_10D branch, so
it was in the block before the branch in RTL (sched2 does not cross blocks); the arms in the other
order (unk_10D == 0 first) are worse (640 against 160)
Sweep 3 (2026-12-05): no new form tried beyond the base; still open
================
*/
void func_8006D880( UnkCtx_80071C48 *ctx, s32 slot )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_25E8->unk_1C[slot];
    if ( unit->unk_C ) {
        if ( unit->unk_10D ) {
            func_8006DCA0( ctx, unit->unk_1D0, 7, 4 );
        } else if ( func_800705D0( unit->unk_1D, 8 ) ) {
            func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
        } else {
            func_8006DCA0( ctx, unit->unk_1D0, 0, 0 );
        }
    }
    func_8006D744( ctx, unit );
}
#endif

/*
================
func_8006D938
================
*/
void func_8006D938( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 id;

    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        if ( func_8006F804( ctx, 4, id ) ) {
            func_8006D880( ctx, id );
            unit = &ctx->unk_25E8->unk_1C[id];
            func_800808A8( unit, 8 );
            if ( unit->unk_0 == 0 && unit->unk_F9 == 3 ) {
                func_800808E0( unit, 3 );
                func_80070600( unit, unit->unk_1D, 0x2B );
            }
        }
    }
}

/*
================
func_8006DA24
================
*/
void func_8006DA24( UnkCtx_80071C48 *ctx, s32 slot )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_25E8->unk_1C[slot];
    if ( func_800705D0( unit->unk_1D, 8 ) ) {
        func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
    } else {
        func_8006DCA0( ctx, unit->unk_1D0, 0, 0 );
    }
    func_8006D744( ctx, unit );
}

/*
================
func_8006DAB8

Runs func_8006DA24 on every party unit that func_8006F804 finds
================
*/
void func_8006DAB8( UnkCtx_80071C48 *ctx )
{
    s32 i;
    s32 id;

    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        if ( func_8006F804( ctx, 4, id ) ) {
            func_8006DA24( ctx, id );
        }
    }
}

/*
================
func_8006DB40

The lowest free record at or above idx, as func_8006DBF8
================
*/
s32 func_8006DB40( UnkCtx_80071C48 *ctx, s32 idx, UnkEffect_800877E8 *rec, s32 entry )
{
    UnkModel_800789BC *model;
    UnkObj_800A17F0 *obj;

    if ( rec->unk_8[entry].unk_0 & 0x2 ) {
        for ( model = &D_800D2C54[idx]; idx < 72; idx++, model++ ) {
            if ( model->unk_0 == 0 ) {
                return idx;
            }
        }
        return 0xFF;
    }
    for ( obj = &D_800D2C60[idx]; idx < 72; idx++, obj++ ) {
        if ( obj->unk_0 == 0 ) {
            return idx;
        }
    }
    return 0xFF;
}

/*
================
func_8006DBF8

The highest free record at or below idx, of D_800D2C54 when the entry has flag 0x2, else of
D_800D2C60; 0xFF when there is none
================
*/
s32 func_8006DBF8( UnkCtx_80071C48 *ctx, s32 idx, UnkEffect_800877E8 *rec, s32 entry )
{
    UnkModel_800789BC *model;
    UnkObj_800A17F0 *obj;

    if ( rec->unk_8[entry].unk_0 & 0x2 ) {
        for ( model = &D_800D2C54[idx]; idx >= 0; idx--, model-- ) {
            if ( model->unk_0 == 0 ) {
                return idx;
            }
        }
        return 0xFF;
    }
    for ( obj = &D_800D2C60[idx]; idx >= 0; idx--, obj-- ) {
        if ( obj->unk_0 == 0 ) {
            return idx;
        }
    }
    return 0xFF;
}

/*
================
func_8006DCA0
================
*/
void func_8006DCA0( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 arg3 )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[id];
    if ( arg2 >= 0 ) {
        obj->unk_A38.unk_17 = arg2;
        obj->unk_A38.unk_18 = 0xFF;
        obj->unk_A38.unk_14 = 0;
    }
    obj->unk_A38.unk_C = arg3;
}

/*
================
func_8006DCEC
================
*/
void func_8006DCEC( UnkCtx_80071C48 *ctx, s32 id, s32 arg2 )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[id];
    if ( arg2 ) {
        obj->unk_A38.unk_C |= 0x1;
    } else {
        obj->unk_A38.unk_C &= ~0x1;
    }
}

/*
================
func_8006DD40
================
*/
void func_8006DD40( u_long *ot, s32 abr )
{
    DR_MODE *mode;

    mode = D_800D2E98;
    SetDrawMode( mode, 0, 0, GetTPage( 0, abr, 0, 0 ), &D_800D2548 );
    AddPrim( ot, mode++ );
    D_800D2E98 = mode;
}

/*
================
func_8006DDBC
================
*/
void func_8006DDBC( unkWindow_t *win, s32 group, s32 slot, s32 i )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;

    grp = &D_800D2DB8->unk_64[group];
    unit = &grp->unk_1C[slot];
    unit->unk_110[i].unk_0 = 0;
    unit->unk_110[i].unk_1 = 0;
}

/*
================
func_8006DE08

Clears both commands of the unit and its unk_10D
================
*/
void func_8006DE08( unkWindow_t *win, s32 group, s32 slot )
{
    UnkCtx_80071C48 *ctx;
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;

    ctx = D_800D2DB8;
    func_8006DDBC( win, group, slot, 0 );
    func_8006DDBC( win, group, slot, 1 );
    grp = &ctx->unk_64[group];
    unit = &grp->unk_1C[slot];
    unit->unk_10D = 0;
}

/*
================
func_8006DEA4
================
*/
void func_8006DEA4( unkWindow_t *win, s32 group, s32 slot )
{
    func_800808E0( &D_800D2DB8->unk_64[group].unk_1C[slot], 2 );
}

/*
================
func_8006DEFC
================
*/
void func_8006DEFC( s16 arg0, s16 arg1 )
{
    D_800D2EC4 = arg0;
    D_800D2EAA = arg1;
}

/*
================
func_8006DF14

The picture for D_800D2EC4 (its entry of 55710's D_800C8BCC). Without flag 0x80 of D_800D2C4E,
the byte at 0x801F8000; 0xFF and 0xFE pick by D_80133DD8.unk_6 (below 2: by the player's unk_18
low nibble, though pics has eight entries; 0xFE then 11 below 32, else 8 or 9 at random); 0xFF
from 2 on is 0, and an id past 66 wraps to 0. An int: retail returns the table word and the
random pick unextended. 0x801F8000 is the buffer 13CAC loads an EXE header into (func_80024F48)
================
*/
s32 func_8006DF14( void )
{
    s32 pics[8] = { 0, 1, 3, 2, 5, 7, 4, 2 };
    u8  *given = (u8 *)0x801F8000;

    if ( !( D_800D2C4E & 0x80 ) ) {
        return *given;
    }
    if ( D_800D2EC4 == 0xFF ) {
        if ( D_80133DD8.unk_6 >= 2 ) {
            return 0;
        }
        return pics[D_80133DD8.unk_410->unk_18 & 0xF];
    }
    if ( D_800D2EC4 == 0xFE ) {
        if ( D_80133DD8.unk_6 < 2 ) {
            return pics[D_80133DD8.unk_410->unk_18 & 0xF];
        }
        if ( D_80133DD8.unk_6 < 32 ) {
            return 11;
        }
        return rand() % 2 + 8;
    }
    if ( D_800D2EC4 >= 67 ) {
        D_800D2EC4 = 0;
    }
    return D_800D2EC4;
}

/*
================
func_8006E06C

D_800D2EAA unless it is -1; else a number 0..66 stepped by the buttons in D_800D2CD0 (0x40: 1,
0x20: 2, 0x80: 5, 0x10: 10; 0x1 down, 0x2 twice as far, 0x200 back to 0), or a random one
for 0x100
================
*/
s32 func_8006E06C( UnkCtx_80071C48 *ctx )
{
    s32 step;

    if ( D_800D2EAA == -1 ) {
        step = 0;
        if ( D_800D2CD0 & 0x40 ) {
            step = 1;
        }
        if ( D_800D2CD0 & 0x20 ) {
            step = 2;
        }
        if ( D_800D2CD0 & 0x80 ) {
            step = 5;
        }
        if ( D_800D2CD0 & 0x10 ) {
            step = 10;
        }
        if ( D_800D2CD0 & 0x1 ) {
            step = -step;
        }
        if ( D_800D2CD0 & 0x2 ) {
            step *= 2;
        }
        if ( D_800D2CD0 & 0x200 ) {
            step = -1;
            D_800D2E7C = 0;
        }
        if ( step != 0 ) {
            D_800D2E7C += step;
            if ( D_800D2E7C < 0 ) {
                D_800D2E7C = 0;
            }
            if ( D_800D2E7C > 66 ) {
                D_800D2E7C = 66;
            }
        } else if ( D_800D2CD0 & 0x100 ) {
            return rand() % 67;
        }
        return D_800D2E7C;
    }
    return D_800D2EAA;
}

/*
================
func_8006E1AC

Numbers the party units by unk_DE[3], highest first, into unk_150 (0xFF for the slots not in the
party)
================
*/
void func_8006E1AC( void )
{
    UnkGroup_80071C48 *party;
    s16 ids[3];
    s16 vals[3];
    s32 best;
    s32 bestId;
    s32 id;
    s32 i;
    s32 j;
    s32 k;

    party = &D_800D2DB8->unk_64[4];
    for ( i = 0; i < 3; i++ ) {
        party->unk_1C[i].unk_150 = 0xFF;
    }
    if ( D_800D2E68 == 1 ) {
        party->unk_1C[party->unk_C[0]].unk_150 = 0;
        return;
    }
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        ids[i] = id;
        vals[i] = party->unk_1C[id].unk_DE[3];
    }
    for ( i = 0; i < D_800D2E68 - 1; i++ ) {
        best = vals[i];
        bestId = ids[i];
        for ( j = i + 1; j < D_800D2E68; j++ ) {
            k = i;
            if ( best < vals[j] ) {
                best = vals[j];
                bestId = ids[j];
                k = j;
            }
            vals[k] = vals[i];
            ids[k] = ids[i];
            vals[i] = best;
            ids[i] = bestId;
        }
    }
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = ids[i];
        party->unk_1C[id].unk_150 = i;
    }
}

/*
================
func_8006E36C

The units in all the groups in use
================
*/
s32 func_8006E36C( void )
{
    UnkCtx_80071C48 *ctx;
    s32 i;
    s32 n;

    ctx = D_800D2DB8;
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        n += ctx->unk_64[ctx->unk_54[i]].unk_A;
    }
    return n;
}

/*
================
func_8006E3D0

Over the first unit of each group in use: the sum of unk_108 divided by the unit count when
mean is set, else the largest unk_108
================
*/
s32 func_8006E3D0( UnkCtx_80071C48 *ctx, s32 mean )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        if ( group->unk_A != 0 ) {
            unit = &group->unk_1C[group->unk_C[0]];
            if ( mean ) {
                n += unit->unk_108;
            } else if ( n < unit->unk_108 ) {
                n = unit->unk_108;
            }
        }
    }
    if ( mean ) {
        n /= func_8006E36C();
    }
    return n;
}

/*
================
func_8006E4D8

Sets ctx flag 0x2 one time in ten; then flag 0x1 by a chance (D_800C8E4C) of the rank: the
party's mean unk_DE[8] plus D_800C8E30 by how far the party's mean unk_DE[3] is above the groups'
(D_800C8E18); a party unit with state bit 13 clears 0x2 again. id is the unit's index in its
unk_1C in every loop
================
*/
void func_8006E4D8( UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s32 level[2];
    s32 rank;
    s32 id;
    s32 i;
    s32 j;

    if ( !func_8006C054( 100, 10 ) ) {
        return;
    }
    rank = 0;
    ctx->unk_38 |= 0x2;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        rank += ctx->unk_25E8->unk_1C[id].unk_DE[8];
    }
    rank /= D_800D2E68;
    level[0] = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        level[0] += ctx->unk_25E8->unk_1C[id].unk_DE[3];
    }
    level[0] /= D_800D2E68;
    level[1] = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        grp = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < grp->unk_A; j++ ) {
            id = grp->unk_C[j];
            level[1] += grp->unk_1C[id].unk_DE[3];
        }
    }
    level[1] /= func_8006E36C();
    // RULE-EXCEPTION: R30, j (the group loop's counter) holds the level difference here: retail
    // keeps it in the register of j and the table cursor in the next; a local of its own swaps them
    j = level[0] - level[1];
    for ( i = 0; i < 6; i++ ) {
        if ( j < D_800C8E18[i] ) {
            break;
        }
    }
    rank += D_800C8E30[i];
    if ( rank > 4 ) {
        rank = 4;
    }
    if ( rank < 0 ) {
        rank = 0;
    }
    if ( func_8006C054( 100, D_800C8E4C[rank] ) ) {
        ctx->unk_38 |= 0x1;
        return;
    }
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        unit = &ctx->unk_64[4].unk_1C[id];
        if ( unit->unk_C != 0 && func_800705D0( unit->unk_F5, 13 ) ) {
            ctx->unk_38 &= ~0x2;
            return;
        }
    }
}


INCLUDE_RODATA("asm/main/nonmatchings/5BA18", D_8001E740);

INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_8006E84C);
#ifdef NON_MATCHING
/*
================
func_8006E84C

2 or 4 by a func_8006C054 chance from the party's and the groups' mean unk_1C, the unk_DE[8] bonus
of the party and its units in state 0x12 (always 2 in mode 3, or once func_80081074 counts
every unit); 6 when ctx flag 0x8 is set. NON_MATCHING: register allocation only (ctx, extra
and state get s2, s3, s4 in another order than retail). Sweep (2026-12-01): one id local for the
party and the group loop (func_8007FA2C's form, which closed func_800689A4): flat (18 words)
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
func_8007E340 closed with a u8 flag): none closer than the base
================
*/
s32 func_8006E84C( UnkCtx_80071C48 *ctx )
{
    s32 level[2];
    s32 bonus[5] = { 0, 10, 20, 30, 50 };
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48 *unit;
    s32 extra;
    s32 state;
    s32 ok;
    s32 n;
    s32 i;
    s32 j;

    if ( ctx->unk_38 & 0x8 ) {
        return 6;
    }
    n = func_8006E36C();
    if ( ( ctx->unk_38 & 3 ) == 3 || n == func_80081074( ctx, 5 ) ) {
        ok = 1;
    } else {
        state = 0;
        level[0] = 0;
        extra = 0;
        for ( i = 0; i < D_800D2E68; i++ ) {
            unit = &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]];
            level[0] += unit->unk_1C;
            extra += bonus[unit->unk_DE[8]];
            if ( func_800705D0( unit->unk_1D, 0x12 ) ) {
                state += 10;
            }
        }
        level[0] /= D_800D2E68;
        level[1] = 0;
        extra /= D_800D2E68;
        for ( i = 0; i < ctx->unk_50; i++ ) {
            group = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < group->unk_A; j++ ) {
                level[1] += group->unk_1C[group->unk_C[j]].unk_1C;
            }
        }
        level[1] /= func_8006E36C();
        ok = func_8006C054( 100, ( level[0] + 8 - level[1] ) * 5 + extra + state );
    }
    if ( ok ) {
        return 2;
    }
    return 4;
}
#endif

/*
================
func_8006EB1C

Builds the turn order in ctx->unk_10 (unk_C entries, group << 8 | slot): the units of the groups in
use sorted by speed (unk_DE[3]), the party merged in in its own order (unk_150), then neighbours
whose speeds lie close swap at random (D_800C8E60, D_800C8E88). Unit 1 of the party goes first
with unk_F9 1; with unk_F9 4 and its second command of kind 2 its two commands swap
================
*/
#ifdef NON_MATCHING
// MATCH-PENDING draft. Two deferred questions stand between it and retail:
// 1. The group loop: retail keeps ctx + 0x50 in a register and reaches unk_50, unk_54[] and
//    unk_64[] from it (lw 0(t3), lw 4(t5), lh 0x1E(t3 + group * 0x780)), the deferred
//    "sub-object at ctx + 0x50". With a typed pointer to such a sub-object (a test-only local
//    type) the loop is exact.
// 2. The command swap: retail copies UnkCmd_8008EE10 with lw/sw, so the record is word-aligned;
//    btl_local.h's u8/s16 record gives lwl/lwr. __attribute__((aligned(4))) on the typedef (test
//    only) fixes it and leaves every other main C function exact. Header request in the lane report.
// With both, 17 words differ: k (the count, then the sort's slot) and best trade $a3 and $t0. The
// permuter's only exact state adds "k = i + 1; for ( j = k; ...", a steering assignment (not taken).
// Evidence kept: k counts the group loop and n = k after it (retail copies $a3 to $t4); j++, k++ in
// the loop increment; the clear loop counts up (GCC reverses it); diff and the table index sit in
// the registers of k and j; the s32 return: retail keeps $v0 live at the exit (no delay-slot fill).
// R36: falls off the end, like retail (implicit int, decision A)
s32 func_8006EB1C( void )
{
    UnkCtx_80071C48 *ctx;
    s16 party[4];
    s16 ids[8];
    s16 speeds[8];
    s16 order[12];
    UnkCmd_8008EE10 cmd;
    s32 best;
    s32 bestId;
    s32 diff;
    s32 group;
    s32 id;
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        party[ctx->unk_25E8->unk_1C[id].unk_150] = id;
    }
    k = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = ctx->unk_54[i];
        for ( j = 0; j < ctx->unk_64[group].unk_A; j++, k++ ) {
            id = ctx->unk_64[group].unk_C[j];
            ids[k] = ( group << 8 ) | ( id & 0xFF );
            speeds[k] = ctx->unk_64[group].unk_1C[id].unk_DE[3];
        }
    }
    n = k;
    for ( i = 0; i < n - 1; i++ ) {
        best = speeds[i];
        bestId = ids[i];
        for ( j = i + 1; j < n; j++ ) {
            k = i;
            if ( best < speeds[j] ) {
                best = speeds[j];
                bestId = ids[j];
                k = j;
            }
            speeds[k] = speeds[i];
            ids[k] = ids[i];
            speeds[i] = best;
            ids[i] = bestId;
        }
    }
    for ( i = 0; i < 11; i++ ) {
        ctx->unk_10[i] = 0xFFFF;
    }
    ctx->unk_C = 0;
    j = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = party[i];
        for ( ; j < n; j++ ) {
            if ( ctx->unk_25E8->unk_1C[id].unk_DE[3] >= speeds[j] ) {
                break;
            }
            ctx->unk_10[ctx->unk_C] = ids[j];
            order[ctx->unk_C] = speeds[j];
            ctx->unk_C++;
        }
        ctx->unk_10[ctx->unk_C] = ( 4 << 8 ) | ( party[i] & 0xFF );
        order[ctx->unk_C] = ctx->unk_25E8->unk_1C[id].unk_DE[3];
        ctx->unk_C++;
    }
    for ( ; j < n; j++ ) {
        ctx->unk_10[ctx->unk_C] = ids[j];
        order[ctx->unk_C] = speeds[j];
        ctx->unk_C++;
    }
    for ( i = ctx->unk_C - 1; i > 0; i-- ) {
        if ( ( ctx->unk_10[i] >> 8 ) == 4 && ( ctx->unk_10[i - 1] >> 8 ) == 4 ) {
            continue;
        }
        diff = order[i] - order[i - 1];
        for ( j = 0; j < 10; j++ ) {
            if ( diff < D_800C8E60[j] ) {
                break;
            }
        }
        if ( func_8006C054( 100, D_800C8E88[j] ) ) {
            func_8006C4FC( &ctx->unk_10[i], &ctx->unk_10[i - 1] );
            func_8006C4FC( &order[i], &order[i - 1] );
        }
    }
    if ( ctx->unk_25E8->unk_1C[1].unk_F9 == 1 ) {
        for ( i = 0; i < ctx->unk_C; i++ ) {
            if ( ctx->unk_10[i] == 0x401 ) {
                break;
            }
        }
        if ( i == ctx->unk_C ) {
            return;
        }
        func_8006C4FC( &ctx->unk_10[i], &ctx->unk_10[0] );
    }
    if ( ctx->unk_25E8->unk_1C[1].unk_F9 == 4 && ctx->unk_25E8->unk_1C[1].unk_110[1].unk_0 == 2 ) {
        cmd = ctx->unk_25E8->unk_1C[1].unk_110[0];
        ctx->unk_25E8->unk_1C[1].unk_110[0] = ctx->unk_25E8->unk_1C[1].unk_110[1];
        ctx->unk_25E8->unk_1C[1].unk_110[1] = cmd;
        ctx->unk_25E8->unk_1C[1].unk_110[0].unk_0 |= 0x10;
        ctx->unk_25E8->unk_1C[1].unk_110[1].unk_0 &= 0xF;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_8006EB1C);
#endif


/*
================
func_8006F0C4

Takes entry unk_28 of unk_10 into unk_2C and unk_30; true for group 4
================
*/
s32 func_8006F0C4( UnkCtx_80071C48 *ctx )
{
    ctx->unk_2C = ctx->unk_10[ctx->unk_28] >> 8;
    ctx->unk_30 = ctx->unk_10[ctx->unk_28] & 0xFF;
    return ctx->unk_2C == 4;
}

/*
================
func_8006F100

Starts command cmd of unit: the handler unk_18E (1 for commands 1 and 3, 2, 0x11, 0xF, 0xE for
the others) and no target. Under command 3 a unit of kind 2 with command 0x36 draws its
command anew: a row of D_800C8F08 by its unk_DE[8] (D_800C8EB4), then an entry of the row
================
*/
void func_8006F100( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 cmd )
{
    s32 id;

    unit->unk_18E = 0;
    switch ( cmd ) {
    case 1:
        func_800808A8( unit, 0 );
    case 3:
        unit->unk_18E = 1;
        if ( unit->unk_4 == NULL ) {
            break;
        }
        if ( unit->unk_0 == 2 && unit->unk_128->unk_1 == 0x36 ) {
            // RULE-EXCEPTION: R30, retail keeps the row and the id in one register (s0)
            id = D_800C8EB4[unit->unk_DE[8]][rand() & 0xF];
            id = D_800C8F08[id][rand() % D_800C8F04[id]];
            unit->unk_128->unk_1 = id;
            unit->unk_128->unk_4 = ( D_800173E4[id].unk_6_2 & 0x18 ) ? 4 : -1;
            unit->unk_128->unk_6 = -1;
            func_80070600( unit, unit->unk_1D, 41 );
        }
        break;
    case 4:
        unit->unk_18E = 2;
        break;
    case 5:
        unit->unk_18E = 0x11;
        break;
    case 0xFC:
        unit->unk_18E = 0xE;
        break;
    case 0xFD:
    case 0xFE:
        unit->unk_18E = 2;
        break;
    case 0xFF:                  // its own label: retail's case tree splits at 0xFB
        unit->unk_18E = 2;
        break;
    case 0xFB:
        unit->unk_18E = 0xF;
        break;
    }
    unit->unk_12E = 0xFF;
    unit->unk_12C = 0xFF;
    unit->unk_18D = 0;
    unit->unk_100 &= ~0x4;
    unit->unk_100 &= ~0x40;
    unit->unk_100 &= ~0x80;
    unit->unk_100 &= ~0x800;
    unit->unk_100 &= ~0x10;
}

/*
================
func_8006F330

func_800996D8 (858BC) for a unit whose unk_4->unk_2E is set or that has state bit 4 or 22;
-1 for the others
================
*/
s32 func_8006F330( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( unit->unk_4->unk_2E != 0 || func_800705D0( unit->unk_1D, 4 )
         || func_800705D0( unit->unk_1D, 22 ) ) {
        return func_800996D8( ctx, unit );
    }
    return -1;
}

/*
================
func_8006F3B4

Resets the unit's command: unk_0 0xFF, unk_1 0, unk_2 the last of the eight slots that unk_8
enables (unk_74) with unk_6C 0xFF, or slot 7 when it is enabled
================
*/
void func_8006F3B4( UnkUnit_80071C48 *unit )
{
    s32 i;

    unit->unk_128->unk_0 = 0xFF;
    unit->unk_128->unk_1 = 0;
    if ( unit->unk_4 != NULL || unit->unk_8->unk_2C[0][5] == 0 ) {
        D_800D2DF4.unk_6 = -1;
    }
    for ( i = 0; i < 8; i++ ) {
        if ( unit->unk_8->unk_74[i] != 0 && ( unit->unk_8->unk_6C[i] == 0xFF || i == 7 ) ) {
            unit->unk_128->unk_2 = i;
        }
    }
}

/*
================
func_8006F464

Picks the unit's command by its state bits: none for 25, 8 or 3; a reset command for 4 (and
flag 0x2 three times in four) and 2; else func_80098264 (858BC) picks it
================
*/
void func_8006F464( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( func_800705D0( unit->unk_1D, 25 ) || func_800705D0( unit->unk_1D, 8 )
         || func_800705D0( unit->unk_1D, 3 ) ) {
        unit->unk_128->unk_0 = 0;
        unit->unk_128->unk_1 = 0;
    } else if ( func_800705D0( unit->unk_1D, 4 ) ) {
        func_8006F3B4( unit );
        if ( func_8006C054( 100, 75 ) ) {
            unit->unk_100 |= 0x2;
        }
    } else if ( func_800705D0( unit->unk_1D, 2 ) ) {
        func_8006F3B4( unit );
    } else {
        func_80098264( ctx, unit );
    }
}

/*
================
func_8006F554

The last party character whose unit has bit 6 of unk_1D set, -1 for none
================
*/
s32 func_8006F554( UnkCtx_80071C48 *ctx )
{
    s32 i;
    s32 id;
    s32 found;

    found = -1;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        if ( func_800705D0( ctx->unk_25E8->unk_1C[id].unk_1D, 6 ) ) {
            found = id;
        }
    }
    return found;
}

/*
================
func_8006F600
================
*/
void func_8006F600( s32 group, s32 slot )
{
    s32 n;

    n = D_801179E8.unk_0;
    D_801179E8.unk_4[n] = group;
    D_801179E8.unk_C[n] = slot;
    D_801179E8.unk_0++;
}

/*
================
func_8006F638

Takes slot out of group's list, and the group out of the list in use once it is empty
================
*/
void func_8006F638( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    UnkGroup_80071C48 *grp;
    s32 i;
    s32 j;

    grp = &ctx->unk_64[group];
    for ( i = j = 0; i < grp->unk_A; i++, j++ ) {
        if ( grp->unk_C[i] == slot ) {
            j++;
        }
        grp->unk_C[i] = grp->unk_C[j];
    }
    if ( --grp->unk_A == 0 ) {
        for ( i = j = 0; i < ctx->unk_50; i++, j++ ) {
            if ( ctx->unk_54[i] == group ) {
                j++;
            }
            ctx->unk_54[i] = ctx->unk_54[j];
        }
        ctx->unk_50--;
    }
}

/*
================
func_8006F734
================
*/
s32 func_8006F734( UnkUnit_80071C48 *unit )
{
    if ( func_800705D0( unit->unk_1D, 9 ) || unit->unk_C <= 0 ) {
        return 0;
    }
    return 1;
}

/*
================
func_8006F780
================
*/
s32 func_8006F780( UnkCtx_80071C48 *ctx )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        n += func_8006F804( ctx, 4, D_80134BD8.unk_0[i] );
    }
    return n;
}

/*
================
func_8006F804
================
*/
s32 func_8006F804( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    if ( group == -1 ) {
        return 1;
    }
    if ( slot != -1 ) {
        return func_8006F734( &ctx->unk_64[group].unk_1C[slot] ) != 0;
    }
    return ctx->unk_64[group].unk_A != 0;
}

/*
================
func_8006F880
================
*/
void func_8006F880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 group;

    group = unit->unk_128->unk_4;
    if ( unit->unk_128->unk_6 == -1 ) {
        unit->unk_128->unk_4 = ctx->unk_54[0];
    } else if ( ctx->unk_64[group].unk_A == 0 ) {
        group = ctx->unk_54[0];
        unit->unk_128->unk_4 = group;
        unit->unk_128->unk_6 = ctx->unk_64[group].unk_C[0];
    } else {
        unit->unk_128->unk_6 = ctx->unk_64[group].unk_C[0];
    }
}

/*
================
func_8006F900

Sets where move ends (unk_2C): at unit's own group, -2: the start unk_7540; -1: the mean of
every unit in the groups in use; slot -1: the mean of group's units; else at the target (its
unk_158 when unit has flag 0x4). R36: an implicit-int definition that falls off its end, as
retail does: it keeps $v0 live at the exits (its early-out branches leave their delay slots
empty), so it is written s32 with no return value
================
*/
s32 func_8006F900( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkMove_8006C250 *move,
                   s32 group, s32 slot )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *target;
    s32 n;
    s32 i;
    s32 j;

    move->unk_2C = ctx->unk_7540;
    if ( group == unit->unk_2 || group == -2 ) {
        return;
    }
    if ( group == -1 ) {
        n = 0;
        for ( i = 0; i < ctx->unk_50; i++ ) {
            grp = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < grp->unk_A; j++ ) {
                target = &grp->unk_1C[grp->unk_C[j]];
                move->unk_2C.vx += target->unk_194.unk_2C.vx;
                move->unk_2C.vy += target->unk_194.unk_2C.vy;
                move->unk_2C.vz += target->unk_194.unk_2C.vz;
                n++;
            }
        }
        move->unk_2C.vx /= n;
        move->unk_2C.vy /= n;
        move->unk_2C.vz /= n;
    } else if ( slot == -1 ) {
        grp = &ctx->unk_64[group];
        n = 0;
        for ( i = 0; i < grp->unk_A; i++ ) {
            target = &grp->unk_1C[grp->unk_C[i]];
            move->unk_2C.vx += target->unk_194.unk_2C.vx;
            move->unk_2C.vy += target->unk_194.unk_2C.vy;
            move->unk_2C.vz += target->unk_194.unk_2C.vz;
            n++;
        }
        move->unk_2C.vx /= n;
        move->unk_2C.vy /= n;
        move->unk_2C.vz /= n;
    } else if ( unit->unk_100 & 0x4 ) {
        func_8006CF34( move, &ctx->unk_64[group].unk_1C[slot].unk_158 );
    } else {
        move->unk_2C = ctx->unk_64[group].unk_1C[slot].unk_194.unk_2C;
    }
}

/*
================
func_8006FC2C

func_8006F900's position for pos, each unit's offset unk_168 added (func_8006CEF4): -2: the
start unk_7540; -1: the mean of every unit in the groups in use; slot -1: the mean of group's
units; else the target. R36: an implicit-int definition that falls off its end, as
func_8006F900 (its early return leaves the branch delay slot empty)
================
*/
s32 func_8006FC2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot,
                   VECTOR *pos )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *target;
    s32 n;
    s32 i;
    s32 j;

    *pos = ctx->unk_7540;
    if ( group == -2 ) {
        return;
    }
    if ( group == -1 ) {
        n = 0;
        for ( i = 0; i < ctx->unk_50; i++ ) {
            grp = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < grp->unk_A; j++ ) {
                target = &grp->unk_1C[grp->unk_C[j]];
                pos->vx += target->unk_194.unk_2C.vx;
                pos->vy += target->unk_194.unk_2C.vy;
                pos->vz += target->unk_194.unk_2C.vz;
                func_8006CEF4( pos, &target->unk_168 );
                n++;
            }
        }
        if ( n != 0 ) {
            pos->vx /= n;
            pos->vy /= n;
            pos->vz /= n;
        }
    } else if ( slot == -1 ) {
        grp = &ctx->unk_64[group];
        n = 0;
        for ( i = 0; i < grp->unk_A; i++ ) {
            target = &grp->unk_1C[grp->unk_C[i]];
            pos->vx += target->unk_194.unk_2C.vx;
            pos->vy += target->unk_194.unk_2C.vy;
            pos->vz += target->unk_194.unk_2C.vz;
            func_8006CEF4( pos, &target->unk_168 );
            n++;
        }
        if ( n != 0 ) {
            pos->vx /= n;
            pos->vy /= n;
            pos->vz /= n;
        }
    } else if ( group >= 0 && slot >= 0 ) {
        target = &ctx->unk_64[group].unk_1C[slot];
        *pos = target->unk_194.unk_2C;
        func_8006CEF4( pos, &target->unk_168 );
    }
}

/*
================
func_8006FF60
================
*/
s32 func_8006FF60( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 arg3 )
{
    if ( group == -1 || slot == -1 ) {
        return 7;
    }
    return ctx->unk_64[group].unk_1C[slot].unk_104 + arg3;
}

/*
================
func_8006FFB4

1 with a chance of 16, 8, 4, 2 or 1 in 16, by the first byte of command id's D_80016460 record
(func_8009E06C)
================
*/
s32 func_8006FFB4( s32 id )
{
    s32 chance[5] = { 16, 8, 4, 2, 1 };

    return func_8006C054( 16, chance[func_8009E06C( id )] );
}

/*
================
func_8007001C

When unit's current command has unk_3 set: builds message 15 (func_8007D660) for the
context's unit and the low nibble of the command's unk_1, and clears unk_3
================
*/
void func_8007001C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( unit->unk_128->unk_3 != 0 ) {
        // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
        func_8007D660( 15, 0, ctx->unk_30, unit->unk_128->unk_1 & 0xF, 0, 0, 0 );
        unit->unk_128->unk_3 = 0;
    }
}

/*
================
func_80070088

Clears the context's state record unk_25EC (bits, counters and values) when mode is 0 (the
context's counterpart of func_800701DC)
================
*/
s32 func_80070088( UnkCtx_80071C48 *ctx, s32 mode )
{
    UnkState_80080554 *state = &ctx->unk_25EC;

    if ( mode == 0 ) {
        memset( state->unk_0, 0, sizeof( state->unk_0 ) );
        // BUG: clears 0x20 bytes from the 16 counters, which runs over the first half of the
        // values (cleared next anyway)
        memset( state->unk_2, 0, sizeof( state->unk_12 ) );
        memset( state->unk_12, 0, sizeof( state->unk_12 ) );
    }
    return 0;
}

/*
================
func_800700E4
================
*/
void func_800700E4( UnkUnit_80071C48 *unit )
{
    if ( unit->unk_4 ) {
        unit->unk_C = unit->unk_4->unk_4;
        unit->unk_10 = unit->unk_4->unk_6;
    } else {
        unit->unk_C = unit->unk_8->unk_4C;
        unit->unk_10 = unit->unk_8->unk_50;
    }
}

/*
================
func_8007012C
================
*/
void func_8007012C( UnkUnit_80071C48 *unit )
{
    if ( unit->unk_4 ) {
        unit->unk_4->unk_4 = unit->unk_C;
        unit->unk_4->unk_6 = unit->unk_10;
    }
}

/*
================
func_80070160
================
*/
void func_80070160( UnkUnit_80071C48 *unit )
{
    if ( unit->unk_4 ) {
        unit->unk_14 = unit->unk_4->unk_8;
        unit->unk_18 = unit->unk_4->unk_A;
    } else {
        unit->unk_14 = unit->unk_8->unk_54;
        unit->unk_18 = unit->unk_8->unk_56;
    }
}

/*
================
func_800701A8
================
*/
void func_800701A8( UnkUnit_80071C48 *unit )
{
    if ( unit->unk_4 ) {
        unit->unk_4->unk_8 = unit->unk_14;
        unit->unk_4->unk_A = unit->unk_18;
    }
}

/*
================
func_800701DC

Clears the unit's state bits and their counters: mode 0 and 6 all of them (0 then takes the
first byte from unk_4 and starts the counters of states 4 and 3 at random), mode 8 the first
eight
================
*/
void func_800701DC( UnkUnit_80071C48 *unit, s32 mode )
{
    if ( unit->unk_4 ) {
        switch ( mode ) {
        case 0:
            memset( unit->unk_1D, 0, sizeof( unit->unk_1D ) );
            memset( unit->unk_24, 0, sizeof( unit->unk_24 ) );
            memset( unit->unk_5C, 0, sizeof( unit->unk_5C ) );
            unit->unk_1D[0] = unit->unk_4->unk_1;
            if ( func_800705D0( unit->unk_1D, 4 ) ) {
                unit->unk_24[4] = -( ( rand() & 8 ) + 1 );
            }
            if ( func_800705D0( unit->unk_1D, 3 ) ) {
                unit->unk_24[3] = -1 - ( rand() & 3 );
            }
            break;
        case 6:
            memset( unit->unk_1D, 0, sizeof( unit->unk_1D ) );
            memset( unit->unk_24, 0, sizeof( unit->unk_24 ) );
            memset( unit->unk_5C, 0, sizeof( unit->unk_5C ) );
            unit->unk_4->unk_1 = 0;
            break;
        case 8:
            memset( unit->unk_1D, 0, 1 );
            memset( unit->unk_24, 0, 8 );
            memset( unit->unk_5C, 0, 8 * sizeof( unit->unk_5C[0] ) );
            unit->unk_4->unk_1 = 0;
            func_80070670( unit, unit->unk_1D, 8 );
            unit->unk_24[8] = 0;
            break;
        }
    } else if ( mode == 0 || mode == 6 ) {
        memset( unit->unk_1D, 0, sizeof( unit->unk_1D ) );
        memset( unit->unk_24, 0, sizeof( unit->unk_24 ) );
        memset( unit->unk_5C, 0, sizeof( unit->unk_5C ) );
    }
}

/*
================
func_800703AC

Copies the four bytes unk_20 of the unit's entry unk_4->unk_24[1] (D_800139CC) into unk_F5
================
*/
void func_800703AC( UnkUnit_80071C48 *unit )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        if ( unit->unk_4->unk_24[1] >= 0 ) {
            unit->unk_F5[i] = D_800139CC[unit->unk_4->unk_24[1]].unk_20[i];
        }
    }
}

/*
================
func_80070404

Sets the state bits of unk_F5 that the flags of unk_8->unk_88 give
================
*/
void func_80070404( UnkUnit_80071C48 *unit )
{
    if ( unit->unk_8->unk_88 & 0x4000 ) {
        func_80070600( unit, unit->unk_F5, 8 );
        func_80070600( unit, unit->unk_F5, 0x1A );
        func_80070600( unit, unit->unk_F5, 3 );
        func_80070600( unit, unit->unk_F5, 4 );
        func_80070600( unit, unit->unk_F5, 2 );
        func_80070600( unit, unit->unk_F5, 0x19 );
        func_80070600( unit, unit->unk_F5, 0x18 );
        func_80070600( unit, unit->unk_F5, 0xB );
    }
    if ( unit->unk_8->unk_88 & 0x2000 ) {
        func_80070600( unit, unit->unk_F5, 0x1A );
        func_80070600( unit, unit->unk_F5, 3 );
        func_80070600( unit, unit->unk_F5, 4 );
        func_80070600( unit, unit->unk_F5, 0xB );
    }
    if ( unit->unk_8->unk_88 & 0x1 ) {
        func_80070600( unit, unit->unk_F5, 0x19 );
    }
}

/*
================
func_8007054C
================
*/
void func_8007054C( UnkUnit_80071C48 *unit, s32 arg1 )
{
    if ( unit->unk_4 ) {
        if ( arg1 < 2 ) {
            if ( arg1 >= 0 ) {
                memset( unit->unk_F5, 0, 4 );
                func_800703AC( unit );
            }
        }
    } else if ( arg1 < 2 ) {
        if ( arg1 >= 0 ) {
            memset( unit->unk_F5, 0, 4 );
            func_80070404( unit );
        }
    }
}

/*
================
func_800705D0

Bit bit of the bit array bits, most significant first
================
*/
s32 func_800705D0( u8 *bits, s32 bit )
{
    return bits[bit / 8] & ( 0x80 >> ( bit % 8 ) );
}

/*
================
func_80070600

Sets bit bit of the bit array bits; the first byte of unit's unk_1D also goes to its unk_4.
R36: an implicit-int definition that falls off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: the callers that ignore the result (33EE8's
// D_800C839C handlers, func_80049AC4) set their own $v0 after the call as GCC does only for a
// call that returns a value
s32 func_80070600( UnkUnit_80071C48 *unit, u8 *bits, s32 bit )
{
    bits[bit / 8] |= 0x80 >> ( bit % 8 );
    if ( unit && unit->unk_4 && unit->unk_1D == bits && bit < 8 ) {
        unit->unk_4->unk_1 = unit->unk_1D[0];
    }
}

/*
================
func_80070670

Clears bit bit of the bit array bits, as func_80070600
================
*/
void func_80070670( UnkUnit_80071C48 *unit, u8 *bits, s32 bit )
{
    bits[bit / 8] &= ~( 0x80 >> ( bit % 8 ) );
    if ( unit && unit->unk_4 && unit->unk_1D == bits && bit < 8 ) {
        unit->unk_4->unk_1 = unit->unk_1D[0];
    }
}

/*
================
func_800706E0

Whether unit's command at the unit of group and slot lands: never on slot 1 of group 4 with
unk_F9 3, nor when the target's command is other than kind 1 or 0xFF; always with sure; else not
with the unit's state bits 8, 3 or 7, and then by the chance of its stat unk_DE[7] in 100
================
*/
s32 func_800706E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot,
                   s32 sure )
{
    UnkUnit_80071C48 *target;
    s32 chance;

    if ( group < 0 || slot < 0 ) {
        return 0;
    }
    target = &ctx->unk_64[group].unk_1C[slot];
    if ( target->unk_0 == 1 && target->unk_2 == 4 && target->unk_F9 == 3 ) {
        return 0;
    }
    if ( target->unk_128->unk_0 != 1 && target->unk_128->unk_0 != 0xFF ) {
        return 0;
    }
    if ( sure ) {
        return sure;
    }
    if ( func_800705D0( unit->unk_1D, 8 ) || func_800705D0( unit->unk_1D, 3 ) ) {
        return 0;
    }
    chance = unit->unk_DE[7];
    if ( func_800705D0( unit->unk_1D, 7 ) ) {
        return 0;
    }
    return func_8006C054( 100, chance );
}

/*
================
func_800707F4
================
*/
void func_800707F4( UnkCtx_80071C48 *ctx, VECTOR *pos )
{
    if ( func_8002DCCC() == 0 ) {
        func_8002DC34( 0xFF, 0, 0, 0xFA, 0, 0, 1, -1 );
    }
    func_80088870( ctx, 0x2000, 0x800, 0x800, -12, 0, 2 );
    func_80088870( ctx, 0x10, 0x10, 0x10, -12, 0, 4 );
    ctx->unk_6EE4.unk_14.unk_2C = *pos;
    func_80079FE4( ctx, 0x20 );
    func_800641E0( 0x1A );
}

/*
================
func_800708E0

False when the unit has one of the state bits of list kind of D_800C8F58 (-1 ends), or, for
kind 0, when its unk_4 has unk_2E set
================
*/
s32 func_800708E0( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 kind )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 ok;

    grp = &ctx->unk_64[group];
    unit = &grp->unk_1C[slot];
    ok = 1;
    for ( i = 0; i < 7; i++ ) {
        if ( D_800C8F58[kind][i] == -1 ) {
            break;
        }
        if ( func_800705D0( unit->unk_1D, D_800C8F58[kind][i] ) ) {
            ok = 0;
        }
    }
    if ( kind == 0 && unit->unk_4->unk_2E ) {
        ok = 0;
    }
    return ok;
}

INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_800709D0);
#ifdef NON_MATCHING
/*
================
func_800709D0

Whether the target (group, slot) blocks unit's command: only a group-4 target whose current
command is of kind 1 can, by the D_800C8F84 chance of its unk_DE[8], state bit 0x12, bit 0x15 of
unk_F5 with its unk_C at colour 2 of its unk_10 (func_8004600C), the battle's state bit 5, or,
for a target of kind 1, unk_F9 3 or a command 15 at full unk_C. Sets or clears unit's flag 0x1
by it, and a blocking target gets func_800808A8( 8 )

NON_MATCHING: one instruction short. Retail tests the command's kind with xori/bnez and jumps to the
flag-clearing store when it is not 1 (as a branch on a materialised == does); this compare
branches to the if ( block ) test instead. Tried: an explicit ^, the set/clear inside the kind
test with its own else, and the kind folded into the set test
Lane 21: a static inline returning cmd->unk_0 == 1 gives retail's xori/bnez (3 words left: the
branch is not threaded past the if ( block ) test); block = unk_0 == 1; if ( block ) threads but
drops the block = 0 at the top. A one-case switch, an else { block = 0; }: flat
================
*/
s32 func_800709D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot )
{
    UnkUnit_80071C48 *target;
    s32 block;

    block = 0;
    if ( group != 4 ) {
        unit->unk_100 &= ~1;
        return 0;
    }
    target = &ctx->unk_64[group].unk_1C[slot];
    if ( target->unk_128->unk_0 == 1 ) {
        block = func_8006C054( 100, D_800C8F84[target->unk_DE[8]] );
        if ( func_800705D0( target->unk_1D, 0x12 ) ) {
            block = 1;
        }
        if ( func_800705D0( target->unk_F5, 0x15 )
             && func_8004600C( target->unk_C, target->unk_10 ) == 2 ) {
            block = 1;
        }
        if ( func_800705D0( ctx->unk_25EC.unk_0, 5 ) ) {
            block = 1;
        }
        if ( target->unk_0 == 1 ) {
            if ( target->unk_F9 == 3 ) {
                block = 1;
            }
            if ( target->unk_128->unk_1 == 15 && target->unk_C == target->unk_10 ) {
                block = 1;
            }
        }
    }
    if ( block ) {
        unit->unk_100 |= 1;
    } else {
        unit->unk_100 &= ~1;
    }
    if ( block ) {
        func_800808A8( target, 8 );
    }
    return block;
}
#endif

#ifdef NON_MATCHING
/*
================
func_80070B78

The amount of unit's pending action against it (its unk_154 or the stats of the unit of its
unk_12C and unk_12E, by the kind of that unit's command), times unk_152 (then cleared), not
below 0, scaled by func_80080284( unit, 7 ) / 16 and at most 9999; unk_10E[0] gets the kind's
element byte. With state bit 9 its unk_C; the command ids 0x33 (kinds 0xFE and 3 for slot 2)
and 0xE, 0x47, 0x48 (kind 0xFD) give unk_154 as it is (retail cross-jumps the three returns)

NON_MATCHING: same opcodes as retail (2026-12-01; the two bytes it reads, unk_5 of
UnkEntry_80015F2C and unk_3 of UnkEntry_8001CC84, are in game_tables.h now); left: unit, kind
and value rotate through $s0..$s2 (retail: value $s0, kind $s1, unit $s2). A global-alloc
priority wall: value is live from the entry (the uninitialised default path), so its priority
is the lowest of the three. Exact only when every value reference from the multiply on is
weighted by two loop levels (the tail inside two nested do { } while ( 0 ): a fakematch, R17).
A third pseudo for the tail (s4) and a static inline helper for it (score 373) do not help
================
*/
s32 func_80070B78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkUnit_80071C48    *actor;
    s32                 value;
    s32                 slot;
    s32                 def;
    s32                 kind;
    s32                 id;
    u8                  cmd;

    slot = unit->unk_12E;
    actor = &ctx->unk_64[unit->unk_12C].unk_1C[slot];
    kind = actor->unk_128->unk_0;
    id = actor->unk_128->unk_1;
    if ( func_800705D0( unit->unk_1D, 9 ) ) {
        unit->unk_152 = 0;
        return unit->unk_C;
    }
    def = unit->unk_DE[5];
    if ( unit->unk_100 & 0x1 ) {
        def = 0;
    }
    switch ( kind ) {
    case 0xFF:
        value = func_8006C180( func_8006C180( actor->unk_DE[4] * 2 - def, 10, 0 ),
                               D_8001D7EA[unit->unk_FA], -1 );
        unit->unk_10E[0] = actor->unk_F0;
        break;
    case 1:
        value = func_8006C180( func_8006C180( actor->unk_DE[4] * 2 - def, 10, 0 ),
                               D_8001D7EA[actor->unk_FA], 1 );
        if ( func_800705D0( actor->unk_F5, 0x16 ) && func_8006C054( 100, 75 ) ) {
            value *= 2;
        }
        unit->unk_10E[0] = actor->unk_F0;
        break;
    case 3:
        if ( unit->unk_100 & 0x880 ) {
            slot = 2;
        }
        switch ( slot ) {
        case 0:
            value = func_8006C180( func_8006C180( unit->unk_154, 10, 0 ),
                                   D_8001D7EA[actor->unk_FA], 1 );
            unit->unk_10E[0] = D_80015F2C[id].unk_5;
            break;
        case 1:
            value = func_8006C180( func_8006C180( unit->unk_154, 10, 0 ),
                                   D_8001D7EA[actor->unk_FA], 1 );
            unit->unk_10E[0] = D_80016460[id & 0xF].unk_5;
            if ( ( id & 0xF ) == 12 ) {
                unit->unk_10E[0] |= actor->unk_F0;
            }
            break;
        case 2:
            if ( actor->unk_128->unk_1 == 0x33 ) {
                unit->unk_152 = 0;
                return unit->unk_154;
            }
            value = func_8006C180( func_8006C180( unit->unk_154 - unit->unk_DE[6], 10, 0 ),
                                   D_8001D7EA[actor->unk_FA], 1 );
            unit->unk_10E[0] = D_800173E4[id].unk_7;
            break;
        }
        break;
    case 5:
        value = func_8006C180( unit->unk_154 - unit->unk_DE[6], 10, 0 );
        unit->unk_10E[0] = D_8001DA30[id].unk_2;
        break;
    case 0xFE:
        if ( actor->unk_128->unk_1 == 0x33 ) {
            unit->unk_152 = 0;
            return unit->unk_154;
        }
        value = func_8006C180( unit->unk_154 - unit->unk_DE[6], 10, 0 );
        unit->unk_10E[0] = D_800173E4[id].unk_7;
        break;
    case 0xFD:
        cmd = actor->unk_128->unk_1;
        if ( cmd == 0xE || cmd == 0x47 || cmd == 0x48 ) {
            unit->unk_152 = 0;
            return unit->unk_154;
        }
        value = func_8006C180( unit->unk_154, 10, 0 );
        unit->unk_10E[0] = D_8001CC84[id].unk_3;
        break;
    }
    // BUG: value is not set for any other kind (R36: as retail)
    value *= unit->unk_152;
    unit->unk_152 = 0;
    if ( value < 0 ) {
        value = 0;
    }
    value = value * func_80080284( unit, 7 ) / 16;
    if ( value >= 10000 ) {
        value = 9999;
    }
    return value;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_80070B78);
#endif

/*
================
func_80070FEC

Scales the unit's record by unk_1D2 (4096 = 1.0); unless keep is set, scales its offsets and
unk_104..unk_108 too
================
*/
void func_80070FEC( UnkUnit_80071C48 *unit, s32 keep )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[unit->unk_1D0];
    obj->unk_0.unk_1C.vx = obj->unk_0.unk_1C.vy = obj->unk_0.unk_1C.vz = unit->unk_1D2;
    if ( !keep ) {
        unit->unk_168.vx = unit->unk_168.vx * unit->unk_1D2 / 4096;
        unit->unk_168.vy = unit->unk_168.vy * unit->unk_1D2 / 4096;
        unit->unk_168.vz = unit->unk_168.vz * unit->unk_1D2 / 4096;
        unit->unk_178.vx = unit->unk_178.vx * unit->unk_1D2 / 4096;
        unit->unk_178.vy = unit->unk_178.vy * unit->unk_1D2 / 4096;
        unit->unk_178.vz = unit->unk_178.vz * unit->unk_1D2 / 4096;
        unit->unk_104 = unit->unk_104 * unit->unk_1D2 / 4096;
        unit->unk_106 = unit->unk_106 * unit->unk_1D2 / 4096;
        unit->unk_108 = unit->unk_108 * unit->unk_1D2 / 4096;
    }
}

/*
================
func_80071184
================
*/
void func_80071184( UnkCtx_80071C48 *ctx )
{
    ctx->unk_6EE4.unk_78 = ctx->unk_6EE4.unk_98;
    ctx->unk_6EE4.unk_B8 = ctx->unk_6EE4.unk_BC;
}

u8 D_800D2A50;                      /* .sbss: func_800711E0's frame counter (bit 0 blinks) */

/*
================
func_800711E0

The party's status window: per party slot (in reverse for the settings 1 and 3) the state
icons of unit unk_1D at state 0, the D_80114CFC panel at state 1 (for D_80114D00 frames), then
the names and the two value pairs of the characters at state 0. The store to the text spacing
D_800D2554 stays above the loads of ch->unk_4/unk_6 because D_800D2554 is an aggregate
(10770.h). buf, the frame's buffer, is not read: its only caller (func_8006A718, 55710) passes
it in $a2
================
*/
void func_800711E0( unkPanel_t *panel, u_long *ot, s32 buf )
{
    s32 step;
    UnkCtx_80071C48 *ctx;
    UnkUnit_80071C48 *unit;
    unkCharacter_t *ch;
    s32 order;
    s32 last;
    s32 first;
    s32 slot;
    s32 colour;
    s32 id;
    s32 bit;
    s32 i;

    ctx = D_800D2DB8;
    func_80057ADC( ot, panel );
    order = D_800D2878 >= 0 ? D_800D2878 : D_80134268.unk_1;
    last = D_800D2E68 - 1;
    if ( order == 3 || order == 1 ) {
        first = last;
        step = -1;
    } else {
        first = 0;
        step = 1;
    }
    slot = first;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[slot];
        unit = &ctx->unk_25E8->unk_1C[id];
        switch ( D_80114CFC[id] ) {
        case 0:
            func_80057310( D_800C8F98[last][i], 14, 16, 8, 40, 0, 0x3C0, 0x107 );
            func_80057310( D_800C8F98[last][i] + 40, 14, 16, 8, 40, 8, 0x3C0, 0x107 );
            func_80057424( 0x380, 0x100 );
            for ( bit = 0; bit < 8; bit++ ) {
                if ( unit->unk_1D[0] & ( 0x80 >> bit ) ) {
                    func_80057310( D_800C8F98[last][i] + bit * 8, 22, 8, 8, bit * 8, 0x38, 0x3D0,
                                   0x101 );
                }
            }
            if ( unit->unk_1D[1] & 0x80 ) {
                func_80057310( D_800C8F98[last][i] + bit * 8, 22, 8, 8, bit * 8, 0x38, 0x3D0,
                               0x101 );
            }
            func_80057424( 0x380, 0x100 );
            break;
        case 1:
            func_80057310( D_800C8F98[last][i] + 2, 3, 80, 24, 8, 0x80, 0x3E0, 0x10A );
            func_80057424( 0x380, 0x100 );
            if ( --D_80114D00[id] == 0 ) {
                D_80114CFC[id] = 0;
            }
            break;
        case 2:                 // a third label (retail's case tree has three nodes)
            break;
        }
        slot += step;
    }
    D_800D2A50++;
    slot = first;
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[slot];
        ch = &D_80133DD8.unk_14[id];
        if ( D_80114CFC[id] == 0 ) {
            D_800D2554.unk_0 = -8;
            colour = func_80045FEC( ch );
            if ( ch->unk_2E != 0 && ( D_800D2EDA & 0x1 ) && ( D_800D2EDA & 0x6 ) != 0x6
                 && ( D_800D2A50 & 1 ) ) {
                colour = D_800D2558;
            }
            func_80057704( D_800C8F98[last][i] + 4, 1, colour, 0, D_800D2854, D_80011ABC[id] );
            D_800D2554.unk_0 = 6;
            func_80057704( D_800C8F98[last][i] + 16, 14, func_800716BC( ch->unk_4, ch->unk_6 ), 1,
                           D_800D2858, ch->unk_4 );
            func_80057704( D_800C8F98[last][i] + 56, 14, func_800716BC( ch->unk_8, ch->unk_A ), 1,
                           D_800D2858, ch->unk_8 );
            func_80057424( 0x3C0, 0x100 );
        }
        slot += step;
    }
}

/*
================
func_800716BC
================
*/
s32 func_800716BC( s32 a, s32 b )
{
    return func_8004600C( a, b );
}

/*
================
func_800716DC
================
*/
void func_800716DC( s32 arg0 )
{
    s32 i;

    D_80114CD0.unk_0 = 1;
    for ( i = 0; i < 4; i++ ) {
        D_80114CFC[i] = 0;
        D_80114D00[i] = 0;
    }
}

/*
================
func_8007171C
================
*/
void func_8007171C( s32 i, u8 arg1 )
{
    D_80114CFC[i] = arg1;
    D_80114D00[i] = 0x40;
}

/*
================
func_80071740

Takes entry list idx of kind as D_800D2DC4 (an empty one: D_8001C8D8[0], and in mode 0
func_80090540); then mode 0 keeps its first id in D_800D2EA8 and opens func_80069604( 7, 0 ),
mode 1 func_80069604( 7, 1 ), mode 2 keeps its last index and first id for func_80069604( 0x46,
1 ). Returns 1, 0 in mode 0, or func_80069604's result
================
*/
s32 func_80071740( s32 arg0, s32 kind, s32 idx, s32 mode )
{
    UnkEntry_8001C8D8   *list;
    s32                 ret;

    list = D_800C8FAC[kind][idx];
    ret = 1;
    if ( list->unk_0 == 0 ) {
        D_800D2DC4 = D_8001C8D8[0];
        if ( mode == 0 ) {
            func_80090540();
        }
    } else {
        D_800D2DC4 = list;
        D_800D2EB6 = list->unk_0 - 1;
        switch ( mode ) {
        case 0:
            D_800D2EA8 = list->unk_2[0];
            func_80069604( 7, 0 );
            ret = 0;
            break;
        case 1:
            ret = func_80069604( 7, 1 );
            break;
        case 2:
            D_800D2D60 = list->unk_0 - 1;
            D_800D2DB0 = list->unk_2[0];
            ret = func_80069604( 0x46, 1 );
            break;
        }
    }
    return ret;
}

/*
================
func_80071864
================
*/
s32 func_80071864( s32 arg0, s32 arg1, s32 arg2, s32 arg3 )
{
    return func_80071740( arg0, 4, arg1 * 4 + arg2, arg3 );
}

/*
================
func_8007188C
================
*/
void func_8007188C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( unit->unk_8->unk_87 & 0x8 ) {
        func_800718C8( ctx, 0, 0x10 );
    }
}

/*
================
func_800718C8
================
*/
void func_800718C8( UnkCtx_80071C48 *ctx, s32 arg1, s16 arg2 )
{
    ctx->unk_7024.unk_0 |= 0x4;
    ctx->unk_7024.unk_F4 = arg2;
    ctx->unk_7024.unk_F6 = arg2;
}

/*
================
func_800718E0
================
*/
void func_800718E0( UnkObj_800A17F0 *obj, s32 arg1 )
{
    obj->unk_50.unk_18 = arg1;
    obj->unk_50.unk_1A = -1;
}

/*
================
func_800718F0

A negative argument leaves its field as it is. R36: an int function that falls off the end, as
in retail, which keeps $v0 live at the exit (implicit int)
================
*/
s32 func_800718F0( UnkObj_800A17F0 *obj, s32 flags, s32 arg2, s32 arg3, s32 arg4, s32 scale )
{
    if ( flags >= 0 ) {
        obj->unk_0 = flags;
    }
    if ( arg2 >= 0 ) {
        func_800718E0( obj, arg2 );
    }
    if ( arg3 >= 0 ) {
        obj->unk_50.unk_14 = arg3;
    }
    if ( arg4 >= 0 ) {
        obj->unk_50.unk_16 = arg4;
    }
    if ( scale ) {
        obj->unk_70.vx = obj->unk_70.vy = 0x1000;
    }
}

/*
================
func_8007197C
================
*/
void func_8007197C( VECTOR *pos, UnkUnit_80071C48 *unit, s32 dy )
{
    *pos = unit->unk_194.unk_2C;
    func_8006CEF4( pos, &unit->unk_178 );
    pos->vy += dy;
}

/*
================
func_800719E8
================
*/
void func_800719E8( VECTOR *pos, UnkUnit_80071C48 *unit, s32 dy )
{
    *pos = unit->unk_194.unk_2C;
    func_8006CEF4( pos, &unit->unk_168 );
    pos->vy += dy;
}

/*
================
func_80071A54
================
*/
void func_80071A54( void )
{
    D_800D2EB6 = 0;
    D_800D2EA8 = 7;
    func_80069604( 7, 0 );
}

/*
================
func_80071A8C
================
*/
UnkMove_8006C250 *func_80071A8C( UnkUnit_80071C48 *unit )
{
    return &unit->unk_194;
}

/*
================
func_80071A94
================
*/
VECTOR *func_80071A94( UnkUnit_80071C48 *unit )
{
    return &unit->unk_168;
}

/*
================
func_80071A9C
================
*/
VECTOR *func_80071A9C( UnkUnit_80071C48 *unit )
{
    return &unit->unk_158;
}

/*
================
func_80071AA4
================
*/
VECTOR *func_80071AA4( UnkUnit_80071C48 *unit )
{
    return &unit->unk_178;
}

/*
================
func_80071AAC

The D_800D2C3C record of unit
================
*/
UnkObj_8008E14C *func_80071AAC( UnkUnit_80071C48 *unit )
{
    return &D_800D2C3C[unit->unk_1D0];
}

/*
================
func_80071AE8
================
*/
s32 func_80071AE8( UnkUnit_80071C48 *unit )
{
    return unit->unk_104 << 8;
}

/*
================
func_80071AF4
================
*/
s32 func_80071AF4( UnkUnit_80071C48 *unit )
{
    return unit->unk_106 << 8;
}

/*
================
func_80071B00
================
*/
s32 func_80071B00( UnkUnit_80071C48 *unit )
{
    return unit->unk_108;
}


/*
================
func_80071B0C
================
*/
s32 func_80071B0C( u8 i )
{
    s32 table[8] = { 40, 50, 60, 80, 100, 150, 200, 300 };

    return table[i] << 8;
}


/*
================
func_80071B7C
================
*/
s32 func_80071B7C( u8 kind )
{
    s32 table[8] = { 400, 400, 400, 500, 550, 600, 700, 800 };

    return table[kind] << 8;
}

/*
================
func_80071BEC
================
*/
s32 func_80071BEC( UnkUnit_80071C48 *unit )
{
    return unit->unk_2;
}

/*
================
func_80071BF8
================
*/
s32 func_80071BF8( UnkUnit_80071C48 *unit )
{
    return unit->unk_0;
}

/*
================
func_80071C04
================
*/
s16 func_80071C04( UnkUnit_80071C48 *unit )
{
    return unit->unk_1D0;
}

/*
================
func_80071C10
================
*/
s32 func_80071C10( UnkCtx_80071C48 *ctx, s32 group, s32 slot )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;

    grp = &ctx->unk_64[group];
    unit = &grp->unk_1C[slot];
    return unit->unk_F1;
}

INCLUDE_ASM("asm/main/nonmatchings/5BA18", func_80071C48);
#ifdef NON_MATCHING
/*
================
func_80071C48

One of the units in the groups in use with the lowest unk_C (the highest when highest is set),
at random; its group and slot go to *group and *slot. NON_MATCHING: register allocation only
(best, j, id and the group pointer get other temporaries than in retail)
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
func_8007E340 closed with a u8 flag): none closer than the base
Lane 21: declaration order, no unit/c local, best via if, the update block reordered, a ?: test:
flat or worse. The permuter's only exact state duplicates the update block under if ( ctx || best )
(a fakematch): retail weights best higher than j and the pointers, the source of that weight is open
================
*/
UnkUnit_80071C48 *func_80071C48( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s32 highest )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s16 groups[8];
    s16 slots[8];
    s16 n;
    s32 best;
    s32 better;
    s32 c;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    best = highest ? 0 : 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        id = ctx->unk_54[i];
        grp = &ctx->unk_64[id];
        for ( j = 0; j < grp->unk_A; j++ ) {
            s = grp->unk_C[j];
            unit = &grp->unk_1C[s];
            c = unit->unk_C;
            if ( c == best ) {
                groups[n] = id;
                slots[n] = s;
                n++;
            } else {
                if ( highest ) {
                    better = best < c;
                } else {
                    better = c < best;
                }
                if ( better ) {
                    best = c;
                n = 1;
                    groups[0] = id;
                    slots[0] = s;
                }
            }
        }
    }
    i = rand() % n;
    *group = groups[i];
    *slot = slots[i];
    return &ctx->unk_64[*group].unk_1C[*slot];
}
#endif

/*
================
func_80071E14

The mean unk_C of the units of group
================
*/
s32 func_80071E14( UnkCtx_80071C48 *ctx, UnkGroup_80071C48 *group )
{
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 sum;

    sum = 0;
    for ( i = 0; i < group->unk_A; i++ ) {
        unit = &group->unk_1C[group->unk_C[i]];
        sum += unit->unk_C;
    }
    return sum / group->unk_A;
}

/*
================
func_80071EAC

One of the groups in use with the most units and, among those, the lowest mean unk_C, at
random; its index goes to *group
================
*/
UnkGroup_80071C48 *func_80071EAC( UnkCtx_80071C48 *ctx, s16 *group )
{
    UnkGroup_80071C48 *grp;
    s16 found[5];
    s16 n;
    s32 most;
    s32 low;
    s32 mean;
    s32 id;
    s32 i;

    most = 0;
    low = 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        id = ctx->unk_54[i];
        grp = &ctx->unk_64[id];
        mean = func_80071E14( ctx, grp );
        if ( grp->unk_A == most ) {
            if ( mean == low ) {
                found[n] = id;
                n++;
                continue;
            }
            if ( mean < low ) {
                low = mean;
                found[0] = id;
                n = 1;
            }
        }
        if ( most < grp->unk_A ) {
            most = grp->unk_A;
            low = mean;
            found[0] = id;
            n = 1;
        }
    }
    i = rand() % n;
    *group = found[i];
    return &ctx->unk_64[*group];
}

/*
================
func_80072048

One of the units in the groups in use with unk_1C of at least min, at random; its group and
slot go to *group and *slot. NULL when there is none
================
*/
UnkUnit_80071C48 *func_80072048( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 min )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s16 groups[8];
    s16 slots[8];
    s16 n;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        id = ctx->unk_54[i];
        grp = &ctx->unk_64[id];
        for ( j = 0; j < grp->unk_A; j++ ) {
            s = grp->unk_C[j];
            unit = &grp->unk_1C[s];
            if ( unit->unk_1C >= min ) {
                groups[n] = id;
                slots[n] = s;
                n++;
            }
        }
    }
    if ( n != 0 ) {
        i = rand() % n;
        *group = groups[i];
        *slot = slots[i];
        return &ctx->unk_64[*group].unk_1C[*slot];
    }
    return NULL;
}

/*
================
func_800721F0

Counts the units of all groups that pass test kind: 0 unk_DE[4] at least value, 1 a bit of
mask in unk_F1, 2 open to mode value (func_8007FEF0), 3 a bit of mask in unk_F2, unk_F4 or
unk_F3, 4 in unk_F4 or unk_F3
================
*/
s32 func_800721F0( UnkCtx_80071C48 *ctx, s16 value, u8 mask, s32 kind )
{
    UnkGroup_80071C48   *grp;
    UnkUnit_80071C48    *unit;
    s16                 level;
    s16                 mode;
    u8                  bits;
    u8                  states;
    s16                 n;
    s32                 i;
    s32                 j;

    switch ( kind ) {
    case 0:
        level = value;
        break;
    case 1:
        bits = mask;
        break;
    case 2:
        mode = value;
        break;
    case 3:
    case 4:
        states = mask;
        break;
    }
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        grp = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < grp->unk_A; j++ ) {
            unit = &grp->unk_1C[grp->unk_C[j]];
            switch ( kind ) {
            case 0:
                if ( unit->unk_DE[4] >= level ) {
                    n++;
                }
                break;
            case 1:
                if ( unit->unk_F1 & bits ) {
                    n++;
                }
                break;
            case 2:
                if ( !func_8007FEF0( unit, mode ) ) {
                    n++;
                }
                break;
            case 3:
                if ( ( unit->unk_F2 & states ) || ( unit->unk_F4 & states )
                     || ( unit->unk_F3 & states ) ) {
                    n++;
                }
                break;
            case 4:
                if ( ( unit->unk_F4 & states ) || ( unit->unk_F3 & states ) ) {
                    n++;
                }
                break;
            }
        }
    }
    return n;
}

/*
================
func_8007240C
================
*/
s32 func_8007240C( UnkCtx_80071C48 *ctx, s32 group )
{
    return func_800721F0( ctx, group, 0, 0 );
}

/*
================
func_80072438
================
*/
s32 func_80072438( UnkCtx_80071C48 *ctx, u8 arg1 )
{
    return func_800721F0( ctx, 0, arg1, 1 );
}

/*
================
func_80072460
================
*/
s32 func_80072460( UnkCtx_80071C48 *ctx, s32 mask, s32 arg2 )
{
    return func_800721F0( ctx, 0, mask, arg2 );
}

/*
================
func_80072488

True when the first unit of group has mask in unk_F4 or unk_F3
================
*/
s32 func_80072488( UnkCtx_80071C48 *ctx, s16 group, u8 mask )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s16 slot;

    grp = &ctx->unk_64[group];
    slot = grp->unk_C[0];
    unit = &grp->unk_1C[slot];
    return ( unit->unk_F4 & mask ) || ( unit->unk_F3 & mask );
}

/*
================
func_800724FC

One of the units with mask in unk_F1, at random: from one of the groups with the most such
units and, among those, the lowest mean unk_C; in it, one of those with the lowest unk_C. Its
group and slot go to *group and *slot. NULL when there is none
================
*/
UnkUnit_80071C48 *func_800724FC( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 mask )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s32 groups[4];
    s32 slots[4];
    s32 most;
    s32 low;
    s32 n;
    s32 count;
    s32 mean;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    most = 0;
    low = 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        count = 0;
        id = ctx->unk_54[i];
        grp = &ctx->unk_64[id];
        mean = func_80071E14( ctx, grp );
        for ( j = 0; j < grp->unk_A; j++ ) {
            s = grp->unk_C[j];
            unit = &grp->unk_1C[s];
            if ( unit->unk_F1 & mask ) {
                count++;
            }
        }
        if ( most == count ) {
            if ( low == mean ) {
                groups[n] = id;
                n++;
            } else if ( mean < low ) {
                low = mean;
                groups[0] = id;
                n = 1;
            }
        } else if ( most < count ) {
            most = count;
            low = mean;
            groups[0] = id;
            n = 1;
        }
    }
    if ( most == 0 ) {
        return NULL;
    }
    low = 0xFFFF;
    i = rand() % n;
    *group = groups[i];
    grp = &ctx->unk_64[*group];
    n = 0;
    for ( j = 0; j < grp->unk_A; j++ ) {
        s = grp->unk_C[j];
        unit = &grp->unk_1C[s];
        if ( unit->unk_F1 & mask ) {
            if ( low == unit->unk_C ) {
                slots[n] = s;
                n++;
            } else if ( unit->unk_C < low ) {
                low = unit->unk_C;
                slots[0] = s;
                n = 1;
            }
        }
    }
    i = rand() % n;
    *slot = slots[i];
    return &ctx->unk_64[*group].unk_1C[*slot];
}

/*
================
func_8007281C

One of the units of all groups open to mode (func_8007FEF0), at random; its group and slot go
to *group and *slot. NULL when there is none
================
*/
UnkUnit_80071C48 *func_8007281C( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s16 mode )
{
    UnkGroup_80071C48   *grp;
    s16                 groups[8];
    s16                 slots[8];
    s16                 n;
    s32                 g;
    s32                 k;
    s32                 i;
    s32                 j;

    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        g = ctx->unk_54[i];
        grp = &ctx->unk_64[g];
        for ( j = 0; j < grp->unk_A; j++ ) {
            k = grp->unk_C[j];
            if ( !func_8007FEF0( &grp->unk_1C[k], mode ) ) {
                groups[n] = g;
                slots[n] = k;
                n++;
            }
        }
    }
    if ( n != 0 ) {
        i = rand() % n;
        *group = groups[i];
        *slot = slots[i];
        return &ctx->unk_64[*group].unk_1C[*slot];
    }
    return NULL;
}

/*
================
func_800729F8

The party unit of character id, NULL when id is not in the party
================
*/
UnkUnit_80071C48 *func_800729F8( s32 id )
{
    UnkCtx_80071C48 *ctx;
    s32 i;

    ctx = D_800D2DB8;
    for ( i = 0; i < D_800D2E68; i++ ) {
        if ( D_80134BD8.unk_0[i] == id ) {
            return &ctx->unk_25E8->unk_1C[id];
        }
    }
    return NULL;
}

/*
================
func_80072A6C

Sets command which (1: the second) of party unit slot
================
*/
void func_80072A6C( UnkCtx_80071C48 *ctx, s32 slot, s32 which, s32 kind, s32 arg4, s32 arg5,
                    s32 group, s32 target, s32 arg8 )
{
    UnkCmd_8008EE10 *cmd;
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_25E8->unk_1C[slot];
    if ( which == 1 ) {
        cmd = &unit->unk_110[1];
    } else {
        cmd = &unit->unk_110[0];
    }
    cmd->unk_0 = kind;
    cmd->unk_1 = arg4;
    cmd->unk_2 = arg5;
    cmd->unk_4 = group;
    cmd->unk_6 = target;
    cmd->unk_3 = arg8;
    if ( which == 2 ) {
        cmd->unk_0 += 0x10;
    }
}

/*
================
func_80072AF0
================
*/
void func_80072AF0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 group, s32 slot )
{
    func_80072A6C( ctx, arg1, arg2, 1, 0, 0, group, slot, 0 );
}

/*
================
func_80072B28
================
*/
void func_80072B28( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 )
{
    func_80072A6C( ctx, arg1, arg2, 2, 0, 0, 0, 0, 0 );
}

/*
================
func_80072B5C
================
*/
void func_80072B5C( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 )
{
    func_80072A6C( ctx, arg1, arg2, 3, arg5, arg6, arg3, arg4, 0 );
}

/*
================
func_80072B9C
================
*/
void func_80072B9C( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6, s32 arg7 )
{
    func_80072A6C( ctx, arg1, arg2, 4, arg5, arg6, arg3, arg4, arg7 );
}

/*
================
func_80072BE0
================
*/
void func_80072BE0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3 )
{
    func_80072A6C( ctx, arg1, arg2, 5, arg3, 0, -1, -1, 0 );
}

/*
================
func_80072C18
================
*/
void func_80072C18( UnkCtx_80071C48 *ctx, s32 slot, s32 arg2 )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_25E8->unk_1C[slot];
    arg2++;
    unit->unk_F9 = arg2;
    unit->unk_FB = arg2 * 25;
}

/*
================
func_80072C58

The units in the groups in use whose unk_8 has flag 0x8000
================
*/
s32 func_80072C58( UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 j;
    s32 n;

    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < group->unk_A; j++ ) {
            unit = &group->unk_1C[group->unk_C[j]];
            if ( unit->unk_8->unk_88 & 0x8000 ) {
                n++;
            }
        }
    }
    return n;
}

/*
================
func_80072D1C

One of the units of group with the lowest unk_C, at random; its slot goes to *slot
================
*/
UnkUnit_80071C48 *func_80072D1C( UnkCtx_80071C48 *ctx, s16 group, s16 *slot )
{
    UnkGroup_80071C48 *grp;
    UnkUnit_80071C48 *unit;
    s16 found[4];
    s16 n;
    s32 low;
    s32 i;

    low = 0xFFFF;
    n = 0;
    grp = &ctx->unk_64[group];
    for ( i = 0; i < grp->unk_A; i++ ) {
        unit = &grp->unk_1C[grp->unk_C[i]];
        if ( unit->unk_C == low ) {
            found[n] = grp->unk_C[i];
            n++;
        } else if ( unit->unk_C < low ) {
            low = unit->unk_C;
            found[0] = grp->unk_C[i];
            n = 1;
        }
    }
    *slot = found[rand() % n];
    return &ctx->unk_64[group].unk_1C[*slot];
}

/*
================
func_80072E98

Of the units of all groups with the highest unk_DE[4], one at random: twice its unk_DE[4] less
unit's unk_DE[5], spread by 10 percent (func_8006C180), then lowered by the D_8001D7EA percentage
of unit's unk_FA
================
*/
s32 func_80072E98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkGroup_80071C48   *grp;
    UnkUnit_80071C48    *cand;
    s16                 groups[8];
    s16                 slots[8];
    s16                 n;
    s32                 high;
    s32                 g;
    s32                 k;
    s32                 i;
    s32                 j;

    high = 0;
    n = 0;
    for ( i = 0; i < ctx->unk_50; i++ ) {
        g = ctx->unk_54[i];
        grp = &ctx->unk_64[g];
        for ( j = 0; j < grp->unk_A; j++ ) {
            k = grp->unk_C[j];
            cand = &grp->unk_1C[k];
            if ( cand->unk_DE[4] == high ) {
                groups[n] = g;
                slots[n] = k;
                n++;
            } else if ( high < cand->unk_DE[4] ) {
                high = cand->unk_DE[4];
                n = 1;
                groups[0] = g;
                slots[0] = k;
            }
        }
    }
    i = rand() % n;
    g = groups[i];
    k = slots[i];
    cand = &ctx->unk_64[g].unk_1C[k];
    return func_8006C180( func_8006C180( cand->unk_DE[4] * 2 - unit->unk_DE[5], 10,
                                         0 ),
                          D_8001D7EA[unit->unk_FA], -1 );
}

/*
================
func_80073064

unk_5C[bit] while bit bit of unk_1D is set, else 0
================
*/
s16 func_80073064( UnkUnit_80071C48 *unit, s16 bit )
{
    return func_800705D0( unit->unk_1D, bit ) ? unit->unk_5C[bit] : 0;
}

/*
================
func_800730C0

True when every party unit's unk_4 has unk_2E set
================
*/
s32 func_800730C0( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        unit = &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]];
        if ( unit->unk_4->unk_2E ) {
            n++;
        }
    }
    return n == D_800D2E68;
}

/*
================
func_80073150

Battle state handler 0 (D_800C8FD0[0]): step 0 sets the camera moves unk_7024.unk_24[0] and
unk_7024.unk_24[1] up and the two camera handlers to 4; step 1 waits for handler unk_7024.unk_E4[0]
to reach 0; step 2 takes the picture (func_8006E06C) and goes on to state 1. An int that returns no
value, like 62670's handlers; its state change is two plain stores (Btl_SetState's parameter makes
GCC keep the dispatch's constant 1 in a saved register instead)
================
*/
s32 func_80073150( UnkCtx_80071C48 *ctx )
{
    D_800D2874 = 0;
    switch ( ctx->unk_0 ) {
    case 0:
        func_80069604( 2, 0 );
        ctx->unk_7024.unk_24[0].unk_1C.vx = -0x2FB00;
        ctx->unk_7024.unk_24[0].unk_1C.vy = -0x5700;
        ctx->unk_7024.unk_24[0].unk_1C.vz = 0x3000;
        ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
        ctx->unk_7024.unk_24[1].unk_1C.vy = -0x3200;
        ctx->unk_7024.unk_24[1].unk_1C.vz = -0xFC00;
        ctx->unk_7024.unk_24[0].unk_0 = 48;
        ctx->unk_7024.unk_24[0].unk_4 = 48;
        ctx->unk_7024.unk_24[0].unk_8 = 0xE0;
        ctx->unk_7024.unk_24[1].unk_0 = 48;
        ctx->unk_7024.unk_24[1].unk_4 = 48;
        ctx->unk_7024.unk_24[1].unk_8 = 0xE0;
        ctx->unk_7024.unk_E4[0] = 4;
        ctx->unk_7024.unk_E4[1] = 4;
        ctx->unk_0++;
        break;
    case 1:
        func_80069604( 2, 1 );
        if ( ctx->unk_7024.unk_E4[0] == 0 ) {
            func_80069604( 20, 1 );
            ctx->unk_0++;
        }
        break;
    case 2:
        D_800D2EAA = func_8006E06C( ctx );
        func_80069604( 3, 0 );
        func_80069CE0( 2 );
        ctx->unk_0 = 0;
        ctx->unk_2 = 1;
        break;
    }
}
