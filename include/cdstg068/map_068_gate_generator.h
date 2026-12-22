// map_068_gate_generator.h -- what cdstg068's map unit defines
// (src/cdstg068/map_068_gate_generator.c; invented names, R7)

#ifndef CDSTG068_MAP_068_GATE_GENERATOR_H
#define CDSTG068_MAP_068_GATE_GENERATOR_H

#include "cdstg/cdstg.h"

void Map_StartTintFlicker( s32 n );
void Map_StepTintFlicker( progRec_t *rec );
void Map_StartRedFlicker( s32 n );
void Map_StepRedFlicker( progRec_t *rec );
void Map_StartSparkSource( s32 id );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
void Map_StartFlashSource( s32 id );
void Map_StepFlashSource( progRec_t *rec );
void Map_StepOneShot( progRec_t *rec );
void Map_ToggleActorsHeld( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG068_MAP_068_GATE_GENERATOR_H */
