// btl_util.h -- what btl_util.c defines: chances, the steps of a move and small helpers

#ifndef MAIN_BTL_UTIL_H
#define MAIN_BTL_UTIL_H

#include "common.h"
#include "main/btl_local.h"

//
// btl_util.c
//
s32  Btl_Chance( s32 range, s32 chance );       // 1 when rand() % range < chance
s32  Btl_PickWeighted( s32 *weights, s32 n, s32 total );
s32  Btl_Vary( s32 value, s32 percent, s32 dir );
s32  Btl_StepMove( btlMove_t *move );
s32  Btl_EaseMove( btlMove_t *move );
void Btl_RunMove( btlMove_t *move );
void Btl_SwapShorts( s16 *a, s16 *b );
s32  Btl_LowestBit( s32 flags, s32 n );
void Btl_MulMovePos( btlMove_t *move, s32 scale );
void Btl_DivMovePos( btlMove_t *move, s32 scale );

#endif /* MAIN_BTL_UTIL_H */
