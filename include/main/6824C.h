// 6824C.h -- what 6824C.c defines

#ifndef MAIN_6824C_H
#define MAIN_6824C_H

#include "common.h"
#include "main/btl_local.h"

typedef s32 (*btlCamFn_t)( btlCtx_t *ctx, btlCam_t *cam, s32 idx );

typedef s32 (*btlLightFn_t)( btlCtx_t *ctx, btlLight_t *obj );

// this unit's .data (still asm)
extern VECTOR               summonEyes[21];     // where Btl_CamSummon starts move 0, by summonPlace
extern VECTOR               summonAt[2];
extern VECTOR               D_800C92E4;
extern VECTOR               D_800C92F4[3];
extern u8                   camShotChances[7][17]; // percent chance of each kind, by row
extern s32                  D_800C936C[5];      // turns of func_8007B8E4
extern s32                  D_800C9380[4];
extern s32                  D_800C9390[6];
extern btlCamFn_t           camEyeHandlers[7];
extern btlCamFn_t           camAtHandlers[7];
extern btlLightFn_t         lightHandlers[4];

// read only by this unit's C so far (owners open: .sbss/.bss commons)
extern s32              camShotKind;        // the kind Btl_PickCamShot drew
extern s32              D_800D2FDC;         // set once kind 11 stopped the moves
extern VECTOR           D_8012D760[2];      // where handler 3 starts move i from

//
// 6824C.c
//
s32  func_80078E6C( btlUnit_t *unit, s32 again );
void func_80079158( s32 step );
void Btl_StopCamera( btlCtx_t *ctx, s32 mask );
void Btl_PlaceCamera( btlCtx_t *ctx );
void func_80079824( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_CamSummon( btlCtx_t *ctx );
void func_800798F4( btlCtx_t *ctx );
void func_800799D0( btlCtx_t *ctx, s32 frames );
void func_80079AA8( btlCtx_t *ctx, VECTOR *pos, s32 frames );
void func_80079AD0( btlCtx_t *ctx, VECTOR *pos, s32 frames, s32 keepHeight,
                    s32 scale );
void Btl_CamFollowUnit( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_8007C504( btlCtx_t *ctx, btlUnit_t *unit );                  // the callee does not
                                                        // read unit; R36: falls off its end
void Btl_CamLookAt( btlCtx_t *ctx, VECTOR *pos, s32 frames, s32 direct );
void Btl_CamOrbit( btlCtx_t *ctx, s32 step );
void func_8007B138( btlCtx_t *ctx, btlMove_t *move, s32 frames );
s32  Btl_IsCameraMoving( btlCtx_t *ctx );
s32  func_8007BD34( btlCtx_t *ctx, s32 arg1, s32 arg2 );
s32  func_8007BD78( btlCtx_t *ctx, btlUnit_t *unit );                  // R36: falls off its end
s32  func_8007BE14( btlCtx_t *ctx, btlUnit_t *unit,
                    btlUnit_t *target );                        // R36: falls off its end
s32  func_8007BEAC( btlCtx_t *ctx, btlUnit_t *unit );                  // R36: falls off its end
s32  func_8007BF20( btlCtx_t *ctx, btlUnit_t *unit );                  // R36: falls off its end
s32  func_8007BFCC( btlCtx_t *ctx, btlUnit_t *unit );                  // R36: falls off its end
s32  func_8007C06C( btlCtx_t *ctx, btlUnit_t *unit,
                    btlUnit_t *target );                        // R36: falls off its end
void func_8007CAB8( btlCtx_t *ctx );            // also passed as a start callback (ctx, unit)
void func_8007CBD8( btlCtx_t *ctx );            // also passed as a start callback (ctx, unit)
void func_8007D564( btlCtx_t *ctx, btlUnit_t *unit );
void func_8007D5B8( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_ReturnLight( btlCtx_t *ctx, s32 frames );
void func_80079BF8( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2 );
// cdgd00 and cdgd20 call it without this prototype, passing &pos (AGENTS.md "Uitgestelde besluiten")
#ifndef FUNC_80079FA8_UNPROTOTYPED
void Btl_PlaceLight( btlCtx_t *ctx, VECTOR pos );
#endif
void Btl_StopLight( btlCtx_t *ctx );
s32  Btl_CamEyeStop( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeSetHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeMove( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeCircle( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeSpiral( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamEyeIdle( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
void Btl_RunCamEye( btlCtx_t *ctx, btlCam_t *cam );
s32  Btl_CamAtStop( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtSetHome( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtMove( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtUnitMid( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtUnit( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
s32  Btl_CamAtIdle( btlCtx_t *ctx, btlCam_t *cam, s32 idx );
void Btl_RunCamAt( btlCtx_t *ctx, btlCam_t *cam );
s32  Btl_LightStop( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightHome( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightMove( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightCircle( btlCtx_t *ctx, btlLight_t *obj );
s32  Btl_LightIdle( btlCtx_t *ctx, btlLight_t *obj );
void Btl_RunLight( btlCtx_t *ctx, btlLight_t *obj );
void Btl_ShakeCamera( btlCtx_t *ctx );
void Btl_PickCamShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    s32 row );
void func_8007D11C( btlCtx_t *ctx, btlUnit_t *unit );
void func_8007D140( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8007D184( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8007D3AC( btlCtx_t *ctx );
void func_8007D3D8( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_OrbitLight( btlCtx_t *ctx, s32 step, VECTOR from, VECTOR to );
void Btl_MoveLight( btlCtx_t *ctx, VECTOR *from, VECTOR *to,
                    s32 frames );
void func_8007BCB8( btlCtx_t *ctx, btlUnit_t *unit, s32 frames );
void func_8007C8B0( btlCtx_t *ctx, VECTOR pos, s32 again );
void func_8007CD08( btlCtx_t *ctx, VECTOR pos, s32 again );
void func_8007D1B8( btlCtx_t *ctx, btlUnit_t *unit );
void func_8007D288( btlCtx_t *ctx, btlUnit_t *unit );
void func_8007B400( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007B4A8( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007B5FC( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007B678( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007B744( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007B8E4( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007BA54( btlCtx_t *ctx, btlUnit_t *unit, s32 frames, s32 step,
                    s32 again, s32 *turns, s32 count, s32 dist );
void func_8007C55C( btlCtx_t *ctx, btlUnit_t *unit );
void func_8007C624( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8007D2EC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8007C188( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007C368( btlCtx_t *ctx, btlUnit_t *unit, s32 again );
void func_8007C0F0( btlCtx_t *ctx, btlUnit_t *unit, s32 again );

#endif /* MAIN_6824C_H */
