// E554.h -- what cdstg032's map unit defines (src/cdstg032/E554.c; placeholder names, R7)

#ifndef CDSTG032_E554_H
#define CDSTG032_E554_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_PushTouchedActor( void );
void Map_StartActorPulse( s32 n );
void Map_StepActorPulse( progRec_t *rec );
void Map_PlaceRudyOffMap( void );
void Map_ReleaseActors( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG032_E554_H */
