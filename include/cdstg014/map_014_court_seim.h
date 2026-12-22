// map_014_court_seim.h -- what cdstg014's map unit defines (src/cdstg014/map_014_court_seim.c;
// invented names, R7)

#ifndef CDSTG014_MAP_014_COURT_SEIM_H
#define CDSTG014_MAP_014_COURT_SEIM_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_HealParty( void );
void Map_StartRandomSound( s32 id );
void Map_StepRandomSound( progRec_t *rec );
void Map_StartRandomSoundB( s32 id );
void Map_StepRandomSoundB( progRec_t *rec );
void Map_StartDawn( s32 n );
void Map_StepDawn( progRec_t *rec );
void Map_SetFootprintSound( void );
void Map_TeachForce( void );
void Map_SetActorExtents( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG014_MAP_014_COURT_SEIM_H */
