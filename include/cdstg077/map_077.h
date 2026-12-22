// map_077.h -- what cdstg077's map unit defines (src/cdstg077/map_077.c; invented names, R7)

#ifndef CDSTG077_MAP_077_H
#define CDSTG077_MAP_077_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartDiagonalFallers( s32 n );
void Map_StepDiagonalFallers( progRec_t *rec );
void Map_StartLeftCover( s32 n );
void Map_StepLeftCover( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartScrollFallers( s32 n );
void Map_StepScrollFallers( progRec_t *rec );
void Map_StartActorGlide( s32 n );
void Map_StepActorGlide( progRec_t *rec );
void Map_StartCaption( s32 n );
void Map_StepCaption( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's data past the program image (its bss; the modules do not model it yet)
extern TILE                 leftCovers[2][1];   // per buffer: Map_StartLeftCover's band
extern DR_MODE              captionModes[2]; // per buffer: the draw mode of captions
extern SPRT                 captions[2];    // per buffer: Map_StartCaption's sprite

#endif /* CDSTG077_MAP_077_H */
