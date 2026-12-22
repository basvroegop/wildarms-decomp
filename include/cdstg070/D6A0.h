// D6A0.h -- what cdstg070's map unit defines (src/cdstg070/D6A0.c; placeholder names, R7)

#ifndef CDSTG070_D6A0_H
#define CDSTG070_D6A0_H

#include "cdstg/cdstg.h"

void Map_StartLeaderLight( s32 n );
void Map_StepLeaderLight( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  D_8015CC70;     // 1 once Map_StartLeaderLight has set up the quads

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_8015D6B8[2][2];   // per buffer: two textured quads

#endif /* CDSTG070_D6A0_H */
