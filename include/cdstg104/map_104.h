// map_104.h -- what cdstg104's map unit defines (src/cdstg104/map_104.c; invented names, R7)

#ifndef CDSTG104_MAP_104_H
#define CDSTG104_MAP_104_H

#include "cdstg/cdstg.h"

void Map_StartFlierSource( s32 id );
void Map_StepFlierSource( progRec_t *rec );
void Map_StepFlier( progRec_t *rec );
void Map_StartFadingTrio( s32 n );
void Map_StepFadingTrio( progRec_t *rec );
void Map_StartCaption( s32 n );
void Map_StepCaption( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              captionModes[2]; // per buffer: Map_StartCaption's draw mode
extern SPRT                 captions[2];    // per buffer: its sprite

#endif /* CDSTG104_MAP_104_H */
