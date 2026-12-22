// 7D52C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/*
================
func_8008E14C
================
*/
s32 func_8008E14C( btlObj_t *obj, btlUnit_t *unit )
{
    u8 *table = Btl_GetMonsterAnimFrames( unit );
    s32 ret = 0;

    if ( obj->anim.frame == table[func_80081BA0( unit )] || ( obj->anim.flags & 0x1 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_8008E1CC
================
*/
s32 func_8008E1CC( btlObj_t *obj, btlUnit_t *unit )
{
    u8 *table = Btl_GetMonsterAnimFrames( unit );
    s32 ret = 0;

    if ( obj->anim.frame == table[func_80081BA0( unit )] || obj->anim.frame == 0
         || ( obj->anim.flags & 0x1 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_8008E25C

Steps unit->unk_18D through the states of one command, by the kind Btl_GetMonsterCmdMoveKind returns
================
*/
s32 func_8008E25C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                   btlActFn_t act, btlActFn_t actAll, btlSlotFn_t slotFn,
                   s32 flags )
{
    VECTOR pos;
    u8 *table;
    btlUnit_t *target;
    btlCmd_t *cmd;
    s32 ret;
    s32 busy;
    s32 i;
    s32 start;
    s32 end;
    s32 group;
    s32 j;
    s32 slot;

    table = Btl_GetMonsterAnimFrames( unit );
    ret = 0;
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];

    switch ( Btl_GetMonsterCmdMoveKind( unit ) ) {
    case 0:
        switch ( unit->step ) {
        case 0:
            if ( !Btl_IsCameraMoving( ctx ) ) {
                unit->step++;
                Btl_PlayAnim( ctx, unit->objId, Btl_GetMonsterAnim( unit ), 4 );
            }
            break;
        case 1:
            if ( Btl_IsAnimAt( obj, table[0] ) ) {
                unit->step++;
                if ( unit->def->unk_87 & 0x80 ) {
                    unit->move.frames = ( table[2] - table[0] ) * 3 / 2;
                    unit->move.left = unit->move.frames;
                } else {
                    unit->move.frames = table[2] - table[0];
                    unit->move.left = unit->move.frames;
                }
                if ( !( unit->flags & 0x2 ) ) {
                    Btl_CamFollowUnit( ctx, unit );
                    Btl_CamEyeToward( ctx, &unit->move.to, 0x20 );
                }
                Snd_Play( 0x16 );
            }
            break;
        case 2:
            Btl_StepMove( &unit->move );
            if ( Btl_IsAnimAt( obj, table[1] ) ) {
                unit->step++;
                if ( !( unit->flags & 0x2 ) ) {
                    if ( act != NULL ) {
                        act( ctx, unit, target );
                    } else {
                        unit->step += 2;
                    }
                    Snd_Play( 0x20 );
                }
            }
            break;
        case 3:
            Btl_StepMove( &unit->move );
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
                if ( actAll != NULL ) {
                    actAll( ctx, unit, target );
                } else {
                    unit->step++;
                }
            }
            break;
        case 4:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
            }
            break;
        case 5:
            if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_UseEnemySkill( ctx );
            unit->step++;
            break;
        case 6:
            if ( !Btl_StepMove( &unit->move ) ) {
                unit->step++;
                Btl_StopCamera( ctx, 2 );
            }
            break;
        case 7:
            if ( obj->anim.flags & 0x1 ) {
                unit->step++;
                if ( unit->cmd->targetGroup == GROUP_PARTY && Btl_TestBit( ctx->states.bits, BST_AWAKEN )
                     && Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                    unit->step++;
                    func_8008C35C( ctx );
                }
            }
            break;
        case 8:
            if ( D_80104C88.unk_0 == 0 ) {
                ret = 2;
            }
            break;
        case 9:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                func_8008C3B0( ctx );
                ret = 2;
            }
            break;
        }
        break;

    case 1:
    case 2:
        switch ( unit->step ) {
        case 0:
            if ( !Btl_IsCameraMoving( ctx ) ) {
                unit->step++;
                Btl_PlayAnim( ctx, unit->objId, Btl_GetMonsterAnim( unit ), 4 );
            }
            break;
        case 1:
            if ( Btl_IsAnimAt( obj, table[0] ) ) {
                unit->step++;
                unit->move.frames = table[1] - table[0];
                unit->move.left = unit->move.frames;
                if ( !( unit->flags & 0x2 ) ) {
                    Btl_CamFollowUnit( ctx, unit );
                    Btl_CamEyeToward( ctx, &unit->move.to, 0x20 );
                }
            }
            break;
        case 2:
            Btl_StepMove( &unit->move );
            if ( Btl_GetMonsterCmdMoveKind( unit ) == 1 ) {
                busy = unit->move.left > unit->move.frames / 2;
            } else {
                busy = unit->move.left > unit->move.frames / 5;
            }
            if ( !busy ) {
                unit->step++;
                pos = unit->move.to;
                pos.vy = -0x3200;
                Btl_CamLookAt( ctx, &pos, 0x20, 1 );
            }
            break;
        case 3:
            if ( Btl_IsAnimAt( obj, table[unit->step - 1] ) ) {
                unit->step++;
                if ( act != NULL ) {
                    act( ctx, unit, target );
                } else {
                    unit->step += 2;
                }
            }
            break;
        case 4:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
                if ( actAll != NULL ) {
                    actAll( ctx, unit, target );
                } else {
                    unit->step++;
                }
            }
            break;
        case 5:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
            }
            break;
        case 6:
            if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_UseEnemySkill( ctx );
            unit->step++;
            break;
        case 7:
            if ( obj->anim.flags & 0x1 ) {
                unit->step++;
                Btl_StopCamera( ctx, 2 );
                if ( unit->cmd->targetGroup == GROUP_PARTY && Btl_TestBit( ctx->states.bits, BST_AWAKEN )
                     && Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                    unit->step++;
                    func_8008C35C( ctx );
                }
            }
            break;
        case 8:
            if ( D_80104C88.unk_0 == 0 ) {
                ret = 2;
            }
            break;
        case 9:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                func_8008C3B0( ctx );
                ret = 2;
            }
            break;
        }
        break;

    case 3:
        switch ( unit->step ) {
        case 0:
            if ( !Btl_IsCameraMoving( ctx ) ) {
                unit->step++;
                Btl_PlayAnim( ctx, unit->objId, Btl_GetMonsterAnim( unit ), 4 );
            }
            break;
        case 1:
            if ( func_8008E14C( obj, unit ) ) {
                unit->step++;
                if ( flags & 0x1 ) {
                    Btl_SetAnimDone( ctx, unit->objId, 1 );
                }
                cmd = unit->cmd;
                if ( cmd->targetSlot < 0 && !( flags & 0x2 ) ) {
                    start = cmd->targetGroup;
                    end = start + 1;
                    if ( start < 0 ) {
                        end = ctx->groups.count;
                        start = 0;
                    }
                    for ( i = start; i < end; i++ ) {
                        group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                             : unit->cmd->targetGroup;
                        for ( j = 0; j < ctx->groups.group[group].count; j++ ) {
                            slot = ctx->groups.group[group].ids[j];
                            target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                            if ( target->hp != 0 && act != NULL ) {
                                act( ctx, unit, target );
                            }
                        }
                    }
                } else if ( act != NULL ) {
                    act( ctx, unit, target );
                }
            }
            break;
        case 2:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
                if ( flags & 0x1 ) {
                    Btl_SetAnimDone( ctx, unit->objId, 0 );
                }
                cmd = unit->cmd;
                if ( cmd->targetSlot < 0 ) {
                    start = cmd->targetGroup;
                    end = start + 1;
                    if ( start < 0 ) {
                        end = ctx->groups.count;
                        start = 0;
                    }
                    for ( i = start; i < end; i++ ) {
                        group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                             : unit->cmd->targetGroup;
                        for ( j = 0; j < ctx->groups.group[group].count; j++ ) {
                            slot = ctx->groups.group[group].ids[j];
                            target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                            if ( target->hp != 0 && actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                        }
                    }
                } else if ( actAll != NULL ) {
                    actAll( ctx, unit, target );
                }
                if ( actAll == NULL ) {
                    unit->step++;
                }
            }
            break;
        case 3:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                unit->step++;
            }
            break;
        case 4:
            if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_UseEnemySkill( ctx );
            unit->step++;
            break;
        case 5:
            if ( obj->anim.flags & 0x1 ) {
                unit->step++;
                Btl_StopCamera( ctx, 2 );
                if ( unit->cmd->targetGroup == GROUP_PARTY
                     && Btl_TestBit( ctx->states.bits, BST_AWAKEN ) ) {
                    for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
                        // RULE-EXCEPTION: R30, retail keeps this slot index in $s0, the register
                        // of the inner counter j; a separate local lands in a scratch register
                        j = ctx->groups.group[GROUP_PARTY].ids[i];
                        target = &ctx->groups.group[GROUP_PARTY].unit[j];
                        if ( Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                            func_8008C35C( ctx );
                            unit->step++;
                            break;
                        }
                    }
                }
            }
            break;
        case 6:
            if ( D_80104C88.unk_0 == 0 ) {
                ret = 1;
            }
            break;
        case 7:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                func_8008C3B0( ctx );
                ret = 1;
            }
            break;
        }
        break;
    }
    return ret;
}

/*
================
func_8008EE10
================
*/
s32 func_8008EE10( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    UnkEntry_800C9A64 *entry = &D_800C9A64[*enemySkillNames[unit->cmd->action]];

    return func_8008E25C( ctx, unit, obj, entry->unk_0, entry->unk_4, entry->unk_8, entry->unk_C );
}

/*
================
func_8008EE90
================
*/
s32 func_8008EE90( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return func_8008E25C( ctx, unit, obj, NULL, NULL, NULL, 0 );
}

/*
================
func_8008EEBC
================
*/
s32 func_8008EEBC( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        Snd_Play( 0x180000 );
    }
    return D_800C9C74[unit->cmd->action]( ctx, unit, obj );
}

/*
================
func_8008EF38
================
*/
s32 func_8008EF38( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C290( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C290( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F070
================
*/
s32 func_8008F070( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C2B4( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C2B4( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F1A8
================
*/
s32 func_8008F1A8( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C2D8( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C2D8( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F2E0
================
*/
s32 func_8008F2E0( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C2FC( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C2FC( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F418
================
*/
s32 func_8008F418( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C474( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C474( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F550
================
*/
s32 func_8008F550( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C494( ctx, &ctx->party->unit[partyList.ids[i]] );
            }
        } else {
            func_8017C494( ctx, &ctx->party->unit[unit->cmd->targetSlot] );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F688
================
*/
s32 func_8008F688( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( all ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C5FC( ctx, &ctx->party->unit[partyList.ids[i]],
                               unit->cmd->action );
            }
        } else {
            func_8017C5FC( ctx, &ctx->party->unit[unit->cmd->targetSlot],
                           unit->cmd->action );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F7D4
================
*/
s32 func_8008F7D4( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( unit->cmd->targetSlot == -1 ) {
            for ( i = 0; i < partySize; i++ ) {
                func_8017C628( ctx, &ctx->party->unit[partyList.ids[i]],
                               unit->cmd->action );
            }
        } else {
            func_8017C628( ctx, &ctx->party->unit[unit->cmd->targetSlot],
                           unit->cmd->action );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F924
================
*/
s32 func_8008F924( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all )
{
    s32 done = 0;

    switch ( unit->step ) {
    case 0:
        unit->step++;
        func_8017C654( ctx,
                       &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot] );
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            done = 1;
        }
        break;
    }
    return done;
}
