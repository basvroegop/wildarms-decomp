// AAD0.h -- what cdstg066's map unit defines (src/cdstg066/AAD0.c; placeholder names, R7)

#ifndef CDSTG066_AAD0_H
#define CDSTG066_AAD0_H

#include "cdstg/cdstg.h"

s32  func_80159E58( s32 kind );
void func_8015A020( void );
void func_8015A0D8( void );
void func_80159D78( s32 n );
void func_80159DC0( s32 n );
s32  func_80159E0C( s32 n );
s32  func_80159AD0( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015A43C[];   // the handler table main dispatches through

#endif /* CDSTG066_AAD0_H */
