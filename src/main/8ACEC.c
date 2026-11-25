// 8ACEC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

/*
================
func_8009B90C

Handler 4 of func_8009BA8C/func_8009BBFC
================
*/
s32 func_8009B90C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( func_80071C48( ctx, &group, &slot, 0 )->unk_8->unk_58 >= unit->unk_4->unk_2 + 3 ) {
        func_8009B500( ctx, unit, arg2, arg3, 1 );
        return 1;
    }
    if ( !func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
        func_80071C48( ctx, &group, &slot, 0 );
    }
    func_80072AF0( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009B9F8

Handler 5 of func_8009BA8C/func_8009BBFC
================
*/
s32 func_8009B9F8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
        func_80071C48( ctx, &group, &slot, 0 );
    }
    func_80072AF0( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009BA8C
================
*/
void func_8009BA8C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 var2 = 1;
    s32 var3 = 0;

    if ( func_8009A8E8( ctx, unit, var2, var3, 1 ) ) {
        return;
    }
    if ( !func_8009AA2C( ctx, unit, var2, var3, 0 ) ) {
        switch ( unit->unk_4->unk_2E ) {
        case 1:
            func_8009AF2C( ctx, unit, var2, var3, 0 );
            break;
        case 2:
            func_8009B500( ctx, unit, var2, var3, 0 );
            break;
        case 3:
            func_8009B868( ctx, unit, var2, var3, 0 );
            break;
        case 4:
            func_8009B90C( ctx, unit, var2, var3, 0 );
            break;
        case 5:
            func_8009B9F8( ctx, unit, var2, var3, 0 );
            break;
        }
    }
    if ( unit->unk_F9 != 1 && unit->unk_F9 != 3 ) {
        unit->unk_110[0].unk_0 = 0;
        unit->unk_FB = 0;
        unit->unk_F9 = 0;
    }
}

/*
================
func_8009BBFC
================
*/
void func_8009BBFC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 kind;
    s32 var2;
    s32 var3;

    if ( unit->unk_128->unk_0 == 2 || unit->unk_F9 == 1 || unit->unk_18D == 3 ) {
        return;
    }
    var2 = 1;
    var3 = 0;
    kind = unit->unk_4->unk_2E - 1;
    if ( func_8009AA2C( ctx, unit, var2, var3, 1 ) ) {
        return;
    }
    switch ( kind ) {
    case 0:
        func_8009AF2C( ctx, unit, var2, var3, 1 );
        break;
    case 1:
        func_8009B500( ctx, unit, var2, var3, 1 );
        break;
    case 2:
        func_8009B868( ctx, unit, var2, var3, 1 );
        break;
    case 3:
        func_8009B90C( ctx, unit, var2, var3, 1 );
        break;
    case 4:
        func_8009B9F8( ctx, unit, var2, var3, 1 );
        break;
    }
}
