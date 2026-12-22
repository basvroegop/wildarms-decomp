// game_item.h -- what game_item.c defines: the items, equipment, levels and the item handlers

#ifndef MAIN_GAME_ITEM_H
#define MAIN_GAME_ITEM_H

#include "common.h"
#include "main/game_state.h"
#include "main/game_tables.h"
#include "main/btl_local.h"

// this unit's .data (still asm) and .sdata
extern s8               conditionSteps[3][16];  // .data (still asm): Game_RaiseLevelStats's
                                            // condition steps, by row (condition at 4, at 0, else)
extern s16              stateWalkX;         // the distance walked since the last step (32)
extern s16              stateWalkZ;         // and up to four steps (Fld_CountSteps, for the
extern s16              stateWalkSteps;     // states and accessories that work per step)

// An item handler (the table itemUseFns, by item id: itemNames; invented names, R7): uses item id
// in mode on the character target (-1 for all three); 0 when nothing changed, 1, or 2 once the
// last one is used up (Game_UseUpItem)
typedef s32 (*itemUseFn_t)( s32 id, s32 mode, s32 target );

extern itemUseFn_t      itemUseFns[256];    // .data (still asm): by item id, NULL for an item
                                            // that cannot be used

//
// game_item.c
//

/* ===== Items, equipment, levels and walking ===== */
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

#endif /* MAIN_GAME_ITEM_H */
