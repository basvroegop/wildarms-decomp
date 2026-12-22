// map_058_gate_generator.h -- what cdstg058's map unit defines
// (src/cdstg058/map_058_gate_generator.c; invented names, R7)

#ifndef CDSTG058_MAP_058_GATE_GENERATOR_H
#define CDSTG058_MAP_058_GATE_GENERATOR_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
void Map_StartColourBackdrop( s32 n );
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_SetHurtSound( void );
void Map_PutActorsOnLayer1( void );
void Map_PutActorsOnLayer0( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  colourPhase1;   // the phase of the first colour wave
extern s32                  colourPhase2;   // the phase of the second colour wave
extern s32                  colourPhase3;   // the phase of the third colour wave
extern DR_MODE              colourBackdropModes[2]; // per buffer: the draw mode of colourBackdrops
extern POLY_G4              colourBackdrops[2]; // per buffer: a quad over the screen

#endif /* CDSTG058_MAP_058_GATE_GENERATOR_H */
