// B820.h -- what cdstg043's map unit defines (src/cdstg043/B820.c; placeholder names, R7)

#ifndef CDSTG043_B820_H
#define CDSTG043_B820_H

#include "cdstg/cdstg.h"

void func_8015AACC( void );
void func_8015A820( s32 n );
void func_8015A8D0( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of func_8015A820's

#endif /* CDSTG043_B820_H */
