// D62C.h -- what cdstg019's map unit defines (src/cdstg019/D62C.c; placeholder names, R7)

#ifndef CDSTG019_D62C_H
#define CDSTG019_D62C_H

#include "cdstg/cdstg.h"

s32  func_8015C938( unk800D2D38_t *rec );
void func_8015C73C( s32 n );
void func_8015CA58( unk800D2D38_t *rec );
void func_8015CD24( s32 n );
void func_8015CECC( unk800D2D38_t *rec );
void func_8015D000( s32 n );     // also an update handler (handler table)
void func_8015D0E8( s32 n );
void func_8015D290( unk800D2D38_t *rec );
void func_8015D49C( unk800D2D38_t *rec );
void func_8015C62C( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015D8BC[6];  // the handler table main dispatches through

#endif /* CDSTG019_D62C_H */
