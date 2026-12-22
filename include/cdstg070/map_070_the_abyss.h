// map_070_the_abyss.h -- what cdstg070's map unit defines (src/cdstg070/map_070_the_abyss.c;
// invented names, R7)

#ifndef CDSTG070_MAP_070_THE_ABYSS_H
#define CDSTG070_MAP_070_THE_ABYSS_H

#include "cdstg/cdstg.h"

void Map_StartLeaderLight( s32 n );
void Map_StepLeaderLight( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  leaderLightReady; // 1 once Map_StartLeaderLight has set up the quads

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             leaderLights[2][2]; // per buffer: two textured quads

#endif /* CDSTG070_MAP_070_THE_ABYSS_H */
