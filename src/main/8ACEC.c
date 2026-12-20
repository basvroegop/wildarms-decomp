// 8ACEC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

/*
================
func_8009B90C

Handler 4 of func_8009BA8C/func_8009BBFC
================
*/
s32 func_8009B90C( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( Btl_PickUnitByHp( ctx, &group, &slot, 0 )->def->level >= unit->chr->level + 3 ) {
        func_8009B500( ctx, unit, arg2, arg3, 1 );
        return 1;
    }
    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009B9F8

Handler 5 of func_8009BA8C/func_8009BBFC
================
*/
s32 func_8009B9F8( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009BA8C
================
*/
void func_8009BA8C( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 var2 = 1;
    s32 var3 = 0;

    if ( func_8009A8E8( ctx, unit, var2, var3, 1 ) ) {
        return;
    }
    if ( !func_8009AA2C( ctx, unit, var2, var3, 0 ) ) {
        switch ( unit->chr->autoBattle ) {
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
    if ( unit->force != 1 && unit->force != 3 ) {
        unit->cmds[0].kind = 0;
        unit->forceCost = 0;
        unit->force = 0;
    }
}

/*
================
func_8009BBFC
================
*/
void func_8009BBFC( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 kind;
    s32 var2;
    s32 var3;

    if ( unit->cmd->kind == 2 || unit->force == 1 || unit->step == 3 ) {
        return;
    }
    var2 = 1;
    var3 = 0;
    kind = unit->chr->autoBattle - 1;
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
