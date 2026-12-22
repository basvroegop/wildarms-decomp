// map_050_giants_cradle.h -- what cdstg050's unit map_050_giants_cradle defines
// (src/cdstg050/map_050_giants_cradle.c; invented names, R7)

#ifndef CDSTG050_MAP_050_GIANTS_CRADLE_H
#define CDSTG050_MAP_050_GIANTS_CRADLE_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
s32  Map_IsLeaderStanding( void );
void Map_ActorFloorTrap( s32 n, char **argv );
void Map_ActorLungeDown( s32 n, fldActor_t *actor );
void Map_ActorLungeRight( s32 n, fldActor_t *actor );
void Map_ActorLungeLeft( s32 n, fldActor_t *actor );

#endif /* CDSTG050_MAP_050_GIANTS_CRADLE_H */
