// map_043_sweet_candy.h -- what cdstg043's map unit defines (src/cdstg043/map_043_sweet_candy.c;
// invented names, R7)

#ifndef CDSTG043_MAP_043_SWEET_CANDY_H
#define CDSTG043_MAP_043_SWEET_CANDY_H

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

#endif /* CDSTG043_MAP_043_SWEET_CANDY_H */
