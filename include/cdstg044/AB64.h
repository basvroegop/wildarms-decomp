// AB64.h -- what cdstg044's map unit defines (src/cdstg044/AB64.c; placeholder names, R7)

#ifndef CDSTG044_AB64_H
#define CDSTG044_AB64_H

#include "cdstg/cdstg.h"

s32  func_80159B64( s32 kind );
void func_80159BC0( void );
s32  func_8015A074( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015A9F0[];   // the handler table main dispatches through

#endif /* CDSTG044_AB64_H */
