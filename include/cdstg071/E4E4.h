// E4E4.h -- what cdstg071's map unit defines (src/cdstg071/E4E4.c; placeholder names, R7)

#ifndef CDSTG071_E4E4_H
#define CDSTG071_E4E4_H

#include "cdstg/cdstg.h"

s32  Map_GetJumpState( void );
void Map_SetPartyLayer( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern layerSpot_t          *layerSpots[5]; // the party's spot lists, by script variable 0

#endif /* CDSTG071_E4E4_H */
