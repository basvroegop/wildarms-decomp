// CA10.h -- what cdstg036's map unit defines (src/cdstg036/CA10.c; placeholder names, R7)

#ifndef CDSTG036_CA10_H
#define CDSTG036_CA10_H

#include "cdstg/cdstg.h"

void func_8015D420( void );
void func_8015D4E4( void );
void func_8015D4CC( void );
void func_8015D48C( void );
void func_8015CF28( unk800D2D38_t *rec );
s32  func_8015C1D0( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015D7EC[];   // the handler table main dispatches through
extern u16                  D_8015D850[256];   // the colours func_8015CF28 loads

#endif /* CDSTG036_CA10_H */
