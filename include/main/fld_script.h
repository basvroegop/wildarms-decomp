// fld_script.h -- what fld_script.c defines: the character, entry and list helpers (signatures from
// the call sites)

#ifndef MAIN_FLD_SCRIPT_H
#define MAIN_FLD_SCRIPT_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/fld_actor.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

extern s8               conditionSteps[3][16];  // .data (still asm): Game_RaiseLevelStats's
                                            // condition steps, by row (condition at 4, at 0, else)
extern s16              radarOffsetX[20];   // .data (still asm): x and z offsets of the 20
extern s16              radarOffsetZ[20];   // effects Fld_RunTool starts around the leader
extern RECT             textPanelRects[];   // .data: the text box panel rects (menu_window); [3]
                                            // the choice panel's, [4]..[6] infoPanel's ([4] and [5]
                                            // the timer without and with tenths)
extern s32              pushFrames;
extern s32              viewZoomTarget;     // what viewZoom moves towards (Fld_StepViewZoom)
extern s16              stateWalkX;         // the distance walked since the last step (32)
extern s16              stateWalkZ;         // and up to four steps (Fld_CountSteps, for the
extern s16              stateWalkSteps;     // states and accessories that work per step)
extern s32              currentArea;         // returned by Fld_GetArea, -1 for none
extern s32              nextArea;
extern s32              areaGlow;
extern s32              leavingArea;         // set by Fld_MarkActorsLeaving (fld_actor)
extern s32              resetAreaMove;      // Fld_UpdateArea ends the change of area with
                                            // Fld_ResetAreaMove
extern s16              scriptWait;         // .sbss common: what Fld_ScrWait waits for: frames
                                            // left, or a kind below 0
extern s32              breakSound;         // .sbss common: the sound of the next Fld_BreakActor
                                            // (Fld_ScrSound), -1 for 44
// .sbss commons this unit reaches through $gp (fld_effect reaches some of them absolutely); cleared
// together by Fld_ResetTools: the counters of Fld_RunTool's actions, after the tools of toolNames
// (invented names, R7)
extern s16              gloveTouched;       // also fld_leaderanim: 1 + the actor the leader
                                            // touched as the P-Glove struck
extern s16              watchTime;          // frames until the Watch starts its script
extern s16              tearDropCount;      // the FLDFX_TEAR drops still falling (fld_effect)
extern s16              radarRunning;       // the FLDFX_RADAR sparks still run (fld_effect)
extern s16              skatesIndex;        // the number of the effect being started, for its
                                            // start handler (fld_effect): of the Skates,
extern s16              gloveTime;          // frames the P-Glove swings; it strikes at 16
extern s16              grappleIndex;       // of the Grapple,
extern s16              lighterTime;        // frames of the Lighter
extern s16              tearTime;           // frames the Tear Drop goes on
extern s16              hanpanIndex;        // of the Hanpan
extern s16              vaseTime;           // cleared as the Vase starts, never read
extern s16              wandTime;           // frames of the Wand; it works at 20
extern s32              areaLeft;           // the current area's tile rectangle: left, top
extern s32              areaTop;            // (Fld_SelectArea; also fld_layer)
extern s32              areaCols;           // columns
extern s32              areaRows;           // rows
extern s32              areaToX;            // where it is placed
extern s32              areaToZ;
extern RECT             *textBoxRects;      // the text box's panel rects (Fld_SetupScriptTextBox)
extern s32              textBoxColour;      // the text box's colour flags
extern s32              textPanelFlags;     // the PANELF_* flags of the text box's panel
                                            // (Fld_ScrPlaceTextBox)
// read only by this unit's C so far (owners open: .sbss commons)
extern s16              scaleY;             // set to 1 by Fld_SetViewSize
extern s16              drawCols;           // the screen's columns + 1 (Fld_SetViewSize)
extern s16              drawRows;           // its rows + 1
extern s16              viewCols;           // its columns
extern s16              scriptScreen;       // the MSCREEN_* screen Fld_ScrOpenMenu opens
extern s16              scriptWaitActor;    // .sbss common defined here: the actor Fld_ScrWait
                                            // waits for
extern s32              flightLevel;        // how high the leader flies: indexes
                                            // flightViews (Fld_StartMap)
extern u8               newGame;            // .sbss common: nonzero clears the flags and script
                                            // variables when a map starts (Fld_StartMap)
extern s32              encounterSound;     // script variable 104: a map sound for the start of a
                                            // battle, 0 for the common one (Fld_RunEncounter)
extern s32              timerSound;         // script variable 105: a map sound each second of the
                                            // on-screen timer, 0 for none (invented names, R7)
// groundAhead: fld_script was compiled against another declaration, a larger object (decision R in
// AGENTS.md): fld_script.c defines GROUND_AHEAD_AS_ARRAY and declares it itself
#ifndef GROUND_AHEAD_AS_ARRAY
extern u16              groundAhead;        // the ground Fld_ReadTileAhead found (fld_effect
                                            // reaches it through $gp)
#endif
extern s16              pendingStartCount;  // .sbss common defined here: how many script
                                            // starts wait (at most 4, Fld_StartActorScript)
extern s32              pendingStartKinds[4];   // the waiting starts: actor kind,
extern s32              pendingStartFlags[4];   // flag to set,
extern fldActor_t       *pendingStartActors[4]; // and actor
extern u8               *mapSoundOffsets;   // .sbss commons defined here: parts of the map data
extern u8               *mapSoundData;      // (Fld_LoadMapData); Sys_GetResource's -9 and -16

// An item handler (the table itemUseFns, by item id: itemNames; invented names, R7): uses item id
// in mode on the character target (-1 for all three); 0 when nothing changed, 1, or 2 once the
// last one is used up (Game_UseUpItem)
typedef s32 (*itemUseFn_t)( s32 id, s32 mode, s32 target );

extern itemUseFn_t      itemUseFns[256];    // .data (still asm): by item id, NULL for an item
                                            // that cannot be used

// A spell handler (the table spellFns, by spell id: spellNames; invented names, R7): casts spell
// id on unit (NULL from the menus, Game_CastSpell); arg2, arg3 are mode and target, or the
// target's group and slot (Btl_CastSpell); 1 in battle
typedef s32 (*spellFn_t)( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );

extern spellFn_t        spellFns[];         // .data (still asm): by spell id, NULL for the
                                            // spells only enemies cast

// a script operator (the table exprOps, indexed by the opcode byte): reads its operands at
// *cursor; set > 0 makes a variable take the value of the expression after it
typedef s32 (*exprOp_t)( u8 **cursor, s32 set );

extern exprOp_t    exprOps[];       // .data (still asm): the script operators

// a script command (the table scriptCmds, indexed by the opcode byte; 41 of them): returns -2 to
// go on with the next opcode, -1 to stop for this frame, or an opcode to run again next frame.
// RULE-EXCEPTION: R25, no parameter list: the commands take ( void ) or ( s32 op ), and
// Fld_RunScript calls every one with the opcode and its pad word
typedef s32 (*scriptCmd_t)();

extern scriptCmd_t   scriptCmds[41];     // .data (still asm): the script commands

// a command's result (Fld_RunScript)
#define SCR_NEXT    -2      // go on with the next opcode
#define SCR_YIELD   -1      // stop for this frame

// the opcodes a command tests: the commands that serve two of them, and the second stage of a
// command that waits (its result, run again next frame)
enum {
    SCR_CLOSE_TEXTBOX = 4,      // Fld_ScrCloseTextBox: close the panel
    SCR_CLOSE_TEXTBOX_WAIT,     // ... then wait for it to close
    SCR_TEXT,                   // Fld_ScrText: start the text
    SCR_TEXT_WAIT,              // ... then follow it and the choice
    SCR_SHOW_ACTOR = 0xF,       // Fld_ScrShowActor
    SCR_HIDE_ACTOR,
    SCR_TINT_SET = 0x19,        // Fld_ScrTint, its flag set
    SCR_TINT_CLEAR = 0x1D       // ... and clear
};

//
// fld_script.c
//
void Fld_StopAtLeader( fldBody_t *body, s32 *dx, s32 *dz );
s32  Fld_MoveAgainstActors( fldBody_t *body, s32 mask, s32 *dx, s32 *dz );   // 1 + the actor hit
void Fld_StartViewZoom( void );
void Fld_ClearViewZoom( void );
void Fld_StepViewZoom( fldBody_t *body );
s32  Fld_TouchActors( gameState_t *game, s32 dir, s32 dx, s32 dz, s32 push );
s32  Fld_FindActorAt( fldBody_t *body );     // 1 + the actor at body's place, or 0
void Menu_SetAutoBattleListLen( s32 slot );
void Menu_DrawCharName( s32 slot );
s32  Menu_FillSkillList( menuWindow_t *win, s32 slot );    // implicit int (no return value)
void Menu_FillItemList( menuWindow_t *win );        // the callee does not read win
void Menu_FillEquipList( menuWindow_t *win, s32 ch, s32 slot );
void Menu_FillHeldItems( void );
void Menu_StoreItemList( void );
void Menu_SortItems( void );
s32  Game_GetCharLook( s32 n );
s32  Menu_WarnColour( s32 value, s32 max, s32 status );   // 2 when value <= max / 10 or status
s32  Menu_CharColour( gameChar_t *ch );           // text colour flags for ch
s32  Menu_ValueColour( s32 value, s32 max );       // text colour of value out of max: 6 at 0, 5 at
                                                // max, 2 at or below a tenth, else textColour
s32  Game_FindItemSlot( s32 id );       // slot of id in gameState.items, or a free one
s32  Game_CountItem( s32 id );          // how many of entry id the list holds
s32  Game_CountEquipped( s32 id );       // equipment slots holding entry id
s32  Game_CanEquip( s32 ch, s32 slot, s32 i );
s32  Game_GetEquipStat( charEquip_t *rec, s32 i, s32 id );
void Game_CalcStats( gameChar_t *ch, s32 slot, s32 list );       // fills statTotals from ch
void Game_RaiseLevelStats( s32 id, s32 level );
s32  Game_AddExp( s32 id, s32 exp );    // levels gained
void Fld_ResetSteps( void );
void Fld_CountSteps( void );
void Game_AddHpMpBonus( gameChar_t *ch, s32 id );
void Game_CalcMaxHpMp( gameChar_t *ch, s32 id, s32 clamp );
void Btl_SyncCharUnit( gameChar_t *ch );
void Game_Equip( gameChar_t *ch, s32 slot, s32 list );
itemDef_t *Game_GetItemDef( s32 id );
s32  Game_IsItemUsable( s32 id );
s32  Game_GetItemTarget( s32 id );
s32  Game_UseUpItem( itemDef_t *rec );
s32  Game_UseCureItem( s32 id, s32 mode, s32 target );    // an itemUseFns handler; reads no mode
s32  Game_UseStatItem( s32 id, s32 mode, s32 target );
s32  Game_UseBulletClip( s32 id, s32 mode, s32 target );
s32  Game_UseSecretSign( s32 id, s32 mode, s32 target );
s32  Game_UseMagicMap( s32 arg0, s32 arg1, s32 arg2 );    // reads no argument
s32  Game_UseGellaCoin( void );         // an itemUseFns handler
s32  Game_UseOcarina( void );         // an itemUseFns handler
s32  func_80047C88( s32 id );       // shaped as an item handler, in no table; no return value
s32  Game_UseLuckyCard( s32 id, s32 arg1, s32 arg2 );
s32  Game_UseSheriffWhop( s32 id, s32 mode, s32 target );
s32  Game_UseItem( void );         // uses the entry of the current list slot
s32  Btl_UseItem( btlCtx_t *ctx, btlUnit_t *unit );                   // the callee does not
                                                                        // read ctx
spellDef_t *Game_GetSpellDef( s32 id );
s32  Game_IsSpellUsable( s32 id );
s32  Game_GetSpellTarget( s32 id );
s32  Game_CanCastSpell( s32 id );
s32  Game_PaySpell( spellDef_t *e );
s32  Btl_AddHp( btlUnit_t *unit, s32 n );
s32  Spell_Curse( btlUnit_t *unit, s32 id );
s32  Spell_Escape( btlUnit_t *unit, s32 id );
s32  Spell_Invisible( btlUnit_t *unit, s32 id );
s32  Spell_Shield( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Protect( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Suction( btlUnit_t *unit, s32 id );
s32  Spell_Hide( btlUnit_t *unit );
s32  Spell_Awaken( btlUnit_t *unit, s32 id );
s32  Spell_Field( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_DarkBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_LightBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Rage( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Reflect( btlUnit_t *unit, s32 id );
s32  Spell_AirScreen( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Quick( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_ArmDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_SlowDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Sleep( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Spell_Analyze( void );
void Btl_ClearBoosts( btlUnit_t *unit );            // clears a fixed set of the unit's state bits
s32  Spell_Dispell( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Spell_Prison( btlUnit_t *unit, s32 id );
s32  Spell_Flash( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_Confusion( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Spell_Silence( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_LifeGuard( btlUnit_t *unit );
s32  Spell_Hyper( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_CounterUp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_AntiMagic( btlUnit_t *unit, s32 id );
s32  Spell_Bomb( btlUnit_t *unit );
s32  Spell_SoulGuard( btlUnit_t *unit, s32 id );
s32  Spell_LockState( btlUnit_t *unit, s32 id );
s32  Spell_DummyDoll( btlUnit_t *unit );
s32  Spell_Eraser( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
s32  Spell_LifeDrain( btlUnit_t *unit, s32 id, s32 group );
s32  Spell_Banish( btlUnit_t *unit, s32 id );
s32  Spell_MpDrain( btlUnit_t *unit, s32 id, s32 group );
s32  Spell_Attack( btlUnit_t *unit );
s32  Spell_TryState( btlUnit_t *unit, s32 id, s32 mode );
s32  Spell_Poison( btlUnit_t *unit, s32 id );
s32  Spell_Nullify( btlUnit_t *unit, s32 id );
s32  Spell_SleepState( btlUnit_t *unit, s32 id );
s32  Spell_ConfusionState( btlUnit_t *unit, s32 id );
s32  Spell_Amnesia( btlUnit_t *unit, s32 id );
s32  Spell_Disease( btlUnit_t *unit, s32 id );
s32  Spell_SilenceState( btlUnit_t *unit, s32 id );
s32  Spell_BadOmen( btlUnit_t *unit, s32 id );
s32  Spell_Heavy( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
void Spell_DownState( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Game_CastSpell( void );          // Game_UseItem for the battle handlers
s32  Btl_IsMagicBlocked( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_CastSpell( btlCtx_t *ctx );            // the last handler's result (the callers drop it)
s32  Spell_AbsorbMp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
void Fld_ResetTools( void );
s32  Fld_StartToolScript( fldPlace_t *rec );
void Fld_StartTool( gameState_t *game, s32 kind );
s32  Fld_RunTool( gameState_t *game, s32 v, s32 *p ); // a step of Fld_RunPlayer's chain
void Fld_SetViewSize( s32 flags );
void Fld_ResetAreaMove( void );
void Fld_LoadMapData( void );
void Fld_StartMap( void );
void Fld_SetupScriptTextBox( void );
s32  Fld_ScrSkipText( void );
void Fld_ScrSkipMoves( void );
s32  Fld_ScrGetActor( void );     // an actor id for Fld_GetActor (the callers do not sign-extend)
s32  Fld_ScrCall( void );
s32  Fld_ScrEnd( void );
s32  Fld_ScrCloseTextBox( s32 op );
s32  Fld_ScrLet( void );
s32  Fld_ScrJump( void );
s32  Fld_ScrBreak( void );
s32  Fld_ScrIf( void );
s32  Fld_ScrWhile( void );
void Fld_SelectArea( s32 area );
void Fld_SaveAreaTiles( s32 n );
void Fld_RestoreAreaTiles( s32 area );
void Fld_CopyAreaTiles( s32 n );
void Fld_ChangeArea( void );
void Fld_UpdateArea( void );
s32  Fld_GetArea( void );
void Fld_PlaceParty( s32 x, s32 z, s32 dir );
void Fld_EnterLeaderRect( s32 op );
s32  func_8004D5E0( s32 arg0 );
s32  Fld_ScrShowActor( s32 op );
s32  Fld_ScrMoves( void );
s32  Fld_ScrScreen( void );
s32  Fld_ScrEncounter( void );
s32  Fld_ScrMapProgram( void );
s32  Fld_ScrTint( s32 op );
s32  Fld_ScrBreakActor( void );
s32  Fld_ScrSetTarget( void );
s32  Fld_ScrSound( void );
s32  Fld_ScrMusic( void );
void Fld_ScrEnding( void );
s32  Fld_ScrSetEntrance( void );
void Fld_ScrRestart( void );
s32  Fld_ScrAnimTile( void );
void Fld_StartActorScript( s32 kind, s32 flag, fldActor_t *actor );
void Fld_StartCommonScript( s32 i );
void Fld_StartMapScript( s32 i );
void Fld_StartTimerScript( void );
s32  Fld_RunScript( s32 pad );
u8   *Fld_MapPtr( u8 *p );
u8   *Fld_ScrTarget( u8 *p );
u8   *Fld_ScrBranch( u8 *p, s32 cond );
s32  Fld_ScrEval( u8 **cursor );      // runs the script opcode at *cursor (exprOps)
s32  Fld_ExprConst( u8 **cursor, s32 set );
s32  Fld_ExprResult( u8 **cursor, s32 set );
s32  Fld_ExprRand( u8 **cursor, s32 set );
s32  Fld_ExprVar( u8 **cursor, s32 set );
void Game_SetFlag( s32 i );
void Game_ClearFlag( s32 i );
s32  Game_TestFlag( s32 i );                    // flag i of gameFlags: -1 when set
s32  Fld_ExprFlag( u8 **cursor, s32 set );
s32  Fld_ExprAddr( u8 **cursor, s32 set );
s16  Fld_ExprPartySize( void );
s32  Fld_ExprGella( u8 **cursor, s32 set );
s32  Fld_ExprParty( u8 **cursor, s32 set );
s32  Fld_ExprLevel( u8 **cursor, s32 set );
s32  Fld_ExprExp( u8 **cursor, s32 set );
s32  Fld_ExprCharFlags( u8 **cursor, s32 set );
s32  Game_ChangeItem( s32 id, s32 n );
s32  Fld_ExprItem( u8 **cursor, s32 set );
s32  Fld_ExprSpell( u8 **cursor, s32 set );
s32  Fld_ExprArm( u8 **cursor, s32 set );
s32  Fld_ExprFastDraw( u8 **cursor, s32 set );
s32  Fld_ExprEq( u8 **cursor, s32 set );
s32  Fld_ExprNe( u8 **cursor, s32 set );
s32  Fld_ExprGt( u8 **cursor, s32 set );
s32  Fld_ExprGe( u8 **cursor, s32 set );
s32  Fld_ExprLt( u8 **cursor, s32 set );
s32  Fld_ExprLe( u8 **cursor, s32 set );
s32  Fld_ExprAnd( u8 **cursor, s32 set );
s32  Fld_ExprOr( u8 **cursor, s32 set );
s32  Fld_ExprXor( u8 **cursor, s32 set );
s32  Fld_ExprNot( u8 **cursor, s32 set );
s32  Fld_ExprAdd( u8 **cursor, s32 set );
s32  Fld_ExprSub( u8 **cursor, s32 set );
s32  Fld_ExprMul( u8 **cursor, s32 set );
s32  Fld_ExprDiv( u8 **cursor, s32 set );
s32  Fld_ExprMod( u8 **cursor, s32 set );
s32  Fld_ScrEvalSet( u8 **cursor, s32 set );

#endif /* MAIN_FLD_SCRIPT_H */
