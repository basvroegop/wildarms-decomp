// A800.h -- what cdstg065's map unit defines (src/cdstg065/A800.c; placeholder names, R7)

#ifndef CDSTG065_A800_H
#define CDSTG065_A800_H

#include "cdstg/cdstg.h"

s32  func_80159800( s32 kind );
void func_8015985C( void );
void func_80159914( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015A1D0[];   // the handler table main dispatches through

#endif /* CDSTG065_A800_H */
