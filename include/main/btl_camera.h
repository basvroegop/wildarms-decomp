// btl_camera.h -- what btl_camera.c defines: the battle's camera and light, their moves and their
// handlers, the rings of lines, the shake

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
extern btlCamFn_t           camEyeHandlers[7];
extern btlCamFn_t           camAtHandlers[7];
extern btlLightFn_t         lightHandlers[4];

// read only by this unit's C so far (owner open: .bss common)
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
#endif /* MAIN_BTL_CAMERA_H */
