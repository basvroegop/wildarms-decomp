// 858BC.h -- what 858BC.c defines

#ifndef MAIN_858BC_H
#define MAIN_858BC_H

#include "common.h"
#include "main/btl_local.h"

// TMD primitives as Btl_TmdConvPrims reads them, after their 4-byte header (out, in, flag, mode);
// the member names are those of the PsyQ libgs TMD_P_F3, TMD_P_TF3, TMD_P_G3G and TMD_P_TG3,
// whose layouts these are less that header
typedef struct {
    u8  r0, g0, b0, code;
    u16 n0, v0;
    u16 v1, v2;
} UnkTmdF3_80096FA4;                    /* mode 0x20 */

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u16 n0, v0;
    u16 v1, v2;
} UnkTmdTF3_8009706C;                   /* mode 0x24 */

typedef struct {
    u8  r0, g0, b0, code;
    u8  r1, g1, b1, dummy1;
    u8  r2, g2, b2, dummy2;
    u16 n0, v0;
    u16 n1, v1;
    u16 n2, v2;
} UnkTmdG3_800971C8;                    /* mode 0x30 */

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u16 n0, v0;
    u16 n1, v1;
    u16 n2, v2;
} UnkTmdTG3_80097320;                   /* mode 0x34 */

// the header of the model data Btl_ConvertTmd writes (btlMesh_t.unk_0)
typedef struct {
    u_long  unk_0;              /* 0x42 */
    u_long  unk_4;              /* offset of the records */
    u_long  unk_8;              /* offset of the vertices */
} UnkTexFile_80097728;

// The work area of Btl_ConvertTmd, which converts a TMD into the battle model data that
// Btl_SetMeshTexture (712B4) reads through btlMesh_t; tmdConv points at it
typedef struct {
    u_long              *unk_0;     /* the TMD: a 3-word header, then its object table */
    u8                  *unk_4;     /* the model data being written */
    s16                 unk_8;      /* texture page x for Btl_TmdMoveTPage, -1 keeps the TMD's */
    s16                 unk_A;      /* texture page y */
    s16                 unk_C;      /* CLUT x for Btl_TmdMoveClut, -1 keeps the TMD's */
    s16                 unk_E;      /* CLUT y */
    u_long              *unk_10;    /* the TMD header; word 2: the objects */
    struct TMD_STRUCT   *unk_14;    /* the current object (<libgs.h>) */
    u8                  *unk_18;    /* the current primitive's data, after its header */
    u8                  *unk_1C;    /* the current primitive's header; byte 3: its mode */
    u16                 unk_20;     /* primitives of all objects */
    u16                 unk_22;     /* byte offset of the current object's vertices */
    u16                 unk_24;     /* vertices of all objects */
    u16                 unk_26;     /* normals of all objects */
    UnkTexFile_80097728 *unk_28;    /* the model data's header */
    u_long              *unk_2C;    /* cursor in the block table */
    btlMeshBlock_t      *unk_30;    /* the current block */
    u8                  *unk_34;    /* cursor in the records */
} UnkTmdConv_80097728;

// the enemy command pickers of monsterAiFns, by the unit's unk_8->unk_80[0]: 1 when the picker
// chose the command itself
typedef s32 (*UnkAiFn_80098264)( btlCtx_t *ctx, btlUnit_t *unit );

// this unit's .data
extern RECT             btlForceWinRects[];     // empty: the rect list of btlForceWinHandlers's window
extern menuWindowHandler_t btlForceWinHandlers[6];
extern UnkAiFn_80098264 monsterAiFns[10];
extern u8   autoArmOrder[];           // entry ids in list order, 0xFF ends (Btl_ListAutoArms)
extern u8   autoFastDrawOrder[][3];        // two id columns and the mask bits; 0xFF ends
extern u8   autoSpellOrder[][4];        // spell ids by rows, a column per order; 0xFF ends
extern u8   D_800CA5E8[];           // ids, 0xFF ends; no user found yet
extern s16  rudyDefendPcts[6];          // per unit kind: percentage, 0 = never (Btl_RudyAutoDefend)
extern s16  rudyHealPcts[5][3];       // per unit kind and party id: percentage, 0 = never
extern u8   rudyBalancedMasks[];           // masks (Btl_RudyBalanced); unsized: GCC puts it in .data
extern s16  jackDefendPcts[6];          // per unit kind: percentage, 0 = never (Btl_JackAutoDefend)
extern s16  jackHealPcts[5][3];       // per unit kind and party id: percentage, 0 = never
extern u8   jackBalancedMasks[];           // masks (Btl_JackBalanced); unsized, as rudyBalancedMasks

// this unit's .sdata
extern s16  rudyHealOrder[4];
extern s16  jackHealOrder[4];

// this unit's .bss
extern s32  aiSkillRates[8];          // the unit's unk_8->unk_74 flags (Btl_LoadMonsterAi)
extern u8   aiRunRates[2];          // its unk_8->unk_6A bytes

// the empty panel list of its window (a zero-length list at the address of 8CCB8's first .sbss
// variable, the colour D_800D2B20)
extern menuPanel_t   D_800D2B20_panels[];

// .sbss common this unit reaches through $gp
extern UnkTmdConv_80097728 *tmdConv;

// read only by this unit's C so far (owners open)
extern s16  D_800D2D34;             // an entry id, set by func_80030058 (1EEF4); < 0 for none

//
// 858BC.c
//
void Btl_ForceWinOpen( menuWindow_t *win );
void Btl_ForceWinClose( menuWindow_t *win );
s32  Btl_ForceWinUpdate( menuWindow_t *win );
void Btl_ForceWinDraw( menuWindow_t *win, u_long *ot );
void Btl_ForceWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 );
void Btl_TmdConvBegin( void );
void Btl_TmdConvCount( void );
u16  Btl_TmdMoveTPage( u16 tpage, s16 x, s16 y );
u16  Btl_TmdMoveClut( u16 tpage, u16 clut, s16 x, s16 y );
void Btl_TmdConvF3( s32 code );
void Btl_TmdConvFT3( s32 code );
void Btl_TmdConvG3( s32 code );
void Btl_TmdConvGT3( s32 code );
void Btl_TmdConvPrims( void );
s32  Btl_ConvertTmd( u8 **arg0, u_long *tmd, u8 *out, UnkTmdConv_80097728 *conv, s16 tpx, s16 tpy,
                    s16 clutx, s16 cluty );
s32  Btl_CanPaySpell( btlUnit_t *unit, s32 id );
void Btl_PickMonsterSkill( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_LoadMonsterAi( btlUnit_t *unit );
s32  Btl_PartyOutlevels( u8 arg0, u8 arg1 );
s32  Btl_TryMonsterSkill( btlUnit_t *unit, s32 slot, s32 chance );
s32  Btl_AiNone( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiFleeOutleveled( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiSkillOutleveled( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiTargetWeakest( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiFleeLate( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiHalfHpSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiFullOrLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiLowHpBoostSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiLowHpSkill( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_AiAmbushSkill( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RunMonsterAi( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_TargetMonsterCmdSlot( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_TargetMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit );                  // no return of its
                                                                        // own (R36)
s32  Btl_ListAutoArms( s32 mask );
s32  Btl_FindAutoArm( s32 id );
s32  Btl_ListAutoFastDraws( s32 mask );
s32  Btl_FindAutoFastDraw( s32 id );
s32  Btl_ListAutoSpells( s32 arg0 );
s32  Btl_FindAutoSpell( s32 id );
s32  Btl_GetRuneIndex( btlUnit_t *unit );
s32  Btl_FindAutoItem( s32 arg0 );
s32  Btl_GetAutoForce( btlUnit_t *unit, s32 arg1, s32 arg2 );
s32  Btl_AutoUseItem( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 id, s32 entry );
s32  Btl_AutoHealBerry( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  Btl_AutoHealBerryDefense( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  Btl_AutoHealBerryReserve( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  Btl_AutoHealBerryByPlan( btlCtx_t *ctx, btlUnit_t *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  Btl_AutoLoveRune( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  Btl_AutoLifeRune( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  Btl_AutoHealRunes( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
void func_800995D0( void );
s32  Btl_AutoTurn( btlCtx_t *ctx, btlUnit_t *unit );                  // no return of its own
                                                                        // (R36)
s32  Btl_PickAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );                  // has no return of its
                                                                        // own (R36)
s32  Btl_RudyAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_RudyAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_RudyAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_RudyBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_RudyDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_RudySurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_RudyReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
void Btl_RudyAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RudyAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_JackAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_JackAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s16  Btl_CheckFastDrawTarget( btlCtx_t *ctx, btlUnit_t *unit, s16 id );
s32  Btl_JackAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  Btl_JackBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );
void Btl_JackDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3, s32 arg4 );

#endif /* MAIN_858BC_H */
