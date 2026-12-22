// 5BA18.h -- what 5BA18.c defines: the battle's unit helpers (moves, poses, turn order and
// commands, HP/MP and states, hits, accessors, targeting, command setters)

#ifndef MAIN_5BA18_H
#define MAIN_5BA18_H

#include "common.h"
#include "main/btl_local.h"

// what Btl_LoadActionFiles loads for: the kind of action, an index of actionFileLists, and the mode
// (invented names, R7)
#define AFILES_ARM              0
#define AFILES_FAST_DRAW        1
#define AFILES_SPELL            2
#define AFILES_ENEMY_SKILL      3
#define AFILES_FORCE            4
#define AFILES_ITEM             5

#define AFMODE_START            0
#define AFMODE_POLL             1
#define AFMODE_FINISH           2

// Btl_CountUnits' tests (invented names, R7)
#define COUNT_ATTACK            0
#define COUNT_WEAK              1
#define COUNT_OPEN              2
#define COUNT_RESIST            3
#define COUNT_NULLIFY           4

//
// 5BA18.c
//
// RULE-EXCEPTION: R25, Btl_AngleTo (the angle from 1 to 0) is defined s16 here but has no
// declaration: 6824C uses its result without sign-extending it, as an undeclared (int) call
s16  Btl_NegAngleTo( s32 z0, s32 x0, s32 z1, s32 x1 );  // minus Btl_AngleTo
void Btl_SetVSyncMode( s32 mode );     // DrawSync, then vsyncMode = mode
void Btl_SetTmdTexture( btlTmd_t *tmd, u_short x, u_long y, u_short cx, u_short cy );
void Btl_SkipEmptyOt( u_long *ot, u_long *end );     // skips the empty entries of a reverse OT
void Btl_SetMeshTexture( btlMesh_t *tex, s32 tx, s32 ty, s32 cx, s32 cy, s32 tp );
void Btl_SetFieldTexture( btlMesh_t *tex, u16 tx, u16 ty, s32 cx, s32 cy, s32 tp );
void Btl_ResetView( view_t *view );          // zero rotation and translation, unit scale
void Btl_ClearMove( btlMove_t *move );
void Btl_SetObjAnchor( btlObj_t *obj, btlUnit_t *unit );                  // the model's anchor = unit->offset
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
s32  Btl_FindFreeObjUp( btlCtx_t *ctx, s32 idx, btlEffect_t *rec, s32 entry );                // 0xFF: none
s32  Btl_FindFreeObjDown( btlCtx_t *ctx, s32 idx, btlEffect_t *rec, s32 entry );                // 0xFF: none
void Btl_PlayAnim( btlCtx_t *ctx, s32 id, s32 arg2, s32 arg3 );
void Btl_SetAnimDone( btlCtx_t *ctx, s32 id, s32 arg2 );
void Btl_SetEncounter( s16 arg0, s16 arg1 );
void Btl_AddDrMode( u_long *ot, s32 abr );           // a DR_MODE with semi-transparency abr
void Btl_ClearCmd( menuWindow_t *win, s32 group, s32 slot, s32 i );
void Btl_ClearCmds( menuWindow_t *win, s32 group, s32 slot );
void Btl_CancelForce( menuWindow_t *win, s32 group, s32 slot );
s32  Btl_GetBackdrop( void );          // the battle's backdrop (btlBackdropId)
s32  Btl_PickEncounter( btlCtx_t *ctx );            // ctx is not read (Btl_StateStart passes it)
void Btl_RankPartyBySpeed( void );
s32  Btl_CountMonsters( void );
s32  Btl_GetMonstersSizeKind( btlCtx_t *ctx, s32 mean );
s32  Btl_TryRun( btlCtx_t *ctx );
void Btl_RollSurprise( btlCtx_t *ctx );
void Btl_DrawPartyStatus( menuPanel_t *panel, u_long *ot, s32 buf ); // the party's status window
s32  Btl_ValueColour( s32 value, s32 max );                // Menu_ValueColour (33EE8)
s32  Btl_BuildOrder( void );                             // implicit int: $v0 live at the exit
s32  Btl_NextInOrder( btlCtx_t *ctx );
void Btl_StartCmd( btlCtx_t *ctx, btlUnit_t *unit, s32 cmd );                // its handler, by command kind (CMD_*)
s32  Btl_AutoCmd( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_SetMonsterAttack( btlUnit_t *unit );                                // a plain attack (CMD_ENEMY_ATTACK)
void Btl_PickMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RemoveUnit( btlCtx_t *ctx, s32 group, s32 slot );            // takes the unit out
s32  Btl_IsStanding( btlUnit_t *unit );
s32  Btl_CountStandingParty( btlCtx_t *ctx );
s32  Btl_IsStandingAt( btlCtx_t *ctx, s32 group, s32 slot );
s32  Btl_FindBadOmen( btlCtx_t *ctx );
void Btl_QueueRemoval( s32 group, s32 slot );           // appends to btlRemovals
void Btl_RetargetCmd( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_SetMoveToTarget( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move,
                    s32 group, s32 slot );       // R36: falls off its end (implicit int)
s32  Btl_GetTouchDist( btlCtx_t *ctx, s32 group, s32 slot, s32 radius );
s32  Btl_RollFastDraw( s32 id );
s32  Btl_ClearBattleStates( btlCtx_t *ctx, s32 mode );
void Btl_LoadHp( btlUnit_t *unit );
void Btl_SaveHp( btlUnit_t *unit );
void Btl_LoadMp( btlUnit_t *unit );
void Btl_SaveMp( btlUnit_t *unit );
void Btl_ClearStates( btlUnit_t *unit, s32 arg1 );
void Btl_LoadAccessoryAbilities( btlUnit_t *unit );
void Btl_LoadMonsterAbilities( btlUnit_t *unit );
void Btl_ResetAbilities( btlUnit_t *unit, s32 arg1 );
s32  Btl_TestBit( u8 *bits, s32 bit );
void Btl_FlashCritical( btlCtx_t *ctx, VECTOR *pos );
s32  Btl_CanTakeCmd( btlCtx_t *ctx, s32 group, s32 slot, s32 kind );
s32  Btl_SetBit( btlUnit_t *unit, u8 *bits, s32 bit );           // sets bit; implicit int
void Btl_ClearBit( btlUnit_t *unit, u8 *bits, s32 bit );           // clears bit in bits
s32  Btl_TryParry( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                   s32 sure );
s32  Btl_RollCritical( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot );
s32  Btl_CalcDamage( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_ScaleUnit( btlUnit_t *unit, s32 keep );
void Btl_ClearStatusPanels( s32 arg0 );                     // the callee does not read arg0
void Btl_ShowStatusPanel( s32 i, u8 arg1 );
s32  Btl_LoadActionFiles( s32 ctx, s32 kind, s32 idx, s32 mode );   // AFILES_*, AFMODE_*
s32  Btl_LoadForceFiles( s32 ctx, s32 slot, s32 force, s32 mode );
void Btl_StartShake( btlCtx_t *ctx, s32 arg1, s16 arg2 );
void Btl_SetAnimEntry( btlAnimObj_t *obj, s32 arg1 );
s32  Btl_SetAnimObj( btlAnimObj_t *obj, s32 flags, s32 arg2, s32 arg3, s32 arg4, s32 scale );
void Btl_ShakeForUnit( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_GetUnitAimPos( VECTOR *pos, btlUnit_t *unit, s32 dy );          // from unit->unk_178
void Btl_GetUnitPos( VECTOR *pos, btlUnit_t *unit, s32 dy );          // from unit->offset
void Btl_LoadDefaultEffects( void );
// RULE-EXCEPTION: R25, no parameter list: the callee reads only the unit (arg0), nine callers
// (33EE8, 6824C, 6C9EC) pass the unit alone and 62670 passes (unit, group); no one prototype fits
btlObj_t *Btl_GetUnitObj();
s32  Btl_GetUnitRadius( btlUnit_t *unit );      // radius << 8
s32  Btl_GetUnitHeight( btlUnit_t *unit );      // height << 8
s32  Btl_GetUnitSizeKind( btlUnit_t *unit );
s32  Btl_SizeKindRadius( u8 kind );
s32  Btl_SizeKindShotDist( u8 kind );
s32  Btl_GetUnitGroup( btlUnit_t *unit );             // unit->group
s16  Btl_GetUnitSlot( btlUnit_t *unit );             // unit->slot (the overlay callers sign-extend it)
s16  Btl_GetUnitObjId( btlUnit_t *unit );             // unit->objId (the overlay callers sign-extend it)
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
s32  Btl_StateStart( btlCtx_t *ctx );            // battle state handler 0 (6491C's btlStateHandlers)
// Btl_ResetLightColor: ctx->light's unk_78 = unk_98, unk_B8 = unk_BC
void Btl_ResetLightColor( btlCtx_t *ctx );
void Btl_ShowMastered( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_GetTargetPos( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                    VECTOR *pos );     // R36: falls off its end (implicit int)
btlMove_t *Btl_GetUnitMove( btlUnit_t *unit );            // &unit->move
VECTOR           *Btl_GetUnitOffset( btlUnit_t *unit );            // &unit->offset
VECTOR           *Btl_GetUnitHome( btlUnit_t *unit );            // &unit->home
VECTOR           *Btl_GetUnitAim( btlUnit_t *unit );            // &unit->unk_178

//
// this unit's .data (still assembly)
//
extern s32 btlFrameSteps[5];            // per VSync mode of vsyncMode: the battle's frame step
                                        // (Btl_SetVSyncMode puts it in ctx->clockStep)
extern actionFiles_t **actionFileLists[6]; // per AFILES_*, the lists by the action's id
extern s32 responseDiffs[6];            // Btl_RollSurprise (names invented, R7): the party's
                                        // lead in response, the first above it counts,
extern s32 responseRanks[7];            // what that adds to the rank,
extern s32 firstStrikeChances[5];       // and the percent chance of BTLF_FIRST per rank
extern s32 orderSpeedDiffs[10];         // speed differences: Btl_BuildOrder takes the first above
extern s32 orderSwapChances[11];        // percent chance of a swap, by that difference
extern u8  randomizerRows[5][16];       // per STAT_LUCK, 16 rows of randomizerSpells to draw
extern u8  randomizerCounts[4];         // entries used in each row of randomizerSpells
extern u8  randomizerSpells[4][20];     // the spell ids SPELL_RANDOMIZER draws (Btl_StartCmd)
extern s16 cmdBlockStates[3][7];        // state bits per kind of Btl_CanTakeCmd, -1 ends
extern s32 criticalChances[5];          // percent chance per luck (Btl_RollCritical)
extern s16 statusSlotX[3][3];           // x of each slot of the status window, per party size - 1

//
// this unit's .sdata (still assembly: the 12 zero bytes after the strings have no known user)
//
extern char D_800D2854[];               // "%8s"
extern char D_800D2858[];               // "%4d"

//
// this unit's .sbss (a tentative definition in 5BA18.c)
//
extern u8  statusBlink;                 // Btl_DrawPartyStatus's frame counter (bit 0 blinks)

//
// read only by this unit's C so far (owners open: .sbss commons)
//
// the effect overlay Btl_LoadFile reads (Btl_LoadActionFiles sets them): its index in the archive
// BIN_CDEF + effectBin, and for a read from the development kit's host the same two
extern s16 effectOverlay;
extern s16 effectBin;
extern s32 effectHostBin;               // set, never read
extern u8  statusPanels[4];             // .bss commons, per character: 1 the Force level went up
extern u8  statusPanelTimers[4];        // (Btl_ShowStatusPanel), and the frames it still shows

#endif /* MAIN_5BA18_H */
