// 7E74.h -- what cdstg126's map unit defines (src/cdstg126/7E74.c; placeholder names, R7)

#ifndef CDSTG126_7E74_H
#define CDSTG126_7E74_H

#include "cdstg/cdstg.h"

s32  func_80156E74( s32 kind );
void func_80157658( void );
void func_80156ED0( s32 n );
void func_80156F18( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015792C[];   // the handler table main dispatches through

#endif /* CDSTG126_7E74_H */
