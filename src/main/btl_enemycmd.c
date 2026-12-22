// btl_enemycmd.c -- the battle commands of the monsters' skills (invented names, R7;
// reports/units.md section 5)
// Starts at file offset 0x7D52C of WILDARMS.EXE; split in lane 138, which cut the start of
// btl_itemcmd.c from the end of this file (formerly 7D52C.c). The cut is a group boundary, see
// reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

/* ===== The monsters' skills ===== */

/*
================
Btl_IsMonsterAtHitFrame

Whether the monster's animation is at its hit frame (Btl_GetMonsterHitIndex in the list of
Btl_GetMonsterAnimFrames) or done (invented name, R7)
================
*/
s32 Btl_IsMonsterAtHitFrame( btlObj_t *obj, btlUnit_t *unit )
{
    u8 *table = Btl_GetMonsterAnimFrames( unit );
    s32 ret = 0;

    if ( obj->anim.frame == table[Btl_GetMonsterHitIndex( unit )] || ( obj->anim.flags & 0x1 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_8008E1CC

As Btl_IsMonsterAtHitFrame, and at frame 0 as well. No caller
================
*/
s32 func_8008E1CC( btlObj_t *obj, btlUnit_t *unit )
{
    u8 *table = Btl_GetMonsterAnimFrames( unit );
    s32 ret = 0;

    if ( obj->anim.frame == table[Btl_GetMonsterHitIndex( unit )] || obj->anim.frame == 0
         || ( obj->anim.flags & 0x1 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
Btl_RunEnemySkill

The driver of a monster's skill (invented name, R7): steps the unit through its animation
(Btl_GetMonsterAnim) by how it moves for the command (Btl_GetMonsterCmdMoveKind). 0 moves to the
target from frame table[0] to table[2] and acts at table[1]; 1 and 2 move from table[0] to
table[1], the camera looking up (1 from half of the move on, 2 for its last fifth), and act at
table[2]; 3 stays and acts at the hit frame, on every live unit of the target's group (or
groups) when the command has no slot. Acting runs act, once its effects are done actAll, then
slotFn on the target's group and slot and the skill itself (Btl_UseEnemySkill); a NULL one is
left out. flags are ESKF_*. Under BST_AWAKEN a party hit to sleep wakes up (Btl_StartAwaken,
Btl_WakeParty). Returns 0 until done, then 2 when the unit has left its place (UNITH_RETURN),
1 when it has not
================
*/
s32 Btl_RunEnemySkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                       btlActFn_t act, btlActFn_t actAll, btlSlotFn_t slotFn, s32 flags )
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
                if ( unit->def->traits & MONT_WALKS ) {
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
                if ( unit->cmd->targetGroup == GROUP_PARTY && Btl_TestBit( ctx->states.bits,
                                                                           BST_AWAKEN )
                     && Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                    unit->step++;
                    Btl_StartAwaken( ctx );
                }
            }
            break;
        case 8:
            if ( btlMsgBox.state == 0 ) {
                ret = 2;
            }
            break;
        case 9:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_WakeParty( ctx );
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
                if ( unit->cmd->targetGroup == GROUP_PARTY && Btl_TestBit( ctx->states.bits,
                                                                           BST_AWAKEN )
                     && Btl_TestBit( target->stateBits, UST_SLEEP ) ) {
                    unit->step++;
                    Btl_StartAwaken( ctx );
                }
            }
            break;
        case 8:
            if ( btlMsgBox.state == 0 ) {
                ret = 2;
            }
            break;
        case 9:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_WakeParty( ctx );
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
            if ( Btl_IsMonsterAtHitFrame( obj, unit ) ) {
                unit->step++;
                if ( flags & ESKF_HOLD_ANIM ) {
                    Btl_SetAnimDone( ctx, unit->objId, 1 );
                }
                cmd = unit->cmd;
                if ( cmd->targetSlot < 0 && !( flags & ESKF_ACT_ONCE ) ) {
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
                if ( flags & ESKF_HOLD_ANIM ) {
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
                            Btl_StartAwaken( ctx );
                            unit->step++;
                            break;
                        }
                    }
                }
            }
            break;
        case 6:
            if ( btlMsgBox.state == 0 ) {
                ret = 1;
            }
            break;
        case 7:
            if ( btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_WakeParty( ctx );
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
Btl_EnemySkillCmdByKind

The command of most skills (enemySkillCmds; invented name, R7): Btl_RunEnemySkill with the
callbacks of the skill's kind, the first byte of its entry in enemySkillNames
================
*/
s32 Btl_EnemySkillCmdByKind( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    enemySkillKind_t *kind = &enemySkillKinds[*enemySkillNames[unit->cmd->action]];

    return Btl_RunEnemySkill( ctx, unit, obj, kind->act, kind->actAll, kind->slotFn, kind->flags );
}

/*
================
Btl_EnemySkillCmdNoEffect

The command of the skills without an effect of their own (enemySkillCmds; invented name, R7):
" is watching.", "Guard!", "'s magic power surges!", "Unbalance Zone!", "Come and get me!",
"Bustis!" and the "Unregistered." ones
================
*/
s32 Btl_EnemySkillCmdNoEffect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunEnemySkill( ctx, unit, obj, NULL, NULL, NULL, 0 );
}

/*
================
Btl_RunEnemySkillCmd

Runs the monster's skill or spell for its UNITH_RUN_SKILL (invented name, R7): the
enemySkillCmds handler of the command's id. The first step lets the held XA sound go
(Btl_CueSkillSound)
================
*/
s32 Btl_RunEnemySkillCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        Snd_Play( SND_XA | SND_HOLD );
    }
    return enemySkillCmds[unit->cmd->action]( ctx, unit, obj );
}
