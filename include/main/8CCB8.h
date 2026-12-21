// 8CCB8.h -- what 8CCB8.c defines

#ifndef MAIN_8CCB8_H
#define MAIN_8CCB8_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"
#include "main/menu_window.h"
#include "main/13CAC.h"          // lineF5_t, setLineF5

// An effect's arguments (0x14 bytes; invented names, R7): btlEffectArgs[i] belongs to effect
// record i of btlEffects (a .bss common, owner open). The spawners fill it (8CCB8, the overlays'
// func_8017C070), the effect handlers read it
typedef struct {
    btlUnit_t           *unit;      /* the unit the effect comes from */
    btlUnit_t           *target;    /* its target */
    s32                 flags;      /* the spawn flags (btlSpawn_t.flags in the overlays) */
    s32                 arg;        /* read as a word by the battle overlays */
    s32                 arg2;       /* a word: every battle-overlay access is lw/sw (cdef04,
                                       cdef06, cdef08, cdef09); main does not touch it */
} btlEffectArg_t;

extern btlEffectArg_t btlEffectArgs[32];

// the handlers of the kinds of party unit 0's command (armFns): kind, its list slot i, the
// target's group and slot, n tries.
// RULE-EXCEPTION: R25, no parameter list: Btl_FireArm calls the handlers with those six
// arguments, Game_UseArm with two (kind, target)
typedef s32 (*UnkItemFn_800CA690)();

// the handlers of the items by id (fastDrawFns): id, arg2, the target's group and slot.
// RULE-EXCEPTION: R25, no parameter list: Btl_UseFastDraw calls them with five arguments,
// Game_UseFastDraw with two (id, target)
typedef s32 (*UnkItemFn_800CA6C4)();

// the handlers of enemySkillFns and guardianFns, by id: unit acts with id on the unit of group and
// slot (placeholder name, R7)
typedef s32 (*UnkUnitFn_800CA72C)( btlUnit_t *unit, s32 id, s32 group, s32 slot );

// the handlers of the effect records by kind (Btl_RunUpperEffects), as 7762C's btlEffectFns below 100
typedef void (*UnkEffectFn_800A1F24)( btlCtx_t *ctx, btlEffect_t *rec );

// .data
extern s8               armLuckBonus[8];      // added to a chance, by unit 0's stats[STAT_LUCK]
extern UnkItemFn_800CA690 armFns[8];  // by kind (Btl_FireArm)
extern s8               fastDrawLuckBonus[8];      // the same, by unit 1's stats[STAT_LUCK]
extern s16              trumpCardPowers[6];      // Btl_FastDrawHitSonicBuster's amount for id 15, by trumpCardLevel
extern UnkItemFn_800CA6C4 fastDrawFns[16]; // by id (Btl_UseFastDraw)
extern u8               pickpocketItems[16];     // the entry ids Btl_SkillPickpocket can steal
extern s16              gasCloudStates[8];      // the bits Btl_SkillGasCloud tries (7 used)
extern s16              shriekStates[4];      // the bits Btl_SkillShriek tries
extern UnkUnitFn_800CA72C enemySkillFns[41]; // by command id (Btl_UseEnemySkill)
extern UnkUnitFn_800CA72C guardianFns[21]; // by command id mod 21 (Btl_SummonGuardian)
extern s32              elementBurstFrames[8];      // per bit of Btl_StartElementBurst's bits
extern UnkEffectFn_800A1F24 btlUpperEffectFns[11]; // kinds 100..110, this unit's
extern UnkEffectFn_800A1F24 btlOverlayEffectFns[82]; // kinds 1500.., the battle overlays' (0x8017C000)
extern RECT             D_800CAC6C[3];      // the rects of the panels D_80114DF0 (Menu_InitScreens)

// .sdata
extern s16              trumpCardLevel;
extern s16              slashRaveHits;         // Btl_RollSlashRaveHit's count, up to 10
extern RECT             D_800D28DC;         // the rects of Menu_InitScreens
extern RECT             D_800D28E4;
extern RECT             D_800D28EC;
extern RECT             D_800D28F4;
extern RECT             D_800D28FC;
extern RECT             D_800D2904;
extern RECT             D_800D290C;
extern RECT             D_800D2914;
extern RECT             D_800D291C;
extern RECT             D_800D2924;

// the battle overlays' effect handler tables, one per hundred kinds from 200 (Btl_RunUpperEffects): each
// at a fixed address in the overlay that holds those kinds (config/symbols.main.txt)
extern UnkEffectFn_800A1F24 D_8017DE40[100];
extern UnkEffectFn_800A1F24 D_8017CA88[100];
extern UnkEffectFn_800A1F24 D_8017FCAC[100];
extern UnkEffectFn_800A1F24 D_8017F974[100];
extern UnkEffectFn_800A1F24 D_8017F6EC[100];
extern UnkEffectFn_800A1F24 D_8017D708[100];
extern UnkEffectFn_800A1F24 D_80181474[100];
extern UnkEffectFn_800A1F24 D_80180538[100];
extern UnkEffectFn_800A1F24 D_80180B60[100];
extern UnkEffectFn_800A1F24 D_80180B10[100];
extern UnkEffectFn_800A1F24 D_8017DCE0[100];
extern UnkEffectFn_800A1F24 D_80182440[100];
extern UnkEffectFn_800A1F24 D_80180CCC[100];

// .bss commons the menu block sets up (owners open; UT0.OVR's Card_DrawFileScreen draws them)
extern POLY_G4          D_8011FAA8[2];      // a colour square, per frame
extern lineF5_t         D_80113630[2][2];   // outlines, per frame

// .bss
extern s32              screenArgs[5];      // the menu stack's second argument per level (the
                                            // menu ids are 11D28's screenStack); a byte

// Main's view of the UT0.OVR menu functions the menu stack runs (the prototypes of
// include/ut0/ut0.h, which declares them for the overlay's own units)
void Card_DrawFileScreen( u_long *ot, s32 buf );
void Card_OpenFileScreen( void );
void Card_CloseFileScreen( void );
void Card_FileScreenFrame( s32 pad );
void Card_DrawSaveScreen( u_long *ot, s32 buf );
void Card_OpenSaveScreen( u8 mode );
void Card_CloseSaveScreen( void );
void Card_SaveScreenFrame( s32 pad );
void Menu_DrawIconEditor( u_long *ot, s32 buf );
void Menu_OpenIconEditor( void );
void Menu_IconEditorFrame( s32 pad );
void Menu_DrawWindowEditor( u_long *ot, s32 buf );
void Menu_OpenWindowEditor( void );
void Menu_WindowEditorFrame( s32 pad );
void Menu_CloseIconEditor( void );
void Menu_CloseWindowEditor( void );

// the menu block from Menu_InitScreens: its panels and the file and card of the load and save menus,
// which UT0.OVR uses as well (.sbss/.bss commons, owners open; Menu_InitScreens reaches
// saveSlot and saveCard through $gp, so the unit that holds it defines them)
extern s16              saveSlot;           // the file of the menus (ut0's 5A48)
extern s16              saveCard;           // and the card
extern menuPanel_t       D_800DFE48;
extern menuPanel_t       D_800DFE60;
extern menuPanel_t       D_800DFE80;
extern DR_MODE          D_800DFF28[2];      // the mode of UT0.OVR's colour square, per frame
                                            // (Card_DrawFileScreen); main has no user. It follows
                                            // 41554's glyph shadow D_800DFE98, whose 0x90
                                            // bytes (glyphH * 9) end here
extern menuPanel_t       D_800E0560;
extern menuPanel_t       D_80104420;
extern menuPanel_t       D_80104440;
extern menuPanel_t       D_80114DF0[3];
extern menuPanel_t       D_8012DB20;
extern menuPanel_t       D_8012DB78;
extern menuPanel_t       D_8012DB90;
extern menuPanel_t       D_8012F2A8;

//
// 8CCB8.c
//
// RULE-EXCEPTION: R25, Btl_GetArmBulletsLeft (u16) has no declaration: 6C9EC's func_8007E340
// returns its result without masking it, as an undeclared (int) call
u16  Btl_UseArmBullet( btlCtx_t *ctx );            // returns the count left
s32  Btl_RollArmShot( btlCtx_t *ctx, btlUnit_t *target, s32 i );
// the handlers listed by armFns, by kind (Btl_FireArm)
s32  Btl_ArmHit( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  Btl_ArmHitRocket( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  Btl_ArmChance( btlCtx_t *ctx, s32 range, s32 chance );
s32  Game_UseArm( void );         // the armFns handler of the menu's kind
s32  Btl_FireArm( btlCtx_t *ctx, s32 slot, s32 n );
fastDrawDef_t *Btl_GetFastDrawDef( s32 id );
s32  Game_IsFastDrawUsable( s32 id );       // flag 0x1 (in battle) or 0x2 of id's fastDrawDefs record
s32  Game_GetFastDrawTarget( s32 id );
s32  Btl_GetFastDrawClass( s32 id );       // the first byte of id's fastDrawDefs record
                                    // (Btl_GetFastDrawDef)
s32  func_8009E090( s32 id );
s32  Btl_CanPayFastDraw( s32 i );
void Btl_SetTrumpCardLevel( btlCtx_t *ctx, s32 arg1 );          // arg1: Btl_FastDrawTrickster passes 0, unread
s32  Btl_RollSlashRaveHit( btlCtx_t *ctx, s32 tries );
// the handlers listed by fastDrawFns, by id (Btl_UseFastDraw)
s32  Btl_FastDrawHitPsychoCrack( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSonicBuster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitHealBlade( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSoulBreaker( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitShadowBind( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitDivideShot( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSlashRave( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Game_UseFastDraw( void );         // the fastDrawFns handler of the menu's id
s32  Btl_PayFastDraw( btlUnit_t *unit, s32 i );
s32  Btl_FastDrawChance( btlCtx_t *ctx, s32 range, s32 chance );
s32  Btl_FastDrawDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
s32  Btl_FastDrawFullDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
s32  Btl_UseFastDraw( btlCtx_t *ctx );            // the last handler's result
enemySkillDef_t *Btl_GetEnemySkillDef( s32 id );
s32  func_8009EED4( s32 id );       // flag 0x1 of id's record
s32  Btl_IsEnemySkillSpell( s32 id );       // flag 0x2 of id's record (Btl_GetEnemySkillDef)
s32  Btl_GetEnemySkillTarget( s32 id );       // bits 2..6 of id's record: the target kinds
// the handlers listed by enemySkillFns, by id: unit acts on the unit of group and slot
s32  Btl_SkillSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
s32  Btl_SkillHit( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillHitNoDefence( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillMaxHpHit( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillMagicHit( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillDisease( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGravityGas( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillParalysis( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillConfusion( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPoison( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillSilence( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFlash( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F62C( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillNone( void );
s32  Btl_SkillBodyPowerSteal( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPowerSurge( void );
s32  Btl_SkillGuard( btlUnit_t *unit );
s32  Btl_SkillGellaEater( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBearHug( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillDangerousObject( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillMindDamage( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillInfraSonic( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGasCloud( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillEmStunner( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillInvade( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFlashBomb( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBladeBreath( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFlyingSaucer( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillForgetfulPollen( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillUncertainTheory( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillDontForgetMe( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillGuiltyBlade( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillKajinEisatsu( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillYashaIchimonji( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFatalBlow( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPhatimasMiracle( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillFreezingZone( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_UseEnemySkill( btlCtx_t *ctx );            // the last handler's result
guardianDef_t *Btl_GetGuardianDef( s32 id );
s32  Btl_SkillShriek( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillUnbalanceZone( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBustis( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
s32  Btl_GuardianAttack( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianDeathRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianCastleRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianLifeRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SummonGuardian( btlCtx_t *ctx );            // the last handler's result
s32  Btl_GetEntryObj( btlEffectEntry_t *entry, btlModel_t **model,
                    btlAnimObj_t **obj );       // 1: the entry is a model, 0: an obj
btlMove_t *Btl_CircleMoveXZ( btlMove_t *move, s32 angle, s32 r );
btlMove_t *Btl_CircleMoveXY( btlMove_t *move, s32 angle, s32 r );
s32  Btl_AngleToPoint( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  Btl_Bezier( s32 p0, s32 p1, s32 p2, s32 t );
void Btl_FreeEffectObjs( btlEffect_t *effect );
// arg2 is no u8: the callers pass it untruncated (lh of an s16 in Btl_EffectSpiral and Btl_EffectRing,
// lbu + 1 in the battle overlays), where a u8 parameter gives an andi/lbu. guess: s32; an s16
// gives the same bytes at every call and in the body, which stores it as a byte
void Btl_StartPlainEffect( btlCtx_t *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time );
void func_800A1C3C( btlCtx_t *ctx, btlUnit_t *target, btlUnit_t *unit );
s32  Btl_StartUpperEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
void Btl_StartEntryAnim( btlEffectEntry_t *entry, btlAnimObj_t *obj, s32 arg2, s32 arg3 );
s32  Btl_RunUpperEffects( btlCtx_t *ctx );             // the btlEffectList records' handlers; no value
s32  Btl_StartBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                    s32 arg5, s32 arg6 );
s32  Btl_StartFadingBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                    s32 arg5 );
s32  Btl_StartModelBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n );
void func_800A287C( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A28E0( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2968( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_800A29F4( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartSpiral( btlCtx_t *ctx, btlUnit_t *unit, s32 id );                 // id: not read (func_800846F4 passes the command's entry)
void func_800A2D5C( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartElementBurst( btlCtx_t *ctx, btlUnit_t *unit, u8 bits );
s32  Btl_StartRing( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3 );
void func_800A2BBC( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2C08( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2E04( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartAbsorbEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A2E80( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartReflectEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartAwakenEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A32A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartDummyDollEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_800A34B0( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_EffectPlain( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_StartFadeOut( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_ScatterEntry( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread );
// the handlers of btlUpperEffectFns after Btl_EffectPlain, kinds 101..110
void Btl_EffectBurst( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectModelBurst( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSpiral( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectAwaken( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectReflect( btlCtx_t *ctx, btlEffect_t *rec );
void *Menu_GetScreenImage( s32 i );
void Menu_InitScreens( void );
void Menu_EnterScreen( s16 arg0, u8 arg1, u8 arg2 );
void Menu_LeaveScreen( void );
s32  Menu_ScreenInput( s32 pad );
void Menu_DrawScreen( u_long **ot, s32 buf );
void *func_800A72C0( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_8CCB8_H */
