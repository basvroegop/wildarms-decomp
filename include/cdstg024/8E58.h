// 8E58.h -- what cdstg024's map unit defines (src/cdstg024/8E58.c; placeholder names, R7)

#ifndef CDSTG024_8E58_H
#define CDSTG024_8E58_H

#include "cdstg/cdstg.h"

void Map_StartTintSway( s32 n );
void Map_StepTintSway( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG024_8E58_H */
