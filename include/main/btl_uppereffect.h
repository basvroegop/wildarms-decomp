// btl_uppereffect.h -- what btl_uppereffect.c defines

#ifndef MAIN_BTL_UPPEREFFECT_H
#define MAIN_BTL_UPPEREFFECT_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"
#include "main/menu_window.h"
#include "main/fld_layer.h"          // lineF5_t, setLineF5

// An effect's arguments (0x14 bytes; invented names, R7): btlEffectArgs[i] belongs to effect record
// i of btlEffects (a .bss common, owner open). The spawners fill it (btl_uppereffect, the overlays'
// Btl_SpawnEffects), the effect handlers read it
typedef struct {
    btlUnit_t           *unit;      /* the unit the effect comes from */
    btlUnit_t           *target;    /* its target */
    s32                 flags;      /* the spawn flags (btlSpawn_t.flags in the overlays) */
    s32                 arg;        /* read as a word by the battle overlays */
    s32                 arg2;       /* a word: every battle-overlay access is lw/sw (cdef04,
                                       cdef06, cdef08, cdef09); main does not touch it */
} btlEffectArg_t;

extern btlEffectArg_t btlEffectArgs[32];

// The skill handlers (invented names, R7). The ARMs' (armFns, by ARM id: armNames) take the ARM
// id, its list slot i, the target's group and slot and n shots; the Fast Draws' (fastDrawFns, by
// kind: fastDrawNames) the kind, the list slot, the target's group and slot.
// RULE-EXCEPTION: R25, no parameter list: Btl_FireArm calls the ARM handlers with six arguments,
// Btl_UseFastDraw the Fast Draw handlers with five, Game_UseArm and Game_UseFastDraw both with two
// (id, target)
typedef s32 (*armFn_t)();
typedef s32 (*fastDrawFn_t)();

// an enemy skill handler (enemySkillFns, by enemySkillNames id) or a Guardian handler
// (guardianFns, by rune index): unit acts with id on the unit of group and slot (invented names,
// R7)
typedef s32 (*skillFn_t)( btlUnit_t *unit, s32 id, s32 group, s32 slot );

// an effect handler of the kinds from 100 (Btl_RunUpperEffects), as btl_spellcmd's btlEffectFns
// below 100 (invented name, R7)
typedef void (*btlEffectFn_t)( btlCtx_t *ctx, btlEffect_t *rec );

// The menu screens of the screen stack (Menu_EnterScreen, by screenStack entry; invented names, R7,
// only where the screen's functions say what it is: UT0.OVR's card screens and editors, menu_name's
// name entry, menu_shop's shops, menu_controller's button configuration, the "Magic Map" and
// menu_saver's two)
#define MSCREEN_CARD_FILES      1       // Card_OpenFileScreen (UT0.OVR)
#define MSCREEN_NAME            2       // the name entry (menu_name)
#define MSCREEN_SHOP_BUY        3       // Menu_ShopBuyInput (menu_shop)
#define MSCREEN_SHOP_SELL       4       // Menu_ShopSellInput (menu_shop)
#define MSCREEN_ICON_EDITOR     5       // Menu_OpenIconEditor (UT0.OVR)
#define MSCREEN_WINDOW_EDITOR   6       // Menu_OpenWindowEditor (UT0.OVR)
#define MSCREEN_ARM_UPGRADE     7       // Menu_ArmUpgradeInput (menu_shop)
#define MSCREEN_MAGIC_GUILD     8       // Menu_MagicGuildInput (menu_shop): binding spells
#define MSCREEN_CARD_SAVE       9       // Card_OpenSaveScreen (UT0.OVR); its argument SAVEMODE_*
#define MSCREEN_RELOAD          10      // Menu_ReloadInput (menu_shop): "Reload the ammunition?"
#define MSCREEN_CONTROLLER      11      // "Controller Config." (menu_controller): the option
                                        // "Controller"
#define MSCREEN_MAGIC_MAP       12      // opened by Game_UseMagicMap (Menu_DrawMagicMap,
                                        // menu_controller; menu_saver's Menu_OpenMagicMap)
#define MSCREEN_SAVER           13      // the screen saver (menu_saver): main() at saverDelay
#define MSCREEN_BEST_RUNNERS    14      // "Best 5 Runners!!" (menu_saver)

// what MSCREEN_CARD_SAVE is opened for: its first argument, saveScreenMode (invented names, R7).
// The last item of each menu opens MSCREEN_CARD_FILES
#define SAVEMODE_START          0       // the start of the game: load, or a new game
#define SAVEMODE_SAVE           1       // a script (Fld_ScrScreen): save
#define SAVEMODE_LOAD           2       // the main menu's Options: load

// .data (still asm)
extern s8               armLuckBonus[8];        // added to an ARM's chance, by Rudy's luck
                                                // (STAT_LUCK, "WORST" .. "BEST": -20 .. 20)
extern armFn_t          armFns[8];              // by ARM id (Btl_FireArm)
extern s8               fastDrawLuckBonus[8];   // the same for a Fast Draw, by Jack's luck
extern s16              trumpCardPowers[6];     // the power of "Trump Card" by trumpCardLevel
                                                // (1000 for Jack's hp below a tenth)
extern fastDrawFn_t     fastDrawFns[16];        // by Fast Draw kind (Btl_UseFastDraw)
extern u8               pickpocketItems[16];    // the items "Pickpocket!" can take
extern s16              gasCloudStates[8];      // the states "Gas Cloud!" tries (7 used)
extern s16              shriekStates[4];        // the states "Shriek!" tries
// by enemy skill id (Btl_UseEnemySkill; the 214 entries of enemySkillNames, 0x358 bytes: the asm
// labels D_800CA7D0 and D_800CA968 inside it are rsin's and rcos's offset bases, not objects)
extern skillFn_t        enemySkillFns[214];
extern skillFn_t        guardianFns[RUNE_COUNT];  // by rune index (Btl_SummonGuardian)
extern s32              elementBurstFrames[8];  // the model frame by element bit
                                                // (Btl_StartElementBurst)
extern btlEffectFn_t    btlUpperEffectFns[11];  // kinds 100..110, this unit's
extern btlEffectFn_t    btlOverlayEffectFns[82];  // kinds 1500.., the Guardians' (cdgd00..20):
                                                  // each header names its overlay's kinds
extern RECT             startCharRects[3];  // the rects of the panels startCharPanels
                                            // (Menu_InitScreens)

// .sdata
extern s16              trumpCardLevel;     // 0..4 by Jack's hp (Btl_SetTrumpCardLevel)
extern s16              slashRaveHits;      // the hits of "Slash Rave" (Btl_RollSlashRaveHit),
                                            // up to 10
extern RECT             editorTileRect;     // the rects of Menu_InitScreens
extern RECT             editorPickRect;
extern RECT             editorFrameRect;
extern RECT             cardAskRect;
extern RECT             cardOneRect;
extern RECT             cardTwoRect;
extern RECT             cardIconsRect;
extern RECT             saveSlotsRect;
extern RECT             saveInfoRect;
extern RECT             saveAskRect;

// the battle overlays' effect handler tables, one per hundred kinds from 200 (Btl_RunUpperEffects):
// each at a fixed address in the overlay that holds those kinds (config/symbols.main.txt)
extern btlEffectFn_t cdef06EffectFns[100];
extern btlEffectFn_t cdef04EffectFns[100];
extern btlEffectFn_t cdef07EffectFns[100];
extern btlEffectFn_t cdef08EffectFns[100];
extern btlEffectFn_t cdef10EffectFns[100];
extern btlEffectFn_t cdef11EffectFns[100];
extern btlEffectFn_t cdef05EffectFns[100];
extern btlEffectFn_t cdef00EffectFns[100];
extern btlEffectFn_t cdef02EffectFns[100];
extern btlEffectFn_t cdef09EffectFns[100];
extern btlEffectFn_t cdef12EffectFns[100];
extern btlEffectFn_t cdef03EffectFns[100];
extern btlEffectFn_t cdef01EffectFns[100];

// .bss commons the menu screens set up (owners open; UT0.OVR's Card_DrawFileScreen draws them)
extern POLY_G4          cardBackdrops[2];   // a colour square, per frame
extern lineF5_t         cardFrames[2][2];   // outlines, per frame

// .bss
extern s32              screenArgs[5];      // the screen stack's second argument per level (the
                                            // screen ids are screenStack, gfx_screen.h); a byte

// Main's view of the UT0.OVR menu functions the screen stack runs (the prototypes of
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

// the panels of the menu screens (Menu_InitScreens) and the file and card of the load and save
// screens, which UT0.OVR uses as well (.sbss/.bss commons, owners open; Menu_InitScreens reaches
// saveSlot and saveCard through $gp, so the unit that holds it defines them)
extern s16              saveSlot;           // the file of the screens (ut0's card_savescreen)
extern s16              saveCard;           // and the card
extern menuPanel_t       saveSlotsPanel;
extern menuPanel_t       saveInfoPanel;
extern menuPanel_t       saveAskPanel;
extern DR_MODE          cardBackdropModes[2];  // the mode of UT0.OVR's colour square, per frame
                                            // (Card_DrawFileScreen); main has no user. It follows
                                            // menu_window's glyph shadow glyphShadow, whose 0x90
                                            // bytes (glyphH * 9) end here
extern menuPanel_t       cardAskPanel;
extern menuPanel_t       cardOnePanel;
extern menuPanel_t       cardTwoPanel;
extern menuPanel_t       startCharPanels[3];
extern menuPanel_t       editorTilePanel;
extern menuPanel_t       editorPickPanel;
extern menuPanel_t       editorFramePanel;
extern menuPanel_t       cardIconsPanel;

//
// btl_uppereffect.c
//
/* ARMs */
// RULE-EXCEPTION: R25, Btl_GetArmBulletsLeft (u16) has no declaration: btl_unit's
// Btl_CanAffordSkill returns its result without masking it, as an undeclared (int) call
u16  Btl_UseArmBullet( btlCtx_t *ctx );            // returns the count left
void func_8009D950( void );                         // empty
void func_8009D958( void );                         // empty
s32  Btl_ArmChance( btlCtx_t *ctx, s32 range, s32 chance );
s32  Btl_RollArmShot( btlCtx_t *ctx, btlUnit_t *target, s32 i );   // -1: a miss
// armFns handlers (Btl_FireArm)
s32  Btl_ArmHit( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  Btl_ArmHitRocket( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  Game_UseArm( void );                           // no value (falls off the end)
s32  Btl_FireArm( btlCtx_t *ctx, s32 slot, s32 n );

/* Fast Draws */
fastDrawDef_t *Btl_GetFastDrawDef( s32 id );
s32  Game_IsFastDrawUsable( s32 id );   // flag 0x1 (RUNF_BATTLE) or 0x2 of the record
s32  Game_GetFastDrawTarget( s32 id );
s32  Btl_GetFastDrawClass( s32 id );    // the first byte of id's fastDrawDefs record
s32  Btl_GetFastDrawHitChance( s32 id );           // its hitChance
s32  Btl_CanPayFastDraw( s32 i );
s32  Btl_PayFastDraw( btlUnit_t *unit, s32 i );
void func_8009E154( void );                         // empty
void func_8009E15C( void );                         // empty
s32  Btl_FastDrawChance( btlCtx_t *ctx, s32 range, s32 chance );
s32  Btl_FastDrawDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
s32  Btl_FastDrawFullDamage( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
void Btl_SetTrumpCardLevel( btlCtx_t *ctx, s32 arg1 );  // arg1: Btl_FastDrawTrickster passes 0,
                                                        // unread
s32  Btl_RollSlashRaveHit( btlCtx_t *ctx, s32 tries );
// fastDrawFns handlers (Btl_UseFastDraw)
s32  Btl_FastDrawHitPsychoCrack( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSonicBuster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitHealBlade( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitTrickster( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitDivideShot( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSoulBreaker( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitShadowBind( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Btl_FastDrawHitSlashRave( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  Game_UseFastDraw( void );                      // no value (falls off the end)
s32  Btl_UseFastDraw( btlCtx_t *ctx );              // the last handler's result

/* Enemy skills */
enemySkillDef_t *Btl_GetEnemySkillDef( s32 id );
s32  func_8009EED4( s32 id );           // flag 0x1 of id's record
s32  Btl_IsEnemySkillSpell( s32 id );   // flag 0x2 of id's record
s32  Btl_GetEnemySkillTarget( s32 id ); // bits 2..6 of id's record: the target kinds
s32  Btl_SkillSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
// enemySkillFns handlers (Btl_UseEnemySkill)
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
s32  Btl_SkillSetBadOmen( btlUnit_t *unit, s32 id, s32 group, s32 slot );    // in no table
s32  Btl_SkillNone( void );
s32  Btl_SkillPowerSurge( void );
s32  Btl_SkillBodyPowerSteal( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillPickpocket( btlUnit_t *unit, s32 id, s32 group, s32 slot );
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
s32  Btl_SkillShriek( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillUnbalanceZone( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SkillBustis( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_UseEnemySkill( btlCtx_t *ctx );            // the last handler's result

/* Guardians */
guardianDef_t *Btl_GetGuardianDef( s32 id );
s32  Btl_GuardianSetState( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
// guardianFns handlers (Btl_SummonGuardian)
s32  Btl_GuardianAttack( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianDeathRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianCastleRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianLifeRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_GuardianLoveRune( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Btl_SummonGuardian( btlCtx_t *ctx );           // the last handler's result

/* Effects from kind 100: entries, helpers and the runner */
s32  Btl_GetEntryObj( btlEffectEntry_t *entry, btlModel_t **model,
                      btlAnimObj_t **obj );         // 1: the entry is a model, 0: an obj
void Btl_StartEntryAnim( btlEffectEntry_t *entry, btlAnimObj_t *obj, s32 arg2, s32 arg3 );
void Btl_FreeEffectObjs( btlEffect_t *effect );
btlMove_t *Btl_CircleMoveXZ( btlMove_t *move, s32 angle, s32 r );
btlMove_t *Btl_CircleMoveXY( btlMove_t *move, s32 angle, s32 r );
s32  Btl_AngleToPoint( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  Btl_Bezier( s32 p0, s32 p1, s32 p2, s32 t );
// arg2 is no u8: the callers pass it untruncated (lh of an s16 in Btl_EffectSpiral and
// Btl_EffectRing, lbu + 1 in the battle overlays), where a u8 parameter gives an andi/lbu. guess:
// s32; an s16 gives the same bytes at every call and in the body, which stores it as a byte
void Btl_StartPlainEffect( btlCtx_t *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time );
void Btl_FlinchTargetBy( btlCtx_t *ctx, btlUnit_t *target, btlUnit_t *unit );
s32  Btl_StartUpperEffect( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
s32  Btl_RunUpperEffects( btlCtx_t *ctx );          // no value (falls off the end)

/* Effects from kind 100: their starters */
s32  Btl_StartBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                     s32 arg5, s32 arg6 );
s32  Btl_StartFadingBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                           s32 arg5 );
s32  Btl_StartModelBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n );
s32  Btl_StartScatteredBurst( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                              s32 arg5, s32 arg6 );
void Btl_StartRudyFinish( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartJackFinish( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartCeciliaFinish( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartRunFailedMark( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartRing( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3 );
void Btl_StartCastRing( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_StartAbsorbableCastRing( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2C54( void );                         // empty
s32  Btl_StartSpiral( btlCtx_t *ctx, btlUnit_t *unit, s32 id );    // id: not read
                                                    // (Btl_PartyUseItem passes the command's entry)
void Btl_StartHitBurst( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartElementBurst( btlCtx_t *ctx, btlUnit_t *unit, u8 bits );
void Btl_StartCriticalBurst( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartEnterEffect( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartAbsorbEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartReflectEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartAwakenEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A32A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  Btl_StartDummyDollEffect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_800A34B0( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_StartFadeOut( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

/* Effects from kind 100: the handlers (btlUpperEffectFns, kinds 100..110) */
void Btl_EffectPlain( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_ScatterEntry( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread );
void Btl_EffectBurst( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectModelBurst( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectSpiral( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectRing( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectAbsorb( btlCtx_t *ctx, btlEffect_t *rec );          // no value (falls off the end)
void Btl_EffectAwaken( btlCtx_t *ctx, btlEffect_t *rec );
void Btl_EffectReflect( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectDummyDoll( btlCtx_t *ctx, btlEffect_t *rec );       // no value (falls off the end)
void func_800A5AC4( btlCtx_t *ctx, btlEffect_t *rec );
s32  Btl_EffectFadeOut( btlCtx_t *ctx, btlEffect_t *rec );         // no value (falls off the end)

/* Menu screens */
void *Menu_GetScreenImage( s32 i );
void Menu_InitScreens( void );
void Menu_EnterScreen( s16 id, u8 arg1, u8 arg2 );   // id: MSCREEN_*
void Menu_LeaveScreen( void );
s32  Menu_ScreenInput( s32 pad );
void Menu_DrawScreen( u_long **ot, s32 buf );
void *Menu_PrintDebug( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_BTL_UPPEREFFECT_H */
