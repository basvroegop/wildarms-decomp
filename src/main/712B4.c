// 712B4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

s8  D_800D2878 = -1;                  /* -1: none */

s32 *D_800D2AA4;                    /* .sbss: this unit reaches them through $gp */
s32 D_800D2A9C;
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
        unit = &ctx->unk_64[group].unk_1C[slot];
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
void func_80081F84( VECTOR *out, VECTOR *base, s16 angle, u8 kind, s32 turn,
                    s32 scale )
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

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_8008225C);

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
    target = &ctx->unk_64[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];
    switch ( unit->unk_18D ) {
    case 0:
        if ( func_8007BD28( ctx ) ) {
            break;
        }
        unit->unk_18D++;
        if ( unit->unk_4->unk_24[0] < 0 ) {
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
func_80026798, func_80026770, func_8006D880 and the next step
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
        func_80026798( &obj->unk_0 );
        func_80026770( &obj->unk_0, 0, 0x800, 0 );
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

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083078);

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
        group = &ctx->unk_64[unit->unk_12C];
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
        group = &ctx->unk_64[unit->unk_12C];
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

    group = &ctx->unk_64[unit->unk_12C];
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
        func_80026770( &obj->unk_0, 0, 0x200, 0 );
        unit->unk_194.unk_0 = 4;
        unit->unk_194.unk_4 = 4;
        func_800808A8( unit, 7 );
    } else {
        func_8006C250( &unit->unk_194 );
        if ( ctx->unk_64[unit->unk_12C].unk_1C[unit->unk_12E].unk_18E == 4 ) {
            unit->unk_154 = -1;
            func_8007DDBC( 6, ctx->unk_2C, ctx->unk_30 );
            unit->unk_194.unk_2C = unit->unk_194.unk_C;
            func_80026770( &obj->unk_0, 0, -0x200, 0 );
            unit->unk_18E = 9;
            unit->unk_18D = 0;
            unit->unk_100 &= ~0x20;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083874);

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
        r = ctx->unk_50 != 0 ? rand() % ctx->unk_50 : 0;
        group = ctx->unk_54[r];
    } else {
        group = cmd->unk_4;
    }
    if ( cmd->unk_6 < 0 ) {
        r = ctx->unk_64[group].unk_A != 0 ? rand() % ctx->unk_64[group].unk_A : 0;
        slot = ctx->unk_64[group].unk_C[r];
    } else {
        slot = cmd->unk_6;
    }
    cmd->unk_4 = group;
    cmd->unk_6 = slot;
}

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB30);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083C74);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_8008457C);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800846F4);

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

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80084A88);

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
        ctx->unk_7108 = 1;
        ctx->unk_710A = 1;
        D_80134268.unk_1 = D_800D2878;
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
