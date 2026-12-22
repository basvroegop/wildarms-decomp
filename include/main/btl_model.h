// btl_model.h -- what btl_model.c defines: the battle's frame rate, angles, textures, views, moves,
// poses and animations, free objects, the menu's callbacks, the encounter

#ifndef MAIN_BTL_MODEL_H
#define MAIN_BTL_MODEL_H

#include "common.h"
#include "main/btl_local.h"

//
// this unit's .data (still assembly)
//
extern s32 btlFrameSteps[5];            // per VSync mode of vsyncMode: the battle's frame step
                                        // (Btl_SetVSyncMode puts it in ctx->clockStep)

//
// btl_model.c
//
// RULE-EXCEPTION: R25, Btl_AngleTo (the angle from 1 to 0) is defined s16 here but has no
// declaration: btl_camera and btl_shot use its result without sign-extending it, as an
// undeclared (int) call
s16  Btl_NegAngleTo( s32 z0, s32 x0, s32 z1, s32 x1 );  // minus Btl_AngleTo
void Btl_SetVSyncMode( s32 mode );     // DrawSync, then vsyncMode = mode
void Btl_SetTmdTexture( btlTmd_t *tmd, u_short x, u_long y, u_short cx, u_short cy );
void Btl_SkipEmptyOt( u_long *ot, u_long *end );     // skips the empty entries of a reverse OT
void Btl_SetMeshTexture( btlMesh_t *tex, s32 tx, s32 ty, s32 cx, s32 cy, s32 tp );
void Btl_SetFieldTexture( btlMesh_t *tex, u16 tx, u16 ty, s32 cx, s32 cy, s32 tp );
void Btl_ResetView( view_t *view );          // zero rotation and translation, unit scale
void Btl_ClearMove( btlMove_t *move );
void Btl_SetObjAnchor( btlObj_t *obj, btlUnit_t *unit ); // the model's anchor = unit->offset
void Btl_AddPos( VECTOR *pos, VECTOR *add );     // pos += add << 8
void Btl_PlaceView( btlMove_t *move, view_t *view );   // translation = pos / 256
s32  Btl_SetMovePos( btlMove_t *move, VECTOR *pos );   // move->pos = pos << 8; implicit int
s32  Btl_SetMoveTo( btlMove_t *move, VECTOR *pos );   // move->to = pos << 8; implicit int
s32  Btl_MoveLength( btlMove_t *move );        // its length in x and z
void Btl_ScaleMove( btlMove_t *move, s32 scale );
void Btl_ShortenMove( btlMove_t *move, s32 dist );
void Btl_AddTurned( SVECTOR *angle, VECTOR *pos, s32 x, s32 y, s32 z );
void Btl_SetObjFlags( s32 arg0, s32 id, btlCtx_t *ctx );
void Btl_SetPartyObjFlags( s32 arg0, btlCtx_t *ctx );
void Btl_SetMonsterObjFlags( s32 arg0, btlCtx_t *ctx );
void Btl_PlaceParty( btlCtx_t *ctx );
s32  Btl_IsHpLow( btlUnit_t *unit );
void Btl_ShowCondition( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_SetStateTint( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_ResetPartyPose( btlCtx_t *ctx, s32 slot );
void Btl_ReadyParty( btlCtx_t *ctx );
void Btl_IdlePartyUnit( btlCtx_t *ctx, s32 slot );
void Btl_IdleParty( btlCtx_t *ctx );
s32  Btl_FindFreeObjUp( btlCtx_t *ctx, s32 idx, btlEffect_t *rec, s32 entry ); // 0xFF: none
s32  Btl_FindFreeObjDown( btlCtx_t *ctx, s32 idx, btlEffect_t *rec, s32 entry ); // 0xFF: none
void Btl_PlayAnim( btlCtx_t *ctx, s32 id, s32 arg2, s32 arg3 );
void Btl_SetAnimDone( btlCtx_t *ctx, s32 id, s32 arg2 );
void Btl_SetEncounter( s16 arg0, s16 arg1 );
void Btl_AddDrMode( u_long *ot, s32 abr );           // a DR_MODE with semi-transparency abr
void Btl_ClearCmd( menuWindow_t *win, s32 group, s32 slot, s32 i );
void Btl_ClearCmds( menuWindow_t *win, s32 group, s32 slot );
void Btl_CancelForce( menuWindow_t *win, s32 group, s32 slot );
s32  Btl_GetBackdrop( void );          // the battle's backdrop (btlBackdropId)
s32  Btl_PickEncounter( btlCtx_t *ctx );            // ctx is not read (Btl_StateStart passes it)

#endif /* MAIN_BTL_MODEL_H */
