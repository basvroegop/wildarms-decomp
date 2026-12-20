// 33EE8.h -- what 33EE8.c defines: the character, entry and list helpers (signatures from the
// call sites)

#ifndef MAIN_33EE8_H
#define MAIN_33EE8_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/281D4.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

extern s8               conditionSteps[3][16];  // .data (still asm): Game_RaiseLevelStats's
                                            // condition steps, by row (condition at 4, at 0, else)
extern s16              D_800C8554[20];     // .data (still asm): x and z offsets of the 20
extern s16              D_800C857C[20];     // effects func_8004AB98 starts around the leader
extern RECT             D_800C85A4[];       // .data: the text box panel rects (41554); [3] the
                                            // choice panel's, [4]..[6] D_80117A18's ([4] and [5]
                                            // the timer without and with tenths)
extern s32              D_800D2620;
extern s32              D_800D2624;
extern s16              D_800D2628;
extern s16              D_800D262A;
extern s16              D_800D262C;
extern s32              D_800D2630;         // returned by func_8004CF6C, -1 for none
extern s32              D_800D2634;
extern s32              D_800D2638;
extern s32              D_800D263C;         // set by func_8003B11C (281D4)
extern s32              D_800D2640;
extern s16              D_800D2E54;         // .sbss common
extern s32              D_800D2E24;         // .sbss common: a sound id (func_8004FBC4)
// .sbss commons this unit reaches through $gp (2D704 reaches some of them absolutely); cleared
// together by func_8004A9F8. The counters of func_8004AB98's actions: D_800D2F1A the actor the
// leader touched (kind 3), D_800D2F1C and D_800D2F36 frames left (kinds 9 and 8)
extern s16              D_800D2F1A;         // also 281D4
extern s16              D_800D2F1C;
extern s16              D_800D2F1E;
extern s16              D_800D2F24;
extern s16              D_800D2F26;
extern s16              D_800D2F2C;
extern s16              D_800D2F2E;
extern s16              D_800D2F34;
extern s16              D_800D2F36;
extern s16              D_800D2F38;
extern s16              D_800D2F6C;
extern s16              D_800D2F6E;
extern s32              areaLeft;           // the current area's tile rectangle: left, top
extern s32              areaTop;            // (func_8004CBFC; also 13CAC)
extern s32              areaCols;           // columns
extern s32              areaRows;           // rows
extern s32              D_800D2CC0;         // where it is placed
extern s32              D_800D2CC8;
extern RECT             *textBoxRects;      // the text box's panel rects (func_8004BF6C)
extern s32              textBoxColour;      // the text box's colour flags
extern s32              D_800D2FB8;
// read only by this unit's C so far (owners open: .sbss commons)
extern s16              scaleY;             // set to 1 by Fld_SetViewSize
extern s16              drawCols;           // the screen's columns + 1 (Fld_SetViewSize)
extern s16              drawRows;           // its rows + 1
extern s16              viewCols;           // its columns
extern s16              D_800D2E5C;         // the menu func_8004EAF0 opens
extern s16              D_800D2E40;         // .sbss common defined here (func_8004D5FC)
extern s32              D_800D2E2C;         // indexes D_800C75E8 (func_8004BD4C)
extern u8               D_800D2DE0;         // .sbss common: nonzero clears the flags and script
                                            // variables when a map starts (func_8004BD4C)
extern s32              D_8010E158;         // in the range of D_8010DFB8, like 2D704's
extern s32              D_8010E15C;         // D_8010E160
// D_800D3048: 33EE8 was compiled against another declaration, a larger object (decision R in
// AGENTS.md): 33EE8.c defines D_800D3048_AS_ARRAY and declares it itself
#ifndef D_800D3048_AS_ARRAY
extern u16              D_800D3048;         // the ground func_80043024 found (2D704 reaches
                                            // it through $gp)
#endif
extern s16              pendingStartCount;  // .sbss common defined here: how many script
                                            // starts wait (at most 4, func_800500F4)
extern s32              pendingStartKinds[4];   // the waiting starts: actor kind,
extern s32              pendingStartFlags[4];   // flag to set,
extern fldActor_t       *pendingStartActors[4]; // and actor
extern u8               *D_800D2C80;        // .sbss commons defined here: parts of the map data
extern u8               *D_800D2C74;        // (func_8004BBE4); func_80025208's -9 and -16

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

// a script operator (the table D_800C8680, indexed by the opcode byte): reads its operands at
// *cursor; set > 0 makes a variable take the value of the expression after it
typedef s32 (*unkScriptOp_t)( u8 **cursor, s32 set );

extern unkScriptOp_t    D_800C8680[];       // .data (still asm): the script operators

// a script command (the table D_800C85DC, indexed by the opcode byte; 41 of them): returns -2 to
// go on with the next opcode, -1 to stop for this frame, or an opcode to run again next frame.
// RULE-EXCEPTION: R25, no parameter list: the commands take ( void ) or ( s32 op ), and
// func_80050464 calls every one with the opcode and its pad word
typedef s32 (*unkScriptCmd_t)();

extern unkScriptCmd_t   D_800C85DC[41];     // .data (still asm): the script commands

//
// 33EE8.c
//
void func_80044B08( fldBody_t *body, s32 *dx, s32 *dz );
s32  func_80044BF4( fldBody_t *body, s32 mask, s32 *dx, s32 *dz );   // 1 + the actor hit
void func_80044F64( void );
void func_80044F78( void );
void func_80044F88( fldBody_t *body );
s32  func_800452BC( gameState_t *game, s32 dir, s32 dx, s32 dz, s32 push );
s32  func_800457C8( fldBody_t *body );     // 1 + the actor at body's place, or 0
void func_800458BC( s32 slot );
void Menu_DrawCharName( s32 slot );
s32  Menu_FillSkillList( menuWindow_t *win, s32 slot );    // implicit int (no return value)
void Menu_FillItemList( menuWindow_t *win );        // the callee does not read win
void Menu_FillEquipList( menuWindow_t *win, s32 ch, s32 slot );
void Menu_FillHeldItems( void );
void Menu_StoreItemList( void );
void Menu_SortItems( void );
s32  func_80045F84( s32 n );
s32  Menu_WarnColour( s32 value, s32 max, s32 status );   // 2 when value <= max / 10 or status
s32  Menu_CharColour( gameChar_t *ch );           // text colour flags for ch
s32  Menu_ValueColour( s32 value, s32 max );       // text colour of value out of max: 6 at 0, 5 at
                                                // max, 2 at or below a tenth, else textColour
s32  Game_FindItemSlot( s32 id );       // slot of id in gameState.items, or a free one
s32  Game_CountItem( s32 id );          // how many of entry id the list holds
s32  Game_CountEquipped( s32 id );       // equipment slots holding entry id
s32  Game_CanEquip( s32 ch, s32 slot, s32 i );
s32  Game_GetEquipStat( UnkStruct_800A8950 *rec, s32 i, s32 id );
void Game_CalcStats( gameChar_t *ch, s32 slot, s32 list );       // fills D_801064C0 from ch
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
void func_8004A338( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  Game_CastSpell( void );          // Game_UseItem for the battle handlers
s32  Btl_IsMagicBlocked( btlCtx_t *ctx, btlUnit_t *unit );
s32  Btl_CastSpell( btlCtx_t *ctx );            // the last handler's result (the callers drop it)
s32  Spell_AbsorbMp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 );
void func_8004A9F8( void );
s32  func_8004AA24( fldPlace_t *rec );
void func_8004AA90( gameState_t *game, s32 kind );
s32  func_8004AB98( gameState_t *game, s32 v, s32 *p ); // a step of Fld_RunPlayer's chain
void Fld_SetViewSize( s32 flags );
void func_8004BBC4( void );
void func_8004BBE4( void );
void func_8004BD4C( void );
void func_8004BF6C( void );
s32  func_8004BFCC( void );
void func_8004C0BC( void );
s32  func_8004C140( void );     // an actor id for Fld_GetActor (the callers do not sign-extend)
s32  func_8004C34C( void );
s32  func_8004C41C( void );
s32  func_8004C660( s32 op );
s32  func_8004C9E0( void );
s32  func_8004CA10( void );
s32  func_8004CA4C( void );
s32  func_8004CAA4( void );
s32  func_8004CAEC( void );
void func_8004CBFC( s32 area );
void func_8004CC68( s32 n );
void func_8004CD30( s32 area );
void func_8004CDD0( s32 n );
void func_8004CE8C( void );
void func_8004CEF8( void );
s32  func_8004CF6C( void );
void func_8004CF78( s32 x, s32 z, s32 dir );
void func_8004D000( s32 op );
s32  func_8004D5E0( s32 arg0 );
s32  func_8004D968( s32 op );
s32  func_8004E264( void );
s32  func_8004E418( void );
s32  func_8004E9F0( void );
s32  func_8004ECB0( void );
s32  func_8004ED94( s32 op );
s32  func_8004F394( void );
s32  func_8004F458( void );
s32  func_8004FBC4( void );
s32  func_8004FC5C( void );
void func_8004FFDC( void );
s32  func_80050014( void );
void func_8005008C( void );
s32  func_800500AC( void );
void func_800500F4( s32 kind, s32 flag, fldActor_t *actor );
void func_800502E0( s32 i );
void func_80050354( s32 i );
void func_800503F0( void );
s32  func_80050464( s32 pad );
u8   *func_80050BD4( u8 *p );
u8   *func_80050C14( u8 *p );
u8   *func_80050C4C( u8 *p, s32 cond );
s32  func_80050C78( u8 **cursor );      // runs the script opcode at *cursor (D_800C8680)
s32  func_80050CC4( u8 **cursor, s32 set );
s32  func_80050CF0( u8 **cursor, s32 set );
s32  func_80050D24( u8 **cursor, s32 set );
s32  func_80050D44( u8 **cursor, s32 set );
void func_80050DC0( s32 i );
void func_80050E04( s32 i );
s32  func_80050E4C( s32 i );                    // flag i of D_80104570: -1 when set
s32  func_80050E90( u8 **cursor, s32 set );
s32  func_80050F88( u8 **cursor, s32 set );
s16  func_80050FD0( void );
s32  func_80050FDC( u8 **cursor, s32 set );
s32  func_80051010( u8 **cursor, s32 set );
s32  func_800513C4( u8 **cursor, s32 set );
s32  func_80051450( u8 **cursor, s32 set );
s32  func_800514DC( u8 **cursor, s32 set );
s32  func_80051568( s32 id, s32 n );
s32  func_80051714( u8 **cursor, s32 set );
s32  func_80051780( u8 **cursor, s32 set );
s32  func_800518B8( u8 **cursor, s32 set );
s32  func_80051A20( u8 **cursor, s32 set );
s32  func_80051D7C( u8 **cursor, s32 set );
s32  func_80051DBC( u8 **cursor, s32 set );
s32  func_80051DFC( u8 **cursor, s32 set );
s32  func_80051E38( u8 **cursor, s32 set );
s32  func_80051E78( u8 **cursor, s32 set );
s32  func_80051EB4( u8 **cursor, s32 set );
s32  func_80051EF4( u8 **cursor, s32 set );
s32  func_80051F2C( u8 **cursor, s32 set );
s32  func_80051F64( u8 **cursor, s32 set );
s32  func_80051F9C( u8 **cursor, s32 set );
s32  func_80051FBC( u8 **cursor, s32 set );
s32  func_80051FF4( u8 **cursor, s32 set );
s32  func_8005202C( u8 **cursor, s32 set );
s32  func_80052068( u8 **cursor, s32 set );
s32  func_800520C8( u8 **cursor, s32 set );
s32  func_80052128( u8 **cursor, s32 set );

#endif /* MAIN_33EE8_H */
