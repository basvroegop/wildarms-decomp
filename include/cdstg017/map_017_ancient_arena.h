// map_017_ancient_arena.h -- what cdstg017's map unit defines
// (src/cdstg017/map_017_ancient_arena.c; invented names, R7)

#ifndef CDSTG017_MAP_017_ANCIENT_ARENA_H
#define CDSTG017_MAP_017_ANCIENT_ARENA_H

#include "cdstg/cdstg.h"

void Map_StartScrollScreen( s32 n );
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              scrollScreenModes[2]; // per buffer: the draw mode of scrollScreens
extern SPRT                 scrollScreens[2]; // per buffer: a sprite over the screen

#endif /* CDSTG017_MAP_017_ANCIENT_ARENA_H */
