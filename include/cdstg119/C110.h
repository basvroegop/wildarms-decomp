// C110.h -- what cdstg119's map unit defines (src/cdstg119/C110.c; placeholder names, R7)

#ifndef CDSTG119_C110_H
#define CDSTG119_C110_H

#include "cdstg/cdstg.h"

s32  func_8015B194( s32 kind );
void func_8015BA38( void );
void func_8015B1F0( void );
void func_8015B2A8( void );
void func_8015B3FC( s32 n );
s32  func_8015B110( void );
void func_8015B444( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015BEC0[];   // the handler table main dispatches through

#endif /* CDSTG119_C110_H */
