// btl_shot.h -- what btl_shot.c defines: the shots of the battle's camera

#ifndef MAIN_BTL_SHOT_H
#define MAIN_BTL_SHOT_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm)
extern s32                  unitShotTurns[5];      // turns of Btl_ShotUnitAndTarget
extern s32                  unitShotFollowTurns[4];
extern s32                  targetShotTurns[6];
extern u8                   camShotChances[7][17]; // percent chance of each kind, by row

// read only by this unit's C so far (owner open: .sbss common)
extern s32              camShotStep;        // set once kind 11 stopped the moves

//
// btl_shot.c
//
// the shots
void Btl_ShotOverMove( btlCtx_t *ctx, btlMove_t *move, s32 frames );
void Btl_ShotBesideUnit( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotAboveUnit( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotOverview( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotSpiral( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotCircle( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotUnitAndTarget( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotNearUnit( btlCtx_t *ctx, btlUnit_t *unit, s32 frames, s32 step,
                    s32 again, s32 *turns, s32 count, s32 dist );
void Btl_CamLookAtUnit( btlCtx_t *ctx, btlUnit_t *unit, s32 frames );
s32  Btl_IsCameraMoving( btlCtx_t *ctx );
// the follow-ups of the shots
s32  Btl_ShotTurnDue( btlCtx_t *ctx, s32 left, s32 frames );
s32  Btl_ShotOverMoveNext( btlCtx_t *ctx, btlUnit_t *unit ); // R36: falls off its end
s32  Btl_ShotBesideUnitNext( btlCtx_t *ctx, btlUnit_t *unit,
                    btlUnit_t *target ); // R36: falls off its end
s32  Btl_ShotAboveUnitNext( btlCtx_t *ctx, btlUnit_t *unit ); // R36: falls off its end
s32  Btl_ShotSpiralNext( btlCtx_t *ctx, btlUnit_t *unit ); // R36: falls off its end
s32  Btl_ShotCircleNext( btlCtx_t *ctx, btlUnit_t *unit ); // R36: falls off its end
s32  Btl_ShotUnitAndTargetNext( btlCtx_t *ctx, btlUnit_t *unit,
                    btlUnit_t *target ); // R36: falls off its end
// more shots
void Btl_ShotBesideUnitWide( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotDropDown( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void Btl_ShotCircleHigh( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
// the callee does not read unit; R36: falls off its end
s32  Btl_ShotCircleHighNext( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_CamToCmdTarget( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StepShotTurns( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
// shots on a place
void Btl_CamDropToPos( btlCtx_t *ctx, VECTOR pos, s32 again );
void Btl_CamHighCentre( btlCtx_t *ctx );            // also passed as a start callback (ctx, unit)
void Btl_CamWideCentre( btlCtx_t *ctx );            // also passed as a start callback (ctx, unit)
void Btl_CamDropToPosSide( btlCtx_t *ctx, VECTOR pos, s32 again );
// picking a shot
void Btl_PickCamShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    s32 row );
void Btl_PickUnitShot( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_PickAttackShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_PickFastDrawShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_ShotCmdTarget( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_ShotCmdTargetSide( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartShotTurns( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_ShotTurnsDone( btlCtx_t *ctx );
void Btl_PickMagicShot( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_SupportSpellShot( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_AttackSpellShot( btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_BTL_SHOT_H */
