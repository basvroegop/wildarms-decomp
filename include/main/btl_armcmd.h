// btl_armcmd.h -- what btl_armcmd.c defines: the battle commands of the ARMs

#ifndef MAIN_BTL_ARMCMD_H
#define MAIN_BTL_ARMCMD_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm)
extern s32            wildBunchFrames[4];  // the record's frames for the steps of Btl_ArmWildBunch
extern btlSkillCmd_t  armCmds[8];         // by ARM id (armNames): Rudy's ARM commands

// this unit's .sdata
extern s32  armHoldFrames;          // frames the ARM's animation is still held, -1 to the end
                                    // (Btl_ArmShot, Btl_ArmRocket)
extern s32  aimPitch;                   // Btl_AimAtTarget: the pitch to the target, 0..7
extern s32  bazookaFrames[2];

// Where an ARM's muzzle is, from its bearer (Btl_AimAtTarget; invented names, R7)
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 radius;                     /* the arm's length: the muzzle turns on it by the pitch */
} armMuzzle_t;

// this unit's .data (still asm). By how the ARM is held: 0 animation 9, 1 animation 10 (flag 0x800
// of Btl_ArmShot and Btl_ArmRocket)
extern VECTOR           muzzlePos;          // Btl_AimAtTarget's result, from the unit's place: the
                                            // shots of cdef00 and cdef01 start there
extern armMuzzle_t      armMuzzles[2];
extern u8               armFireFrames[2][8]; // by aimPitch: the frame the ARM fires at

// read only by this unit's C so far (owner open)
extern s32  armHits[4];             // hits per unit of a group (Btl_ArmRocket), for Btl_FireArm

//
// btl_armcmd.c
//
void Btl_AimAtTarget( btlCtx_t *ctx, btlUnit_t *unit, s32 kind );
s32  Btl_ArmShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                  btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmRocket( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                    btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmTwinOrbs( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                      btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmBazooka( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                     btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_ArmWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                       btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 );
s32  Btl_RunArmCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

#endif /* MAIN_BTL_ARMCMD_H */
