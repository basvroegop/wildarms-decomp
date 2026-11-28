// 50C4.h -- what cdstg080's map unit defines (src/cdstg080/50C4.c; placeholder names, R7)

#ifndef CDSTG080_50C4_H
#define CDSTG080_50C4_H

#include "cdstg/cdstg.h"

s32  func_80154AAC( s32 kind );
s32  func_80154968( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_80154FF0[];   // the handler table main dispatches through

#endif /* CDSTG080_50C4_H */
