// 712B4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define BATTLE_MENU_RING_AS_FIELDS /* decision N: see 7EDCC.h */
#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <memory.h>
#include <rand.h>

// BUG: this unit was compiled against the loose field battleMenuRingSound (the sound field unk_6 of
// the battle-menu record battleMenuRing), not the record (decision N in AGENTS.md): only a scalar
// of its own gives retail's store order in func_8008225C and func_800871B4 (GCC's alias rule, a
// fixed scalar against a varying struct reference)
extern s16              battleMenuRingSound; // RULE-EXCEPTION: R2, decision N (see above)

s8  D_800D2878 = -1;                  /* -1: none */

s32 *D_800D2AA4;                    /* .sbss: this unit reaches them through $gp */
s32 D_800D2A9C;
s8  D_800D2AA0;
s32 D_800D2AA8;

/*
================
func_80081ED4

For an entry id with unk_D set: 1 when unit slot of group has bit 17 of unk_1D or bit 14 of
unk_F5 set
================
*/
s32 func_80081ED4( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 id )
{
    UnkUnit_80071C48    *unit;
    s32                 ret;

    ret = 0;
    if ( D_800173E4[id].unk_D ) {
        unit = &ctx->unk_50.unk_14[group].unk_1C[slot];
        if ( func_800705D0( unit->unk_1D, 17 ) || func_800705D0( unit->unk_F5, 14 ) ) {
            ret = 1;
        }
        return ret;
    }
    return 0;
}

/*
================
func_80081F84

out = base plus the offset of length func_80071B7C( kind ) / 256 * scale / 4096 in the direction
angle + turn, on the x/z plane
================
*/
// RULE-EXCEPTION: R25, a K&R definition of the declaration without a parameter list (712B4.h)
void func_80081F84( out, base, angle, kind, turn, scale )
    VECTOR *out;
    VECTOR *base;
    s16 angle;
    u8 kind;
    s32 turn;
    s32 scale;
{
    s32 len;
    s32 dir;

    len = func_80071B7C( kind ) / 256;
    dir = turn + angle;
    out->vx = -( rsin( dir ) * len / 4096 * scale );
    out->vz = -( rcos( dir ) * len / 4096 * scale );
    out->vx = base->vx + out->vx;
    out->vz = base->vz + out->vz;
}

/*
================
func_80082084
================
*/
void func_80082084( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_800701DC( unit, 6 );
    func_80070600( unit, unit->unk_1D, 9 );
    unit->unk_100 |= 0x200;
}

/*
================
func_800820D4

Runs func_8006D880 when obj->unk_A38.unk_17 is 4 and func_8006F804 agrees, and starts the next step
================
*/
s32 func_800820D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( obj->unk_A38.unk_17 == 4 && func_8006F804( ctx, ctx->unk_2C, ctx->unk_30 ) ) {
        func_8006D880( ctx, ctx->unk_30 );
    }
    unit->unk_18D = 0;
    unit->unk_18E = 0;
    return 0;
}

/*
================
func_80082140

Step 0: func_8006F880 unless the command targets group -2 or 4 or func_8006F804 agrees. Step 1:
waits once more for a command of kind 3 with unk_100 0x440. Step 2: waits for D_800D3034
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80082140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( unit->unk_128->unk_4 != -2 && unit->unk_128->unk_4 != 4
             && !func_8006F804( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 ) ) {
            func_8006F880( ctx, unit );
        }
        break;
    case 1:
        if ( ( unit->unk_100 & 0x440 ) && unit->unk_128->unk_0 == 3 ) {
            unit->unk_18D++;
        } else {
            unit->unk_18D = 0;
            unit->unk_18E = 2;
        }
        break;
    case 2:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            unit->unk_18D = 0;
            unit->unk_18E = 12;
        }
        break;
    }
}

/*
================
func_8008225C

An attack or a counter. Step 0 turns the unit to its target (func_8006F900 into a move of its
own; for kind 1 with state bit 4, at 75 in 100 the target is picked again, flag 0x2) and sets
the move up. Step 1 takes the unit's kind D_800D2AA0 from D_800C9558 (by ctx's unit and unk_F9)
and with one starts it: func_80071864, func_8007D660 effect 0x2A, func_8007D11C and by its size
the sound and func_8006DCA0. Step 2 waits for the animation, then runs the overlay's hit on
every target of the command (func_8017C000 for kind 1, else func_8017C0B4), func_80078E6C for
kind 2 or func_8017C170 for kind 3. Step 3 waits for that, step 4 ends the command by its kind
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008225C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkMove_8006C250    move;
    UnkGroup_80071C48   *group;
    UnkUnit_80071C48    *target;
    s32                 i;
    s32                 j;
    s32                 next;
    s32                 k;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( unit->unk_128->unk_0 == 4 ) {
            break;
        }
        func_8006F900( ctx, unit, &move, unit->unk_128->unk_4, unit->unk_128->unk_6 );
        if ( unit->unk_128->unk_0 == 1 && func_800705D0( unit->unk_1D, 4 ) && func_8006C054( 100, 75 ) ) {
            unit->unk_100 |= 0x2;
            func_8007F4C0( ctx, unit, &move );
        }
        // RULE-EXCEPTION: R25, no declaration in scope (5BA18.h): the result is stored as an int
        obj->unk_0.rot.vy = func_8006C6A0( unit->unk_194.unk_2C.vz, unit->unk_194.unk_2C.vx,
                                             move.unk_2C.vz, move.unk_2C.vx );
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_1C = move.unk_2C;
        unit->unk_194.unk_1C.vy = 0;
        break;
    case 1:
        next = 4;
        if ( !( unit->unk_100 & 0x4 ) && unit->unk_F9 != 0 && unit->unk_FB != 0 ) {
            D_800D2AA0 = D_800C9558[ctx->unk_30][unit->unk_F9 - 1];
            if ( D_800D2AA0 != 0 ) {
                battleMenuRingSound = -1;
                if ( D_800D2AA0 > 0 ) {
                    func_80071864( (s32)ctx, ctx->unk_30, unit->unk_F9 - 1, 0 );
                }
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                func_8007D660( 0x2A, 0, ctx->unk_30, unit->unk_F9 - 1, 0, 0 );
                func_8007D11C( ctx, unit );
                switch ( abs( D_800D2AA0 ) ) {
                case 1:
                case 4:
                    battleMenuRingSound = 0x3E;
                    func_8007C55C( ctx, unit );
                    func_8006DCA0( ctx, unit->unk_1D0, 0, 4 );
                    break;
                case 2:
                    battleMenuRingSound = 0x47;
                    func_8006DCA0( ctx, unit->unk_1D0, 3, 4 );
                    break;
                case 3:
                    func_8006DCA0( ctx, unit->unk_1D0, 3, 4 );
                    break;
                }
                next = 2;
            }
            func_800808E0( unit, 3 );
        }
        unit->unk_18D = next;
        break;
    case 2:
        if ( D_800D2AA0 > 0 ) {
            func_80071864( (s32)ctx, ctx->unk_30, unit->unk_F9 - 1, 1 );
        }
        if ( D_80104C88.unk_0 == 0 && ( obj->unk_A38.unk_C & 0x1 ) ) {
            unit->unk_18D++;
            if ( D_800D2AA0 > 0 ) {
                func_80071864( (s32)ctx, ctx->unk_30, unit->unk_F9 - 1, 2 );
            }
            func_8007C504( ctx, unit );
            func_800641E0( 0x180000 );
            switch ( abs( D_800D2AA0 ) ) {
            case 1:
            case 4:
                if ( unit->unk_128->unk_4 == -1 ) {
                    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                        k = ctx->unk_50.unk_4[i];
                        group = &ctx->unk_50.unk_14[k];
                        for ( j = 0; j < group->unk_A; j++ ) {
                            target = &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]];
                            if ( D_800D2AA0 == 1 ) {
                                func_8017C000( ctx, unit, target );
                            } else {
                                func_8017C0B4( ctx, unit, target );
                            }
                        }
                    }
                } else if ( unit->unk_128->unk_6 == -1 ) {
                    k = unit->unk_128->unk_4;
                    group = &ctx->unk_50.unk_14[k];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        target = &ctx->unk_50.unk_14[k].unk_1C[group->unk_C[j]];
                        if ( D_800D2AA0 == 1 ) {
                            func_8017C000( ctx, unit, target );
                        } else {
                            func_8017C0B4( ctx, unit, target );
                        }
                    }
                } else {
                    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
                    if ( D_800D2AA0 == 1 ) {
                        func_8017C000( ctx, unit, target );
                    } else {
                        func_8017C0B4( ctx, unit, target );
                    }
                }
                break;
            case 2:
                func_80078E6C( unit, 0 );
                break;
            case 3:
                // BUG: target is never set on this path (retail passes whatever $s4 holds)
                func_8017C170( ctx, unit, target );
                break;
            }
        }
        break;
    case 3:
        switch ( abs( D_800D2AA0 ) ) {
        case 1:
        case 3:
        case 4:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
            }
            break;
        case 2:
            if ( !func_80078E6C( unit, 1 ) ) {
                unit->unk_18D++;
            }
            break;
        }
        break;
    case 4:
        switch ( unit->unk_128->unk_0 ) {
        case 1:
            target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
            func_8006D158( &unit->unk_194, unit->unk_104 + target->unk_104 );
            if ( unit->unk_100 & 0x2 ) {
                func_8007B744( ctx, unit, 0 );
            } else {
                func_8007D140( ctx, unit, target );
            }
            unit->unk_18D = 0;
            unit->unk_18E = 3;
            break;
        case 3:
            unit->unk_18D = 0;
            unit->unk_18E = 11;
            break;
        case 4:
            unit->unk_18D = 0;
            unit->unk_18E = 14;
            break;
        }
        break;
    }
}

/*
================
func_800829C4

Runs the unit's attack: starts animation 1 (5 when unk_4->unk_24[0] is negative) and takes the
frame row of the slot from the matching table, then starts the move at the row's first frame,
hits the target at its second and ends with the move; then waits for bit 0x1 of unk_A38.unk_C
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800829C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // invented names: per slot, the frames of obj->unk_A38.unk_14 to start, hit and end at, and
    // the id for func_800641E0 (515FC, the sound unit)
    s32                 frames[3][3] = { { 6, 16, 18 }, { 6, 16, 18 }, { 6, 16, 18 } };
    s32                 framesAlt[3][3] = { { 5, 14, 18 }, { 5, 14, 18 }, { 5, 14, 18 } };
    s32                 sounds[3] = { 30, 31, 32 };
    s32                 slot;
    UnkUnit_80071C48    *target;

    slot = ctx->unk_30;
    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    switch ( unit->unk_18D ) {
    case 0:
        if ( func_8007BD28( ctx ) ) {
            break;
        }
        unit->unk_18D++;
        if ( unit->unk_4->equip[0] < 0 ) {
            func_8006DCA0( ctx, unit->unk_1D0, 5, 4 );
            // BUG: keeps a pointer into this frame; the next calls rebuild the tables at the
            // same place, so the row still reads right
            D_800D2AA4 = framesAlt[slot];
            D_800D2A9C = 32;
        } else {
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
            D_800D2AA4 = frames[slot];
            D_800D2A9C = sounds[slot];
        }
        break;
    case 1:
        if ( obj->unk_A38.unk_14 == D_800D2AA4[0] ) {
            unit->unk_18D++;
            unit->unk_194.unk_4 = unit->unk_194.unk_0 = ( D_800D2AA4[2] - D_800D2AA4[0] ) * 3 / 2;
            if ( !( unit->unk_100 & 0x2 ) ) {
                func_8007BD78( ctx, unit );
                func_8007BEAC( ctx, unit );
                func_8007BF20( ctx, unit );
                func_8007BFCC( ctx, unit );
                func_8007C06C( ctx, unit, target );
            }
            func_800641E0( 0x16 );
        }
        break;
    case 2:
        func_8006C250( &unit->unk_194 );
        if ( obj->unk_A38.unk_14 == D_800D2AA4[1] ) {
            unit->unk_18D++;
            if ( unit->unk_100 & 0x2 ) {
                break;
            }
            func_80080F04( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            func_800641E0( D_800D2A9C );
            func_8007C06C( ctx, unit, target );
        }
        if ( func_8007BD34( ctx, unit->unk_194.unk_4, unit->unk_194.unk_0 ) ) {
            func_8007BE14( ctx, unit, target );
        }
        break;
    case 3:
        if ( func_8006C250( &unit->unk_194 ) ) {
            break;
        }
        unit->unk_18D++;
        if ( unit->unk_100 & 0x2 ) {
            func_80079324( ctx, 3 );
        } else {
            func_8007BD78( ctx, unit );
            func_8007BE14( ctx, unit, target );
            func_8007BEAC( ctx, unit );
            func_8007BF20( ctx, unit );
            func_8007BFCC( ctx, unit );
        }
        break;
    case 4:
        if ( obj->unk_A38.unk_C & 0x1 ) {
            unit->unk_100 &= ~0x2;
            func_800808A8( unit, 2 );
            unit->unk_18D = 0;
            unit->unk_18E = 4;
        }
        break;
    }
}

/*
================
func_80082DE0

func_80080800, then moves unit from unit->unk_158 in 4 frames (func_8006C250); then
Gfx_ResetViewTurn, Gfx_TurnView, func_8006D880 and the next step
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80082DE0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        func_80080800( unit, obj );
        func_8006DCA0( ctx, unit->unk_1D0, 0, 4 );
        func_8006CF68( &unit->unk_194, &unit->unk_158 );
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_0 = 4;
        unit->unk_194.unk_4 = 4;
        unit->unk_194.unk_8 = 0;
    } else if ( !func_8006C250( &unit->unk_194 ) ) {
        Gfx_ResetViewTurn( &obj->unk_0 );
        Gfx_TurnView( &obj->unk_0, 0, 0x800, 0 );
        func_8006D880( ctx, ctx->unk_30 );
        unit->unk_18D = 0;
        unit->unk_18E = 0;
    }
}

/*
================
func_80082ED0

Once per command (unk_100 bit 0x10): func_800706E0 on the target, which sets or clears unk_100
bit 0x20. Then, unless bit 0x8 or 0x20 is set, func_800709D0 and func_80070B78: a negative
result is added to unk_C (at most unk_10)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80082ED0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    s32 flag;

    if ( !( unit->unk_100 & 0x10 ) ) {
        if ( ( ctx->unk_30 == 1 && unit->unk_F9 == 3 )
             || ( ctx->unk_30 != 0 && func_800705D0( ctx->unk_25E8->unk_1C[0].unk_1D, 43 ) )
             || func_800705D0( unit->unk_1D, 18 ) ) {
            flag = 1;
        } else {
            flag = 0;
        }
        if ( func_800706E0( ctx, unit, unit->unk_12C, unit->unk_12E, flag ) ) {
            unit->unk_100 |= 0x20;
        } else {
            unit->unk_100 &= ~0x20;
        }
        unit->unk_100 |= 0x10;
    }
    if ( !( unit->unk_100 & 0x8 ) ) {
        if ( !( unit->unk_100 & 0x20 ) ) {
            unit->unk_100 &= ~0x1;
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

/*
================
func_80083078

A unit's turn under state 0x28 (a handler of the unit table). Step 0: the unit's target is
ctx->unk_50.unk_14[unk_12C].unk_1C[unk_12E]; when the target's command is none (0xFF) and the unit
has state 0x28, the state's value unk_5C[0x28] drops by func_8006C180 of twice the target's stat
unk_DE[4] (10 percent); at 0 the state goes and func_800A33B0 runs for the unit alone, else
against the target; then the unit's next handler is 0x15. Otherwise, with flag 0x100 or a none
command of the target with unk_6 set, an idle unit (unk_0 0) and state 0x2B, the model plays
(func_8006DCA0); with the target's command none the unit's effects follow (func_800A2D5C,
func_800A2D98 with the target's unk_F0, and with flag 0x1 func_800707F4 at its place and
func_800A2E04). Later steps wait for the animation (obj->unk_A38.unk_C bit 0x1): the next
handler is 0 with flag 0x8, else 7
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type, as func_80083C74)
s32 func_80083078( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // EU (cdk) keeps the same 0x40 (make eucheck: source); one move, as func_80083C74's.
    // R36: declared, unused
    UnkMove_8006C250    move;
    UnkUnit_80071C48    *target;

    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        target = &ctx->unk_50.unk_14[unit->unk_12C].unk_1C[unit->unk_12E];
        if ( target->unk_128->unk_0 == 0xFF && func_800705D0( unit->unk_1D, 0x28 ) ) {
            unit->unk_5C[0x28] -= func_8006C180( target->unk_DE[4] * 2, 10, 0 );
            if ( unit->unk_5C[0x28] > 0 ) {
                func_800A33B0( ctx, target, unit );
            } else {
                func_80070670( unit, unit->unk_1D, 0x28 );
                func_800A33B0( ctx, NULL, unit );
            }
            unit->unk_18D = 0;
            unit->unk_18E = 0x15;
            return;
        }
        if ( ( unit->unk_100 & 0x100 )
             || ( target->unk_128->unk_0 == 0xFF && target->unk_128->unk_6 != 0
                  && unit->unk_0 == 0 && func_800705D0( unit->unk_1D, 0x2B ) ) ) {
            func_8006DCA0( ctx, unit->unk_1D0, 2, 4 );
        }
        if ( target->unk_128->unk_0 == 0xFF ) {
            func_800A2D5C( ctx, unit );
            if ( target->unk_F0 ) {
                func_800A2D98( ctx, unit, target->unk_F0 );
            }
            if ( unit->unk_100 & 0x1 ) {
                func_800707F4( ctx, &func_80071A8C( unit )->unk_2C );
                func_800A2E04( ctx, unit );
            }
        }
    } else if ( obj->unk_A38.unk_C & 0x1 ) {
        if ( unit->unk_100 & 0x8 ) {
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        } else {
            unit->unk_18D = 0;
            unit->unk_18E = 7;
        }
    }
}

/*
================
func_800832AC

Step 0: func_8007DDBC( 4 ) unless unk_154 < 0 or bit 9 of unk_1D is set, and func_800808A8( 5 )
unless the target unit's command has a slot, for unit 0 with bit 43. Then the next step, after 10 or 9
frames by func_80080F94
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800832AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;

    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        if ( unit->unk_154 >= 0 && !func_800705D0( unit->unk_1D, 9 ) ) {
            func_8007DDBC( 4, ctx->unk_2C, ctx->unk_30 );
        }
        group = &ctx->unk_50.unk_14[unit->unk_12C];
        if ( ( group->unk_1C + unit->unk_12E )->unk_128->unk_6 == 0
             || unit->unk_0 != 0 || !func_800705D0( unit->unk_1D, 43 ) ) {
            func_800808A8( unit, 5 );
        }
    } else {
        if ( func_80080F94( ctx, unit, ctx->unk_2C, ctx->unk_30 ) ) {
            unit->unk_18D = 0;
            unit->unk_18E = 10;
        } else {
            unit->unk_18D = 0;
            unit->unk_18E = 9;
        }
    }
}

/*
================
func_800833C8

First step: when the target's command is 0xFF and the unit has state bit 29, the bit goes and
the unit's counter command (unk_120) becomes kind 3, 0x50 at the target (flag 0x400); else with
func_80081634, func_8007D660 effect 0x28; else the unit steps back (func_8006D880,
func_8006CF34) and the command ends. Next step the counter command becomes kind 1 at the target
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800833C8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;

    if ( unit->unk_18D == 0 ) {
        group = &ctx->unk_50.unk_14[unit->unk_12C];
        if ( ( group->unk_1C + unit->unk_12E )->unk_128->unk_0 == 0xFF
             && func_800705D0( unit->unk_1D, 29 ) ) {
            func_80070670( unit, unit->unk_1D, 29 );
            unit->unk_128 = &unit->unk_120;
            unit->unk_128->unk_0 = 3;
            unit->unk_100 |= 0x400;
            unit->unk_128->unk_1 = 0x50;
            unit->unk_128->unk_4 = unit->unk_12C;
            unit->unk_128->unk_6 = unit->unk_12E;
            unit->unk_18D = 0;
            unit->unk_18E = 1;
        } else if ( func_80081634( ctx, unit ) ) {
            unit->unk_18D++;
            // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
            func_8007D660( 0x28, 0, 0, 0, 0, 0, 0 );
        } else {
            func_8006D880( ctx, ctx->unk_30 );
            func_8006CF34( &unit->unk_194, &unit->unk_158 );
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        }
    } else {
        unit->unk_128 = &unit->unk_120;
        unit->unk_128->unk_0 = 1;
        unit->unk_128->unk_4 = unit->unk_12C;
        unit->unk_128->unk_6 = unit->unk_12E;
        unit->unk_18D = 0;
        unit->unk_18E = 2;
        unit->unk_100 |= 0x4;
    }
}

/*
================
func_80083580

When the target's command has a slot and party unit 0 has bit 43: the unit steps back in 4
frames and hands party unit 0 step 20 at ctx's unit, coming back once that is done (or bit 44).
Otherwise as func_80086408 (74684): off in 4 frames, back when the target reaches step 4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80083580( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkGroup_80071C48 *group;
    UnkGroup_80071C48 *party;

    group = &ctx->unk_50.unk_14[unit->unk_12C];
    party = ctx->unk_25E8;
    if ( ( group->unk_1C + unit->unk_12E )->unk_128->unk_6 != 0
         && func_800705D0( party->unk_1C[0].unk_1D, 43 ) ) {
        if ( unit->unk_18D == 0 ) {
            unit->unk_18D++;
            unit->unk_194.unk_C = unit->unk_194.unk_2C;
            unit->unk_194.unk_1C = unit->unk_194.unk_2C;
            unit->unk_194.unk_1C.vy = 0;
            unit->unk_194.unk_1C.vz -= 0x5000;
            party->unk_1C[0].unk_18D = 0;
            party->unk_1C[0].unk_18E = 20;
            party->unk_1C[0].unk_12E = ctx->unk_30;
            party->unk_1C[0].unk_12C = ctx->unk_2C;
            unit->unk_194.unk_0 = 4;
            unit->unk_194.unk_4 = 4;
        } else {
            func_8006C250( &unit->unk_194 );
            if ( party->unk_1C[0].unk_18E == 0 || func_800705D0( party->unk_1C[0].unk_1D, 44 ) ) {
                unit->unk_194.unk_2C = unit->unk_194.unk_C;
                unit->unk_18D = 0;
                unit->unk_18E = 0;
                unit->unk_100 &= ~0x20;
            }
        }
    } else if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_1C = unit->unk_194.unk_2C;
        unit->unk_194.unk_1C.vy = 0;
        unit->unk_194.unk_1C.vx -= 0x2800;
        unit->unk_194.unk_1C.vz -= 0x2800;
        Gfx_TurnView( &obj->unk_0, 0, 0x200, 0 );
        unit->unk_194.unk_0 = 4;
        unit->unk_194.unk_4 = 4;
        func_800808A8( unit, 7 );
    } else {
        func_8006C250( &unit->unk_194 );
        if ( ctx->unk_50.unk_14[unit->unk_12C].unk_1C[unit->unk_12E].unk_18E == 4 ) {
            unit->unk_154 = -1;
            func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
            unit->unk_194.unk_2C = unit->unk_194.unk_C;
            Gfx_TurnView( &obj->unk_0, 0, -0x200, 0 );
            unit->unk_18E = 9;
            unit->unk_18D = 0;
            unit->unk_100 &= ~0x20;
        }
    }
}

/*
================
func_80083874

Step 0, unless func_8007DAF4: with state bit 26 the bit and bit 9 go and the unit heals by three
times its stat unk_DE[1] (func_8007DDBC kind 5), one step further; with bit 15 of unk_F5 the
same, plus func_8007D660 effect 0x3D for the unit's entry unk_24[1], which is used up; else the
unit steps back (bit 43: func_8006D880, func_8006CF34 and bits 43, 44) and func_8006DCA0,
func_80079BF8 run. Steps 1 and 2 wait for the animation and D_80104C88, then end the command
(step 21 with bit 43)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80083874( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    switch ( unit->unk_18D ) {
    case 0:
        if ( func_8007DAF4( ctx ) ) {
            break;
        }
        if ( func_800705D0( unit->unk_1D, 26 ) ) {
            func_80070670( unit, unit->unk_1D, 26 );
            func_80070670( unit, unit->unk_1D, 9 );
            unit->unk_154 = unit->unk_DE[1] * 3;
            unit->unk_C = ( unit->unk_10 < unit->unk_154 ) ? unit->unk_10 : unit->unk_154;
            func_8007012C( unit );
            func_8007DDBC( 5, ctx->unk_2C, ctx->unk_30 );
            unit->unk_18D++;
        } else if ( func_800705D0( unit->unk_F5, 15 ) ) {
            func_80070670( unit, unit->unk_F5, 15 );
            func_80070670( unit, unit->unk_1D, 9 );
            unit->unk_154 = unit->unk_DE[1] * 3;
            unit->unk_C = ( unit->unk_10 < unit->unk_154 ) ? unit->unk_10 : unit->unk_154;
            func_8007012C( unit );
            func_8007DDBC( 5, ctx->unk_2C, ctx->unk_30 );
            // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( 0x3D, 0, unit->unk_4->equip[1], 0, 0, 0 );
            unit->unk_4->equip[1] = -1;
            unit->unk_18D++;
        } else {
            if ( func_800705D0( unit->unk_1D, 43 ) ) {
                func_8006D880( ctx, ctx->unk_30 );
                func_8006CF34( &unit->unk_194, &unit->unk_158 );
                func_80082084( ctx, unit );
                func_80070600( unit, unit->unk_1D, 43 );
                func_80070600( unit, unit->unk_1D, 44 );
            } else {
                func_80082084( ctx, unit );
            }
            func_8006DCA0( ctx, unit->unk_1D0, 4, 4 );
            func_80079BF8( ctx, unit, 0x40 );
        }
        unit->unk_18D++;
        break;
    case 1:
    case 2:
        if ( ( obj->unk_A38.unk_C & 0x1 ) && D_80104C88.unk_0 == 0 ) {
            if ( unit->unk_18D == 1 ) {
                func_80082084( ctx, unit );
            }
            if ( func_800705D0( unit->unk_1D, 43 ) ) {
                unit->unk_18D = 0;
                unit->unk_18E = 21;
            } else {
                unit->unk_18D = 0;
                unit->unk_18E = 0;
            }
        }
        break;
    }
}

/*
================
func_80083B1C

Resolves the target of cmd: a negative group (or group 4) becomes one of ctx's groups and a
negative slot one of that group's units, both at random
================
*/
void func_80083B1C( UnkCtx_80071C48 *ctx, UnkCmd_8008EE10 *cmd )
{
    s32 group;
    s32 slot;
    s32 r;

    cmd->unk_0 = 1;
    cmd->unk_1 = 0;
    if ( cmd->unk_4 < 0 || cmd->unk_4 == 4 ) {
        r = ctx->unk_50.unk_0 != 0 ? rand() % ctx->unk_50.unk_0 : 0;
        group = ctx->unk_50.unk_4[r];
    } else {
        group = cmd->unk_4;
    }
    if ( cmd->unk_6 < 0 ) {
        r = ctx->unk_50.unk_14[group].unk_A != 0 ? rand() % ctx->unk_50.unk_14[group].unk_A : 0;
        slot = ctx->unk_50.unk_14[group].unk_C[r];
    } else {
        slot = cmd->unk_6;
    }
    cmd->unk_4 = group;
    cmd->unk_6 = slot;
}

/*
================
func_80083C74

A party member's own command, by the acting character (ctx->unk_30). Character 0: func_8007D660
effect 0x24, a move of 3 frames, then waits for D_80104C88. Character 1: an entry of its list
unk_3A4 of kind 0x10 or more may fail (func_8006FFB4: kind kept, unk_3 set); else the effect at
its target, func_8006DE08 or func_80083B1C by states 3 and 8, and func_8006F100. Otherwise the
entry's sound and effect (kind 0xB: 0x20 when a unit of the group has state 3) and its kind bits
go; step 1 pays the cost from unk_8 (effect 0x42 when short, 0x43 with state 2) and moves to the
target. Character 2: the same with D_800173E4 (entry 0x36 with state 41), the hit at frame
frames[0] (func_800A2C08 or func_800A2BBC) and func_800817D4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80083C74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // decision B2: func_80085324 (74684) uses it at sp+0x18, the same slot among its locals
    UnkMove_8006C250    move;       // R36: declared, unused
    s32                 frames[3] = { 3, 0x1C, 0x19 };
    UnkCmd_8008EE10     *cmd;
    UnkUnit_80071C48    *target;
    s32                 kind;
    s32                 group;
    s32                 k;
    s32                 i;
    s32                 sound;
    s32                 id;
    s32                 dist;
    s32                 cost;

    switch ( ctx->unk_30 ) {
    case 0:
        if ( unit->unk_18D == 0 ) {
            unit->unk_18D++;
            battleMenuRingSound = (s8)func_8009D824( unit->unk_128->unk_1 )->unk_9[1];
            func_80071740( (s32)ctx, 0, unit->unk_128->unk_1, 0 );
            func_8007B138( ctx, &unit->unk_194, 3 );
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( 0x24, 0, ctx->unk_30, unit->unk_128->unk_1, 0, 0, 0 );
            D_80104C88.unk_24 = 20;
        } else if ( D_80104C88.unk_0 == 0 ) {
            func_80071740( (s32)ctx, 0, unit->unk_128->unk_1, 2 );
            unit->unk_18D = 0;
            unit->unk_18E = 12;
        } else {
            func_80071740( (s32)ctx, 0, unit->unk_128->unk_1, 1 );
        }
        break;
    case 1:
        switch ( unit->unk_18D ) {
        case 0:
            unit->unk_18D++;
            if ( gameState.unk_3A4[unit->unk_128->unk_2].unk_0 >= 0x10 ) {
                if ( !func_8006FFB4( unit->unk_128->unk_1 ) ) {
                    goto miss;
                }
                unit->unk_128->unk_3 = 1;
            }
            battleMenuRingSound = (s8)func_8009DFD8( unit->unk_128->unk_1 & 0xF )->unk_9[1];
            func_80071740( (s32)ctx, 1, unit->unk_128->unk_1 & 0xF, 0 );
            if ( unit->unk_128->unk_1 == 0xB ) {
                kind = 0xB;
                group = unit->unk_128->unk_4;
                for ( i = 0; i < ctx->unk_50.unk_14[group].unk_A; i++ ) {
                    k = ctx->unk_50.unk_14[group].unk_C[i];
                    target = &ctx->unk_50.unk_14[group].unk_1C[k];
                    if ( func_800705D0( target->unk_1D, 3 ) ) {
                        kind = 0x20;
                        break;
                    }
                }
            } else {
                kind = gameState.unk_3A4[unit->unk_128->unk_2].unk_0;
            }
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( 0x24, 0, ctx->unk_30, kind, 0, 0, 0 );
            D_80104C88.unk_24 = 20;
            gameState.unk_3A4[unit->unk_128->unk_2].unk_0 &= 0xF;
            unit->unk_128->unk_1 &= 0xF;
            break;
        miss:
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( 0x24, 0, ctx->unk_30, unit->unk_128->unk_1, 0, 0, 0 );
            D_80104C88.unk_24 = 20;
            if ( func_800705D0( unit->unk_1D, 3 ) || func_800705D0( unit->unk_1D, 8 ) ) {
                func_8006DE08( 0, unit->unk_2, unit->unk_0 );
            } else {
                func_80083B1C( ctx, unit->unk_128 );
            }
            func_8006F100( ctx, unit, unit->unk_128->unk_0 );
            break;
        case 1:
            if ( D_80104C88.unk_0 == 0 ) {
                func_80071740( (s32)ctx, 1, unit->unk_128->unk_1, 2 );
                if ( gameState.chars[1].mp - gameState.unk_3A4[unit->unk_128->unk_2].unk_1 < 0 ) {
                    sound = 0x42;
                } else if ( func_800705D0( unit->unk_1D, 2 ) ) {
                    sound = 0x43;
                } else {
                    cmd = unit->unk_128;
                    if ( cmd->unk_1 == 0 || cmd->unk_1 == 5 ) {
                        target = &ctx->unk_50.unk_14[cmd->unk_4].unk_1C[cmd->unk_6];
                        dist = unit->unk_104 + target->unk_104;
                        func_8006D158( &unit->unk_194, dist );
                        func_8007D184( ctx, unit, target );
                    } else {
                        dist = func_8006FF60( ctx, cmd->unk_4, cmd->unk_6, unit->unk_104 );
                        func_8006D158( &unit->unk_194, dist );
                        func_8007B138( ctx, &unit->unk_194, dist / 20 );
                    }
                    unit->unk_18D = 0;
                    unit->unk_18E = 12;
                    break;
                }
                unit->unk_18D++;
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                func_8007D660( sound, 0, 0, 0, 0, 0 );
                battleMenuRingSound = -1;
            } else {
                func_80071740( (s32)ctx, 1, unit->unk_128->unk_1, 1 );
            }
            break;
        case 2:
            if ( D_80104C88.unk_0 == 0 ) {
                unit->unk_18D = 0;
                unit->unk_18E = 0;
            }
            break;
        }
        break;
    case 2:
        switch ( unit->unk_18D ) {
        case 0:
            unit->unk_18D++;
            if ( unit->unk_F9 == 1 ) {
                battleMenuRingSound = (s8)func_80047EE4( unit->unk_128->unk_1 )->unk_8[4];
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 0 );
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 2 );
                unit->unk_18D = 0;
                unit->unk_18E = 12;
            } else {
                // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list
                func_8007D660( 0x24, 0, ctx->unk_30, unit->unk_128->unk_1, 0, 0, 0 );
                func_8006DCA0( ctx, unit->unk_1D0, 9, 4 );
                func_8007D3D8( ctx, unit );
                battleMenuRingSound = (s8)func_80047EE4( unit->unk_128->unk_1 )->unk_8[4];
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 0 );
            }
            break;
        case 1:
            func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 1 );
            if ( obj->unk_A38.unk_14 == frames[0] ) {
                unit->unk_18D++;
                if ( D_800173E4[unit->unk_128->unk_1].unk_D ) {
                    func_800A2C08( ctx, unit );
                } else {
                    func_800A2BBC( ctx, unit );
                }
            }
            break;
        case 2:
            if ( D_800D3034 <= 0 && ( obj->unk_A38.unk_C & 0x1 ) ) {
                D_800D3034 = 0;
                if ( unit->unk_F9 != 1 || unit->unk_0 != 2 ) {
                    id = func_800705D0( unit->unk_1D, 41 ) ? 0x36 : unit->unk_128->unk_1;
                    cost = D_800173E4[id].unk_1;
                    if ( gameState.chars[2].mp - cost < 0 ) {
                        unit->unk_18D++;
                        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                        func_8007D660( 0x42, 0, 0, 0, 0, 0 );
                        battleMenuRingSound = -1;
                        break;
                    }
                    if ( func_800705D0( unit->unk_1D, 2 ) ) {
                        unit->unk_18D++;
                        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list
                        func_8007D660( 0x43, 0, 0, 0, 0, 0 );
                        battleMenuRingSound = -1;
                        break;
                    }
                }
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 2 );
                func_800817D4( ctx, unit );
                unit->unk_18D = 0;
                unit->unk_18E = 12;
            } else {
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 1 );
            }
            break;
        case 3:
            if ( D_80104C88.unk_0 == 0 ) {
                func_8006D880( ctx, unit->unk_0 );
                unit->unk_18D = 0;
                unit->unk_18E = 0;
            }
            break;
        }
        break;
    }
}

/*
================
func_8008457C

Runs unit's effect command: by the unit's group (ctx->unk_30; 2 when unit flag 0x40 or 0x400 is
set) func_8008A670, func_8008BB90 or func_8008E064. A result of 2 from the first two goes to
handler 4. When it is done, the view is reset and the unit, unless flag 0x400 sends it to
handler 21, back to handler 0
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008457C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // decision Q: 17 effect entries; EU (cdk) keeps the same 0x440 (make eucheck: source)
    UnkEffectEntry_80087A74 entries[17];    // R36: declared, unused
    s32                     group;
    s32                     done;

    group = ctx->unk_30;
    if ( unit->unk_100 & 0x440 ) {
        group = 2;
    }
    switch ( group ) {
    case 0:
        done = func_8008A670( ctx, unit, obj );
        if ( done == 2 ) {
            unit->unk_18D = 0;
            unit->unk_18E = 4;
            return;
        }
        break;
    case 1:
        done = func_8008BB90( ctx, unit, obj );
        if ( done == 2 ) {
            unit->unk_18D = 0;
            unit->unk_18E = 4;
            return;
        }
        break;
    case 2:
        done = func_8008E064( ctx, unit, obj );
        break;
    }
    if ( done ) {
        Gfx_ResetViewTurn( &obj->unk_0 );
        Gfx_TurnView( &obj->unk_0, 0, 0x800, 0 );
        func_8006DCA0( ctx, unit->unk_1D0, 0, 0 );
        if ( unit->unk_100 & 0x40 ) {
            unit->unk_100 &= ~0x40;
        } else if ( unit->unk_100 & 0x400 ) {
            unit->unk_18E = 21;
            unit->unk_18D = 0;
            unit->unk_100 &= ~0x400;
            return;
        } else {
            func_800808A8( unit, 4 );
        }
        func_8006D880( ctx, unit->unk_0 );
        unit->unk_18D = 0;
        unit->unk_18E = 0;
    }
}

/*
================
func_800846F4

Step 0: the unit moves back to its place (unk_194), func_8007D11C, the menu record's sound
battleMenuRingSound (0x2F, or -1 for entries 0x15 and 0x21; for character 2 with unk_F9 by bit 10
of the entry) and func_80071740 mode 0. Step 1: mode 1, func_8006DCA0, func_8007D660 effect 0x1B
(0x23 for that character) and func_800A2C5C. Step 2: mode 1 until D_80104C88, D_800D3034 and the
animation are done, then mode 2, func_8006DA24, func_8007D1B8 (not for that character's entries
without bit 10) and step 15
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800846F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // step 0 is the end of func_80085324's step 0 (a move set up in move), with the unit's own
    // place as the target
    // R36: declared, unused; func_80085324 (74684) uses it at sp+0x18
    UnkMove_8006C250    move;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        unit->unk_194.unk_1C = unit->unk_194.unk_2C;
        unit->unk_194.unk_C = unit->unk_194.unk_1C;
        func_8007D11C( ctx, unit );
        if ( unit->unk_0 == 2 && unit->unk_F9 == 1 ) {
            battleMenuRingSound = ( D_800139CC[unit->unk_128->unk_1].unk_1C.half >> 9 & 2 )
                                  ? 0x2F : -1;
        } else {
            battleMenuRingSound = ( unit->unk_128->unk_1 == 0x15 || unit->unk_128->unk_1 == 0x21 )
                                  ? -1 : 0x2F;
        }
        func_80071740( (s32)ctx, 5, unit->unk_128->unk_1, 0 );
        break;
    case 1:
        func_80071740( (s32)ctx, 5, unit->unk_128->unk_1, 1 );
        unit->unk_18D++;
        func_8006DCA0( ctx, unit->unk_1D0, 8, 4 );
        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
        func_8007D660( ( unit->unk_0 == 2 && unit->unk_F9 == 1 ) ? 0x23 : 0x1B, 4, unit->unk_128->unk_1,
                       0, 0, 0 );
        func_800A2C5C( ctx, unit, unit->unk_128->unk_1 );
        break;
    case 2:
        if ( D_80104C88.unk_0 == 0 && D_800D3034 <= 0 && ( obj->unk_A38.unk_C & 0x1 ) ) {
            D_800D3034 = 0;
            func_80071740( (s32)ctx, 5, unit->unk_128->unk_1, 2 );
            func_8006DA24( ctx, ctx->unk_30 );
            if ( unit->unk_0 != 2 || unit->unk_F9 != 1
                 || ( D_800139CC[unit->unk_128->unk_1].unk_1C.half >> 9 & 2 ) ) {
                func_8007D1B8( ctx, unit );
            }
            unit->unk_18D = 0;
            unit->unk_18E = 15;
        } else {
            func_80071740( (s32)ctx, 5, unit->unk_128->unk_1, 1 );
        }
        break;
    }
}

/*
================
func_80084A00

Runs the command's handler (func_8008FCF8); once it is done, func_80047E08, func_800808A8 and
func_8007C504, then the next step unless the command is of kind 3
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80084A00( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( func_8008FCF8( ctx, unit, obj ) ) {
        func_80047E08( ctx, unit );
        func_800808A8( unit, 3 );
        func_8007C504( ctx, unit );
        if ( unit->unk_128->unk_0 != 3 ) {
            func_8006D880( ctx, ctx->unk_30 );
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        }
    }
}

/*
================
func_80084A88

A summon (record 11): step 0 picks its place D_800D2EB4 (the entry id mod 21), func_80079778,
func_8007D660 effect 0x38 and func_800808E0. Step 1 waits for func_8007BD28, then
func_8006D290, the entry's sound and a fade to its colour (func_80088728). Step 2 waits for the
screen (func_80069604), step 3 loads kind 4 (func_80069CE0) and copies the kind-6 file table
over the kind-1 one, step 4 loads the model of record 11 (D_800C9564) and step 5 ends the
command with the side view turned off (gameSettings.unk_1 to D_800D2878)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80084A88( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkObj_8008E14C     *rec;
    UnkEntry_8001DA30   *e;
    UnkTex_8006C95C     *tex;

    rec = &D_800D2C3C[11];
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        D_800D2EB4 = (u8)( unit->unk_128->unk_1 % 21 );
        func_80079778( ctx );
        // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
        func_8007D660( 0x38, 0, 0, D_800D2EB4, 0, 0 );
        func_800808E0( unit, 3 );
        break;
    case 1:
        if ( !func_8007BD28( ctx ) ) {
            unit->unk_18D++;
            func_8006D290( 0, ctx );
            e = func_800A0D2C( unit->unk_128->unk_1 );
            battleMenuRingSound = e->unk_5;
            func_80069604( 6, 0 );
            func_80088728( ctx, e->unk_6, e->unk_7, e->unk_8, 16, 0 );
        }
        break;
    case 2:
        func_80069604( 6, 1 );
        if ( !( ctx->unk_6D64 & 0x2 ) ) {
            unit->unk_18D++;
            func_80069604( 0x3C, 1 );
        }
        break;
    case 3:
        unit->unk_18D++;
        func_80069CE0( 4 );
        D_800D2DC4 = D_8001D930[D_800D2EB4];
        memcpy( (u_long *)0x8017C000, (u_long *)0x801A3000, 0x2000 );
        break;
    case 4:
        unit->unk_18D++;
        tex = &rec->unk_5C;
        tex->unk_0 = (u8 *)func_8006760C( 6, D_800C9564.unk_8[0] );
        tex->unk_8 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_4;
        tex->unk_4 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_8;
        func_8006C95C( tex, D_800C9564.unk_0, D_800C9564.unk_2, D_800C9564.unk_4, D_800C9564.unk_6, 1 );
        rec->unk_88 = func_8006760C( 6, D_800C9564.unk_8[1] );
        rec->unk_A38.unk_17 = 0;
        rec->unk_A38.unk_18 = 0xFF;
        rec->unk_A55 &= ~0x1;
        rec->unk_A38.unk_19 = D_800C9564.unk_8[3];
        rec->unk_A38.unk_C = 0;
        func_80075704( 11, ctx );
        func_8006CE70( &rec->unk_0 );
        rec->unk_4C.vx = 0;
        rec->unk_4C.vy = 0;
        rec->unk_4C.vz = 0;
        Gfx_TurnView( &rec->unk_0, 0, 0x800, 0 );
        break;
    case 5:
        unit->unk_18E = 18;
        unit->unk_18D = 0;
        D_800D2878 = gameSettings.unk_1;
        gameSettings.unk_1 = 0;
        break;
    }
}

/*
================
func_80084DD4

Runs the command through func_8008FDC0 each time record 11 moves to a new frame (or has bit 0x1
of unk_A38.unk_C); once done: func_8006D258, the textures of records 0..2, a fade
(func_8002DC34) and func_800A152C, then waits for D_80104C88
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80084DD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkTexPos_80084DD4  pos = { 0x340, 0, 0, 0x1E8, { 0, 1, 2, 3 } };
    UnkObj_8008E14C     *rec;
    s32                 done;
    s32                 i;
    s32                 add;

    rec = &D_800D2C3C[11];
    if ( unit->unk_18D < 100 ) {
        if ( unit->unk_18D == 0 ) {
            D_800D2AA8 = 0;
            done = func_8008FDC0( ctx, unit, rec );
        } else if ( rec->unk_A38.unk_14 == D_800D2AA8 && !( rec->unk_A38.unk_C & 0x1 ) ) {
            done = 0;
        } else {
            D_800D2AA8 = rec->unk_A38.unk_14;
            done = func_8008FDC0( ctx, unit, rec );
        }
        if ( done ) {
            unit->unk_18D = 100;
        }
    }
    switch ( unit->unk_18D ) {
    case 100:
        unit->unk_18D++;
        func_8006D258( 0, 11, ctx );
        func_800887AC( ctx, 8 );
        func_80069604( 5, 0 );
        break;
    case 101:
        func_80069604( 5, 1 );
        if ( !( ctx->unk_6D64 & 0x2 ) ) {
            unit->unk_18D++;
            func_80069604( 0x32, 1 );
        }
        break;
    case 102:
        unit->unk_18D++;
        for ( i = 0; i < 3; i++ ) {
            func_8006C95C( &D_800D2C3C[i].unk_5C, pos.unk_0, pos.unk_2, pos.unk_4, pos.unk_6, 0 );
            pos.unk_6++;
            pos.unk_0 += 0x40;
            add = D_800C9570[i];
            pos.unk_8[0] += add;
            pos.unk_8[1] += add;
            pos.unk_8[2] += add;
            pos.unk_8[3] += add;
        }
        func_8006D290( 1, ctx );
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
        gameSettings.unk_1 = D_800D2878;
        D_800D2878 = -1;
        break;
    case 103:
        if ( !func_8007BD28( ctx ) ) {
            unit->unk_18D++;
            func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 1, -8 );
        }
        break;
    case 104:
        if ( !func_8002DCCC() ) {
            unit->unk_18D++;
            switch ( unit->unk_128->unk_1 ) {
            case 15:
            case 16:
            case 18:
            case 36:
            case 37:
                break;
            default:
                func_80080F04( ctx, -1, -1 );
                break;
            }
            func_800A152C( ctx );
        }
        break;
    case 105:
        if ( D_80104C88.unk_0 == 0 ) {
            func_80071A54();
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        }
        break;
    }
}

/*
================
func_80085138

Moves unit to the party unit unk_12E in 2 frames, then takes over its unk_12C, unk_12E
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085138( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkUnit_80071C48 *target;

    target = &ctx->unk_25E8->unk_1C[unit->unk_12E];
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_1C = target->unk_194.unk_C;
        unit->unk_194.unk_1C.vy = 0;
        unit->unk_194.unk_0 = 2;
        unit->unk_194.unk_4 = 2;
    } else if ( !func_8006C250( &unit->unk_194 ) ) {
        unit->unk_12C = target->unk_12C;
        unit->unk_12E = target->unk_12E;
        unit->unk_152 = 1;
        unit->unk_154 = func_80070B78( ctx, unit );
        unit->unk_18D = 0;
        unit->unk_18E = 6;
    }
}

/*
================
func_80085238

Once the frame counter D_800D3034 has run out: func_8006D880, restarts unit->unk_194 from
unit->unk_158 and starts the next step
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085238( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( D_800D3034 <= 0 ) {
        func_8006D880( ctx, ctx->unk_30 );
        func_8006CF34( &unit->unk_194, &unit->unk_158 );
        unit->unk_18D = 0;
        unit->unk_18E = 0;
    }
}

/*
================
func_80085288
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
    }
}
