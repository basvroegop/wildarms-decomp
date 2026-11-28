// C528.h -- what cdstg014's map unit defines (src/cdstg014/C528.c; placeholder names, R7)

#ifndef CDSTG014_C528_H
#define CDSTG014_C528_H

#include "cdstg/cdstg.h"

void func_8015B528( void );
void func_8015B5D4( void );
void func_8015B704( s32 id );
void func_8015B750( unk800D2D38_t *rec );
void func_8015B7B8( s32 id );
void func_8015B804( unk800D2D38_t *rec );
void func_8015B86C( s32 n );
void func_8015B920( unk800D2D38_t *rec );
void func_8015B5BC( void );
void func_8015B594( void );
void func_8015B654( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015BD5C[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015BDA8[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG014_C528_H */
