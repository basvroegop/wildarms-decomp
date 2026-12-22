// map_004_adlehyde.h -- what cdstg004's map unit defines (src/cdstg004/map_004_adlehyde.c; invented
// names, R7)

#ifndef CDSTG004_MAP_004_ADLEHYDE_H
#define CDSTG004_MAP_004_ADLEHYDE_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_RestoreLeaderPlace( void );
s32  Map_KeepLeaderPlace( void );
void Map_TeachAllForces( void );
void Map_ReleaseActors( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s32 keptLeaderX;
extern s32 keptLeaderZ;

#endif /* CDSTG004_MAP_004_ADLEHYDE_H */
