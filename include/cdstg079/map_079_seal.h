// map_079_seal.h -- what cdstg079's map unit defines (src/cdstg079/map_079_seal.c; invented names,
// R7)

#ifndef CDSTG079_MAP_079_SEAL_H
#define CDSTG079_MAP_079_SEAL_H

#include "cdstg/cdstg.h"

void Map_HealParty( void );
void Map_StartScrollScreen( s32 n );
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartDiagonalFallers( s32 n );
void Map_StepDiagonalFallers( progRec_t *rec );
void Map_StartAmbientSound( s32 id );
void Map_StepAmbientSound( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              scrollScreenModes[2]; // per buffer: the draw mode of scrollScreens
extern SPRT                 scrollScreens[2]; // per buffer: a sprite over the screen

#endif /* CDSTG079_MAP_079_SEAL_H */
