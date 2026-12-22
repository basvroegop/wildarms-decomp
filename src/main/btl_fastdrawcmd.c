// btl_fastdrawcmd.c -- the battle commands of Jack's Fast Draws (fastDrawCmds): the drivers
// Starts at file offset 0x79B18 of WILDARMS.EXE; split from btl_spellcmd.c (formerly 7762C.c) in
// lane 138. The cut is a group boundary, see reports/units.md, section 11; the file name is
// invented (R7).

#include "common.h"
#include "main/main.h"

s32 sonicBusterFrames[2] = { 13, 8 };

s16 meteorDiveFrame;                /* .sbss: the frame of Btl_FastDrawMeteorDive's jump */
s16 meteorDiveLen;                  /* .sbss: its length */

s16 mainTargetGroup;                     /* .sbss commons this unit reaches through $gp */
s16 mainTargetSlot;
s32 D_800D2CC4;

/* ===== Jack's Fast Draw commands (fastDrawCmds) ===== */

/*
================
Btl_FastDrawPsychoCrack

fastDrawCmds driver of "Psycho Crack" (invented name, R7): the unit's attack. Starts animation
1, then steps it through the frames of psychoCrackFrames (moving to the target and back), then waits
for the frame counter and for the record's bit 0x1 of anim.flags, and returns 2 when the fade is
started
================
*/
s32 Btl_FastDrawPsychoCrack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                             btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
        }
        break;
    case 1:
        if ( obj->anim.frame == psychoCrackFrames[0] ) {
            unit->step++;
            unit->move.frames = ( psychoCrackFrames[2] - psychoCrackFrames[0] ) * 3 / 2;
            unit->move.left = unit->move.frames;
            Btl_ShotAboveUnitNext( ctx, unit );
            Btl_ShotSpiralNext( ctx, unit );
            Btl_ShotCircleNext( ctx, unit );
            Btl_ShotUnitAndTargetNext( ctx, unit, target );
        }
        break;
    case 2:
        Btl_StepMove( &unit->move );
        if ( obj->anim.frame == psychoCrackFrames[1] ) {
            unit->step++;
            Btl_ShotUnitAndTargetNext( ctx, unit, target );
            Snd_Play( SND_XA | SND_HOLD );
            Btl_PlayAnim( ctx, unit->objId, -1, 1 );
            Btl_FxPsychoCrack( ctx, target );
        }
        if ( Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, -1, 4 );
            Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Btl_UseFastDraw( ctx );
            Btl_FxFastDrawHit( ctx, unit, target );
            Btl_ShotBesideUnitNext( ctx, unit, target );
            Btl_ShotAboveUnitNext( ctx, unit );
            Btl_ShotSpiralNext( ctx, unit );
            Btl_ShotCircleNext( ctx, unit );
        }
        break;
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            unit->step++;
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ShowMastered( ctx, unit );
            ret = 2;
        }
        break;
    }
    return ret;
}

/*
================
Btl_FastDrawMeteorDive

fastDrawCmds driver of "Meteor Dive" (invented name, R7): a jump attack. cdef02's
Btl_FxMeteorDiveStart (func_8017CFC8 here: that address is another function in other overlays) and
a frame wait, then animation 1 through the frames of meteorDiveFrames, the unit rising on a sine
over the move, Btl_FxMeteorDiveHit on the target at the middle frame; returns 2 once the fade is
done
================
*/
s32 Btl_FastDrawMeteorDive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                            btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_CamCloseIn( ctx, unit, 0x40 );
            func_8017CFC8( ctx, unit );         // cdef02: Btl_FxMeteorDiveStart
            Snd_Play( SND_XA | SND_HOLD );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
        }
        break;
    case 2:
        if ( obj->anim.frame == meteorDiveFrames[0] ) {
            unit->step++;
            unit->move.frames = ( meteorDiveFrames[2] - meteorDiveFrames[0] ) * 3 / 2;
            unit->move.left = unit->move.frames;
            meteorDiveFrame = 0;
            meteorDiveLen = unit->move.frames;
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        unit->move.pos.vy = unit->move.from.vy
                                   - ( rsin( 0x800 / meteorDiveLen
                                             * ++meteorDiveFrame ) << 8 ) / 10;
        if ( unit->move.pos.vy > 0 ) {
            unit->move.pos.vy = 0;
        }
        if ( obj->anim.frame == meteorDiveFrames[1] ) {
            unit->step++;
            Btl_FxMeteorDiveHit( ctx, unit, target );
            obj->anim.flags |= 0x1;
        }
        break;
    case 4:
        Btl_StepMove( &unit->move );
        meteorDiveFrame++;
        if ( unit->move.pos.vy > 0 ) {
            unit->move.pos.vy = 0;
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            Btl_UseFastDraw( ctx );
            Btl_ShowMastered( ctx, unit );
            obj->anim.flags &= ~0x1;
        }
        break;
    case 5:
        if ( obj->anim.flags & 0x1 ) {
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 6:
        if ( btlEffectsLeft <= 0 ) {
            ret = 2;
            btlEffectsLeft = 0;
        }
        break;
    }
    return ret;
}

/*
================
Btl_FastDrawHealBlade

fastDrawCmds driver of "Heal Blade" (invented name, R7): waits for Btl_IsCameraMoving, then for
the record's bit 0x1 of anim.flags to run Btl_FxHealBlade on the target, then for the frame
counter to end it
================
*/
s32 Btl_FastDrawHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                           btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    s32                 done;

    target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
    done = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            Btl_PlayAnim( ctx, unit->objId, 8, 4 );
        }
        break;
    case 1:
        if ( obj->anim.flags & 0x1 ) {
            unit->step++;
            Btl_FxHealBlade( ctx, unit, target );
            Snd_Play( SND_XA | SND_HOLD );
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_UseFastDraw( ctx );
            Btl_ShowMastered( ctx, unit );
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
Btl_FastDrawSonicBuster

fastDrawCmds driver of "Sonic Buster", "Guilty Blade", "Shadow Bind", "Cosmic Nova" and "Void"
(invented name, R7): animation 10 (11 with flag 0x8) to frame sonicBusterFrames[0], a fade, act on
the target (flag 0x2: on its group), then after the frame counter the command's end (flag 0x4: for
no one, the target saved in mainTargetGroup/mainTargetSlot; flag 0x200: act3 on the group); returns
2 once the record's bit 0x1 of anim.flags is set
================
*/
s32 Btl_FastDrawSonicBuster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                             btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    btlGroup_t          *grp;
    s32                 ret;
    s32                 i;
    s32                 group;

    group = unit->cmd->targetGroup;
    target = &ctx->groups.group[group].unit[unit->cmd->targetSlot];
    ret = 0;
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            unit->step++;
            if ( !( flags & 0x8 ) ) {
                Btl_PlayAnim( ctx, unit->objId, 10, 4 );
            } else {
                Btl_PlayAnim( ctx, unit->objId, 11, 4 );
            }
            Btl_CamCloseIn( ctx, unit, 0x40 );
        }
        break;
    case 1:
        if ( obj->anim.frame == sonicBusterFrames[0] ) {
            unit->step++;
        }
        break;
    case 2:
        unit->step++;
        if ( ( unit->cmd->action & 0xF ) != 1 ) {
            Btl_SetFieldColor( ctx, -0x40, -0x40, -0x40, 0, 1 );
        }
        break;
    case 3:
        unit->step++;
        if ( flags & 0x2 ) {
            group = unit->cmd->targetGroup;
            grp = &ctx->groups.group[group];
            for ( i = 0; i < grp->count; i++ ) {
                act( ctx, unit, &grp->unit[grp->ids[i]], 0 );
            }
        } else {
            act( ctx, unit, target, 0 );
        }
        Snd_Play( SND_XA | SND_HOLD );
        break;
    case 4:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x4 ) {
                mainTargetGroup = unit->cmd->targetGroup;
                mainTargetSlot = unit->cmd->targetSlot;
                unit->cmd->targetGroup = -1;
                unit->cmd->targetSlot = -1;
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                Btl_UseFastDraw( ctx );
            } else if ( flags & 0x200 ) {
                if ( flags & 0x40 ) {
                    Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
                Btl_UseFastDraw( ctx );
                if ( act3 != NULL ) {
                    group = unit->cmd->targetGroup;
                    grp = &ctx->groups.group[group];
                    for ( i = 0; i < grp->count; i++ ) {
                        act3( ctx, unit, &grp->unit[grp->ids[i]], 0 );
                    }
                }
            } else {
                if ( flags & 0x40 ) {
                    Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
                Btl_UseFastDraw( ctx );
            }
        }
        break;
    case 5:
        if ( unit->cmd->arg != 0 ) {
            if ( btlMsgBox.state != 0 ) {
                break;
            }
            Btl_ShowMastered( ctx, unit );
        }
        unit->step++;
        // fall through
    case 6:
        if ( btlEffectsLeft <= 0 ) {
            obj->anim.flags &= ~0x1;
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 7:
        if ( obj->anim.flags & 0x1 ) {
            ret = 2;
            btlEffectsLeft = 0;
        }
        break;
    }
    return ret;
}

/*
================
Btl_FastDrawTrickster

fastDrawCmds driver of "Trickster", "Divide Shot", "Blast Charge", "Slash Rave", "Soul Breaker",
"Magnum Fang", "Phazer Zapp" and "Trump Card" (invented name, R7): an attack in steps by the
record's frames (tricksterFrames[0], or [2] then [1] from step 5 on with flag 0x10). Starts
animation 1 (moving to the target with flag 0x80) and act2; marks the record at the first frame and
waits for the frame counter; then moves the unit over the frames up to the third; at the step's
frame (with flag 0x10 only while Btl_RollSlashRaveHit lets it, else on to step 5) runs act on the
target (flag 0x2: on every unit of its group, listing their slots in tricksterSlots); repeats act
while Btl_RollSlashRaveHit( ctx, 1 ) allows; runs act3, waits, ends with Btl_HitTargetsStill
(flag 0x40) or Btl_HitTargets (flag 0x4 first clears the command's target into
mainTargetGroup/mainTargetSlot), and returns 2 once the record's animation is done
================
*/
s32 Btl_FastDrawTrickster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                           btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 )
{
    btlUnit_t           *target;
    btlGroup_t          *grp;
    s32                 *frames;
    s32                 group;
    s32                 slot;
    s32                 i;
    s32                 ret;

    ret = 0;
    if ( flags & 0x10 ) {
        if ( unit->step < 5 ) {
            frames = tricksterFrames[1];
        } else {
            frames = tricksterFrames[2];
        }
    } else {
        frames = tricksterFrames[0];
    }
    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    target = &ctx->groups.group[group].unit[slot];
    switch ( unit->step ) {
    case 0:
        if ( !Btl_IsCameraMoving( ctx ) ) {
            if ( flags & 0x80 ) {
                Btl_ShotAboveUnitNext( ctx, unit );
                Btl_ShotSpiralNext( ctx, unit );
                Btl_ShotCircleNext( ctx, unit );
                Btl_ShotUnitAndTargetNext( ctx, unit, target );
            } else {
                Btl_CamCloseIn( ctx, unit, 0x40 );
            }
            unit->step++;
            for ( i = 0; i < 8; i++ ) {
                tricksterSlots[i] = -1;
            }
            Btl_PlayAnim( ctx, unit->objId, 1, 4 );
            if ( flags & 0x20 ) {
                Btl_SetTrumpCardLevel( ctx, 0 );
            }
            if ( act2 == NULL ) {
                unit->step++;
            } else {
                act2( ctx, unit, target, 0 );
                Snd_Play( SND_XA | SND_HOLD );
            }
            D_800D2CC4 = 0;
        }
        break;
    case 1:
        if ( obj->anim.frame == frames[0] ) {
            obj->anim.flags |= 0x1;
        }
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
        }
        break;
    case 2:
        if ( obj->anim.frame == frames[0] ) {
            unit->step++;
            obj->anim.flags &= ~0x1;
            unit->move.left = unit->move.frames = ( frames[2] - frames[0] ) * 3 / 2;
            if ( flags & 0x100 ) {
                unit->move.to.vz -= Btl_GetUnitRadius( unit );
            }
        }
        if ( ( flags & 0x80 ) && Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 3:
        Btl_StepMove( &unit->move );
        if ( obj->anim.frame == frames[unit->step - 2] ) {
            if ( flags & 0x10 ) {
                Snd_Play( 0x1F );
                if ( Btl_RollSlashRaveHit( ctx, 0 ) ) {
                    Btl_PlayAnim( ctx, unit->objId, 12, 4 );
                    unit->step++;
                } else {
                    obj->anim.flags |= 0x1;
                    unit->step = 5;
                    break;
                }
            } else {
                obj->anim.flags |= 0x1;
                unit->step = 5;
            }
            if ( flags & 0x2 ) {
                grp = &ctx->groups.group[group];
                for ( i = 0; i < grp->count; i++ ) {
                    target = &grp->unit[grp->ids[i]];
                    tricksterSlots[i] = grp->ids[i];
                    act( ctx, unit, target, 0 );
                }
            } else {
                tricksterSlots[0] = slot;
                act( ctx, unit, target, 0 );
            }
            if ( act2 == NULL ) {
                Snd_Play( SND_XA | SND_HOLD );
            }
            if ( flags & 0x80 ) {
                Btl_ShotUnitAndTargetNext( ctx, unit, target );
            }
        }
        if ( ( flags & 0x80 ) && Btl_ShotTurnDue( ctx, unit->move.left, unit->move.frames ) ) {
            Btl_ShotBesideUnitNext( ctx, unit, target );
        }
        break;
    case 4:
        if ( obj->anim.frame == frames[0] || obj->anim.frame == frames[1] ) {
            Snd_Play( 0x1F );
        }
        if ( obj->anim.flags & 0x1 ) {
            if ( Btl_RollSlashRaveHit( ctx, 1 ) ) {
                Btl_PlayAnim( ctx, unit->objId, 12, 4 );
                act( ctx, unit, target, 0 );
            } else {
                unit->step++;
            }
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( act3 != NULL ) {
                act3( ctx, unit, target, 0 );
                if ( flags & 0x80 ) {
                    Btl_ShotBesideUnitNext( ctx, unit, target );
                    Btl_ShotAboveUnitNext( ctx, unit );
                    Btl_ShotSpiralNext( ctx, unit );
                    Btl_ShotCircleNext( ctx, unit );
                }
            }
        }
    case 6:
        Btl_StepMove( &unit->move );
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( flags & 0x4 ) {
                mainTargetGroup = unit->cmd->targetGroup;
                mainTargetSlot = unit->cmd->targetSlot;
                unit->cmd->targetGroup = -1;
                unit->cmd->targetSlot = -1;
                if ( flags & 0x40 ) {
                    Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                } else {
                    Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
                }
            } else if ( flags & 0x40 ) {
                Btl_HitTargetsStill( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            } else {
                Btl_HitTargets( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_UseFastDraw( ctx );
        }
        break;
    case 7:
        if ( unit->cmd->arg != 0 ) {
            if ( btlMsgBox.state != 0 ) {
                break;
            }
            Btl_ShowMastered( ctx, unit );
        }
        unit->step++;
    case 8:
        if ( btlEffectsLeft <= 0 ) {
            obj->anim.flags &= ~0x1;
            Btl_ReturnFieldColor( ctx, 8 );
            Btl_ReturnLightColor( ctx, 8, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            unit->step++;
        }
        break;
    case 9:
        if ( obj->anim.flags & 0x1 ) {
            ret = 2;
            btlEffectsLeft = 0;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunFastDrawCmd

Runs Jack's Fast Draw command: the fastDrawCmds entry of the command's Fast Draw, with its flags
and callbacks (invented name, R7)
================
*/
s32 Btl_RunFastDrawCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return fastDrawCmds[unit->cmd->action].run( ctx, unit, obj,
                                                   fastDrawCmds[unit->cmd->action].flags,
                                                   fastDrawCmds[unit->cmd->action].act,
                                                   fastDrawCmds[unit->cmd->action].act2,
                                                   fastDrawCmds[unit->cmd->action].act3 );
}
