// 8848.h -- what cdstg121's map unit defines (src/cdstg121/8848.c; placeholder names, R7)

#ifndef CDSTG121_8848_H
#define CDSTG121_8848_H

#include "cdstg/cdstg.h"

void func_80157AF4( void );
void func_80157848( s32 n );
void func_801578F8( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of func_80157848's

#endif /* CDSTG121_8848_H */
