// F508.h -- what cdstg029's map unit defines (src/cdstg029/F508.c; placeholder names, R7)

#ifndef CDSTG029_F508_H
#define CDSTG029_F508_H

#include "cdstg/cdstg.h"

void func_80160C28( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_801610F0[];   // the handler table main dispatches through

#endif /* CDSTG029_F508_H */
