// 76AC.h -- what cdstg055's map unit defines (src/cdstg055/76AC.c; placeholder names, R7)

#ifndef CDSTG055_76AC_H
#define CDSTG055_76AC_H

#include "cdstg/cdstg.h"

s32  Map_GetJumpState( void );
void Map_StartAmbientSound( s32 n );
void Map_StepAmbientSound( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG055_76AC_H */
