// B5AC.h -- what cdstg035's map unit defines (src/cdstg035/B5AC.c; placeholder names, R7)

#ifndef CDSTG035_B5AC_H
#define CDSTG035_B5AC_H

#include "cdstg/cdstg.h"

void func_8015A5AC( s32 n );
void func_8015A770( unk800D2D38_t *rec );
void func_8015A884( s32 n );
void func_8015AB9C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015B074( s32 n );
void func_8015B2B4( unk800D2D38_t *rec );
void func_8015B574( s32 n );
void func_8015B7CC( unk800D2D38_t *rec );
void func_8015BC80( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015BF00[5];  // the handler table main dispatches through

#endif /* CDSTG035_B5AC_H */
