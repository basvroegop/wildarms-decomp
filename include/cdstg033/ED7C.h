// ED7C.h -- what cdstg033's map unit defines (src/cdstg033/ED7C.c; placeholder names, R7)

#ifndef CDSTG033_ED7C_H
#define CDSTG033_ED7C_H

#include "cdstg/cdstg.h"

s32  func_8015DEAC( s32 kind );
void func_8015DD7C( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015E3D0[];   // the handler table main dispatches through

#endif /* CDSTG033_ED7C_H */
