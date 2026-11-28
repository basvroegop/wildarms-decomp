// E93C.h -- what cdstg037's map unit defines (src/cdstg037/E93C.c; placeholder names, R7)

#ifndef CDSTG037_E93C_H
#define CDSTG037_E93C_H

#include "cdstg/cdstg.h"

s32  func_8015D9C0( s32 kind );
void func_8015E264( void );
void func_8015DA1C( void );
void func_8015DAD4( void );
void func_8015DC28( s32 n );
s32  func_8015D93C( void );
void func_8015DC70( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015E6EC[];   // the handler table main dispatches through

#endif /* CDSTG037_E93C_H */
