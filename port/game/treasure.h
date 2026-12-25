// treasure.h -- the chests of a map and the items that lie hidden in it (treasure.c)
#ifndef PORT_TREASURE_H
#define PORT_TREASURE_H

#include "../include/mapview.h"

#define TREASURE_FLAGS  ( sizeof( gameFlags ) * 8 )

// Which there are: a bit for each flag of the game that is set when the player has what is there, so what two maps share counts once.
typedef struct {
    u8  chests[TREASURE_FLAGS / 8], hidden[TREASURE_FLAGS / 8];
    u32 draws;                                          // a bit for each Fast Draw: one is to be found in several places
} treasures_t;

s32  Treasure_IsChest( const fldActor_t *actor );
s32  Treasure_IsOpen( const fldActor_t *actor );        // a chest's: also one that never had anything in it
s32  Treasure_IsHidden( const fldActor_t *actor );      // an item that is not in a chest, and still there
s32  Treasure_HasFastDraw( const fldActor_t *actor );   // a place where the party can still learn one

s32  Treasure_IsLost( s32 map, const actorDef_t *def ); // it will never be there: a thanks for what the party has not done

void Treasure_Add( treasures_t *to, const actorDef_t *def );    // if it is one, of the map that Script_Use names
void Treasure_AddDraws( treasures_t *to, s32 map );
void Treasure_Join( treasures_t *to, const treasures_t *more );
void Treasure_Count( const treasures_t *of, viewCount_t *chests, viewCount_t *hidden );     // hidden: the Fast Draws as well

#endif
