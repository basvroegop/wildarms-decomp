// map_095.h -- what cdstg095's map unit defines (src/cdstg095/map_095.c; invented names, R7)

#ifndef CDSTG095_MAP_095_H
#define CDSTG095_MAP_095_H

#include "cdstg/cdstg.h"

void Map_StartTripleScroll( s32 n );
void Map_StepTripleScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern DR_MODE              tripleScrollModes1[2]; // per buffer: the draw modes of the three
                                                   // sprites
extern DR_MODE              tripleScrollModes2[2];
extern DR_MODE              tripleScrollModes3[2];
extern DR_MODE              tripleScrollShadeModes[2]; // per buffer: the shaded quad's draw mode
extern SPRT                 tripleScrolls1[2];  // per buffer: the three sprites
extern SPRT                 tripleScrolls2[2];
extern SPRT                 tripleScrolls3[2];
extern POLY_G4              tripleScrollShades[2]; // per buffer: the shaded quad
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  shadePhase1;        // the three wave phases (0..0x7FF)
extern s32                  shadePhase2;
extern s32                  shadePhase3;

#endif /* CDSTG095_MAP_095_H */
