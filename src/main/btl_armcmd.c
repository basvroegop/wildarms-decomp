// btl_armcmd.c -- the battle commands of Rudy's ARMs (armCmds): aiming, the drivers
// Starts at file offset 0x78788 of WILDARMS.EXE; split from btl_spellcmd.c (formerly 7762C.c) in
// lane 138. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>

s32 armHoldFrames = 0;
s32 aimPitch = 0;
s32 bazookaFrames[2] = { 20, 8 };

/* ===== Rudy's ARM commands (armCmds) ===== */

/*
================
Btl_AimAtTarget

Aims the unit's ARM at its command's target, held in way kind (armMuzzles): aimPitch gets the pitch
in eighths (0..7), muzzlePos the muzzle's offset from the unit (x, z turned to the target's
direction, y << 8; invented name, R7)
================
*/
void Btl_AimAtTarget( btlCtx_t *ctx, btlUnit_t *unit, s32 kind )
{
    armMuzzle_t     *ofs;
    VECTOR pos;
    VECTOR aim;
    s32             pitch;
    s32             yaw;
    s32             turn;
    s32             x;
    s32             y;
    s32             z;
    s32             dist;

    ofs = &armMuzzles[kind];
    pos = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &pos, Btl_GetUnitOffset( unit ) );
    pos.vy += ofs->y;
    Btl_GetTargetPos( ctx, unit, unit->cmd->targetGroup, unit->cmd->targetSlot, &aim );
    pitch = ratan2( pos.vy / 256 - aim.vy / 256, ABS( aim.vz / 256 - pos.vz / 256 ) );
    yaw = ratan2( pos.vx / 256 - aim.vx / 256, pos.vz / 256 - aim.vz / 256 ) + 0x800;
    if ( pitch < 0 ) {
        aimPitch = 0;
    } else if ( pitch >= 0x220 ) {
        aimPitch = 7;
    } else {
        aimPitch = pitch / 68;
    }
    x = ofs->x;
    y = ofs->y - rsin( pitch ) * ofs->radius / 4096;
    z = ofs->z + ( rcos( pitch ) * ofs->radius / 4096 - ofs->radius );
    turn = ratan2( -x, -z ) + 0x800;
    dist = csqrt( ( x * x + z * z ) << 12 ) / 4096 << 8;
    muzzlePos.vx = rsin( yaw + turn ) * dist / 4096;
    muzzlePos.vy = y << 8;
    muzzlePos.vz = rcos( yaw + turn ) * dist / 4096;
}

/*
================
Btl_ArmShot

armCmds driver of "Hand Cann.", "Prism Ray" and "Phaser" (invented name, R7): a shot. Aims
(Btl_AimAtTarget, offset 1 with flag 0x800) and starts animation 9 (10), then at the pitch's
frame of armFireFrames runs act on the target and act2 on it (flag 0x200: on its group), keeping
the record's bit 0x1 of anim.flags for flags & 0xFF frames; after the frame counter, the end
and act3; returns 1 once the bit and the counter are done
================
*/
s32 Btl_ArmShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                 btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    u8                  *frames;
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 ret;
    s32                 i;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = armFireFrames[0];
    } else {
        frames = armFireFrames[1];
    }
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( !( flags & 0x800 ) ) {
            Btl_AimAtTarget( ctx, unit, 0 );
            Btl_PlayAnim( ctx, unit->objId, 9, 4 );
        } else {
            Btl_AimAtTarget( ctx, unit, 1 );
            Btl_PlayAnim( ctx, unit->objId, 10, 4 );
        }
        Btl_CamCloseIn( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->anim.frame == frames[aimPitch] + 1 ) {
            unit->step++;
            obj->anim.flags |= 0x1;
            if ( ( flags & 0xFF ) == 0 ) {
                armHoldFrames = -1;
            } else {
                armHoldFrames = flags & 0xFF;
            }
            Snd_Play( SND_XA | SND_HOLD );
            if ( act != NULL ) {
                act( ctx, unit, target, 0 );
            }
            if ( act2 != NULL ) {
                if ( flags & 0x200 ) {
                    group = &ctx->groups.group[unit->cmd->targetGroup];
                    for ( i = 0; i < group->count; i++ ) {
                        target = &group->unit[group->ids[i]];
                        act2( ctx, unit, target, 0 );
                    }
                } else {
                    act2( ctx, unit, target, 0 );
                }
            }
        }
        break;
    case 2:
        if ( armHoldFrames > 0 && --armHoldFrames == 0 ) {
            obj->anim.flags &= ~0x1;
        }
        if ( btlEffectsLeft <= 0 ) {
            unit->step++;
            btlEffectsLeft = 0;
            obj->anim.flags &= ~0x1;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_FireArm( ctx, -1, 1 );
            Btl_UseArmBullet( ctx );
            if ( target->hitAmount != -1 && act3 != NULL ) {
                act3( ctx, unit, target, 0 );
            }
        }
        break;
    case 3:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ReturnFieldColor( ctx, 8 );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ArmRocket

armCmds driver of "Rocket L." (invented name, R7): Btl_ArmShot's shot with six hits. With flag
0x200 act2 hits every unit of the target's group once and the rest of the six at random ones,
counted per unit in armHits, which Btl_FireArm gets at the end
================
*/
s32 Btl_ArmRocket( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                   btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    u8                  *frames;
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 ret;
    s32                 i;
    s32                 k;

    ret = 0;
    if ( !( flags & 0x800 ) ) {
        frames = armFireFrames[0];
    } else {
        frames = armFireFrames[1];
    }
    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( !( flags & 0x800 ) ) {
            Btl_AimAtTarget( ctx, unit, 0 );
            Btl_PlayAnim( ctx, unit->objId, 9, 4 );
        } else {
            Btl_AimAtTarget( ctx, unit, 1 );
            Btl_PlayAnim( ctx, unit->objId, 10, 4 );
        }
        Btl_CamCloseIn( ctx, unit, 0x40 );
        break;
    case 1:
        if ( obj->anim.frame == frames[aimPitch] + 1 ) {
            unit->step++;
            obj->anim.flags |= 0x1;
            if ( ( flags & 0xFF ) == 0 ) {
                armHoldFrames = -1;
            } else {
                armHoldFrames = flags & 0xFF;
            }
            Snd_Play( SND_XA | SND_HOLD );
            if ( act != NULL ) {
                act( ctx, unit, target, 0 );
            }
            if ( act2 != NULL ) {
                if ( flags & 0x200 ) {
                    group = &ctx->groups.group[unit->cmd->targetGroup];
                    for ( i = 0; i < group->count; i++ ) {
                        armHits[i] = 1;
                        act2( ctx, unit, &group->unit[group->ids[i]], i );
                    }
                    for ( ; i < 6; i++ ) {
                        k = rand() % group->count;
                        armHits[k]++;
                        act2( ctx, unit, &group->unit[group->ids[k]], i );
                    }
                } else {
                    act2( ctx, unit, target, 0 );
                }
            }
        }
        break;
    case 2:
        if ( armHoldFrames > 0 && --armHoldFrames == 0 ) {
            obj->anim.flags &= ~0x1;
        }
        if ( btlEffectsLeft <= 0 ) {
            unit->step++;
            btlEffectsLeft = 0;
            obj->anim.flags &= ~0x1;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            if ( flags & 0x200 ) {
                group = &ctx->groups.group[unit->cmd->targetGroup];
                for ( i = 0; i < group->count; i++ ) {
                    Btl_FireArm( ctx, group->ids[i], armHits[i] );
                }
            } else {
                Btl_FireArm( ctx, -1, 1 );
            }
            Btl_UseArmBullet( ctx );
            if ( target->hitAmount != -1 && act3 != NULL ) {
                act3( ctx, unit, target, 0 );
            }
        }
        break;
    case 3:
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ReturnFieldColor( ctx, 8 );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_ArmTwinOrbs

armCmds driver of "Twin Orbs" (invented name, R7): runs act2 once on the target (flag 0x200: on
every unit of its group), then waits for the frame counter and ends with Btl_HitTargetsStill
================
*/
s32 Btl_ArmTwinOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                     btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    btlGroup_t          *group;
    s32                 i;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( act2 != NULL ) {
            armHits[0] = 1;
            unit->step++;
            Snd_Play( SND_XA | SND_HOLD );
            Btl_CamCloseIn( ctx, unit, 0x40 );
            if ( flags & 0x200 ) {
                group = &ctx->groups.group[unit->cmd->targetGroup];
                for ( i = 0; i < group->count; i++ ) {
                    act2( ctx, unit, &group->unit[group->ids[i]], 0 );
                }
            } else {
                act2( ctx, unit, target, 0 );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Btl_FireArm( ctx, -1, armHits[0] );
            Btl_UseArmBullet( ctx );
            Btl_ReturnFieldColor( ctx, 8 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ArmBazooka

armCmds driver of "Bazooka" and "Arch Smash" (invented name, R7): starts the unit's animation,
then at frame bazookaFrames[0] of the record runs act2 on the target, then waits for the frame
counter and ends with Btl_HitTargetsStill (flag 0x2000) or Btl_HitTargets
================
*/
s32 Btl_ArmBazooka( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                    btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_PlayAnim( ctx, unit->objId, 12, 4 );
        Btl_CamCloseIn( ctx, unit, 0x40 );
        Snd_Play( SND_XA | SND_HOLD );
        break;
    case 1:
        if ( obj->anim.frame == bazookaFrames[0] ) {
            unit->step++;
            act2( ctx, unit, target, 0 );
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_FireArm( ctx, -1, 1 );
            Btl_UseArmBullet( ctx );
            Btl_ReturnFieldColor( ctx, 8 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_ArmWildBunch

armCmds driver of "Wild Bunch" (invented name, R7): once the battle is ready
(Btl_IsCameraMoving) moves the unit towards the target and starts its animation; at frame
wildBunchFrames[0] of the record starts the unit's move for the frames up to wildBunchFrames[1]
(half again) and cdef01's effect Btl_FxWildBunchStart; at frame [1] its Btl_FxWildBunch on the
target and Btl_FxWildBunchSpray; at frame [2] the move back home; then waits for the move and the
frame counter, ends with Btl_HitTargetsStill (flag 0x2000) or Btl_HitTargets, and returns 2 once
the record's animation is done
================
*/
s32 Btl_ArmWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                      btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( Btl_IsCameraMoving( ctx ) == 0 ) {
            unit->step++;
            Btl_ShortenMove( &unit->move, unit->radius + target->radius );
            Btl_PlayAnim( ctx, unit->objId, 11, 4 );
        }
        break;
    case 1:
        if ( obj->anim.frame == wildBunchFrames[0] ) {
            unit->step++;
            unit->move.left = unit->move.frames = ( wildBunchFrames[1]
                                                    - wildBunchFrames[0] ) * 3 / 2;
            unit->move.ease = 0xE0;
            Btl_CamCloseIn( ctx, unit, 0x40 );
            Btl_FxWildBunchStart( ctx, unit );
            Snd_Play( SND_XA | SND_HOLD );
        }
        break;
    case 2:
        Btl_EaseMove( &unit->move );
        if ( obj->anim.frame == wildBunchFrames[1] ) {
            unit->step++;
            Btl_FxWildBunch( ctx, unit, target );
            Btl_FxWildBunchSpray( ctx, unit );
        }
        break;
    case 3:
        if ( obj->anim.frame == wildBunchFrames[2] ) {
            unit->step++;
            Btl_SetMoveTo( &unit->move, &unit->home );
            unit->move.from = unit->move.pos;
            unit->move.left = unit->move.frames = ( wildBunchFrames[3]
                                                    - wildBunchFrames[2] ) * 3 / 2;
            unit->move.ease = 0xE0;
        }
        break;
    case 4:
        Btl_EaseMove( &unit->move );
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x2000 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_FireArm( ctx, -1, 1 );
            Btl_UseArmBullet( ctx );
        }
        break;
    case 5:
        Btl_EaseMove( &unit->move );
        if ( obj->anim.flags & 0x1 ) {
            Btl_ReturnFieldColor( ctx, 8 );
            done = 2;
            unit->step++;
        }
        break;
    }
    return done;
}

/*
================
func_8008A668

The sum of its last two arguments; no caller
================
*/
s32 func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 )
{
    return arg2 + arg3;
}

/*
================
Btl_RunArmCmd

Runs Rudy's ARM command: the armCmds entry of the command's ARM id, with its flags and callbacks
(invented name, R7)
================
*/
s32 Btl_RunArmCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return armCmds[unit->cmd->action].run( ctx, unit, obj,
                                                   armCmds[unit->cmd->action].flags,
                                                   armCmds[unit->cmd->action].act,
                                                   armCmds[unit->cmd->action].act2,
                                                   armCmds[unit->cmd->action].act3 );
}
