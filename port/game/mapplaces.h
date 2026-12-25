// mapplaces.h -- what the maps have that the party is not in (mapplaces.c), and what mapview.c knows of houses for it
#ifndef PORT_MAPPLACES_H
#define PORT_MAPPLACES_H

#include "treasure.h"

const treasures_t *MapPlaces_Treasures( s32 map );      // off the disc, if they have not been read yet

// The six Elw Pyramids are one map. 1 to 6: the one a place is in, or that a door leads to; 0: the map is one place
s32 MapPlaces_PartAt( s32 map, s32 x, s32 z );          // of the map that Script_Use names
s32 MapPlaces_PartBehind( s32 map, s32 toX );

// The way into a house, out of it or to its other floor: where it is, with a house where its tiles are, and a bit for each area it leads to.
typedef struct {
    s32 x, z;
    u32 areas;
} houseDoor_t;

// From mapview.c, all about the map that Script_Use names.
s32 MapView_RoomAt( s32 x, s32 z );                     // the number of the room, or -1
u32 MapView_AreasBehind( s32 kind );                    // that the script of a kind of actors leads to
u32 MapView_FindHouses( const houseDoor_t *doors, s32 count, u32 *left );   // a bit for each area that is one; left: those that nothing leads to
s32 MapView_IsInAreas( s32 x, s32 z, u32 areas );
s32 MapView_IsLeftOver( const fldActor_t *actor );      // in a house that nothing leads to, of the party's map

#endif
