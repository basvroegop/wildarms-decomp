// 74684.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include "main/712B4.h"     // not in main.h yet (shared-headers lane)
#include "main/74684.h"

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085314);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085324);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_8008560C);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80085B98);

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

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087DA8);

INCLUDE_ASM("asm/main/nonmatchings/74684", func_80087DC8);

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
