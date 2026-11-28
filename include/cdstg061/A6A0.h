// A6A0.h -- what cdstg061's map unit defines (src/cdstg061/A6A0.c; placeholder names, R7)

#ifndef CDSTG061_A6A0_H
#define CDSTG061_A6A0_H

#include "cdstg/cdstg.h"

s32  func_801596A0( s32 kind );
void func_80159E84( void );
void func_801596FC( s32 n );
void func_80159744( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015A158[];   // the handler table main dispatches through

#endif /* CDSTG061_A6A0_H */
