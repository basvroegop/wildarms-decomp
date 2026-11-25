// 712B4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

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
void func_80081F84( UnkVec_8006C250 *out, UnkVec_8006C250 *base, s16 angle, u8 kind, s32 turn,
                    s32 scale )
{
    s32 len;
    s32 dir;

    len = func_80071B7C( kind ) / 256;
    dir = turn + angle;
    out->unk_0 = -( rsin( dir ) * len / 4096 * scale );
    out->unk_8 = -( rcos( dir ) * len / 4096 * scale );
    out->unk_0 = base->unk_0 + out->unk_0;
    out->unk_8 = base->unk_8 + out->unk_8;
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

Runs func_8006D880 when obj->unk_A4F is 4 and func_8006F804 agrees, and starts the next step
================
*/
s32 func_800820D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( obj->unk_A4F == 4 && func_8006F804( ctx, ctx->unk_2C, ctx->unk_30 ) ) {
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

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EADC);

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB00);

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB24);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800829C4);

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
        func_80026798( obj );
        func_80026770( obj, 0, 0x800, 0 );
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

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_800833C8);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80083580);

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

INCLUDE_RODATA("asm/main/nonmatchings/712B4", D_8001EB3C);

INCLUDE_ASM("asm/main/nonmatchings/712B4", func_80084DD4);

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
        unit->unk_194.unk_1C.unk_4 = 0;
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
