// 9510.h -- what cdstg062's map unit defines (src/cdstg062/9510.c; placeholder names, R7)

#ifndef CDSTG062_9510_H
#define CDSTG062_9510_H

#include "cdstg/cdstg.h"

s32  func_80158560( s32 kind );
void func_801585BC( void );
void func_80158674( void );
s32  func_80158510( void );
void func_80158538( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_801598EC[];   // the handler table main dispatches through

#endif /* CDSTG062_9510_H */
