// btl_fastdrawcmd.h -- what btl_fastdrawcmd.c defines: the battle commands of the Fast Draws

#ifndef MAIN_BTL_FASTDRAWCMD_H
#define MAIN_BTL_FASTDRAWCMD_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm)
extern s32  psychoCrackFrames[3];   // of Btl_FastDrawPsychoCrack's attack
extern s32  meteorDiveFrames[3];    // of Btl_FastDrawMeteorDive's attack
extern s32            tricksterFrames[3][6]; // of Btl_FastDrawTrickster's steps (-1: none)
extern btlSkillCmd_t  fastDrawCmds[16];   // by Fast Draw kind (fastDrawNames): Jack's

// this unit's .sdata
extern s32  sonicBusterFrames[2];

// this unit's .sbss
extern s16  meteorDiveFrame;
extern s16  meteorDiveLen;

// this unit's .bss (still asm)
extern s32  tricksterSlots[8];      // the target slots Btl_FastDrawTrickster hits, -1 for none
// the command's own target while a Fast Draw goes through a group: "Blast Charge" is weaker on the
// others (Btl_UseFastDraw, btl_fastdrawhit). .sbss commons this unit reaches through $gp (invented,
// R7)
extern s16  mainTargetGroup;
extern s16  mainTargetSlot;
extern s32  D_800D2CC4;             // cleared by Btl_FastDrawTrickster

//
// btl_fastdrawcmd.c
//
s32  Btl_FastDrawPsychoCrack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                              btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawMeteorDive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                             btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                            btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawSonicBuster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                              btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_FastDrawTrickster( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 flags,
                            btlSkillActFn_t act, btlSkillActFn_t act2, btlSkillActFn_t act3 );
s32  Btl_RunFastDrawCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

#endif /* MAIN_BTL_FASTDRAWCMD_H */
