// map_105_adlehyde_ruins.h -- what cdstg105's map unit defines
// (src/cdstg105/map_105_adlehyde_ruins.c; invented names, R7)

#ifndef CDSTG105_MAP_105_ADLEHYDE_RUINS_H
#define CDSTG105_MAP_105_ADLEHYDE_RUINS_H

#include "cdstg/cdstg.h"

void Map_HealParty( void );
void Map_StartMiddleShade( s32 n );
void Map_StepMiddleShade( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              middleShadeModes[2]; // per buffer: the draw mode of middleShades
extern POLY_G4              middleShades[2][2]; // per buffer: the screen's left and right half

#endif /* CDSTG105_MAP_105_ADLEHYDE_RUINS_H */
