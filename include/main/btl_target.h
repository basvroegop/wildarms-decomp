// btl_target.h -- what btl_target.c defines: the accessors of a unit, picking and counting targets,
// the setters of the party's commands, the queries of states and commands

#ifndef MAIN_BTL_TARGET_H
#define MAIN_BTL_TARGET_H

#include "common.h"
#include "main/btl_local.h"

// Btl_CountUnits' tests (invented names, R7)
#define COUNT_ATTACK            0
#define COUNT_WEAK              1
#define COUNT_OPEN              2
#define COUNT_RESIST            3
#define COUNT_NULLIFY           4

//
// btl_target.c
//
void Btl_GetUnitAimPos( VECTOR *pos, btlUnit_t *unit, s32 dy );          // from unit->camOffset
void Btl_GetUnitPos( VECTOR *pos, btlUnit_t *unit, s32 dy );          // from unit->offset
void Btl_LoadDefaultEffects( void );
// RULE-EXCEPTION: R25, no parameter list: the callee reads only the unit (arg0), nine callers
// (game_spell, btl_shot, btl_unit) pass the unit alone and btl_state passes (unit, group); no one
// prototype fits
btlObj_t *Btl_GetUnitObj();
s32  Btl_GetUnitRadius( btlUnit_t *unit );      // radius << 8
s32  Btl_GetUnitHeight( btlUnit_t *unit );      // height << 8
s32  Btl_GetUnitSizeKind( btlUnit_t *unit );
s32  Btl_SizeKindRadius( u8 kind );
s32  Btl_SizeKindShotDist( u8 kind );
s32  Btl_GetUnitGroup( btlUnit_t *unit );             // unit->group
s16  Btl_GetUnitSlot( btlUnit_t *unit ); // unit->slot (the overlay callers sign-extend it)
s16  Btl_GetUnitObjId( btlUnit_t *unit ); // unit->objId (the overlay callers sign-extend it)
s32  Btl_GetWeakElements( btlCtx_t *ctx, s32 group, s32 slot );           // the unit's weakElements
btlUnit_t *Btl_PickUnitByHp( btlCtx_t *ctx, s16 *group, s16 *slot, s32 highest );
s32  Btl_GetGroupMeanHp( btlCtx_t *ctx, btlGroup_t *group );                  // mean HP
btlGroup_t *Btl_PickGroup( btlCtx_t *ctx, s16 *group );
btlUnit_t *Btl_PickUnitByLevel( btlCtx_t *ctx, s16 *group, s16 *slot, u8 min );
s32  Btl_CountUnits( btlCtx_t *ctx, s16 value, u8 mask, s32 kind );  // COUNT_*
s32  Btl_CountByAttack( btlCtx_t *ctx, s32 level );
s32  Btl_CountWeakTo( btlCtx_t *ctx, u8 elements );
s32  Btl_CountByElements( btlCtx_t *ctx, s32 elements, s32 kind );
s32  Btl_GroupIgnores( btlCtx_t *ctx, s16 group, u8 mask );
btlUnit_t *Btl_PickWeakUnit( btlCtx_t *ctx, s16 *group, s16 *slot, u8 mask );
btlUnit_t *Btl_PickOpenUnit( btlCtx_t *ctx, s16 *group, s16 *slot, s16 mode );
btlUnit_t *Btl_GetCharUnit( s32 id );
void Btl_SetPartyCmd( btlCtx_t *ctx, s32 slot, s32 which, s32 kind, s32 arg4, s32 arg5,
                    s32 group, s32 target, s32 arg8 );
void Btl_SetAttackCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 group, s32 slot );
void Btl_SetDefendCmd( btlCtx_t *ctx, s32 arg1, s32 arg2 );
void Btl_SetSkillCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 );
void Btl_SetItemCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6, s32 arg7 );
void Btl_SetGuardianCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3 );
void Btl_SetForce( btlCtx_t *ctx, s32 arg1, s32 arg2 );
s32  Btl_CountInstantUnits( btlCtx_t *ctx );
btlUnit_t *Btl_PickLowestHp( btlCtx_t *ctx, s16 group, s16 *slot );
s32  Btl_CalcStrongestHit( btlCtx_t *ctx, btlUnit_t *unit );
s16  Btl_GetStateValue( btlUnit_t *unit, s16 bit );
s32  Btl_IsAllAuto( btlCtx_t *ctx );
btlMove_t *Btl_GetUnitMove( btlUnit_t *unit );            // &unit->move
VECTOR           *Btl_GetUnitOffset( btlUnit_t *unit );            // &unit->offset
VECTOR           *Btl_GetUnitHome( btlUnit_t *unit );            // &unit->home
VECTOR           *Btl_GetUnitAim( btlUnit_t *unit );            // &unit->camOffset

#endif /* MAIN_BTL_TARGET_H */
