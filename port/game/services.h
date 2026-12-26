// services.h -- what the people of a map have to offer (services.c)
#ifndef PORT_SERVICES_H
#define PORT_SERVICES_H

#include "../include/mapview.h"

// A bit for each service_t, by the data that Script_Use names. Of the party's map they are kept: LookAgain when it is asked for them again.
u32  Services_Of( s32 map, const actorDef_t *def );
void Services_LookAgain( s32 map );
s32  Services_HasAtAnyTime( s32 map, const actorDef_t *def );    // now or later in the story; a place to save is none

// Of a map that the party is not in: whether a scene that starts with it takes this kind of actors away. Begin reads that.
void Services_BeginMap( void );
s32  Services_IsAway( const actorDef_t *def );

#endif
