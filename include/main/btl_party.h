// btl_party.h -- what btl_party.c defines: the party's unit handlers (partyHandlers,
// UNITH_*) and their dispatcher

#ifndef MAIN_BTL_PARTY_H
#define MAIN_BTL_PARTY_H

#include "common.h"
#include "main/btl_local.h"

// A model's texture place and files (invented names, R7): the texture page and CLUT that
// Btl_SetMeshTexture points the model at, and the files of Btl_GetFile. btl_state's
// Btl_StateLoadParty and Btl_PartyGuardian step one record to the next party member's (tx by 64,
// cy by 1, files by partyFileSteps[i])
typedef struct {
    u16 tx;                         /* the texture page, x */
    u16 ty;
    u16 cx;                         /* the CLUT */
    u16 cy;
    u8  files[4];                   /* [0] the model, [1] its normals, [2] a second model
                                       (btl_state), [3] the animation */
} btlModelTex_t;

extern btlModelTex_t guardianModel; // .data (still asm): the Guardian's model, btlObjs[11]
                                    // (Btl_PartySummon); files[0], [1] two kind-6 files
extern s32  partyFileSteps[3];      // .data (still asm)

// this unit's .data (still asm): the party's unit handlers (invented name, R7), by
// btlUnit_t.handler (UNITH_*), run by Btl_RunPartyHandler
extern s32 (*partyHandlers[])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

// this unit's data (invented names, R7)
extern u8   forceStartKinds[3][4];  // .data (still asm): the start sequence of each Force, by
                                    // party slot and force - 1 (FORCE_*): 1 "ARM Lock On", 4 "Fury
                                    // Shot", 2 Jack's, 3 "Mystic", 0 none (Btl_PartyAim; below 0:
                                    // no Btl_LoadForceFiles)
extern s8   savedBattleView;        // .sdata: gameSettings.battleView while a Guardian is out
                                    // (Btl_PartySummon, Btl_PartyGuardian; btl_status); -1 none

// this unit's .sbss (tentative definitions in btl_party.c)
extern s32  *attackFrames;          // the frame row Btl_PartyAttack waits on: move, hit, end
extern s32  attackSound;            // Snd_Play's id at its hit
extern s8   forceStartKind;         // the start sequence Btl_PartyAim runs (forceStartKinds)
extern s32  guardianFrame;          // the frame Btl_PartyGuardian last ran the command at

//
// btl_party.c
//
s32  Btl_AbsorbsSpell( btlCtx_t *ctx, s32 group, s32 slot, s32 id );
// RULE-EXCEPTION: R25, no parameter list: the definition takes (VECTOR *out, VECTOR *base, s16
// angle, u8 kind, s32 turn, s32 scale) and narrows angle and kind itself; btl_shot's
// Btl_ShotNearUnit and Btl_ShotDropDown pass angle as a full int, which only an unprototyped call
// does
void Btl_PosAround();
void Btl_SetDown( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_PartyIdle( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyStart( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyAim( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyAttack( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyReturn( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyTakeHit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyReact( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyDamage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyCounter( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyDodge( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
void Btl_SetRandomAttack( btlCtx_t *ctx, btlCmd_t *cmd );
s32  Btl_PartyStartSkill( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunSkillCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyUseItem( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyRunItem( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartySummon( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyGuardian( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyProtect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_PartyGoHome( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  func_80085288( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunPartyHandler( s32 idx, btlCtx_t *ctx, btlUnit_t *unit );

#endif /* MAIN_BTL_PARTY_H */
