// C158.h -- what cdstg123's map unit defines (src/cdstg123/C158.c; placeholder names, R7)

#ifndef CDSTG123_C158_H
#define CDSTG123_C158_H

#include "cdstg/cdstg.h"

void func_8015B1D0( s32 n );
void func_8015B574( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015B8FC( s32 n );
void func_8015B9CC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015BABC( s32 n );
void func_8015BB08( unk800D2D38_t *rec );
void func_8015B158( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C0FC[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern u16                  D_8015C150[256];   // the colours func_8015BB08 loads

#endif /* CDSTG123_C158_H */
