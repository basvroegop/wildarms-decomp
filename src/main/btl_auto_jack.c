// btl_auto_jack.c -- the rest of Jack's Auto Battle (btl_auto.c has the start): his last two plans
// and his pickers (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x8ACEC of WILDARMS.EXE, formerly 8ACEC.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

/* ===== Jack's Auto Battle ===== */

/*
================
Btl_JackSurvival

"Survival": Btl_JackBalanced when the monster Btl_PickUnitByHp picks is 3 levels above Jack;
else an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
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

"Reserve": an attack on a unit weak to his attackElements (Btl_PickWeakUnit), or on the one
Btl_PickUnitByHp picks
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

Jack's early pick at the start of his turn (btl_auto's Btl_AutoTurn): Btl_JackAutoDefend, else
Btl_JackAutoRecover or the handler of his plan (autoBattle: 1 "All Out" .. 5 "Reserve"); the
pick is cleared again unless it set Accelerator or Sonic Vision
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
    if ( unit->force != FORCE_ACCELERATOR && unit->force != FORCE_SONIC_VISION ) {
        unit->cmds[0].kind = 0;
        unit->forceCost = 0;
        unit->force = 0;
    }
}

/*
================
Btl_JackAutoCmd

Jack's command on Auto Battle (btl_auto's Btl_PickAutoCmd): none while he defends, uses Accelerator
or is in step 3; else Btl_JackAutoRecover, then the handler of his plan (autoBattle - 1:
Btl_JackAllOut .. Btl_JackReserve)
================
*/
void Btl_JackAutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 plan;
    s32 member;
    s32 which;

    if ( unit->cmd->kind == CMD_DEFEND || unit->force == FORCE_ACCELERATOR || unit->step == 3 ) {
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
