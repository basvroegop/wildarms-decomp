// B988.h -- what cdstg050's unit B988 defines (src/cdstg050/B988.c; placeholder names, R7)

#ifndef CDSTG050_B988_H
#define CDSTG050_B988_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
s32  Map_IsLeaderStanding( void );
void Map_ActorFloorTrap( s32 n, char **argv );
void Map_ActorLungeDown( s32 n, fldActor_t *actor );
void Map_ActorLungeRight( s32 n, fldActor_t *actor );
void Map_ActorLungeLeft( s32 n, fldActor_t *actor );

#endif /* CDSTG050_B988_H */
