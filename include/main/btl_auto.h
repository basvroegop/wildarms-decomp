// btl_auto.h -- what btl_auto.c defines: the battle menu's Force window, the TMD converter, the
// monsters' AI, the Auto Battle's lists and helpers, Rudy's and Jack's Auto Battle plans

#ifndef MAIN_BTL_AUTO_H
#define MAIN_BTL_AUTO_H

#include "common.h"
#include "main/btl_local.h"
#include "main/menu_window.h"

/* ===== The TMD converter ===== */

// the header of the model data Btl_ConvertTmd writes (btlMesh_t.data; member names invented, R7:
// Btl_SetMeshTexture (btl_party) and btl_state set btlMesh_t.recs and verts from the two offsets)
typedef struct {
    u_long  id;                 /* 0x42; a TMD's own is 0x41 */
    u_long  recOffset;          /* offset of the records (after the block table) */
    u_long  vertOffset;         /* offset of the vertices */
} btlMeshHeader_t;

// The work area of Btl_ConvertTmd (type and member names invented, R7), which converts a TMD into
// the battle model data that Btl_SetMeshTexture (btl_party) reads through btlMesh_t; tmdConv points
// at it
typedef struct {
    u_long              *tmd;       /* the TMD: a 3-word header, then its object table */
    u8                  *out;       /* the model data being written */
    s16                 tpageX;     /* texture page x for Btl_TmdMoveTPage, -1 keeps the TMD's */
    s16                 tpageY;     /* texture page y */
    s16                 clutX;      /* CLUT x for Btl_TmdMoveClut, -1 keeps the TMD's */
    s16                 clutY;      /* CLUT y */
    u_long              *hdr;       /* the TMD header; word 2: the objects */
    struct TMD_STRUCT   *obj;       /* the current object (<libgs.h>) */
    u8                  *prim;      /* the current primitive's data, after its header */
    u8                  *primHdr;   /* the current primitive's header; byte 3: its mode */
    u16                 primCount;  /* primitives of all objects */
    u16                 objVerts;   /* byte offset of the current object's vertices */
    u16                 vertCount;  /* vertices of all objects */
    u16                 normCount;  /* normals of all objects */
    btlMeshHeader_t     *meshHdr;   /* the model data's header */
    u_long              *blockCursor;   /* cursor in the block table */
    btlMeshBlock_t      *block;     /* the current block */
    u8                  *rec;       /* cursor in the records */
} tmdConv_t;

extern tmdConv_t        *tmdConv;   // the work area (a .sbss common this unit reaches through $gp)

/* ===== The monsters' AI ===== */

// A monster's AI handler (invented name, R7): monsterAiFns, by the monster kind's ai; 1
// when it picked the command itself
typedef s32 (*monsterAiFn_t)( btlCtx_t *ctx, btlUnit_t *unit );

// this unit's .data, in order (invented names, R7)
extern RECT                 btlForceWinRects[];     // empty: the Force window has no panels
extern menuWindowHandler_t  btlForceWinHandlers[6]; // the Force window's handlers (WINMSG_*)
extern monsterAiFn_t        monsterAiFns[10];       // Btl_RunMonsterAi
extern u8   autoArmOrder[];         // Rudy's ARMs by kind (armNames id), in the order the Auto
                                    // Battle tries them; 0xFF ends (Btl_ListAutoArms)
extern u8   autoFastDrawOrder[][3]; // Jack's Fast Draws by kind (fastDrawNames), two orders
                                    // (Btl_ListAutoFastDraws picks one) and the target bits of the
                                    // row; 0xFF ends
extern u8   autoSpellOrder[][4];    // Cecilia's attack spells (spellNames id) by rows, four
                                    // orders (Btl_ListAutoSpells picks one); 0xFF ends
extern u8   D_800CA5E8[];           // spell ids (spellNames), 0xFF ends; no user found
extern s16  rudyDefendPcts[6];      // per plan: the HP percentage at which Rudy defends, 0 never
                                    // (Btl_RudyAutoDefend; as btl_auto_cecilia's ceciliaDefendPcts)
extern s16  rudyHealPcts[5][3];     // per plan and character id: the HP percentage at which Rudy
                                    // heals that member, 0 never (Btl_RudyAutoRecover)
extern u8   rudyBalancedMasks[];    // the target bits Btl_RudyBalanced scans by; unsized: GCC
                                    // puts it in .data
extern s16  jackDefendPcts[6];      // as rudyDefendPcts, for Jack (Btl_JackAutoDefend)
extern s16  jackHealPcts[5][3];     // as rudyHealPcts, for Jack (Btl_JackAutoRecover)
extern u8   jackBalancedMasks[];    // as rudyBalancedMasks (Btl_JackBalanced)

// this unit's .sdata: the order in which Rudy and Jack look after the party (character ids;
// Btl_RudyAutoRecover puts Jack and Cecilia in a random order; as btl_auto_cecilia's
// ceciliaHealOrder)
extern s16  rudyHealOrder[4];
extern s16  jackHealOrder[4];

// this unit's .bss: the current monster's rates (Btl_LoadMonsterAi), which the AI handlers raise
extern s32  aiSkillRates[8];        // btlMonster_t skillRates
extern u8   aiRunRates[2];          // btlMonster_t runRates

// the empty panel list of the Force window (a zero-length list at the address of btl_uppereffect's
// first .sbss variable, the colour effectLightColor)
extern menuPanel_t   btlForceWinPanels[];

// read only by this unit's C so far (owners open)
extern s16  forcedEnemySkill;       // a skill every monster uses while it is set (< 0 for none),
                                    // loaded with a new game (fld_player)

//
// btl_auto.c (the function names are invented, R7)
//

/* ===== The battle menu's Force window ===== */

void Btl_ForceWinOpen( menuWindow_t *win );
void Btl_ForceWinClose( menuWindow_t *win );
s32  Btl_ForceWinUpdate( menuWindow_t *win );
void Btl_ForceWinDraw( menuWindow_t *win, u_long *ot );
void Btl_ForceWindow( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 );

/* ===== The TMD converter ===== */

void Btl_TmdConvBegin( void );
void Btl_TmdConvCount( void );
u16  Btl_TmdMoveTPage( u16 tpage, s16 x, s16 y );
u16  Btl_TmdMoveClut( u16 tpage, u16 clut, s16 x, s16 y );
void Btl_TmdConvF3( s32 code );
void Btl_TmdConvFT3( s32 code );
void Btl_TmdConvG3( s32 code );
void Btl_TmdConvGT3( s32 code );
void Btl_TmdConvPrims( void );
s32  Btl_ConvertTmd( u8 **normals, u_long *tmd, u8 *out, tmdConv_t *conv, s16 tpx, s16 tpy,
                     s16 clutx, s16 cluty );

/* ===== The monsters' AI ===== */

s32  Btl_CanPaySpell( btlUnit_t *unit, s32 id );
void Btl_PickMonsterSkill( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_LoadMonsterAi( btlUnit_t *unit );
s32  Btl_PartyOutlevels( u8 ownLevel, u8 by );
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
s32  Btl_TargetMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit );  // no return of its own (R36)

/* ===== The Auto Battle: lists and helpers ===== */

s32  Btl_ListAutoArms( s32 mask );
s32  Btl_FindAutoArm( s32 id );
s32  Btl_ListAutoFastDraws( s32 mask );
s32  Btl_FindAutoFastDraw( s32 id );
s32  Btl_ListAutoSpells( s32 mask );
s32  Btl_FindAutoSpell( s32 id );
s32  Btl_GetRuneIndex( btlUnit_t *unit );
s32  Btl_FindAutoItem( s32 id );
s32  Btl_GetAutoForce( btlUnit_t *unit, s32 known, s32 level );
s32  Btl_AutoUseItem( btlCtx_t *ctx, s32 member, s32 which, s32 group, s32 id, s32 item );
s32  Btl_AutoHealBerry( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                        s32 plan, s32 ret );
s32  Btl_AutoHealBerryDefense( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                               s32 plan, s32 ret );
s32  Btl_AutoHealBerryReserve( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                               s32 plan, s32 ret );
s32  Btl_AutoHealBerryByPlan( btlCtx_t *ctx, btlUnit_t *target, s32 member, s32 id, s32 which,
                              s32 plan, s32 ret );
s32  Btl_AutoLoveRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which, s32 plan,
                       s32 ret );
s32  Btl_AutoLifeRune( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which, s32 plan,
                       s32 ret );
s32  Btl_AutoHealRunes( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 id, s32 which, s32 plan,
                        s32 ret );
void func_800995D0( void );
s32  Btl_AutoTurn( btlCtx_t *ctx, btlUnit_t *unit );       // no return of its own (R36)
s32  Btl_PickAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );    // no return of its own (R36)

/* ===== Rudy's Auto Battle ===== */

s32  Btl_RudyAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudySurvival( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_RudyReserve( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_RudyAutoTurn( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_RudyAutoCmd( btlCtx_t *ctx, btlUnit_t *unit );

/* ===== Jack's Auto Battle (the rest is btl_auto_jack's) ===== */

s32  Btl_JackAutoDefend( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackAutoRecover( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s16  Btl_CheckFastDrawTarget( btlCtx_t *ctx, btlUnit_t *unit, s16 id );
s32  Btl_JackAllOut( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
s32  Btl_JackBalanced( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );
void Btl_JackDefense( btlCtx_t *ctx, btlUnit_t *unit, s32 member, s32 which, s32 arg4 );

#endif /* MAIN_BTL_AUTO_H */
