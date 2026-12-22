// map_107.h -- what cdstg107's map unit defines (src/cdstg107/map_107.c; invented names, R7)

#ifndef CDSTG107_MAP_107_H
#define CDSTG107_MAP_107_H

#include "cdstg/cdstg.h"

// one of the 64 particles of fountainPoints (invented names, R7), in 16ths of a pixel on the
// screen: Map_ResetFountainPoint starts it
typedef struct {
    s16     x;
    s16     y;
    s16     stepX;
    s16     stepY;
    s16     delay;      // Map_StartFountain: 4 i
    s16     ticks;      // / 8 the frame of the texture strip
} fountainPoint_t;

void Map_ResetFountainPoint( s32 i );
void Map_StartFountain( s32 n );
void Map_StepFountain( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartRisers( s32 n );
void Map_StepRisers( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern fountainPoint_t       fountainPoints[64]; // the particles
extern DR_MODE              fountainModes[2]; // per buffer: the particles' draw mode
extern SPRT                 fountainSprites[2][64]; // per buffer: the particles' sprites

#endif /* CDSTG107_MAP_107_H */
