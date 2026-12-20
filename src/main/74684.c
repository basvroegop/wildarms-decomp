// 74684.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define BATTLE_MENU_RING_AS_FIELDS /* decision N: see 7EDCC.h */
#define D_8010E14C_AS_MEMBER    /* decision R: see 74684.h */
#define D_8010DFB8_AS_EXT       /* decision R: see game_state.h */
#include "common.h"
#include "main/main.h"

#include <rand.h>

// BUG: this unit was compiled against the loose field battleMenuRingSound (the sound field unk_6 of
// the battle-menu record battleMenuRing), not the record (decision N in AGENTS.md): only a scalar
// of its own gives retail's store order in func_8008225C and func_800871B4 (GCC's alias rule, a
// fixed scalar against a varying struct reference)
extern s16              battleMenuRingSound; // RULE-EXCEPTION: R2, decision N (see above)
// BUG: this unit was compiled against a larger D_8010DFB8 that holds D_8010E14C at +0x194
// (decision R): func_80086880 increments it through a register holding its address, which GCC 2.7
// does only for a member of an object that is not small data (loose: lw/sw on the symbol), and
// EU's code adds +0x194 to the address of D_8010DFB8
extern unk8010DFB8Ext_t D_8010DFB8;     // RULE-EXCEPTION: R2, decision R

CVECTOR D_800D287C = { 0x20, 0x00, 0x40, 0x00 };

s32 D_800D2AB0;                     /* .sbss: this unit reaches them through $gp */
u8 D_800D2AB8;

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

/*
================
func_80085324

Step 0: faces and starts the move to the command's target (func_8006F900; func_8007F4C0 for
kind 0xFF). Then by kind: 0xFF moves on by the target's distance / 20 and starts step 3; 0xFD
and 0xFE wait for func_8007BD28 and start step 11. Each func_8006FF60 result goes through one
local, dist: retail divides it in $a2, which only global allocation (a local used in more than
one block) gives; US and EU (cdk) are exact with it
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085324( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkMove_8006C250    move;
    s32                 dist;

    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        func_8006F900( ctx, unit, &move, unit->unk_128->unk_4, unit->unk_128->unk_6 );
        if ( unit->unk_128->unk_0 == 0xFF ) {
            func_8007F4C0( ctx, unit, &move );
        }
        // RULE-EXCEPTION: R25, undeclared (5BA18.h): its result goes to a halfword anyway
        obj->unk_0.rot.vy = func_8006C6A0( unit->unk_194.unk_2C.vz, unit->unk_194.unk_2C.vx,
                                              move.unk_2C.vz, move.unk_2C.vx );
        unit->unk_194.unk_C = unit->unk_194.unk_2C;
        unit->unk_194.unk_1C = move.unk_2C;
        unit->unk_194.unk_1C.vy = unit->unk_194.unk_2C.vy;
        switch ( unit->unk_128->unk_0 ) {
        case 0xFD:
            if ( unit->unk_128->unk_1 == 0x22 ) {
                obj->unk_0.rot.vy = 0;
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
                dist = func_8006FF60( ctx, 4, unit->unk_128->unk_6, unit->unk_104 );
                func_8006D158( &unit->unk_194, dist );
            }
            move = unit->unk_194;
            func_8006CEF4( &move.unk_C, &unit->unk_168 );
            dist = func_8006FF60( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6, unit->unk_104 );
            func_8007B138( ctx, &move, dist / 20 );
            unit->unk_18D = 0;
            unit->unk_18E = 3;
            break;
        case 0xFD:
            if ( ( unit->unk_8->unk_87 & 0x80 ) && !func_800705D0( unit->unk_1D, 45 )
                 && !func_800819B4( unit ) ) {
                func_80070600( unit, unit->unk_1D, 45 );
                dist = func_8006FF60( ctx, 4, unit->unk_128->unk_6, unit->unk_104 );
                func_8006D158( &unit->unk_194, dist );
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

/*
================
func_8008560C

Runs the unit's attack animation by the kind func_800819B4 returns, stepping at the frames of
unk_8->unk_2C (func_8008E11C): kind 0 one hit, kinds 1 and 2 up to four hits after a jump
(func_80079DE0), kind 3 up to four hits in place; then waits for bit 0x1 of unk_A38.unk_C
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_8008560C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    u8              *frames;
    VECTOR pos;
    s32             hit;

    frames = unit->unk_8->unk_2C[0];
    switch ( func_800819B4( unit ) ) {
    case 0:
        switch ( unit->unk_18D ) {
        case 0:
            if ( func_8007BD28( ctx ) ) {
                break;
            }
            unit->unk_18D++;
            func_8006DCA0( ctx, unit->unk_1D0, 1, 4 );
            if ( unit->unk_8->unk_2C[0][6] >= 0x39 && unit->unk_8->unk_2C[0][6] < 0x44 ) {
                func_800641E0( unit->unk_8->unk_2C[0][6] );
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
            if ( obj->unk_A38.unk_C & 0x1 ) {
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
            if ( unit->unk_8->unk_2C[0][6] >= 0x39 && unit->unk_8->unk_2C[0][6] < 0x44 ) {
                func_800641E0( unit->unk_8->unk_2C[0][6] );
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
            pos.vy = -0x3200;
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
            if ( obj->unk_A38.unk_C & 0x1 ) {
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
            if ( unit->unk_8->unk_2C[0][6] >= 0x39 && unit->unk_8->unk_2C[0][6] < 0x44 ) {
                func_800641E0( unit->unk_8->unk_2C[0][6] );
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
            if ( obj->unk_A38.unk_C & 0x1 ) {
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

Moves unit from unit->unk_158 in 4 frames (func_8006C250), then Gfx_ResetViewTurn and the next step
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
        Gfx_ResetViewTurn( &obj->unk_0 );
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
#ifdef NON_MATCHING
// NON_MATCHING: 2 words: retail keeps the -1 for D_800D2AB0 in $a2, not $v0. The frame is
// retail's with the declared, unused move of decision B2 (func_80085324 uses it at sp+0x18, as
// func_800846F4 does, 712B4). Sweep (2026-12-01): permuter default and decl, 5 minutes each:
// nothing below the base
// Sweep 2 (2026-12-02): permuter control 5 minutes: nothing below the base. The -1 is a local
// pseudo of its block (cc1 -dl), which local-alloc gives $v0 when nothing else is live; retail's
// $a2 means the value lived where $v0..$a1 were taken, or had a copy preference for $a2 (obj's
// register, dead on that path)
// Lane 78: a cmd local for target->unk_128 is flat (2); reading unk_0 into kind before the store: 141
// Lane 102: no template siblings (make twins -t). In cc1 -dl the -1 is reg 118, set and stored in
// one block (REG_EQUIV to D_800D2AB0), so local-alloc takes $v0; $a2 needs the value global or tied
/*
================
func_80085EA8

The party member's answer to unit (target: the party slot unk_12E). Step 0: func_8006DCA0 for
flag 0x100 (not for command 5), the sound of the unit's first frame list for commands 1 and 5
(command 5 then waits at step 11); for command 3 D_800D2AB0 is 0x20 after func_8009D8B4 or
func_8009E090 (by the target's kind, 2 with flag 0x880), else -1 and the effects func_800A2D5C,
func_800A2D98 and, with flag 0x1, func_800707F4, func_800A2E04 and func_8007D2EC (then step 1, or
func_8007D660 effect 0x1D with the side view on). Steps 1-5 run func_8007C624 twice; steps 10
and 11 end the command (step 7 unless flag 0x8)
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80085EA8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // R36: declared, unused; func_80085324 uses it at sp+0x18
    UnkMove_8006C250    move;
    UnkUnit_80071C48    *target;
    s32                 kind;

    target = &ctx->unk_25E8->unk_1C[unit->unk_12E];
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D = 10;
        if ( ( unit->unk_100 & 0x100 ) && target->unk_128->unk_0 != 5 ) {
            func_8006DCA0( ctx, unit->unk_1D0, 2, 4 );
        }
        if ( target->unk_128->unk_0 == 1 || target->unk_128->unk_0 == 5 ) {
            if ( unit->unk_8->unk_2C[0][7] >= 0x3A && unit->unk_8->unk_2C[0][7] < 0x44 ) {
                func_800641E0( unit->unk_8->unk_2C[0][7] );
            }
            if ( target->unk_128->unk_0 == 5 ) {
                unit->unk_18D = 11;
                break;
            }
        }
        D_800D2AB0 = -1;
        if ( target->unk_128->unk_0 == 3 ) {
            kind = target->unk_0;
            if ( unit->unk_100 & 0x880 ) {
                kind = 2;
            }
            switch ( kind ) {
            case 0:
                func_8009D8B4( target->unk_128->unk_1 );
                D_800D2AB0 = 0x20;
                break;
            case 1:
                func_8009E090( target->unk_128->unk_1 );
                D_800D2AB0 = 0x20;
                break;
            case 2:
                break;
            }
        } else {
            func_800A2D5C( ctx, unit );
            if ( target->unk_F0 != 0 ) {
                func_800A2D98( ctx, unit, target->unk_F0 );
            }
            if ( unit->unk_100 & 0x1 ) {
                func_800707F4( ctx, &func_80071A8C( unit )->unk_2C );
                func_800A2E04( ctx, unit );
                func_8007D2EC( ctx, target, unit );
                if ( gameSettings.unk_1 == 0 ) {
                    unit->unk_18D = 1;
                } else {
                    // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                    func_8007D660( 0x1D, 0, 0, 0, 0, 0 );
                }
            }
        }
        break;
    case 1:
    case 3:
        if ( func_8007D3AC( ctx ) ) {
            D_800D2D78 = 1;
            D_800D2E50 = 12;
            func_800A2E04( ctx, unit );
            unit->unk_18D++;
        }
        break;
    case 2:
    case 4:
        unit->unk_18D++;
        func_8007C624( ctx, target, unit );
        break;
    case 5:
        if ( func_8007D3AC( ctx ) ) {
            func_800A2E04( ctx, unit );
            if ( D_80104C88.unk_0 == 0 ) {
                // RULE-EXCEPTION: R25, six arguments to a callee without a parameter list (6C9EC.h)
                func_8007D660( 0x1D, 0, 0, 0, 0, 0 );
            }
            unit->unk_18D = 10;
        }
        break;
    case 10:
        if ( !( obj->unk_A38.unk_C & 0x1 ) ) {
            break;
        }
        // fall through
    case 11:
        if ( unit->unk_100 & 0x8 ) {
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        } else {
            unit->unk_18D = 0;
            unit->unk_18E = 7;
        }
        break;
    }
}
#endif

/*
================
func_800861F4

First step: unless unk_154 is negative or state bit 9 is set, func_8007DDBC sprite kind 4 for the
target. Next step: once func_80080F94 is done, func_8006DCA0 and func_80082084, then step 10 (for
flag 0x8000 of unk_88 the menu record's sound 0x2A and func_80090540); otherwise func_8006DCA0
(-1, 1 with state bit 8) and step 9
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800861F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        if ( unit->unk_154 >= 0 && !func_800705D0( unit->unk_1D, 9 ) ) {
            func_8007DDBC( 4, ctx->unk_2C, ctx->unk_30 );
        }
    } else if ( func_80080F94( ctx, unit, ctx->unk_2C, ctx->unk_30 ) ) {
        func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
        func_80082084( ctx, unit );
        unit->unk_18D = 0;
        unit->unk_18E = 10;
        if ( unit->unk_8->unk_88 & 0x8000 ) {
            battleMenuRingSound = 0x2A;
            func_80090540();
        }
    } else {
        if ( func_800705D0( unit->unk_1D, 8 ) ) {
            func_8006DCA0( ctx, unit->unk_1D0, -1, 1 );
        } else {
            func_8006DCA0( ctx, unit->unk_1D0, 0, 0 );
        }
        unit->unk_18D = 0;
        unit->unk_18E = 9;
    }
}

/*
================
func_80086328

First step: with flag 0x2 of unk_87 in the unit's stats and func_80081634, func_8007D660 effect
0x28, else the command ends; next step the unit's counter command (unk_120, func_8006F3B4)
targets its unk_12C/unk_12E and becomes kind 2
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80086328( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        if ( ( unit->unk_8->unk_87 & 0x2 ) && func_80081634( ctx, unit ) ) {
            unit->unk_18D++;
            // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
            func_8007D660( 0x28, 0, 0, 0, 0, 0, 0 );
        } else {
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        }
    } else {
        unit->unk_128 = &unit->unk_120;
        func_8006F3B4( unit );
        unit->unk_128->unk_4 = unit->unk_12C;
        unit->unk_128->unk_6 = unit->unk_12E;
        unit->unk_18D = 0;
        unit->unk_18E = 2;
        unit->unk_100 |= 0x4;
    }
}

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
            unit->unk_194.unk_1C.vy = 0;
            unit->unk_194.unk_1C.vx -= 0x2800;
            unit->unk_194.unk_1C.vz += 0x2800;
            Gfx_TurnView( &obj->unk_0, 0, -0x200, 0 );
            unit->unk_194.unk_0 = 4;
            unit->unk_194.unk_4 = 4;
        } else {
            unit->unk_154 = -1;
            func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
        }
    } else if ( unit->unk_8->unk_87 & 0x1 ) {
        func_8006C250( &unit->unk_194 );
        if ( ctx->unk_50.unk_14[unit->unk_12C].unk_1C[unit->unk_12E].unk_18E == 4 ) {
            unit->unk_154 = -1;
            func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
            unit->unk_194.unk_2C = unit->unk_194.unk_C;
            Gfx_TurnView( &obj->unk_0, 0, 0x200, 0 );
            unit->unk_18E = 9;
            unit->unk_18D = 0;
            unit->unk_100 &= ~0x20;
        }
    } else if ( ctx->unk_50.unk_14[unit->unk_12C].unk_1C[unit->unk_12E].unk_18E == 4 ) {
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

    centre.vx = obj->unk_54.xy.vx - 160;
    centre.vy = obj->unk_54.xy.vy - 120;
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
    // RULE-EXCEPTION: R30: the command's target unit, and in the case-0 loop each group member;
    // a member local of its own takes $v0 there where retail has $v1 (global allocation)
    UnkUnit_80071C48        *other;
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
                for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
                    g = ctx->unk_50.unk_4[i];
                    group = &ctx->unk_50.unk_14[g];
                    for ( j = 0; j < group->unk_A; j++ ) {
                        slot = group->unk_C[j];
                        other = &group->unk_1C[slot];
                        other->unk_18D = 0;
                        other->unk_18E = 0;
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
        other = &ctx->unk_25E8->unk_1C[unit->unk_12E];
        if ( other->unk_128->unk_0 == 3 ) {
            unit->unk_18D = 10;
            kind = other->unk_0;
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
        } else if ( other->unk_128->unk_0 == 5 ) {
            unit->unk_18D = 10;
            func_800A2968( ctx, unit );
        } else {
            unit->unk_18D = 11;
            obj->unk_A55 &= ~0x1;
            obj->unk_0.heading = 0;
            func_800641E0( 0x34 );
        }
        D_8010DFB8.unk_194++;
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
        if ( obj->unk_A38.unk_C & 0x1 ) {
            unit->unk_18D = 11;
            obj->unk_A55 &= ~0x1;
            obj->unk_0.heading = 0;
            func_800641E0( 0x34 );
        }
        break;
    case 11:
        if ( unit->unk_100 & 0x1000 ) {
            unit->unk_18D++;
            break;
        }
        if ( ( unit->unk_8->unk_88 & 0x8000 ) && ctx->unk_2C == 0 ) {
            func_800A3514( ctx, unit, unit );
            unit->unk_18D = 14;
            break;
        }
        {
            MATRIX  shape = { { { 2, 0, 0 }, { 0, 1, 0 }, { 1, 1, 2 } }, { 0, 0, 0 } };
            CVECTOR pair;

            pair = D_800D287C;
            for ( i = 0; i < 3; i++ ) {
                for ( j = 0; j < 3; j++ ) {
                    shape.m[i][j] *= obj->unk_0.scale.vy;
                }
            }
            func_800890F8( obj, shape, pair );
        }
        obj->unk_0.scale.vy -= 0x100;
        if ( obj->unk_0.scale.vy > 0 ) {
            break;
        }
        obj->unk_0.scale.vy = 0;
        obj->unk_0.scale.vx -= 0x100;
        obj->unk_0.scale.vz -= 0x100;
        if ( obj->unk_0.scale.vz > 0 ) {
            break;
        }
        obj->unk_0.scale.vz = 0;
        obj->unk_0.scale.vx = 0;
        unit->unk_18D++;
        break;
    case 12:
        obj->unk_A54 = 0;
        // fall through
    case 13:
        other = &ctx->unk_25E8->unk_1C[unit->unk_12E];
        cmd = other->unk_128;
        if ( cmd->unk_0 == 3 && ( cmd->unk_1 == 0x3E || cmd->unk_1 == 0x5F )
             && unit->unk_8->unk_85 ) {
            unit->unk_10C = 100;
        }
        func_8006F600( ctx->unk_2C, ctx->unk_30 );
        ctx->unk_3C += unit->unk_8->unk_7E;
        ctx->unk_40 += unit->unk_8->unk_7C;
        ctx->unk_44 += unit->unk_1D4;
        if ( ctx->unk_38 & 0x10 ) {
            if ( !( ctx->unk_38 & 0x20 ) ) {
                ctx->unk_40 = 0;
            }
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

/*
================
func_800871B4

Command 0xFE (an item): step 0 func_8007D660 effect 0x27, func_8006DCA0, the entry's sound and
func_80071740 mode 0 (kind 2); step 1 waits for the hit frame (func_8008E14C) and starts
func_800A2C08 or func_800A2BBC by the D_800173E4 entry; step 2 waits for D_800D3034 and the
animation, then func_800817D4 and step 12. Other commands: the same effect at the target, kind 3,
waiting for D_80104C88
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800871B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // R36: declared, unused; func_80085324 uses it at sp+0x18, the same slot among its locals
    UnkMove_8006C250    move;

    if ( unit->unk_128->unk_0 == 0xFE ) {
        switch ( unit->unk_18D ) {
        case 0:
            unit->unk_18D++;
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( 0x27, 0, 0, unit->unk_128->unk_1, 0, 0, 0 );
            func_8006DCA0( ctx, unit->unk_1D0, 3, 4 );
            battleMenuRingSound = (s8)func_8009EEB8( unit->unk_128->unk_1 )->unk_6[2];
            func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 0 );
            break;
        case 1:
            func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 1 );
            if ( func_8008E14C( obj, unit ) ) {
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
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 2 );
                func_800817D4( ctx, unit );
                unit->unk_18D = 0;
                unit->unk_18E = 12;
            } else {
                func_80071740( (s32)ctx, 2, unit->unk_128->unk_1, 1 );
            }
            break;
        }
    } else {
        switch ( unit->unk_18D ) {
        case 0:
            unit->unk_18D++;
            // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
            func_8007D660( 0x27, unit->unk_2, unit->unk_128->unk_6, unit->unk_128->unk_1, 0, 0, 0 );
            battleMenuRingSound = (s8)func_8009EEB8( unit->unk_128->unk_1 )->unk_6[2];
            func_80071740( (s32)ctx, 3, unit->unk_128->unk_1, 0 );
            break;
        case 1:
            if ( D_80104C88.unk_0 == 0 ) {
                func_80071740( (s32)ctx, 3, unit->unk_128->unk_1, 2 );
                unit->unk_18D = 0;
                unit->unk_18E = 12;
            } else {
                func_80071740( (s32)ctx, 3, unit->unk_128->unk_1, 1 );
            }
            break;
        }
    }
}

/*
================
func_80087484

Runs unit's effect command (func_8008EEBC): when it is done (1), the view is reset and the unit
goes back to handler 0; a result of 2 goes to handler 4
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80087484( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    // decision Q: 17 effect entries; EU (cdk) keeps the same 0x440 (make eucheck: source)
    UnkEffectEntry_80087A74 entries[17];    // R36: declared, unused
    s32                     done;

    done = func_8008EEBC( ctx, unit, obj );
    if ( done ) {               // retail tests 0 before the switch (US and EU)
        switch ( done ) {
        case 1:
            Gfx_ResetViewTurn( &obj->unk_0 );
            func_8006DCA0( ctx, unit->unk_1D0, 0, 0 );
            unit->unk_18D = 0;
            unit->unk_18E = 0;
            break;
        case 2:
            unit->unk_18D = 0;
            unit->unk_18E = 4;
            break;
        }
    }
}

/*
================
func_80087520

Step 0: func_8007D660 effect 2 for the acting unit, both handlers of ctx->unk_7024 to 1; 1: once
D_80104C88 clears, state bit 9 and sound 0x44; 2: the model shrinks by a tenth a frame in x and
z, turns and rises until both are below 0x80, then func_8006F600 ends it
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_80087520( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
        func_8007D660( 2, ctx->unk_2C, ctx->unk_30, 0, 0, 0, 0 );
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
        break;
    case 1:
        if ( D_80104C88.unk_0 == 0 ) {
            unit->unk_18D++;
            func_80070600( unit, unit->unk_1D, 9 );
            func_800641E0( 0x44 );
        }
        break;
    case 2:
        obj->unk_0.scale.vx = obj->unk_0.scale.vx * 9 / 10;
        if ( obj->unk_0.scale.vx < 0 ) {
            obj->unk_0.scale.vx = 0;
        }
        obj->unk_0.scale.vz = obj->unk_0.scale.vz * 9 / 10;
        if ( obj->unk_0.scale.vz < 0 ) {
            obj->unk_0.scale.vz = 0;
        }
        obj->unk_0.rot.vy += 0x180;
        unit->unk_194.unk_2C.vy -= 0x600;
        if ( obj->unk_0.scale.vx < 0x80 && obj->unk_0.scale.vz < 0x80 ) {
            obj->unk_A54 = 0;
            func_8006F600( ctx->unk_2C, ctx->unk_30 );
            unit->unk_18D = 0;
            unit->unk_18E = 0;
        }
        break;
    }
}

/*
================
func_800876C4

First step: func_8006DCA0 and func_8007D660 effect 0x29 for the acting unit, both handlers of
ctx->unk_7024 to 1; then waits for D_80104C88 to clear
================
*/
// R36: falls off the end, as retail (a handler: the s32 of its table's type)
s32 func_800876C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        unit->unk_18D++;
        func_8006DCA0( ctx, unit->unk_1D0, -1, 8 );
        // RULE-EXCEPTION: R25, a seventh argument the callee does not read (6C9EC.h)
        func_8007D660( 0x29, ctx->unk_2C, ctx->unk_30, 0, 0, 0, 0 );
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
    } else if ( D_80104C88.unk_0 == 0 ) {
        unit->unk_18D = 0;
        unit->unk_18E = 0;
    }
}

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
