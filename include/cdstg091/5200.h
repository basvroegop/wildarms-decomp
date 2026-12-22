// 5200.h -- what cdstg091's map unit defines (src/cdstg091/5200.c; placeholder names, R7)

#ifndef CDSTG091_5200_H
#define CDSTG091_5200_H

#include "cdstg/cdstg.h"

s32  func_80154200( s32 kind );
void func_8015425C( s32 n );
void func_801542DC( progRec_t *rec );
void func_801544E4( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of func_801542DC's

#endif /* CDSTG091_5200_H */
