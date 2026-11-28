// 9E20.h -- what cdstg122's map unit defines (src/cdstg122/9E20.c; placeholder names, R7)

#ifndef CDSTG122_9E20_H
#define CDSTG122_9E20_H

#include "cdstg/cdstg.h"

s32  func_80158E20( s32 kind );
void func_80158E7C( void );
s32  func_80159330( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_80159CAC[];   // the handler table main dispatches through

#endif /* CDSTG122_9E20_H */
