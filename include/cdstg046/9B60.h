// 9B60.h -- what cdstg046's map unit defines (src/cdstg046/9B60.c; placeholder names, R7)

#ifndef CDSTG046_9B60_H
#define CDSTG046_9B60_H

#include "cdstg/cdstg.h"

s32  func_80158B60( s32 kind );
void func_80158BBC( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015A5CC[];   // the handler table main dispatches through

#endif /* CDSTG046_9B60_H */
