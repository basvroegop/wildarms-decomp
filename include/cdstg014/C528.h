// C528.h -- what cdstg014's map unit defines (src/cdstg014/C528.c; placeholder names, R7)

#ifndef CDSTG014_C528_H
#define CDSTG014_C528_H

#include "cdstg/cdstg.h"

void func_8015B528( void );
void func_8015B5D4( void );
void func_8015B704( s32 id );
void func_8015B750( progRec_t *rec );
void func_8015B7B8( s32 id );
void func_8015B804( progRec_t *rec );
void func_8015B86C( s32 n );
void func_8015B920( progRec_t *rec );
void func_8015B5BC( void );
void func_8015B594( void );
void func_8015B654( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG014_C528_H */
