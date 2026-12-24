// itemfix.c -- the fix for the "255 item trick" (option "255 item fix")
//
// A command of the battle menu remembers the item and its place in the list. When a later member of the party swaps two items,
// the commands given before still have the old place: Btl_UseItem (src/main/game_item.c) does what the item does, but takes
// one away from whatever lies there now, also when there is nothing left of it. A count is one byte: 0 - 1 = 255.
//
// With the option the game's call of Btl_UseItem comes here first (port/sys/before.S), and the item is looked up. Every way to
// use an item in a battle goes through it: the menu, Auto Battle, Jack's Double Attack, Cecilia's Mystic.
#include "common.h"
#include "main/main.h"

extern s32 __real_Btl_UseItem( btlCtx_t *ctx, btlUnit_t *unit );

static s32 IsThere( s32 slot, s32 id )
{
    return slot >= 0 && gameState.items[slot] == id && gameState.itemCounts[slot] != 0;
}

s32 ItemFix_UseItem( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlCmd_t    *cmd = unit->cmd;
    s32         id = cmd->action, slot = cmd->entry, count, result;

    if ( !IsThere( slot, id ) ) {
        slot = Game_FindItemSlot( id );         // a free one when there is none of it, -1 when no place is free either
    }
    if ( IsThere( slot, id ) ) {
        cmd->entry = slot;
        return __real_Btl_UseItem( ctx, unit );
    }
    // None is left. The menu gives no command for an item that the others need already, but somebody on Auto Battle can take the
    // last one first. The original does not look: the item still does its work. That stays, and nothing is taken for it.
    slot = cmd->entry;
    count = gameState.itemCounts[slot];
    gameState.itemCounts[slot] = count + ( Game_GetItemDef( id )->use.half & ITEMF_USED_UP );
    result = __real_Btl_UseItem( ctx, unit );
    gameState.itemCounts[slot] = count;
    return result;
}
