// 74684.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

UnkPair_800890F8 D_800D287C = { 0x20, 0x40 };

u8 D_800D2AB8;                      /* .sbss: this unit reaches it through $gp */

/*
================
func_800852A4

Runs 712B4's handler idx for unit
================
*/
s32 func_800852A4( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[unit->unk_1D0];
    D_800C957C[idx]( ctx, unit, obj );
    return 0;
}

/*
================
func_80085314

Starts the next step at once
================
*/
s32 func_80085314( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    unit->unk_18D = 0;
    unit->unk_18E = 0;
    return 0;
}

#ifdef NON_MATCHING
// NON_MATCHING: register wall, 4 words. Retail divides the func_8006FF60 result by 20 in $a2
// (the argument register) where GCC here keeps it in $v0. The permuter closes it only by
// sharing one local between move.unk_2C.unk_0 (step 0) and the distance (R30): not source.
/*
================
func_80085324

Step 0: faces and starts the move to the command's target (func_8006F900; func_8007F4C0 for
kind 0xFF). Then by kind: 0xFF moves on by the target's distance / 20 and starts step 3; 0xFD
and 0xFE wait for func_8007BD28 and start step 11
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085324( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkMove_8006C250 move;

    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        func_8006F900( ctx, unit, &move, unit->unk_128->unk_4, unit->unk_128->unk_6 );
        if ( unit->unk_128->unk_0 == 0xFF ) {
            func_8007F4C0( ctx, unit, &move );
        }
        obj->unk_6 = func_8006C6A0( unit->unk_194.unk_2C.unk_8, unit->unk_194.unk_2C.unk_0,
                                    move.unk_2C.unk_8, move.unk_2C.unk_0 );
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_1C = move.unk_2C;
        unit->unk_194.unk_1C.unk_4 = unit->unk_194.unk_2C.unk_4;
        switch ( unit->unk_128->unk_0 ) {
        case 0xFD:
            if ( unit->unk_128->unk_1 == 0x22 ) {
                obj->unk_6 = 0;
            }
            // fall through
        case 0xFE:
            func_8007B138( ctx, &unit->unk_194, 7 );
            break;
        }
    } else {
        switch ( unit->unk_128->unk_0 ) {
        case 0xFF:
            if ( !func_800819B4( unit ) ) {
                func_8006D158( &unit->unk_194,
                               func_8006FF60( ctx, 4, unit->unk_128->unk_6, unit->unk_104 ) );
            }
            move = unit->unk_194;
            func_8006CEF4( &move.unk_C, &unit->unk_168 );
            func_8007B138( ctx, &move, func_8006FF60( ctx, unit->unk_128->unk_4,
                                                      unit->unk_128->unk_6, unit->unk_104 ) / 20 );
            unit->unk_18D = 0;
            unit->unk_18E = 3;
            break;
        case 0xFD:
            if ( ( unit->unk_8->unk_87 & 0x80 ) && !func_800705D0( unit->unk_1D, 45 )
                 && !func_800819B4( unit ) ) {
                func_80070600( unit, unit->unk_1D, 45 );
                func_8006D158( &unit->unk_194,
                               func_8006FF60( ctx, 4, unit->unk_128->unk_6, unit->unk_104 ) );
            }
            // fall through
        case 0xFE:
            if ( !func_8007BD28( ctx ) ) {
                func_80070670( unit, unit->unk_1D, 45 );
                unit->unk_18D = 0;
                unit->unk_18E = 11;
            }
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085324);
#endif

/*
================
func_8008560C

Runs the unit's attack animation by the kind func_800819B4 returns, stepping at the frames of
unk_8->unk_2C (func_8008E11C): kind 0 one hit, kinds 1 and 2 up to four hits after a jump
(func_80079DE0), kind 3 up to four hits in place; then waits for bit 0x1 of unk_A44
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008560C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    u8              *frames;
    UnkVec_8006C250 pos;
    s32             hit;

    frames = unit->unk_8->unk_2C;
    switch ( func_800819B4( unit ) ) {
    case 0:
        switch ( unit->unk_18D ) {
        case 0:
            if ( func_8007BD28( ctx ) ) {
                break;
            }
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
            if ( unit->unk_8->unk_32 >= 0x39 && unit->unk_8->unk_32 < 0x44 ) {
                func_800641E0( unit->unk_8->unk_32 );
            }
            func_800641E0( 0x180000 );
            break;
        case 1:
            if ( !func_8008E11C( obj, frames[0] ) ) {
                break;
            }
            unit->unk_18D++;
            unit->unk_194.unk_4 = unit->unk_194.unk_0 = ( frames[2] - frames[0] ) * 3 / 2;
            if ( !( unit->unk_100 & 0x2 ) ) {
                func_80079BE8( ctx, unit );
                func_80079AA8( ctx, &unit->unk_194.unk_1C, 32 );
            }
            func_800641E0( 0x16 );
            break;
        case 2:
            func_8006C250( &unit->unk_194 );
            if ( !func_8008E11C( obj, frames[1] ) ) {
                break;
            }
            unit->unk_18D++;
            if ( unit->unk_100 & 0x2 ) {
                break;
            }
            func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            func_800641E0( 0x20 );
            func_8007188C( ctx, unit );
            break;
        case 3:
            if ( func_8006C250( &unit->unk_194 ) ) {
                break;
            }
            unit->unk_18D++;
            func_80079324( ctx, 2 );
            break;
        case 4:
            if ( obj->unk_A44 & 0x1 ) {
                unit->unk_18E = 4;
                unit->unk_18D = 0;
                unit->unk_100 &= ~0x2;
            }
            break;
        }
        break;
    case 1:
    case 2:
        switch ( unit->unk_18D ) {
        case 0:
            if ( func_8007BD28( ctx ) ) {
                break;
            }
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
            if ( unit->unk_8->unk_32 >= 0x39 && unit->unk_8->unk_32 < 0x44 ) {
                func_800641E0( unit->unk_8->unk_32 );
            }
            func_800641E0( 0x180000 );
            break;
        case 1:
            if ( !func_8008E11C( obj, frames[0] ) ) {
                break;
            }
            unit->unk_18D++;
            unit->unk_194.unk_4 = unit->unk_194.unk_0 = ( frames[1] - frames[0] ) * 3 / 2;
            if ( !( unit->unk_100 & 0x2 ) ) {
                func_80079BE8( ctx, unit );
                func_80079AA8( ctx, &unit->unk_194.unk_1C, 32 );
            }
            break;
        case 2:
            func_8006C250( &unit->unk_194 );
            if ( func_800819B4( unit ) == 1 ) {
                if ( unit->unk_194.unk_0 / 2 < unit->unk_194.unk_4 ) {
                    break;
                }
            } else if ( unit->unk_194.unk_0 / 5 < unit->unk_194.unk_4 ) {
                break;
            }
            unit->unk_18D++;
            pos = unit->unk_194.unk_1C;
            pos.unk_4 = -0x3200;
            func_80079DE0( ctx, &pos, 32, 1 );
            break;
        case 3:
        case 4:
        case 5:
            if ( !func_8008E11C( obj, frames[unit->unk_18D - 1] ) ) {
                break;
            }
            unit->unk_18D++;
            hit = unit->unk_18D - 1;
            if ( unit->unk_18D == 6 || frames[hit] == 99 || frames[hit] == 0xFF ) {
                unit->unk_18D = 6;
            }
            if ( unit->unk_100 & 0x2 ) {
                break;
            }
            if ( unit->unk_18D == 6 ) {
                func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            } else {
                func_80080F44( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_800641E0( 0x20 );
            func_8007188C( ctx, unit );
            break;
        case 6:
            if ( obj->unk_A44 & 0x1 ) {
                unit->unk_18E = 4;
                unit->unk_18D = 0;
                unit->unk_100 &= ~0x2;
                func_80079324( ctx, 2 );
            }
            break;
        }
        break;
    case 3:
        switch ( unit->unk_18D ) {
        case 0:
            if ( func_8007BD28( ctx ) ) {
                break;
            }
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
            if ( unit->unk_8->unk_32 >= 0x39 && unit->unk_8->unk_32 < 0x44 ) {
                func_800641E0( unit->unk_8->unk_32 );
            }
            func_800641E0( 0x180000 );
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            if ( !func_8008E11C( obj, frames[unit->unk_18D - 1] ) ) {
                break;
            }
            unit->unk_18D++;
            hit = unit->unk_18D - 1;
            if ( unit->unk_18D == 5 || frames[hit] == 0xFF ) {
                unit->unk_18D = 5;
            }
            if ( unit->unk_100 & 0x2 ) {
                break;
            }
            func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            func_800641E0( 0x20 );
            break;
        case 5:
            if ( obj->unk_A44 & 0x1 ) {
                unit->unk_18E = 4;
                unit->unk_18D = 0;
                unit->unk_100 &= ~0x2;
                func_80079324( ctx, 2 );
            }
            break;
        }
        break;
    }
}

/*
================
func_80085B98

Moves unit from unit->unk_158 in 4 frames (func_8006C250), then func_80026798 and the next step
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085B98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        func_8006DCA0( ctx, unit->unk_1D0, 0, 0 );
        func_8006CF68( &unit->unk_194, &unit->unk_158 );
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_0 = 4;
        unit->unk_194.unk_4 = 4;
        unit->unk_194.unk_8 = 0;
    } else if ( !func_8006C250( &unit->unk_194 ) ) {
        func_80026798( obj );
        unit->unk_18D = 0;
        unit->unk_18E = 0;
    }
}

/*
================
func_80085C4C

712B4's func_80082ED0 for this unit's handlers: bit 25 of unk_1D ends the command at once
(func_8002DC34, func_80082084, func_800A2470), bit 8 may run func_8008086C, and a negative
unk_154 skips func_800709D0
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085C4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( !( unit->unk_100 & 0x10 ) ) {
        if ( func_800706E0( ctx, unit, unit->unk_12C, unit->unk_12E,
                            func_800705D0( unit->unk_1D, 18 ) != 0 ) ) {
            unit->unk_100 |= 0x20;
        } else {
            unit->unk_100 &= ~0x20;
        }
        unit->unk_100 |= 0x10;
    }
    if ( !( unit->unk_100 & 0x8 ) ) {
        if ( func_800705D0( unit->unk_1D, 25 ) ) {
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            func_80082084( ctx, unit );
            unit->unk_18D = 11;
            unit->unk_18E = 10;
            unit->unk_100 |= 0x1000;
            func_800A2470( ctx, unit, 2, 2, 10 );
        } else if ( !( unit->unk_100 & 0x20 ) ) {
            if ( func_800705D0( unit->unk_1D, 8 ) && func_8006C054( 100, 25 ) ) {
                func_8008086C( ctx, unit );
            }
            unit->unk_100 &= ~0x1;
            if ( unit->unk_154 >= 0 ) {
                func_800709D0( ctx, unit, unit->unk_12C, unit->unk_12E );
                unit->unk_154 = func_80070B78( ctx, unit );
                if ( unit->unk_154 < 0 ) {
                    unit->unk_C -= unit->unk_154;
                    if ( unit->unk_C > unit->unk_10 ) {
                        unit->unk_C = unit->unk_10;
                    }
                    func_8007012C( unit );
                    func_8007DDBC( 5, ctx->unk_2C, ctx->unk_30 );
                    unit->unk_18D = 0;
                    unit->unk_18E = 7;
                } else {
                    unit->unk_18D = 0;
                    unit->unk_18E = 6;
                }
            } else {
                func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
                unit->unk_152 = 0;
                unit->unk_18D = 0;
                unit->unk_18E = 7;
            }
        } else {
            unit->unk_18E = 8;
            unit->unk_152 = 0;
            unit->unk_18D = 0;
            unit->unk_100 &= ~0x10;
        }
    } else if ( unit->unk_100 & 0x20 ) {
        unit->unk_18E = 8;
        unit->unk_152 = 0;
        unit->unk_18D = 0;
        unit->unk_100 &= ~0x10;
    } else {
        unit->unk_18D = 0;
        unit->unk_18E = 6;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085EA8);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_800861F4);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80086328);

/*
================
func_80086408

Without bit 0x1 of unk_87: unk_154 -1 and func_8007DDBC( 6 ), then waits for the target unit's
step 4. With it, the unit first moves off in 4 frames, back once the target reaches step 4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80086408( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        if ( unit->unk_8->unk_87 & 0x1 ) {
            unit->unk_194.unk_C = unit->unk_194.unk_2C;
            unit->unk_194.unk_1C = unit->unk_194.unk_2C;
            unit->unk_194.unk_1C.unk_4 = 0;
            unit->unk_194.unk_1C.unk_0 -= 0x2800;
            unit->unk_194.unk_1C.unk_8 += 0x2800;
            func_80026770( obj, 0, -0x200, 0 );
            unit->unk_194.unk_0 = 4;
            unit->unk_194.unk_4 = 4;
        } else {
            unit->unk_154 = -1;
            func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
        }
    } else if ( unit->unk_8->unk_87 & 0x1 ) {
        func_8006C250( &unit->unk_194 );
        if ( ctx->unk_64[unit->unk_12C].unk_1C[unit->unk_12E].unk_18E == 4 ) {
            unit->unk_154 = -1;
            func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
            unit->unk_194.unk_2C = unit->unk_194.unk_C;
            func_80026770( obj, 0, 0x200, 0 );
            unit->unk_18E = 9;
            unit->unk_18D = 0;
            unit->unk_100 &= ~0x20;
        }
    } else if ( ctx->unk_64[unit->unk_12C].unk_1C[unit->unk_12E].unk_18E == 4 ) {
        unit->unk_18E = 9;
        unit->unk_18D = 0;
        unit->unk_100 &= ~0x20;
    }
}

/*
================
func_80086620

Sets up the n lines from the rays of D_800DCAC8 around obj's screen position: grey to black
from the inner to the outer end, the outer end shrinking and the ray turning each frame. Returns
the rays still running
================
*/
s32 func_80086620( UnkPartData_80078DB0 *line, s32 n, UnkObj_8008E14C *obj )
{
    UnkRay_80086620 *ray;
    DVECTOR         centre;
    s32             len;
    s32             i;
    s32             live;

    centre.vx = obj->unk_54 - 160;
    centre.vy = obj->unk_56 - 120;
    live = 0;
    for ( i = 0; i < n; i++, line++ ) {
        ray = &D_800DCAC8[i];
        if ( ray->unk_6 != 0 ) {
            ray->unk_6--;
            live++;
            setVector( &line->unk_4, 0, 0, 0 );
            setVector( &line->unk_10, 0, 0, 0 );
            line->unk_0.r = 0;
            line->unk_0.g = 0;
            line->unk_0.b = 0;
            line->unk_C.r = 0;
            line->unk_C.g = 0;
            line->unk_C.b = 0;
        } else if ( ray->unk_2 != 0 ) {
            len = ray->unk_2 - ray->unk_0;
            if ( len < 0 ) {
                len = 0;
            }
            line->unk_4.vx = centre.vx + rcos( ray->unk_4 ) * len / 4096;
            line->unk_4.vy = centre.vy + rsin( ray->unk_4 ) * len / 4096;
            line->unk_4.vz = 0;
            line->unk_10.vx = centre.vx + rcos( ray->unk_4 ) * ray->unk_2 / 4096;
            line->unk_10.vy = centre.vy + rsin( ray->unk_4 ) * ray->unk_2 / 4096;
            line->unk_10.vz = 0;
            line->unk_0.r = 0;
            line->unk_0.g = 0;
            line->unk_0.b = 0;
            line->unk_C.r = 0x60;
            line->unk_C.g = 0x60;
            line->unk_C.b = 0x60;
            ray->unk_2 -= 24;
            if ( ray->unk_2 < 0 ) {
                ray->unk_2 = 0;
            }
            ray->unk_4 = ( ray->unk_4 + 16 ) % 4096;
            live++;
        }
    }
    return live;
}

#ifdef NON_MATCHING
// NON_MATCHING: two residues. (1) Retail increments D_8010E14C through a register holding its
// address, as GCC does for a member of a larger object: exact as D_8010DFB8 + 0x194, which waits
// on the deferred extent of the D_8010DFB8 block (AGENTS.md). (2) In the case-0 loop GCC puts the
// unit pointer in $v0 where retail has $v1 (3 words); declaration orders tried.
/*
================
func_80086880

Handler of a unit's special command (the rays of func_80086620, func_80088728/func_80088870,
then the fade): on its own it starts the rays and ends with func_800890F8 shrinking obj; with
unk_88 bit 0x8000 for group 0 it ends every unit's step instead (ctx->unk_38 bit 0x10) or runs
func_80079824. The last step books the unit's results into ctx
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80086880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkPart_80078DB0        *part;
    UnkPartData_80078DB0    *lines;
    UnkGroup_80071C48       *group;
    UnkUnit_80071C48        *target;
    UnkUnit_80071C48        *member;
    UnkCmd_8008EE10         *cmd;
    s32                     g;
    s32                     slot;
    s32                     kind;
    s32                     i;
    s32                     j;

    D_800D2AB8++;
    switch ( unit->unk_18D ) {
    case 0:
        if ( func_8007DAF4( ctx ) ) {
            break;
        }
        if ( ( unit->unk_8->unk_88 & 0x8000 ) && ctx->unk_2C == 0 ) {
            if ( ctx->unk_38 & 0x10 ) {
                for ( i = 0; i < ctx->unk_50; i++ ) {
                    g = ctx->unk_54[i];
                    group = &ctx->unk_64[g];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        slot = group->unk_C[j];
                        member = &group->unk_1C[slot];
                        member->unk_18D = 0;
                        member->unk_18E = 0;
                        func_8006F600( g, slot );
                    }
                }
                unit->unk_18D = 13;
                unit->unk_18E = 10;
            } else {
                unit->unk_18D = 1;
                func_80079824( ctx, unit );
                func_80063B00( 0x20000 );
                func_800641E0( 0x180000 );
            }
            break;
        }
        target = &ctx->unk_25E8->unk_1C[unit->unk_12E];
        if ( target->unk_128->unk_0 == 3 ) {
            unit->unk_18D = 10;
            kind = target->unk_0;
            if ( unit->unk_100 & 0x880 ) {
                kind = 2;
            }
            switch ( kind ) {
            case 0:
                func_800A287C( ctx, unit );
                break;
            case 1:
                func_800A28E0( ctx, unit );
                break;
            case 2:
                func_800A2968( ctx, unit );
                break;
            }
        } else if ( target->unk_128->unk_0 == 5 ) {
            unit->unk_18D = 10;
            func_800A2968( ctx, unit );
        } else {
            unit->unk_18D = 11;
            obj->unk_A55 &= ~0x1;
            obj->unk_0 = 0;
            func_800641E0( 0x34 );
        }
        D_8010E14C++;
        break;
    case 1:
        if ( func_8007BD28( ctx ) ) {
            break;
        }
        unit->unk_18D++;
        part = func_80078DB0( 0, 64, 9, 2 );
        lines = part->unk_54;
        for ( i = 0; i < 64; i++ ) {
            D_800DCAC8[i].unk_0 = rand() % 50 + 100;
            D_800DCAC8[i].unk_2 = 200;
            D_800DCAC8[i].unk_4 = rand() % 4096;
            D_800DCAC8[i].unk_6 = i * 4 + rand() % 10;
        }
        func_80086620( lines, 64, obj );
        func_80088728( ctx, -80, -80, -80, 150, 1 );
        func_80088870( ctx, 0x4000, 0x4000, 0x4000, 150, 0, 2 );
        func_80088870( ctx, 0x80, 0x80, 0x80, 150, 0, 4 );
        break;
    case 2:
        func_80086620( D_800D2C44[0].unk_54, 64, obj );
        for ( i = 0; i < 64; i++ ) {
            if ( D_800DCAC8[i].unk_2 == 0 ) {
                D_800DCAC8[i].unk_0 = rand() % 50 + 100;
                D_800DCAC8[i].unk_2 = 200;
                D_800DCAC8[i].unk_4 = rand() % 4096;
                D_800DCAC8[i].unk_6 = 0;
            }
        }
        if ( ctx->unk_6D64 & 0x2 ) {
            break;
        }
        unit->unk_18D = 8;
        func_80078D84();
        func_800887AC( ctx, 16 );
        func_800889E8( ctx, 16, 6 );
        func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 2, -16 );
        break;
    case 8:
        unit->unk_18D++;
        func_8006DCA0( ctx, unit->unk_1D0, unit->unk_18C - 1, 4 );
        func_800641E0( 0x34 );
        break;
    case 9:
        if ( obj->unk_A44 & 0x1 ) {
            unit->unk_18D = 11;
            obj->unk_A55 &= ~0x1;
            obj->unk_0 = 0;
            func_800641E0( 0x34 );
        }
        break;
    case 11: {
        UnkShape_800890F8   shape = { { { 2, 0, 0 }, { 0, 1, 0 }, { 1, 1, 2 } }, 0, { 0, 0, 0 } };
        UnkPair_800890F8    pair;

        if ( unit->unk_100 & 0x1000 ) {
            unit->unk_18D++;
            break;
        }
        if ( ( unit->unk_8->unk_88 & 0x8000 ) && ctx->unk_2C == 0 ) {
            func_800A3514( ctx, unit, unit );
            unit->unk_18D = 14;
            break;
        }
        pair = D_800D287C;
        for ( i = 0; i < 3; i++ ) {
            for ( j = 0; j < 3; j++ ) {
                shape.unk_0[i][j] *= obj->unk_20;
            }
        }
        func_800890F8( obj, shape, pair );
        obj->unk_20 -= 0x100;
        if ( obj->unk_20 > 0 ) {
            break;
        }
        obj->unk_20 = 0;
        obj->unk_1C -= 0x100;
        obj->unk_24 -= 0x100;
        if ( obj->unk_24 > 0 ) {
            break;
        }
        obj->unk_24 = 0;
        obj->unk_1C = 0;
        unit->unk_18D++;
        break;
    }
    case 12:
        obj->unk_A54 = 0;
        // fall through
    case 13:
        cmd = ctx->unk_25E8->unk_1C[unit->unk_12E].unk_128;
        if ( cmd->unk_0 == 3 && ( cmd->unk_1 == 0x3E || cmd->unk_1 == 0x5F )
             && unit->unk_8->unk_85 ) {
            unit->unk_10C = 100;
        }
        func_8006F600( ctx->unk_2C, ctx->unk_30 );
        ctx->unk_3C += unit->unk_8->unk_7E;
        ctx->unk_40 += unit->unk_8->unk_7C;
        ctx->unk_44 += unit->unk_1D4;
        if ( ( ctx->unk_38 & 0x10 ) && !( ctx->unk_38 & 0x20 ) ) {
            ctx->unk_40 = 0;
        }
        if ( func_8006C054( 100, unit->unk_10C ) && ctx->unk_4F < 6 ) {
            ctx->unk_48[ctx->unk_4F] = unit->unk_10B;
            ctx->unk_4F++;
        }
        unit->unk_18D = 0;
        unit->unk_18E = 0;
        break;
    case 10:
    case 14:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D = 12;
        }
        break;
    }
}
#else
INCLUDE_RODATA("asm/main/nonmatchings/74684", D_8001EC08);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80086880);
#endif

INCLUDE_ASM("asm/main/nonmatchings/74684", func_800871B4);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087484);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087520);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_800876C4);

/*
================
func_8008775C
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008775C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
    }
}

/*
================
func_80087778

Runs this unit's handler idx for unit
================
*/
s32 func_80087778( s32 idx, UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkObj_8008E14C *obj;

    obj = &D_800D2C3C[unit->unk_1D0];
    D_800C95D4[idx]( ctx, unit, obj );
    return 0;
}

#ifdef NON_MATCHING
// NON_MATCHING: same calls, branches and frame; loop wall. GCC strength-reduces the
// rec->unk_8[i - 1] address of the first inner loop into its own induction register, where
// retail recomputes ( i - 1 ) << 6 each time; the extra register pushes idx and the hoisted
// constant 1 out of $s7/$fp. Index, pointer and record-pointer spellings tried.
/*
================
func_800877E8

Starts an effect of kind with the n entries src in a free one of ctx's 32 effect records, each
with a free model or obj (func_8006DBF8, from 0x47 down); returns its index, or -1
================
*/
s32 func_800877E8( UnkCtx_80071C48 *ctx, s16 kind, s16 n, UnkEffectEntry_80087A74 *src )
{
    UnkEffect_800877E8      *rec;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    s32                     i;

    rec = ctx->unk_711C;
    for ( idx = 0; idx < 32; idx++, rec++ ) {
        if ( rec->unk_0 != 0 ) {
            continue;
        }
        rec->unk_2 = kind;
        rec->unk_4 = n;
        for ( i = 0; i < rec->unk_4; i++, src++ ) {
            rec->unk_8[i].unk_0 = src->unk_0 | 0x1;
            rec->unk_8[i].unk_1 = src->unk_1;
            rec->unk_8[i].unk_3 = src->unk_3;
            if ( i != 0 ) {
                rec->unk_8[i].unk_2 = func_8006DBF8( ctx, rec->unk_8[i - 1].unk_2 - 1, rec, i );
                if ( rec->unk_8[i].unk_2 == 0xFF ) {
                    return -1;
                }
            } else {
                rec->unk_8[0].unk_2 = func_8006DBF8( ctx, 0x47, rec, 0 );
                if ( rec->unk_8[0].unk_2 == 0xFF ) {
                    return -1;
                }
            }
            rec->unk_8[i].unk_4 = src->unk_4;
            rec->unk_8[i].unk_4.unk_2C = rec->unk_8[i].unk_4.unk_C;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( func_800A1778( entry, &model, &obj ) ) {
                model->unk_0 = 1;
                model->unk_1 &= ~0x1;
                model->unk_1 &= ~0x4;
                func_80026674( &model->unk_4 );
            } else {
                func_800718F0( obj, 1, -1, 0, 0, 1 );
            }
        }
        rec->unk_0 = 1;
        return idx;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/74684", func_800877E8);
#endif

/*
================
func_80087A74

Effect handler body: shows the model or obj of each entry in use (placed at the unit first
when flag is set), then moves them with their entries until the timer runs out; with flag,
an obj also ends once the unit's record clears bit 0x1 of unk_A54
================
*/
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag )
{
    UnkUnit_80071C48        *unit;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    unit = rec->unk_408;
    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->unk_4.unk_4 ) {
                    func_8007197C( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                } else {
                    func_800719E8( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            }
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->unk_4.unk_4 ) {
                    func_8007197C( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                } else {
                    func_800719E8( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
                        entry->unk_0 = 0;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            } else {
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                if ( obj->unk_0 ) {
                    if ( rec->unk_6 <= 0 || !obj->unk_66
                         || ( flag && !( D_800D2C3C[unit->unk_1D0].unk_A54 & 0x1 ) ) ) {
                        entry->unk_0 = 0;
                        obj->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80087DA8

Effect handler (7762C's D_800C9614): func_80087A74 with flag 0
================
*/
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    func_80087A74( ctx, rec, 0 );
}

/*
================
func_80087DC8

Effect handler (7762C's D_800C9614): func_80087A74 with flag 1
================
*/
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    func_80087A74( ctx, rec, 1 );
}

/*
================
func_80087DE8

Effect handler (7762C's D_800C9614): shows the model of entry 0, then turns it by unk_3 a frame
until the timer runs out
================
*/
void func_80087DE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_80078A7C( rec->unk_8[0].unk_2, rec->unk_8[0].unk_1 );
        model->unk_1 |= 0x1;
        func_8006CF9C( &rec->unk_8[0].unk_4, &model->unk_4 );
    } else {
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        func_800A1778( &rec->unk_8[0], &model, &obj );
        model->unk_4.unk_4.vy += rec->unk_8[0].unk_3;
        if ( rec->unk_6 <= 0 ) {
            model->unk_0 = 0;
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80087ED0

Effect handler (7762C's D_800C9614): shows the obj of entry 0, and every 16 frames starts an
effect of kind 2 at its position, until the timer runs out
================
*/
void func_80087ED0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    UnkEffect_800877E8      *spawn;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_800A17F0( &rec->unk_8[0], obj, rec->unk_8[0].unk_1, 0 );
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
    } else {
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        func_800A1778( &rec->unk_8[0], &model, &obj );
        if ( ( rec->unk_8[0].unk_3++ & 0xF ) == 0 ) {
            entry.unk_0 = 0;
            entry.unk_1 = rec->unk_8[0].unk_1;
            entry.unk_4.unk_C = rec->unk_8[0].unk_4.unk_2C;
            idx = func_800877E8( ctx, 2, 1, &entry );
            if ( idx >= 0 ) {
                spawn = &ctx->unk_711C[idx];
                spawn->unk_408 = rec->unk_408;
                if ( entry.unk_1 == 15 ) {
                    spawn->unk_6 = 30;
                } else {
                    spawn->unk_6 = 0x7D00;
                }
            }
        }
        if ( rec->unk_6 <= 0 ) {
            obj->unk_0 = 0;
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80088044

Counts n toward 0; on reaching it, restarts at a random 8..23 of the other sign
================
*/
s32 func_80088044( s32 n )
{
    if ( n > 0 ) {
        if ( --n == 0 ) {
            n = -( ( rand() & 0xF ) + 8 );
        }
    } else {
        if ( ++n == 0 ) {
            n = ( rand() & 0xF ) + 8;
        }
    }
    return n;
}

/*
================
func_800880A4

Effect handler (7762C's D_800C9614): shows the obj of entry 0 and lets it rise, swaying on x and
z (func_80088044), until the unit's record clears bit 0x1 of unk_A54, the timer runs out or,
without a timer, the obj is done
================
*/
void func_800880A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;
    s32                 done;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_800A17F0( &rec->unk_8[0], obj, rec->unk_8[0].unk_1, 1 );
        rec->unk_8[0].unk_4.unk_C.unk_0 = 0;
        rec->unk_8[0].unk_4.unk_C.unk_8 = 0;
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
    } else {
        func_800A1778( &rec->unk_8[0], &model, &obj );
        rec->unk_8[0].unk_4.unk_2C.unk_4 -= 0x300;
        rec->unk_8[0].unk_4.unk_2C.unk_0 += rec->unk_8[0].unk_4.unk_C.unk_0 * 64;
        rec->unk_8[0].unk_4.unk_C.unk_0 = func_80088044( rec->unk_8[0].unk_4.unk_C.unk_0 );
        rec->unk_8[0].unk_4.unk_2C.unk_8 += rec->unk_8[0].unk_4.unk_C.unk_8 * 64;
        rec->unk_8[0].unk_4.unk_C.unk_8 = func_80088044( rec->unk_8[0].unk_4.unk_C.unk_8 );
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
        done = 0;
        if ( !( D_800D2C3C[rec->unk_408->unk_1D0].unk_A54 & 0x1 ) ) {
            done = 1;
        } else if ( rec->unk_6 < 0x7D00 ) {
            done = --rec->unk_6 == 0;
        } else if ( obj->unk_66 == 0 ) {
            done = 1;
        }
        if ( done ) {
            obj->unk_0 = 0;
            rec->unk_0 = 0;
        }
    }
}
