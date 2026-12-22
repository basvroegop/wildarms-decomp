// map_121_sweet_candy.h -- what cdstg121's map unit defines (src/cdstg121/map_121_sweet_candy.c;
// invented names, R7)

#ifndef CDSTG121_MAP_121_SWEET_CANDY_H
#define CDSTG121_MAP_121_SWEET_CANDY_H

#include "cdstg/cdstg.h"

void Map_HealParty( void );
void Map_StartAnimRing( s32 n );
void Map_StepAnimRing( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StartAnimRing's

#endif /* CDSTG121_MAP_121_SWEET_CANDY_H */
