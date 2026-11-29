// D5E8.h -- what cdstg031's map unit defines (src/cdstg031/D5E8.c; placeholder names, R7)

#ifndef CDSTG031_D5E8_H
#define CDSTG031_D5E8_H

#include "cdstg/cdstg.h"

s32  func_8015C718( s32 kind );
void func_8015C5E8( void );
void func_8015C774( s32 n );
void func_8015C840( unk800D2D38_t *rec );
void func_8015C654( void );
void func_8015C694( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015CC3C[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015CC78[32]; // the records main runs the program for

#endif /* CDSTG031_D5E8_H */
