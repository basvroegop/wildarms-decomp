// 9E20.h -- what cdstg122's map unit defines (src/cdstg122/9E20.c; placeholder names, R7)

#ifndef CDSTG122_9E20_H
#define CDSTG122_9E20_H

#include "cdstg/cdstg.h"

s32  func_80158E20( s32 kind );
void func_80158E7C( void );
s32  func_80159330( void );
void func_80158F34( s32 n );
void func_8015916C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80159364( unk800D2D38_t *rec, char **argv );
void func_8015970C( s32 n );
void func_8015982C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80159CAC[3];  // the handler table main dispatches through

#endif /* CDSTG122_9E20_H */
