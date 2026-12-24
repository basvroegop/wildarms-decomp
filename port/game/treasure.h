// treasure.h -- the chests of a map and the items that lie hidden in it (treasure.c)
#ifndef PORT_TREASURE_H
#define PORT_TREASURE_H

#include "../include/mapview.h"

s32  Treasure_IsChest( const fldActor_t *actor );
s32  Treasure_IsOpen( const fldActor_t *actor );        // a chest's: also one that never had anything in it
s32  Treasure_IsHidden( const fldActor_t *actor );      // an item that is not in a chest, and still there
s32  Treasure_HasFastDraw( const fldActor_t *actor );   // a place where the party can still learn one
s32  MapView_IsLeftOver( const fldActor_t *actor );     // in a house that nothing leads to (mapview.c)

#endif
