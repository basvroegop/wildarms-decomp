// btl_anim.h -- what btl_anim.c defines: the battle states' dispatch, the models' animation
// scripts, the animated sprites

#ifndef MAIN_BTL_ANIM_H
#define MAIN_BTL_ANIM_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the battle state handlers, by ctx->state (btl_state's, and
// btl_turn's Btl_StateStart first)
extern s32 (*btlStateHandlers[BTL_STATE_COUNT])( btlCtx_t *ctx );  // by BTL_STATE_*
// this unit's .data (still asm): the argument sizes of the model script's commands 1 and 10, in
// halfwords, by bits 5-7 of their second byte (Btl_AnimateObj)
extern u32 poseCmdSizes[8];
extern u32 poseAtCmdSizes[8];

//
// btl_anim.c
//
// the battle states
s32  Btl_RunState( s32 state, btlCtx_t *ctx );
// the models' animation scripts
void Btl_AnimateObj( s32 id, btlCtx_t *ctx );
void Btl_PosePartAt( btlObj_t *obj, s32 idx, s32 flags, btlObjAnim_t *anim );
void Btl_PosePart( btlObj_t *obj, s32 idx, s32 flags, s16 *data );
void func_80076104( btlObj_t *obj, s32 idx, s32 flags );          // empty: command 9
void Btl_ComposePart( btlObj_t *obj, s32 idx );
// the animated sprites: a btlAnimObjs record's model (its anim), its quads, in two passes
// (Btl_DrawAnimObjs)
void Btl_StepQuadAnim( btlQuadAnim_t *mdl, s32 buf, s32 pass, s32 flags );
void Btl_DrawQuadAnim( quadList_t *dst, btlQuadAnim_t *mdl, u_long *ot, s32 buf, s32 layer );

#endif /* MAIN_BTL_ANIM_H */
