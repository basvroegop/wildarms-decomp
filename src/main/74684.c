// 74684.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085324);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_8008560C);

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085C4C);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085EA8);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_800861F4);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80086328);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80086408);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80086620);

INCLUDE_RODATA("asm/main/nonmatchings/74684", D_8001EC08);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80086880);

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_800877E8);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087A74);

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087DE8);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087ED0);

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_800880A4);
