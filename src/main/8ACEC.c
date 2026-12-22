// 8ACEC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

/*
================
Btl_JackSurvival

Handler 4 of Btl_JackAutoTurn/Btl_JackAutoCmd
================
*/
s32 Btl_JackSurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( Btl_PickUnitByHp( ctx, &group, &slot, 0 )->def->level >= unit->chr->level + 3 ) {
        Btl_JackBalanced( ctx, unit, member, which, 1 );
        return 1;
    }
    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_JackReserve

Handler 5 of Btl_JackAutoTurn/Btl_JackAutoCmd
================
*/
s32 Btl_JackReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !Btl_PickWeakUnit( ctx, &group, &slot, unit->attackElements ) ) {
        Btl_PickUnitByHp( ctx, &group, &slot, 0 );
    }
    Btl_SetAttackCmd( ctx, member, which, group, slot );
    return 1;
}

/*
================
Btl_JackAutoTurn
================
*/
void Btl_JackAutoTurn( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 member = 1;
    s32 which = 0;

    if ( Btl_JackAutoDefend( ctx, unit, member, which, 1 ) ) {
        return;
    }
    if ( !Btl_JackAutoRecover( ctx, unit, member, which, 0 ) ) {
        switch ( unit->chr->autoBattle ) {
        case 1:
            Btl_JackAllOut( ctx, unit, member, which, 0 );
            break;
        case 2:
            Btl_JackBalanced( ctx, unit, member, which, 0 );
            break;
        case 3:
            Btl_JackDefense( ctx, unit, member, which, 0 );
            break;
        case 4:
            Btl_JackSurvival( ctx, unit, member, which, 0 );
            break;
        case 5:
            Btl_JackReserve( ctx, unit, member, which, 0 );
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
Btl_JackAutoCmd
================
*/
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == 2 || unit->force == 1 || unit->step == 3 ) {
        return;
    }
    member = 1;
    which = 0;
    plan = unit->chr->autoBattle - 1;
    if ( Btl_JackAutoRecover( ctx, unit, member, which, 1 ) ) {
        return;
    }
    switch ( plan ) {
    case 0:
        Btl_JackAllOut( ctx, unit, member, which, 1 );
        break;
    case 1:
        Btl_JackBalanced( ctx, unit, member, which, 1 );
        break;
    case 2:
        Btl_JackDefense( ctx, unit, member, which, 1 );
        break;
    case 3:
        Btl_JackSurvival( ctx, unit, member, which, 1 );
        break;
    case 4:
        Btl_JackReserve( ctx, unit, member, which, 1 );
        break;
    }
}
