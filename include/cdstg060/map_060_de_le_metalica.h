// map_060_de_le_metalica.h -- what cdstg060's map unit defines
// (src/cdstg060/map_060_de_le_metalica.c; invented names, R7)

#ifndef CDSTG060_MAP_060_DE_LE_METALICA_H
#define CDSTG060_MAP_060_DE_LE_METALICA_H

#include "cdstg/cdstg.h"

void Map_StartDoubleScroll( s32 n );
void Map_StepDoubleScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
s16  Map_GetPlayerDir( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              doubleScrollModes[2]; // per buffer: the draw mode of doubleScrolls
extern SPRT                 doubleScrolls[2][2]; // per buffer: two sprites over the screen

#endif /* CDSTG060_MAP_060_DE_LE_METALICA_H */
