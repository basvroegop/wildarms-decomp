// btl_camera.h -- what btl_camera.c defines

#ifndef MAIN_BTL_CAMERA_H
#define MAIN_BTL_CAMERA_H

#include "common.h"
#include "main/btl_local.h"

typedef s32 (*btlCamFn_t)( btlCtx_t *ctx, btlCam_t *cam, s32 idx );

typedef s32 (*btlLightFn_t)( btlCtx_t *ctx, btlLight_t *obj );

// this unit's .data (still asm)
extern VECTOR               summonEyes[21];     // where Btl_CamSummon starts move 0, by summonPlace
extern VECTOR               summonAt[2];
extern VECTOR               camFixedEye;
extern VECTOR               camFixedPlaces[3];
extern u8                   camShotChances[7][17]; // percent chance of each kind, by row
extern s32                  unitShotTurns[5];      // turns of Btl_ShotUnitAndTarget
extern s32                  unitShotFollowTurns[4];
extern s32                  targetShotTurns[6];
extern btlCamFn_t           camEyeHandlers[7];
extern btlCamFn_t           camAtHandlers[7];
extern btlLightFn_t         lightHandlers[4];

// read only by this unit's C so far (owners open: .sbss/.bss commons)
extern s32              camShotKind;        // the kind Btl_PickCamShot drew
extern s32              camShotStep;        // set once kind 11 stopped the moves
extern VECTOR           camPresets[2];      // where handler 3 starts move i from

//
// btl_camera.c
//
// the rings of lines
s32  Btl_ForceRings( btlUnit_t *unit, s32 again );
void Btl_StepLineRing( s32 step );
// placing the camera
void Btl_StopCamera( btlCtx_t *ctx, s32 mask );
void Btl_PlaceCamera( btlCtx_t *ctx );
void Btl_CamSummon( btlCtx_t *ctx );
void Btl_CamFixedOnUnit( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_CamFixedShot( btlCtx_t *ctx );
void func_800799D0( btlCtx_t *ctx, s32 frames );
void Btl_CamEyeToward( btlCtx_t *ctx, VECTOR *pos, s32 frames );
void Btl_CamEyeTowardBy( btlCtx_t *ctx, VECTOR *pos, s32 frames, s32 keepHeight,
                    s32 scale );
void Btl_CamFollowUnit( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_CamCloseIn( btlCtx_t *ctx, btlUnit_t *unit, s32 frames );
void Btl_CamLookAt( btlCtx_t *ctx, VECTOR *pos, s32 frames, s32 direct );
void Btl_CamOrbit( btlCtx_t *ctx, s32 step );
// moving the light
// cdgd00 and cdgd20 call it without this prototype, passing &pos (AGENTS.md "Uitgestelde
// besluiten")
#ifndef FUNC_80079FA8_UNPROTOTYPED
void Btl_PlaceLight( btlCtx_t *ctx, VECTOR pos );
#endif
void Btl_StopLight( btlCtx_t *ctx );
void Btl_ReturnLight( btlCtx_t *ctx, s32 frames );
void Btl_OrbitLight( btlCtx_t *ctx, s32 step, VECTOR from, VECTOR to );
void Btl_MoveLight( btlCtx_t *ctx, VECTOR *from, VECTOR *to,
                    s32 frames );
// the handlers of the eye
s32  Btl_CamEyeStop( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeSetHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeMove( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeCircle( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeSpiral( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeIdle( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
void Btl_RunCamEye( btlCtx_t *ctx, btlCam_t *cam );
// the handlers of the point looked at
s32  Btl_CamAtStop( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtSetHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtMove( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtUnitMid( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtUnit( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtIdle( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
void Btl_RunCamAt( btlCtx_t *ctx, btlCam_t *cam );
// the handlers of the light
s32  Btl_LightStop( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightHome( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightMove( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightCircle( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightIdle( btlCtx_t *ctx, btlLight_t *obj );
void Btl_RunLight( btlCtx_t *ctx, btlLight_t *obj );
// the shake
void Btl_ShakeCamera( btlCtx_t *ctx );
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

#endif /* MAIN_BTL_CAMERA_H */
