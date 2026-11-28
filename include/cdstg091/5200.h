// 5200.h -- what cdstg091's map unit defines (src/cdstg091/5200.c; placeholder names, R7)

#ifndef CDSTG091_5200_H
#define CDSTG091_5200_H

#include "cdstg/cdstg.h"

s32  func_80154200( s32 kind );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_80154874[];   // the handler table main dispatches through

#endif /* CDSTG091_5200_H */
